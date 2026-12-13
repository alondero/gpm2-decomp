"""Boot smoke test: the reconstructed shell must create its window, run the
non-blocking message loop, and exit through the WM_CLOSE path."""
import ctypes
import os
from ctypes import wintypes
import subprocess
import sys
import time
from pathlib import Path

import pytest

if os.name != "nt":
    pytest.skip("boot window integration requires a Windows Python runtime", allow_module_level=True)

ROOT = Path(__file__).resolve().parents[1]
BOOT_EXE = ROOT / "build" / "gpm2-boot.exe"

user32 = ctypes.windll.user32
user32.GetWindowThreadProcessId.argtypes = [wintypes.HWND, ctypes.POINTER(wintypes.DWORD)]
user32.GetWindowThreadProcessId.restype = wintypes.DWORD
user32.IsWindowVisible.argtypes = [wintypes.HWND]
user32.IsWindowVisible.restype = wintypes.BOOL

WNDENUMPROC = ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)

WM_CLOSE = 0x0010


def find_window_by_pid(pid):
    found = []

    @WNDENUMPROC
    def callback(hwnd, lparam):
        window_pid = wintypes.DWORD()
        user32.GetWindowThreadProcessId(hwnd, ctypes.byref(window_pid))
        if window_pid.value != pid:
            return True
        class_bytes = ctypes.create_string_buffer(64)
        user32.GetClassNameA(hwnd, class_bytes, 64)
        if class_bytes.value == b"Grand Prix Manager 2":
            found.append(hwnd)
        return True

    user32.EnumWindows(callback, 0)
    return found[0] if found else 0


@pytest.fixture()
def boot_exe():
    if not BOOT_EXE.is_file():
        build = subprocess.run(
            [sys.executable, "tools/build_boot.py"], cwd=ROOT, capture_output=True, text=True
        )
        assert build.returncode == 0, build.stdout + build.stderr
    return BOOT_EXE


def test_boot_window_created_message_loop_runs_and_close_exits(boot_exe):
    process = subprocess.Popen([str(boot_exe)], cwd=ROOT)
    try:
        hwnd = 0
        deadline = time.time() + 10
        while time.time() < deadline:
            hwnd = find_window_by_pid(process.pid)
            if hwnd:
                break
            if process.poll() is not None:
                pytest.fail("boot process exited before creating a window")
            time.sleep(0.1)
        assert hwnd, "no visible window owned by the boot process"

        # The message loop must be pumping: WM_CLOSE posted to the window
        # thread has to be observed and end the process.
        user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
        deadline = time.time() + 10
        while time.time() < deadline:
            if process.poll() is not None:
                break
            time.sleep(0.1)
        assert process.poll() is not None, "boot process did not exit after WM_CLOSE"
    finally:
        if process.poll() is None:
            process.kill()
            process.wait()


def test_boot_process_survives_without_messages_for_one_second(boot_exe):
    """The idle branch must wait rather than spin-exit: with no input the
    process should stay alive inside the message loop."""
    process = subprocess.Popen([str(boot_exe)], cwd=ROOT)
    try:
        deadline = time.time() + 10
        while time.time() < deadline and not find_window_by_pid(process.pid):
            if process.poll() is not None:
                pytest.fail("boot process exited before creating a window")
            time.sleep(0.1)
        time.sleep(1.0)
        assert process.poll() is None, "boot process exited without being asked"
    finally:
        if process.poll() is None:
            process.kill()
            process.wait()
