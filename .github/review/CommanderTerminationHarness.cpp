// Local simulation test only. World and Hook come from the December Commander review.
#include <gtest/gtest.h>
#include "Commander.hpp"
#include <drivers/drv_hrt.h>
#include <lib/parameters/param.h>
#include <uORB/Publication.hpp>
#include <uORB/PublicationMulti.hpp>
#include <uORB/Subscription.hpp>
#include <uORB/SubscriptionCallback.hpp>
#include <uORB/topics/action_request.h>
#include <uORB/topics/actuator_armed.h>
#include <uORB/topics/arming_check_reply.h>
#include <uORB/topics/arming_check_request.h>
#include <uORB/topics/failsafe_flags.h>
#include <uORB/topics/geofence_result.h>
#include <uORB/topics/manual_control_setpoint.h>
#include <uORB/topics/mission_result.h>
#include <uORB/topics/mode_completed.h>
#include <uORB/topics/offboard_control_mode.h>
#include <uORB/topics/register_ext_component_reply.h>
#include <uORB/topics/register_ext_component_request.h>
#include <uORB/topics/vehicle_angular_velocity.h>
#include <uORB/topics/vehicle_attitude.h>
#include <uORB/topics/vehicle_command.h>
#include <uORB/topics/vehicle_command_ack.h>
#include <uORB/topics/vehicle_global_position.h>
#include <uORB/topics/vehicle_land_detected.h>
#include <uORB/topics/vehicle_local_position.h>
#include <uORB/topics/vehicle_status.h>
#include <uORB/topics/vtol_vehicle_status.h>
#include <atomic>
#include <chrono>
#include <functional>
#include <cstdio>
#include <memory>
#include <thread>

using namespace std::chrono_literals;
using S = vehicle_status_s;
using C = vehicle_command_s;

static const char *name(int nav)
{
	static const char *names[] {"Manual", "Altitude", "Position", "Mission", "HOLD", "Return", "Position slow", "Guided Course", "Altitude cruise", "Parking", "Acro", "free2", "Descend", "Termination", "Offboard", "Stabilized", "free1", "TAKEOFF", "Land", "Follow", "Precland", "Orbit", "VTOL TAKEOFF", "External1", "External2", "External3", "External4", "External5", "External6", "External7", "External8"};
	return nav >= 0 && nav < 31 ? names[nav] : "?";
}

/** Runs a function on commander's thread, inside of the n-th publication from now on */
struct Hook : uORB::SubscriptionCallback {
	explicit Hook(const orb_metadata *meta) : SubscriptionCallback(meta) {}
	~Hook() override { unregisterCallback(); }
	void call(unsigned) override { if (count.load() > 0 && count.fetch_sub(1) == 1) { action(); } }
	void at(int n, std::function<void()> f) { action = std::move(f); registerCallback(); count.store(n); }
	std::atomic<int> count{0};
	std::function<void()> action;
};

struct World {
	std::unique_ptr<Commander> commander;
	std::thread thread;
	Hook on_ack{ORB_ID(vehicle_command_ack)};
	Hook on_status{ORB_ID(vehicle_status)};
	Hook on_flags{ORB_ID(failsafe_flags)};
	bool landed{true}, position{true}, mission{false}, offboard{true}, breach{false}, fixed_wing{false}, vtol{false};
	std::atomic<bool> rc{false}, moving{false}; // moving: every sample from now on says that the sticks move
	unsigned silent_registrations{0};
	uORB::SubscriptionData<vehicle_status_s> status{ORB_ID(vehicle_status)};
	uORB::SubscriptionData<failsafe_flags_s> flags{ORB_ID(failsafe_flags)};
	uORB::SubscriptionData<actuator_armed_s> actuators{ORB_ID(actuator_armed)};
	uORB::Subscription acks{ORB_ID(vehicle_command_ack)}, requests{ORB_ID(arming_check_request)}, commands{ORB_ID(vehicle_command)};
	uORB::Publication<vehicle_command_s> command_pub{ORB_ID(vehicle_command)}, executor_pub{ORB_ID(vehicle_command_mode_executor)};
	uORB::Publication<action_request_s> action_pub{ORB_ID(action_request)};
	uORB::Publication<mission_result_s> mission_pub{ORB_ID(mission_result)};
	uORB::Publication<mode_completed_s> completed_pub{ORB_ID(mode_completed)};
	uORB::Publication<manual_control_setpoint_s> manual_pub{ORB_ID(manual_control_setpoint)};
	uORB::Publication<geofence_result_s> fence_pub{ORB_ID(geofence_result)};
	uORB::Publication<offboard_control_mode_s> offboard_pub{ORB_ID(offboard_control_mode)};
	uORB::Publication<arming_check_reply_s> reply_pub{ORB_ID(arming_check_reply)};
	uORB::Publication<register_ext_component_request_s> register_pub{ORB_ID(register_ext_component_request)};
	uORB::Publication<vtol_vehicle_status_s> vtol_pub{ORB_ID(vtol_vehicle_status)};
	uORB::Publication<vehicle_angular_velocity_s> rates_pub{ORB_ID(vehicle_angular_velocity)};
	uORB::Publication<vehicle_attitude_s> attitude_pub{ORB_ID(vehicle_attitude)};
	uORB::Publication<vehicle_local_position_s> local_pub{ORB_ID(vehicle_local_position)};
	uORB::Publication<vehicle_global_position_s> global_pub{ORB_ID(vehicle_global_position)};
	uORB::Publication<vehicle_land_detected_s> land_pub{ORB_ID(vehicle_land_detected)};
	hrt_abstime last_fence{0};
	bool parachute{false};

