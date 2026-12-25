#!/usr/bin/env python3
"""Tests of follow_windows_guide.py, with sh in place of PowerShell."""

import contextlib
import io
import os
import unittest
from typing import List

import follow_windows_guide as guide

# Answers like PX4 at its prompt
PROGRAM = """echo "Ready for takeoff!"; while read -r line; do
case $line in "commander takeoff") echo "Takeoff detected";; shutdown) exit 0;; crash) exit 9;; esac; done"""

START = f"""
<!-- run by compile_windows.yml until "Ready for takeoff!" -->

```powershell
{PROGRAM}
```
"""


def typed(command: str, until: str = "") -> str:
    condition = f' until "{until}"' if until else ""
    return f"<!-- run by compile_windows.yml{condition} -->\n\n   ```sh\n   {command}\n   ```\n"


class GuideTest(unittest.TestCase):

    def follow(self, page: str, timeout: float = 10) -> List[str]:
        """Follow a page and return what was printed."""
        output = io.StringIO()
        with contextlib.redirect_stdout(output):
            guide.follow(guide.blocks_of(page), ["sh", "-c"], "[ $? = 0 ] || exit 1", dict(os.environ), timeout)
        return output.getvalue().splitlines()

    def test_first_flight(self) -> None:
        # GIVEN: a page that installs, starts PX4, takes off and stops it, with text and other code between
        page = ('<!-- run by compile_windows.yml -->\n\n```powershell\ncd C:\\px4\necho installed\n```\n'
                'Then:\n```powershell\nfalse\n```\n'
                + START + typed("commander takeoff", "Takeoff detected") + typed("shutdown"))
        # WHEN: the script follows it
        printed = self.follow(page)
        # THEN: the marked commands run in this order, without the line that changes the folder
        self.assertEqual([line for line in printed if line in ("installed", "Ready for takeoff!", "Takeoff detected")],
                         ["installed", "Ready for takeoff!", "Takeoff detected"])
        self.assertIn("PS> echo installed", printed)

    def test_command_that_fails(self) -> None:
        # GIVEN: a page whose first command fails, before one that works
        page = "<!-- run by compile_windows.yml -->\n```powershell\nfalse\necho reached\n```\n" + START
        # WHEN, THEN: it stops at this step and says which one it is
        with self.assertRaisesRegex(RuntimeError, "^false; echo reached: exit code 1$"):
            self.follow(page)

    def test_program_that_ends_too_early(self) -> None:
        # GIVEN: PX4 ends when the reader enters a command
        page = START + typed("crash", "Takeoff detected")
        # WHEN, THEN: the error has the exit code and the text that did not come
        with self.assertRaisesRegex(RuntimeError, '^crash: .* exit code 9 before "Takeoff detected"$'):
            self.follow(page)

    def test_output_that_does_not_come(self) -> None:
        # GIVEN: a vehicle that never takes off
        page = START + typed("commander land", "Takeoff detected")
        # WHEN, THEN: the script gives up after the time limit
        with self.assertRaisesRegex(RuntimeError, 'no "Takeoff detected" within 1 s'):
            self.follow(page, timeout=1)

    def test_text_before_the_command_does_not_count(self) -> None:
        # GIVEN: the text that the last step waits for is only in the output from before
        page = START + typed("commander takeoff", "Ready for takeoff!")
        # WHEN, THEN: it is not taken for an answer to the command
        with self.assertRaisesRegex(RuntimeError, 'no "Ready for takeoff!"'):
            self.follow(page, timeout=1)

    def test_program_that_does_not_stop(self) -> None:
        # GIVEN: a page that forgets to say how to stop PX4, or whose command does not stop it
        # WHEN, THEN: both are errors
        with self.assertRaisesRegex(RuntimeError, "no step stops the program"):
            self.follow(START)
        with self.assertRaisesRegex(RuntimeError, "commander takeoff: still running after 1 s"):
            self.follow(START + typed("commander takeoff"), timeout=1)

    def test_pages_with_mistakes(self) -> None:
        # GIVEN: a page without a marker, one with a marker and no code, one that never starts PX4
        # WHEN, THEN: none of them passes for a page that works
        for page in ("```powershell\necho 1\n```\n",
                     START + "<!-- run by compile_windows.yml -->\n\nText\n",
                     "<!-- run by compile_windows.yml -->\n```powershell\necho 1\n```\n"):
            with self.subTest(page=page), self.assertRaises(ValueError):
                guide.blocks_of(page)


if __name__ == "__main__":
    unittest.main()
