/**
 * @file topics.hpp
 *
 * PX4's uORB topics, typed as in PX4 itself:
 *
 *     Subscription<vehicle_wind_s> wind{autopilot};
 *     Publication<trajectory_setpoint_s> setpoint{autopilot};
 *     ...
 *     setpoint.publish(data);                 // PX4 gets it with the next step
 *     if (wind.update()) { use(wind->windspeed_north); }
 *
 * They change with PX4 from release to release, unlike the types in
 * autopilot.hpp. PX4 refuses a topic whose definition is another one.
 */

#pragma once

#include <px4_sitl/autopilot.hpp>
#include <topic_ids.hpp> // made from PX4's msg folder: TopicId<Data>

namespace px4::sitl
{

template<typename Data>
constexpr Topic topic_of()
{
	return {TopicId<Data>::ID, TopicId<Data>::HASH, sizeof(Data)};
}

template<typename Data>
class Publication
{
public:
	explicit Publication(Autopilot &autopilot, int instance = 0) : _autopilot(autopilot), _instance(instance) {}

	/** PX4 fills in the time */
	Status publish(const Data &data) { return _autopilot.publish(topic_of<Data>(), &data, _instance); }

private:
	Autopilot &_autopilot;
	int _instance;
};

template<typename Data>
class Subscription
{
public:
	explicit Subscription(Autopilot &autopilot, int instance = 0) : _autopilot(autopilot), _instance(instance)
	{
		_status = _autopilot.subscribe(topic_of<Data>(), _instance);
	}

	const Status &status() const { return _status; }

	/** @return true if there is something new since the last call */
	bool update()
	{
		const unsigned count = _autopilot.copy(topic_of<Data>(), &_data, _instance);
		return count != std::exchange(_count, count);
	}

	const Data &operator*() const { return _data; }
	const Data *operator->() const { return &_data; }

private:
	Autopilot &_autopilot;
	int _instance;
	Status _status;
	unsigned _count{0};
	Data _data{};
};

} // namespace px4::sitl
