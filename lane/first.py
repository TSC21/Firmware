"""first.py beside|inside BUILD FOLDER STEPS: one start and as many steps, the last tenth without samples of an IMU"""
import sys, time
from inside import Inside
from px4_sitl import Px4
where, build, folder, steps = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4])
IMU = ['sensor_accel', 'sensor_gyro']; t = time.monotonic(); p = Inside(f'{build}/bin/libpx4.so', folder) if where == 'inside' else Px4(build, folder)
a = time.monotonic(); p.open(read=['actuator_outputs_sim', 'vehicle_status'], write_instance=IMU); b = time.monotonic(); answers = 0
for n in range(1, steps + 1):
    if n <= steps * 9 // 10:
        for topic in IMU: p.publish(topic, device_id=1310988, x=.01 * (n % 7), z=-9.81 if topic == 'sensor_accel' else 0., temperature=20.)
    p.step(n * 4000); answers += p.now == n * 4000
print(f'RESULT {where}: waits for the first turn after {(a - t) * 1000:.0f} ms, booted after {(b - t) * 1000:.0f} ms, {answers} of {steps} steps answered, {(time.monotonic() - b) / steps * 1e6:.0f} us a step', file=sys.stderr, flush=True)
sys.exit(0 if answers == steps else 1)
