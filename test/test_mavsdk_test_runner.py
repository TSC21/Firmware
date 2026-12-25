import os
from pathlib import Path
import sys
import tempfile
import unittest

from mavsdk_tests.integration_test_runner import process_helper


class Px4RunnerTest(unittest.TestCase):
    def setUp(self) -> None:
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.workspace = Path(folder.name)
        self.build_dir = self.workspace / "build"
        (self.build_dir / "bin").mkdir(parents=True)

    @unittest.skipIf(sys.platform == "win32", "bin/px4 is a build for Linux or macOS")
    def test_px4_starts_directly(self) -> None:
        # GIVEN a build for this system
        px4 = self.build_dir / "bin" / "px4"
        px4.touch()
        # WHEN px4 is about to start
        command = process_helper.px4_command(str(self.build_dir))
        # THEN it is the command
        self.assertEqual(command, [str(px4)])

    def test_px4_for_windows_starts_with_wine_elsewhere(self) -> None:
        # GIVEN a build for Windows
        px4 = self.build_dir / "bin" / "px4.exe"
        px4.touch()
        # WHEN px4 is about to start
        command = process_helper.px4_command(str(self.build_dir))
        # THEN Wine runs it, except on Windows
        self.assertEqual(command, ([] if sys.platform == "win32" else ["wine"]) + [str(px4)])

    def test_clearing_the_rootfs_does_not_follow_links(self) -> None:
        # GIVEN what a flight leaves behind: files, folders, and the link to the folder "etc" of the build
        etc = self.build_dir / "etc"
        rootfs = self.build_dir / "tmp_mavsdk_tests" / "rootfs"
        for file in (etc / "rcS", rootfs / "eeprom", rootfs / "fs" / "dataman", rootfs / "log" / "1.ulg"):
            file.parent.mkdir(parents=True, exist_ok=True)
            file.touch()
        if sys.platform == "win32":
            import _winapi
            _winapi.CreateJunction(str(etc), str(rootfs / "etc"))
        else:
            os.symlink(etc, rootfs / "etc")
        # WHEN the runner prepares the next flight
        process_helper.Px4Runner(str(self.workspace), "logs", "sihsim_quadx", "case", 1, "", False,
                                 "build", "tmp_mavsdk_tests")
        # THEN only the logs are left, and the build still has its startup script
        self.assertEqual([path.name for path in rootfs.iterdir()], ["log"])
        self.assertTrue((etc / "rcS").exists())


if __name__ == "__main__":
    unittest.main()
