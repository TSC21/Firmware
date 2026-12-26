#!/usr/bin/env python3
"""A simulator that starts px4 itself: px4's standard input is the connection, and only the simulator moves the time.

Usage: python3 test_simulator_owns_px4.py BUILD_DIRECTORY
"""

import os
import socket
import subprocess
import sys
import tempfile
import unittest

from pymavlink.dialects.v20 import common as mavlink  # type: ignore[import-not-found]

IMU, GYRO = 0x3f, 0x38  # HIL_SENSOR_UPDATED_FLAGS


class Px4:
    """A px4 that belongs to this program."""

    def __init__(self, build: str, folder: str) -> None:
        self.link, theirs = socket.socketpair()
        self.link.settimeout(60)
        environment = dict(os.environ, PX4_SIM_MODEL="none_iris", PX4_SIM_FD="0")
        self.process = subprocess.Popen([f"{build}/bin/px4", "-d", "-w", folder, f"{build}/etc"], stdin=theirs,
                                        env=environment, stdout=subprocess.DEVNULL)
        theirs.close()
        self.mavlink = mavlink.MAVLink(None)
        self.time_us = 0
        self.receive("HEARTBEAT")  # px4 has booted, and simulated time is still 0

    def receive(self, name: str) -> mavlink.MAVLink_message:
        while True:
            data = self.link.recv(4096)
            if not data:
                raise EOFError("px4 has ended")
            for message in self.mavlink.parse_buffer(data) or []:
                if message.get_type() == name:
                    return message

    def step(self, updated: int = IMU) -> int:
        """Move the time by 4 ms. Returns the time that px4 answers with."""
        self.time_us += 4000
        self.link.sendall(mavlink.MAVLink_hil_sensor_message(
            self.time_us, 0, 0, -9.81, 0, 0, 0, 0.2, 0, 0.4, 955, 0, 488, 20, updated).pack(self.mavlink))
        return self.receive("HIL_ACTUATOR_CONTROLS").time_usec


class SimulatorOwnsPx4(unittest.TestCase):
    def test_every_step_has_one_answer_and_px4_ends_with_its_simulator(self) -> None:
        with tempfile.TemporaryDirectory() as folder:
            for _ in range(2):  # a simulator can start px4 again
                # GIVEN: a px4 that this program has started
                px4 = Px4(sys.argv[1], folder)

                # WHEN: time moves, also without new samples of the gyro
                # THEN: px4 answers each step, with the time of this step
                for step in range(1000):
                    self.assertEqual(px4.step(IMU if step < 900 else IMU & ~GYRO), px4.time_us)

                # WHEN: the simulator goes away
                px4.link.close()

                # THEN: px4 ends
                self.assertEqual(px4.process.wait(timeout=10), 0)


if __name__ == "__main__":
    unittest.main(argv=sys.argv[:1])
