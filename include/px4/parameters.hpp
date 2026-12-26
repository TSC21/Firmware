// Generated from PX4's parameter metadata
#pragma once

#include <px4/parameter.h>

#include <cstdint>

namespace px4
{
namespace param
{

/// First 4 characters of CALLSIGN default 0
inline constexpr Parameter<int32_t> ADSB_CALLSIGN_1{"ADSB_CALLSIGN_1"};
/// Second 4 characters of CALLSIGN default 0
inline constexpr Parameter<int32_t> ADSB_CALLSIGN_2{"ADSB_CALLSIGN_2"};
/// ADSB-Out Emergency State min 0 max 6 default 0
inline constexpr Parameter<int32_t> ADSB_EMERGC{"ADSB_EMERGC"};
/// ADSB-Out Vehicle Emitter Type min 0 max 19 default 14
inline constexpr Parameter<int32_t> ADSB_EMIT_TYPE{"ADSB_EMIT_TYPE"};
/// ADSB-Out GPS Offset lat min 0 max 7 default 0
inline constexpr Parameter<int32_t> ADSB_GPS_OFF_LAT{"ADSB_GPS_OFF_LAT"};
/// ADSB-Out GPS Offset lon min 0 max 1 default 0
inline constexpr Parameter<int32_t> ADSB_GPS_OFF_LON{"ADSB_GPS_OFF_LON"};
/// ADSB-Out ICAO ID min -1 max 16777215 default -1
inline constexpr Parameter<int32_t> ADSB_ICAO_ID{"ADSB_ICAO_ID"};
/// Secondary ownship ICAO ID min -1 max 16777215 default -1
inline constexpr Parameter<int32_t> ADSB_ICAO_ID_2{"ADSB_ICAO_ID_2"};
/// ADSB-In Special ICAO configuration min 0 max 16777215 default 0
inline constexpr Parameter<int32_t> ADSB_ICAO_SPECL{"ADSB_ICAO_SPECL"};
/// ADSB-Out Ident Configuration default 0
inline constexpr Parameter<int32_t> ADSB_IDENT{"ADSB_IDENT"};
/// ADSB-Out Vehicle Size Configuration min 0 max 15 default 1
inline constexpr Parameter<int32_t> ADSB_LEN_WIDTH{"ADSB_LEN_WIDTH"};
/// ADSB-In Vehicle List Size min 0 max 50 default 25
inline constexpr Parameter<int32_t> ADSB_LIST_MAX{"ADSB_LIST_MAX"};
/// ADSB-Out Vehicle Max Speed min 0 max 6 default 0
inline constexpr Parameter<int32_t> ADSB_MAX_SPEED{"ADSB_MAX_SPEED"};
/// ADSB-Out squawk code configuration min 0 max 7777 default 1200
inline constexpr Parameter<int32_t> ADSB_SQUAWK{"ADSB_SQUAWK"};
/// Enable checks on airspeed sensors min 0 max 31 default 7
inline constexpr Parameter<int32_t> ASPD_DO_CHECKS{"ASPD_DO_CHECKS"};
/// Fallback options default 0
inline constexpr Parameter<int32_t> ASPD_FALLBACK{"ASPD_FALLBACK"};
/// First principle check, pitch integrator limit [rad] min -1.0 max 0.0 default -0.2
inline constexpr Parameter<float> ASPD_FP_PTCH{"ASPD_FP_PTCH"};
/// First principle check, throttle integrator limit [norm] min 0.0 max 1.0 default 0.2
inline constexpr Parameter<float> ASPD_FP_THR{"ASPD_FP_THR"};
/// Airspeed failure innovation threshold [m/s] min 0.5 max 10.0 default 5.0
inline constexpr Parameter<float> ASPD_FS_INNOV{"ASPD_FS_INNOV"};
/// Airspeed failure innovation integral threshold [m] min 0.0 max 50.0 default 10.0
inline constexpr Parameter<float> ASPD_FS_INTEG{"ASPD_FS_INTEG"};
/// Airspeed failsafe start delay [s] min -1.0 default -1.0
inline constexpr Parameter<float> ASPD_FS_T_START{"ASPD_FS_T_START"};
/// Airspeed failsafe stop delay [s] min 0.0 default 1.0
inline constexpr Parameter<float> ASPD_FS_T_STOP{"ASPD_FS_T_STOP"};
/// Index or primary airspeed measurement source default 1
inline constexpr Parameter<int32_t> ASPD_PRIMARY{"ASPD_PRIMARY"};
/// Scale of airspeed sensor 1 min 0.5 max 2.0 default 1.0
inline constexpr Parameter<float> ASPD_SCALE_1{"ASPD_SCALE_1"};
/// Scale of airspeed sensor 2 min 0.5 max 2.0 default 1.0
inline constexpr Parameter<float> ASPD_SCALE_2{"ASPD_SCALE_2"};
/// Scale of airspeed sensor 3 min 0.5 max 2.0 default 1.0
inline constexpr Parameter<float> ASPD_SCALE_3{"ASPD_SCALE_3"};
/// Controls when to apply the new estimated airspeed scale(s) default 2
inline constexpr Parameter<int32_t> ASPD_SCALE_APPLY{"ASPD_SCALE_APPLY"};
/// Wind estimator true airspeed measurement noise [m/s] min 0 max 4 default 1.4
inline constexpr Parameter<float> ASPD_TAS_NOISE{"ASPD_TAS_NOISE"};
/// Horizontal wind uncertainty threshold for valid ground-minus-wind [m/s] min 0.01 max 5 default 2.0
inline constexpr Parameter<float> ASPD_WERR_THR{"ASPD_WERR_THR"};
/// Wind estimator wind process noise spectral density [m/s^2/sqrt(Hz)] min 0 max 1 default 0.1
inline constexpr Parameter<float> ASPD_WIND_NSD{"ASPD_WIND_NSD"};
/// Acceleration compensation based on GPS velocity default 0
inline constexpr Parameter<int32_t> ATT_ACC_COMP{"ATT_ACC_COMP"};
/// Gyro bias limit [rad/s] min 0 max 2 default 0.05
inline constexpr Parameter<float> ATT_BIAS_MAX{"ATT_BIAS_MAX"};
/// standalone attitude estimator enable (unsupported) default 0
inline constexpr Parameter<int32_t> ATT_EN{"ATT_EN"};
/// External heading usage mode (from Motion capture/Vision) min 0 max 2 default 0
inline constexpr Parameter<int32_t> ATT_EXT_HDG_M{"ATT_EXT_HDG_M"};
/// Magnetic declination, in degrees [deg] default 0.0
inline constexpr Parameter<float> ATT_MAG_DECL{"ATT_MAG_DECL"};
/// Automatic GPS based declination compensation default 1
inline constexpr Parameter<int32_t> ATT_MAG_DECL_A{"ATT_MAG_DECL_A"};
/// Complementary filter accelerometer weight min 0 max 1 default 0.2
inline constexpr Parameter<float> ATT_W_ACC{"ATT_W_ACC"};
/// Complementary filter external heading weight min 0 max 1 default 0.1
inline constexpr Parameter<float> ATT_W_EXT_HDG{"ATT_W_EXT_HDG"};
/// Complementary filter gyroscope bias weight min 0 max 1 default 0.1
inline constexpr Parameter<float> ATT_W_GYRO_BIAS{"ATT_W_GYRO_BIAS"};
/// Complementary filter magnetometer weight min 0 max 1 default 0.1
inline constexpr Parameter<float> ATT_W_MAG{"ATT_W_MAG"};
/// Battery 1 capacity [mAh] min -1.0 max 100000 default -1.0
inline constexpr Parameter<float> BAT1_CAPACITY{"BAT1_CAPACITY"};
/// Battery 1 idle current overwrite [A] default 0
inline constexpr Parameter<float> BAT1_I_OVERWRITE{"BAT1_I_OVERWRITE"};
/// Number of cells for battery 1 default 0
inline constexpr Parameter<int32_t> BAT1_N_CELLS{"BAT1_N_CELLS"};
/// Explicitly defines the per cell internal resistance for battery 1 [Ohm] min -1.0 max 0.2 default -1.0
inline constexpr Parameter<float> BAT1_R_INTERNAL{"BAT1_R_INTERNAL"};
/// Battery 1 monitoring source default 0
inline constexpr Parameter<int32_t> BAT1_SOURCE{"BAT1_SOURCE"};
/// Full cell voltage [V] default 4.2
inline constexpr Parameter<float> BAT1_V_CHARGED{"BAT1_V_CHARGED"};
/// Empty cell voltage [V] default 3.6
inline constexpr Parameter<float> BAT1_V_EMPTY{"BAT1_V_EMPTY"};
/// Battery 2 capacity [mAh] min -1.0 max 100000 default -1.0
inline constexpr Parameter<float> BAT2_CAPACITY{"BAT2_CAPACITY"};
/// Battery 2 idle current overwrite [A] default 0
inline constexpr Parameter<float> BAT2_I_OVERWRITE{"BAT2_I_OVERWRITE"};
/// Number of cells for battery 2 default 0
inline constexpr Parameter<int32_t> BAT2_N_CELLS{"BAT2_N_CELLS"};
/// Explicitly defines the per cell internal resistance for battery 2 [Ohm] min -1.0 max 0.2 default -1.0
inline constexpr Parameter<float> BAT2_R_INTERNAL{"BAT2_R_INTERNAL"};
/// Battery 2 monitoring source default -1
inline constexpr Parameter<int32_t> BAT2_SOURCE{"BAT2_SOURCE"};
/// Full cell voltage [V] default 4.2
inline constexpr Parameter<float> BAT2_V_CHARGED{"BAT2_V_CHARGED"};
/// Empty cell voltage [V] default 3.6
inline constexpr Parameter<float> BAT2_V_EMPTY{"BAT2_V_EMPTY"};
/// Battery 3 capacity [mAh] min -1.0 max 100000 default -1.0
inline constexpr Parameter<float> BAT3_CAPACITY{"BAT3_CAPACITY"};
/// Battery 3 idle current overwrite [A] default 0
inline constexpr Parameter<float> BAT3_I_OVERWRITE{"BAT3_I_OVERWRITE"};
/// Number of cells for battery 3 default 0
inline constexpr Parameter<int32_t> BAT3_N_CELLS{"BAT3_N_CELLS"};
/// Explicitly defines the per cell internal resistance for battery 3 [Ohm] min -1.0 max 0.2 default -1.0
inline constexpr Parameter<float> BAT3_R_INTERNAL{"BAT3_R_INTERNAL"};
/// Battery 3 monitoring source default -1
inline constexpr Parameter<int32_t> BAT3_SOURCE{"BAT3_SOURCE"};
/// Full cell voltage [V] default 4.2
inline constexpr Parameter<float> BAT3_V_CHARGED{"BAT3_V_CHARGED"};
/// Empty cell voltage [V] default 3.6
inline constexpr Parameter<float> BAT3_V_EMPTY{"BAT3_V_EMPTY"};
/// Expected battery current in flight [A] min 0 max 500 default 15
inline constexpr Parameter<float> BAT_AVRG_CURRENT{"BAT_AVRG_CURRENT"};
/// Critical threshold [norm] min 0.05 max 0.5 default 0.07
inline constexpr Parameter<float> BAT_CRIT_THR{"BAT_CRIT_THR"};
/// Emergency threshold [norm] min 0.03 max 0.5 default 0.05
inline constexpr Parameter<float> BAT_EMERGEN_THR{"BAT_EMERGEN_THR"};
/// Low threshold [norm] min 0.12 max 0.5 default 0.15
inline constexpr Parameter<float> BAT_LOW_THR{"BAT_LOW_THR"};
/// Accelerometer 0 calibration device ID default 0
inline constexpr Parameter<int32_t> CAL_ACC0_ID{"CAL_ACC0_ID"};
/// Accelerometer 0 priority default -1
inline constexpr Parameter<int32_t> CAL_ACC0_PRIO{"CAL_ACC0_PRIO"};
/// Accelerometer 0 rotation relative to airframe min -1 max 40 default -1
inline constexpr Parameter<int32_t> CAL_ACC0_ROT{"CAL_ACC0_ROT"};
/// Accelerometer 0 X-axis offset [m/s^2] default 0.0
inline constexpr Parameter<float> CAL_ACC0_XOFF{"CAL_ACC0_XOFF"};
/// Accelerometer 0 X-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_ACC0_XSCALE{"CAL_ACC0_XSCALE"};
/// Accelerometer 0 Y-axis offset [m/s^2] default 0.0
inline constexpr Parameter<float> CAL_ACC0_YOFF{"CAL_ACC0_YOFF"};
/// Accelerometer 0 Y-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_ACC0_YSCALE{"CAL_ACC0_YSCALE"};
/// Accelerometer 0 Z-axis offset [m/s^2] default 0.0
inline constexpr Parameter<float> CAL_ACC0_ZOFF{"CAL_ACC0_ZOFF"};
/// Accelerometer 0 Z-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_ACC0_ZSCALE{"CAL_ACC0_ZSCALE"};
/// Accelerometer 1 calibration device ID default 0
inline constexpr Parameter<int32_t> CAL_ACC1_ID{"CAL_ACC1_ID"};
/// Accelerometer 1 priority default -1
inline constexpr Parameter<int32_t> CAL_ACC1_PRIO{"CAL_ACC1_PRIO"};
/// Accelerometer 1 rotation relative to airframe min -1 max 40 default -1
inline constexpr Parameter<int32_t> CAL_ACC1_ROT{"CAL_ACC1_ROT"};
/// Accelerometer 1 X-axis offset [m/s^2] default 0.0
inline constexpr Parameter<float> CAL_ACC1_XOFF{"CAL_ACC1_XOFF"};
/// Accelerometer 1 X-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_ACC1_XSCALE{"CAL_ACC1_XSCALE"};
/// Accelerometer 1 Y-axis offset [m/s^2] default 0.0
inline constexpr Parameter<float> CAL_ACC1_YOFF{"CAL_ACC1_YOFF"};
/// Accelerometer 1 Y-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_ACC1_YSCALE{"CAL_ACC1_YSCALE"};
/// Accelerometer 1 Z-axis offset [m/s^2] default 0.0
inline constexpr Parameter<float> CAL_ACC1_ZOFF{"CAL_ACC1_ZOFF"};
/// Accelerometer 1 Z-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_ACC1_ZSCALE{"CAL_ACC1_ZSCALE"};
/// Accelerometer 2 calibration device ID default 0
inline constexpr Parameter<int32_t> CAL_ACC2_ID{"CAL_ACC2_ID"};
/// Accelerometer 2 priority default -1
inline constexpr Parameter<int32_t> CAL_ACC2_PRIO{"CAL_ACC2_PRIO"};
/// Accelerometer 2 rotation relative to airframe min -1 max 40 default -1
inline constexpr Parameter<int32_t> CAL_ACC2_ROT{"CAL_ACC2_ROT"};
/// Accelerometer 2 X-axis offset [m/s^2] default 0.0
inline constexpr Parameter<float> CAL_ACC2_XOFF{"CAL_ACC2_XOFF"};
/// Accelerometer 2 X-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_ACC2_XSCALE{"CAL_ACC2_XSCALE"};
/// Accelerometer 2 Y-axis offset [m/s^2] default 0.0
inline constexpr Parameter<float> CAL_ACC2_YOFF{"CAL_ACC2_YOFF"};
/// Accelerometer 2 Y-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_ACC2_YSCALE{"CAL_ACC2_YSCALE"};
/// Accelerometer 2 Z-axis offset [m/s^2] default 0.0
inline constexpr Parameter<float> CAL_ACC2_ZOFF{"CAL_ACC2_ZOFF"};
/// Accelerometer 2 Z-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_ACC2_ZSCALE{"CAL_ACC2_ZSCALE"};
/// Accelerometer 3 calibration device ID default 0
inline constexpr Parameter<int32_t> CAL_ACC3_ID{"CAL_ACC3_ID"};
/// Accelerometer 3 priority default -1
inline constexpr Parameter<int32_t> CAL_ACC3_PRIO{"CAL_ACC3_PRIO"};
/// Accelerometer 3 rotation relative to airframe min -1 max 40 default -1
inline constexpr Parameter<int32_t> CAL_ACC3_ROT{"CAL_ACC3_ROT"};
/// Accelerometer 3 X-axis offset [m/s^2] default 0.0
inline constexpr Parameter<float> CAL_ACC3_XOFF{"CAL_ACC3_XOFF"};
/// Accelerometer 3 X-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_ACC3_XSCALE{"CAL_ACC3_XSCALE"};
/// Accelerometer 3 Y-axis offset [m/s^2] default 0.0
inline constexpr Parameter<float> CAL_ACC3_YOFF{"CAL_ACC3_YOFF"};
/// Accelerometer 3 Y-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_ACC3_YSCALE{"CAL_ACC3_YSCALE"};
/// Accelerometer 3 Z-axis offset [m/s^2] default 0.0
inline constexpr Parameter<float> CAL_ACC3_ZOFF{"CAL_ACC3_ZOFF"};
/// Accelerometer 3 Z-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_ACC3_ZSCALE{"CAL_ACC3_ZSCALE"};
/// Airspeed sensor compensation model for the SDP3x default 0
inline constexpr Parameter<int32_t> CAL_AIR_CMODEL{"CAL_AIR_CMODEL"};
/// Airspeed sensor tube diameter [mm] min 1.5 max 100 default 1.5
inline constexpr Parameter<float> CAL_AIR_TUBED_MM{"CAL_AIR_TUBED_MM"};
/// Airspeed sensor tube length [m] min 0.01 max 2.0 default 0.2
inline constexpr Parameter<float> CAL_AIR_TUBELEN{"CAL_AIR_TUBELEN"};
/// Barometer 0 calibration device ID default 0
inline constexpr Parameter<int32_t> CAL_BARO0_ID{"CAL_BARO0_ID"};
/// Barometer 0 offset [Pa] default 0.0
inline constexpr Parameter<float> CAL_BARO0_OFF{"CAL_BARO0_OFF"};
/// Barometer 0 priority default -1
inline constexpr Parameter<int32_t> CAL_BARO0_PRIO{"CAL_BARO0_PRIO"};
/// Barometer 1 calibration device ID default 0
inline constexpr Parameter<int32_t> CAL_BARO1_ID{"CAL_BARO1_ID"};
/// Barometer 1 offset [Pa] default 0.0
inline constexpr Parameter<float> CAL_BARO1_OFF{"CAL_BARO1_OFF"};
/// Barometer 1 priority default -1
inline constexpr Parameter<int32_t> CAL_BARO1_PRIO{"CAL_BARO1_PRIO"};
/// Barometer 2 calibration device ID default 0
inline constexpr Parameter<int32_t> CAL_BARO2_ID{"CAL_BARO2_ID"};
/// Barometer 2 offset [Pa] default 0.0
inline constexpr Parameter<float> CAL_BARO2_OFF{"CAL_BARO2_OFF"};
/// Barometer 2 priority default -1
inline constexpr Parameter<int32_t> CAL_BARO2_PRIO{"CAL_BARO2_PRIO"};
/// Barometer 3 calibration device ID default 0
inline constexpr Parameter<int32_t> CAL_BARO3_ID{"CAL_BARO3_ID"};
/// Barometer 3 offset [Pa] default 0.0
inline constexpr Parameter<float> CAL_BARO3_OFF{"CAL_BARO3_OFF"};
/// Barometer 3 priority default -1
inline constexpr Parameter<int32_t> CAL_BARO3_PRIO{"CAL_BARO3_PRIO"};
/// Differential pressure sensor 0 calibration device ID default 0
inline constexpr Parameter<int32_t> CAL_DPRES0_ID{"CAL_DPRES0_ID"};
/// Differential pressure sensor 0 offset [Pa] default 0.0
inline constexpr Parameter<float> CAL_DPRES0_OFF{"CAL_DPRES0_OFF"};
/// Differential pressure sensor 1 calibration device ID default 0
inline constexpr Parameter<int32_t> CAL_DPRES1_ID{"CAL_DPRES1_ID"};
/// Differential pressure sensor 1 offset [Pa] default 0.0
inline constexpr Parameter<float> CAL_DPRES1_OFF{"CAL_DPRES1_OFF"};
/// Differential pressure sensor 2 calibration device ID default 0
inline constexpr Parameter<int32_t> CAL_DPRES2_ID{"CAL_DPRES2_ID"};
/// Differential pressure sensor 2 offset [Pa] default 0.0
inline constexpr Parameter<float> CAL_DPRES2_OFF{"CAL_DPRES2_OFF"};
/// Gyroscope 0 calibration device ID default 0
inline constexpr Parameter<int32_t> CAL_GYRO0_ID{"CAL_GYRO0_ID"};
/// Gyroscope 0 priority default -1
inline constexpr Parameter<int32_t> CAL_GYRO0_PRIO{"CAL_GYRO0_PRIO"};
/// Gyroscope 0 rotation relative to airframe min -1 max 40 default -1
inline constexpr Parameter<int32_t> CAL_GYRO0_ROT{"CAL_GYRO0_ROT"};
/// Gyroscope 0 X-axis offset [rad/s] default 0.0
inline constexpr Parameter<float> CAL_GYRO0_XOFF{"CAL_GYRO0_XOFF"};
/// Gyroscope 0 Y-axis offset [rad/s] default 0.0
inline constexpr Parameter<float> CAL_GYRO0_YOFF{"CAL_GYRO0_YOFF"};
/// Gyroscope 0 Z-axis offset [rad/s] default 0.0
inline constexpr Parameter<float> CAL_GYRO0_ZOFF{"CAL_GYRO0_ZOFF"};
/// Gyroscope 1 calibration device ID default 0
inline constexpr Parameter<int32_t> CAL_GYRO1_ID{"CAL_GYRO1_ID"};
/// Gyroscope 1 priority default -1
inline constexpr Parameter<int32_t> CAL_GYRO1_PRIO{"CAL_GYRO1_PRIO"};
/// Gyroscope 1 rotation relative to airframe min -1 max 40 default -1
inline constexpr Parameter<int32_t> CAL_GYRO1_ROT{"CAL_GYRO1_ROT"};
/// Gyroscope 1 X-axis offset [rad/s] default 0.0
inline constexpr Parameter<float> CAL_GYRO1_XOFF{"CAL_GYRO1_XOFF"};
/// Gyroscope 1 Y-axis offset [rad/s] default 0.0
inline constexpr Parameter<float> CAL_GYRO1_YOFF{"CAL_GYRO1_YOFF"};
/// Gyroscope 1 Z-axis offset [rad/s] default 0.0
inline constexpr Parameter<float> CAL_GYRO1_ZOFF{"CAL_GYRO1_ZOFF"};
/// Gyroscope 2 calibration device ID default 0
inline constexpr Parameter<int32_t> CAL_GYRO2_ID{"CAL_GYRO2_ID"};
/// Gyroscope 2 priority default -1
inline constexpr Parameter<int32_t> CAL_GYRO2_PRIO{"CAL_GYRO2_PRIO"};
/// Gyroscope 2 rotation relative to airframe min -1 max 40 default -1
inline constexpr Parameter<int32_t> CAL_GYRO2_ROT{"CAL_GYRO2_ROT"};
/// Gyroscope 2 X-axis offset [rad/s] default 0.0
inline constexpr Parameter<float> CAL_GYRO2_XOFF{"CAL_GYRO2_XOFF"};
/// Gyroscope 2 Y-axis offset [rad/s] default 0.0
inline constexpr Parameter<float> CAL_GYRO2_YOFF{"CAL_GYRO2_YOFF"};
/// Gyroscope 2 Z-axis offset [rad/s] default 0.0
inline constexpr Parameter<float> CAL_GYRO2_ZOFF{"CAL_GYRO2_ZOFF"};
/// Gyroscope 3 calibration device ID default 0
inline constexpr Parameter<int32_t> CAL_GYRO3_ID{"CAL_GYRO3_ID"};
/// Gyroscope 3 priority default -1
inline constexpr Parameter<int32_t> CAL_GYRO3_PRIO{"CAL_GYRO3_PRIO"};
/// Gyroscope 3 rotation relative to airframe min -1 max 40 default -1
inline constexpr Parameter<int32_t> CAL_GYRO3_ROT{"CAL_GYRO3_ROT"};
/// Gyroscope 3 X-axis offset [rad/s] default 0.0
inline constexpr Parameter<float> CAL_GYRO3_XOFF{"CAL_GYRO3_XOFF"};
/// Gyroscope 3 Y-axis offset [rad/s] default 0.0
inline constexpr Parameter<float> CAL_GYRO3_YOFF{"CAL_GYRO3_YOFF"};
/// Gyroscope 3 Z-axis offset [rad/s] default 0.0
inline constexpr Parameter<float> CAL_GYRO3_ZOFF{"CAL_GYRO3_ZOFF"};
/// Magnetometer 0 calibration device ID default 0
inline constexpr Parameter<int32_t> CAL_MAG0_ID{"CAL_MAG0_ID"};
/// Magnetometer 0 Custom Euler Pitch Angle [deg] min -180 max 180 default 0.0
inline constexpr Parameter<float> CAL_MAG0_PITCH{"CAL_MAG0_PITCH"};
/// Magnetometer 0 priority default -1
inline constexpr Parameter<int32_t> CAL_MAG0_PRIO{"CAL_MAG0_PRIO"};
/// Magnetometer 0 Custom Euler Roll Angle [deg] min -180 max 180 default 0.0
inline constexpr Parameter<float> CAL_MAG0_ROLL{"CAL_MAG0_ROLL"};
/// Magnetometer 0 rotation relative to airframe min -1 max 100 default -1
inline constexpr Parameter<int32_t> CAL_MAG0_ROT{"CAL_MAG0_ROT"};
/// Magnetometer 0 X Axis throttle compensation default 0.0
inline constexpr Parameter<float> CAL_MAG0_XCOMP{"CAL_MAG0_XCOMP"};
/// Magnetometer 0 X-axis off diagonal scale factor default 0.0
inline constexpr Parameter<float> CAL_MAG0_XODIAG{"CAL_MAG0_XODIAG"};
/// Magnetometer 0 X-axis offset [gauss] default 0.0
inline constexpr Parameter<float> CAL_MAG0_XOFF{"CAL_MAG0_XOFF"};
/// Magnetometer 0 X-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_MAG0_XSCALE{"CAL_MAG0_XSCALE"};
/// Magnetometer 0 Custom Euler Yaw Angle [deg] min -180 max 180 default 0.0
inline constexpr Parameter<float> CAL_MAG0_YAW{"CAL_MAG0_YAW"};
/// Magnetometer 0 Y Axis throttle compensation default 0.0
inline constexpr Parameter<float> CAL_MAG0_YCOMP{"CAL_MAG0_YCOMP"};
/// Magnetometer 0 Y-axis off diagonal scale factor default 0.0
inline constexpr Parameter<float> CAL_MAG0_YODIAG{"CAL_MAG0_YODIAG"};
/// Magnetometer 0 Y-axis offset [gauss] default 0.0
inline constexpr Parameter<float> CAL_MAG0_YOFF{"CAL_MAG0_YOFF"};
/// Magnetometer 0 Y-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_MAG0_YSCALE{"CAL_MAG0_YSCALE"};
/// Magnetometer 0 Z Axis throttle compensation default 0.0
inline constexpr Parameter<float> CAL_MAG0_ZCOMP{"CAL_MAG0_ZCOMP"};
/// Magnetometer 0 Z-axis off diagonal scale factor default 0.0
inline constexpr Parameter<float> CAL_MAG0_ZODIAG{"CAL_MAG0_ZODIAG"};
/// Magnetometer 0 Z-axis offset [gauss] default 0.0
inline constexpr Parameter<float> CAL_MAG0_ZOFF{"CAL_MAG0_ZOFF"};
/// Magnetometer 0 Z-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_MAG0_ZSCALE{"CAL_MAG0_ZSCALE"};
/// Magnetometer 1 calibration device ID default 0
inline constexpr Parameter<int32_t> CAL_MAG1_ID{"CAL_MAG1_ID"};
/// Magnetometer 1 Custom Euler Pitch Angle [deg] min -180 max 180 default 0.0
inline constexpr Parameter<float> CAL_MAG1_PITCH{"CAL_MAG1_PITCH"};
/// Magnetometer 1 priority default -1
inline constexpr Parameter<int32_t> CAL_MAG1_PRIO{"CAL_MAG1_PRIO"};
/// Magnetometer 1 Custom Euler Roll Angle [deg] min -180 max 180 default 0.0
inline constexpr Parameter<float> CAL_MAG1_ROLL{"CAL_MAG1_ROLL"};
/// Magnetometer 1 rotation relative to airframe min -1 max 100 default -1
inline constexpr Parameter<int32_t> CAL_MAG1_ROT{"CAL_MAG1_ROT"};
/// Magnetometer 1 X Axis throttle compensation default 0.0
inline constexpr Parameter<float> CAL_MAG1_XCOMP{"CAL_MAG1_XCOMP"};
/// Magnetometer 1 X-axis off diagonal scale factor default 0.0
inline constexpr Parameter<float> CAL_MAG1_XODIAG{"CAL_MAG1_XODIAG"};
/// Magnetometer 1 X-axis offset [gauss] default 0.0
inline constexpr Parameter<float> CAL_MAG1_XOFF{"CAL_MAG1_XOFF"};
/// Magnetometer 1 X-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_MAG1_XSCALE{"CAL_MAG1_XSCALE"};
/// Magnetometer 1 Custom Euler Yaw Angle [deg] min -180 max 180 default 0.0
inline constexpr Parameter<float> CAL_MAG1_YAW{"CAL_MAG1_YAW"};
/// Magnetometer 1 Y Axis throttle compensation default 0.0
inline constexpr Parameter<float> CAL_MAG1_YCOMP{"CAL_MAG1_YCOMP"};
/// Magnetometer 1 Y-axis off diagonal scale factor default 0.0
inline constexpr Parameter<float> CAL_MAG1_YODIAG{"CAL_MAG1_YODIAG"};
/// Magnetometer 1 Y-axis offset [gauss] default 0.0
inline constexpr Parameter<float> CAL_MAG1_YOFF{"CAL_MAG1_YOFF"};
/// Magnetometer 1 Y-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_MAG1_YSCALE{"CAL_MAG1_YSCALE"};
/// Magnetometer 1 Z Axis throttle compensation default 0.0
inline constexpr Parameter<float> CAL_MAG1_ZCOMP{"CAL_MAG1_ZCOMP"};
/// Magnetometer 1 Z-axis off diagonal scale factor default 0.0
inline constexpr Parameter<float> CAL_MAG1_ZODIAG{"CAL_MAG1_ZODIAG"};
/// Magnetometer 1 Z-axis offset [gauss] default 0.0
inline constexpr Parameter<float> CAL_MAG1_ZOFF{"CAL_MAG1_ZOFF"};
/// Magnetometer 1 Z-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_MAG1_ZSCALE{"CAL_MAG1_ZSCALE"};
/// Magnetometer 2 calibration device ID default 0
inline constexpr Parameter<int32_t> CAL_MAG2_ID{"CAL_MAG2_ID"};
/// Magnetometer 2 Custom Euler Pitch Angle [deg] min -180 max 180 default 0.0
inline constexpr Parameter<float> CAL_MAG2_PITCH{"CAL_MAG2_PITCH"};
/// Magnetometer 2 priority default -1
inline constexpr Parameter<int32_t> CAL_MAG2_PRIO{"CAL_MAG2_PRIO"};
/// Magnetometer 2 Custom Euler Roll Angle [deg] min -180 max 180 default 0.0
inline constexpr Parameter<float> CAL_MAG2_ROLL{"CAL_MAG2_ROLL"};
/// Magnetometer 2 rotation relative to airframe min -1 max 100 default -1
inline constexpr Parameter<int32_t> CAL_MAG2_ROT{"CAL_MAG2_ROT"};
/// Magnetometer 2 X Axis throttle compensation default 0.0
inline constexpr Parameter<float> CAL_MAG2_XCOMP{"CAL_MAG2_XCOMP"};
/// Magnetometer 2 X-axis off diagonal scale factor default 0.0
inline constexpr Parameter<float> CAL_MAG2_XODIAG{"CAL_MAG2_XODIAG"};
/// Magnetometer 2 X-axis offset [gauss] default 0.0
inline constexpr Parameter<float> CAL_MAG2_XOFF{"CAL_MAG2_XOFF"};
/// Magnetometer 2 X-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_MAG2_XSCALE{"CAL_MAG2_XSCALE"};
/// Magnetometer 2 Custom Euler Yaw Angle [deg] min -180 max 180 default 0.0
inline constexpr Parameter<float> CAL_MAG2_YAW{"CAL_MAG2_YAW"};
/// Magnetometer 2 Y Axis throttle compensation default 0.0
inline constexpr Parameter<float> CAL_MAG2_YCOMP{"CAL_MAG2_YCOMP"};
/// Magnetometer 2 Y-axis off diagonal scale factor default 0.0
inline constexpr Parameter<float> CAL_MAG2_YODIAG{"CAL_MAG2_YODIAG"};
/// Magnetometer 2 Y-axis offset [gauss] default 0.0
inline constexpr Parameter<float> CAL_MAG2_YOFF{"CAL_MAG2_YOFF"};
/// Magnetometer 2 Y-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_MAG2_YSCALE{"CAL_MAG2_YSCALE"};
/// Magnetometer 2 Z Axis throttle compensation default 0.0
inline constexpr Parameter<float> CAL_MAG2_ZCOMP{"CAL_MAG2_ZCOMP"};
/// Magnetometer 2 Z-axis off diagonal scale factor default 0.0
inline constexpr Parameter<float> CAL_MAG2_ZODIAG{"CAL_MAG2_ZODIAG"};
/// Magnetometer 2 Z-axis offset [gauss] default 0.0
inline constexpr Parameter<float> CAL_MAG2_ZOFF{"CAL_MAG2_ZOFF"};
/// Magnetometer 2 Z-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_MAG2_ZSCALE{"CAL_MAG2_ZSCALE"};
/// Magnetometer 3 calibration device ID default 0
inline constexpr Parameter<int32_t> CAL_MAG3_ID{"CAL_MAG3_ID"};
/// Magnetometer 3 Custom Euler Pitch Angle [deg] min -180 max 180 default 0.0
inline constexpr Parameter<float> CAL_MAG3_PITCH{"CAL_MAG3_PITCH"};
/// Magnetometer 3 priority default -1
inline constexpr Parameter<int32_t> CAL_MAG3_PRIO{"CAL_MAG3_PRIO"};
/// Magnetometer 3 Custom Euler Roll Angle [deg] min -180 max 180 default 0.0
inline constexpr Parameter<float> CAL_MAG3_ROLL{"CAL_MAG3_ROLL"};
/// Magnetometer 3 rotation relative to airframe min -1 max 100 default -1
inline constexpr Parameter<int32_t> CAL_MAG3_ROT{"CAL_MAG3_ROT"};
/// Magnetometer 3 X Axis throttle compensation default 0.0
inline constexpr Parameter<float> CAL_MAG3_XCOMP{"CAL_MAG3_XCOMP"};
/// Magnetometer 3 X-axis off diagonal scale factor default 0.0
inline constexpr Parameter<float> CAL_MAG3_XODIAG{"CAL_MAG3_XODIAG"};
/// Magnetometer 3 X-axis offset [gauss] default 0.0
inline constexpr Parameter<float> CAL_MAG3_XOFF{"CAL_MAG3_XOFF"};
/// Magnetometer 3 X-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_MAG3_XSCALE{"CAL_MAG3_XSCALE"};
/// Magnetometer 3 Custom Euler Yaw Angle [deg] min -180 max 180 default 0.0
inline constexpr Parameter<float> CAL_MAG3_YAW{"CAL_MAG3_YAW"};
/// Magnetometer 3 Y Axis throttle compensation default 0.0
inline constexpr Parameter<float> CAL_MAG3_YCOMP{"CAL_MAG3_YCOMP"};
/// Magnetometer 3 Y-axis off diagonal scale factor default 0.0
inline constexpr Parameter<float> CAL_MAG3_YODIAG{"CAL_MAG3_YODIAG"};
/// Magnetometer 3 Y-axis offset [gauss] default 0.0
inline constexpr Parameter<float> CAL_MAG3_YOFF{"CAL_MAG3_YOFF"};
/// Magnetometer 3 Y-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_MAG3_YSCALE{"CAL_MAG3_YSCALE"};
/// Magnetometer 3 Z Axis throttle compensation default 0.0
inline constexpr Parameter<float> CAL_MAG3_ZCOMP{"CAL_MAG3_ZCOMP"};
/// Magnetometer 3 Z-axis off diagonal scale factor default 0.0
inline constexpr Parameter<float> CAL_MAG3_ZODIAG{"CAL_MAG3_ZODIAG"};
/// Magnetometer 3 Z-axis offset [gauss] default 0.0
inline constexpr Parameter<float> CAL_MAG3_ZOFF{"CAL_MAG3_ZOFF"};
/// Magnetometer 3 Z-axis scaling factor min 0.1 max 3.0 default 1.0
inline constexpr Parameter<float> CAL_MAG3_ZSCALE{"CAL_MAG3_ZSCALE"};
/// Type of magnetometer compensation default 0
inline constexpr Parameter<int32_t> CAL_MAG_COMP_TYP{"CAL_MAG_COMP_TYP"};
/// For legacy QGC support only default 63
inline constexpr Parameter<int32_t> CAL_MAG_SIDES{"CAL_MAG_SIDES"};
/// Report captures to the ground station default 1
inline constexpr Parameter<int32_t> CAM_CAP_REPORT{"CAM_CAP_REPORT"};
/// Airframe selection default 0
inline constexpr Parameter<int32_t> CA_AIRFRAME{"CA_AIRFRAME"};
/// Control surface launch lock enabled min 0 max 255 default 0
inline constexpr Parameter<int32_t> CA_CS_LAUN_LK{"CA_CS_LAUN_LK"};
/// Motor failure handling mode default 0
inline constexpr Parameter<int32_t> CA_FAILURE_MODE{"CA_FAILURE_MODE"};
/// Collective pitch curve at position 0 min -1 max 1 default -0.05
inline constexpr Parameter<float> CA_HELI_PITCH_C0{"CA_HELI_PITCH_C0"};
/// Collective pitch curve at position 1 min -1 max 1 default 0.0725
inline constexpr Parameter<float> CA_HELI_PITCH_C1{"CA_HELI_PITCH_C1"};
/// Collective pitch curve at position 2 min -1 max 1 default 0.2
inline constexpr Parameter<float> CA_HELI_PITCH_C2{"CA_HELI_PITCH_C2"};
/// Collective pitch curve at position 3 min -1 max 1 default 0.325
inline constexpr Parameter<float> CA_HELI_PITCH_C3{"CA_HELI_PITCH_C3"};
/// Collective pitch curve at position 4 min -1 max 1 default 0.45
inline constexpr Parameter<float> CA_HELI_PITCH_C4{"CA_HELI_PITCH_C4"};
/// Integral gain for rpm control min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_HELI_RPM_I{"CA_HELI_RPM_I"};
/// Proportional gain for rpm control min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_HELI_RPM_P{"CA_HELI_RPM_P"};
/// Setpoint for main rotor rpm min 100 max 10000 default 1500
inline constexpr Parameter<float> CA_HELI_RPM_SP{"CA_HELI_RPM_SP"};
/// Throttle curve at position 0 min 0 max 1 default 1
inline constexpr Parameter<float> CA_HELI_THR_C0{"CA_HELI_THR_C0"};
/// Throttle curve at position 1 min 0 max 1 default 1
inline constexpr Parameter<float> CA_HELI_THR_C1{"CA_HELI_THR_C1"};
/// Throttle curve at position 2 min 0 max 1 default 1
inline constexpr Parameter<float> CA_HELI_THR_C2{"CA_HELI_THR_C2"};
/// Throttle curve at position 3 min 0 max 1 default 1
inline constexpr Parameter<float> CA_HELI_THR_C3{"CA_HELI_THR_C3"};
/// Throttle curve at position 4 min 0 max 1 default 1
inline constexpr Parameter<float> CA_HELI_THR_C4{"CA_HELI_THR_C4"};
/// Main rotor turns counter-clockwise default 0
inline constexpr Parameter<int32_t> CA_HELI_YAW_CCW{"CA_HELI_YAW_CCW"};
/// Offset for yaw compensation based on collective pitch min -2 max 2 default 0.0
inline constexpr Parameter<float> CA_HELI_YAW_CP_O{"CA_HELI_YAW_CP_O"};
/// Scale for yaw compensation based on collective pitch min -2 max 2 default 0.0
inline constexpr Parameter<float> CA_HELI_YAW_CP_S{"CA_HELI_YAW_CP_S"};
/// Scale for yaw compensation based on throttle min -2 max 2 default 0.0
inline constexpr Parameter<float> CA_HELI_YAW_TH_S{"CA_HELI_YAW_TH_S"};
/// Ice shedding cycle period [s] min 0.0 default 0.0
inline constexpr Parameter<float> CA_ICE_PERIOD{"CA_ICE_PERIOD"};
/// Throw angle of swashplate servo at maximum commands for linearization [deg] min 0 max 75 default 0.0
inline constexpr Parameter<float> CA_MAX_SVO_THROW{"CA_MAX_SVO_THROW"};
/// Control allocation method default 2
inline constexpr Parameter<int32_t> CA_METHOD{"CA_METHOD"};
/// Motor 0 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_R0_SLEW{"CA_R0_SLEW"};
/// Motor 10 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_R10_SLEW{"CA_R10_SLEW"};
/// Motor 11 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_R11_SLEW{"CA_R11_SLEW"};
/// Motor 1 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_R1_SLEW{"CA_R1_SLEW"};
/// Motor 2 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_R2_SLEW{"CA_R2_SLEW"};
/// Motor 3 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_R3_SLEW{"CA_R3_SLEW"};
/// Motor 4 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_R4_SLEW{"CA_R4_SLEW"};
/// Motor 5 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_R5_SLEW{"CA_R5_SLEW"};
/// Motor 6 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_R6_SLEW{"CA_R6_SLEW"};
/// Motor 7 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_R7_SLEW{"CA_R7_SLEW"};
/// Motor 8 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_R8_SLEW{"CA_R8_SLEW"};
/// Motor 9 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_R9_SLEW{"CA_R9_SLEW"};
/// Reverse thrust fraction for reversible motors min 0.1 max 1.0 default 0.4
inline constexpr Parameter<float> CA_REV_THR_FRAC{"CA_REV_THR_FRAC"};
/// Axis of rotor 0 thrust vector, X body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR0_AX{"CA_ROTOR0_AX"};
/// Axis of rotor 0 thrust vector, Y body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR0_AY{"CA_ROTOR0_AY"};
/// Axis of rotor 0 thrust vector, Z body axis component min -100 max 100 default -1.0
inline constexpr Parameter<float> CA_ROTOR0_AZ{"CA_ROTOR0_AZ"};
/// Thrust coefficient of rotor 0 min 0 max 100 default 6.5
inline constexpr Parameter<float> CA_ROTOR0_CT{"CA_ROTOR0_CT"};
/// Moment coefficient of rotor 0 min -1 max 1 default 0.05
inline constexpr Parameter<float> CA_ROTOR0_KM{"CA_ROTOR0_KM"};
/// Position of rotor 0 along X body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR0_PX{"CA_ROTOR0_PX"};
/// Position of rotor 0 along Y body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR0_PY{"CA_ROTOR0_PY"};
/// Position of rotor 0 along Z body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR0_PZ{"CA_ROTOR0_PZ"};
/// Rotor 0 tilt assignment default 0
inline constexpr Parameter<int32_t> CA_ROTOR0_TILT{"CA_ROTOR0_TILT"};
/// Axis of rotor 10 thrust vector, X body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR10_AX{"CA_ROTOR10_AX"};
/// Axis of rotor 10 thrust vector, Y body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR10_AY{"CA_ROTOR10_AY"};
/// Axis of rotor 10 thrust vector, Z body axis component min -100 max 100 default -1.0
inline constexpr Parameter<float> CA_ROTOR10_AZ{"CA_ROTOR10_AZ"};
/// Thrust coefficient of rotor 10 min 0 max 100 default 6.5
inline constexpr Parameter<float> CA_ROTOR10_CT{"CA_ROTOR10_CT"};
/// Moment coefficient of rotor 10 min -1 max 1 default 0.05
inline constexpr Parameter<float> CA_ROTOR10_KM{"CA_ROTOR10_KM"};
/// Position of rotor 10 along X body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR10_PX{"CA_ROTOR10_PX"};
/// Position of rotor 10 along Y body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR10_PY{"CA_ROTOR10_PY"};
/// Position of rotor 10 along Z body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR10_PZ{"CA_ROTOR10_PZ"};
/// Rotor 10 tilt assignment default 0
inline constexpr Parameter<int32_t> CA_ROTOR10_TILT{"CA_ROTOR10_TILT"};
/// Axis of rotor 11 thrust vector, X body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR11_AX{"CA_ROTOR11_AX"};
/// Axis of rotor 11 thrust vector, Y body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR11_AY{"CA_ROTOR11_AY"};
/// Axis of rotor 11 thrust vector, Z body axis component min -100 max 100 default -1.0
inline constexpr Parameter<float> CA_ROTOR11_AZ{"CA_ROTOR11_AZ"};
/// Thrust coefficient of rotor 11 min 0 max 100 default 6.5
inline constexpr Parameter<float> CA_ROTOR11_CT{"CA_ROTOR11_CT"};
/// Moment coefficient of rotor 11 min -1 max 1 default 0.05
inline constexpr Parameter<float> CA_ROTOR11_KM{"CA_ROTOR11_KM"};
/// Position of rotor 11 along X body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR11_PX{"CA_ROTOR11_PX"};
/// Position of rotor 11 along Y body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR11_PY{"CA_ROTOR11_PY"};
/// Position of rotor 11 along Z body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR11_PZ{"CA_ROTOR11_PZ"};
/// Rotor 11 tilt assignment default 0
inline constexpr Parameter<int32_t> CA_ROTOR11_TILT{"CA_ROTOR11_TILT"};
/// Axis of rotor 1 thrust vector, X body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR1_AX{"CA_ROTOR1_AX"};
/// Axis of rotor 1 thrust vector, Y body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR1_AY{"CA_ROTOR1_AY"};
/// Axis of rotor 1 thrust vector, Z body axis component min -100 max 100 default -1.0
inline constexpr Parameter<float> CA_ROTOR1_AZ{"CA_ROTOR1_AZ"};
/// Thrust coefficient of rotor 1 min 0 max 100 default 6.5
inline constexpr Parameter<float> CA_ROTOR1_CT{"CA_ROTOR1_CT"};
/// Moment coefficient of rotor 1 min -1 max 1 default 0.05
inline constexpr Parameter<float> CA_ROTOR1_KM{"CA_ROTOR1_KM"};
/// Position of rotor 1 along X body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR1_PX{"CA_ROTOR1_PX"};
/// Position of rotor 1 along Y body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR1_PY{"CA_ROTOR1_PY"};
/// Position of rotor 1 along Z body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR1_PZ{"CA_ROTOR1_PZ"};
/// Rotor 1 tilt assignment default 0
inline constexpr Parameter<int32_t> CA_ROTOR1_TILT{"CA_ROTOR1_TILT"};
/// Axis of rotor 2 thrust vector, X body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR2_AX{"CA_ROTOR2_AX"};
/// Axis of rotor 2 thrust vector, Y body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR2_AY{"CA_ROTOR2_AY"};
/// Axis of rotor 2 thrust vector, Z body axis component min -100 max 100 default -1.0
inline constexpr Parameter<float> CA_ROTOR2_AZ{"CA_ROTOR2_AZ"};
/// Thrust coefficient of rotor 2 min 0 max 100 default 6.5
inline constexpr Parameter<float> CA_ROTOR2_CT{"CA_ROTOR2_CT"};
/// Moment coefficient of rotor 2 min -1 max 1 default 0.05
inline constexpr Parameter<float> CA_ROTOR2_KM{"CA_ROTOR2_KM"};
/// Position of rotor 2 along X body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR2_PX{"CA_ROTOR2_PX"};
/// Position of rotor 2 along Y body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR2_PY{"CA_ROTOR2_PY"};
/// Position of rotor 2 along Z body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR2_PZ{"CA_ROTOR2_PZ"};
/// Rotor 2 tilt assignment default 0
inline constexpr Parameter<int32_t> CA_ROTOR2_TILT{"CA_ROTOR2_TILT"};
/// Axis of rotor 3 thrust vector, X body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR3_AX{"CA_ROTOR3_AX"};
/// Axis of rotor 3 thrust vector, Y body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR3_AY{"CA_ROTOR3_AY"};
/// Axis of rotor 3 thrust vector, Z body axis component min -100 max 100 default -1.0
inline constexpr Parameter<float> CA_ROTOR3_AZ{"CA_ROTOR3_AZ"};
/// Thrust coefficient of rotor 3 min 0 max 100 default 6.5
inline constexpr Parameter<float> CA_ROTOR3_CT{"CA_ROTOR3_CT"};
/// Moment coefficient of rotor 3 min -1 max 1 default 0.05
inline constexpr Parameter<float> CA_ROTOR3_KM{"CA_ROTOR3_KM"};
/// Position of rotor 3 along X body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR3_PX{"CA_ROTOR3_PX"};
/// Position of rotor 3 along Y body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR3_PY{"CA_ROTOR3_PY"};
/// Position of rotor 3 along Z body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR3_PZ{"CA_ROTOR3_PZ"};
/// Rotor 3 tilt assignment default 0
inline constexpr Parameter<int32_t> CA_ROTOR3_TILT{"CA_ROTOR3_TILT"};
/// Axis of rotor 4 thrust vector, X body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR4_AX{"CA_ROTOR4_AX"};
/// Axis of rotor 4 thrust vector, Y body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR4_AY{"CA_ROTOR4_AY"};
/// Axis of rotor 4 thrust vector, Z body axis component min -100 max 100 default -1.0
inline constexpr Parameter<float> CA_ROTOR4_AZ{"CA_ROTOR4_AZ"};
/// Thrust coefficient of rotor 4 min 0 max 100 default 6.5
inline constexpr Parameter<float> CA_ROTOR4_CT{"CA_ROTOR4_CT"};
/// Moment coefficient of rotor 4 min -1 max 1 default 0.05
inline constexpr Parameter<float> CA_ROTOR4_KM{"CA_ROTOR4_KM"};
/// Position of rotor 4 along X body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR4_PX{"CA_ROTOR4_PX"};
/// Position of rotor 4 along Y body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR4_PY{"CA_ROTOR4_PY"};
/// Position of rotor 4 along Z body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR4_PZ{"CA_ROTOR4_PZ"};
/// Rotor 4 tilt assignment default 0
inline constexpr Parameter<int32_t> CA_ROTOR4_TILT{"CA_ROTOR4_TILT"};
/// Axis of rotor 5 thrust vector, X body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR5_AX{"CA_ROTOR5_AX"};
/// Axis of rotor 5 thrust vector, Y body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR5_AY{"CA_ROTOR5_AY"};
/// Axis of rotor 5 thrust vector, Z body axis component min -100 max 100 default -1.0
inline constexpr Parameter<float> CA_ROTOR5_AZ{"CA_ROTOR5_AZ"};
/// Thrust coefficient of rotor 5 min 0 max 100 default 6.5
inline constexpr Parameter<float> CA_ROTOR5_CT{"CA_ROTOR5_CT"};
/// Moment coefficient of rotor 5 min -1 max 1 default 0.05
inline constexpr Parameter<float> CA_ROTOR5_KM{"CA_ROTOR5_KM"};
/// Position of rotor 5 along X body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR5_PX{"CA_ROTOR5_PX"};
/// Position of rotor 5 along Y body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR5_PY{"CA_ROTOR5_PY"};
/// Position of rotor 5 along Z body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR5_PZ{"CA_ROTOR5_PZ"};
/// Rotor 5 tilt assignment default 0
inline constexpr Parameter<int32_t> CA_ROTOR5_TILT{"CA_ROTOR5_TILT"};
/// Axis of rotor 6 thrust vector, X body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR6_AX{"CA_ROTOR6_AX"};
/// Axis of rotor 6 thrust vector, Y body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR6_AY{"CA_ROTOR6_AY"};
/// Axis of rotor 6 thrust vector, Z body axis component min -100 max 100 default -1.0
inline constexpr Parameter<float> CA_ROTOR6_AZ{"CA_ROTOR6_AZ"};
/// Thrust coefficient of rotor 6 min 0 max 100 default 6.5
inline constexpr Parameter<float> CA_ROTOR6_CT{"CA_ROTOR6_CT"};
/// Moment coefficient of rotor 6 min -1 max 1 default 0.05
inline constexpr Parameter<float> CA_ROTOR6_KM{"CA_ROTOR6_KM"};
/// Position of rotor 6 along X body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR6_PX{"CA_ROTOR6_PX"};
/// Position of rotor 6 along Y body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR6_PY{"CA_ROTOR6_PY"};
/// Position of rotor 6 along Z body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR6_PZ{"CA_ROTOR6_PZ"};
/// Rotor 6 tilt assignment default 0
inline constexpr Parameter<int32_t> CA_ROTOR6_TILT{"CA_ROTOR6_TILT"};
/// Axis of rotor 7 thrust vector, X body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR7_AX{"CA_ROTOR7_AX"};
/// Axis of rotor 7 thrust vector, Y body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR7_AY{"CA_ROTOR7_AY"};
/// Axis of rotor 7 thrust vector, Z body axis component min -100 max 100 default -1.0
inline constexpr Parameter<float> CA_ROTOR7_AZ{"CA_ROTOR7_AZ"};
/// Thrust coefficient of rotor 7 min 0 max 100 default 6.5
inline constexpr Parameter<float> CA_ROTOR7_CT{"CA_ROTOR7_CT"};
/// Moment coefficient of rotor 7 min -1 max 1 default 0.05
inline constexpr Parameter<float> CA_ROTOR7_KM{"CA_ROTOR7_KM"};
/// Position of rotor 7 along X body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR7_PX{"CA_ROTOR7_PX"};
/// Position of rotor 7 along Y body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR7_PY{"CA_ROTOR7_PY"};
/// Position of rotor 7 along Z body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR7_PZ{"CA_ROTOR7_PZ"};
/// Rotor 7 tilt assignment default 0
inline constexpr Parameter<int32_t> CA_ROTOR7_TILT{"CA_ROTOR7_TILT"};
/// Axis of rotor 8 thrust vector, X body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR8_AX{"CA_ROTOR8_AX"};
/// Axis of rotor 8 thrust vector, Y body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR8_AY{"CA_ROTOR8_AY"};
/// Axis of rotor 8 thrust vector, Z body axis component min -100 max 100 default -1.0
inline constexpr Parameter<float> CA_ROTOR8_AZ{"CA_ROTOR8_AZ"};
/// Thrust coefficient of rotor 8 min 0 max 100 default 6.5
inline constexpr Parameter<float> CA_ROTOR8_CT{"CA_ROTOR8_CT"};
/// Moment coefficient of rotor 8 min -1 max 1 default 0.05
inline constexpr Parameter<float> CA_ROTOR8_KM{"CA_ROTOR8_KM"};
/// Position of rotor 8 along X body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR8_PX{"CA_ROTOR8_PX"};
/// Position of rotor 8 along Y body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR8_PY{"CA_ROTOR8_PY"};
/// Position of rotor 8 along Z body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR8_PZ{"CA_ROTOR8_PZ"};
/// Rotor 8 tilt assignment default 0
inline constexpr Parameter<int32_t> CA_ROTOR8_TILT{"CA_ROTOR8_TILT"};
/// Axis of rotor 9 thrust vector, X body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR9_AX{"CA_ROTOR9_AX"};
/// Axis of rotor 9 thrust vector, Y body axis component min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR9_AY{"CA_ROTOR9_AY"};
/// Axis of rotor 9 thrust vector, Z body axis component min -100 max 100 default -1.0
inline constexpr Parameter<float> CA_ROTOR9_AZ{"CA_ROTOR9_AZ"};
/// Thrust coefficient of rotor 9 min 0 max 100 default 6.5
inline constexpr Parameter<float> CA_ROTOR9_CT{"CA_ROTOR9_CT"};
/// Moment coefficient of rotor 9 min -1 max 1 default 0.05
inline constexpr Parameter<float> CA_ROTOR9_KM{"CA_ROTOR9_KM"};
/// Position of rotor 9 along X body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR9_PX{"CA_ROTOR9_PX"};
/// Position of rotor 9 along Y body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR9_PY{"CA_ROTOR9_PY"};
/// Position of rotor 9 along Z body axis relative to center of gravity [m] min -100 max 100 default 0.0
inline constexpr Parameter<float> CA_ROTOR9_PZ{"CA_ROTOR9_PZ"};
/// Rotor 9 tilt assignment default 0
inline constexpr Parameter<int32_t> CA_ROTOR9_TILT{"CA_ROTOR9_TILT"};
/// Total number of rotors default 0
inline constexpr Parameter<int32_t> CA_ROTOR_COUNT{"CA_ROTOR_COUNT"};
/// Bidirectional/Reversible motors min 0 max 4095 default 0
inline constexpr Parameter<int32_t> CA_R_REV{"CA_R_REV"};
/// Angle for swash plate servo 0 [deg] min 0 max 360 default 0
inline constexpr Parameter<float> CA_SP0_ANG0{"CA_SP0_ANG0"};
/// Angle for swash plate servo 1 [deg] min 0 max 360 default 140
inline constexpr Parameter<float> CA_SP0_ANG1{"CA_SP0_ANG1"};
/// Angle for swash plate servo 2 [deg] min 0 max 360 default 220
inline constexpr Parameter<float> CA_SP0_ANG2{"CA_SP0_ANG2"};
/// Angle for swash plate servo 3 [deg] min 0 max 360 default 0
inline constexpr Parameter<float> CA_SP0_ANG3{"CA_SP0_ANG3"};
/// Arm length for swash plate servo 0 min 0 max 10 default 1.0
inline constexpr Parameter<float> CA_SP0_ARM_L0{"CA_SP0_ARM_L0"};
/// Arm length for swash plate servo 1 min 0 max 10 default 1.0
inline constexpr Parameter<float> CA_SP0_ARM_L1{"CA_SP0_ARM_L1"};
/// Arm length for swash plate servo 2 min 0 max 10 default 1.0
inline constexpr Parameter<float> CA_SP0_ARM_L2{"CA_SP0_ARM_L2"};
/// Arm length for swash plate servo 3 min 0 max 10 default 1.0
inline constexpr Parameter<float> CA_SP0_ARM_L3{"CA_SP0_ARM_L3"};
/// Number of swash plates servos default 3
inline constexpr Parameter<int32_t> CA_SP0_COUNT{"CA_SP0_COUNT"};
/// Servo 0 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_SV0_SLEW{"CA_SV0_SLEW"};
/// Servo 10 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_SV10_SLEW{"CA_SV10_SLEW"};
/// Servo 11 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_SV11_SLEW{"CA_SV11_SLEW"};
/// Servo 12 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_SV12_SLEW{"CA_SV12_SLEW"};
/// Servo 13 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_SV13_SLEW{"CA_SV13_SLEW"};
/// Servo 14 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_SV14_SLEW{"CA_SV14_SLEW"};
/// Servo 1 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_SV1_SLEW{"CA_SV1_SLEW"};
/// Servo 2 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_SV2_SLEW{"CA_SV2_SLEW"};
/// Servo 3 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_SV3_SLEW{"CA_SV3_SLEW"};
/// Servo 4 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_SV4_SLEW{"CA_SV4_SLEW"};
/// Servo 5 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_SV5_SLEW{"CA_SV5_SLEW"};
/// Servo 6 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_SV6_SLEW{"CA_SV6_SLEW"};
/// Servo 7 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_SV7_SLEW{"CA_SV7_SLEW"};
/// Servo 8 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_SV8_SLEW{"CA_SV8_SLEW"};
/// Servo 9 slew rate limit [s] min 0 max 10 default 0.0
inline constexpr Parameter<float> CA_SV9_SLEW{"CA_SV9_SLEW"};
/// Control Surface 0 configuration as flap min -1.0 max 1.0 default 0
inline constexpr Parameter<float> CA_SV_CS0_FLAP{"CA_SV_CS0_FLAP"};
/// Control Surface 0 configuration as spoiler min -1.0 max 1.0 default 0
inline constexpr Parameter<float> CA_SV_CS0_SPOIL{"CA_SV_CS0_SPOIL"};
/// Control Surface 0 trim min -1.0 max 1.0 default 0.0
inline constexpr Parameter<float> CA_SV_CS0_TRIM{"CA_SV_CS0_TRIM"};
/// Control Surface 0 pitch torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS0_TRQ_P{"CA_SV_CS0_TRQ_P"};
/// Control Surface 0 roll torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS0_TRQ_R{"CA_SV_CS0_TRQ_R"};
/// Control Surface 0 yaw torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS0_TRQ_Y{"CA_SV_CS0_TRQ_Y"};
/// Control Surface 0 type default 0
inline constexpr Parameter<int32_t> CA_SV_CS0_TYPE{"CA_SV_CS0_TYPE"};
/// Control Surface 1 configuration as flap min -1.0 max 1.0 default 0
inline constexpr Parameter<float> CA_SV_CS1_FLAP{"CA_SV_CS1_FLAP"};
/// Control Surface 1 configuration as spoiler min -1.0 max 1.0 default 0
inline constexpr Parameter<float> CA_SV_CS1_SPOIL{"CA_SV_CS1_SPOIL"};
/// Control Surface 1 trim min -1.0 max 1.0 default 0.0
inline constexpr Parameter<float> CA_SV_CS1_TRIM{"CA_SV_CS1_TRIM"};
/// Control Surface 1 pitch torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS1_TRQ_P{"CA_SV_CS1_TRQ_P"};
/// Control Surface 1 roll torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS1_TRQ_R{"CA_SV_CS1_TRQ_R"};
/// Control Surface 1 yaw torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS1_TRQ_Y{"CA_SV_CS1_TRQ_Y"};
/// Control Surface 1 type default 0
inline constexpr Parameter<int32_t> CA_SV_CS1_TYPE{"CA_SV_CS1_TYPE"};
/// Control Surface 2 configuration as flap min -1.0 max 1.0 default 0
inline constexpr Parameter<float> CA_SV_CS2_FLAP{"CA_SV_CS2_FLAP"};
/// Control Surface 2 configuration as spoiler min -1.0 max 1.0 default 0
inline constexpr Parameter<float> CA_SV_CS2_SPOIL{"CA_SV_CS2_SPOIL"};
/// Control Surface 2 trim min -1.0 max 1.0 default 0.0
inline constexpr Parameter<float> CA_SV_CS2_TRIM{"CA_SV_CS2_TRIM"};
/// Control Surface 2 pitch torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS2_TRQ_P{"CA_SV_CS2_TRQ_P"};
/// Control Surface 2 roll torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS2_TRQ_R{"CA_SV_CS2_TRQ_R"};
/// Control Surface 2 yaw torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS2_TRQ_Y{"CA_SV_CS2_TRQ_Y"};
/// Control Surface 2 type default 0
inline constexpr Parameter<int32_t> CA_SV_CS2_TYPE{"CA_SV_CS2_TYPE"};
/// Control Surface 3 configuration as flap min -1.0 max 1.0 default 0
inline constexpr Parameter<float> CA_SV_CS3_FLAP{"CA_SV_CS3_FLAP"};
/// Control Surface 3 configuration as spoiler min -1.0 max 1.0 default 0
inline constexpr Parameter<float> CA_SV_CS3_SPOIL{"CA_SV_CS3_SPOIL"};
/// Control Surface 3 trim min -1.0 max 1.0 default 0.0
inline constexpr Parameter<float> CA_SV_CS3_TRIM{"CA_SV_CS3_TRIM"};
/// Control Surface 3 pitch torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS3_TRQ_P{"CA_SV_CS3_TRQ_P"};
/// Control Surface 3 roll torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS3_TRQ_R{"CA_SV_CS3_TRQ_R"};
/// Control Surface 3 yaw torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS3_TRQ_Y{"CA_SV_CS3_TRQ_Y"};
/// Control Surface 3 type default 0
inline constexpr Parameter<int32_t> CA_SV_CS3_TYPE{"CA_SV_CS3_TYPE"};
/// Control Surface 4 configuration as flap min -1.0 max 1.0 default 0
inline constexpr Parameter<float> CA_SV_CS4_FLAP{"CA_SV_CS4_FLAP"};
/// Control Surface 4 configuration as spoiler min -1.0 max 1.0 default 0
inline constexpr Parameter<float> CA_SV_CS4_SPOIL{"CA_SV_CS4_SPOIL"};
/// Control Surface 4 trim min -1.0 max 1.0 default 0.0
inline constexpr Parameter<float> CA_SV_CS4_TRIM{"CA_SV_CS4_TRIM"};
/// Control Surface 4 pitch torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS4_TRQ_P{"CA_SV_CS4_TRQ_P"};
/// Control Surface 4 roll torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS4_TRQ_R{"CA_SV_CS4_TRQ_R"};
/// Control Surface 4 yaw torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS4_TRQ_Y{"CA_SV_CS4_TRQ_Y"};
/// Control Surface 4 type default 0
inline constexpr Parameter<int32_t> CA_SV_CS4_TYPE{"CA_SV_CS4_TYPE"};
/// Control Surface 5 configuration as flap min -1.0 max 1.0 default 0
inline constexpr Parameter<float> CA_SV_CS5_FLAP{"CA_SV_CS5_FLAP"};
/// Control Surface 5 configuration as spoiler min -1.0 max 1.0 default 0
inline constexpr Parameter<float> CA_SV_CS5_SPOIL{"CA_SV_CS5_SPOIL"};
/// Control Surface 5 trim min -1.0 max 1.0 default 0.0
inline constexpr Parameter<float> CA_SV_CS5_TRIM{"CA_SV_CS5_TRIM"};
/// Control Surface 5 pitch torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS5_TRQ_P{"CA_SV_CS5_TRQ_P"};
/// Control Surface 5 roll torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS5_TRQ_R{"CA_SV_CS5_TRQ_R"};
/// Control Surface 5 yaw torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS5_TRQ_Y{"CA_SV_CS5_TRQ_Y"};
/// Control Surface 5 type default 0
inline constexpr Parameter<int32_t> CA_SV_CS5_TYPE{"CA_SV_CS5_TYPE"};
/// Control Surface 6 configuration as flap min -1.0 max 1.0 default 0
inline constexpr Parameter<float> CA_SV_CS6_FLAP{"CA_SV_CS6_FLAP"};
/// Control Surface 6 configuration as spoiler min -1.0 max 1.0 default 0
inline constexpr Parameter<float> CA_SV_CS6_SPOIL{"CA_SV_CS6_SPOIL"};
/// Control Surface 6 trim min -1.0 max 1.0 default 0.0
inline constexpr Parameter<float> CA_SV_CS6_TRIM{"CA_SV_CS6_TRIM"};
/// Control Surface 6 pitch torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS6_TRQ_P{"CA_SV_CS6_TRQ_P"};
/// Control Surface 6 roll torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS6_TRQ_R{"CA_SV_CS6_TRQ_R"};
/// Control Surface 6 yaw torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS6_TRQ_Y{"CA_SV_CS6_TRQ_Y"};
/// Control Surface 6 type default 0
inline constexpr Parameter<int32_t> CA_SV_CS6_TYPE{"CA_SV_CS6_TYPE"};
/// Control Surface 7 configuration as flap min -1.0 max 1.0 default 0
inline constexpr Parameter<float> CA_SV_CS7_FLAP{"CA_SV_CS7_FLAP"};
/// Control Surface 7 configuration as spoiler min -1.0 max 1.0 default 0
inline constexpr Parameter<float> CA_SV_CS7_SPOIL{"CA_SV_CS7_SPOIL"};
/// Control Surface 7 trim min -1.0 max 1.0 default 0.0
inline constexpr Parameter<float> CA_SV_CS7_TRIM{"CA_SV_CS7_TRIM"};
/// Control Surface 7 pitch torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS7_TRQ_P{"CA_SV_CS7_TRQ_P"};
/// Control Surface 7 roll torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS7_TRQ_R{"CA_SV_CS7_TRQ_R"};
/// Control Surface 7 yaw torque scaling default 0.0
inline constexpr Parameter<float> CA_SV_CS7_TRQ_Y{"CA_SV_CS7_TRQ_Y"};
/// Control Surface 7 type default 0
inline constexpr Parameter<int32_t> CA_SV_CS7_TYPE{"CA_SV_CS7_TYPE"};
/// Total number of Control Surfaces default 0
inline constexpr Parameter<int32_t> CA_SV_CS_COUNT{"CA_SV_CS_COUNT"};
/// Control Surface slew rate for normalized flaps setpoint min 0.0 max 5.0 default 0.5
inline constexpr Parameter<float> CA_SV_FLAP_SLEW{"CA_SV_FLAP_SLEW"};
/// Tilt 0 is used for control default 1
inline constexpr Parameter<int32_t> CA_SV_TL0_CT{"CA_SV_TL0_CT"};
/// Tilt Servo 0 Tilt Angle at Maximum [deg] min -90.0 max 90.0 default 90.0
inline constexpr Parameter<float> CA_SV_TL0_MAXA{"CA_SV_TL0_MAXA"};
/// Tilt Servo 0 Tilt Angle at Minimum [deg] min -90.0 max 90.0 default 0.0
inline constexpr Parameter<float> CA_SV_TL0_MINA{"CA_SV_TL0_MINA"};
/// Tilt Servo 0 Tilt Direction min 0 max 359 default 0
inline constexpr Parameter<int32_t> CA_SV_TL0_TD{"CA_SV_TL0_TD"};
/// Tilt 1 is used for control default 1
inline constexpr Parameter<int32_t> CA_SV_TL1_CT{"CA_SV_TL1_CT"};
/// Tilt Servo 1 Tilt Angle at Maximum [deg] min -90.0 max 90.0 default 90.0
inline constexpr Parameter<float> CA_SV_TL1_MAXA{"CA_SV_TL1_MAXA"};
/// Tilt Servo 1 Tilt Angle at Minimum [deg] min -90.0 max 90.0 default 0.0
inline constexpr Parameter<float> CA_SV_TL1_MINA{"CA_SV_TL1_MINA"};
/// Tilt Servo 1 Tilt Direction min 0 max 359 default 0
inline constexpr Parameter<int32_t> CA_SV_TL1_TD{"CA_SV_TL1_TD"};
/// Tilt 2 is used for control default 1
inline constexpr Parameter<int32_t> CA_SV_TL2_CT{"CA_SV_TL2_CT"};
/// Tilt Servo 2 Tilt Angle at Maximum [deg] min -90.0 max 90.0 default 90.0
inline constexpr Parameter<float> CA_SV_TL2_MAXA{"CA_SV_TL2_MAXA"};
/// Tilt Servo 2 Tilt Angle at Minimum [deg] min -90.0 max 90.0 default 0.0
inline constexpr Parameter<float> CA_SV_TL2_MINA{"CA_SV_TL2_MINA"};
/// Tilt Servo 2 Tilt Direction min 0 max 359 default 0
inline constexpr Parameter<int32_t> CA_SV_TL2_TD{"CA_SV_TL2_TD"};
/// Tilt 3 is used for control default 1
inline constexpr Parameter<int32_t> CA_SV_TL3_CT{"CA_SV_TL3_CT"};
/// Tilt Servo 3 Tilt Angle at Maximum [deg] min -90.0 max 90.0 default 90.0
inline constexpr Parameter<float> CA_SV_TL3_MAXA{"CA_SV_TL3_MAXA"};
/// Tilt Servo 3 Tilt Angle at Minimum [deg] min -90.0 max 90.0 default 0.0
inline constexpr Parameter<float> CA_SV_TL3_MINA{"CA_SV_TL3_MINA"};
/// Tilt Servo 3 Tilt Direction min 0 max 359 default 0
inline constexpr Parameter<int32_t> CA_SV_TL3_TD{"CA_SV_TL3_TD"};
/// Total number of Tilt Servos default 0
inline constexpr Parameter<int32_t> CA_SV_TL_COUNT{"CA_SV_TL_COUNT"};
/// Thrust vectoring trim rotor speed [rpm] min 0 max 100000 default 0
inline constexpr Parameter<float> CA_TVC_RPM_TRIM{"CA_TVC_RPM_TRIM"};
/// Circuit breaker for battery checks min 0 max 284953 default 0
inline constexpr Parameter<int32_t> CBRK_BAT_CHK{"CBRK_BAT_CHK"};
/// Circuit breaker for disabling buzzer min 0 max 782097 default 0
inline constexpr Parameter<int32_t> CBRK_BUZZER{"CBRK_BUZZER"};
/// Circuit breaker for flight termination min 0 max 121212 default 121212
inline constexpr Parameter<int32_t> CBRK_FLIGHTTERM{"CBRK_FLIGHTTERM"};
/// Circuit breaker for power supply check min 0 max 894281 default 0
inline constexpr Parameter<int32_t> CBRK_SUPPLY_CHK{"CBRK_SUPPLY_CHK"};
/// Circuit breaker for UAVCAN firmware update arming check min 0 max 5318008 default 0
inline constexpr Parameter<int32_t> CBRK_UAVCAN_FW{"CBRK_UAVCAN_FW"};
/// Circuit breaker for USB link check min 0 max 197848 default 197848
inline constexpr Parameter<int32_t> CBRK_USB_CHK{"CBRK_USB_CHK"};
/// Circuit breaker for arming in fixed-wing mode check min 0 max 159753 default 0
inline constexpr Parameter<int32_t> CBRK_VTOLARMING{"CBRK_VTOLARMING"};
/// Set the actuator failure failsafe mode default 0
inline constexpr Parameter<int32_t> COM_ACT_FAIL_ACT{"COM_ACT_FAIL_ACT"};
/// Flag to allow arming default 1
inline constexpr Parameter<int32_t> COM_ARMABLE{"COM_ARMABLE"};
/// Arm authorizer system id default 10
inline constexpr Parameter<int32_t> COM_ARM_AUTH_ID{"COM_ARM_AUTH_ID"};
/// Arm authorization method default 0
inline constexpr Parameter<int32_t> COM_ARM_AUTH_MET{"COM_ARM_AUTH_MET"};
/// Require arm authorization to arm default 0
inline constexpr Parameter<int32_t> COM_ARM_AUTH_REQ{"COM_ARM_AUTH_REQ"};
/// Arm authorization timeout [s] default 1
inline constexpr Parameter<float> COM_ARM_AUTH_TO{"COM_ARM_AUTH_TO"};
/// Minimum battery level for arming [norm] min -1 max 0.9 default -1.0
inline constexpr Parameter<float> COM_ARM_BAT_MIN{"COM_ARM_BAT_MIN"};
/// Enable checks on ESCs that report telemetry default 0
inline constexpr Parameter<int32_t> COM_ARM_CHK_ESCS{"COM_ARM_CHK_ESCS"};
/// Enable FMU SD card hardfault / watchdog detection check default 1
inline constexpr Parameter<int32_t> COM_ARM_HFLT_CHK{"COM_ARM_HFLT_CHK"};
/// Max accelerometer inconsistency for arming [m/s^2] min 0.1 max 1.0 default 0.7
inline constexpr Parameter<float> COM_ARM_IMU_ACC{"COM_ARM_IMU_ACC"};
/// Max rate gyro inconsistency for arming [rad/s] min 0.02 max 0.3 default 0.25
inline constexpr Parameter<float> COM_ARM_IMU_GYR{"COM_ARM_IMU_GYR"};
/// Max magnetic field inconsistency for arming [deg] min 3 max 180 default 60
inline constexpr Parameter<int32_t> COM_ARM_MAG_ANG{"COM_ARM_MAG_ANG"};
/// Enable mag strength preflight check default 2
inline constexpr Parameter<int32_t> COM_ARM_MAG_STR{"COM_ARM_MAG_STR"};
/// Require valid mission to arm default 0
inline constexpr Parameter<int32_t> COM_ARM_MIS_REQ{"COM_ARM_MIS_REQ"};
/// Open Drone ID system check and in-flight failsafe default 0
inline constexpr Parameter<int32_t> COM_ARM_ODID{"COM_ARM_ODID"};
/// Arm automatically on boot default 0
inline constexpr Parameter<int32_t> COM_ARM_ON_BOOT{"COM_ARM_ON_BOOT"};
/// Require a Return destination to arm default 1
inline constexpr Parameter<int32_t> COM_ARM_RTL_REQ{"COM_ARM_RTL_REQ"};
/// Arm switch is a momentary button default 0
inline constexpr Parameter<int32_t> COM_ARM_SWISBTN{"COM_ARM_SWISBTN"};
/// Arming without GNSS configuration default 1
inline constexpr Parameter<int32_t> COM_ARM_WO_GPS{"COM_ARM_WO_GPS"};
/// Companion computer high-temperature warning threshold [celcius] min -1 max 127 default 80.0
inline constexpr Parameter<float> COM_CC_TEMP_WARN{"COM_CC_TEMP_WARN"};
/// Maximum allowed CPU load to still arm [%] min -1 max 100 default 95.0
inline constexpr Parameter<float> COM_CPU_MAX{"COM_CPU_MAX"};
/// Time-out for auto disarm after landing [s] default 2.0
inline constexpr Parameter<float> COM_DISARM_LAND{"COM_DISARM_LAND"};
/// Time-out for auto disarm if not taking off [s] default 10.0
inline constexpr Parameter<float> COM_DISARM_PRFLT{"COM_DISARM_PRFLT"};
/// Datalink loss exceptions min 0 max 31 default 0
inline constexpr Parameter<int32_t> COM_DLL_EXCEPT{"COM_DLL_EXCEPT"};
/// GCS connection loss time threshold [s] min 5 max 300 default 10
inline constexpr Parameter<int32_t> COM_DL_LOSS_T{"COM_DL_LOSS_T"};
/// Delay between failsafe condition triggered and failsafe reaction [s] min 0.0 max 25.0 default 5.0
inline constexpr Parameter<float> COM_FAIL_ACT_T{"COM_FAIL_ACT_T"};
/// Next flight UUID min 0 default 0
inline constexpr Parameter<int32_t> COM_FLIGHT_UUID{"COM_FLIGHT_UUID"};
/// Mode slot 1 default -1
inline constexpr Parameter<int32_t> COM_FLTMODE1{"COM_FLTMODE1"};
/// Mode slot 2 default -1
inline constexpr Parameter<int32_t> COM_FLTMODE2{"COM_FLTMODE2"};
/// Mode slot 3 default -1
inline constexpr Parameter<int32_t> COM_FLTMODE3{"COM_FLTMODE3"};
/// Mode slot 4 default -1
inline constexpr Parameter<int32_t> COM_FLTMODE4{"COM_FLTMODE4"};
/// Mode slot 5 default -1
inline constexpr Parameter<int32_t> COM_FLTMODE5{"COM_FLTMODE5"};
/// Mode slot 6 default -1
inline constexpr Parameter<int32_t> COM_FLTMODE6{"COM_FLTMODE6"};
/// Flight mode on boot default 4
inline constexpr Parameter<int32_t> COM_FLTMODE_BOOT{"COM_FLTMODE_BOOT"};
/// Maximum allowed flight time [s] min -1 default -1
inline constexpr Parameter<int32_t> COM_FLT_TIME_MAX{"COM_FLT_TIME_MAX"};
/// Re-enable safety when the vehicle disarms default 0
inline constexpr Parameter<int32_t> COM_FORCE_SAFETY{"COM_FORCE_SAFETY"};
/// GNSS loss failsafe mode default 0
inline constexpr Parameter<int32_t> COM_GNSSLOSS_ACT{"COM_GNSSLOSS_ACT"};
/// Maximum horizontal disagreement between GNSS receivers [m] min 0.1 max 20.0 default 5.0
inline constexpr Parameter<float> COM_GNSS_H_MAX{"COM_GNSS_H_MAX"};
/// Maximum vertical disagreement between GNSS receivers [m] min 0.1 max 20.0 default 10.0
inline constexpr Parameter<float> COM_GNSS_V_MAX{"COM_GNSS_V_MAX"};
/// High Latency Datalink loss time threshold [s] min 60 max 3600 default 120
inline constexpr Parameter<int32_t> COM_HLDL_LOSS_T{"COM_HLDL_LOSS_T"};
/// Home position enabled default 1
inline constexpr Parameter<int32_t> COM_HOME_EN{"COM_HOME_EN"};
/// Allows setting the home position after takeoff default 0
inline constexpr Parameter<int32_t> COM_HOME_IN_AIR{"COM_HOME_IN_AIR"};
/// Battery failsafe mode default 0
inline constexpr Parameter<int32_t> COM_LOW_BAT_ACT{"COM_LOW_BAT_ACT"};
/// External mode identifier 0 default 0
inline constexpr Parameter<int32_t> COM_MODE0_HASH{"COM_MODE0_HASH"};
/// External mode identifier 1 default 0
inline constexpr Parameter<int32_t> COM_MODE1_HASH{"COM_MODE1_HASH"};
/// External mode identifier 2 default 0
inline constexpr Parameter<int32_t> COM_MODE2_HASH{"COM_MODE2_HASH"};
/// External mode identifier 3 default 0
inline constexpr Parameter<int32_t> COM_MODE3_HASH{"COM_MODE3_HASH"};
/// External mode identifier 4 default 0
inline constexpr Parameter<int32_t> COM_MODE4_HASH{"COM_MODE4_HASH"};
/// External mode identifier 5 default 0
inline constexpr Parameter<int32_t> COM_MODE5_HASH{"COM_MODE5_HASH"};
/// External mode identifier 6 default 0
inline constexpr Parameter<int32_t> COM_MODE6_HASH{"COM_MODE6_HASH"};
/// External mode identifier 7 default 0
inline constexpr Parameter<int32_t> COM_MODE7_HASH{"COM_MODE7_HASH"};
/// Allow external mode registration while armed default 0
inline constexpr Parameter<int32_t> COM_MODE_ARM_CHK{"COM_MODE_ARM_CHK"};
/// Set offboard loss failsafe mode default 0
inline constexpr Parameter<int32_t> COM_OBL_RC_ACT{"COM_OBL_RC_ACT"};
/// Offboard connection loss timeout [s] min 0 max 60 default 1.0
inline constexpr Parameter<float> COM_OF_LOSS_T{"COM_OF_LOSS_T"};
/// Parachute requirement and failsafe default 0
inline constexpr Parameter<int32_t> COM_PARACHUTE{"COM_PARACHUTE"};
/// Loss of position failsafe action default 0
inline constexpr Parameter<int32_t> COM_POS_FS_ACT{"COM_POS_FS_ACT"};
/// Horizontal position error threshold for hovering systems [m] min -1 max 400 default 5.0
inline constexpr Parameter<float> COM_POS_FS_EPH{"COM_POS_FS_EPH"};
/// Low position accuracy action default 3
inline constexpr Parameter<int32_t> COM_POS_LOW_ACT{"COM_POS_LOW_ACT"};
/// Low position accuracy failsafe threshold [m] min -1 max 1000 default -1.0
inline constexpr Parameter<float> COM_POS_LOW_EPH{"COM_POS_LOW_EPH"};
/// Required number of redundant power modules min 0 max 4 default 1
inline constexpr Parameter<int32_t> COM_POWER_COUNT{"COM_POWER_COUNT"};
/// Condition to enter prearmed mode default 0
inline constexpr Parameter<int32_t> COM_PREARM_MODE{"COM_PREARM_MODE"};
/// Set action after a quadchute default 0
inline constexpr Parameter<int32_t> COM_QC_ACT{"COM_QC_ACT"};
/// Maximum allowed RAM usage to pass checks [%] min -1 max 100 default 95.0
inline constexpr Parameter<float> COM_RAM_MAX{"COM_RAM_MAX"};
/// Manual control loss exceptions min 0 max 31 default 0
inline constexpr Parameter<int32_t> COM_RCL_EXCEPT{"COM_RCL_EXCEPT"};
/// Manual control input source configuration default 3
inline constexpr Parameter<int32_t> COM_RC_IN_MODE{"COM_RC_IN_MODE"};
/// Manual control loss timeout [s] min 0 max 35 default 0.5
inline constexpr Parameter<float> COM_RC_LOSS_T{"COM_RC_LOSS_T"};
/// Condition to turn safety off default 0
inline constexpr Parameter<int32_t> COM_SAFETY_MODE{"COM_SAFETY_MODE"};
/// Enforced delay between arming and further navigation [s] min 0 max 30 default 1.0
inline constexpr Parameter<float> COM_SPOOLUP_TIME{"COM_SPOOLUP_TIME"};
/// Enable throw-start default 0
inline constexpr Parameter<int32_t> COM_THROW_EN{"COM_THROW_EN"};
/// Minimum speed for the throw start [m/s] min 0 default 5
inline constexpr Parameter<float> COM_THROW_SPEED{"COM_THROW_SPEED"};
/// Traffic avoidance system requirement and failsafe default 0
inline constexpr Parameter<int32_t> COM_TRAFF_AVOID{"COM_TRAFF_AVOID"};
/// Horizontal velocity error threshold [m/s] min 0 default 1.0
inline constexpr Parameter<float> COM_VEL_FS_EVH{"COM_VEL_FS_EVH"};
/// High wind speed failsafe threshold [m/s] min -1 default -1.0
inline constexpr Parameter<float> COM_WIND_MAX{"COM_WIND_MAX"};
/// High wind failsafe mode default 0
inline constexpr Parameter<int32_t> COM_WIND_MAX_ACT{"COM_WIND_MAX_ACT"};
/// Wind speed warning threshold [m/s] min -1 default -1.0
inline constexpr Parameter<float> COM_WIND_WARN{"COM_WIND_WARN"};
/// Range sensor and position controller average delay [s] min 0 max 1 default 0.4
inline constexpr Parameter<float> CP_DELAY{"CP_DELAY"};
/// Minimum distance the vehicle should keep to all obstacles [m] min -1 max 15 default -1.0
inline constexpr Parameter<float> CP_DIST{"CP_DIST"};
/// Allow moving into directions without sensor data default 0
inline constexpr Parameter<int32_t> CP_GO_NO_DATA{"CP_GO_NO_DATA"};
/// Collision prevention guidance angle [deg] min 0 max 90 default 30.0
inline constexpr Parameter<float> CP_GUIDE_ANG{"CP_GUIDE_ANG"};
/// Default vertical speed of other aircraft [m/s] min 0 default 10.0
inline constexpr Parameter<float> DAA_DFLT_VEL{"DAA_DFLT_VEL"};
/// Enable DAA default 1
inline constexpr Parameter<int32_t> DAA_EN{"DAA_EN"};
/// Ignore reported vertical speed of other aircraft default 1
inline constexpr Parameter<int32_t> DAA_EN_DFLT_VEL{"DAA_EN_DFLT_VEL"};
/// Critical conflict action min 0 max 5 default 1
inline constexpr Parameter<int32_t> DAA_LVL_CRIT_ACT{"DAA_LVL_CRIT_ACT"};
/// Critical conflict zone cylinder height (NMAC) [m] min 10 default 16.0
inline constexpr Parameter<float> DAA_LVL_CRIT_HGT{"DAA_LVL_CRIT_HGT"};
/// Critical conflict zone cylinder radius (NMAC) [m] min 10 default 77.0
inline constexpr Parameter<float> DAA_LVL_CRIT_RAD{"DAA_LVL_CRIT_RAD"};
/// High conflict action min 0 max 5 default 1
inline constexpr Parameter<int32_t> DAA_LVL_HIGH_ACT{"DAA_LVL_HIGH_ACT"};
/// High conflict zone cylinder height (WC) [m] min 10 default 39.0
inline constexpr Parameter<float> DAA_LVL_HIGH_HGT{"DAA_LVL_HIGH_HGT"};
/// High conflict zone cylinder radius (WC) [m] min 10 default 305.0
inline constexpr Parameter<float> DAA_LVL_HIGH_RAD{"DAA_LVL_HIGH_RAD"};
/// Low conflict action min 0 max 5 default 1
inline constexpr Parameter<int32_t> DAA_LVL_LOW_ACT{"DAA_LVL_LOW_ACT"};
/// Low conflict latency time [s] min 0 default 33
inline constexpr Parameter<int32_t> DAA_LVL_LOW_TIME{"DAA_LVL_LOW_TIME"};
/// Medium conflict action min 0 max 5 default 1
inline constexpr Parameter<int32_t> DAA_LVL_MED_ACT{"DAA_LVL_MED_ACT"};
/// Medium conflict latency time [s] min 0 default 33
inline constexpr Parameter<int32_t> DAA_LVL_MED_TIME{"DAA_LVL_MED_TIME"};
/// DAA status notification period [s] min 0 max 600 default 20
inline constexpr Parameter<int32_t> DAA_NOTIF_STATE{"DAA_NOTIF_STATE"};
/// DAA stale conflict timeout [s] min 1 max 120 default 20
inline constexpr Parameter<int32_t> DAA_TRAFF_TOUT{"DAA_TRAFF_TOUT"};
/// 1-sigma IMU accelerometer switch-on bias [m/s^2] min 0.0 max 0.5 default 0.2
inline constexpr Parameter<float> EKF2_ABIAS_INIT{"EKF2_ABIAS_INIT"};
/// Maximum IMU accel magnitude that allows IMU bias learning [m/s^2] min 20.0 max 200.0 default 25.0
inline constexpr Parameter<float> EKF2_ABL_ACCLIM{"EKF2_ABL_ACCLIM"};
/// Maximum IMU gyro angular rate magnitude that allows IMU bias learning [rad/s] min 2.0 max 20.0 default 3.0
inline constexpr Parameter<float> EKF2_ABL_GYRLIM{"EKF2_ABL_GYRLIM"};
/// Accelerometer bias learning limit [m/s^2] min 0.0 max 0.8 default 0.4
inline constexpr Parameter<float> EKF2_ABL_LIM{"EKF2_ABL_LIM"};
/// Accel bias learning inhibit time constant [s] min 0.1 max 1.0 default 0.5
inline constexpr Parameter<float> EKF2_ABL_TAU{"EKF2_ABL_TAU"};
/// Process noise for IMU accelerometer bias prediction [m/s^3] min 0.0 max 0.01 default 0.003
inline constexpr Parameter<float> EKF2_ACC_B_NOISE{"EKF2_ACC_B_NOISE"};
/// Accelerometer noise for covariance prediction [m/s^2] min 0.01 max 1.0 default 0.35
inline constexpr Parameter<float> EKF2_ACC_NOISE{"EKF2_ACC_NOISE"};
/// Auxiliary global position sensor 0 aiding min 0 max 3 default 0
inline constexpr Parameter<int32_t> EKF2_AGP0_CTRL{"EKF2_AGP0_CTRL"};
/// Auxiliary global position sensor 0 delay (to IMU) [ms] min 0 max 1000 default 0
inline constexpr Parameter<float> EKF2_AGP0_DELAY{"EKF2_AGP0_DELAY"};
/// Gate size for auxiliary global position sensor 0 fusion [SD] min 1.0 default 3.0
inline constexpr Parameter<float> EKF2_AGP0_GATE{"EKF2_AGP0_GATE"};
/// Auxiliary global position sensor 0 ID min 0 max 255 default 0
inline constexpr Parameter<int32_t> EKF2_AGP0_ID{"EKF2_AGP0_ID"};
/// Fusion reset mode for sensor 0 default 0
inline constexpr Parameter<int32_t> EKF2_AGP0_MODE{"EKF2_AGP0_MODE"};
/// Measurement noise for auxiliary global position sensor 0 [m] min 0.01 default 1.0
inline constexpr Parameter<float> EKF2_AGP0_NOISE{"EKF2_AGP0_NOISE"};
/// Auxiliary global position sensor 1 aiding min 0 max 3 default 0
inline constexpr Parameter<int32_t> EKF2_AGP1_CTRL{"EKF2_AGP1_CTRL"};
/// Auxiliary global position sensor 1 delay (to IMU) [ms] min 0 max 1000 default 0
inline constexpr Parameter<float> EKF2_AGP1_DELAY{"EKF2_AGP1_DELAY"};
/// Gate size for auxiliary global position sensor 1 fusion [SD] min 1.0 default 3.0
inline constexpr Parameter<float> EKF2_AGP1_GATE{"EKF2_AGP1_GATE"};
/// Auxiliary global position sensor 1 ID min 0 max 255 default 0
inline constexpr Parameter<int32_t> EKF2_AGP1_ID{"EKF2_AGP1_ID"};
/// Fusion reset mode for sensor 1 default 0
inline constexpr Parameter<int32_t> EKF2_AGP1_MODE{"EKF2_AGP1_MODE"};
/// Measurement noise for auxiliary global position sensor 1 [m] min 0.01 default 1.0
inline constexpr Parameter<float> EKF2_AGP1_NOISE{"EKF2_AGP1_NOISE"};
/// Auxiliary global position sensor 2 aiding min 0 max 3 default 0
inline constexpr Parameter<int32_t> EKF2_AGP2_CTRL{"EKF2_AGP2_CTRL"};
/// Auxiliary global position sensor 2 delay (to IMU) [ms] min 0 max 1000 default 0
inline constexpr Parameter<float> EKF2_AGP2_DELAY{"EKF2_AGP2_DELAY"};
/// Gate size for auxiliary global position sensor 2 fusion [SD] min 1.0 default 3.0
inline constexpr Parameter<float> EKF2_AGP2_GATE{"EKF2_AGP2_GATE"};
/// Auxiliary global position sensor 2 ID min 0 max 255 default 0
inline constexpr Parameter<int32_t> EKF2_AGP2_ID{"EKF2_AGP2_ID"};
/// Fusion reset mode for sensor 2 default 0
inline constexpr Parameter<int32_t> EKF2_AGP2_MODE{"EKF2_AGP2_MODE"};
/// Measurement noise for auxiliary global position sensor 2 [m] min 0.01 default 1.0
inline constexpr Parameter<float> EKF2_AGP2_NOISE{"EKF2_AGP2_NOISE"};
/// Auxiliary global position sensor 3 aiding min 0 max 3 default 0
inline constexpr Parameter<int32_t> EKF2_AGP3_CTRL{"EKF2_AGP3_CTRL"};
/// Auxiliary global position sensor 3 delay (to IMU) [ms] min 0 max 1000 default 0
inline constexpr Parameter<float> EKF2_AGP3_DELAY{"EKF2_AGP3_DELAY"};
/// Gate size for auxiliary global position sensor 3 fusion [SD] min 1.0 default 3.0
inline constexpr Parameter<float> EKF2_AGP3_GATE{"EKF2_AGP3_GATE"};
/// Auxiliary global position sensor 3 ID min 0 max 255 default 0
inline constexpr Parameter<int32_t> EKF2_AGP3_ID{"EKF2_AGP3_ID"};
/// Fusion reset mode for sensor 3 default 0
inline constexpr Parameter<int32_t> EKF2_AGP3_MODE{"EKF2_AGP3_MODE"};
/// Measurement noise for auxiliary global position sensor 3 [m] min 0.01 default 1.0
inline constexpr Parameter<float> EKF2_AGP3_NOISE{"EKF2_AGP3_NOISE"};
/// 1-sigma tilt angle uncertainty after gravity vector alignment [rad] min 0.0 max 0.5 default 0.1
inline constexpr Parameter<float> EKF2_ANGERR_INIT{"EKF2_ANGERR_INIT"};
/// Airspeed fusion threshold [m/s] min 0.0 default 0.0
inline constexpr Parameter<float> EKF2_ARSP_THR{"EKF2_ARSP_THR"};
/// Maximum airspeed used for baro static pressure compensation [m/s] min 5.0 max 50.0 default 20.0
inline constexpr Parameter<float> EKF2_ASPD_MAX{"EKF2_ASPD_MAX"};
/// Airspeed measurement delay relative to IMU measurements [ms] min 0 max 300 default 100
inline constexpr Parameter<float> EKF2_ASP_DELAY{"EKF2_ASP_DELAY"};
/// Auxiliary Velocity Estimate delay relative to IMU measurements [ms] min 0 max 300 default 5
inline constexpr Parameter<float> EKF2_AVEL_DELAY{"EKF2_AVEL_DELAY"};
/// Fuse the landing-target relative velocity as auxiliary velocity default 1
inline constexpr Parameter<int32_t> EKF2_AVEL_EN{"EKF2_AVEL_EN"};
/// Barometric sensor height aiding default 1
inline constexpr Parameter<int32_t> EKF2_BARO_CTRL{"EKF2_BARO_CTRL"};
/// Barometer measurement delay relative to IMU measurements [ms] min 0 max 300 default 0
inline constexpr Parameter<float> EKF2_BARO_DELAY{"EKF2_BARO_DELAY"};
/// Gate size for barometric and GPS height fusion [SD] min 1.0 default 5.0
inline constexpr Parameter<float> EKF2_BARO_GATE{"EKF2_BARO_GATE"};
/// Measurement noise for barometric altitude [m] min 0.01 max 15.0 default 3.5
inline constexpr Parameter<float> EKF2_BARO_NOISE{"EKF2_BARO_NOISE"};
/// X-axis ballistic coefficient used for multi-rotor wind estimation [kg/m^2] min 0.0 max 200.0 default 100.0
inline constexpr Parameter<float> EKF2_BCOEF_X{"EKF2_BCOEF_X"};
/// Y-axis ballistic coefficient used for multi-rotor wind estimation [kg/m^2] min 0.0 max 200.0 default 100.0
inline constexpr Parameter<float> EKF2_BCOEF_Y{"EKF2_BCOEF_Y"};
/// Gate size for synthetic sideslip fusion [SD] min 1.0 default 5.0
inline constexpr Parameter<float> EKF2_BETA_GATE{"EKF2_BETA_GATE"};
/// Noise for synthetic sideslip fusion [m/s] min 0.1 max 1.0 default 0.3
inline constexpr Parameter<float> EKF2_BETA_NOISE{"EKF2_BETA_NOISE"};
/// Integer bitmask controlling handling of magnetic declination min 0 max 3 default 3
inline constexpr Parameter<int32_t> EKF2_DECL_TYPE{"EKF2_DECL_TYPE"};
/// Maximum delay of all the aiding sensors [ms] min 0 max 1000 default 200
inline constexpr Parameter<float> EKF2_DELAY_MAX{"EKF2_DELAY_MAX"};
/// Multirotor wind estimation selection default 0
inline constexpr Parameter<int32_t> EKF2_DRAG_CTRL{"EKF2_DRAG_CTRL"};
/// Specific drag force observation noise variance [(m/s^2)^2] min 0.5 max 10.0 default 2.5
inline constexpr Parameter<float> EKF2_DRAG_NOISE{"EKF2_DRAG_NOISE"};
/// Measurement noise for airspeed fusion [m/s] min 0.5 max 5.0 default 1.4
inline constexpr Parameter<float> EKF2_EAS_NOISE{"EKF2_EAS_NOISE"};
/// EKF2 enable default 1
inline constexpr Parameter<int32_t> EKF2_EN{"EKF2_EN"};
/// Measurement noise for vision angle measurements [rad] min 0.05 default 0.1
inline constexpr Parameter<float> EKF2_EVA_NOISE{"EKF2_EVA_NOISE"};
/// Gate size for vision position fusion [SD] min 1.0 default 5.0
inline constexpr Parameter<float> EKF2_EVP_GATE{"EKF2_EVP_GATE"};
/// Measurement noise for vision position measurements [m] min 0.01 default 0.1
inline constexpr Parameter<float> EKF2_EVP_NOISE{"EKF2_EVP_NOISE"};
/// Gate size for vision velocity estimate fusion [SD] min 1.0 default 3.0
inline constexpr Parameter<float> EKF2_EVV_GATE{"EKF2_EVV_GATE"};
/// Measurement noise for vision velocity measurements [m/s] min 0.01 default 0.1
inline constexpr Parameter<float> EKF2_EVV_NOISE{"EKF2_EVV_NOISE"};
/// External vision (EV) sensor aiding min 0 max 15 default 0
inline constexpr Parameter<int32_t> EKF2_EV_CTRL{"EKF2_EV_CTRL"};
/// Vision Position Estimator delay relative to IMU measurements [ms] min 0 max 300 default 0
inline constexpr Parameter<float> EKF2_EV_DELAY{"EKF2_EV_DELAY"};
/// External vision (EV) noise mode default 0
inline constexpr Parameter<int32_t> EKF2_EV_NOISE_MD{"EKF2_EV_NOISE_MD"};
/// X position of VI sensor focal point in body frame [m] default 0.0
inline constexpr Parameter<float> EKF2_EV_POS_X{"EKF2_EV_POS_X"};
/// Y position of VI sensor focal point in body frame [m] default 0.0
inline constexpr Parameter<float> EKF2_EV_POS_Y{"EKF2_EV_POS_Y"};
/// Z position of VI sensor focal point in body frame [m] default 0.0
inline constexpr Parameter<float> EKF2_EV_POS_Z{"EKF2_EV_POS_Z"};
/// External vision (EV) minimum quality (optional) min 0 max 100 default 0
inline constexpr Parameter<int32_t> EKF2_EV_QMIN{"EKF2_EV_QMIN"};
/// Enable synthetic sideslip fusion default 0
inline constexpr Parameter<int32_t> EKF2_FUSE_BETA{"EKF2_FUSE_BETA"};
/// 1-sigma IMU gyro switch-on bias [rad/s] min 0.0 max 0.2 default 0.1
inline constexpr Parameter<float> EKF2_GBIAS_INIT{"EKF2_GBIAS_INIT"};
/// Baro deadzone range for height fusion [m] min 0.0 max 10.0 default 4.0
inline constexpr Parameter<float> EKF2_GND_EFF_DZ{"EKF2_GND_EFF_DZ"};
/// Height above ground level for ground effect zone [m] min 0.0 max 5.0 default 0.5
inline constexpr Parameter<float> EKF2_GND_MAX_HGT{"EKF2_GND_MAX_HGT"};
/// GNSS sensor aiding min 0 max 15 default 7
inline constexpr Parameter<int32_t> EKF2_GPS_CTRL{"EKF2_GPS_CTRL"};
/// Fusion reset mode default 0
inline constexpr Parameter<int32_t> EKF2_GPS_MODE{"EKF2_GPS_MODE"};
/// Gate size for GNSS position fusion [SD] min 1.0 default 5.0
inline constexpr Parameter<float> EKF2_GPS_P_GATE{"EKF2_GPS_P_GATE"};
/// Measurement noise for GNSS position [m] min 0.01 max 10.0 default 0.5
inline constexpr Parameter<float> EKF2_GPS_P_NOISE{"EKF2_GPS_P_NOISE"};
/// Gate size for GNSS velocity fusion [SD] min 1.0 default 5.0
inline constexpr Parameter<float> EKF2_GPS_V_GATE{"EKF2_GPS_V_GATE"};
/// Measurement noise for GNSS velocity [m/s] min 0.01 max 5.0 default 0.3
inline constexpr Parameter<float> EKF2_GPS_V_NOISE{"EKF2_GPS_V_NOISE"};
/// GNSS heading reset wait [s] min 0.1 default 10.0
inline constexpr Parameter<float> EKF2_GPS_YAW_RST{"EKF2_GPS_YAW_RST"};
/// Accelerometer measurement noise for gravity based observations [g0] min 0.1 max 10.0 default 1.0
inline constexpr Parameter<float> EKF2_GRAV_NOISE{"EKF2_GRAV_NOISE"};
/// Default value of true airspeed used in EKF-GSF AHRS calculation [m/s] min 0.0 max 100.0 default 15.0
inline constexpr Parameter<float> EKF2_GSF_TAS{"EKF2_GSF_TAS"};
/// Gyro bias learning limit [rad/s] min 0.0 max 0.4 default 0.15
inline constexpr Parameter<float> EKF2_GYR_B_LIM{"EKF2_GYR_B_LIM"};
/// Process noise for IMU rate gyro bias prediction [rad/s^2] min 0.0 max 0.01 default 0.001
inline constexpr Parameter<float> EKF2_GYR_B_NOISE{"EKF2_GYR_B_NOISE"};
/// Rate gyro noise for covariance prediction [rad/s] min 0.0001 max 0.1 default 0.015
inline constexpr Parameter<float> EKF2_GYR_NOISE{"EKF2_GYR_NOISE"};
/// Gate size for heading fusion [SD] min 1.0 default 2.6
inline constexpr Parameter<float> EKF2_HDG_GATE{"EKF2_HDG_GATE"};
/// Measurement noise for magnetic heading fusion [rad] min 0.01 max 1.0 default 0.3
inline constexpr Parameter<float> EKF2_HEAD_NOISE{"EKF2_HEAD_NOISE"};
/// Determines the reference source of height data used by the EKF default 1
inline constexpr Parameter<int32_t> EKF2_HGT_REF{"EKF2_HGT_REF"};
/// IMU control min 0 max 7 default 7
inline constexpr Parameter<int32_t> EKF2_IMU_CTRL{"EKF2_IMU_CTRL"};
/// X position of IMU in body frame [m] default 0.0
inline constexpr Parameter<float> EKF2_IMU_POS_X{"EKF2_IMU_POS_X"};
/// Y position of IMU in body frame [m] default 0.0
inline constexpr Parameter<float> EKF2_IMU_POS_Y{"EKF2_IMU_POS_Y"};
/// Z position of IMU in body frame [m] default 0.0
inline constexpr Parameter<float> EKF2_IMU_POS_Z{"EKF2_IMU_POS_Z"};
/// Verbose logging default 1
inline constexpr Parameter<int32_t> EKF2_LOG_VERBOSE{"EKF2_LOG_VERBOSE"};
/// Horizontal acceleration threshold used for heading observability check [m/s^2] min 0.0 max 5.0 default 0.5
inline constexpr Parameter<float> EKF2_MAG_ACCLIM{"EKF2_MAG_ACCLIM"};
/// Process noise for body magnetic field prediction [gauss/s] min 0.0 max 0.1 default 0.0001
inline constexpr Parameter<float> EKF2_MAG_B_NOISE{"EKF2_MAG_B_NOISE"};
/// Magnetic field strength test selection min 0 max 7 default 1
inline constexpr Parameter<int32_t> EKF2_MAG_CHECK{"EKF2_MAG_CHECK"};
/// Magnetic field inclination check tolerance [deg] min 0.0 max 90.0 default 20.0
inline constexpr Parameter<float> EKF2_MAG_CHK_INC{"EKF2_MAG_CHK_INC"};
/// Magnetic field strength check tolerance [gauss] min 0.0 max 1.0 default 0.2
inline constexpr Parameter<float> EKF2_MAG_CHK_STR{"EKF2_MAG_CHK_STR"};
/// Magnetic declination [deg] default 0
inline constexpr Parameter<float> EKF2_MAG_DECL{"EKF2_MAG_DECL"};
/// Magnetometer measurement delay relative to IMU measurements [ms] min 0 max 300 default 0
inline constexpr Parameter<float> EKF2_MAG_DELAY{"EKF2_MAG_DELAY"};
/// Process noise for earth magnetic field prediction [gauss/s] min 0.0 max 0.1 default 0.001
inline constexpr Parameter<float> EKF2_MAG_E_NOISE{"EKF2_MAG_E_NOISE"};
/// Gate size for magnetometer XYZ component fusion [SD] min 1.0 default 3.0
inline constexpr Parameter<float> EKF2_MAG_GATE{"EKF2_MAG_GATE"};
/// Measurement noise for magnetometer 3-axis fusion [gauss] min 0.001 max 1.0 default 0.05
inline constexpr Parameter<float> EKF2_MAG_NOISE{"EKF2_MAG_NOISE"};
/// Type of magnetometer fusion default 0
inline constexpr Parameter<int32_t> EKF2_MAG_TYPE{"EKF2_MAG_TYPE"};
/// Propeller momentum drag coefficient for multi-rotor wind estimation [1/s] min 0 max 1.0 default 0.15
inline constexpr Parameter<float> EKF2_MCOEF{"EKF2_MCOEF"};
/// Expected range finder reading when on ground [m] min 0.01 default 0.01
inline constexpr Parameter<float> EKF2_MIN_RNG{"EKF2_MIN_RNG"};
/// Multi-EKF IMUs min 0 max 4 default 0
inline constexpr Parameter<int32_t> EKF2_MULTI_IMU{"EKF2_MULTI_IMU"};
/// Multi-EKF Magnetometers min 0 max 4 default 0
inline constexpr Parameter<int32_t> EKF2_MULTI_MAG{"EKF2_MULTI_MAG"};
/// Measurement noise for non-aiding position hold [m] min 0.5 max 50.0 default 10.0
inline constexpr Parameter<float> EKF2_NOAID_NOISE{"EKF2_NOAID_NOISE"};
/// Maximum inertial dead-reckoning time [us] min 500000 max 10000000 default 5000000
inline constexpr Parameter<int32_t> EKF2_NOAID_TOUT{"EKF2_NOAID_TOUT"};
/// Optical flow sensor 0 aiding default 1
inline constexpr Parameter<int32_t> EKF2_OF0_CTRL{"EKF2_OF0_CTRL"};
/// Gate size for optical flow sensor 0 fusion [SD] min 1.0 default 3.0
inline constexpr Parameter<float> EKF2_OF0_GATE{"EKF2_OF0_GATE"};
/// Optical flow sensor 0 angular rate compensation source default 0
inline constexpr Parameter<int32_t> EKF2_OF0_GYR_SRC{"EKF2_OF0_GYR_SRC"};
/// Optical flow sensor 0 maximum noise [rad/s] min 0.05 default 0.5
inline constexpr Parameter<float> EKF2_OF0_N_MAX{"EKF2_OF0_N_MAX"};
/// Optical flow sensor 0 minimum noise [rad/s] min 0.05 default 0.15
inline constexpr Parameter<float> EKF2_OF0_N_MIN{"EKF2_OF0_N_MIN"};
/// In air optical flow sensor 0 minimum quality min 0 max 255 default 1
inline constexpr Parameter<int32_t> EKF2_OF0_QMIN{"EKF2_OF0_QMIN"};
/// On ground optical flow sensor 0 minimum quality min 0 max 255 default 0
inline constexpr Parameter<int32_t> EKF2_OF0_QMINGND{"EKF2_OF0_QMINGND"};
/// Optical flow sensor 1 aiding default 0
inline constexpr Parameter<int32_t> EKF2_OF1_CTRL{"EKF2_OF1_CTRL"};
/// Gate size for optical flow sensor 1 fusion [SD] min 1.0 default 3.0
inline constexpr Parameter<float> EKF2_OF1_GATE{"EKF2_OF1_GATE"};
/// Optical flow sensor 1 angular rate compensation source default 0
inline constexpr Parameter<int32_t> EKF2_OF1_GYR_SRC{"EKF2_OF1_GYR_SRC"};
/// Optical flow sensor 1 maximum noise [rad/s] min 0.05 default 0.5
inline constexpr Parameter<float> EKF2_OF1_N_MAX{"EKF2_OF1_N_MAX"};
/// Optical flow sensor 1 minimum noise [rad/s] min 0.05 default 0.15
inline constexpr Parameter<float> EKF2_OF1_N_MIN{"EKF2_OF1_N_MIN"};
/// In air optical flow sensor 1 minimum quality min 0 max 255 default 1
inline constexpr Parameter<int32_t> EKF2_OF1_QMIN{"EKF2_OF1_QMIN"};
/// On ground optical flow sensor 1 minimum quality min 0 max 255 default 0
inline constexpr Parameter<int32_t> EKF2_OF1_QMINGND{"EKF2_OF1_QMINGND"};
/// Static pressure position error coefficient for the negative X axis min -0.5 max 0.5 default 0.0
inline constexpr Parameter<float> EKF2_PCOEF_XN{"EKF2_PCOEF_XN"};
/// Static pressure position error coefficient for the positive X axis min -0.5 max 0.5 default 0.0
inline constexpr Parameter<float> EKF2_PCOEF_XP{"EKF2_PCOEF_XP"};
/// Pressure position error coefficient for the negative Y axis min -0.5 max 0.5 default 0.0
inline constexpr Parameter<float> EKF2_PCOEF_YN{"EKF2_PCOEF_YN"};
/// Pressure position error coefficient for the positive Y axis min -0.5 max 0.5 default 0.0
inline constexpr Parameter<float> EKF2_PCOEF_YP{"EKF2_PCOEF_YP"};
/// Static pressure position error coefficient for the Z axis min -0.5 max 0.5 default 0.0
inline constexpr Parameter<float> EKF2_PCOEF_Z{"EKF2_PCOEF_Z"};
/// Enable constant position fusion while on ground default 0
inline constexpr Parameter<int32_t> EKF2_POS_LOCK{"EKF2_POS_LOCK"};
/// EKF prediction period [us] min 1000 max 20000 default 10000
inline constexpr Parameter<int32_t> EKF2_PREDICT_US{"EKF2_PREDICT_US"};
/// Ranging beacon fusion control default 0
inline constexpr Parameter<int32_t> EKF2_RNGBC_CTRL{"EKF2_RNGBC_CTRL"};
/// Ranging beacon measurement delay relative to IMU measurements [ms] min 0 max 1000 default 0
inline constexpr Parameter<float> EKF2_RNGBC_DELAY{"EKF2_RNGBC_DELAY"};
/// Gate size for ranging beacon fusion [SD] min 1.0 default 5.0
inline constexpr Parameter<float> EKF2_RNGBC_GATE{"EKF2_RNGBC_GATE"};
/// Measurement noise for ranging beacon fusion [m] min 0.1 max 500.0 default 30.0
inline constexpr Parameter<float> EKF2_RNGBC_NOISE{"EKF2_RNGBC_NOISE"};
/// Maximum height above ground allowed for conditional range aid mode [m] min 1.0 max 10.0 default 5.0
inline constexpr Parameter<float> EKF2_RNG_A_HMAX{"EKF2_RNG_A_HMAX"};
/// Maximum horizontal velocity allowed for conditional range aid mode [m/s] min 0.1 max 2 default 1.0
inline constexpr Parameter<float> EKF2_RNG_A_VMAX{"EKF2_RNG_A_VMAX"};
/// Range sensor height aiding default 1
inline constexpr Parameter<int32_t> EKF2_RNG_CTRL{"EKF2_RNG_CTRL"};
/// Range finder measurement delay relative to IMU measurements [ms] min 0 max 300 default 5
inline constexpr Parameter<float> EKF2_RNG_DELAY{"EKF2_RNG_DELAY"};
/// Maximum distance at which the range finder could detect fog (m) [m] min 0.0 max 20.0 default 3.0
inline constexpr Parameter<float> EKF2_RNG_FOG{"EKF2_RNG_FOG"};
/// Gate size for range finder fusion [SD] min 1.0 default 5.0
inline constexpr Parameter<float> EKF2_RNG_GATE{"EKF2_RNG_GATE"};
/// Gate size used for range finder kinematic consistency check [SD] min 0.1 max 5.0 default 1.0
inline constexpr Parameter<float> EKF2_RNG_K_GATE{"EKF2_RNG_K_GATE"};
/// Measurement noise for range finder fusion [m] min 0.01 default 0.1
inline constexpr Parameter<float> EKF2_RNG_NOISE{"EKF2_RNG_NOISE"};
/// Range sensor pitch offset [rad] min -0.75 max 0.75 default 0.0
inline constexpr Parameter<float> EKF2_RNG_PITCH{"EKF2_RNG_PITCH"};
/// X position of range finder origin in body frame [m] default 0.0
inline constexpr Parameter<float> EKF2_RNG_POS_X{"EKF2_RNG_POS_X"};
/// Y position of range finder origin in body frame [m] default 0.0
inline constexpr Parameter<float> EKF2_RNG_POS_Y{"EKF2_RNG_POS_Y"};
/// Z position of range finder origin in body frame [m] default 0.0
inline constexpr Parameter<float> EKF2_RNG_POS_Z{"EKF2_RNG_POS_Z"};
/// Minimum range validity period [s] min 0.1 max 5 default 1.0
inline constexpr Parameter<float> EKF2_RNG_QLTY_T{"EKF2_RNG_QLTY_T"};
/// Range finder range dependent noise scaler [m/m] min 0.0 max 0.2 default 0.05
inline constexpr Parameter<float> EKF2_RNG_SFE{"EKF2_RNG_SFE"};
/// Selector error reduce threshold default 0.2
inline constexpr Parameter<float> EKF2_SEL_ERR_RED{"EKF2_SEL_ERR_RED"};
/// Sensor fusion enable bitmask min 0 max 8191 default 8191
inline constexpr Parameter<int32_t> EKF2_SENS_EN{"EKF2_SENS_EN"};
/// Enable synthetic magnetometer Z component measurement default 0
inline constexpr Parameter<int32_t> EKF2_SYNT_MAG_Z{"EKF2_SYNT_MAG_Z"};
/// Gate size for TAS fusion [SD] min 1.0 default 5.0
inline constexpr Parameter<float> EKF2_TAS_GATE{"EKF2_TAS_GATE"};
/// Output predictor position time constant [s] min 0.1 max 1.0 default 0.25
inline constexpr Parameter<float> EKF2_TAU_POS{"EKF2_TAU_POS"};
/// Time constant of the velocity output prediction and smoothing filter [s] max 1.0 default 0.25
inline constexpr Parameter<float> EKF2_TAU_VEL{"EKF2_TAU_VEL"};
/// Magnitude of terrain gradient [m/m] min 0.0 default 0.5
inline constexpr Parameter<float> EKF2_TERR_GRAD{"EKF2_TERR_GRAD"};
/// Terrain altitude process noise [m/s] min 0.5 default 5.0
inline constexpr Parameter<float> EKF2_TERR_NOISE{"EKF2_TERR_NOISE"};
/// Velocity limit [m/s] max 299792458 default 100
inline constexpr Parameter<float> EKF2_VEL_LIM{"EKF2_VEL_LIM"};
/// Process noise spectral density for wind velocity prediction [m/s^2/sqrt(Hz)] min 0.0 max 1.0 default 0.05
inline constexpr Parameter<float> EKF2_WIND_NSD{"EKF2_WIND_NSD"};
/// ESC temperature warning threshold [celcius] min -1 max 150 default 90.0
inline constexpr Parameter<float> ESC_TEMP_WARN_TH{"ESC_TEMP_WARN_TH"};
/// RC Loss Alarm default 0
inline constexpr Parameter<int32_t> EV_TSK_RC_LOSS{"EV_TSK_RC_LOSS"};
/// Status Display default 0
inline constexpr Parameter<int32_t> EV_TSK_STAT_DIS{"EV_TSK_STAT_DIS"};
/// Enable Actuator Failure check default 0
inline constexpr Parameter<int32_t> FD_ACT_EN{"FD_ACT_EN"};
/// Altitude loss threshold for termination and parachute deployment [m] min 0.0 max 200.0 default 0.0
inline constexpr Parameter<float> FD_ALT_LOSS{"FD_ALT_LOSS"};
/// Altitude loss failure trigger time [s] min 0.02 max 5.0 default 1.0
inline constexpr Parameter<float> FD_ALT_LOSS_T{"FD_ALT_LOSS_T"};
/// Enable PWM input from external ATS for failsafe default 0
inline constexpr Parameter<int32_t> FD_EXT_ATS_EN{"FD_EXT_ATS_EN"};
/// External ATS PWM threshold for failsafe [us] default 1900
inline constexpr Parameter<int32_t> FD_EXT_ATS_TRIG{"FD_EXT_ATS_TRIG"};
/// Imbalanced propeller check threshold min 0 max 1000 default 30
inline constexpr Parameter<int32_t> FD_IMB_PROP_THR{"FD_IMB_PROP_THR"};
/// Roll and pitch rate tracking error threshold [deg/s] min 0.0 max 1000.0 default 0.0
inline constexpr Parameter<float> FD_RATE_ERR{"FD_RATE_ERR"};
/// Rate tracking failure trigger time [s] min 0.02 max 5.0 default 0.5
inline constexpr Parameter<float> FD_RATE_ERR_T{"FD_RATE_ERR_T"};
/// FailureDetector Max Tilt Error [deg] min -1 max 180 default 60
inline constexpr Parameter<float> FD_TILT_ERROR{"FD_TILT_ERROR"};
/// Tilt failure trigger time [s] min 0.02 max 5 default 1.0
inline constexpr Parameter<float> FD_TILT_ERROR_T{"FD_TILT_ERROR_T"};
/// Altitude control mode default 0
inline constexpr Parameter<int32_t> FLW_TGT_ALT_M{"FLW_TGT_ALT_M"};
/// Distance to follow target from [m] min 1.0 default 8.0
inline constexpr Parameter<float> FLW_TGT_DST{"FLW_TGT_DST"};
/// Follow Angle setting [deg] min -180.0 max 180.0 default 180.0
inline constexpr Parameter<float> FLW_TGT_FA{"FLW_TGT_FA"};
/// Follow target height [m] min 8.0 default 8.0
inline constexpr Parameter<float> FLW_TGT_HT{"FLW_TGT_HT"};
/// Max tangential velocity for follow orbit trajectory [m/s] min 0.0 max 20.0 default 5.0
inline constexpr Parameter<float> FLW_TGT_MAX_VEL{"FLW_TGT_MAX_VEL"};
/// Responsiveness to target movement in Target Estimator min 0.0 max 1.0 default 0.1
inline constexpr Parameter<float> FLW_TGT_RS{"FLW_TGT_RS"};
/// Acro body roll max rate setpoint [deg] min 10 max 720 default 90
inline constexpr Parameter<float> FW_ACRO_X_MAX{"FW_ACRO_X_MAX"};
/// Enable yaw rate controller in Acro default 0
inline constexpr Parameter<int32_t> FW_ACRO_YAW_EN{"FW_ACRO_YAW_EN"};
/// Acro body pitch max rate setpoint [deg] min 10 max 720 default 90
inline constexpr Parameter<float> FW_ACRO_Y_MAX{"FW_ACRO_Y_MAX"};
/// Acro body yaw max rate setpoint [deg] min 10 max 720 default 45
inline constexpr Parameter<float> FW_ACRO_Z_MAX{"FW_ACRO_Z_MAX"};
/// Airspeed scale with full flaps min 0.5 max 1 default 1.0
inline constexpr Parameter<float> FW_AIRSPD_FLP_SC{"FW_AIRSPD_FLP_SC"};
/// Maximum Airspeed (CAS) [m/s] min 0.5 default 20.0
inline constexpr Parameter<float> FW_AIRSPD_MAX{"FW_AIRSPD_MAX"};
/// Minimum Airspeed (CAS) [m/s] min 0.5 default 10.0
inline constexpr Parameter<float> FW_AIRSPD_MIN{"FW_AIRSPD_MIN"};
/// Stall Airspeed (CAS) [m/s] min 0.5 default 7.0
inline constexpr Parameter<float> FW_AIRSPD_STALL{"FW_AIRSPD_STALL"};
/// Trim (Cruise) Airspeed [m/s] min 0.5 default 15.0
inline constexpr Parameter<float> FW_AIRSPD_TRIM{"FW_AIRSPD_TRIM"};
/// Enable airspeed scaling default 1
inline constexpr Parameter<int32_t> FW_ARSP_SCALE_EN{"FW_ARSP_SCALE_EN"};
/// Controls when to apply the new gains default 2
inline constexpr Parameter<int32_t> FW_AT_APPLY{"FW_AT_APPLY"};
/// Tuning axes selection min 1 max 7 default 3
inline constexpr Parameter<int32_t> FW_AT_AXES{"FW_AT_AXES"};
/// Enable/disable auto tuning using a manual control AUX input min 0 max 6 default 0
inline constexpr Parameter<int32_t> FW_AT_MAN_AUX{"FW_AT_MAN_AUX"};
/// Start frequency of the injected signal [Hz] min 0.1 max 30.0 default 1.0
inline constexpr Parameter<float> FW_AT_SYSID_F0{"FW_AT_SYSID_F0"};
/// End frequency of the injected signal [Hz] min 0.1 max 30.0 default 10.0
inline constexpr Parameter<float> FW_AT_SYSID_F1{"FW_AT_SYSID_F1"};
/// Maneuver time for each axis [s] min 5 max 120 default 10.0
inline constexpr Parameter<float> FW_AT_SYSID_TIME{"FW_AT_SYSID_TIME"};
/// Input signal type default 1
inline constexpr Parameter<int32_t> FW_AT_SYSID_TYPE{"FW_AT_SYSID_TYPE"};
/// Enable throttle scale by battery level default 0
inline constexpr Parameter<int32_t> FW_BAT_SCALE_EN{"FW_BAT_SCALE_EN"};
/// Pitch trim increment at maximum airspeed min -0.5 max 0.5 default 0.0
inline constexpr Parameter<float> FW_DTRIM_P_VMAX{"FW_DTRIM_P_VMAX"};
/// Pitch trim increment at minimum airspeed min -0.5 max 0.5 default 0.0
inline constexpr Parameter<float> FW_DTRIM_P_VMIN{"FW_DTRIM_P_VMIN"};
/// Roll trim increment at maximum airspeed min -0.5 max 0.5 default 0.0
inline constexpr Parameter<float> FW_DTRIM_R_VMAX{"FW_DTRIM_R_VMAX"};
/// Roll trim increment at minimum airspeed min -0.5 max 0.5 default 0.0
inline constexpr Parameter<float> FW_DTRIM_R_VMIN{"FW_DTRIM_R_VMIN"};
/// Yaw trim increment at maximum airspeed min -0.5 max 0.5 default 0.0
inline constexpr Parameter<float> FW_DTRIM_Y_VMAX{"FW_DTRIM_Y_VMAX"};
/// Yaw trim increment at minimum airspeed min -0.5 max 0.5 default 0.0
inline constexpr Parameter<float> FW_DTRIM_Y_VMIN{"FW_DTRIM_Y_VMIN"};
/// Flaps setting during landing [norm] min 0.0 max 1.0 default 1.0
inline constexpr Parameter<float> FW_FLAPS_LND_SCL{"FW_FLAPS_LND_SCL"};
/// Flap input in manual flight default 0
inline constexpr Parameter<int32_t> FW_FLAPS_MAN{"FW_FLAPS_MAN"};
/// Flaps setting during take-off [norm] min 0.0 max 1.0 default 0.0
inline constexpr Parameter<float> FW_FLAPS_TO_SCL{"FW_FLAPS_TO_SCL"};
/// Enable rate gain compression default 1
inline constexpr Parameter<int32_t> FW_GC_EN{"FW_GC_EN"};
/// Compression gain lower limit min 0.0 max 1.0 default 0.3
inline constexpr Parameter<float> FW_GC_GAIN_MIN{"FW_GC_GAIN_MIN"};
/// Minimum groundspeed [m/s] min 0.0 max 40 default 5.0
inline constexpr Parameter<float> FW_GND_SPD_MIN{"FW_GND_SPD_MIN"};
/// GPS failure loiter time [s] min 0 default 30
inline constexpr Parameter<int32_t> FW_GPSF_LT{"FW_GPSF_LT"};
/// GPS failure fixed roll angle [deg] min 0.0 max 60.0 default 15.0
inline constexpr Parameter<float> FW_GPSF_R{"FW_GPSF_R"};
/// Trigger time [s] min 0.0 max 5.0 default 0.05
inline constexpr Parameter<float> FW_LAUN_AC_T{"FW_LAUN_AC_T"};
/// Trigger acceleration threshold [m/s^2] min 0 default 30.0
inline constexpr Parameter<float> FW_LAUN_AC_THLD{"FW_LAUN_AC_THLD"};
/// Launch climbout clearance altitude [m] min 0.0 default 5.0
inline constexpr Parameter<float> FW_LAUN_CLR_ALT{"FW_LAUN_CLR_ALT"};
/// Control surface launch delay [s] min 0.0 default 0.0
inline constexpr Parameter<float> FW_LAUN_CS_LK_DY{"FW_LAUN_CS_LK_DY"};
/// Fixed-wing launch detection default 0
inline constexpr Parameter<int32_t> FW_LAUN_DETCN_ON{"FW_LAUN_DETCN_ON"};
/// Motor delay [s] min 0.0 max 10.0 default 0.0
inline constexpr Parameter<float> FW_LAUN_MOT_DEL{"FW_LAUN_MOT_DEL"};
/// Bit mask to set the automatic landing abort conditions min 0 max 3 default 3
inline constexpr Parameter<int32_t> FW_LND_ABORT{"FW_LND_ABORT"};
/// Landing airspeed [m/s] min -1.0 default -1.0
inline constexpr Parameter<float> FW_LND_AIRSPD{"FW_LND_AIRSPD"};
/// Maximum landing slope angle [deg] min 1.0 max 45.0 default 5.0
inline constexpr Parameter<float> FW_LND_ANG{"FW_LND_ANG"};
/// Early landing configuration deployment default 0
inline constexpr Parameter<int32_t> FW_LND_EARLYCFG{"FW_LND_EARLYCFG"};
/// Landing flare altitude (relative to landing altitude) [m] min -1.0 default 0.5
inline constexpr Parameter<float> FW_LND_FLALT{"FW_LND_FLALT"};
/// Flare, maximum absolute pitch [deg] min 0 max 45.0 default 15.0
inline constexpr Parameter<float> FW_LND_FL_PMAX{"FW_LND_FL_PMAX"};
/// Flare, minimum absolute pitch [deg] min -5 max 15.0 default 2.5
inline constexpr Parameter<float> FW_LND_FL_PMIN{"FW_LND_FL_PMIN"};
/// Landing flare sink rate [m/s] min 0.0 max 2 default 0.25
inline constexpr Parameter<float> FW_LND_FL_SINK{"FW_LND_FL_SINK"};
/// Landing flare time [s] min -1.0 max 5.0 default 1.0
inline constexpr Parameter<float> FW_LND_FL_TIME{"FW_LND_FL_TIME"};
/// Landing touchdown nudging option min 0 max 2 default 2
inline constexpr Parameter<int32_t> FW_LND_NUDGE{"FW_LND_NUDGE"};
/// Parachute landing release altitude above ground [m] min 1.0 default 20.0
inline constexpr Parameter<float> FW_LND_PARA_ALT{"FW_LND_PARA_ALT"};
/// Enable parachute landing on mission landing approach default 0
inline constexpr Parameter<int32_t> FW_LND_PARA_EN{"FW_LND_PARA_EN"};
/// Sink rate under the deployed parachute [m/s] min 0.1 default 5.0
inline constexpr Parameter<float> FW_LND_PARA_SINK{"FW_LND_PARA_SINK"};
/// Maximum lateral position offset for the touchdown point [m] min 0.0 max 10.0 default 3.0
inline constexpr Parameter<float> FW_LND_TD_OFF{"FW_LND_TD_OFF"};
/// Landing touchdown time (since flare start) [s] min -1.0 max 5.0 default -1.0
inline constexpr Parameter<float> FW_LND_TD_TIME{"FW_LND_TD_TIME"};
/// Altitude time constant factor for landing and low-height flight min 0.2 max 1.0 default 1.0
inline constexpr Parameter<float> FW_LND_THRTC_SC{"FW_LND_THRTC_SC"};
/// Use terrain estimation during landing min 0 max 2 default 1
inline constexpr Parameter<int32_t> FW_LND_USETER{"FW_LND_USETER"};
/// Maximum manual pitch angle [deg] min 0.0 max 90.0 default 30.0
inline constexpr Parameter<float> FW_MAN_P_MAX{"FW_MAN_P_MAX"};
/// Manual pitch scale [norm] min 0.0 default 1.0
inline constexpr Parameter<float> FW_MAN_P_SC{"FW_MAN_P_SC"};
/// Maximum manual roll angle [deg] min 0.0 max 90.0 default 45.0
inline constexpr Parameter<float> FW_MAN_R_MAX{"FW_MAN_R_MAX"};
/// Manual roll scale [norm] min 0.0 max 1.0 default 1.0
inline constexpr Parameter<float> FW_MAN_R_SC{"FW_MAN_R_SC"};
/// Maximum manually added yaw rate [deg/s] min 0 default 30.0
inline constexpr Parameter<float> FW_MAN_YR_MAX{"FW_MAN_YR_MAX"};
/// Manual yaw scale [norm] min 0.0 default 1.0
inline constexpr Parameter<float> FW_MAN_Y_SC{"FW_MAN_Y_SC"};
/// Path navigation roll slew rate limit [deg/s] min 0 default 90.0
inline constexpr Parameter<float> FW_PN_R_SLEW_MAX{"FW_PN_R_SLEW_MAX"};
/// Custom stick configuration min 0 max 3 default 2
inline constexpr Parameter<int32_t> FW_POS_STK_CONF{"FW_POS_STK_CONF"};
/// Pitch rate derivative gain [%/rad/s] min 0.0 max 10 default 0.0
inline constexpr Parameter<float> FW_PR_D{"FW_PR_D"};
/// Pitch rate feed forward [%/rad/s] min -10.0 max 10.0 default 0.5
inline constexpr Parameter<float> FW_PR_FF{"FW_PR_FF"};
/// Pitch rate integrator gain [%/rad] min 0.0 max 10 default 0.1
inline constexpr Parameter<float> FW_PR_I{"FW_PR_I"};
/// Pitch rate integrator limit min 0.0 max 1.0 default 0.4
inline constexpr Parameter<float> FW_PR_IMAX{"FW_PR_IMAX"};
/// Pitch rate proportional gain [%/rad/s] min 0.0 max 10 default 0.08
inline constexpr Parameter<float> FW_PR_P{"FW_PR_P"};
/// Pitch setpoint offset (pitch at level flight) [deg] min -90.0 max 90.0 default 0.0
inline constexpr Parameter<float> FW_PSP_OFF{"FW_PSP_OFF"};
/// Maximum absolute pitch angle setpoint [deg] min 0.0 max 80.0 default 30.0
inline constexpr Parameter<float> FW_P_LIM_MAX{"FW_P_LIM_MAX"};
/// Minimum absolute pitch angle setpoint [deg] min -60.0 max 0.0 default -30.0
inline constexpr Parameter<float> FW_P_LIM_MIN{"FW_P_LIM_MIN"};
/// Maximum negative / down pitch rate setpoint [deg/s] min 0.0 max 180 default 60.0
inline constexpr Parameter<float> FW_P_RMAX_NEG{"FW_P_RMAX_NEG"};
/// Maximum positive / up pitch rate setpoint [deg/s] min 0.0 max 180 default 60.0
inline constexpr Parameter<float> FW_P_RMAX_POS{"FW_P_RMAX_POS"};
/// Attitude pitch time constant [s] min 0.2 max 1.0 default 0.4
inline constexpr Parameter<float> FW_P_TC{"FW_P_TC"};
/// Roll control to yaw control feedforward gain min 0.0 default 0.0
inline constexpr Parameter<float> FW_RLL_TO_YAW_FF{"FW_RLL_TO_YAW_FF"};
/// Roll rate derivative gain [%/rad/s] min 0.0 max 10 default 0.0
inline constexpr Parameter<float> FW_RR_D{"FW_RR_D"};
/// Roll rate feed forward [%/rad/s] min -10.0 max 10.0 default 0.5
inline constexpr Parameter<float> FW_RR_FF{"FW_RR_FF"};
/// Roll rate integrator gain [%/rad] min 0.0 max 10 default 0.1
inline constexpr Parameter<float> FW_RR_I{"FW_RR_I"};
/// Roll integrator limit min 0.0 max 1.0 default 0.2
inline constexpr Parameter<float> FW_RR_IMAX{"FW_RR_IMAX"};
/// Roll rate proportional gain [%/rad/s] min 0.0 max 10 default 0.05
inline constexpr Parameter<float> FW_RR_P{"FW_RR_P"};
/// Maximum roll angle setpoint [deg] min 35.0 max 75.0 default 50.0
inline constexpr Parameter<float> FW_R_LIM{"FW_R_LIM"};
/// Maximum roll rate setpoint [deg/s] min 0.0 max 180 default 70.0
inline constexpr Parameter<float> FW_R_RMAX{"FW_R_RMAX"};
/// Attitude Roll Time Constant [s] min 0.2 max 1.0 default 0.4
inline constexpr Parameter<float> FW_R_TC{"FW_R_TC"};
/// Service ceiling [m] min -1.0 default -1.0
inline constexpr Parameter<float> FW_SERVICE_CEIL{"FW_SERVICE_CEIL"};
/// Spoiler landing setting [norm] min 0.0 max 1.0 default 0.0
inline constexpr Parameter<float> FW_SPOILERS_LND{"FW_SPOILERS_LND"};
/// Spoiler input in manual flight default 0
inline constexpr Parameter<int32_t> FW_SPOILERS_MAN{"FW_SPOILERS_MAN"};
/// Throttle at max airspeed [norm] min 0 max 1 default 0.0
inline constexpr Parameter<float> FW_THR_ASPD_MAX{"FW_THR_ASPD_MAX"};
/// Throttle at min airspeed [norm] min 0 max 1 default 0.0
inline constexpr Parameter<float> FW_THR_ASPD_MIN{"FW_THR_ASPD_MIN"};
/// Idle throttle [norm] min 0.0 max 1.0 default 0.0
inline constexpr Parameter<float> FW_THR_IDLE{"FW_THR_IDLE"};
/// Throttle limit max [norm] min 0.0 max 1.0 default 1.0
inline constexpr Parameter<float> FW_THR_MAX{"FW_THR_MAX"};
/// Throttle limit min [norm] min 0.0 max 1.0 default 0.0
inline constexpr Parameter<float> FW_THR_MIN{"FW_THR_MIN"};
/// Throttle max slew rate [1/s] min 0.0 max 1.0 default 0.0
inline constexpr Parameter<float> FW_THR_SLEW_MAX{"FW_THR_SLEW_MAX"};
/// Trim throttle [norm] min 0.0 max 1.0 default 0.6
inline constexpr Parameter<float> FW_THR_TRIM{"FW_THR_TRIM"};
/// Takeoff Airspeed [m/s] min -1.0 default -1.0
inline constexpr Parameter<float> FW_TKO_AIRSPD{"FW_TKO_AIRSPD"};
/// Takeoff climbout duration [s] min 0.0 default 0.0
inline constexpr Parameter<float> FW_TKO_CLMB_T{"FW_TKO_CLMB_T"};
/// Minimum absolute pitch during takeoff [deg] min -5.0 max 80.0 default 10.0
inline constexpr Parameter<float> FW_TKO_PITCH_MIN{"FW_TKO_PITCH_MIN"};
/// Altitude error time constant [s] min 2.0 default 5.0
inline constexpr Parameter<float> FW_T_ALT_TC{"FW_T_ALT_TC"};
/// Maximum climb rate [m/s] min 1.0 default 5.0
inline constexpr Parameter<float> FW_T_CLMB_MAX{"FW_T_CLMB_MAX"};
/// Default target climbrate [m/s] min 0.1 default 3.0
inline constexpr Parameter<float> FW_T_CLMB_R_SP{"FW_T_CLMB_R_SP"};
/// Fast descend: minimum altitude error [m] min -1.0 default -1.0
inline constexpr Parameter<float> FW_T_F_ALT_ERR{"FW_T_F_ALT_ERR"};
/// Height rate feed forward min 0.0 max 1.0 default 0.5
inline constexpr Parameter<float> FW_T_HRATE_FF{"FW_T_HRATE_FF"};
/// Integrator gain pitch min 0.0 max 2.0 default 0.1
inline constexpr Parameter<float> FW_T_I_GAIN_PIT{"FW_T_I_GAIN_PIT"};
/// Pitch damping gain min 0.0 max 2.0 default 0.1
inline constexpr Parameter<float> FW_T_PTCH_DAMP{"FW_T_PTCH_DAMP"};
/// Roll -> Throttle feedforward min 0.0 max 20.0 default 15.0
inline constexpr Parameter<float> FW_T_RLL2THR{"FW_T_RLL2THR"};
/// Specific total energy balance rate feedforward gain min 0.5 max 3 default 1.0
inline constexpr Parameter<float> FW_T_SEB_R_FF{"FW_T_SEB_R_FF"};
/// Maximum descent rate [m/s] min 1.0 max 15.0 default 5.0
inline constexpr Parameter<float> FW_T_SINK_MAX{"FW_T_SINK_MAX"};
/// Minimum descent rate [m/s] min 1.0 default 2.0
inline constexpr Parameter<float> FW_T_SINK_MIN{"FW_T_SINK_MIN"};
/// Default target sinkrate [m/s] min 0.1 default 2.0
inline constexpr Parameter<float> FW_T_SINK_R_SP{"FW_T_SINK_R_SP"};
/// Speed <--> Altitude weight min 0.0 max 2.0 default 1.0
inline constexpr Parameter<float> FW_T_SPDWEIGHT{"FW_T_SPDWEIGHT"};
/// Specific total energy rate first order filter time constant [s] min 0.0 max 2 default 0.4
inline constexpr Parameter<float> FW_T_STE_R_TC{"FW_T_STE_R_TC"};
/// True airspeed error time constant [s] min 2.0 default 5.0
inline constexpr Parameter<float> FW_T_TAS_TC{"FW_T_TAS_TC"};
/// Throttle damping factor min 0.0 max 1.0 default 0.05
inline constexpr Parameter<float> FW_T_THR_DAMPING{"FW_T_THR_DAMPING"};
/// Integrator gain throttle min 0.0 max 1.0 default 0.02
inline constexpr Parameter<float> FW_T_THR_INTEG{"FW_T_THR_INTEG"};
/// Low-height threshold for tighter altitude tracking [m] min -1 default -1.0
inline constexpr Parameter<float> FW_T_THR_LOW_HGT{"FW_T_THR_LOW_HGT"};
/// Maximum vertical acceleration [m/s^2] min 1.0 max 10.0 default 7.0
inline constexpr Parameter<float> FW_T_VERT_ACC{"FW_T_VERT_ACC"};
/// Use airspeed for control default 1
inline constexpr Parameter<int32_t> FW_USE_AIRSPD{"FW_USE_AIRSPD"};
/// Wind-based airspeed scaling factor min 0 default 0.0
inline constexpr Parameter<float> FW_WIND_ARSP_SC{"FW_WIND_ARSP_SC"};
/// Height (AGL) of the wings when the aircraft is on the ground [m] min 0.0 default 0.5
inline constexpr Parameter<float> FW_WING_HEIGHT{"FW_WING_HEIGHT"};
/// The aircraft's wing span (length from tip to tip) [m] min 0.1 default 3.0
inline constexpr Parameter<float> FW_WING_SPAN{"FW_WING_SPAN"};
/// Max position reset distance [m] min -1.0 max 10000.0 default -1.0
inline constexpr Parameter<float> FW_WP_RST_DIST{"FW_WP_RST_DIST"};
/// Wheel steering rate feed forward [%/rad/s] min 0.0 max 10 default 0.2
inline constexpr Parameter<float> FW_WR_FF{"FW_WR_FF"};
/// Wheel steering rate integrator gain [%/rad] min 0.0 max 10 default 0.1
inline constexpr Parameter<float> FW_WR_I{"FW_WR_I"};
/// Wheel steering rate integrator limit min 0.0 max 1.0 default 0.4
inline constexpr Parameter<float> FW_WR_IMAX{"FW_WR_IMAX"};
/// Wheel steering rate proportional gain [%/rad/s] min 0.0 max 10 default 0.5
inline constexpr Parameter<float> FW_WR_P{"FW_WR_P"};
/// Enable wheel steering controller default 0
inline constexpr Parameter<int32_t> FW_W_EN{"FW_W_EN"};
/// Maximum wheel steering rate [deg/s] min 0.0 max 90.0 default 30.0
inline constexpr Parameter<float> FW_W_RMAX{"FW_W_RMAX"};
/// Yaw rate derivative gain [%/rad/s] min 0.0 max 10 default 0.0
inline constexpr Parameter<float> FW_YR_D{"FW_YR_D"};
/// Yaw rate feed forward [%/rad/s] min -10.0 max 10.0 default 0.3
inline constexpr Parameter<float> FW_YR_FF{"FW_YR_FF"};
/// Yaw rate integrator gain [%/rad] min 0.0 max 10 default 0.1
inline constexpr Parameter<float> FW_YR_I{"FW_YR_I"};
/// Yaw rate integrator limit min 0.0 max 1.0 default 0.2
inline constexpr Parameter<float> FW_YR_IMAX{"FW_YR_IMAX"};
/// Yaw rate proportional gain [%/rad/s] min 0.0 max 10 default 0.05
inline constexpr Parameter<float> FW_YR_P{"FW_YR_P"};
/// Maximum yaw rate setpoint [deg/s] min 0.0 max 180 default 50.0
inline constexpr Parameter<float> FW_Y_RMAX{"FW_Y_RMAX"};
/// Emergency geofence breach action min 0 max 5 default 2
inline constexpr Parameter<int32_t> GF_ACTION{"GF_ACTION"};
/// Max graph nodes for geofence avoidance in Return min 0 max 200 default 100
inline constexpr Parameter<int32_t> GF_AVOID_NODES{"GF_AVOID_NODES"};
/// Contingency geofence breach action min 0 max 5 default 2
inline constexpr Parameter<int32_t> GF_CONT_ACTION{"GF_CONT_ACTION"};
/// Contingency geofence horizontal margin [m] min 0 max 10000 default 0.0
inline constexpr Parameter<float> GF_CONT_H_MARGIN{"GF_CONT_H_MARGIN"};
/// Max horizontal distance from Home [m] min 0 max 10000 default 0.0
inline constexpr Parameter<float> GF_MAX_HOR_DIST{"GF_MAX_HOR_DIST"};
/// Max vertical distance from Home [m] min 0 max 10000 default 0.0
inline constexpr Parameter<float> GF_MAX_VER_DIST{"GF_MAX_VER_DIST"};
/// Geofence source min 0 max 1 default 0
inline constexpr Parameter<int32_t> GF_SOURCE{"GF_SOURCE"};
/// Integer bitmask controlling GNSS checks min 0 max 8191 default 6143
inline constexpr Parameter<int32_t> GNSS_CHECK{"GNSS_CHECK"};
/// Required EPH to use GNSS [m] min 0.1 max 100 default 3.0
inline constexpr Parameter<float> GNSS_REQ_EPH{"GNSS_REQ_EPH"};
/// Required EPV to use GNSS [m] min 0.1 max 100 default 5.0
inline constexpr Parameter<float> GNSS_REQ_EPV{"GNSS_REQ_EPV"};
/// Required GNSS fix default 3
inline constexpr Parameter<int32_t> GNSS_REQ_FIX{"GNSS_REQ_FIX"};
/// Maximum horizontal drift speed to use GNSS [m/s] min 0.1 max 1.0 default 0.1
inline constexpr Parameter<float> GNSS_REQ_HDRIFT{"GNSS_REQ_HDRIFT"};
/// Maximum horizontal kinematic inconsistency to use GNSS [m/s] min 0.1 max 20.0 default 2.0
inline constexpr Parameter<float> GNSS_REQ_HKIN{"GNSS_REQ_HKIN"};
/// Required satellite count to use GNSS min 4 max 12 default 6
inline constexpr Parameter<int32_t> GNSS_REQ_NSATS{"GNSS_REQ_NSATS"};
/// Maximum PDOP to use GNSS min 1.5 max 5.0 default 2.5
inline constexpr Parameter<float> GNSS_REQ_PDOP{"GNSS_REQ_PDOP"};
/// Required speed accuracy to use GNSS [m/s] min 0.5 max 5.0 default 0.5
inline constexpr Parameter<float> GNSS_REQ_SACC{"GNSS_REQ_SACC"};
/// Required GNSS health time on startup [s] min 0.1 default 10.0
inline constexpr Parameter<float> GNSS_REQ_TIME{"GNSS_REQ_TIME"};
/// Maximum vertical drift speed to use GNSS [m/s] min 0.1 max 1.5 default 0.2
inline constexpr Parameter<float> GNSS_REQ_VDRIFT{"GNSS_REQ_VDRIFT"};
/// GNSS Systems for Primary GPS (integer bitmask) min 0 max 63 default 0
inline constexpr Parameter<int32_t> GPS_1_GNSS{"GPS_1_GNSS"};
/// Protocol for Main GPS min 0 max 7 default 1
inline constexpr Parameter<int32_t> GPS_1_PROTOCOL{"GPS_1_PROTOCOL"};
/// GNSS Systems for Secondary GPS (integer bitmask) min 0 max 63 default 0
inline constexpr Parameter<int32_t> GPS_2_GNSS{"GPS_2_GNSS"};
/// Protocol for Secondary GPS min 0 max 6 default 1
inline constexpr Parameter<int32_t> GPS_2_PROTOCOL{"GPS_2_PROTOCOL"};
/// Wipes the flash config of UBX modules default 0
inline constexpr Parameter<int32_t> GPS_CFG_WIPE{"GPS_CFG_WIPE"};
/// Log GPS communication data min 0 max 2 default 0
inline constexpr Parameter<int32_t> GPS_DUMP_COMM{"GPS_DUMP_COMM"};
/// Satellite info (if available) min 0 max 3 default 0
inline constexpr Parameter<int32_t> GPS_SAT_INFO{"GPS_SAT_INFO"};
/// u-blox UART1 target baudrate [B/s] min 0 max 3000000 default 0
inline constexpr Parameter<int32_t> GPS_UBX_BAUD1{"GPS_UBX_BAUD1"};
/// u-blox UART2 baudrate [B/s] min 0 default 230400
inline constexpr Parameter<int32_t> GPS_UBX_BAUD2{"GPS_UBX_BAUD2"};
/// u-blox protocol configuration for interfaces min 0 max 63 default 0
inline constexpr Parameter<int32_t> GPS_UBX_CFG_INTF{"GPS_UBX_CFG_INTF"};
/// u-blox GPS DGNSS timeout [s] min 0 max 255 default 0
inline constexpr Parameter<int32_t> GPS_UBX_DGNSS_TO{"GPS_UBX_DGNSS_TO"};
/// u-blox GPS dynamic platform model min 0 max 8 default 7
inline constexpr Parameter<int32_t> GPS_UBX_DYNMODEL{"GPS_UBX_DYNMODEL"};
/// u-blox GPS jamming detection high sensitivity mode default 1
inline constexpr Parameter<int32_t> GPS_UBX_JAM_DET{"GPS_UBX_JAM_DET"};
/// u-blox GPS minimum satellite signal level for navigation [dBHz] min 0 max 255 default 0
inline constexpr Parameter<int32_t> GPS_UBX_MIN_CNO{"GPS_UBX_MIN_CNO"};
/// u-blox GPS minimum satellite elevation angle [deg] min 0 max 127 default 0
inline constexpr Parameter<int32_t> GPS_UBX_MIN_ELEV{"GPS_UBX_MIN_ELEV"};
/// u-blox GPS Mode min 0 max 8 default 0
inline constexpr Parameter<int32_t> GPS_UBX_MODE{"GPS_UBX_MODE"};
/// Enable MSM7 message output for PPK workflow default 0
inline constexpr Parameter<int32_t> GPS_UBX_PPK{"GPS_UBX_PPK"};
/// u-blox GPS output rate [Hz] min 0 max 25 default 0
inline constexpr Parameter<int32_t> GPS_UBX_RATE{"GPS_UBX_RATE"};
/// Enable spectrum analyzer (if available) default 0
inline constexpr Parameter<int32_t> GPS_UBX_SPECTRUM{"GPS_UBX_SPECTRUM"};
/// Gate size for acceleration fusion [SD] min 1.0 max 10.0 default 3.0
inline constexpr Parameter<float> HTE_ACC_GATE{"HTE_ACC_GATE"};
/// 1-sigma initial hover thrust uncertainty [normalized_thrust] min 0.0 max 1.0 default 0.1
inline constexpr Parameter<float> HTE_HT_ERR_INIT{"HTE_HT_ERR_INIT"};
/// Hover thrust process noise [normalized_thrust/s] min 0.0001 max 1.0 default 0.0036
inline constexpr Parameter<float> HTE_HT_NOISE{"HTE_HT_NOISE"};
/// Max deviation from MPC_THR_HOVER [normalized_thrust] min 0.01 max 0.4 default 0.2
inline constexpr Parameter<float> HTE_THR_RANGE{"HTE_THR_RANGE"};
/// Horizontal velocity threshold for sensitivity reduction [m/s] min 1.0 max 20.0 default 10.0
inline constexpr Parameter<float> HTE_VXY_THR{"HTE_VXY_THR"};
/// Vertical velocity threshold for sensitivity reduction [m/s] min 1.0 max 10.0 default 2.0
inline constexpr Parameter<float> HTE_VZ_THR{"HTE_VZ_THR"};
/// Low pass filter cutoff frequency for accel [Hz] min 0 max 1000 default 30.0
inline constexpr Parameter<float> IMU_ACCEL_CUTOFF{"IMU_ACCEL_CUTOFF"};
/// Cutoff frequency for angular acceleration (D-Term filter) [Hz] min 0 max 1000 default 20.0
inline constexpr Parameter<float> IMU_DGYRO_CUTOFF{"IMU_DGYRO_CUTOFF"};
/// IMU gyro auto calibration enable default 1
inline constexpr Parameter<int32_t> IMU_GYRO_CAL_EN{"IMU_GYRO_CAL_EN"};
/// Low pass filter cutoff frequency for gyro [Hz] min 0 max 1000 default 40.0
inline constexpr Parameter<float> IMU_GYRO_CUTOFF{"IMU_GYRO_CUTOFF"};
/// IMU gyro ESC notch filter bandwidth [Hz] min 5 max 30 default 15.0
inline constexpr Parameter<float> IMU_GYRO_DNF_BW{"IMU_GYRO_DNF_BW"};
/// IMU gyro dynamic notch filtering min 0 max 3 default 0
inline constexpr Parameter<int32_t> IMU_GYRO_DNF_EN{"IMU_GYRO_DNF_EN"};
/// IMU gyro dynamic notch filter harmonics min 1 max 7 default 3
inline constexpr Parameter<int32_t> IMU_GYRO_DNF_HMC{"IMU_GYRO_DNF_HMC"};
/// IMU gyro dynamic notch filter minimum frequency [Hz] default 25.0
inline constexpr Parameter<float> IMU_GYRO_DNF_MIN{"IMU_GYRO_DNF_MIN"};
/// IMU gyro FFT enable default 0
inline constexpr Parameter<int32_t> IMU_GYRO_FFT_EN{"IMU_GYRO_FFT_EN"};
/// IMU gyro FFT length default 512
inline constexpr Parameter<int32_t> IMU_GYRO_FFT_LEN{"IMU_GYRO_FFT_LEN"};
/// IMU gyro FFT maximum frequency [Hz] min 1 max 1000 default 150.0
inline constexpr Parameter<float> IMU_GYRO_FFT_MAX{"IMU_GYRO_FFT_MAX"};
/// IMU gyro FFT minimum frequency [Hz] min 1 max 1000 default 30.0
inline constexpr Parameter<float> IMU_GYRO_FFT_MIN{"IMU_GYRO_FFT_MIN"};
/// IMU gyro FFT SNR min -2 max 30 default 7.0
inline constexpr Parameter<float> IMU_GYRO_FFT_SNR{"IMU_GYRO_FFT_SNR"};
/// Notch filter 0 bandwidth for gyro [Hz] min 0 max 100 default 20.0
inline constexpr Parameter<float> IMU_GYRO_NF0_BW{"IMU_GYRO_NF0_BW"};
/// Notch filter 0 frequency for gyro [Hz] min 0 max 1000 default 0.0
inline constexpr Parameter<float> IMU_GYRO_NF0_FRQ{"IMU_GYRO_NF0_FRQ"};
/// Notch filter 1 bandwidth for gyro [Hz] min 0 max 100 default 20.0
inline constexpr Parameter<float> IMU_GYRO_NF1_BW{"IMU_GYRO_NF1_BW"};
/// Notch filter 1 frequency for gyro [Hz] min 0 max 1000 default 0.0
inline constexpr Parameter<float> IMU_GYRO_NF1_FRQ{"IMU_GYRO_NF1_FRQ"};
/// Gyro control data maximum publication rate (inner loop rate) [Hz] min 100 max 2000 default 400
inline constexpr Parameter<int32_t> IMU_GYRO_RATEMAX{"IMU_GYRO_RATEMAX"};
/// IMU integration rate [Hz] min 100 max 1000 default 200
inline constexpr Parameter<int32_t> IMU_INTEG_RATE{"IMU_INTEG_RATE"};
/// Fixed-wing land detector: Max airspeed [m/s] min 2 max 30 default 6.0
inline constexpr Parameter<float> LNDFW_AIRSPD_MAX{"LNDFW_AIRSPD_MAX"};
/// Fixed-wing land detector: max rotational speed [deg/s] default 0.5
inline constexpr Parameter<float> LNDFW_ROT_MAX{"LNDFW_ROT_MAX"};
/// Fixed-wing land detection trigger time [s] min 0.1 default 2.0
inline constexpr Parameter<float> LNDFW_TRIG_TIME{"LNDFW_TRIG_TIME"};
/// Fixed-wing land detector: Max horizontal velocity threshold [m/s] min 0.5 max 20 default 5.0
inline constexpr Parameter<float> LNDFW_VEL_XY_MAX{"LNDFW_VEL_XY_MAX"};
/// Fixed-wing land detector: Max vertiacal velocity threshold [m/s] min 0.1 max 20 default 1.0
inline constexpr Parameter<float> LNDFW_VEL_Z_MAX{"LNDFW_VEL_Z_MAX"};
/// Fixed-wing land detector: Max horizontal acceleration [m/s^2] min 2 max 30 default 8.0
inline constexpr Parameter<float> LNDFW_XYACC_MAX{"LNDFW_XYACC_MAX"};
/// Ground effect altitude for multicopters [m] min -1 default 2.0
inline constexpr Parameter<float> LNDMC_ALT_GND{"LNDMC_ALT_GND"};
/// Multicopter max rotational speed [deg/s] default 20.0
inline constexpr Parameter<float> LNDMC_ROT_MAX{"LNDMC_ROT_MAX"};
/// Multicopter max horizontal velocity [m/s] default 1.5
inline constexpr Parameter<float> LNDMC_XY_VEL_MAX{"LNDMC_XY_VEL_MAX"};
/// Multicopter vertical velocity threshold [m/s] min 0 default 0.25
inline constexpr Parameter<float> LNDMC_Z_VEL_MAX{"LNDMC_Z_VEL_MAX"};
/// Total flight time in microseconds min 0 default 0
inline constexpr Parameter<int32_t> LND_FLIGHT_T_HI{"LND_FLIGHT_T_HI"};
/// Total flight time in microseconds min 0 default 0
inline constexpr Parameter<int32_t> LND_FLIGHT_T_LO{"LND_FLIGHT_T_LO"};
/// Accelerometer xy noise density [m/s^2/sqrt(Hz)] min 1e-05 max 2 default 0.012
inline constexpr Parameter<float> LPE_ACC_XY{"LPE_ACC_XY"};
/// Accelerometer z noise density [m/s^2/sqrt(Hz)] min 1e-05 max 2 default 0.02
inline constexpr Parameter<float> LPE_ACC_Z{"LPE_ACC_Z"};
/// Barometric pressure altitude z standard deviation [m] min 0.01 max 100 default 3.0
inline constexpr Parameter<float> LPE_BAR_Z{"LPE_BAR_Z"};
/// Local position estimator enable (unsupported) default 0
inline constexpr Parameter<int32_t> LPE_EN{"LPE_EN"};
/// Max EPH allowed for GPS initialization [m] min 1.0 max 5.0 default 3.0
inline constexpr Parameter<float> LPE_EPH_MAX{"LPE_EPH_MAX"};
/// Max EPV allowed for GPS initialization [m] min 1.0 max 5.0 default 5.0
inline constexpr Parameter<float> LPE_EPV_MAX{"LPE_EPV_MAX"};
/// Enable fake global position for optical flow min 0 max 1 default 0
inline constexpr Parameter<int32_t> LPE_FAKE_ORIGIN{"LPE_FAKE_ORIGIN"};
/// Flow gyro high pass filter cut off frequency [Hz] min 0 max 2 default 0.001
inline constexpr Parameter<float> LPE_FGYRO_HP{"LPE_FGYRO_HP"};
/// Optical flow z offset from center [m] min -1 max 1 default 0.0
inline constexpr Parameter<float> LPE_FLW_OFF_Z{"LPE_FLW_OFF_Z"};
/// Optical flow minimum quality threshold min 0 max 255 default 150
inline constexpr Parameter<int32_t> LPE_FLW_QMIN{"LPE_FLW_QMIN"};
/// Optical flow rotation (roll/pitch) noise gain [m/s/rad] min 0.1 max 10.0 default 7.0
inline constexpr Parameter<float> LPE_FLW_R{"LPE_FLW_R"};
/// Optical flow angular velocity noise gain [m/rad] min 0.0 max 10.0 default 7.0
inline constexpr Parameter<float> LPE_FLW_RR{"LPE_FLW_RR"};
/// Optical flow scale [m] min 0.1 max 10.0 default 1.3
inline constexpr Parameter<float> LPE_FLW_SCALE{"LPE_FLW_SCALE"};
/// Integer bitmask controlling data fusion min 0 max 255 default 145
inline constexpr Parameter<int32_t> LPE_FUSION{"LPE_FUSION"};
/// GPS delay compensation [s] min 0 max 0.4 default 0.29
inline constexpr Parameter<float> LPE_GPS_DELAY{"LPE_GPS_DELAY"};
/// GPS xy velocity standard deviation [m/s] min 0.01 max 2 default 0.25
inline constexpr Parameter<float> LPE_GPS_VXY{"LPE_GPS_VXY"};
/// GPS z velocity standard deviation [m/s] min 0.01 max 2 default 0.25
inline constexpr Parameter<float> LPE_GPS_VZ{"LPE_GPS_VZ"};
/// Minimum GPS xy standard deviation, uses reported EPH if greater [m] min 0.01 max 5 default 1.0
inline constexpr Parameter<float> LPE_GPS_XY{"LPE_GPS_XY"};
/// Minimum GPS z standard deviation, uses reported EPV if greater [m] min 0.01 max 200 default 3.0
inline constexpr Parameter<float> LPE_GPS_Z{"LPE_GPS_Z"};
/// Land detector xy velocity standard deviation [m/s] min 0.01 max 10.0 default 0.05
inline constexpr Parameter<float> LPE_LAND_VXY{"LPE_LAND_VXY"};
/// Land detector z standard deviation [m] min 0.001 max 10.0 default 0.03
inline constexpr Parameter<float> LPE_LAND_Z{"LPE_LAND_Z"};
/// Local origin latitude for nav w/o GPS [deg] min -90 max 90 default 47.397742
inline constexpr Parameter<float> LPE_LAT{"LPE_LAT"};
/// Lidar z offset from center of vehicle +down [m] min -1 max 1 default 0.0
inline constexpr Parameter<float> LPE_LDR_OFF_Z{"LPE_LDR_OFF_Z"};
/// Lidar z standard deviation [m] min 0.01 max 1 default 0.03
inline constexpr Parameter<float> LPE_LDR_Z{"LPE_LDR_Z"};
/// Local origin longitude for nav w/o GPS [deg] min -180 max 180 default 8.545594
inline constexpr Parameter<float> LPE_LON{"LPE_LON"};
/// Minimum landing target standard covariance [m^2] min 0.0 max 10 default 0.0001
inline constexpr Parameter<float> LPE_LT_COV{"LPE_LT_COV"};
/// Accel bias propagation noise density [m/s^3/sqrt(Hz)] min 0 max 1 default 0.001
inline constexpr Parameter<float> LPE_PN_B{"LPE_PN_B"};
/// Position propagation noise density [m/s/sqrt(Hz)] min 0 max 1 default 0.1
inline constexpr Parameter<float> LPE_PN_P{"LPE_PN_P"};
/// Terrain random walk noise density [m/s/sqrt(Hz)] min 0 max 1 default 0.001
inline constexpr Parameter<float> LPE_PN_T{"LPE_PN_T"};
/// Velocity propagation noise density [m/s^2/sqrt(Hz)] min 0 max 1 default 0.1
inline constexpr Parameter<float> LPE_PN_V{"LPE_PN_V"};
/// Sonar z offset from center of vehicle +down [m] min -1 max 1 default 0.0
inline constexpr Parameter<float> LPE_SNR_OFF_Z{"LPE_SNR_OFF_Z"};
/// Sonar z standard deviation [m] min 0.01 max 1 default 0.05
inline constexpr Parameter<float> LPE_SNR_Z{"LPE_SNR_Z"};
/// Terrain maximum percent grade [%] min 0 max 100 default 1.0
inline constexpr Parameter<float> LPE_T_MAX_GRADE{"LPE_T_MAX_GRADE"};
/// Vicon position standard deviation [m] min 0.0001 max 1 default 0.001
inline constexpr Parameter<float> LPE_VIC_P{"LPE_VIC_P"};
/// Vision delay compensation [s] min 0 max 0.1 default 0.1
inline constexpr Parameter<float> LPE_VIS_DELAY{"LPE_VIS_DELAY"};
/// Vision xy standard deviation [m] min 0.01 max 1 default 0.1
inline constexpr Parameter<float> LPE_VIS_XY{"LPE_VIS_XY"};
/// Vision z standard deviation [m] min 0.01 max 100 default 0.5
inline constexpr Parameter<float> LPE_VIS_Z{"LPE_VIS_Z"};
/// Required velocity xy standard deviation to publish position [m/s] min 0.01 max 1.0 default 0.3
inline constexpr Parameter<float> LPE_VXY_PUB{"LPE_VXY_PUB"};
/// Cut frequency for state publication [Hz] min 5 max 1000 default 5.0
inline constexpr Parameter<float> LPE_X_LP{"LPE_X_LP"};
/// Required z standard deviation to publish altitude/ terrain [m] min 0.3 max 5.0 default 1.0
inline constexpr Parameter<float> LPE_Z_PUB{"LPE_Z_PUB"};
/// Enable arm/disarm stick gesture default 1
inline constexpr Parameter<int32_t> MAN_ARM_GESTURE{"MAN_ARM_GESTURE"};
/// Deadzone for sticks (only specific use cases) min 0 max 1 default 0.1
inline constexpr Parameter<float> MAN_DEADZONE{"MAN_DEADZONE"};
/// Trigger time for kill stick gesture [s] min -1 max 15 default -1.0
inline constexpr Parameter<float> MAN_KILL_GEST_T{"MAN_KILL_GEST_T"};
/// Manual control override speed threshold [1/s] min -1 max 10.0 default 1
inline constexpr Parameter<float> MAN_OVERRIDE_SPD{"MAN_OVERRIDE_SPD"};
/// Broadcast heartbeats on local network for MAVLink instance 0 default 1
inline constexpr Parameter<int32_t> MAV_0_BROADCAST{"MAV_0_BROADCAST"};
/// Enable serial flow control for instance 0 default 2
inline constexpr Parameter<int32_t> MAV_0_FLOW_CTRL{"MAV_0_FLOW_CTRL"};
/// Enable MAVLink Message forwarding for instance 0 default 1
inline constexpr Parameter<int32_t> MAV_0_FORWARD{"MAV_0_FORWARD"};
/// Configures the frequency of HIGH_LATENCY2 stream for instance 0 [Hz] min 0.0 max 50.0 default 0.015
inline constexpr Parameter<float> MAV_0_HL_FREQ{"MAV_0_HL_FREQ"};
/// MAVLink Mode for instance 0 default 0
inline constexpr Parameter<int32_t> MAV_0_MODE{"MAV_0_MODE"};
/// Enable software throttling of mavlink on instance 0 default 1
inline constexpr Parameter<int32_t> MAV_0_RADIO_CTL{"MAV_0_RADIO_CTL"};
/// Maximum MAVLink sending rate for instance 0 [B/s] min 0 default 2000
inline constexpr Parameter<int32_t> MAV_0_RATE{"MAV_0_RATE"};
/// MAVLink Partner IP for instance 0 default 0
inline constexpr Parameter<int32_t> MAV_0_REMOTE_IP{"MAV_0_REMOTE_IP"};
/// MAVLink Remote Port for instance 0 default 14550
inline constexpr Parameter<int32_t> MAV_0_REMOTE_PRT{"MAV_0_REMOTE_PRT"};
/// MAVLink Network Port for instance 0 default 14556
inline constexpr Parameter<int32_t> MAV_0_UDP_PRT{"MAV_0_UDP_PRT"};
/// Broadcast heartbeats on local network for MAVLink instance 1 default 0
inline constexpr Parameter<int32_t> MAV_1_BROADCAST{"MAV_1_BROADCAST"};
/// Enable serial flow control for instance 1 default 2
inline constexpr Parameter<int32_t> MAV_1_FLOW_CTRL{"MAV_1_FLOW_CTRL"};
/// Enable MAVLink Message forwarding for instance 1 default 0
inline constexpr Parameter<int32_t> MAV_1_FORWARD{"MAV_1_FORWARD"};
/// Configures the frequency of HIGH_LATENCY2 stream for instance 1 [Hz] min 0.0 max 50.0 default 0.015
inline constexpr Parameter<float> MAV_1_HL_FREQ{"MAV_1_HL_FREQ"};
/// MAVLink Mode for instance 1 default 2
inline constexpr Parameter<int32_t> MAV_1_MODE{"MAV_1_MODE"};
/// Enable software throttling of mavlink on instance 1 default 1
inline constexpr Parameter<int32_t> MAV_1_RADIO_CTL{"MAV_1_RADIO_CTL"};
/// Maximum MAVLink sending rate for instance 1 [B/s] min 0 default 0
inline constexpr Parameter<int32_t> MAV_1_RATE{"MAV_1_RATE"};
/// MAVLink Partner IP for instance 1 default 0
inline constexpr Parameter<int32_t> MAV_1_REMOTE_IP{"MAV_1_REMOTE_IP"};
/// MAVLink Remote Port for instance 1 default 0
inline constexpr Parameter<int32_t> MAV_1_REMOTE_PRT{"MAV_1_REMOTE_PRT"};
/// MAVLink Network Port for instance 1 default 0
inline constexpr Parameter<int32_t> MAV_1_UDP_PRT{"MAV_1_UDP_PRT"};
/// Broadcast heartbeats on local network for MAVLink instance 2 default 0
inline constexpr Parameter<int32_t> MAV_2_BROADCAST{"MAV_2_BROADCAST"};
/// Enable serial flow control for instance 2 default 2
inline constexpr Parameter<int32_t> MAV_2_FLOW_CTRL{"MAV_2_FLOW_CTRL"};
/// Enable MAVLink Message forwarding for instance 2 default 0
inline constexpr Parameter<int32_t> MAV_2_FORWARD{"MAV_2_FORWARD"};
/// Configures the frequency of HIGH_LATENCY2 stream for instance 2 [Hz] min 0.0 max 50.0 default 0.015
inline constexpr Parameter<float> MAV_2_HL_FREQ{"MAV_2_HL_FREQ"};
/// MAVLink Mode for instance 2 default 0
inline constexpr Parameter<int32_t> MAV_2_MODE{"MAV_2_MODE"};
/// Enable software throttling of mavlink on instance 2 default 1
inline constexpr Parameter<int32_t> MAV_2_RADIO_CTL{"MAV_2_RADIO_CTL"};
/// Maximum MAVLink sending rate for instance 2 [B/s] min 0 default 0
inline constexpr Parameter<int32_t> MAV_2_RATE{"MAV_2_RATE"};
/// MAVLink Partner IP for instance 2 default 0
inline constexpr Parameter<int32_t> MAV_2_REMOTE_IP{"MAV_2_REMOTE_IP"};
/// MAVLink Remote Port for instance 2 default 0
inline constexpr Parameter<int32_t> MAV_2_REMOTE_PRT{"MAV_2_REMOTE_PRT"};
/// MAVLink Network Port for instance 2 default 0
inline constexpr Parameter<int32_t> MAV_2_UDP_PRT{"MAV_2_UDP_PRT"};
/// MAVLink component ID min 1 max 250 default 1
inline constexpr Parameter<int32_t> MAV_COMP_ID{"MAV_COMP_ID"};
/// Forward external setpoint messages default 1
inline constexpr Parameter<int32_t> MAV_FWDEXTSP{"MAV_FWDEXTSP"};
/// Parameter hash check default 1
inline constexpr Parameter<int32_t> MAV_HASH_CHK_EN{"MAV_HASH_CHK_EN"};
/// Heartbeat message forwarding default 1
inline constexpr Parameter<int32_t> MAV_HB_FORW_EN{"MAV_HB_FORW_EN"};
/// MAVLink protocol version default 2
inline constexpr Parameter<int32_t> MAV_PROTO_VER{"MAV_PROTO_VER"};
/// Timeout in seconds for the RADIO_STATUS reports coming in [s] min 1 max 250 default 5
inline constexpr Parameter<int32_t> MAV_RADIO_TOUT{"MAV_RADIO_TOUT"};
/// MAVLink SiK Radio ID min -1 max 240 default 0
inline constexpr Parameter<int32_t> MAV_SIK_RADIO_ID{"MAV_SIK_RADIO_ID"};
/// MAVLink system ID min 1 max 2147483647 default 1
inline constexpr Parameter<int32_t> MAV_SYS_ID{"MAV_SYS_ID"};
/// Enable MAVLink forwarding on TELEM2 default 0
inline constexpr Parameter<int32_t> MAV_S_FORWARD{"MAV_S_FORWARD"};
/// MAVLink Mode for SOM to FMU communication channel default 11
inline constexpr Parameter<int32_t> MAV_S_MODE{"MAV_S_MODE"};
/// MAVLink airframe type min 0 max 23 default 0
inline constexpr Parameter<int32_t> MAV_TYPE{"MAV_TYPE"};
/// Use/Accept HIL GPS message even if not in HIL mode default 0
inline constexpr Parameter<int32_t> MAV_USEHILGPS{"MAV_USEHILGPS"};
/// Enable online mag bias calibration default 0
inline constexpr Parameter<int32_t> MBE_ENABLE{"MBE_ENABLE"};
/// Mag bias estimator learning gain min 0.1 max 100 default 18.0
inline constexpr Parameter<float> MBE_LEARN_GAIN{"MBE_LEARN_GAIN"};
/// Acro mode roll, pitch expo factor min 0 max 1 default 0.0
inline constexpr Parameter<float> MC_ACRO_EXPO{"MC_ACRO_EXPO"};
/// Acro mode yaw expo factor min 0 max 1 default 0.0
inline constexpr Parameter<float> MC_ACRO_EXPO_Y{"MC_ACRO_EXPO_Y"};
/// Acro mode maximum pitch rate [deg/s] min 0.0 max 1800.0 default 100.0
inline constexpr Parameter<float> MC_ACRO_P_MAX{"MC_ACRO_P_MAX"};
/// Acro mode maximum roll rate [deg/s] min 0.0 max 1800.0 default 100.0
inline constexpr Parameter<float> MC_ACRO_R_MAX{"MC_ACRO_R_MAX"};
/// Acro mode roll, pitch super expo factor min 0 max 0.95 default 0.0
inline constexpr Parameter<float> MC_ACRO_SUPEXPO{"MC_ACRO_SUPEXPO"};
/// Acro mode yaw super expo factor min 0 max 0.95 default 0.0
inline constexpr Parameter<float> MC_ACRO_SUPEXPOY{"MC_ACRO_SUPEXPOY"};
/// Acro mode maximum yaw rate [deg/s] min 0.0 max 1800.0 default 100.0
inline constexpr Parameter<float> MC_ACRO_Y_MAX{"MC_ACRO_Y_MAX"};
/// Multicopter air-mode default 0
inline constexpr Parameter<int32_t> MC_AIRMODE{"MC_AIRMODE"};
/// Controls when to apply the new gains default 1
inline constexpr Parameter<int32_t> MC_AT_APPLY{"MC_AT_APPLY"};
/// Multicopter autotune module enable default 0
inline constexpr Parameter<int32_t> MC_AT_EN{"MC_AT_EN"};
/// Desired angular rate closed-loop rise time [s] min 0.01 max 0.5 default 0.14
inline constexpr Parameter<float> MC_AT_RISE_TIME{"MC_AT_RISE_TIME"};
/// Amplitude of the injected signal min 0.1 max 6.0 default 0.7
inline constexpr Parameter<float> MC_AT_SYSID_AMP{"MC_AT_SYSID_AMP"};
/// Battery power level scaler default 0
inline constexpr Parameter<int32_t> MC_BAT_SCALE_EN{"MC_BAT_SCALE_EN"};
/// Enable rate gain compression default 0
inline constexpr Parameter<int32_t> MC_GC_EN{"MC_GC_EN"};
/// Compression gain lower limit min 0.0 max 1.0 default 0.3
inline constexpr Parameter<float> MC_GC_GAIN_MIN{"MC_GC_GAIN_MIN"};
/// Manual tilt input filter time constant [s] min 0.0 max 2.0 default 0.0
inline constexpr Parameter<float> MC_MAN_TILT_TAU{"MC_MAN_TILT_TAU"};
/// Maximum radius of orbit [m] min 1.0 max 10000.0 default 1000.0
inline constexpr Parameter<float> MC_ORBIT_RAD_MAX{"MC_ORBIT_RAD_MAX"};
/// Yaw behaviour during orbit flight default 0
inline constexpr Parameter<int32_t> MC_ORBIT_YAW_MOD{"MC_ORBIT_YAW_MOD"};
/// Pitch rate D gain min 0.0 default 0.003
inline constexpr Parameter<float> MC_PITCHRATE_D{"MC_PITCHRATE_D"};
/// Pitch rate feedforward min 0.0 default 0.0
inline constexpr Parameter<float> MC_PITCHRATE_FF{"MC_PITCHRATE_FF"};
/// Pitch rate I gain min 0.0 default 0.2
inline constexpr Parameter<float> MC_PITCHRATE_I{"MC_PITCHRATE_I"};
/// Pitch rate controller gain min 0.01 max 5.0 default 1.0
inline constexpr Parameter<float> MC_PITCHRATE_K{"MC_PITCHRATE_K"};
/// Max pitch rate [deg/s] min 0.0 max 1800.0 default 220.0
inline constexpr Parameter<float> MC_PITCHRATE_MAX{"MC_PITCHRATE_MAX"};
/// Pitch rate P gain min 0.01 max 0.6 default 0.15
inline constexpr Parameter<float> MC_PITCHRATE_P{"MC_PITCHRATE_P"};
/// Pitch P gain min 0.0 max 12 default 4.0
inline constexpr Parameter<float> MC_PITCH_P{"MC_PITCH_P"};
/// Gyroscopic torque compensation gain min 0.0 max 1.0 default 0.0
inline constexpr Parameter<float> MC_PRECESS_GAIN{"MC_PRECESS_GAIN"};
/// Pitch rate integrator limit min 0.0 default 0.3
inline constexpr Parameter<float> MC_PR_INT_LIM{"MC_PR_INT_LIM"};
/// Attitude reference-model feed-forward gain min 0.0 max 1.0 default 0.0
inline constexpr Parameter<float> MC_REF_FF{"MC_REF_FF"};
/// Feed-forward angular-rate cap; 0 = disabled [deg/s] min 0.0 max 1800.0 default 100.0
inline constexpr Parameter<float> MC_REF_FF_MAX{"MC_REF_FF_MAX"};
/// Attitude reference-model natural frequency [rad/s] min 1.0 max 200.0 default 50.0
inline constexpr Parameter<float> MC_REF_W_N{"MC_REF_W_N"};
/// Roll rate D gain min 0.0 max 0.01 default 0.003
inline constexpr Parameter<float> MC_ROLLRATE_D{"MC_ROLLRATE_D"};
/// Roll rate feedforward min 0.0 default 0.0
inline constexpr Parameter<float> MC_ROLLRATE_FF{"MC_ROLLRATE_FF"};
/// Roll rate I gain min 0.0 default 0.2
inline constexpr Parameter<float> MC_ROLLRATE_I{"MC_ROLLRATE_I"};
/// Roll rate controller gain min 0.01 max 5.0 default 1.0
inline constexpr Parameter<float> MC_ROLLRATE_K{"MC_ROLLRATE_K"};
/// Max roll rate [deg/s] min 0.0 max 1800.0 default 220.0
inline constexpr Parameter<float> MC_ROLLRATE_MAX{"MC_ROLLRATE_MAX"};
/// Roll rate P gain min 0.01 max 0.5 default 0.15
inline constexpr Parameter<float> MC_ROLLRATE_P{"MC_ROLLRATE_P"};
/// Roll P gain min 0.0 max 12 default 4.0
inline constexpr Parameter<float> MC_ROLL_P{"MC_ROLL_P"};
/// Roll rate integrator limit min 0.0 default 0.3
inline constexpr Parameter<float> MC_RR_INT_LIM{"MC_RR_INT_LIM"};
/// Default horizontal velocity limit [m/s] min 0.1 default 3.0
inline constexpr Parameter<float> MC_SLOW_DEF_HVEL{"MC_SLOW_DEF_HVEL"};
/// Default vertical velocity limit [m/s] min 0.1 default 1.0
inline constexpr Parameter<float> MC_SLOW_DEF_VVEL{"MC_SLOW_DEF_VVEL"};
/// Default yaw rate limit [deg/s] min 1 default 45.0
inline constexpr Parameter<float> MC_SLOW_DEF_YAWR{"MC_SLOW_DEF_YAWR"};
/// Manual input mapped to scale horizontal velocity in position slow mode default 0
inline constexpr Parameter<int32_t> MC_SLOW_MAP_HVEL{"MC_SLOW_MAP_HVEL"};
/// Gimbal pitch rate control input in position slow mode default 0
inline constexpr Parameter<int32_t> MC_SLOW_MAP_PTCH{"MC_SLOW_MAP_PTCH"};
/// Manual input mapped to scale vertical velocity in position slow mode default 0
inline constexpr Parameter<int32_t> MC_SLOW_MAP_VVEL{"MC_SLOW_MAP_VVEL"};
/// Manual input mapped to scale yaw rate in position slow mode default 0
inline constexpr Parameter<int32_t> MC_SLOW_MAP_YAWR{"MC_SLOW_MAP_YAWR"};
/// Horizontal velocity lower limit [m/s] min 0.1 default 0.3
inline constexpr Parameter<float> MC_SLOW_MIN_HVEL{"MC_SLOW_MIN_HVEL"};
/// Vertical velocity lower limit [m/s] min 0.1 default 0.3
inline constexpr Parameter<float> MC_SLOW_MIN_VVEL{"MC_SLOW_MIN_VVEL"};
/// Yaw rate lower limit [deg/s] min 1 default 3.0
inline constexpr Parameter<float> MC_SLOW_MIN_YAWR{"MC_SLOW_MIN_YAWR"};
/// Yaw rate D gain min 0.0 default 0.0
inline constexpr Parameter<float> MC_YAWRATE_D{"MC_YAWRATE_D"};
/// Yaw rate feedforward min 0.0 default 0.0
inline constexpr Parameter<float> MC_YAWRATE_FF{"MC_YAWRATE_FF"};
/// Yaw rate I gain min 0.0 default 0.1
inline constexpr Parameter<float> MC_YAWRATE_I{"MC_YAWRATE_I"};
/// Yaw rate controller gain min 0.01 max 5.0 default 1.0
inline constexpr Parameter<float> MC_YAWRATE_K{"MC_YAWRATE_K"};
/// Max yaw rate [deg/s] min 0.0 max 1800.0 default 200.0
inline constexpr Parameter<float> MC_YAWRATE_MAX{"MC_YAWRATE_MAX"};
/// Yaw rate P gain min 0.0 max 0.6 default 0.2
inline constexpr Parameter<float> MC_YAWRATE_P{"MC_YAWRATE_P"};
/// Yaw P gain min 0.0 max 5 default 2.8
inline constexpr Parameter<float> MC_YAW_P{"MC_YAW_P"};
/// Low pass filter cutoff frequency for yaw torque setpoint [Hz] min 0 max 10 default 2.0
inline constexpr Parameter<float> MC_YAW_TQ_CUTOFF{"MC_YAW_TQ_CUTOFF"};
/// Yaw weight min 0.0 max 1.0 default 0.4
inline constexpr Parameter<float> MC_YAW_WEIGHT{"MC_YAW_WEIGHT"};
/// Yaw rate integrator limit min 0.0 default 0.3
inline constexpr Parameter<float> MC_YR_INT_LIM{"MC_YR_INT_LIM"};
/// Timeout to allow the payload to execute the mission command [s] min 0 default 0.0
inline constexpr Parameter<float> MIS_COMMAND_TOUT{"MIS_COMMAND_TOUT"};
/// Maximal horizontal distance from Home to first waypoint [m] min -1 max 100000 default 10000
inline constexpr Parameter<float> MIS_DIST_1WP{"MIS_DIST_1WP"};
/// Landing abort min altitude [m] min 0 default 30
inline constexpr Parameter<int32_t> MIS_LND_ABRT_ALT{"MIS_LND_ABRT_ALT"};
/// Leg search margin of the multicopter mission rejoin [m] min 0 default 30.0
inline constexpr Parameter<float> MIS_MC_SEG_DIST{"MIS_MC_SEG_DIST"};
/// Enable gimbal yaw control in missions and Hold min 0 max 1 default 0
inline constexpr Parameter<int32_t> MIS_MNT_YAW_CTL{"MIS_MNT_YAW_CTL"};
/// Rejoin the mission route when Mission starts or resumes in flight default 0
inline constexpr Parameter<int32_t> MIS_ROUTE_JOIN{"MIS_ROUTE_JOIN"};
/// Default take-off altitude [m] min 0 default 2.5
inline constexpr Parameter<float> MIS_TAKEOFF_ALT{"MIS_TAKEOFF_ALT"};
/// Mission takeoff/landing required default 0
inline constexpr Parameter<int32_t> MIS_TKO_LAND_REQ{"MIS_TKO_LAND_REQ"};
/// Precision takeoff default 0
inline constexpr Parameter<int32_t> MIS_TKO_PREC{"MIS_TKO_PREC"};
/// Precision takeoff correction delay [s] min 0 max 10 default 2.0
inline constexpr Parameter<float> MIS_TKO_PREC_DLY{"MIS_TKO_PREC_DLY"};
/// Max yaw error in degrees needed for waypoint heading acceptance [deg] min 0 max 90 default 12.0
inline constexpr Parameter<float> MIS_YAW_ERR{"MIS_YAW_ERR"};
/// Waypoint heading timeout [s] min -1 max 60 default 10.0
inline constexpr Parameter<float> MIS_YAW_TMT{"MIS_YAW_TMT"};
/// Stabilize the mount default 0
inline constexpr Parameter<int32_t> MNT_DO_STAB{"MNT_DO_STAB"};
/// Tracked pitch angle when in fixed mode (MNT_MODE_IN=5) [deg] min -90 max 90 default 0.0
inline constexpr Parameter<float> MNT_FIXED_PITCH{"MNT_FIXED_PITCH"};
/// Pitch maximum when landed [deg] min -90.0 max 90.0 default 90.0
inline constexpr Parameter<float> MNT_LND_P_MAX{"MNT_LND_P_MAX"};
/// Pitch minimum when landed [deg] min -90.0 max 90.0 default -90.0
inline constexpr Parameter<float> MNT_LND_P_MIN{"MNT_LND_P_MIN"};
/// Auxiliary channel to control pitch (in AUX input or manual mode) min 0 max 6 default 0
inline constexpr Parameter<int32_t> MNT_MAN_PITCH{"MNT_MAN_PITCH"};
/// Auxiliary channel to control roll (in AUX input or manual mode) min 0 max 6 default 0
inline constexpr Parameter<int32_t> MNT_MAN_ROLL{"MNT_MAN_ROLL"};
/// Auxiliary channel to control yaw (in AUX input or manual mode) min 0 max 6 default 0
inline constexpr Parameter<int32_t> MNT_MAN_YAW{"MNT_MAN_YAW"};
/// Mavlink Component ID of the mount default 154
inline constexpr Parameter<int32_t> MNT_MAV_COMPID{"MNT_MAV_COMPID"};
/// Mavlink System ID of the mount default 1
inline constexpr Parameter<int32_t> MNT_MAV_SYSID{"MNT_MAV_SYSID"};
/// Max positive angle of pitch setpoint (only in MNT_MODE_OUT=AUX) [deg] default 45.0
inline constexpr Parameter<float> MNT_MAX_PITCH{"MNT_MAX_PITCH"};
/// Min negative angle of pitch setpoint (only in MNT_MODE_OUT=AUX) [deg] default -45.0
inline constexpr Parameter<float> MNT_MIN_PITCH{"MNT_MIN_PITCH"};
/// Mount input mode min -1 max 5 default -1
inline constexpr Parameter<int32_t> MNT_MODE_IN{"MNT_MODE_IN"};
/// Mount output mode min 0 max 3 default 0
inline constexpr Parameter<int32_t> MNT_MODE_OUT{"MNT_MODE_OUT"};
/// Second mount output mode min -1 max 3 default -1
inline constexpr Parameter<int32_t> MNT_MODE_OUT2{"MNT_MODE_OUT2"};
/// Range of roll channel output (only in MNT_MODE_OUT=AUX) [deg] min 1.0 max 720.0 default 90.0
inline constexpr Parameter<float> MNT_RANGE_ROLL{"MNT_RANGE_ROLL"};
/// Range of yaw channel output (only in MNT_MODE_OUT=AUX) [deg] min 1.0 max 720.0 default 360.0
inline constexpr Parameter<float> MNT_RANGE_YAW{"MNT_RANGE_YAW"};
/// Angular pitch rate for manual input in degrees/second [deg/s] min 1.0 max 90.0 default 30.0
inline constexpr Parameter<float> MNT_RATE_PITCH{"MNT_RATE_PITCH"};
/// Angular yaw rate for manual input in degrees/second [deg/s] min 1.0 max 90.0 default 30.0
inline constexpr Parameter<float> MNT_RATE_YAW{"MNT_RATE_YAW"};
/// Input mode for RC gimbal input min 0 max 1 default 1
inline constexpr Parameter<int32_t> MNT_RC_IN_MODE{"MNT_RC_IN_MODE"};
/// Time constant for open-loop AUX gimbal control [s] min 0.0 default 0.3
inline constexpr Parameter<float> MNT_TAU{"MNT_TAU"};
/// Motor failure model current-vs-command slope [A/%] min 0.0 max 50.0 default 35.0
inline constexpr Parameter<float> MOTFAIL_C2T{"MOTFAIL_C2T"};
/// Motor failure model idle current [A] min 0.0 max 20.0 default 0.0
inline constexpr Parameter<float> MOTFAIL_IDLE{"MOTFAIL_IDLE"};
/// Motor failure overcurrent trip band [A] min 0 max 30 default 10.0
inline constexpr Parameter<float> MOTFAIL_OVER{"MOTFAIL_OVER"};
/// Motor failure overcurrent trigger time [s] min 0.01 max 10 default 1.0
inline constexpr Parameter<float> MOTFAIL_OVR_TIME{"MOTFAIL_OVR_TIME"};
/// Motor failure undercurrent trip band [A] min 0 max 30 default 10.0
inline constexpr Parameter<float> MOTFAIL_UNDER{"MOTFAIL_UNDER"};
/// Motor failure undercurrent trigger time [s] min 0 max 10 default 1.0
inline constexpr Parameter<float> MOTFAIL_UND_TIME{"MOTFAIL_UND_TIME"};
/// Acceleration to tilt coupling default 1
inline constexpr Parameter<int32_t> MPC_ACC_DECOUPLE{"MPC_ACC_DECOUPLE"};
/// Maximum downwards acceleration in climb rate controlled modes [m/s^2] min 2 max 15 default 3.0
inline constexpr Parameter<float> MPC_ACC_DOWN_MAX{"MPC_ACC_DOWN_MAX"};
/// Acceleration for autonomous and for manual modes [m/s^2] min 2 max 15 default 3.0
inline constexpr Parameter<float> MPC_ACC_HOR{"MPC_ACC_HOR"};
/// Maximum horizontal acceleration [m/s^2] min 2 max 15 default 5.0
inline constexpr Parameter<float> MPC_ACC_HOR_MAX{"MPC_ACC_HOR_MAX"};
/// Maximum upwards acceleration in climb rate controlled modes [m/s^2] min 2 max 15 default 4.0
inline constexpr Parameter<float> MPC_ACC_UP_MAX{"MPC_ACC_UP_MAX"};
/// Altitude reference mode min 0 max 2 default 2
inline constexpr Parameter<int32_t> MPC_ALT_MODE{"MPC_ALT_MODE"};
/// Enable stick nudging in autonomous modes min 0 max 3 default 0
inline constexpr Parameter<int32_t> MPC_AUTO_NUDGING{"MPC_AUTO_NUDGING"};
/// Max horizontal velocity for position hold [m/s] min 0 max 3 default 0.8
inline constexpr Parameter<float> MPC_HOLD_MAX_XY{"MPC_HOLD_MAX_XY"};
/// Max vertical velocity for position hold [m/s] min 0 max 3 default 0.6
inline constexpr Parameter<float> MPC_HOLD_MAX_Z{"MPC_HOLD_MAX_Z"};
/// Jerk limit in autonomous modes [m/s^3] min 1 max 80 default 4.0
inline constexpr Parameter<float> MPC_JERK_AUTO{"MPC_JERK_AUTO"};
/// Maximum horizontal and vertical jerk in Position/Altitude mode [m/s^3] min 0.5 max 500 default 8.0
inline constexpr Parameter<float> MPC_JERK_MAX{"MPC_JERK_MAX"};
/// Altitude for 1. step of slow landing (descend) [m] min 0 max 122 default 10.0
inline constexpr Parameter<float> MPC_LAND_ALT1{"MPC_LAND_ALT1"};
/// Altitude for 2. step of slow landing (landing) [m] min 0 max 122 default 5.0
inline constexpr Parameter<float> MPC_LAND_ALT2{"MPC_LAND_ALT2"};
/// Altitude for 3. step of slow landing [m] min 0 max 122 default 1.0
inline constexpr Parameter<float> MPC_LAND_ALT3{"MPC_LAND_ALT3"};
/// Land crawl descend rate [m/s] min 0.1 default 0.3
inline constexpr Parameter<float> MPC_LAND_CRWL{"MPC_LAND_CRWL"};
/// User assisted landing radius [m] min -1 default -1.0
inline constexpr Parameter<float> MPC_LAND_RADIUS{"MPC_LAND_RADIUS"};
/// Landing descend rate [m/s] min 0.6 default 0.7
inline constexpr Parameter<float> MPC_LAND_SPEED{"MPC_LAND_SPEED"};
/// Minimum collective thrust in Stabilized mode [norm] min 0 max 0.5 default 0.08
inline constexpr Parameter<float> MPC_MANTHR_MIN{"MPC_MANTHR_MIN"};
/// Maximal tilt angle in Stabilized, Altitude and Altitude Cruise mode [deg] min 1 max 70 default 35.0
inline constexpr Parameter<float> MPC_MAN_TILT_MAX{"MPC_MAN_TILT_MAX"};
/// Max manual yaw rate for Stabilized, Altitude, Position mode [deg/s] min 0 max 400 default 150.0
inline constexpr Parameter<float> MPC_MAN_Y_MAX{"MPC_MAN_Y_MAX"};
/// Manual yaw rate input filter time constant [s] min 0 max 5 default 0.08
inline constexpr Parameter<float> MPC_MAN_Y_TAU{"MPC_MAN_Y_TAU"};
/// Position/Altitude mode variant default 4
inline constexpr Parameter<int32_t> MPC_POS_MODE{"MPC_POS_MODE"};
/// Thrust curve mapping in Stabilized Mode default 0
inline constexpr Parameter<int32_t> MPC_THR_CURVE{"MPC_THR_CURVE"};
/// Vertical thrust required to hover [norm] min 0.1 max 0.9 default 0.5
inline constexpr Parameter<float> MPC_THR_HOVER{"MPC_THR_HOVER"};
/// Maximum collective thrust in climb rate controlled modes [norm] min 0 max 1 default 1.0
inline constexpr Parameter<float> MPC_THR_MAX{"MPC_THR_MAX"};
/// Minimum collective thrust in climb rate controlled modes [norm] min 0.05 max 0.5 default 0.12
inline constexpr Parameter<float> MPC_THR_MIN{"MPC_THR_MIN"};
/// Horizontal thrust margin [norm] min 0 max 0.5 default 0.3
inline constexpr Parameter<float> MPC_THR_XY_MARG{"MPC_THR_XY_MARG"};
/// Maximum tilt angle in air [deg] min 20 max 89 default 45.0
inline constexpr Parameter<float> MPC_TILTMAX_AIR{"MPC_TILTMAX_AIR"};
/// Maximum tilt during initial takeoff ramp [deg] min 5 max 89 default 12.0
inline constexpr Parameter<float> MPC_TILTMAX_LND{"MPC_TILTMAX_LND"};
/// Smooth takeoff ramp time constant [s] min 0 max 5 default 3.0
inline constexpr Parameter<float> MPC_TKO_RAMP_T{"MPC_TKO_RAMP_T"};
/// Takeoff climb rate [m/s] min 1 max 5 default 1.5
inline constexpr Parameter<float> MPC_TKO_SPEED{"MPC_TKO_SPEED"};
/// Velocity derivative low pass cutoff frequency [Hz] min 0 max 50 default 5.0
inline constexpr Parameter<float> MPC_VELD_LP{"MPC_VELD_LP"};
/// Velocity low pass cutoff frequency [Hz] min 0 max 50 default 0.0
inline constexpr Parameter<float> MPC_VEL_LP{"MPC_VEL_LP"};
/// Maximum horizontal velocity setpoint in Position mode [m/s] min 3 max 20 default 10.0
inline constexpr Parameter<float> MPC_VEL_MANUAL{"MPC_VEL_MANUAL"};
/// Maximum backward velocity in Position mode [m/s] min -1 max 20 default -1.0
inline constexpr Parameter<float> MPC_VEL_MAN_BACK{"MPC_VEL_MAN_BACK"};
/// Maximum sideways velocity in Position mode [m/s] min -1 max 20 default -1.0
inline constexpr Parameter<float> MPC_VEL_MAN_SIDE{"MPC_VEL_MAN_SIDE"};
/// Velocity notch filter bandwidth [Hz] min 0 max 50 default 5.0
inline constexpr Parameter<float> MPC_VEL_NF_BW{"MPC_VEL_NF_BW"};
/// Velocity notch filter frequency [Hz] min 0 max 50 default 0.0
inline constexpr Parameter<float> MPC_VEL_NF_FRQ{"MPC_VEL_NF_FRQ"};
/// Default horizontal velocity in autonomous modes [m/s] min 3 max 20 default 5.0
inline constexpr Parameter<float> MPC_XY_CRUISE{"MPC_XY_CRUISE"};
/// Maximum horizontal error allowed by the trajectory generator [m] min 0 max 10 default 2.0
inline constexpr Parameter<float> MPC_XY_ERR_MAX{"MPC_XY_ERR_MAX"};
/// Proportional gain for horizontal position error min 0 max 2 default 0.95
inline constexpr Parameter<float> MPC_XY_P{"MPC_XY_P"};
/// Proportional gain for horizontal trajectory position error min 0.1 max 1 default 0.5
inline constexpr Parameter<float> MPC_XY_TRAJ_P{"MPC_XY_TRAJ_P"};
/// Overall Horizontal Velocity Limit [m/s] min -20 max 20 default -10.0
inline constexpr Parameter<float> MPC_XY_VEL_ALL{"MPC_XY_VEL_ALL"};
/// Differential gain for horizontal velocity error min 0.1 max 2 default 0.2
inline constexpr Parameter<float> MPC_XY_VEL_D_ACC{"MPC_XY_VEL_D_ACC"};
/// Integral gain for horizontal velocity error min 0 max 60 default 0.4
inline constexpr Parameter<float> MPC_XY_VEL_I_ACC{"MPC_XY_VEL_I_ACC"};
/// Maximum horizontal velocity [m/s] min 0 max 20 default 12.0
inline constexpr Parameter<float> MPC_XY_VEL_MAX{"MPC_XY_VEL_MAX"};
/// Proportional gain for horizontal velocity error min 1.2 max 5 default 1.8
inline constexpr Parameter<float> MPC_XY_VEL_P_ACC{"MPC_XY_VEL_P_ACC"};
/// Maximum yaw acceleration in autonomous modes [deg/s^2] min 5 max 360 default 20.0
inline constexpr Parameter<float> MPC_YAWRAUTO_ACC{"MPC_YAWRAUTO_ACC"};
/// Maximum yaw rate in autonomous modes [deg/s] min 5 max 360 default 60.0
inline constexpr Parameter<float> MPC_YAWRAUTO_MAX{"MPC_YAWRAUTO_MAX"};
/// Heading behavior in autonomous modes min 0 max 5 default 0
inline constexpr Parameter<int32_t> MPC_YAW_MODE{"MPC_YAW_MODE"};
/// Maximum vertical error allowed by the trajectory generator [m] min 0 max 10 default 1.0
inline constexpr Parameter<float> MPC_Z_ERR_MAX{"MPC_Z_ERR_MAX"};
/// Proportional gain for vertical position error min 0.1 max 1.5 default 1.0
inline constexpr Parameter<float> MPC_Z_P{"MPC_Z_P"};
/// Overall Vertical Velocity Limit [m/s] min -3 max 8 default -3.0
inline constexpr Parameter<float> MPC_Z_VEL_ALL{"MPC_Z_VEL_ALL"};
/// Differential gain for vertical velocity error min 0 max 2 default 0.0
inline constexpr Parameter<float> MPC_Z_VEL_D_ACC{"MPC_Z_VEL_D_ACC"};
/// Integral gain for vertical velocity error min 0.2 max 3 default 2.0
inline constexpr Parameter<float> MPC_Z_VEL_I_ACC{"MPC_Z_VEL_I_ACC"};
/// Maximum descent velocity [m/s] min 0.5 max 4 default 1.5
inline constexpr Parameter<float> MPC_Z_VEL_MAX_DN{"MPC_Z_VEL_MAX_DN"};
/// Maximum ascent velocity [m/s] min 0.5 max 8 default 3.0
inline constexpr Parameter<float> MPC_Z_VEL_MAX_UP{"MPC_Z_VEL_MAX_UP"};
/// Proportional gain for vertical velocity error min 2 max 15 default 4.0
inline constexpr Parameter<float> MPC_Z_VEL_P_ACC{"MPC_Z_VEL_P_ACC"};
/// Descent velocity in autonomous modes [m/s] min 0.5 max 4 default 1.5
inline constexpr Parameter<float> MPC_Z_V_AUTO_DN{"MPC_Z_V_AUTO_DN"};
/// Ascent velocity in autonomous modes [m/s] min 0.5 max 8 default 3.0
inline constexpr Parameter<float> MPC_Z_V_AUTO_UP{"MPC_Z_V_AUTO_UP"};
/// Acceptance radius [m] min 0.05 max 200.0 default 10.0
inline constexpr Parameter<float> NAV_ACC_RAD{"NAV_ACC_RAD"};
/// Set GCS connection loss failsafe mode default 0
inline constexpr Parameter<int32_t> NAV_DLL_ACT{"NAV_DLL_ACT"};
/// Force VTOL mode takeoff and land default 1
inline constexpr Parameter<int32_t> NAV_FORCE_VT{"NAV_FORCE_VT"};
/// FW Altitude acceptance radius before landing [m] min 0.05 max 200.0 default 5.0
inline constexpr Parameter<float> NAV_FW_ALTL_RAD{"NAV_FW_ALTL_RAD"};
/// FW Altitude acceptance radius [m] min 0.05 max 200.0 default 10.0
inline constexpr Parameter<float> NAV_FW_ALT_RAD{"NAV_FW_ALT_RAD"};
/// FW Loiter radius [m] min -10000 max 10000 default 80.0
inline constexpr Parameter<float> NAV_LOITER_RAD{"NAV_LOITER_RAD"};
/// Loiter at last GCS heartbeat position on data link loss default 0
inline constexpr Parameter<int32_t> NAV_LTR_LAST_DL{"NAV_LTR_LAST_DL"};
/// MC Altitude acceptance radius [m] min 0.05 max 200.0 default 0.8
inline constexpr Parameter<float> NAV_MC_ALT_RAD{"NAV_MC_ALT_RAD"};
/// Minimum height above ground during Mission and Return [m] min -1 default -1.0
inline constexpr Parameter<float> NAV_MIN_GND_DIST{"NAV_MIN_GND_DIST"};
/// Minimum loiter altitude [m] min -1 default -1.0
inline constexpr Parameter<float> NAV_MIN_LTR_ALT{"NAV_MIN_LTR_ALT"};
/// Set manual control loss failsafe mode default 2
inline constexpr Parameter<int32_t> NAV_RCL_ACT{"NAV_RCL_ACT"};
/// Traffic avoidance action (Xtrack only) min 0 max 5 default 1
inline constexpr Parameter<int32_t> NAV_TRAFF_AVOID{"NAV_TRAFF_AVOID"};
/// Crosstrack conflict distance threshold [m] min 500 default 500
inline constexpr Parameter<float> NAV_TRAFF_A_HOR{"NAV_TRAFF_A_HOR"};
/// Crosstrack vertical separation threshold [m] min 10 max 500 default 500
inline constexpr Parameter<float> NAV_TRAFF_A_VER{"NAV_TRAFF_A_VER"};
/// Crosstrack collision time threshold [s] min 1 max 900000000 default 60
inline constexpr Parameter<int32_t> NAV_TRAFF_COLL_T{"NAV_TRAFF_COLL_T"};
/// NPFG damping ratio min 0.1 max 1.0 default 0.7
inline constexpr Parameter<float> NPFG_DAMPING{"NPFG_DAMPING"};
/// Enable automatic lower bound on the NPFG period default 1
inline constexpr Parameter<int32_t> NPFG_LB_PERIOD{"NPFG_LB_PERIOD"};
/// NPFG period [s] min 1.0 max 100.0 default 10.0
inline constexpr Parameter<float> NPFG_PERIOD{"NPFG_PERIOD"};
/// Period safety factor min 1.0 max 10.0 default 1.5
inline constexpr Parameter<float> NPFG_PERIOD_SF{"NPFG_PERIOD_SF"};
/// Roll time constant [s] min 0.0 max 2.0 default 0.5
inline constexpr Parameter<float> NPFG_ROLL_TC{"NPFG_ROLL_TC"};
/// NPFG switch distance multiplier min 0.1 max 1.0 default 0.32
inline constexpr Parameter<float> NPFG_SW_DST_MLT{"NPFG_SW_DST_MLT"};
/// Enable automatic upper bound on the NPFG period default 1
inline constexpr Parameter<int32_t> NPFG_UB_PERIOD{"NPFG_UB_PERIOD"};
/// Timeout for successful gripper actuation acknowledgement [s] min 0 default 1
inline constexpr Parameter<float> PD_GRIPPER_TO{"PD_GRIPPER_TO"};
/// Gripper control type min -1 max 0 default 0
inline constexpr Parameter<int32_t> PD_GRIPPER_TYPE{"PD_GRIPPER_TYPE"};
/// Landing Target Timeout [s] min 0.0 max 50 default 5.0
inline constexpr Parameter<float> PLD_BTOUT{"PLD_BTOUT"};
/// Final approach altitude [m] min 0.0 max 10 default 0.1
inline constexpr Parameter<float> PLD_FAPPR_ALT{"PLD_FAPPR_ALT"};
/// Horizontal acceptance radius [m] min 0.0 max 10 default 0.2
inline constexpr Parameter<float> PLD_HACC_RAD{"PLD_HACC_RAD"};
/// Maximum number of search attempts min 0 max 100 default 3
inline constexpr Parameter<int32_t> PLD_MAX_SRCH{"PLD_MAX_SRCH"};
/// Maximum moving-target prediction time [s] min 0.1 max 60 default 3.0
inline constexpr Parameter<float> PLD_MOVING_T_MAX{"PLD_MOVING_T_MAX"};
/// Minimum moving-target prediction time [s] min 0.1 max 30 default 2.0
inline constexpr Parameter<float> PLD_MOVING_T_MIN{"PLD_MOVING_T_MIN"};
/// Search altitude [m] min 0.0 max 100 default 10.0
inline constexpr Parameter<float> PLD_SRCH_ALT{"PLD_SRCH_ALT"};
/// Search timeout [s] min 0.0 max 100 default 10.0
inline constexpr Parameter<float> PLD_SRCH_TOUT{"PLD_SRCH_TOUT"};
/// Set to true to control yaw while landing min 0 max 1 default 0
inline constexpr Parameter<int32_t> PLD_YAW_EN{"PLD_YAW_EN"};
/// Tuning parameter for the pure pursuit controller min 0.1 max 100 default 1.0
inline constexpr Parameter<float> PP_LOOKAHD_GAIN{"PP_LOOKAHD_GAIN"};
/// Maximum lookahead distance for the pure pursuit controller [m] min 0.1 max 100 default 10.0
inline constexpr Parameter<float> PP_LOOKAHD_MAX{"PP_LOOKAHD_MAX"};
/// Minimum lookahead distance for the pure pursuit controller [m] min 0.1 max 100 default 1.0
inline constexpr Parameter<float> PP_LOOKAHD_MIN{"PP_LOOKAHD_MIN"};
/// SIM Channel 1 Output Function default 0
inline constexpr Parameter<int32_t> PWM_MAIN_FUNC1{"PWM_MAIN_FUNC1"};
/// SIM Channel 10 Output Function default 0
inline constexpr Parameter<int32_t> PWM_MAIN_FUNC10{"PWM_MAIN_FUNC10"};
/// SIM Channel 11 Output Function default 0
inline constexpr Parameter<int32_t> PWM_MAIN_FUNC11{"PWM_MAIN_FUNC11"};
/// SIM Channel 12 Output Function default 0
inline constexpr Parameter<int32_t> PWM_MAIN_FUNC12{"PWM_MAIN_FUNC12"};
/// SIM Channel 13 Output Function default 0
inline constexpr Parameter<int32_t> PWM_MAIN_FUNC13{"PWM_MAIN_FUNC13"};
/// SIM Channel 14 Output Function default 0
inline constexpr Parameter<int32_t> PWM_MAIN_FUNC14{"PWM_MAIN_FUNC14"};
/// SIM Channel 15 Output Function default 0
inline constexpr Parameter<int32_t> PWM_MAIN_FUNC15{"PWM_MAIN_FUNC15"};
/// SIM Channel 16 Output Function default 0
inline constexpr Parameter<int32_t> PWM_MAIN_FUNC16{"PWM_MAIN_FUNC16"};
/// SIM Channel 2 Output Function default 0
inline constexpr Parameter<int32_t> PWM_MAIN_FUNC2{"PWM_MAIN_FUNC2"};
/// SIM Channel 3 Output Function default 0
inline constexpr Parameter<int32_t> PWM_MAIN_FUNC3{"PWM_MAIN_FUNC3"};
/// SIM Channel 4 Output Function default 0
inline constexpr Parameter<int32_t> PWM_MAIN_FUNC4{"PWM_MAIN_FUNC4"};
/// SIM Channel 5 Output Function default 0
inline constexpr Parameter<int32_t> PWM_MAIN_FUNC5{"PWM_MAIN_FUNC5"};
/// SIM Channel 6 Output Function default 0
inline constexpr Parameter<int32_t> PWM_MAIN_FUNC6{"PWM_MAIN_FUNC6"};
/// SIM Channel 7 Output Function default 0
inline constexpr Parameter<int32_t> PWM_MAIN_FUNC7{"PWM_MAIN_FUNC7"};
/// SIM Channel 8 Output Function default 0
inline constexpr Parameter<int32_t> PWM_MAIN_FUNC8{"PWM_MAIN_FUNC8"};
/// SIM Channel 9 Output Function default 0
inline constexpr Parameter<int32_t> PWM_MAIN_FUNC9{"PWM_MAIN_FUNC9"};
/// Reverse Output Range for SIM min 0 max 65535 default 0
inline constexpr Parameter<int32_t> PWM_MAIN_REV{"PWM_MAIN_REV"};
/// Tuning parameter for corner cutting min 1 max 100 default 1
inline constexpr Parameter<float> RA_ACC_RAD_GAIN{"RA_ACC_RAD_GAIN"};
/// Maximum acceptance radius for the waypoints [m] min -1 max 100 default -1
inline constexpr Parameter<float> RA_ACC_RAD_MAX{"RA_ACC_RAD_MAX"};
/// Maximum steering angle [rad] min 0 max 1.5708 default 0
inline constexpr Parameter<float> RA_MAX_STR_ANG{"RA_MAX_STR_ANG"};
/// Steering rate limit [deg/s] min -1 max 1000 default -1
inline constexpr Parameter<float> RA_STR_RATE_LIM{"RA_STR_RATE_LIM"};
/// Wheel base [m] min 0 max 100 default 0
inline constexpr Parameter<float> RA_WHEEL_BASE{"RA_WHEEL_BASE"};
/// RC channel 10 maximum [us] min 1500.0 max 2200.0 default 2000
inline constexpr Parameter<float> RC10_MAX{"RC10_MAX"};
/// RC channel 10 minimum [us] min 800.0 max 1500.0 default 1000
inline constexpr Parameter<float> RC10_MIN{"RC10_MIN"};
/// RC channel 10 reverse min -1 max 1 default 1
inline constexpr Parameter<int32_t> RC10_REV{"RC10_REV"};
/// RC channel 10 trim [us] min 800.0 max 2200.0 default 1500
inline constexpr Parameter<float> RC10_TRIM{"RC10_TRIM"};
/// RC channel 11 maximum [us] min 1500.0 max 2200.0 default 2000
inline constexpr Parameter<float> RC11_MAX{"RC11_MAX"};
/// RC channel 11 minimum [us] min 800.0 max 1500.0 default 1000
inline constexpr Parameter<float> RC11_MIN{"RC11_MIN"};
/// RC channel 11 reverse min -1 max 1 default 1
inline constexpr Parameter<int32_t> RC11_REV{"RC11_REV"};
/// RC channel 11 trim [us] min 800.0 max 2200.0 default 1500
inline constexpr Parameter<float> RC11_TRIM{"RC11_TRIM"};
/// RC channel 12 maximum [us] min 1500.0 max 2200.0 default 2000
inline constexpr Parameter<float> RC12_MAX{"RC12_MAX"};
/// RC channel 12 minimum [us] min 800.0 max 1500.0 default 1000
inline constexpr Parameter<float> RC12_MIN{"RC12_MIN"};
/// RC channel 12 reverse min -1 max 1 default 1
inline constexpr Parameter<int32_t> RC12_REV{"RC12_REV"};
/// RC channel 12 trim [us] min 800.0 max 2200.0 default 1500
inline constexpr Parameter<float> RC12_TRIM{"RC12_TRIM"};
/// RC channel 13 maximum [us] min 1500.0 max 2200.0 default 2000
inline constexpr Parameter<float> RC13_MAX{"RC13_MAX"};
/// RC channel 13 minimum [us] min 800.0 max 1500.0 default 1000
inline constexpr Parameter<float> RC13_MIN{"RC13_MIN"};
/// RC channel 13 reverse min -1 max 1 default 1
inline constexpr Parameter<int32_t> RC13_REV{"RC13_REV"};
/// RC channel 13 trim [us] min 800.0 max 2200.0 default 1500
inline constexpr Parameter<float> RC13_TRIM{"RC13_TRIM"};
/// RC channel 14 maximum [us] min 1500.0 max 2200.0 default 2000
inline constexpr Parameter<float> RC14_MAX{"RC14_MAX"};
/// RC channel 14 minimum [us] min 800.0 max 1500.0 default 1000
inline constexpr Parameter<float> RC14_MIN{"RC14_MIN"};
/// RC channel 14 reverse min -1 max 1 default 1
inline constexpr Parameter<int32_t> RC14_REV{"RC14_REV"};
/// RC channel 14 trim [us] min 800.0 max 2200.0 default 1500
inline constexpr Parameter<float> RC14_TRIM{"RC14_TRIM"};
/// RC channel 15 maximum [us] min 1500.0 max 2200.0 default 2000
inline constexpr Parameter<float> RC15_MAX{"RC15_MAX"};
/// RC channel 15 minimum [us] min 800.0 max 1500.0 default 1000
inline constexpr Parameter<float> RC15_MIN{"RC15_MIN"};
/// RC channel 15 reverse min -1 max 1 default 1
inline constexpr Parameter<int32_t> RC15_REV{"RC15_REV"};
/// RC channel 15 trim [us] min 800.0 max 2200.0 default 1500
inline constexpr Parameter<float> RC15_TRIM{"RC15_TRIM"};
/// RC channel 16 maximum [us] min 1500.0 max 2200.0 default 2000
inline constexpr Parameter<float> RC16_MAX{"RC16_MAX"};
/// RC channel 16 minimum [us] min 800.0 max 1500.0 default 1000
inline constexpr Parameter<float> RC16_MIN{"RC16_MIN"};
/// RC channel 16 reverse min -1 max 1 default 1
inline constexpr Parameter<int32_t> RC16_REV{"RC16_REV"};
/// RC channel 16 trim [us] min 800.0 max 2200.0 default 1500
inline constexpr Parameter<float> RC16_TRIM{"RC16_TRIM"};
/// RC channel 17 maximum [us] min 1500.0 max 2200.0 default 2000
inline constexpr Parameter<float> RC17_MAX{"RC17_MAX"};
/// RC channel 17 minimum [us] min 800.0 max 1500.0 default 1000
inline constexpr Parameter<float> RC17_MIN{"RC17_MIN"};
/// RC channel 17 reverse min -1 max 1 default 1
inline constexpr Parameter<int32_t> RC17_REV{"RC17_REV"};
/// RC channel 17 trim [us] min 800.0 max 2200.0 default 1500
inline constexpr Parameter<float> RC17_TRIM{"RC17_TRIM"};
/// RC channel 18 maximum [us] min 1500.0 max 2200.0 default 2000
inline constexpr Parameter<float> RC18_MAX{"RC18_MAX"};
/// RC channel 18 minimum [us] min 800.0 max 1500.0 default 1000
inline constexpr Parameter<float> RC18_MIN{"RC18_MIN"};
/// RC channel 18 reverse min -1 max 1 default 1
inline constexpr Parameter<int32_t> RC18_REV{"RC18_REV"};
/// RC channel 18 trim [us] min 800.0 max 2200.0 default 1500
inline constexpr Parameter<float> RC18_TRIM{"RC18_TRIM"};
/// RC channel 1 maximum [us] min 1500.0 max 2200.0 default 2000.0
inline constexpr Parameter<float> RC1_MAX{"RC1_MAX"};
/// RC channel 1 minimum [us] min 800.0 max 1500.0 default 1000.0
inline constexpr Parameter<float> RC1_MIN{"RC1_MIN"};
/// RC channel 1 reverse min -1 max 1 default 1
inline constexpr Parameter<int32_t> RC1_REV{"RC1_REV"};
/// RC channel 1 trim [us] min 800.0 max 2200.0 default 1500.0
inline constexpr Parameter<float> RC1_TRIM{"RC1_TRIM"};
/// RC channel 2 maximum [us] min 1500.0 max 2200.0 default 2000.0
inline constexpr Parameter<float> RC2_MAX{"RC2_MAX"};
/// RC channel 2 minimum [us] min 800.0 max 1500.0 default 1000.0
inline constexpr Parameter<float> RC2_MIN{"RC2_MIN"};
/// RC channel 2 reverse min -1 max 1 default 1
inline constexpr Parameter<int32_t> RC2_REV{"RC2_REV"};
/// RC channel 2 trim [us] min 800.0 max 2200.0 default 1500.0
inline constexpr Parameter<float> RC2_TRIM{"RC2_TRIM"};
/// RC channel 3 maximum [us] min 1500.0 max 2200.0 default 2000
inline constexpr Parameter<float> RC3_MAX{"RC3_MAX"};
/// RC channel 3 minimum [us] min 800.0 max 1500.0 default 1000
inline constexpr Parameter<float> RC3_MIN{"RC3_MIN"};
/// RC channel 3 reverse min -1 max 1 default 1
inline constexpr Parameter<int32_t> RC3_REV{"RC3_REV"};
/// RC channel 3 trim [us] min 800.0 max 2200.0 default 1500
inline constexpr Parameter<float> RC3_TRIM{"RC3_TRIM"};
/// RC channel 4 maximum [us] min 1500.0 max 2200.0 default 2000
inline constexpr Parameter<float> RC4_MAX{"RC4_MAX"};
/// RC channel 4 minimum [us] min 800.0 max 1500.0 default 1000
inline constexpr Parameter<float> RC4_MIN{"RC4_MIN"};
/// RC channel 4 reverse min -1 max 1 default 1
inline constexpr Parameter<int32_t> RC4_REV{"RC4_REV"};
/// RC channel 4 trim [us] min 800.0 max 2200.0 default 1500
inline constexpr Parameter<float> RC4_TRIM{"RC4_TRIM"};
/// RC channel 5 maximum [us] min 1500.0 max 2200.0 default 2000
inline constexpr Parameter<float> RC5_MAX{"RC5_MAX"};
/// RC channel 5 minimum [us] min 800.0 max 1500.0 default 1000
inline constexpr Parameter<float> RC5_MIN{"RC5_MIN"};
/// RC channel 5 reverse min -1 max 1 default 1
inline constexpr Parameter<int32_t> RC5_REV{"RC5_REV"};
/// RC channel 5 trim [us] min 800.0 max 2200.0 default 1500
inline constexpr Parameter<float> RC5_TRIM{"RC5_TRIM"};
/// RC channel 6 maximum [us] min 1500.0 max 2200.0 default 2000
inline constexpr Parameter<float> RC6_MAX{"RC6_MAX"};
/// RC channel 6 minimum [us] min 800.0 max 1500.0 default 1000
inline constexpr Parameter<float> RC6_MIN{"RC6_MIN"};
/// RC channel 6 reverse min -1 max 1 default 1
inline constexpr Parameter<int32_t> RC6_REV{"RC6_REV"};
/// RC channel 6 trim [us] min 800.0 max 2200.0 default 1500
inline constexpr Parameter<float> RC6_TRIM{"RC6_TRIM"};
/// RC channel 7 maximum [us] min 1500.0 max 2200.0 default 2000
inline constexpr Parameter<float> RC7_MAX{"RC7_MAX"};
/// RC channel 7 minimum [us] min 800.0 max 1500.0 default 1000
inline constexpr Parameter<float> RC7_MIN{"RC7_MIN"};
/// RC channel 7 reverse min -1 max 1 default 1
inline constexpr Parameter<int32_t> RC7_REV{"RC7_REV"};
/// RC channel 7 trim [us] min 800.0 max 2200.0 default 1500
inline constexpr Parameter<float> RC7_TRIM{"RC7_TRIM"};
/// RC channel 8 maximum [us] min 1500.0 max 2200.0 default 2000
inline constexpr Parameter<float> RC8_MAX{"RC8_MAX"};
/// RC channel 8 minimum [us] min 800.0 max 1500.0 default 1000
inline constexpr Parameter<float> RC8_MIN{"RC8_MIN"};
/// RC channel 8 reverse min -1 max 1 default 1
inline constexpr Parameter<int32_t> RC8_REV{"RC8_REV"};
/// RC channel 8 trim [us] min 800.0 max 2200.0 default 1500
inline constexpr Parameter<float> RC8_TRIM{"RC8_TRIM"};
/// RC channel 9 maximum [us] min 1500.0 max 2200.0 default 2000
inline constexpr Parameter<float> RC9_MAX{"RC9_MAX"};
/// RC channel 9 minimum [us] min 800.0 max 1500.0 default 1000
inline constexpr Parameter<float> RC9_MIN{"RC9_MIN"};
/// RC channel 9 reverse min -1 max 1 default 1
inline constexpr Parameter<int32_t> RC9_REV{"RC9_REV"};
/// RC channel 9 trim [us] min 800.0 max 2200.0 default 1500
inline constexpr Parameter<float> RC9_TRIM{"RC9_TRIM"};
/// Threshold for the arm switch min -1 max 1 default 0.75
inline constexpr Parameter<float> RC_ARMSWITCH_TH{"RC_ARMSWITCH_TH"};
/// Calibrated RC channel count min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_CHAN_CNT{"RC_CHAN_CNT"};
/// Threshold for selecting main motor engage min -1 max 1 default 0.75
inline constexpr Parameter<float> RC_ENG_MOT_TH{"RC_ENG_MOT_TH"};
/// Failsafe channel PWM threshold [us] min 0 max 2200 default 0
inline constexpr Parameter<int32_t> RC_FAILS_THR{"RC_FAILS_THR"};
/// Threshold for the landing gear switch min -1 max 1 default 0.75
inline constexpr Parameter<float> RC_GEAR_TH{"RC_GEAR_TH"};
/// Threshold for the kill switch min -1 max 1 default 0.75
inline constexpr Parameter<float> RC_KILLSWITCH_TH{"RC_KILLSWITCH_TH"};
/// Threshold for selecting loiter mode min -1 max 1 default 0.75
inline constexpr Parameter<float> RC_LOITER_TH{"RC_LOITER_TH"};
/// Arm switch channel min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_ARM_SW{"RC_MAP_ARM_SW"};
/// AUX1 Passthrough RC channel min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_AUX1{"RC_MAP_AUX1"};
/// AUX2 Passthrough RC channel min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_AUX2{"RC_MAP_AUX2"};
/// AUX3 Passthrough RC channel min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_AUX3{"RC_MAP_AUX3"};
/// AUX4 Passthrough RC channel min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_AUX4{"RC_MAP_AUX4"};
/// AUX5 Passthrough RC channel min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_AUX5{"RC_MAP_AUX5"};
/// AUX6 Passthrough RC channel min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_AUX6{"RC_MAP_AUX6"};
/// RC channel to engage the main motor (for helicopters) min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_ENG_MOT{"RC_MAP_ENG_MOT"};
/// Failsafe channel mapping min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_FAILSAFE{"RC_MAP_FAILSAFE"};
/// Flaps channel min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_FLAPS{"RC_MAP_FLAPS"};
/// Single channel flight mode selection min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_FLTMODE{"RC_MAP_FLTMODE"};
/// Button flight mode selection min 0 max 258048 default 0
inline constexpr Parameter<int32_t> RC_MAP_FLTM_BTN{"RC_MAP_FLTM_BTN"};
/// Landing gear switch channel min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_GEAR_SW{"RC_MAP_GEAR_SW"};
/// Emergency Kill switch channel min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_KILL_SW{"RC_MAP_KILL_SW"};
/// Loiter switch channel min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_LOITER_SW{"RC_MAP_LOITER_SW"};
/// Mode switch channel mapping (deprecated) min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_MODE_SW{"RC_MAP_MODE_SW"};
/// Offboard switch channel min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_OFFB_SW{"RC_MAP_OFFB_SW"};
/// PARAM1 tuning channel min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_PARAM1{"RC_MAP_PARAM1"};
/// PARAM2 tuning channel min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_PARAM2{"RC_MAP_PARAM2"};
/// PARAM3 tuning channel min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_PARAM3{"RC_MAP_PARAM3"};
/// Payload Power Switch RC channel min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_PAY_SW{"RC_MAP_PAY_SW"};
/// Pitch control channel mapping min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_PITCH{"RC_MAP_PITCH"};
/// Return switch channel min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_RETURN_SW{"RC_MAP_RETURN_SW"};
/// Roll control channel mapping min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_ROLL{"RC_MAP_ROLL"};
/// Termination switch channel min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_TERM_SW{"RC_MAP_TERM_SW"};
/// Throttle control channel mapping min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_THROTTLE{"RC_MAP_THROTTLE"};
/// VTOL transition switch channel mapping min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_TRANS_SW{"RC_MAP_TRANS_SW"};
/// Yaw control channel mapping min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_MAP_YAW{"RC_MAP_YAW"};
/// Threshold for selecting offboard mode min -1 max 1 default 0.75
inline constexpr Parameter<float> RC_OFFB_TH{"RC_OFFB_TH"};
/// Threshold for mid position of payload power switch min -1 max 1 default 0.25
inline constexpr Parameter<float> RC_PAYLOAD_MIDTH{"RC_PAYLOAD_MIDTH"};
/// Threshold for on position of payload power switch min -1 max 1 default 0.75
inline constexpr Parameter<float> RC_PAYLOAD_TH{"RC_PAYLOAD_TH"};
/// Threshold for selecting Return mode min -1 max 1 default 0.75
inline constexpr Parameter<float> RC_RETURN_TH{"RC_RETURN_TH"};
/// PWM input channel that provides RSSI min 0 max 18 default 0
inline constexpr Parameter<int32_t> RC_RSSI_PWM_CHAN{"RC_RSSI_PWM_CHAN"};
/// Max input value for RSSI reading min 0 max 2000 default 2000
inline constexpr Parameter<int32_t> RC_RSSI_PWM_MAX{"RC_RSSI_PWM_MAX"};
/// Min input value for RSSI reading min 0 max 2000 default 1000
inline constexpr Parameter<int32_t> RC_RSSI_PWM_MIN{"RC_RSSI_PWM_MIN"};
/// Threshold for the VTOL transition switch min -1 max 1 default 0.75
inline constexpr Parameter<float> RC_TRANS_TH{"RC_TRANS_TH"};
/// Yaw error threshold to switch from driving to spot turning [rad] min 0.001 max 3.14159 default 0.174533
inline constexpr Parameter<float> RD_TRANS_DRV_TRN{"RD_TRANS_DRV_TRN"};
/// Yaw error threshold to switch from spot turning to driving [rad] min 0.001 max 3.14159 default 0.0872665
inline constexpr Parameter<float> RD_TRANS_TRN_DRV{"RD_TRANS_TRN_DRV"};
/// Wheel track [m] min 0 max 100 default 0
inline constexpr Parameter<float> RD_WHEEL_TRACK{"RD_WHEEL_TRACK"};
/// Yaw stick gain for Manual mode min 0.1 max 1 default 1
inline constexpr Parameter<float> RD_YAW_STK_GAIN{"RD_YAW_STK_GAIN"};
/// Threshold to update course control in manual position mode [rad] min 0 max 3.14 default 0.17
inline constexpr Parameter<float> RM_COURSE_CTL_TH{"RM_COURSE_CTL_TH"};
/// Wheel track [m] min 0 max 100 default 0
inline constexpr Parameter<float> RM_WHEEL_TRACK{"RM_WHEEL_TRACK"};
/// Yaw stick gain for Manual mode min 0.1 max 1 default 1
inline constexpr Parameter<float> RM_YAW_STK_GAIN{"RM_YAW_STK_GAIN"};
/// Acceleration limit [m/s^2] min -1 max 100 default -1.0
inline constexpr Parameter<float> RO_ACCEL_LIM{"RO_ACCEL_LIM"};
/// Deceleration limit [m/s^2] min -1 max 100 default -1.0
inline constexpr Parameter<float> RO_DECEL_LIM{"RO_DECEL_LIM"};
/// Jerk limit [m/s^3] min -1 max 100 default -1.0
inline constexpr Parameter<float> RO_JERK_LIM{"RO_JERK_LIM"};
/// Speed the rover drives at maximum throttle [m/s] min 0 max 100 default 0.0
inline constexpr Parameter<float> RO_MAX_THR_SPEED{"RO_MAX_THR_SPEED"};
/// Maximum throttle in Manual Parking mode [norm] min 0 max 1 default 0.3
inline constexpr Parameter<float> RO_PARK_THR_MAX{"RO_PARK_THR_MAX"};
/// Integral gain for ground speed controller min 0 max 100 default 0.0
inline constexpr Parameter<float> RO_SPEED_I{"RO_SPEED_I"};
/// Speed limit [m/s] min -1 max 100 default -1.0
inline constexpr Parameter<float> RO_SPEED_LIM{"RO_SPEED_LIM"};
/// Proportional gain for ground speed controller min 0 max 100 default 0.0
inline constexpr Parameter<float> RO_SPEED_P{"RO_SPEED_P"};
/// Tuning parameter for the speed reduction based on the course error min -1 max 100 default -1.0
inline constexpr Parameter<float> RO_SPEED_RED{"RO_SPEED_RED"};
/// Speed measurement threshold [m/s] min 0 max 100 default 0.1
inline constexpr Parameter<float> RO_SPEED_TH{"RO_SPEED_TH"};
/// Stick mapping for the manual modes default 3
inline constexpr Parameter<int32_t> RO_STICK_MAP{"RO_STICK_MAP"};
/// Wheel radius in meters [m] min 0.01 max 10 default 0.1
inline constexpr Parameter<float> RO_WHEEL_RAD{"RO_WHEEL_RAD"};
/// Yaw acceleration limit [deg/s^2] min -1 max 10000 default -1.0
inline constexpr Parameter<float> RO_YAW_ACCEL_LIM{"RO_YAW_ACCEL_LIM"};
/// Yaw deceleration limit [deg/s^2] min -1 max 10000 default -1.0
inline constexpr Parameter<float> RO_YAW_DECEL_LIM{"RO_YAW_DECEL_LIM"};
/// Yaw rate expo factor min 0 max 1 default 0.0
inline constexpr Parameter<float> RO_YAW_EXPO{"RO_YAW_EXPO"};
/// Proportional gain for closed loop yaw controller min 0 max 100 default 0.0
inline constexpr Parameter<float> RO_YAW_P{"RO_YAW_P"};
/// Yaw rate correction factor min 0.01 max 10000 default 1.0
inline constexpr Parameter<float> RO_YAW_RATE_CORR{"RO_YAW_RATE_CORR"};
/// Integral gain for closed loop yaw rate controller min 0 max 100 default 0.0
inline constexpr Parameter<float> RO_YAW_RATE_I{"RO_YAW_RATE_I"};
/// Yaw rate limit [deg/s] min 0 max 10000 default 0.0
inline constexpr Parameter<float> RO_YAW_RATE_LIM{"RO_YAW_RATE_LIM"};
/// Proportional gain for closed loop yaw rate controller min 0 max 100 default 0.0
inline constexpr Parameter<float> RO_YAW_RATE_P{"RO_YAW_RATE_P"};
/// Yaw rate measurement threshold [deg/s] min 0 max 100 default 3.0
inline constexpr Parameter<float> RO_YAW_RATE_TH{"RO_YAW_RATE_TH"};
/// Yaw rate super expo factor min 0 max 0.95 default 0.0
inline constexpr Parameter<float> RO_YAW_SUPEXPO{"RO_YAW_SUPEXPO"};
/// Force VTOL approach landing on Return default 0
inline constexpr Parameter<int32_t> RTL_APPR_FORCE{"RTL_APPR_FORCE"};
/// Half-angle of the return mode altitude cone [deg] min 0 max 90 default 45
inline constexpr Parameter<int32_t> RTL_CONE_ANG{"RTL_CONE_ANG"};
/// Return mode loiter altitude [m] min 0 default 30.0
inline constexpr Parameter<float> RTL_DESCEND_ALT{"RTL_DESCEND_ALT"};
/// Return mode delay [s] min -1 default 0.0
inline constexpr Parameter<float> RTL_LAND_DELAY{"RTL_LAND_DELAY"};
/// Loiter radius for return descent [m] min 25 default 80.0
inline constexpr Parameter<float> RTL_LOITER_RAD{"RTL_LOITER_RAD"};
/// Min distance for return cone altitude calculation [m] min 0.5 default 10.0
inline constexpr Parameter<float> RTL_MIN_DIST{"RTL_MIN_DIST"};
/// Return precision land mode default 0
inline constexpr Parameter<int32_t> RTL_PLD_MD{"RTL_PLD_MD"};
/// Return mode return altitude [m] min 0 default 60.0
inline constexpr Parameter<float> RTL_RETURN_ALT{"RTL_RETURN_ALT"};
/// Leg search margin for rally points of the route Return [m] min 0 default 30.0
inline constexpr Parameter<float> RTL_RP_SEG_DIST{"RTL_RP_SEG_DIST"};
/// Return time estimate safety margin factor min 1.0 max 2.0 default 1.1
inline constexpr Parameter<float> RTL_TIME_FACTOR{"RTL_TIME_FACTOR"};
/// Return time estimate safety margin offset [s] min 0 max 3600 default 100
inline constexpr Parameter<int32_t> RTL_TIME_MARGIN{"RTL_TIME_MARGIN"};
/// Return type default 0
inline constexpr Parameter<int32_t> RTL_TYPE{"RTL_TYPE"};
/// Throttle during runway takeoff [norm] min 0.0 max 1.0 default 1.0
inline constexpr Parameter<float> RWTO_MAX_THR{"RWTO_MAX_THR"};
/// Enable yaw stick nudging during runway ground roll default 1
inline constexpr Parameter<int32_t> RWTO_NUDGE{"RWTO_NUDGE"};
/// Absolute pitch setpoint during taxi / before rotation [deg] min -10.0 max 20.0 default 0.0
inline constexpr Parameter<float> RWTO_PSP{"RWTO_PSP"};
/// Throttle ramp up time for runway takeoff [s] min 1.0 max 15.0 default 2.0
inline constexpr Parameter<float> RWTO_RAMP_TIME{"RWTO_RAMP_TIME"};
/// Takeoff rotation airspeed [m/s] min -1.0 default -1.0
inline constexpr Parameter<float> RWTO_ROT_AIRSPD{"RWTO_ROT_AIRSPD"};
/// Takeoff rotation time [s] min 0.1 default 1.0
inline constexpr Parameter<float> RWTO_ROT_TIME{"RWTO_ROT_TIME"};
/// Runway takeoff with landing gear default 0
inline constexpr Parameter<int32_t> RWTO_TKOFF{"RWTO_TKOFF"};
/// Logging Backend (integer bitmask) min 0 max 3 default 3
inline constexpr Parameter<int32_t> SDLOG_BACKEND{"SDLOG_BACKEND"};
/// Battery-only Logging default 0
inline constexpr Parameter<int32_t> SDLOG_BOOT_BAT{"SDLOG_BOOT_BAT"};
/// Maximum number of log directories to keep min 0 max 1000 default 0
inline constexpr Parameter<int32_t> SDLOG_DIRS_MAX{"SDLOG_DIRS_MAX"};
/// Maximum log file size [MiB] min 0 max 4095 default 1024
inline constexpr Parameter<int32_t> SDLOG_MAX_SIZE{"SDLOG_MAX_SIZE"};
/// Mission Log default 0
inline constexpr Parameter<int32_t> SDLOG_MISSION{"SDLOG_MISSION"};
/// Logging Mode default 0
inline constexpr Parameter<int32_t> SDLOG_MODE{"SDLOG_MODE"};
/// Logging topic profile min 0 max 4095 default 1
inline constexpr Parameter<int32_t> SDLOG_PROFILE{"SDLOG_PROFILE"};
/// Maximum disk usage percentage min 0 max 100 default 90
inline constexpr Parameter<int32_t> SDLOG_ROTATE{"SDLOG_ROTATE"};
/// UTC offset (unit: min) [min] min -1000 max 1000 default 0
inline constexpr Parameter<int32_t> SDLOG_UTC_OFFSET{"SDLOG_UTC_OFFSET"};
/// Log UUID default 1
inline constexpr Parameter<int32_t> SDLOG_UUID{"SDLOG_UUID"};
/// QNH for barometer [hPa] min 500 max 1500 default 1013.25
inline constexpr Parameter<float> SENS_BARO_QNH{"SENS_BARO_QNH"};
/// Baro max rate [Hz] min 1 max 200 default 20.0
inline constexpr Parameter<float> SENS_BARO_RATE{"SENS_BARO_RATE"};
/// Barometer auto calibration default 1
inline constexpr Parameter<int32_t> SENS_BAR_AUTOCAL{"SENS_BAR_AUTOCAL"};
/// Board rotation min -1 max 40 default 0
inline constexpr Parameter<int32_t> SENS_BOARD_ROT{"SENS_BOARD_ROT"};
/// Board rotation X (roll) offset [deg] min -45.0 max 45.0 default 0.0
inline constexpr Parameter<float> SENS_BOARD_X_OFF{"SENS_BOARD_X_OFF"};
/// Board rotation Y (pitch) offset [deg] min -45.0 max 45.0 default 0.0
inline constexpr Parameter<float> SENS_BOARD_Y_OFF{"SENS_BOARD_Y_OFF"};
/// Board rotation Z (yaw) offset [deg] min -45.0 max 45.0 default 0.0
inline constexpr Parameter<float> SENS_BOARD_Z_OFF{"SENS_BOARD_Z_OFF"};
/// Differential pressure sensor analog scaling [Pa/V] default 0
inline constexpr Parameter<float> SENS_DPRES_ANSC{"SENS_DPRES_ANSC"};
/// Differential pressure sensor offset of the first airspeed sensor [Pa] default 0.0
inline constexpr Parameter<float> SENS_DPRES_OFF{"SENS_DPRES_OFF"};
/// Reverse differential pressure sensor readings default 0
inline constexpr Parameter<int32_t> SENS_DPRES_REV{"SENS_DPRES_REV"};
/// Simulate Aux Global Position (AGP) min 0 max 1 default 0
inline constexpr Parameter<int32_t> SENS_EN_AGPSIM{"SENS_EN_AGPSIM"};
/// Enable simulated airspeed sensor instance min 0 max 1 default 0
inline constexpr Parameter<int32_t> SENS_EN_ARSPDSIM{"SENS_EN_ARSPDSIM"};
/// Enable simulated barometer sensor instance min 0 max 1 default 0
inline constexpr Parameter<int32_t> SENS_EN_BAROSIM{"SENS_EN_BAROSIM"};
/// Enable simulated GPS instance min 0 max 1 default 0
inline constexpr Parameter<int32_t> SENS_EN_GPSSIM{"SENS_EN_GPSSIM"};
/// Enable simulated magnetometer sensor instance min 0 max 1 default 0
inline constexpr Parameter<int32_t> SENS_EN_MAGSIM{"SENS_EN_MAGSIM"};
/// Thermal control of sensor temperature default -1
inline constexpr Parameter<int32_t> SENS_EN_THERMAL{"SENS_EN_THERMAL"};
/// External I2C probe default 1
inline constexpr Parameter<int32_t> SENS_EXT_I2C_PRB{"SENS_EXT_I2C_PRB"};
/// Optical flow sensor 0 measurement delay relative to IMU [ms] min 0 max 300 default 7.0
inline constexpr Parameter<float> SENS_FLOW0_DELAY{"SENS_FLOW0_DELAY"};
/// Maximum height above ground when reliant on optical flow 0 [m] min 1.0 max 100.0 default 100.0
inline constexpr Parameter<float> SENS_FLOW0_HMAX{"SENS_FLOW0_HMAX"};
/// Minimum height above ground when reliant on optical flow 0 [m] min 0.0 max 1.0 default 0.08
inline constexpr Parameter<float> SENS_FLOW0_HMIN{"SENS_FLOW0_HMIN"};
/// Optical flow sensor 0 ID default 0
inline constexpr Parameter<int32_t> SENS_FLOW0_ID{"SENS_FLOW0_ID"};
/// Max angular flow rate measurable by sensor 0 [rad/s] min 1.0 default 8.0
inline constexpr Parameter<float> SENS_FLOW0_MAXR{"SENS_FLOW0_MAXR"};
/// X position of optical flow sensor 0 focal point in body frame [m] default 0.0
inline constexpr Parameter<float> SENS_FLOW0_POS_X{"SENS_FLOW0_POS_X"};
/// Y position of optical flow sensor 0 focal point in body frame [m] default 0.0
inline constexpr Parameter<float> SENS_FLOW0_POS_Y{"SENS_FLOW0_POS_Y"};
/// Z position of optical flow sensor 0 focal point in body frame [m] default 0.0
inline constexpr Parameter<float> SENS_FLOW0_POS_Z{"SENS_FLOW0_POS_Z"};
/// Optical flow 0 max rate [Hz] min 1 max 200 default 70.0
inline constexpr Parameter<float> SENS_FLOW0_RATE{"SENS_FLOW0_RATE"};
/// Optical flow 0 rotation default 0
inline constexpr Parameter<int32_t> SENS_FLOW0_ROT{"SENS_FLOW0_ROT"};
/// Optical flow 0 scale factor min 0.5 max 1.5 default 1.0
inline constexpr Parameter<float> SENS_FLOW0_SCALE{"SENS_FLOW0_SCALE"};
/// Optical flow sensor 1 measurement delay relative to IMU [ms] min 0 max 300 default 7.0
inline constexpr Parameter<float> SENS_FLOW1_DELAY{"SENS_FLOW1_DELAY"};
/// Maximum height above ground when reliant on optical flow 1 [m] min 1.0 max 100.0 default 100.0
inline constexpr Parameter<float> SENS_FLOW1_HMAX{"SENS_FLOW1_HMAX"};
/// Minimum height above ground when reliant on optical flow 1 [m] min 0.0 max 1.0 default 0.08
inline constexpr Parameter<float> SENS_FLOW1_HMIN{"SENS_FLOW1_HMIN"};
/// Optical flow sensor 1 ID default 0
inline constexpr Parameter<int32_t> SENS_FLOW1_ID{"SENS_FLOW1_ID"};
/// Max angular flow rate measurable by sensor 1 [rad/s] min 1.0 default 8.0
inline constexpr Parameter<float> SENS_FLOW1_MAXR{"SENS_FLOW1_MAXR"};
/// X position of optical flow sensor 1 focal point in body frame [m] default 0.0
inline constexpr Parameter<float> SENS_FLOW1_POS_X{"SENS_FLOW1_POS_X"};
/// Y position of optical flow sensor 1 focal point in body frame [m] default 0.0
inline constexpr Parameter<float> SENS_FLOW1_POS_Y{"SENS_FLOW1_POS_Y"};
/// Z position of optical flow sensor 1 focal point in body frame [m] default 0.0
inline constexpr Parameter<float> SENS_FLOW1_POS_Z{"SENS_FLOW1_POS_Z"};
/// Optical flow 1 max rate [Hz] min 1 max 200 default 70.0
inline constexpr Parameter<float> SENS_FLOW1_RATE{"SENS_FLOW1_RATE"};
/// Optical flow 1 rotation default 0
inline constexpr Parameter<int32_t> SENS_FLOW1_ROT{"SENS_FLOW1_ROT"};
/// Optical flow 1 scale factor min 0.5 max 1.5 default 1.0
inline constexpr Parameter<float> SENS_FLOW1_SCALE{"SENS_FLOW1_SCALE"};
/// GNSS 0 auxiliary antenna X position [m] default 0.0
inline constexpr Parameter<float> SENS_GNSS0_AUXX{"SENS_GNSS0_AUXX"};
/// GNSS 0 auxiliary antenna Y position [m] default 0.0
inline constexpr Parameter<float> SENS_GNSS0_AUXY{"SENS_GNSS0_AUXY"};
/// GNSS 0 auxiliary antenna Z position [m] default 0.0
inline constexpr Parameter<float> SENS_GNSS0_AUXZ{"SENS_GNSS0_AUXZ"};
/// GPS 0 measurement delay [ms] min 0 max 300 default 110
inline constexpr Parameter<int32_t> SENS_GNSS0_DELAY{"SENS_GNSS0_DELAY"};
/// GNSS 0 heading setup default 0
inline constexpr Parameter<int32_t> SENS_GNSS0_HDG{"SENS_GNSS0_HDG"};
/// GPS 0 device ID default 0
inline constexpr Parameter<int32_t> SENS_GNSS0_ID{"SENS_GNSS0_ID"};
/// GPS 0 antenna X position [m] default 0.0
inline constexpr Parameter<float> SENS_GNSS0_OFFX{"SENS_GNSS0_OFFX"};
/// GPS 0 antenna Y position [m] default 0.0
inline constexpr Parameter<float> SENS_GNSS0_OFFY{"SENS_GNSS0_OFFY"};
/// GPS 0 antenna Z position [m] default 0.0
inline constexpr Parameter<float> SENS_GNSS0_OFFZ{"SENS_GNSS0_OFFZ"};
/// GNSS 1 auxiliary antenna X position [m] default 0.0
inline constexpr Parameter<float> SENS_GNSS1_AUXX{"SENS_GNSS1_AUXX"};
/// GNSS 1 auxiliary antenna Y position [m] default 0.0
inline constexpr Parameter<float> SENS_GNSS1_AUXY{"SENS_GNSS1_AUXY"};
/// GNSS 1 auxiliary antenna Z position [m] default 0.0
inline constexpr Parameter<float> SENS_GNSS1_AUXZ{"SENS_GNSS1_AUXZ"};
/// GPS 1 measurement delay [ms] min 0 max 300 default 110
inline constexpr Parameter<int32_t> SENS_GNSS1_DELAY{"SENS_GNSS1_DELAY"};
/// GNSS 1 heading setup default 0
inline constexpr Parameter<int32_t> SENS_GNSS1_HDG{"SENS_GNSS1_HDG"};
/// GPS 1 device ID default 0
inline constexpr Parameter<int32_t> SENS_GNSS1_ID{"SENS_GNSS1_ID"};
/// GPS 1 antenna X position [m] default 0.0
inline constexpr Parameter<float> SENS_GNSS1_OFFX{"SENS_GNSS1_OFFX"};
/// GPS 1 antenna Y position [m] default 0.0
inline constexpr Parameter<float> SENS_GNSS1_OFFY{"SENS_GNSS1_OFFY"};
/// GPS 1 antenna Z position [m] default 0.0
inline constexpr Parameter<float> SENS_GNSS1_OFFZ{"SENS_GNSS1_OFFZ"};
/// Multi GPS primary instance min -1 max 127 default -1
inline constexpr Parameter<int32_t> SENS_GNSS_PRIME{"SENS_GNSS_PRIME"};
/// IMU auto calibration default 1
inline constexpr Parameter<int32_t> SENS_IMU_AUTOCAL{"SENS_IMU_AUTOCAL"};
/// IMU notify clipping default 1
inline constexpr Parameter<int32_t> SENS_IMU_CLPNOTI{"SENS_IMU_CLPNOTI"};
/// IMU inconsistency acceleration threshold [m/s^2] default 1.5
inline constexpr Parameter<float> SENS_IMU_INC_ACC{"SENS_IMU_INC_ACC"};
/// IMU inconsistency angle limit [deg] default 22.5
inline constexpr Parameter<float> SENS_IMU_INC_ANG{"SENS_IMU_INC_ANG"};
/// IMU inconsistency angular rate threshold [deg/s] default 10.5
inline constexpr Parameter<float> SENS_IMU_INC_RAT{"SENS_IMU_INC_RAT"};
/// IMU inconsistency velocity limit [m/s] default 3.0
inline constexpr Parameter<float> SENS_IMU_INC_VEL{"SENS_IMU_INC_VEL"};
/// Sensors hub IMU mode default 1
inline constexpr Parameter<int32_t> SENS_IMU_MODE{"SENS_IMU_MODE"};
/// Magnetometer auto calibration default 0
inline constexpr Parameter<int32_t> SENS_MAG_AUTOCAL{"SENS_MAG_AUTOCAL"};
/// Automatically set external rotations default 1
inline constexpr Parameter<int32_t> SENS_MAG_AUTOROT{"SENS_MAG_AUTOROT"};
/// Sensors hub mag mode default 1
inline constexpr Parameter<int32_t> SENS_MAG_MODE{"SENS_MAG_MODE"};
/// Magnetometer max rate [Hz] min 1 max 200 default 15.0
inline constexpr Parameter<float> SENS_MAG_RATE{"SENS_MAG_RATE"};
/// Bitfield selecting mag sides for calibration min 34 max 63 default 63
inline constexpr Parameter<int32_t> SENS_MAG_SIDES{"SENS_MAG_SIDES"};
/// IMU 0 accelerometer bias standard deviation [m/s^2] min 0.0 max 1.0 default 0.03
inline constexpr Parameter<float> SIH_ACC0_B_STD{"SIH_ACC0_B_STD"};
/// IMU 0 accelerometer bias correlation time [s] min 1.0 max 100000.0 default 300.0
inline constexpr Parameter<float> SIH_ACC0_B_TAU{"SIH_ACC0_B_TAU"};
/// IMU 0 accelerometer white noise density [m/s^2/sqrt(Hz)] min 0.0 max 1.0 default 0.007
inline constexpr Parameter<float> SIH_ACC0_NOISE{"SIH_ACC0_NOISE"};
/// IMU 1 accelerometer bias standard deviation [m/s^2] min 0.0 max 1.0 default 0.03
inline constexpr Parameter<float> SIH_ACC1_B_STD{"SIH_ACC1_B_STD"};
/// IMU 1 accelerometer bias correlation time [s] min 1.0 max 100000.0 default 300.0
inline constexpr Parameter<float> SIH_ACC1_B_TAU{"SIH_ACC1_B_TAU"};
/// IMU 1 accelerometer white noise density [m/s^2/sqrt(Hz)] min 0.0 max 1.0 default 0.007
inline constexpr Parameter<float> SIH_ACC1_NOISE{"SIH_ACC1_NOISE"};
/// IMU 2 accelerometer bias standard deviation [m/s^2] min 0.0 max 1.0 default 0.03
inline constexpr Parameter<float> SIH_ACC2_B_STD{"SIH_ACC2_B_STD"};
/// IMU 2 accelerometer bias correlation time [s] min 1.0 max 100000.0 default 300.0
inline constexpr Parameter<float> SIH_ACC2_B_TAU{"SIH_ACC2_B_TAU"};
/// IMU 2 accelerometer white noise density [m/s^2/sqrt(Hz)] min 0.0 max 1.0 default 0.007
inline constexpr Parameter<float> SIH_ACC2_NOISE{"SIH_ACC2_NOISE"};
/// Enable the simulated downward facing distance sensor default 1
inline constexpr Parameter<int32_t> SIH_DISTSNSR_EN{"SIH_DISTSNSR_EN"};
/// distance sensor maximum range [m] min 0.0 max 1000.0 default 100.0
inline constexpr Parameter<float> SIH_DISTSNSR_MAX{"SIH_DISTSNSR_MAX"};
/// distance sensor minimum range [m] min 0.0 max 10.0 default 0.0
inline constexpr Parameter<float> SIH_DISTSNSR_MIN{"SIH_DISTSNSR_MIN"};
/// Distance sensor measurement noise standard deviation [m] min 0.0 max 10.0 default 0.01
inline constexpr Parameter<float> SIH_DISTSNSR_NOI{"SIH_DISTSNSR_NOI"};
/// if >= 0 the distance sensor measures will be overridden by this value [m] default -1.0
inline constexpr Parameter<float> SIH_DISTSNSR_OVR{"SIH_DISTSNSR_OVR"};
/// Forward thruster static power coefficient min 0.0 default 0.0
inline constexpr Parameter<float> SIH_F_CP0{"SIH_F_CP0"};
/// Forward thruster power coefficient 1 default 0.0
inline constexpr Parameter<float> SIH_F_CP1{"SIH_F_CP1"};
/// Forward thruster power coefficient 2 max 0.0 default 0.0
inline constexpr Parameter<float> SIH_F_CP2{"SIH_F_CP2"};
/// Forward thruster static thrust coefficient min 0.0 default 0.0
inline constexpr Parameter<float> SIH_F_CT0{"SIH_F_CT0"};
/// Forward thruster thrust coefficient 1 default 0.0
inline constexpr Parameter<float> SIH_F_CT1{"SIH_F_CT1"};
/// Forward thruster thrust coefficient 2 max 0.0 default 0.0
inline constexpr Parameter<float> SIH_F_CT2{"SIH_F_CT2"};
/// Forward thruster propeller diameter in inches min 0.1 default 0.1
inline constexpr Parameter<float> SIH_F_DIA_INCH{"SIH_F_DIA_INCH"};
/// Forward thruster max torque (Nm) [Nm] min 0.0 default 0.0165
inline constexpr Parameter<float> SIH_F_Q_MAX{"SIH_F_Q_MAX"};
/// Forward thruster max RPM min 0.1 default 6000.0
inline constexpr Parameter<float> SIH_F_RPM_MAX{"SIH_F_RPM_MAX"};
/// Forward thruster max thrust (N) [N] min 0.0 default 2.0
inline constexpr Parameter<float> SIH_F_T_MAX{"SIH_F_T_MAX"};
/// IMU 0 gyroscope bias standard deviation [rad/s] min 0.0 max 0.1 default 0.003
inline constexpr Parameter<float> SIH_GYR0_B_STD{"SIH_GYR0_B_STD"};
/// IMU 0 gyroscope bias correlation time [s] min 1.0 max 100000.0 default 1000.0
inline constexpr Parameter<float> SIH_GYR0_B_TAU{"SIH_GYR0_B_TAU"};
/// IMU 0 gyroscope white noise density [rad/s/sqrt(Hz)] min 0.0 max 0.1 default 0.0007
inline constexpr Parameter<float> SIH_GYR0_NOISE{"SIH_GYR0_NOISE"};
/// IMU 1 gyroscope bias standard deviation [rad/s] min 0.0 max 0.1 default 0.003
inline constexpr Parameter<float> SIH_GYR1_B_STD{"SIH_GYR1_B_STD"};
/// IMU 1 gyroscope bias correlation time [s] min 1.0 max 100000.0 default 1000.0
inline constexpr Parameter<float> SIH_GYR1_B_TAU{"SIH_GYR1_B_TAU"};
/// IMU 1 gyroscope white noise density [rad/s/sqrt(Hz)] min 0.0 max 0.1 default 0.0007
inline constexpr Parameter<float> SIH_GYR1_NOISE{"SIH_GYR1_NOISE"};
/// IMU 2 gyroscope bias standard deviation [rad/s] min 0.0 max 0.1 default 0.003
inline constexpr Parameter<float> SIH_GYR2_B_STD{"SIH_GYR2_B_STD"};
/// IMU 2 gyroscope bias correlation time [s] min 1.0 max 100000.0 default 1000.0
inline constexpr Parameter<float> SIH_GYR2_B_TAU{"SIH_GYR2_B_TAU"};
/// IMU 2 gyroscope white noise density [rad/s/sqrt(Hz)] min 0.0 max 0.1 default 0.0007
inline constexpr Parameter<float> SIH_GYR2_NOISE{"SIH_GYR2_NOISE"};
/// Number of simulated IMUs min 1 max 3 default 1
inline constexpr Parameter<int32_t> SIH_IMU_COUNT{"SIH_IMU_COUNT"};
/// Vehicle inertia about X axis [kg m^2] min 0.0 default 0.025
inline constexpr Parameter<float> SIH_IXX{"SIH_IXX"};
/// Vehicle cross term inertia xy [kg m^2] default 0.0
inline constexpr Parameter<float> SIH_IXY{"SIH_IXY"};
/// Vehicle cross term inertia xz [kg m^2] default 0.0
inline constexpr Parameter<float> SIH_IXZ{"SIH_IXZ"};
/// Vehicle inertia about Y axis [kg m^2] min 0.0 default 0.025
inline constexpr Parameter<float> SIH_IYY{"SIH_IYY"};
/// Vehicle cross term inertia yz [kg m^2] default 0.0
inline constexpr Parameter<float> SIH_IYZ{"SIH_IYZ"};
/// Vehicle inertia about Z axis [kg m^2] min 0.0 default 0.03
inline constexpr Parameter<float> SIH_IZZ{"SIH_IZZ"};
/// First order drag coefficient [N/(m/s)] min 0.0 default 0.5
inline constexpr Parameter<float> SIH_KDV{"SIH_KDV"};
/// First order angular damper coefficient [Nm/(rad/s)] min 0.0 default 0.025
inline constexpr Parameter<float> SIH_KDW{"SIH_KDW"};
/// Initial AMSL ground altitude [m] min -420.0 max 8848.0 default 489.4
inline constexpr Parameter<float> SIH_LOC_H0{"SIH_LOC_H0"};
/// Initial geodetic latitude [deg] min -90 max 90 default 47.397742
inline constexpr Parameter<float> SIH_LOC_LAT0{"SIH_LOC_LAT0"};
/// Initial geodetic longitude [deg] min -180 max 180 default 8.545594
inline constexpr Parameter<float> SIH_LOC_LON0{"SIH_LOC_LON0"};
/// Initial heading (yaw) of the simulated vehicle [rad] min -3.14159 max 3.14159 default 0.0
inline constexpr Parameter<float> SIH_LOC_YAW0{"SIH_LOC_YAW0"};
/// Pitch arm length [m] min 0.0 default 0.2
inline constexpr Parameter<float> SIH_L_PITCH{"SIH_L_PITCH"};
/// Roll arm length [m] min 0.0 default 0.2
inline constexpr Parameter<float> SIH_L_ROLL{"SIH_L_ROLL"};
/// Vehicle mass [kg] min 0.0 default 1.0
inline constexpr Parameter<float> SIH_MASS{"SIH_MASS"};
/// Enable the simulated optical flow sensor default 0
inline constexpr Parameter<int32_t> SIH_OF_EN{"SIH_OF_EN"};
/// Optical flow maximum ground distance [m] min 1.0 default 30.0
inline constexpr Parameter<float> SIH_OF_H_MAX{"SIH_OF_H_MAX"};
/// Optical flow measurement noise standard deviation [rad/s] min 0.0 max 5.0 default 0.05
inline constexpr Parameter<float> SIH_OF_NOISE{"SIH_OF_NOISE"};
/// Optical flow publication rate [Hz] min 1.0 max 100.0 default 12.0
inline constexpr Parameter<float> SIH_OF_RATE{"SIH_OF_RATE"};
/// Platform velocity towards north [m/s] default 0
inline constexpr Parameter<float> SIH_PLAT_VN{"SIH_PLAT_VN"};
/// Max multicopter propeller torque [Nm] min 0.0 default 0.1
inline constexpr Parameter<float> SIH_Q_MAX{"SIH_Q_MAX"};
/// Ranging beacon measurement noise standard deviation [m] min 0.0 max 100.0 default 30.0
inline constexpr Parameter<float> SIH_RNGBC_NOISE{"SIH_RNGBC_NOISE"};
/// Max multicopter propeller thrust force [N] min 0.0 default 5.0
inline constexpr Parameter<float> SIH_T_MAX{"SIH_T_MAX"};
/// thruster time constant tau [s] default 0.05
inline constexpr Parameter<float> SIH_T_TAU{"SIH_T_TAU"};
/// Vehicle type default 0
inline constexpr Parameter<int32_t> SIH_VEHICLE_TYPE{"SIH_VEHICLE_TYPE"};
/// Wind velocity from east direction [m/s] default 0.0
inline constexpr Parameter<float> SIH_WIND_E{"SIH_WIND_E"};
/// Wind velocity from north direction [m/s] default 0.0
inline constexpr Parameter<float> SIH_WIND_N{"SIH_WIND_N"};
/// AGP failure mode min 0 max 3 default 0
inline constexpr Parameter<int32_t> SIM_AGP_FAIL{"SIM_AGP_FAIL"};
/// simulated barometer pressure offset [Pa] default 0.0
inline constexpr Parameter<float> SIM_BARO_OFF_P{"SIM_BARO_OFF_P"};
/// simulated barometer temperature offset [celcius] default 0.0
inline constexpr Parameter<float> SIM_BARO_OFF_T{"SIM_BARO_OFF_T"};
/// Simulated battery 1 full-discharge time [s] min -1 default -1.0
inline constexpr Parameter<float> SIM_BAT1_DRAIN{"SIM_BAT1_DRAIN"};
/// Simulated battery 1 minimal percentage [%] min -1 max 100 default -1.0
inline constexpr Parameter<float> SIM_BAT1_MIN_PCT{"SIM_BAT1_MIN_PCT"};
/// Simulated battery 2 full-discharge time [s] min -1 default -1.0
inline constexpr Parameter<float> SIM_BAT2_DRAIN{"SIM_BAT2_DRAIN"};
/// Simulated battery 2 minimal percentage [%] min -1 max 100 default -1.0
inline constexpr Parameter<float> SIM_BAT2_MIN_PCT{"SIM_BAT2_MIN_PCT"};
/// Simulated battery 3 full-discharge time [s] min -1 default -1.0
inline constexpr Parameter<float> SIM_BAT3_DRAIN{"SIM_BAT3_DRAIN"};
/// Simulated battery 3 minimal percentage [%] min -1 max 100 default -1.0
inline constexpr Parameter<float> SIM_BAT3_MIN_PCT{"SIM_BAT3_MIN_PCT"};
/// Simulated battery full-discharge time [s] min 0 default 60
inline constexpr Parameter<float> SIM_BAT_DRAIN{"SIM_BAT_DRAIN"};
/// Simulator Battery minimal percentage [%] min 0 max 100 default 50.0
inline constexpr Parameter<float> SIM_BAT_MIN_PCT{"SIM_BAT_MIN_PCT"};
/// simulated GPS number of satellites used min 0 max 50 default 10
inline constexpr Parameter<int32_t> SIM_GPS_USED{"SIM_GPS_USED"};
/// simulated magnetometer X offset [gauss] default 0.0
inline constexpr Parameter<float> SIM_MAG_OFFSET_X{"SIM_MAG_OFFSET_X"};
/// simulated magnetometer Y offset [gauss] default 0.0
inline constexpr Parameter<float> SIM_MAG_OFFSET_Y{"SIM_MAG_OFFSET_Y"};
/// simulated magnetometer Z offset [gauss] default 0.0
inline constexpr Parameter<float> SIM_MAG_OFFSET_Z{"SIM_MAG_OFFSET_Z"};
/// Sensor calibration in SYS_AUTOCONFIG reset default 0
inline constexpr Parameter<int32_t> SYS_AUTOCFG_CAL{"SYS_AUTOCFG_CAL"};
/// Automatically configure default values default 0
inline constexpr Parameter<int32_t> SYS_AUTOCONFIG{"SYS_AUTOCONFIG"};
/// Auto-start script index min 0 max 9999999 default 0
inline constexpr Parameter<int32_t> SYS_AUTOSTART{"SYS_AUTOSTART"};
/// Bootloader update default 0
inline constexpr Parameter<int32_t> SYS_BL_UPDATE{"SYS_BL_UPDATE"};
/// Auto start accel thermal calibration on next boot min 0 max 1 default 0
inline constexpr Parameter<int32_t> SYS_CAL_ACCEL{"SYS_CAL_ACCEL"};
/// Auto start baro thermal calibration on next boot min 0 max 1 default 0
inline constexpr Parameter<int32_t> SYS_CAL_BARO{"SYS_CAL_BARO"};
/// Auto start gyro thermal calibration on next boot min 0 max 1 default 0
inline constexpr Parameter<int32_t> SYS_CAL_GYRO{"SYS_CAL_GYRO"};
/// Required temperature rise during thermal calibration [celcius] min 10 default 24
inline constexpr Parameter<int32_t> SYS_CAL_TDEL{"SYS_CAL_TDEL"};
/// Maximum starting temperature for thermal calibration [celcius] default 10
inline constexpr Parameter<int32_t> SYS_CAL_TMAX{"SYS_CAL_TMAX"};
/// Minimum starting temperature for thermal calibration [celcius] default 5
inline constexpr Parameter<int32_t> SYS_CAL_TMIN{"SYS_CAL_TMIN"};
/// Dataman storage backend default 0
inline constexpr Parameter<int32_t> SYS_DM_BACKEND{"SYS_DM_BACKEND"};
/// Enable factory calibration mode default 0
inline constexpr Parameter<int32_t> SYS_FAC_CAL_MODE{"SYS_FAC_CAL_MODE"};
/// Enable failure injection default 0
inline constexpr Parameter<int32_t> SYS_FAILURE_EN{"SYS_FAILURE_EN"};
/// Accel bias failure injection offset [m/s^2] default 0.2
inline constexpr Parameter<float> SYS_FAIL_A_BIAS{"SYS_FAIL_A_BIAS"};
/// Accel drift failure injection rate [m/s^3] default 0.005
inline constexpr Parameter<float> SYS_FAIL_A_DRIFT{"SYS_FAIL_A_DRIFT"};
/// Accel noise failure injection magnitude [m/s^2] min 0 default 1.0
inline constexpr Parameter<float> SYS_FAIL_A_NOISE{"SYS_FAIL_A_NOISE"};
/// Battery failure injection severity default 3
inline constexpr Parameter<int32_t> SYS_FAIL_BAT_LVL{"SYS_FAIL_BAT_LVL"};
/// GPS Wrong-failure jamming state default 0
inline constexpr Parameter<int32_t> SYS_FAIL_GPS_JAM{"SYS_FAIL_GPS_JAM"};
/// GPS Wrong-failure fix type default 2
inline constexpr Parameter<int32_t> SYS_FAIL_GPS_WRG{"SYS_FAIL_GPS_WRG"};
/// Gyro bias failure injection offset [rad/s] default 0.01
inline constexpr Parameter<float> SYS_FAIL_G_BIAS{"SYS_FAIL_G_BIAS"};
/// Gyro drift failure injection rate [rad/s^2] default 0.001
inline constexpr Parameter<float> SYS_FAIL_G_DRIFT{"SYS_FAIL_G_DRIFT"};
/// Gyro noise failure injection magnitude [rad/s] min 0 default 0.05
inline constexpr Parameter<float> SYS_FAIL_G_NOISE{"SYS_FAIL_G_NOISE"};
/// Instances failed by the RC switch min 0 max 65535 default 1
inline constexpr Parameter<int32_t> SYS_FAIL_RC_INST{"SYS_FAIL_RC_INST"};
/// Failure type applied by the RC switch default 0
inline constexpr Parameter<int32_t> SYS_FAIL_RC_MODE{"SYS_FAIL_RC_MODE"};
/// RC aux input that clears all failures min 0 max 6 default 0
inline constexpr Parameter<int32_t> SYS_FAIL_RC_RST{"SYS_FAIL_RC_RST"};
/// RC aux input that triggers failure injection min 0 max 6 default 0
inline constexpr Parameter<int32_t> SYS_FAIL_RC_SRC{"SYS_FAIL_RC_SRC"};
/// Component failed by the RC switch default 101
inline constexpr Parameter<int32_t> SYS_FAIL_RC_UNIT{"SYS_FAIL_RC_UNIT"};
/// Control if the vehicle has a barometer default 1
inline constexpr Parameter<int32_t> SYS_HAS_BARO{"SYS_HAS_BARO"};
/// Control if the vehicle has a GPS default 1
inline constexpr Parameter<int32_t> SYS_HAS_GPS{"SYS_HAS_GPS"};
/// Control if and how many magnetometers are expected default 1
inline constexpr Parameter<int32_t> SYS_HAS_MAG{"SYS_HAS_MAG"};
/// Control if the vehicle has an airspeed sensor min 0 max 1 default 0
inline constexpr Parameter<int32_t> SYS_HAS_NUM_ASPD{"SYS_HAS_NUM_ASPD"};
/// Control how many batteries are required min 0 max 3 default 0
inline constexpr Parameter<int32_t> SYS_HAS_NUM_BAT{"SYS_HAS_NUM_BAT"};
/// Number of distance sensors to check being available min 0 max 4 default 0
inline constexpr Parameter<int32_t> SYS_HAS_NUM_DIST{"SYS_HAS_NUM_DIST"};
/// Control if and how many GNSS receivers are required min 0 max 2 default 0
inline constexpr Parameter<int32_t> SYS_HAS_NUM_GNSS{"SYS_HAS_NUM_GNSS"};
/// Number of optical flow sensors required to be available min 0 max 1 default 0
inline constexpr Parameter<int32_t> SYS_HAS_NUM_OF{"SYS_HAS_NUM_OF"};
/// Enable HITL/SIH mode on next boot default 0
inline constexpr Parameter<int32_t> SYS_HITL{"SYS_HITL"};
/// Turn off the board status LEDs default 0
inline constexpr Parameter<int32_t> SYS_LED_OFF{"SYS_LED_OFF"};
/// Parameter version min 0 default 1
inline constexpr Parameter<int32_t> SYS_PARAM_VER{"SYS_PARAM_VER"};
/// RGB Led brightness limit [%] default 1.0
inline constexpr Parameter<float> SYS_RGB_MAXBRT{"SYS_RGB_MAXBRT"};
/// Enable stack checking default 1
inline constexpr Parameter<int32_t> SYS_STCK_EN{"SYS_STCK_EN"};
/// Select the source of the system time min 0 max 31 default 31
inline constexpr Parameter<int32_t> SYS_TIME_SRC{"SYS_TIME_SRC"};
/// Responsiveness min -1 max 1 default -0.4
inline constexpr Parameter<float> SYS_VEHICLE_RESP{"SYS_VEHICLE_RESP"};
/// ID of Accelerometer that the calibration is for default 0
inline constexpr Parameter<int32_t> TC_A0_ID{"TC_A0_ID"};
/// Accelerometer calibration maximum temperature [celcius] default 100.0
inline constexpr Parameter<float> TC_A0_TMAX{"TC_A0_TMAX"};
/// Accelerometer calibration minimum temperature [celcius] default 0.0
inline constexpr Parameter<float> TC_A0_TMIN{"TC_A0_TMIN"};
/// Accelerometer calibration reference temperature [celcius] default 25.0
inline constexpr Parameter<float> TC_A0_TREF{"TC_A0_TREF"};
/// Accelerometer offset temperature ^0 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_A0_X0_0{"TC_A0_X0_0"};
/// Accelerometer offset temperature ^0 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_A0_X0_1{"TC_A0_X0_1"};
/// Accelerometer offset temperature ^0 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_A0_X0_2{"TC_A0_X0_2"};
/// Accelerometer offset temperature ^1 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_A0_X1_0{"TC_A0_X1_0"};
/// Accelerometer offset temperature ^1 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_A0_X1_1{"TC_A0_X1_1"};
/// Accelerometer offset temperature ^1 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_A0_X1_2{"TC_A0_X1_2"};
/// Accelerometer offset temperature ^2 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_A0_X2_0{"TC_A0_X2_0"};
/// Accelerometer offset temperature ^2 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_A0_X2_1{"TC_A0_X2_1"};
/// Accelerometer offset temperature ^2 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_A0_X2_2{"TC_A0_X2_2"};
/// Accelerometer offset temperature ^3 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_A0_X3_0{"TC_A0_X3_0"};
/// Accelerometer offset temperature ^3 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_A0_X3_1{"TC_A0_X3_1"};
/// Accelerometer offset temperature ^3 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_A0_X3_2{"TC_A0_X3_2"};
/// ID of Accelerometer that the calibration is for default 0
inline constexpr Parameter<int32_t> TC_A1_ID{"TC_A1_ID"};
/// Accelerometer calibration maximum temperature [celcius] default 100.0
inline constexpr Parameter<float> TC_A1_TMAX{"TC_A1_TMAX"};
/// Accelerometer calibration minimum temperature [celcius] default 0.0
inline constexpr Parameter<float> TC_A1_TMIN{"TC_A1_TMIN"};
/// Accelerometer calibration reference temperature [celcius] default 25.0
inline constexpr Parameter<float> TC_A1_TREF{"TC_A1_TREF"};
/// Accelerometer offset temperature ^0 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_A1_X0_0{"TC_A1_X0_0"};
/// Accelerometer offset temperature ^0 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_A1_X0_1{"TC_A1_X0_1"};
/// Accelerometer offset temperature ^0 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_A1_X0_2{"TC_A1_X0_2"};
/// Accelerometer offset temperature ^1 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_A1_X1_0{"TC_A1_X1_0"};
/// Accelerometer offset temperature ^1 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_A1_X1_1{"TC_A1_X1_1"};
/// Accelerometer offset temperature ^1 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_A1_X1_2{"TC_A1_X1_2"};
/// Accelerometer offset temperature ^2 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_A1_X2_0{"TC_A1_X2_0"};
/// Accelerometer offset temperature ^2 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_A1_X2_1{"TC_A1_X2_1"};
/// Accelerometer offset temperature ^2 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_A1_X2_2{"TC_A1_X2_2"};
/// Accelerometer offset temperature ^3 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_A1_X3_0{"TC_A1_X3_0"};
/// Accelerometer offset temperature ^3 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_A1_X3_1{"TC_A1_X3_1"};
/// Accelerometer offset temperature ^3 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_A1_X3_2{"TC_A1_X3_2"};
/// ID of Accelerometer that the calibration is for default 0
inline constexpr Parameter<int32_t> TC_A2_ID{"TC_A2_ID"};
/// Accelerometer calibration maximum temperature [celcius] default 100.0
inline constexpr Parameter<float> TC_A2_TMAX{"TC_A2_TMAX"};
/// Accelerometer calibration minimum temperature [celcius] default 0.0
inline constexpr Parameter<float> TC_A2_TMIN{"TC_A2_TMIN"};
/// Accelerometer calibration reference temperature [celcius] default 25.0
inline constexpr Parameter<float> TC_A2_TREF{"TC_A2_TREF"};
/// Accelerometer offset temperature ^0 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_A2_X0_0{"TC_A2_X0_0"};
/// Accelerometer offset temperature ^0 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_A2_X0_1{"TC_A2_X0_1"};
/// Accelerometer offset temperature ^0 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_A2_X0_2{"TC_A2_X0_2"};
/// Accelerometer offset temperature ^1 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_A2_X1_0{"TC_A2_X1_0"};
/// Accelerometer offset temperature ^1 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_A2_X1_1{"TC_A2_X1_1"};
/// Accelerometer offset temperature ^1 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_A2_X1_2{"TC_A2_X1_2"};
/// Accelerometer offset temperature ^2 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_A2_X2_0{"TC_A2_X2_0"};
/// Accelerometer offset temperature ^2 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_A2_X2_1{"TC_A2_X2_1"};
/// Accelerometer offset temperature ^2 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_A2_X2_2{"TC_A2_X2_2"};
/// Accelerometer offset temperature ^3 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_A2_X3_0{"TC_A2_X3_0"};
/// Accelerometer offset temperature ^3 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_A2_X3_1{"TC_A2_X3_1"};
/// Accelerometer offset temperature ^3 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_A2_X3_2{"TC_A2_X3_2"};
/// ID of Accelerometer that the calibration is for default 0
inline constexpr Parameter<int32_t> TC_A3_ID{"TC_A3_ID"};
/// Accelerometer calibration maximum temperature [celcius] default 100.0
inline constexpr Parameter<float> TC_A3_TMAX{"TC_A3_TMAX"};
/// Accelerometer calibration minimum temperature [celcius] default 0.0
inline constexpr Parameter<float> TC_A3_TMIN{"TC_A3_TMIN"};
/// Accelerometer calibration reference temperature [celcius] default 25.0
inline constexpr Parameter<float> TC_A3_TREF{"TC_A3_TREF"};
/// Accelerometer offset temperature ^0 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_A3_X0_0{"TC_A3_X0_0"};
/// Accelerometer offset temperature ^0 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_A3_X0_1{"TC_A3_X0_1"};
/// Accelerometer offset temperature ^0 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_A3_X0_2{"TC_A3_X0_2"};
/// Accelerometer offset temperature ^1 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_A3_X1_0{"TC_A3_X1_0"};
/// Accelerometer offset temperature ^1 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_A3_X1_1{"TC_A3_X1_1"};
/// Accelerometer offset temperature ^1 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_A3_X1_2{"TC_A3_X1_2"};
/// Accelerometer offset temperature ^2 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_A3_X2_0{"TC_A3_X2_0"};
/// Accelerometer offset temperature ^2 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_A3_X2_1{"TC_A3_X2_1"};
/// Accelerometer offset temperature ^2 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_A3_X2_2{"TC_A3_X2_2"};
/// Accelerometer offset temperature ^3 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_A3_X3_0{"TC_A3_X3_0"};
/// Accelerometer offset temperature ^3 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_A3_X3_1{"TC_A3_X3_1"};
/// Accelerometer offset temperature ^3 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_A3_X3_2{"TC_A3_X3_2"};
/// Thermal compensation for accelerometer sensors default 0
inline constexpr Parameter<int32_t> TC_A_ENABLE{"TC_A_ENABLE"};
/// ID of Barometer that the calibration is for default 0
inline constexpr Parameter<int32_t> TC_B0_ID{"TC_B0_ID"};
/// Barometer calibration maximum temperature [celcius] default 75.0
inline constexpr Parameter<float> TC_B0_TMAX{"TC_B0_TMAX"};
/// Barometer calibration minimum temperature [celcius] default 5.0
inline constexpr Parameter<float> TC_B0_TMIN{"TC_B0_TMIN"};
/// Barometer calibration reference temperature [celcius] default 40.0
inline constexpr Parameter<float> TC_B0_TREF{"TC_B0_TREF"};
/// Barometer offset temperature ^0 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B0_X0{"TC_B0_X0"};
/// Barometer offset temperature ^1 polynomial coefficients default 0.0
inline constexpr Parameter<float> TC_B0_X1{"TC_B0_X1"};
/// Barometer offset temperature ^2 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B0_X2{"TC_B0_X2"};
/// Barometer offset temperature ^3 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B0_X3{"TC_B0_X3"};
/// Barometer offset temperature ^4 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B0_X4{"TC_B0_X4"};
/// Barometer offset temperature ^5 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B0_X5{"TC_B0_X5"};
/// ID of Barometer that the calibration is for default 0
inline constexpr Parameter<int32_t> TC_B1_ID{"TC_B1_ID"};
/// Barometer calibration maximum temperature [celcius] default 75.0
inline constexpr Parameter<float> TC_B1_TMAX{"TC_B1_TMAX"};
/// Barometer calibration minimum temperature [celcius] default 5.0
inline constexpr Parameter<float> TC_B1_TMIN{"TC_B1_TMIN"};
/// Barometer calibration reference temperature [celcius] default 40.0
inline constexpr Parameter<float> TC_B1_TREF{"TC_B1_TREF"};
/// Barometer offset temperature ^0 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B1_X0{"TC_B1_X0"};
/// Barometer offset temperature ^1 polynomial coefficients default 0.0
inline constexpr Parameter<float> TC_B1_X1{"TC_B1_X1"};
/// Barometer offset temperature ^2 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B1_X2{"TC_B1_X2"};
/// Barometer offset temperature ^3 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B1_X3{"TC_B1_X3"};
/// Barometer offset temperature ^4 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B1_X4{"TC_B1_X4"};
/// Barometer offset temperature ^5 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B1_X5{"TC_B1_X5"};
/// ID of Barometer that the calibration is for default 0
inline constexpr Parameter<int32_t> TC_B2_ID{"TC_B2_ID"};
/// Barometer calibration maximum temperature [celcius] default 75.0
inline constexpr Parameter<float> TC_B2_TMAX{"TC_B2_TMAX"};
/// Barometer calibration minimum temperature [celcius] default 5.0
inline constexpr Parameter<float> TC_B2_TMIN{"TC_B2_TMIN"};
/// Barometer calibration reference temperature [celcius] default 40.0
inline constexpr Parameter<float> TC_B2_TREF{"TC_B2_TREF"};
/// Barometer offset temperature ^0 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B2_X0{"TC_B2_X0"};
/// Barometer offset temperature ^1 polynomial coefficients default 0.0
inline constexpr Parameter<float> TC_B2_X1{"TC_B2_X1"};
/// Barometer offset temperature ^2 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B2_X2{"TC_B2_X2"};
/// Barometer offset temperature ^3 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B2_X3{"TC_B2_X3"};
/// Barometer offset temperature ^4 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B2_X4{"TC_B2_X4"};
/// Barometer offset temperature ^5 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B2_X5{"TC_B2_X5"};
/// ID of Barometer that the calibration is for default 0
inline constexpr Parameter<int32_t> TC_B3_ID{"TC_B3_ID"};
/// Barometer calibration maximum temperature [celcius] default 75.0
inline constexpr Parameter<float> TC_B3_TMAX{"TC_B3_TMAX"};
/// Barometer calibration minimum temperature [celcius] default 5.0
inline constexpr Parameter<float> TC_B3_TMIN{"TC_B3_TMIN"};
/// Barometer calibration reference temperature [celcius] default 40.0
inline constexpr Parameter<float> TC_B3_TREF{"TC_B3_TREF"};
/// Barometer offset temperature ^0 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B3_X0{"TC_B3_X0"};
/// Barometer offset temperature ^1 polynomial coefficients default 0.0
inline constexpr Parameter<float> TC_B3_X1{"TC_B3_X1"};
/// Barometer offset temperature ^2 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B3_X2{"TC_B3_X2"};
/// Barometer offset temperature ^3 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B3_X3{"TC_B3_X3"};
/// Barometer offset temperature ^4 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B3_X4{"TC_B3_X4"};
/// Barometer offset temperature ^5 polynomial coefficient default 0.0
inline constexpr Parameter<float> TC_B3_X5{"TC_B3_X5"};
/// Thermal compensation for barometric pressure sensors default 0
inline constexpr Parameter<int32_t> TC_B_ENABLE{"TC_B_ENABLE"};
/// ID of Gyro that the calibration is for default 0
inline constexpr Parameter<int32_t> TC_G0_ID{"TC_G0_ID"};
/// Gyro calibration maximum temperature [celcius] default 100.0
inline constexpr Parameter<float> TC_G0_TMAX{"TC_G0_TMAX"};
/// Gyro calibration minimum temperature [celcius] default 0.0
inline constexpr Parameter<float> TC_G0_TMIN{"TC_G0_TMIN"};
/// Gyro calibration reference temperature [celcius] default 25.0
inline constexpr Parameter<float> TC_G0_TREF{"TC_G0_TREF"};
/// Gyro rate offset temperature ^0 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_G0_X0_0{"TC_G0_X0_0"};
/// Gyro rate offset temperature ^0 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_G0_X0_1{"TC_G0_X0_1"};
/// Gyro rate offset temperature ^0 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_G0_X0_2{"TC_G0_X0_2"};
/// Gyro rate offset temperature ^1 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_G0_X1_0{"TC_G0_X1_0"};
/// Gyro rate offset temperature ^1 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_G0_X1_1{"TC_G0_X1_1"};
/// Gyro rate offset temperature ^1 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_G0_X1_2{"TC_G0_X1_2"};
/// Gyro rate offset temperature ^2 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_G0_X2_0{"TC_G0_X2_0"};
/// Gyro rate offset temperature ^2 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_G0_X2_1{"TC_G0_X2_1"};
/// Gyro rate offset temperature ^2 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_G0_X2_2{"TC_G0_X2_2"};
/// Gyro rate offset temperature ^3 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_G0_X3_0{"TC_G0_X3_0"};
/// Gyro rate offset temperature ^3 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_G0_X3_1{"TC_G0_X3_1"};
/// Gyro rate offset temperature ^3 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_G0_X3_2{"TC_G0_X3_2"};
/// ID of Gyro that the calibration is for default 0
inline constexpr Parameter<int32_t> TC_G1_ID{"TC_G1_ID"};
/// Gyro calibration maximum temperature [celcius] default 100.0
inline constexpr Parameter<float> TC_G1_TMAX{"TC_G1_TMAX"};
/// Gyro calibration minimum temperature [celcius] default 0.0
inline constexpr Parameter<float> TC_G1_TMIN{"TC_G1_TMIN"};
/// Gyro calibration reference temperature [celcius] default 25.0
inline constexpr Parameter<float> TC_G1_TREF{"TC_G1_TREF"};
/// Gyro rate offset temperature ^0 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_G1_X0_0{"TC_G1_X0_0"};
/// Gyro rate offset temperature ^0 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_G1_X0_1{"TC_G1_X0_1"};
/// Gyro rate offset temperature ^0 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_G1_X0_2{"TC_G1_X0_2"};
/// Gyro rate offset temperature ^1 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_G1_X1_0{"TC_G1_X1_0"};
/// Gyro rate offset temperature ^1 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_G1_X1_1{"TC_G1_X1_1"};
/// Gyro rate offset temperature ^1 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_G1_X1_2{"TC_G1_X1_2"};
/// Gyro rate offset temperature ^2 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_G1_X2_0{"TC_G1_X2_0"};
/// Gyro rate offset temperature ^2 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_G1_X2_1{"TC_G1_X2_1"};
/// Gyro rate offset temperature ^2 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_G1_X2_2{"TC_G1_X2_2"};
/// Gyro rate offset temperature ^3 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_G1_X3_0{"TC_G1_X3_0"};
/// Gyro rate offset temperature ^3 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_G1_X3_1{"TC_G1_X3_1"};
/// Gyro rate offset temperature ^3 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_G1_X3_2{"TC_G1_X3_2"};
/// ID of Gyro that the calibration is for default 0
inline constexpr Parameter<int32_t> TC_G2_ID{"TC_G2_ID"};
/// Gyro calibration maximum temperature [celcius] default 100.0
inline constexpr Parameter<float> TC_G2_TMAX{"TC_G2_TMAX"};
/// Gyro calibration minimum temperature [celcius] default 0.0
inline constexpr Parameter<float> TC_G2_TMIN{"TC_G2_TMIN"};
/// Gyro calibration reference temperature [celcius] default 25.0
inline constexpr Parameter<float> TC_G2_TREF{"TC_G2_TREF"};
/// Gyro rate offset temperature ^0 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_G2_X0_0{"TC_G2_X0_0"};
/// Gyro rate offset temperature ^0 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_G2_X0_1{"TC_G2_X0_1"};
/// Gyro rate offset temperature ^0 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_G2_X0_2{"TC_G2_X0_2"};
/// Gyro rate offset temperature ^1 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_G2_X1_0{"TC_G2_X1_0"};
/// Gyro rate offset temperature ^1 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_G2_X1_1{"TC_G2_X1_1"};
/// Gyro rate offset temperature ^1 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_G2_X1_2{"TC_G2_X1_2"};
/// Gyro rate offset temperature ^2 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_G2_X2_0{"TC_G2_X2_0"};
/// Gyro rate offset temperature ^2 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_G2_X2_1{"TC_G2_X2_1"};
/// Gyro rate offset temperature ^2 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_G2_X2_2{"TC_G2_X2_2"};
/// Gyro rate offset temperature ^3 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_G2_X3_0{"TC_G2_X3_0"};
/// Gyro rate offset temperature ^3 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_G2_X3_1{"TC_G2_X3_1"};
/// Gyro rate offset temperature ^3 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_G2_X3_2{"TC_G2_X3_2"};
/// ID of Gyro that the calibration is for default 0
inline constexpr Parameter<int32_t> TC_G3_ID{"TC_G3_ID"};
/// Gyro calibration maximum temperature [celcius] default 100.0
inline constexpr Parameter<float> TC_G3_TMAX{"TC_G3_TMAX"};
/// Gyro calibration minimum temperature [celcius] default 0.0
inline constexpr Parameter<float> TC_G3_TMIN{"TC_G3_TMIN"};
/// Gyro calibration reference temperature [celcius] default 25.0
inline constexpr Parameter<float> TC_G3_TREF{"TC_G3_TREF"};
/// Gyro rate offset temperature ^0 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_G3_X0_0{"TC_G3_X0_0"};
/// Gyro rate offset temperature ^0 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_G3_X0_1{"TC_G3_X0_1"};
/// Gyro rate offset temperature ^0 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_G3_X0_2{"TC_G3_X0_2"};
/// Gyro rate offset temperature ^1 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_G3_X1_0{"TC_G3_X1_0"};
/// Gyro rate offset temperature ^1 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_G3_X1_1{"TC_G3_X1_1"};
/// Gyro rate offset temperature ^1 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_G3_X1_2{"TC_G3_X1_2"};
/// Gyro rate offset temperature ^2 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_G3_X2_0{"TC_G3_X2_0"};
/// Gyro rate offset temperature ^2 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_G3_X2_1{"TC_G3_X2_1"};
/// Gyro rate offset temperature ^2 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_G3_X2_2{"TC_G3_X2_2"};
/// Gyro rate offset temperature ^3 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_G3_X3_0{"TC_G3_X3_0"};
/// Gyro rate offset temperature ^3 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_G3_X3_1{"TC_G3_X3_1"};
/// Gyro rate offset temperature ^3 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_G3_X3_2{"TC_G3_X3_2"};
/// Thermal compensation for rate gyro sensors default 0
inline constexpr Parameter<int32_t> TC_G_ENABLE{"TC_G_ENABLE"};
/// ID of Magnetometer that the calibration is for default 0
inline constexpr Parameter<int32_t> TC_M0_ID{"TC_M0_ID"};
/// Magnetometer calibration maximum temperature [celcius] default 100.0
inline constexpr Parameter<float> TC_M0_TMAX{"TC_M0_TMAX"};
/// Magnetometer calibration minimum temperature [celcius] default 0.0
inline constexpr Parameter<float> TC_M0_TMIN{"TC_M0_TMIN"};
/// Magnetometer calibration reference temperature [celcius] default 25.0
inline constexpr Parameter<float> TC_M0_TREF{"TC_M0_TREF"};
/// Magnetometer offset temperature ^0 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_M0_X0_0{"TC_M0_X0_0"};
/// Magnetometer offset temperature ^0 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_M0_X0_1{"TC_M0_X0_1"};
/// Magnetometer offset temperature ^0 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_M0_X0_2{"TC_M0_X0_2"};
/// Magnetometer offset temperature ^1 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_M0_X1_0{"TC_M0_X1_0"};
/// Magnetometer offset temperature ^1 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_M0_X1_1{"TC_M0_X1_1"};
/// Magnetometer offset temperature ^1 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_M0_X1_2{"TC_M0_X1_2"};
/// Magnetometer offset temperature ^2 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_M0_X2_0{"TC_M0_X2_0"};
/// Magnetometer offset temperature ^2 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_M0_X2_1{"TC_M0_X2_1"};
/// Magnetometer offset temperature ^2 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_M0_X2_2{"TC_M0_X2_2"};
/// Magnetometer offset temperature ^3 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_M0_X3_0{"TC_M0_X3_0"};
/// Magnetometer offset temperature ^3 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_M0_X3_1{"TC_M0_X3_1"};
/// Magnetometer offset temperature ^3 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_M0_X3_2{"TC_M0_X3_2"};
/// ID of Magnetometer that the calibration is for default 0
inline constexpr Parameter<int32_t> TC_M1_ID{"TC_M1_ID"};
/// Magnetometer calibration maximum temperature [celcius] default 100.0
inline constexpr Parameter<float> TC_M1_TMAX{"TC_M1_TMAX"};
/// Magnetometer calibration minimum temperature [celcius] default 0.0
inline constexpr Parameter<float> TC_M1_TMIN{"TC_M1_TMIN"};
/// Magnetometer calibration reference temperature [celcius] default 25.0
inline constexpr Parameter<float> TC_M1_TREF{"TC_M1_TREF"};
/// Magnetometer offset temperature ^0 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_M1_X0_0{"TC_M1_X0_0"};
/// Magnetometer offset temperature ^0 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_M1_X0_1{"TC_M1_X0_1"};
/// Magnetometer offset temperature ^0 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_M1_X0_2{"TC_M1_X0_2"};
/// Magnetometer offset temperature ^1 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_M1_X1_0{"TC_M1_X1_0"};
/// Magnetometer offset temperature ^1 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_M1_X1_1{"TC_M1_X1_1"};
/// Magnetometer offset temperature ^1 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_M1_X1_2{"TC_M1_X1_2"};
/// Magnetometer offset temperature ^2 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_M1_X2_0{"TC_M1_X2_0"};
/// Magnetometer offset temperature ^2 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_M1_X2_1{"TC_M1_X2_1"};
/// Magnetometer offset temperature ^2 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_M1_X2_2{"TC_M1_X2_2"};
/// Magnetometer offset temperature ^3 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_M1_X3_0{"TC_M1_X3_0"};
/// Magnetometer offset temperature ^3 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_M1_X3_1{"TC_M1_X3_1"};
/// Magnetometer offset temperature ^3 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_M1_X3_2{"TC_M1_X3_2"};
/// ID of Magnetometer that the calibration is for default 0
inline constexpr Parameter<int32_t> TC_M2_ID{"TC_M2_ID"};
/// Magnetometer calibration maximum temperature [celcius] default 100.0
inline constexpr Parameter<float> TC_M2_TMAX{"TC_M2_TMAX"};
/// Magnetometer calibration minimum temperature [celcius] default 0.0
inline constexpr Parameter<float> TC_M2_TMIN{"TC_M2_TMIN"};
/// Magnetometer calibration reference temperature [celcius] default 25.0
inline constexpr Parameter<float> TC_M2_TREF{"TC_M2_TREF"};
/// Magnetometer offset temperature ^0 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_M2_X0_0{"TC_M2_X0_0"};
/// Magnetometer offset temperature ^0 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_M2_X0_1{"TC_M2_X0_1"};
/// Magnetometer offset temperature ^0 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_M2_X0_2{"TC_M2_X0_2"};
/// Magnetometer offset temperature ^1 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_M2_X1_0{"TC_M2_X1_0"};
/// Magnetometer offset temperature ^1 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_M2_X1_1{"TC_M2_X1_1"};
/// Magnetometer offset temperature ^1 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_M2_X1_2{"TC_M2_X1_2"};
/// Magnetometer offset temperature ^2 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_M2_X2_0{"TC_M2_X2_0"};
/// Magnetometer offset temperature ^2 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_M2_X2_1{"TC_M2_X2_1"};
/// Magnetometer offset temperature ^2 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_M2_X2_2{"TC_M2_X2_2"};
/// Magnetometer offset temperature ^3 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_M2_X3_0{"TC_M2_X3_0"};
/// Magnetometer offset temperature ^3 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_M2_X3_1{"TC_M2_X3_1"};
/// Magnetometer offset temperature ^3 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_M2_X3_2{"TC_M2_X3_2"};
/// ID of Magnetometer that the calibration is for default 0
inline constexpr Parameter<int32_t> TC_M3_ID{"TC_M3_ID"};
/// Magnetometer calibration maximum temperature [celcius] default 100.0
inline constexpr Parameter<float> TC_M3_TMAX{"TC_M3_TMAX"};
/// Magnetometer calibration minimum temperature [celcius] default 0.0
inline constexpr Parameter<float> TC_M3_TMIN{"TC_M3_TMIN"};
/// Magnetometer calibration reference temperature [celcius] default 25.0
inline constexpr Parameter<float> TC_M3_TREF{"TC_M3_TREF"};
/// Magnetometer offset temperature ^0 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_M3_X0_0{"TC_M3_X0_0"};
/// Magnetometer offset temperature ^0 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_M3_X0_1{"TC_M3_X0_1"};
/// Magnetometer offset temperature ^0 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_M3_X0_2{"TC_M3_X0_2"};
/// Magnetometer offset temperature ^1 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_M3_X1_0{"TC_M3_X1_0"};
/// Magnetometer offset temperature ^1 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_M3_X1_1{"TC_M3_X1_1"};
/// Magnetometer offset temperature ^1 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_M3_X1_2{"TC_M3_X1_2"};
/// Magnetometer offset temperature ^2 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_M3_X2_0{"TC_M3_X2_0"};
/// Magnetometer offset temperature ^2 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_M3_X2_1{"TC_M3_X2_1"};
/// Magnetometer offset temperature ^2 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_M3_X2_2{"TC_M3_X2_2"};
/// Magnetometer offset temperature ^3 polynomial coefficient - X axis default 0.0
inline constexpr Parameter<float> TC_M3_X3_0{"TC_M3_X3_0"};
/// Magnetometer offset temperature ^3 polynomial coefficient - Y axis default 0.0
inline constexpr Parameter<float> TC_M3_X3_1{"TC_M3_X3_1"};
/// Magnetometer offset temperature ^3 polynomial coefficient - Z axis default 0.0
inline constexpr Parameter<float> TC_M3_X3_2{"TC_M3_X3_2"};
/// Thermal compensation for magnetometer sensors default 0
inline constexpr Parameter<int32_t> TC_M_ENABLE{"TC_M_ENABLE"};
/// Thrust to motor control signal model parameter min 0.0 max 1.0 default 0.0
inline constexpr Parameter<float> THR_MDL_FAC{"THR_MDL_FAC"};
/// Pitch trim min -0.5 max 0.5 default 0.0
inline constexpr Parameter<float> TRIM_PITCH{"TRIM_PITCH"};
/// Roll trim min -0.5 max 0.5 default 0.0
inline constexpr Parameter<float> TRIM_ROLL{"TRIM_ROLL"};
/// Yaw trim min -0.5 max 0.5 default 0.0
inline constexpr Parameter<float> TRIM_YAW{"TRIM_YAW"};
/// Gain of D controller X default 0.2
inline constexpr Parameter<float> UUV_GAIN_X_D{"UUV_GAIN_X_D"};
/// Gain of P controller X default 1.0
inline constexpr Parameter<float> UUV_GAIN_X_P{"UUV_GAIN_X_P"};
/// Gain of D controller Y default 0.2
inline constexpr Parameter<float> UUV_GAIN_Y_D{"UUV_GAIN_Y_D"};
/// Gain of P controller Y default 1.0
inline constexpr Parameter<float> UUV_GAIN_Y_P{"UUV_GAIN_Y_P"};
/// Gain of D controller Z default 0.2
inline constexpr Parameter<float> UUV_GAIN_Z_D{"UUV_GAIN_Z_D"};
/// Gain of P controller Z default 1.0
inline constexpr Parameter<float> UUV_GAIN_Z_P{"UUV_GAIN_Z_P"};
/// Height rc-button down min 0 max 16 default 12
inline constexpr Parameter<int32_t> UUV_HGT_B_DOWN{"UUV_HGT_B_DOWN"};
/// Height rc-button up min 0 max 16 default 11
inline constexpr Parameter<int32_t> UUV_HGT_B_UP{"UUV_HGT_B_UP"};
/// Height differential gain default 1.0
inline constexpr Parameter<float> UUV_HGT_D{"UUV_HGT_D"};
/// Height integrational gain default 0.2
inline constexpr Parameter<float> UUV_HGT_I{"UUV_HGT_I"};
/// sum speed of error for integrational gain default 1.0
inline constexpr Parameter<float> UUV_HGT_I_SPD{"UUV_HGT_I_SPD"};
/// Max height error from manual input [m] default 0.3
inline constexpr Parameter<float> UUV_HGT_MAX_DIFF{"UUV_HGT_MAX_DIFF"};
/// Height proportional gain default 1.0
inline constexpr Parameter<float> UUV_HGT_P{"UUV_HGT_P"};
/// Height change strength from manual input default 1.0
inline constexpr Parameter<float> UUV_HGT_STR{"UUV_HGT_STR"};
/// Pitch gain for manual inputs in manual control mode min 0.0 default 0.05
inline constexpr Parameter<float> UUV_MGM_PITCH{"UUV_MGM_PITCH"};
/// Roll gain for manual inputs in manual control mode min 0.0 default 0.05
inline constexpr Parameter<float> UUV_MGM_ROLL{"UUV_MGM_ROLL"};
/// Throttle gain for manual inputs in manual control mode min 0.0 default 0.1
inline constexpr Parameter<float> UUV_MGM_THRTL{"UUV_MGM_THRTL"};
/// Yaw gain for manual inputs in manual control mode min 0.0 default 0.05
inline constexpr Parameter<float> UUV_MGM_YAW{"UUV_MGM_YAW"};
/// Gain for position control velocity setpoint update default 0.5
inline constexpr Parameter<float> UUV_PGM_VEL{"UUV_PGM_VEL"};
/// Pitch differential gain default 2.0
inline constexpr Parameter<float> UUV_PITCH_D{"UUV_PITCH_D"};
/// Pitch proportional gain default 4.0
inline constexpr Parameter<float> UUV_PITCH_P{"UUV_PITCH_P"};
/// Stabilization mode(1) or Position Control(0) default 1
inline constexpr Parameter<int32_t> UUV_POS_MODE{"UUV_POS_MODE"};
/// Deadband for changing position setpoint default 0.1
inline constexpr Parameter<float> UUV_POS_STICK_DB{"UUV_POS_STICK_DB"};
/// Pitch gain for manual inputs in rate control mode min 0.0 default 100.0
inline constexpr Parameter<float> UUV_RGM_PITCH{"UUV_RGM_PITCH"};
/// Roll gain for manual inputs in rate control mode min 0.0 default 100.0
inline constexpr Parameter<float> UUV_RGM_ROLL{"UUV_RGM_ROLL"};
/// Throttle gain for manual inputs in rate control mode min 0.0 default 10.0
inline constexpr Parameter<float> UUV_RGM_THRTL{"UUV_RGM_THRTL"};
/// Yaw gain for manual inputs in rate control mode min 0.0 default 100.0
inline constexpr Parameter<float> UUV_RGM_YAW{"UUV_RGM_YAW"};
/// Roll differential gain default 1.5
inline constexpr Parameter<float> UUV_ROLL_D{"UUV_ROLL_D"};
/// Roll proportional gain default 4.0
inline constexpr Parameter<float> UUV_ROLL_P{"UUV_ROLL_P"};
/// Pitch gain for manual inputs in attitude control mode min 0.0 default 0.5
inline constexpr Parameter<float> UUV_SGM_PITCH{"UUV_SGM_PITCH"};
/// Roll gain for manual inputs in attitude control mode min 0.0 default 0.5
inline constexpr Parameter<float> UUV_SGM_ROLL{"UUV_SGM_ROLL"};
/// Throttle gain for manual inputs in attitude control mode min 0.0 default 0.1
inline constexpr Parameter<float> UUV_SGM_THRTL{"UUV_SGM_THRTL"};
/// Yaw gain for manual inputs in attitude control mode min 0.0 default 0.5
inline constexpr Parameter<float> UUV_SGM_YAW{"UUV_SGM_YAW"};
/// Maximum time before resetting setpoint [s] default 2.0
inline constexpr Parameter<float> UUV_SP_MAX_AGE{"UUV_SP_MAX_AGE"};
/// Stabilization mode(1) or Position Control(0) default 1
inline constexpr Parameter<int32_t> UUV_STAB_MODE{"UUV_STAB_MODE"};
/// UUV stick input mode min 0 max 1 default 0
inline constexpr Parameter<int32_t> UUV_STICK_MODE{"UUV_STICK_MODE"};
/// UUV Thrust setpoint Saturation min 0.0 max 1.0 default 0.1
inline constexpr Parameter<float> UUV_THRUST_SAT{"UUV_THRUST_SAT"};
/// UUV Torque setpoint Saturation min 0.0 max 1.0 default 0.3
inline constexpr Parameter<float> UUV_TORQUE_SAT{"UUV_TORQUE_SAT"};
/// Yaw differential gain default 2.0
inline constexpr Parameter<float> UUV_YAW_D{"UUV_YAW_D"};
/// Yaw proportional gain default 4.0
inline constexpr Parameter<float> UUV_YAW_P{"UUV_YAW_P"};
/// uXRCE-DDS Agent IP address default 2130706433
inline constexpr Parameter<int32_t> UXRCE_DDS_AG_IP{"UXRCE_DDS_AG_IP"};
/// uXRCE-DDS domain ID default 0
inline constexpr Parameter<int32_t> UXRCE_DDS_DOM_ID{"UXRCE_DDS_DOM_ID"};
/// Enable serial flow control for UXRCE interface default 0
inline constexpr Parameter<int32_t> UXRCE_DDS_FLCTRL{"UXRCE_DDS_FLCTRL"};
/// uXRCE-DDS session key default 1
inline constexpr Parameter<int32_t> UXRCE_DDS_KEY{"UXRCE_DDS_KEY"};
/// Define an index-based message namespace min -1 max 9999 default -1
inline constexpr Parameter<int32_t> UXRCE_DDS_NS_IDX{"UXRCE_DDS_NS_IDX"};
/// uXRCE-DDS UDP port min 0 max 65535 default 8888
inline constexpr Parameter<int32_t> UXRCE_DDS_PRT{"UXRCE_DDS_PRT"};
/// uXRCE-DDS participant configuration min 0 max 2 default 0
inline constexpr Parameter<int32_t> UXRCE_DDS_PTCFG{"UXRCE_DDS_PTCFG"};
/// RX rate timeout configuration [s] default -1
inline constexpr Parameter<int32_t> UXRCE_DDS_RX_TO{"UXRCE_DDS_RX_TO"};
/// Enable uXRCE-DDS system clock synchronization default 0
inline constexpr Parameter<int32_t> UXRCE_DDS_SYNCC{"UXRCE_DDS_SYNCC"};
/// Enable uXRCE-DDS timestamp synchronization default 1
inline constexpr Parameter<int32_t> UXRCE_DDS_SYNCT{"UXRCE_DDS_SYNCT"};
/// TX rate timeout configuration [s] default 3
inline constexpr Parameter<int32_t> UXRCE_DDS_TX_TO{"UXRCE_DDS_TX_TO"};
/// UAV acceleration white-noise power spectral density min 0.0001 default 0.02
inline constexpr Parameter<float> VTE_ACC_D_UNC{"VTE_ACC_D_UNC"};
/// Target acceleration random-walk process noise min 0.01 default 0.1
inline constexpr Parameter<float> VTE_ACC_T_UNC{"VTE_ACC_T_UNC"};
/// Initial target absolute acceleration uncertainty [(m/s^2)^2] min 0.001 default 0.1
inline constexpr Parameter<float> VTE_ACC_UNC_IN{"VTE_ACC_UNC_IN"};
/// Integer bitmask controlling data fusion and aiding methods min 0 max 63 default 14
inline constexpr Parameter<int32_t> VTE_AID_MASK{"VTE_AID_MASK"};
/// Bias random-walk process noise min 0.0001 default 0.001
inline constexpr Parameter<float> VTE_BIAS_UNC{"VTE_BIAS_UNC"};
/// Initial GNSS/vision bias averaging threshold [m] min 0.0 default 0.3
inline constexpr Parameter<float> VTE_BIA_AVG_THR{"VTE_BIA_AVG_THR"};
/// Initial GNSS/vision bias averaging timeout [s] min 0.0 default 1.0
inline constexpr Parameter<float> VTE_BIA_AVG_TOUT{"VTE_BIA_AVG_TOUT"};
/// Initial GPS bias uncertainty [m^2] min 0.001 default 1.0
inline constexpr Parameter<float> VTE_BIA_UNC_IN{"VTE_BIA_UNC_IN"};
/// Vision target timeout [s] min 0.1 max 50 default 3.0
inline constexpr Parameter<float> VTE_BTOUT{"VTE_BTOUT"};
/// Vision Target Estimator module enable default 1
inline constexpr Parameter<int32_t> VTE_EN{"VTE_EN"};
/// Minimum standard deviation for vision yaw observations [rad] min 0.05 default 0.07
inline constexpr Parameter<float> VTE_EVA_NOISE{"VTE_EVA_NOISE"};
/// Minimum standard deviation for vision relative-position observations [m] min 0.01 default 0.1
inline constexpr Parameter<float> VTE_EVP_NOISE{"VTE_EVP_NOISE"};
/// Minimum standard deviation for GPS position observations [m] min 0.01 max 10.0 default 0.5
inline constexpr Parameter<float> VTE_GPS_P_NOISE{"VTE_GPS_P_NOISE"};
/// Minimum standard deviation for GPS velocity observations [m/s] min 0.01 max 5.0 default 0.3
inline constexpr Parameter<float> VTE_GPS_V_NOISE{"VTE_GPS_V_NOISE"};
/// Measurement recent timeout [s] min 0.1 max 10 default 1.0
inline constexpr Parameter<float> VTE_M_REC_TOUT{"VTE_M_REC_TOUT"};
/// Measurement updated timeout [s] min 0.01 max 5 default 0.1
inline constexpr Parameter<float> VTE_M_UPD_TOUT{"VTE_M_UPD_TOUT"};
/// Vision Target Estimator module enable position estimation default 1
inline constexpr Parameter<int32_t> VTE_POS_EN{"VTE_POS_EN"};
/// Normalized innovation squared threshold for the position estimator min 0.46 max 10.83 default 3.84
inline constexpr Parameter<float> VTE_POS_NIS_THRE{"VTE_POS_NIS_THRE"};
/// Initial target and drone relative position uncertainty [m^2] min 0.001 default 0.5
inline constexpr Parameter<float> VTE_POS_UNC_IN{"VTE_POS_UNC_IN"};
/// Integer bitmask controlling the tasks of the target estimator min 0 max 7 default 1
inline constexpr Parameter<int32_t> VTE_TASK_MASK{"VTE_TASK_MASK"};
/// Target validity timeout [s] min 0.1 max 50 default 2.0
inline constexpr Parameter<float> VTE_TGT_TOUT{"VTE_TGT_TOUT"};
/// Initial target and drone relative velocity uncertainty [(m/s)^2] min 0.001 default 0.5
inline constexpr Parameter<float> VTE_VEL_UNC_IN{"VTE_VEL_UNC_IN"};
/// Yaw acceleration white-noise power spectral density min 0.0 default 0.004
inline constexpr Parameter<float> VTE_YAW_ACC_UNC{"VTE_YAW_ACC_UNC"};
/// Vision Target Estimator module enable orientation estimation default 0
inline constexpr Parameter<int32_t> VTE_YAW_EN{"VTE_YAW_EN"};
/// Normalized innovation squared threshold for the orientation estimator min 0.46 max 10.83 default 3.84
inline constexpr Parameter<float> VTE_YAW_NIS_THRE{"VTE_YAW_NIS_THRE"};
/// Initial orientation uncertainty min 0.001 default 1.0
inline constexpr Parameter<float> VTE_YAW_UNC_IN{"VTE_YAW_UNC_IN"};
/// VTOL Takeoff relative loiter altitude [m] min 20 max 300 default 80
inline constexpr Parameter<float> VTO_LOITER_ALT{"VTO_LOITER_ALT"};
/// Transition blending airspeed [m/s] min 0.0 max 30.0 default 8.0
inline constexpr Parameter<float> VT_ARSP_BLEND{"VT_ARSP_BLEND"};
/// Transition airspeed [m/s] min 0.0 max 30.0 default 10.0
inline constexpr Parameter<float> VT_ARSP_TRANS{"VT_ARSP_TRANS"};
/// Duration motor tilt up in backtransition [s] min 0.1 max 10 default 1.0
inline constexpr Parameter<float> VT_BT_TILT_DUR{"VT_BT_TILT_DUR"};
/// Backtransition deceleration setpoint to tilt I gain [rad s/m] min 0 max 0.3 default 0.1
inline constexpr Parameter<float> VT_B_DEC_I{"VT_B_DEC_I"};
/// Approximate deceleration during back transition [m/s^2] min 0.5 max 10 default 2.0
inline constexpr Parameter<float> VT_B_DEC_MSS{"VT_B_DEC_MSS"};
/// Maximum duration of a back transition [s] min 0.1 max 20.0 default 10.0
inline constexpr Parameter<float> VT_B_TRANS_DUR{"VT_B_TRANS_DUR"};
/// Back transition MC motor ramp up time [s] min 0.0 max 20.0 default 3.0
inline constexpr Parameter<float> VT_B_TRANS_RAMP{"VT_B_TRANS_RAMP"};
/// Pusher failure detection throttle threshold min 0.0 max 0.9 default 0.4
inline constexpr Parameter<float> VT_EF_THROT{"VT_EF_THROT"};
/// Pusher failure detection time [s] min 0.0 max 20.0 default 5.0
inline constexpr Parameter<float> VT_EF_TIME{"VT_EF_TIME"};
/// Pusher failure detection forward velocity error [m/s] min 0.5 max 10.0 default 3.5
inline constexpr Parameter<float> VT_EF_VEL_ERR{"VT_EF_VEL_ERR"};
/// Lock control surfaces in hover default 1
inline constexpr Parameter<int32_t> VT_ELEV_MC_LOCK{"VT_ELEV_MC_LOCK"};
/// Use fixed-wing actuation in hover to accelerate forward default 0
inline constexpr Parameter<int32_t> VT_FWD_THRUST_EN{"VT_FWD_THRUST_EN"};
/// Fixed-wing actuation thrust scale in hover min 0.0 max 5.0 default 0.7
inline constexpr Parameter<float> VT_FWD_THRUST_SC{"VT_FWD_THRUST_SC"};
/// Differential thrust in forwards flight min 0 max 7 default 0
inline constexpr Parameter<int32_t> VT_FW_DIFTHR_EN{"VT_FW_DIFTHR_EN"};
/// Pitch differential thrust factor in forward flight min 0.0 max 2.0 default 1.0
inline constexpr Parameter<float> VT_FW_DIFTHR_S_P{"VT_FW_DIFTHR_S_P"};
/// Roll differential thrust factor in forward flight min 0.0 max 2.0 default 1.0
inline constexpr Parameter<float> VT_FW_DIFTHR_S_R{"VT_FW_DIFTHR_S_R"};
/// Yaw differential thrust factor in forward flight min 0.0 max 2.0 default 0.1
inline constexpr Parameter<float> VT_FW_DIFTHR_S_Y{"VT_FW_DIFTHR_S_Y"};
/// Quad-chute altitude [m] min 0.0 max 200.0 default 0.0
inline constexpr Parameter<float> VT_FW_MIN_ALT{"VT_FW_MIN_ALT"};
/// Quad-chute maximum height [m] min 0 default 0
inline constexpr Parameter<int32_t> VT_FW_QC_HMAX{"VT_FW_QC_HMAX"};
/// Quad-chute max pitch threshold [deg] min 0 max 180 default 0
inline constexpr Parameter<int32_t> VT_FW_QC_P{"VT_FW_QC_P"};
/// Quad-chute max roll threshold [deg] min 0 max 180 default 0
inline constexpr Parameter<int32_t> VT_FW_QC_R{"VT_FW_QC_R"};
/// Front transition tilt or pitch-down duration [s] min 0.1 max 20.0 default 5.0
inline constexpr Parameter<float> VT_F_TRANS_DUR{"VT_F_TRANS_DUR"};
/// Target throttle value for the transition to fixed-wing flight [norm] min 0.0 max 1.0 default 1.0
inline constexpr Parameter<float> VT_F_TRANS_THR{"VT_F_TRANS_THR"};
/// Airspeed-less front transition time (open loop) [s] min 1.0 max 30.0 default 6.0
inline constexpr Parameter<float> VT_F_TR_OL_TM{"VT_F_TR_OL_TM"};
/// Minimum pitch angle during hover landing [deg] min -10.0 max 45.0 default 0.0
inline constexpr Parameter<float> VT_LND_PITCH_MIN{"VT_LND_PITCH_MIN"};
/// Minimum pitch angle during hover [deg] min -10.0 max 45.0 default 0.0
inline constexpr Parameter<float> VT_PITCH_MIN{"VT_PITCH_MIN"};
/// Pusher throttle ramp up slew rate [1/s] min 0 default 0.33
inline constexpr Parameter<float> VT_PSHER_SLEW{"VT_PSHER_SLEW"};
/// Quad-chute uncommanded descent threshold [m] min 0.0 max 200.0 default 0.0
inline constexpr Parameter<float> VT_QC_ALT_LOSS{"VT_QC_ALT_LOSS"};
/// Quad-chute transition altitude loss threshold [m] min 0 max 50 default 20.0
inline constexpr Parameter<float> VT_QC_T_ALT_LOSS{"VT_QC_T_ALT_LOSS"};
/// Spoiler setting while landing (hover) [norm] min -1 max 1 default 0.0
inline constexpr Parameter<float> VT_SPOILER_MC_LD{"VT_SPOILER_MC_LD"};
/// Normalized tilt in FW min 0.0 max 1.0 default 1.0
inline constexpr Parameter<float> VT_TILT_FW{"VT_TILT_FW"};
/// Normalized tilt in Hover min 0.0 max 1.0 default 0.0
inline constexpr Parameter<float> VT_TILT_MC{"VT_TILT_MC"};
/// Normalized tilt in transition to FW min 0.0 max 1.0 default 0.4
inline constexpr Parameter<float> VT_TILT_TRANS{"VT_TILT_TRANS"};
/// Front transition minimum time [s] min 0.0 max 20.0 default 2.0
inline constexpr Parameter<float> VT_TRANS_MIN_TM{"VT_TRANS_MIN_TM"};
/// Duration of front transition phase 2 [s] min 0.1 max 5.0 default 0.5
inline constexpr Parameter<float> VT_TRANS_P2_DUR{"VT_TRANS_P2_DUR"};
/// Front transition timeout [s] min 0.1 max 30.0 default 15.0
inline constexpr Parameter<float> VT_TRANS_TIMEOUT{"VT_TRANS_TIMEOUT"};
/// VTOL Type (Tailsitter=0, Tiltrotor=1, Standard=2) min 0 max 2 default 0
inline constexpr Parameter<int32_t> VT_TYPE{"VT_TYPE"};
/// Vehicle base weight [kg] default -1.0
inline constexpr Parameter<float> WEIGHT_BASE{"WEIGHT_BASE"};
/// Mass of a full fuel load [kg] default -1.0
inline constexpr Parameter<float> WEIGHT_FUEL{"WEIGHT_FUEL"};
/// Vehicle gross weight [kg] default -1.0
inline constexpr Parameter<float> WEIGHT_GROSS{"WEIGHT_GROSS"};
/// Enable weathervane default 0
inline constexpr Parameter<int32_t> WV_EN{"WV_EN"};
/// Weather-vane roll angle to yawrate [Hz] min 0.0 max 3.0 default 1.0
inline constexpr Parameter<float> WV_GAIN{"WV_GAIN"};
/// Minimum roll angle for weathervane yaw-rate demand [deg] min 0 max 5 default 1.0
inline constexpr Parameter<float> WV_ROLL_MIN{"WV_ROLL_MIN"};
/// Maximum yawrate the weathervane controller is allowed to demand [deg/s] min 0 max 120 default 90.0
inline constexpr Parameter<float> WV_YRATE_MAX{"WV_YRATE_MAX"};

} // namespace param
} // namespace px4