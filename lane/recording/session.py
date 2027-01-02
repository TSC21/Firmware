"""The same keystrokes, timing and PX4 log gates used in the original iOS recording."""
import os
import time


class Keys:
    def type(self, text, wait=0.):
        """A line, as fast as somebody types who knows it"""
        now = time.time()
        for character in text:
            os.write(self.terminal, character.encode())
            now += self.random.uniform(0.018, 0.048)
            time.sleep(max(now - time.time(), 0))  # a Mac sleeps longer than it should, and then the next ones come at once
        time.sleep(0.2)
        os.write(self.terminal, b'\r')
        time.sleep(wait)

    def wait_until_connected(self, seconds=30):
        end = time.time() + seconds
        while not os.path.exists(self.connected):
            if time.time() > end: raise TimeoutError('MAVSDK has not found PX4')
            time.sleep(0.02)


def fly(shell, wait_for):
    """wait_for(text): until the app shows it. The points are 6 m north and 1 m east of the start, then the start"""
    shell.type('python3 -i connect.py')
    shell.wait_until_connected()
    time.sleep(0.6)
    shell.type('action.arm()', 0.7)
    shell.type('action.takeoff()')
    wait_for(r'Takeoff[\s\S]*s: Hold')  # an armed vehicle on the ground is in Hold too
    shell.type('action.goto_location(47.39780, 8.54561, 490, 10)', 2.4)
    shell.type('action.goto_location(47.397742, 8.545594, 490, 0)', 4.2)
    shell.type('action.land()')
    wait_for('Landed')
