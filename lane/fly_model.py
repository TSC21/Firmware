#!/usr/bin/env python3
"""fly.py BUILD_DIR WORK_DIR: the flight of fly.cpp with the vehicle model in Python"""
import math, random, sys, time

G, MASS, DT = 9.80665, 1.5, 0.004
X, Y, SPIN, INERTIA = (0.1515, -0.1515, 0.1515, -0.1515), (0.245, -0.1875, -0.245, 0.1875), (0.05, 0.05, -0.05, -0.05), (0.029, 0.029, 0.055)
LAT, LON, ALT, FIELD = 47.397742, 8.545594, 488.0, (0.21523, 0.00771, 0.42741)
noise = lambda size: size * (random.random() - 0.5)


class Quadrotor:  # body axes: forward, right, down. World: north, east, down
    def __init__(self):
        self.p, self.v, self.q, self.w, self.thrust, self.output = [0.] * 3, [0.] * 3, [1., 0., 0., 0.], [0.] * 3, [0.] * 4, (0.,) * 16

    def step(self):
        for i in range(4):
            self.thrust[i] += (self.output[i] * MASS * G / 2 - self.thrust[i]) * 0.1
        force = sum(self.thrust)
        torque = (-sum(y * t for y, t in zip(Y, self.thrust)), sum(x * t for x, t in zip(X, self.thrust)), sum(s * t for s, t in zip(SPIN, self.thrust)))
        a, b, c, d = self.q
        R = ((a*a+b*b-c*c-d*d, 2*(b*c-a*d), 2*(a*c+b*d)), (2*(b*c+a*d), a*a-b*b+c*c-d*d, 2*(c*d-a*b)), (2*(b*d-a*c), 2*(a*b+c*d), a*a-b*b-c*c+d*d))
        ground = self.p[2] >= 0 and force < MASS * G
        acc = [0. if ground else -R[i][2] * force / MASS - 0.2 * self.v[i] + (G if i == 2 else 0.) for i in range(3)]
        self.v = [0. if ground else v + x * DT for v, x in zip(self.v, acc)]
        self.p = [p + v * DT for p, v in zip(self.p, self.v)]
        self.w = [0. if ground else w + (t / i - 0.5 * w) * DT for w, t, i in zip(self.w, torque, INERTIA)]
        w = self.w
        q = [a + .5*DT*(-b*w[0]-c*w[1]-d*w[2]), b + .5*DT*(a*w[0]+c*w[2]-d*w[1]), c + .5*DT*(a*w[1]-b*w[2]+d*w[0]), d + .5*DT*(a*w[2]+b*w[1]-c*w[0])]
        n = math.sqrt(sum(x * x for x in q))
        self.q = [x / n for x in q]
        body = lambda u: [sum(R[k][i] * u[k] for k in range(3)) for i in range(3)]
        return body((acc[0], acc[1], acc[2] - G)), body(FIELD)



def publish(px4, model, step):
    f, m = model.step()
    now = (step + 1) * 4000
    px4.publish('sensor_accel', timestamp_sample=now, device_id=1310988, x=f[0] + noise(.1), y=f[1] + noise(.1), z=f[2] + noise(.1), temperature=20., samples=1)
    px4.publish('sensor_gyro', timestamp_sample=now, device_id=1310988, x=model.w[0] + noise(.01), y=model.w[1] + noise(.01), z=model.w[2] + noise(.01), temperature=20., samples=1)
    if step % 5 == 0:
        px4.publish('sensor_mag', timestamp_sample=now, device_id=197388, x=m[0] + noise(.002), y=m[1] + noise(.002), z=m[2] + noise(.002), temperature=20.)
        px4.publish('sensor_baro', timestamp_sample=now, device_id=6620172, pressure=101325 * (1 - 0.0065 * (ALT - model.p[2]) / 288.15) ** 5.2561 + noise(2.), temperature=20.)
    if step % 25 == 0:
        px4.publish('sensor_gnss', device_id=11468804, latitude=LAT + model.p[0] / 111320, longitude=LON + model.p[1] / (111320 * math.cos(math.radians(LAT))),
                    altitude_msl=ALT - model.p[2], altitude_ellipsoid=ALT - model.p[2], vel_north=model.v[0], vel_east=model.v[1], vel_down=model.v[2], vel_ned_valid=True,
                    ground_speed=math.hypot(*model.v[:2]), speed_accuracy=.25, course_accuracy=.5, fix_type=3, satellites_used=12, eph=.3, epv=.4)