	static void set(const char *param, int32_t v) { param_control_autosave(false); param_t h = param_find(param); ASSERT_NE(h, PARAM_INVALID) << param; param_set_no_notification(h, &v); }
	static void setf(const char *param, float v) { param_control_autosave(false); param_t h = param_find(param); ASSERT_NE(h, PARAM_INVALID) << param; param_set_no_notification(h, &v); }

	explicit World(int mav_type)
	{
		param_control_autosave(false); setvbuf(stdout, nullptr, _IOLBF, 0);
		set("MAV_TYPE", mav_type);
		fixed_wing = mav_type == 1; vtol = mav_type == 22;
		send(C::VEHICLE_CMD_RUN_PREARM_CHECKS); // the last command and the last request of the world before must not reach this one
		act(action_request_s::ACTION_UNKILL, 0);
		finish(false);
		commander = std::make_unique<Commander>();
		thread = std::thread{[this] { commander->run(); }};
	}
	~World() { commander->request_stop(); thread.join(); }

	void manual(bool valid, bool sticks_moving) { manual_control_setpoint_s m{}; m.timestamp = m.timestamp_sample = hrt_absolute_time(); m.valid = valid; m.data_source = 1; m.sticks_moving = sticks_moving; manual_pub.publish(m); }
	void finish(bool finished = true) { mission_result_s m{}; m.timestamp = hrt_absolute_time(); m.finished = finished; m.valid = mission; m.mission_id = mission ? 7 : 0; mission_pub.publish(m); }
	void act(uint8_t action, uint8_t mode, uint8_t source = action_request_s::SOURCE_RC_SWITCH) { action_request_s a{}; a.timestamp = hrt_absolute_time(); a.action = action; a.mode = mode; a.source = source; action_pub.publish(a); }

	void send(uint32_t command, float p1 = NAN, float p2 = NAN, float p4 = NAN, uint16_t component = 1)
	{
		vehicle_command_s c{}; c.timestamp = hrt_absolute_time(); c.command = command; c.param1 = p1; c.param2 = p2; c.param3 = NAN; c.param4 = p4; c.param5 = c.param6 = (double)NAN; c.param7 = NAN;
		c.target_system = c.source_system = c.target_component = 1; c.source_component = component;
		if (component >= C::COMPONENT_MODE_EXECUTOR_START) { executor_pub.publish(c); } else { command_pub.publish(c); }
	}

