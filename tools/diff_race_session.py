"""Live oracle-versus-shell race-session checkpoint comparison.

This is an evidence tool rather than part of the fast verification gate: it
launches the pinned oracle, drives it with posted input, reads oracle memory at
the session-screen checkpoints, then drives the reconstruction shell through
the equivalent path and compares the observable state transitions.
"""
import argparse
import importlib.util
import json
import struct
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from oracle_input import client_click, find_window, key_press, read_memory, user32

BOOT_EXE = ROOT / "build" / "gpm2-boot.exe"
ASSET_ROOT = ROOT / "GPM2"
TRACE = ROOT / "build" / "boot-input-trace.txt"


def load_shell_test_helpers():
    path = ROOT / "tests" / "test_boot_input_timer.py"
    spec = importlib.util.spec_from_file_location("boot_input_helpers", path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def u8(pid, address):
    return read_memory(pid, address, 1)[0]


def u16(pid, address):
    return struct.unpack("<H", read_memory(pid, address, 2))[0]


def u32(pid, address):
    return struct.unpack("<I", read_memory(pid, address, 4))[0]


def oracle_state(pid):
    return {
        "control_count": u32(pid, 0x71760C),
        "active_control": u32(pid, 0x717610),
        "mode_byte": u8(pid, 0x6E8EF0),
        "session_type": u8(pid, 0x66DC37),
        "input_blocker": u32(pid, 0x55DC0C),
        "word66e508": u16(pid, 0x66E508),
    }


def wait_oracle(pid, predicate, description, timeout=20):
    deadline = time.time() + timeout
    while time.time() < deadline:
        state = oracle_state(pid)
        if predicate(state):
            return state
        time.sleep(0.2)
    raise RuntimeError(f"timed out waiting for oracle {description}: {oracle_state(pid)!r}")


def launch_oracle(drive):
    result = subprocess.run(
        [sys.executable, "tools/run_gpm2_shimmed.py", "--drive", drive],
        cwd=ROOT, capture_output=True, text=True, timeout=30,
    )
    if result.returncode != 0:
        raise RuntimeError(result.stdout + result.stderr)
    pid_line = next(part for part in result.stdout.split() if part.startswith("pid="))
    return int(pid_line.split("=", 1)[1])


def drive_oracle_to_session(pid):
    hwnd = find_window(pid)
    if not hwnd:
        raise RuntimeError("oracle window not found")
    deadline = time.time() + 30
    while time.time() < deadline:
        state = oracle_state(pid)
        if state["control_count"] == 6 and state["mode_byte"] == 0xB:
            break
        client_click(hwnd, 320, 240, settle=0.5)
    else:
        raise RuntimeError(f"oracle did not reach career options: {oracle_state(pid)!r}")
    client_click(hwnd, 100, 120)  # Quick Start row in client coordinates.
    wait_oracle(pid, lambda s: s["mode_byte"] == 0xA, "difficulty panel")
    key_press(hwnd, 0x0D)
    wait_oracle(pid, lambda s: s["control_count"] == 7 and s["mode_byte"] == 0xB, "quick-start screen")
    key_press(hwnd, 0x0D, settle=1.0)
    wait_oracle(pid, lambda s: s["control_count"] == 23, "main interface")
    client_click(hwnd, 592, 296)
    wait_oracle(pid, lambda s: s["control_count"] == 8, "race announcement")
    key_press(hwnd, 0x0D)
    wait_oracle(pid, lambda s: s["control_count"] == 24 and s["session_type"] == 1, "transport options")
    key_press(hwnd, 0x0D, settle=1.0)
    wait_oracle(pid, lambda s: s["control_count"] == 2 and s["session_type"] == 1, "free-practice hub")
    key_press(hwnd, 0x0D, settle=0.8)
    return wait_oracle(
        pid,
        lambda s: s["control_count"] == 27 and s["session_type"] == 1 and s["word66e508"] == 0,
        "free-practice session screen",
    )


def drive_oracle_checkpoints(pid):
    hwnd = find_window(pid)
    initial = drive_oracle_to_session(pid)
    key_press(hwnd, 0x0D, settle=0.6)
    started = wait_oracle(pid, lambda s: s["word66e508"] == 0x300, "started session")
    client_click(hwnd, 595, 444, settle=0.6)
    paused = wait_oracle(pid, lambda s: s["word66e508"] == 0x200, "paused session")
    return {"initial": initial, "started": started, "paused": paused}


def drive_shell_checkpoints(helpers):
    if not BOOT_EXE.is_file():
        subprocess.run([sys.executable, "tools/build_boot.py"], cwd=ROOT, check=True)
    TRACE.unlink(missing_ok=True)
    process = subprocess.Popen(
        [str(BOOT_EXE), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
    )
    try:
        hwnd = helpers.wait_for_window(process)
        helpers.reach_main_interface_after_quick_start(process, hwnd)
        helpers.post_mouse(hwnd, helpers.WM_MOUSEMOVE, 595, 296)
        helpers.post_mouse(hwnd, helpers.WM_LBUTTONDOWN, 595, 296)
        helpers.post_mouse(hwnd, helpers.WM_LBUTTONUP, 595, 296)
        helpers.wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(3):
            helpers.press_enter(hwnd, 0.3)
        helpers.wait_for_trace(TRACE, "weekend_hub_ready type=1", process)
        helpers.press_enter(hwnd, 0.2)
        lines = helpers.wait_for_trace(TRACE, "race_session_population controls=27", process)
        population = next(i for i, line in enumerate(lines) if "race_session_population controls=27" in line)
        initial_waits = not any("race_tick_register" in line for line in lines[population:])
        helpers.press_enter(hwnd, 0.2)
        helpers.wait_for_trace(TRACE, "race_session_ready ticks=active", process)
        helpers.press_enter(hwnd, 0.2)
        lines = helpers.wait_for_trace(
            TRACE, "race_session_action FUN_00483730 case=0x1d pause_sim genuine=1", process
        )
        text = "\n".join(lines)
        return {
            "initial_control_count": 27 if "race_session_population controls=27" in text else None,
            "initial_waits_for_start_control": initial_waits,
            "start_case_observed": "case=0x1d start_sim" in text,
            "pause_case_observed": "case=0x1d pause_sim" in text,
            "pause_clears_0x100": "clear_modebit=0x100" in text,
        }
    finally:
        if process.poll() is None:
            try:
                user32.PostMessageW(hwnd, 0x0010, 0, 0)  # WM_CLOSE
                process.wait(timeout=3)
            except Exception:
                process.kill()
        if process.poll() is None:
            process.kill()
        process.wait()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--drive", default="U")
    parser.add_argument("--oracle-pid", type=int, help="use an already running oracle instead of launching one")
    parser.add_argument("--skip-oracle-drive", action="store_true", help="only collect shell evidence")
    args = parser.parse_args()
    helpers = load_shell_test_helpers()
    report = {}
    oracle_pid = None
    oracle_launched = False
    try:
        if not args.skip_oracle_drive:
            oracle_pid = args.oracle_pid or launch_oracle(args.drive)
            oracle_launched = args.oracle_pid is None
            report["oracle"] = drive_oracle_checkpoints(oracle_pid)
        report["shell"] = drive_shell_checkpoints(helpers)
    finally:
        if oracle_launched and oracle_pid is not None:
            hwnd = find_window(oracle_pid)
            if hwnd:
                user32.PostMessageW(hwnd, 0x0010, 0, 0)
                time.sleep(1)
            subprocess.run(["taskkill", "/PID", str(oracle_pid), "/F"], capture_output=True)
            subprocess.run(
                [sys.executable, "tools/run_gpm2_shimmed.py", "--drive", args.drive, "--cleanup"],
                cwd=ROOT, capture_output=True,
            )
    if "oracle" in report:
        oracle = report["oracle"]
        shell = report["shell"]
        report["comparison"] = {
            "initial_control_count_match": oracle["initial"]["control_count"] == shell["initial_control_count"],
            "initial_waits_match": oracle["initial"]["word66e508"] == 0 and shell["initial_waits_for_start_control"],
            "start_transition_match": oracle["started"]["word66e508"] == 0x300 and shell["start_case_observed"],
            "pause_transition_match": oracle["paused"]["word66e508"] == 0x200 and shell["pause_case_observed"] and shell["pause_clears_0x100"],
        }
        report["match"] = all(report["comparison"].values())
    print(json.dumps(report, indent=2, sort_keys=True))
    return 0 if report.get("match", True) else 1


if __name__ == "__main__":
    raise SystemExit(main())
