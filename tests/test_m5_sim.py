import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT / "tools") not in sys.path:
    sys.path.insert(0, str(ROOT / "tools"))
from msvc_env import win32_command, win32_env  # noqa: E402


class M5SimTests(unittest.TestCase):
    def test_m5_sim_native_suite(self):
        build = subprocess.run(
            [sys.executable, "tools/build_m5_sim.py"],
            cwd=ROOT, capture_output=True, text=True,
        )
        self.assertEqual(build.returncode, 0, build.stdout + build.stderr)
        result = subprocess.run(
            win32_command(ROOT / "build" / "m5-sim-test.exe"),
            cwd=ROOT, capture_output=True, text=True, env=win32_env(),
        )
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertEqual(result.stdout.strip(), "ok")


if __name__ == "__main__":
    unittest.main()