	void publish()
	{
		const hrt_abstime now = hrt_absolute_time();
		vehicle_angular_velocity_s w{}; w.timestamp = w.timestamp_sample = now; rates_pub.publish(w);
		vehicle_attitude_s q{}; q.timestamp = q.timestamp_sample = now; q.q[0] = 1.f; attitude_pub.publish(q);
		vehicle_local_position_s l{}; l.timestamp = l.timestamp_sample = now; l.xy_valid = l.v_xy_valid = position; l.z_valid = l.v_z_valid = true; local_pub.publish(l);
		vehicle_global_position_s g{}; g.timestamp = g.timestamp_sample = now; g.lat = 47.397742; g.lon = 8.545594; g.lat_lon_valid = position; g.alt_valid = true; global_pub.publish(g);
		vehicle_land_detected_s d{}; d.timestamp = now; d.landed = landed; land_pub.publish(d);
		if (offboard) { offboard_control_mode_s o{}; o.timestamp = now; o.position = true; offboard_pub.publish(o); }
		if (rc.load()) { manual(true, moving.load()); }
		if (vtol) { vtol_vehicle_status_s v{}; v.timestamp = now; v.vehicle_vtol_state = fixed_wing ? vtol_vehicle_status_s::VEHICLE_VTOL_STATE_FW : vtol_vehicle_status_s::VEHICLE_VTOL_STATE_MC; vtol_pub.publish(v); }
		if (now > last_fence + 20000) { last_fence = now; geofence_result_s f{}; f.timestamp = now; f.geofence_emer_action = 3; f.geofence_emer_max_alt_triggered = breach; fence_pub.publish(f); }
		arming_check_request_s r;
		if (requests.update(&r)) { for (int i = 0; i < 8; i++) { if ((r.valid_registrations_mask >> i & 1) && !(silent_registrations >> i & 1)) { arming_check_reply_s a{}; a.timestamp = hrt_absolute_time(); a.request_id = r.request_id; a.registration_id = i; a.can_arm_and_run = true; reply_pub.publish(a); } } }
		vehicle_command_s c; while (commands.update(&c)) { parachute |= c.command == C::VEHICLE_CMD_DO_PARACHUTE && static_cast<int>(c.param1) == C::PARACHUTE_ACTION_RELEASE; }
	}

	template<typename F> bool wait(F condition, std::chrono::milliseconds limit = 8000ms)
	{
		const auto end = std::chrono::steady_clock::now() + limit;
		do { publish(); std::this_thread::sleep_for(4ms); status.update(); flags.update(); actuators.update(); if (condition()) { return true; } } while (std::chrono::steady_clock::now() < end);
		return false;
	}
	void settle(int ms) { wait([] { return false; }, std::chrono::milliseconds(ms)); }
	bool reaches(int nav, int ms = 8000) { return wait([&] { return status.get().nav_state == nav; }, std::chrono::milliseconds(ms)); }

	void ready() { bool ok = wait([&] { const auto &f = flags.get(); return !f.local_position_invalid && !f.global_position_invalid && !f.home_position_invalid; }); if (!ok) { printf("ROW !! no position\n"); } }
	void arm() { send(C::VEHICLE_CMD_COMPONENT_ARM_DISARM, 1.f, 21196.f); bool ok = wait([&] { return status.get().arming_state == S::ARMING_STATE_ARMED; }); landed = false; ok &= wait([&] { return status.get().takeoff_time != 0; }); if (!ok) { printf("ROW !! not armed\n"); } }
	bool takeoff(float course = NAN) { finish(false); send(C::VEHICLE_CMD_NAV_TAKEOFF, NAN, NAN, course); bool ok = reaches(S::NAVIGATION_STATE_AUTO_TAKEOFF, 1500); if (!ok) { printf("ROW !! no takeoff, in %s\n", name(status.get().nav_state)); } settle(20); return ok; }
	int answer(uint32_t command) { vehicle_command_ack_s a; int result = -1; while (acks.update(&a)) { if (a.command == command) { result = a.result; } } return result; }
	void flush() { vehicle_command_ack_s a; while (acks.update(&a)) {} }
	void row(const char *group, const char *what, int result) { settle(150); printf("ROW %-34s| %-34s| answer %2d | ends in %-14s| intention %-14s| executor %d%s%s\n", group, what, result, name(status.get().nav_state), name(status.get().nav_state_user_intention), status.get().executor_in_charge, status.get().failsafe ? " | FAILSAFE" : "", status.get().arming_state == S::ARMING_STATE_ARMED ? "" : " | disarmed"); }

	int registerMode(const char *mode_name, bool executor, int replaces, int &executor_id)
	{
		static uint64_t id = 100; uORB::Subscription replies{ORB_ID(register_ext_component_reply)};
		register_ext_component_request_s r{}; r.timestamp = hrt_absolute_time(); r.request_id = ++id; snprintf(r.name, sizeof(r.name), "%s", mode_name); r.px4_ros2_api_version = register_ext_component_request_s::LATEST_PX4_ROS2_API_VERSION;
		r.register_arming_check = r.register_mode = true; r.register_mode_executor = executor; r.enable_replace_internal_mode = replaces >= 0; r.replace_internal_mode = replaces >= 0 ? replaces : 0;
		register_pub.publish(r); int mode = -1;
		wait([&] { register_ext_component_reply_s a; while (replies.update(&a)) { if (a.request_id == r.request_id) { mode = a.mode_id; executor_id = a.mode_executor_id; last_check_id = a.arming_check_id; return true; } } return false; }, 3000ms);
		return mode;
	}
	int last_check_id{-1};
};


