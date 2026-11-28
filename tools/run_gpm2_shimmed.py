"""Launch the pinned GPM2 executable with the local WinG32 shim.

The original executable is not modified. A runtime copy is patched so its
built-in default CD drive becomes the temporary subst drive selected here.
"""
import argparse
import ctypes
import hashlib
import os
import subprocess
import time
from ctypes import wintypes
from pathlib import Path

PINNED_SHA256 = "266f214714b6a2d3396f969f0e142dc267b63d80beb255b9998f66ffcd253546"
DEFAULT_CD_FILE_OFFSET = 0x13D4F0
EXPECTED_DEFAULT = b"d:\\"

ROOT = Path(__file__).resolve().parents[1]
ORIGINAL_EXE = ROOT / "GPM2" / "GPM2.EXE"
PATCHED_EXE = ROOT / "runtime" / "patched" / "GPM2.EXE"
PID_FILE = ROOT / "runtime" / "patched" / "gpm2.pid"


def subst_exe():
    return str(Path(os.environ.get("SystemRoot", r"C:\Windows")) / "System32" / "subst.exe")


def drive_path(drive):
    return Path(drive.upper()[0] + ":/")


def create_patched_copy(drive):
    data = bytearray(ORIGINAL_EXE.read_bytes())
    digest = hashlib.sha256(data).hexdigest()
    if digest != PINNED_SHA256:
        raise SystemExit(f"unexpected GPM2.EXE sha256 {digest}")
    if data[DEFAULT_CD_FILE_OFFSET:DEFAULT_CD_FILE_OFFSET + 3] != EXPECTED_DEFAULT:
        raise SystemExit("pinned executable does not contain the expected CD default bytes")
    data[DEFAULT_CD_FILE_OFFSET] = ord(drive.lower()[0])
    PATCHED_EXE.parent.mkdir(parents=True, exist_ok=True)
    PATCHED_EXE.write_bytes(data)
    return PATCHED_EXE


def map_drive(drive):
    letter = drive.upper()[0]
    root = str(ROOT)
    result = subprocess.run([subst_exe(), letter + ":", root], capture_output=True, text=True)
    if result.returncode != 0:
        raise SystemExit(f"subst failed: {result.stderr or result.stdout}")


def unmap_drive(drive):
    letter = drive.upper()[0]
    result = subprocess.run([subst_exe(), letter + ":", "/d"], capture_output=True, text=True)
    if result.returncode != 0:
        raise SystemExit(f"subst cleanup failed: {result.stderr or result.stdout}")


def window_titles(pid):
    user32 = ctypes.windll.user32
    titles = []

    @ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    def callback(hwnd, _lparam):
        window_pid = wintypes.DWORD()
        user32.GetWindowThreadProcessId(hwnd, ctypes.byref(window_pid))
        if window_pid.value == pid and user32.IsWindowVisible(hwnd):
            length = user32.GetWindowTextLengthW(hwnd)
            buffer = ctypes.create_unicode_buffer(length + 1)
            user32.GetWindowTextW(hwnd, buffer, length + 1)
            titles.append(buffer.value)
        return True

    user32.EnumWindows(callback, 0)
    return titles


def launch(drive):
    letter = drive.upper()[0]
    if drive_path(letter).exists():
        raise SystemExit(f"{letter}: already exists; choose another drive or run --cleanup first")
    patched = create_patched_copy(letter)
    map_drive(letter)
    env = os.environ.copy()
    env["PATH"] = str(ROOT / "runtime" / "shim") + os.pathsep + str(ROOT / "GPM2" / "SYSTEM") + os.pathsep + env.get("PATH", "")
    env["__COMPAT_LAYER"] = "256Color"
    process = subprocess.Popen([str(patched)], cwd=ROOT / "GPM2", env=env)
    PID_FILE.write_text(str(process.pid), encoding="ascii")
    deadline = time.time() + 10
    titles = []
    while time.time() < deadline:
        if process.poll() is not None:
            raise SystemExit(f"game exited early with code {process.returncode}")
        titles = window_titles(process.pid)
        if "Grand Prix Manager 2" in titles:
            print(f"running pid={process.pid} title='Grand Prix Manager 2' drive={letter}:")
            print(f"capture: python tools/capture_window.py {process.pid} analysis/reports/runtime-window.png --title 'Grand Prix Manager 2'")
            return
        time.sleep(0.25)
    raise SystemExit(f"game started as pid {process.pid}, but the main menu window did not appear; titles={titles!r}")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--drive", default="T", help="unused drive letter for the temporary subst mapping")
    parser.add_argument("--cleanup", action="store_true", help="remove the subst mapping; does not stop a running game")
    args = parser.parse_args()
    if args.cleanup:
        unmap_drive(args.drive)
        print(f"removed {args.drive.upper()[0]}: mapping")
    else:
        launch(args.drive)


if __name__ == "__main__":
    main()