enum class Request { None, Switch, Command, LateSticks };

static void test_override(Request request)
{
	std::atomic<bool> injected{false};
	World w(2);
	w.rc = true;
	w.ready();
	ASSERT_TRUE(w.takeoff());
	w.arm();
	ASSERT_EQ(w.status.get().arming_state, S::ARMING_STATE_ARMED);
	ASSERT_NE(w.status.get().takeoff_time, 0u);
	ASSERT_FALSE(w.actuators.get().termination);
	ASSERT_FALSE(w.parachute);
	ASSERT_EQ(w.status.get().nav_state, S::NAVIGATION_STATE_AUTO_TAKEOFF);
	ASSERT_FALSE(w.status.get().failsafe);
	w.flush();

	// Stop the test driver's regular RC reports. A single message sent from
	// Commander's own thread must be the one consumed by the next iteration.
	w.rc = false;
	w.on_ack.at(1, [&] {
		if (request == Request::Switch || request == Request::LateSticks) {
			w.act(action_request_s::ACTION_TERMINATION, 0);
		}

		if (request != Request::LateSticks) {
			w.manual(true, true);
		}

		injected.store(true);
	});
	const auto command = request == Request::Command ? C::VEHICLE_CMD_DO_FLIGHTTERMINATION : C::VEHICLE_CMD_RUN_PREARM_CHECKS;
	w.send(command, 1.f);
	ASSERT_TRUE(w.wait([&] {
		return injected.load() && w.status.get().nav_state != S::NAVIGATION_STATE_AUTO_TAKEOFF;
	}, 400ms));
	// RUN_PREARM_CHECKS only schedules the callback. An RC switch has no acknowledgement.
	if (request == Request::Command) {
		ASSERT_EQ(w.answer(command), vehicle_command_ack_s::VEHICLE_CMD_RESULT_ACCEPTED);
	}
	EXPECT_EQ(w.status.get().nav_state, request == Request::None ? S::NAVIGATION_STATE_POSCTL : S::NAVIGATION_STATE_TERMINATION);

	if (request == Request::LateSticks) {
		ASSERT_EQ(w.status.get().nav_state, S::NAVIGATION_STATE_TERMINATION);
		w.manual(true, true);
	}

	w.settle(80);
	std::printf("RESULT nav=%s intention=%s terminated=%d release_command=%d\n", name(w.status.get().nav_state),
		    name(w.status.get().nav_state_user_intention), w.actuators.get().termination, w.parachute);
	const bool terminal = request != Request::None;
	EXPECT_EQ(w.status.get().nav_state, terminal ? S::NAVIGATION_STATE_TERMINATION : S::NAVIGATION_STATE_POSCTL);
	EXPECT_EQ(w.status.get().nav_state_user_intention, terminal ? S::NAVIGATION_STATE_TERMINATION : S::NAVIGATION_STATE_POSCTL);
	EXPECT_EQ(w.actuators.get().termination, terminal);
	EXPECT_EQ(w.parachute, terminal);
}

TEST(CommanderTermination, NormalStickOverride) { test_override(Request::None); }
TEST(CommanderTermination, SwitchThenSticks) { test_override(Request::Switch); }
TEST(CommanderTermination, CommandThenSticks) { test_override(Request::Command); }
TEST(CommanderTermination, SticksAfterActivation) { test_override(Request::LateSticks); }
// Local check of NAV_RCL_ACT=7 while a pending termination is waiting for Commander's next cycle.
#include <px4_platform_common/events.h>
#include <uORB/topics/event.h>
#include <uORB/topics/mavlink_log.h>
#include <cstring>

static void check_hold_status(bool pending)
{
	World::set("NAV_RCL_ACT", 7);
	std::atomic<bool> injected{false};
	World w(2);
	w.rc = true;
	w.ready();
	w.send(C::VEHICLE_CMD_SET_NAV_STATE, static_cast<float>(S::NAVIGATION_STATE_POSCTL));
	ASSERT_TRUE(w.reaches(S::NAVIGATION_STATE_POSCTL));
	w.arm();
	ASSERT_EQ(w.status.get().arming_state, S::ARMING_STATE_ARMED);
	ASSERT_NE(w.status.get().takeoff_time, 0u);
	w.settle(650);

	const uint64_t previous = w.flags.get().timestamp;
	ASSERT_TRUE(w.wait([&] { return w.flags.get().timestamp != previous; }, 1000ms));
	ASSERT_EQ(w.status.get().nav_state, S::NAVIGATION_STATE_POSCTL);
	ASSERT_FALSE(w.flags.get().manual_control_signal_lost);

	uORB::Subscription events_sub{ORB_ID(event)};
	uORB::Subscription log_sub{ORB_ID(mavlink_log)};
	event_s event{};
	mavlink_log_s log{};
	while (events_sub.update(&event)) {}
	while (log_sub.update(&log)) {}

	w.on_flags.at(1, [&] {
		if (pending) { w.act(action_request_s::ACTION_TERMINATION, 0); }
		injected.store(true);
	});
	w.rc = false;
	w.manual(false, false);
	bool hold_event = false, hold_log = false;
	auto drain = [&] {
		while (events_sub.update(&event)) { hold_event |= event.id == events::ID("commander_rc_loss_hold_no_failsafe"); }
		while (log_sub.update(&log)) { hold_log |= std::strstr(log.text, "switching to Hold") != nullptr; }
	};
	ASSERT_TRUE(w.wait([&] {
		drain();
		return w.flags.get().manual_control_signal_lost && injected.load()
		       && w.status.get().nav_state != S::NAVIGATION_STATE_POSCTL;
	}, 1000ms));
	w.settle(60);
	drain();
	std::printf("RC_LOSS pending=%d nav=%s hold_event=%d hold_text=%d terminated=%d release_command=%d\n",
		    pending, name(w.status.get().nav_state), hold_event, hold_log, w.actuators.get().termination, w.parachute);

	EXPECT_EQ(w.status.get().nav_state, pending ? S::NAVIGATION_STATE_TERMINATION : S::NAVIGATION_STATE_AUTO_LOITER);
	EXPECT_EQ(w.actuators.get().termination, pending);
	EXPECT_EQ(w.parachute, pending);
	EXPECT_EQ(hold_event, !pending);
	EXPECT_EQ(hold_log, !pending);
}

TEST(CommanderStatus, LossInPosition) { check_hold_status(false); }
TEST(CommanderStatus, LossWithTerminationPending) { check_hold_status(true); }

TEST(CommanderTermination, DisarmedRequests)
{
	World w(2);
	w.rc = true;
	w.ready();
	ASSERT_EQ(w.status.get().arming_state, S::ARMING_STATE_DISARMED);
	ASSERT_FALSE(w.actuators.get().termination);
	w.flush();

	// A flight termination command is denied while disarmed.
	w.send(C::VEHICLE_CMD_DO_FLIGHTTERMINATION, 1.f);
	int result = -1;
	ASSERT_TRUE(w.wait([&] {
		result = w.answer(C::VEHICLE_CMD_DO_FLIGHTTERMINATION);
		return result >= 0;
	}, 1000ms));
	ASSERT_EQ(result, vehicle_command_ack_s::VEHICLE_CMD_RESULT_DENIED);
	ASSERT_FALSE(w.actuators.get().termination);
	ASSERT_FALSE(w.parachute);

	// The existing RC action latches even when disarmed. No release command is issued.
	w.act(action_request_s::ACTION_TERMINATION, 0);
	ASSERT_TRUE(w.reaches(S::NAVIGATION_STATE_TERMINATION, 1000));
	w.act(action_request_s::ACTION_SWITCH_MODE, S::NAVIGATION_STATE_POSCTL);
	w.settle(100);
	std::printf("PREFLIGHT command_denied=1 nav=%s terminated=%d release_command=%d\n",
		    name(w.status.get().nav_state), w.actuators.get().termination, w.parachute);
	EXPECT_EQ(w.status.get().nav_state, S::NAVIGATION_STATE_TERMINATION);
	EXPECT_EQ(w.status.get().arming_state, S::ARMING_STATE_DISARMED);
	EXPECT_TRUE(w.actuators.get().termination);
	EXPECT_FALSE(w.parachute);
}
