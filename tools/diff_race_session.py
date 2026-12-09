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
        "dword66d3b8": u32(pid, 0x66D3B8),
        "dword638cf4": u32(pid, 0x638CF4),
        "draw_callback": u32(pid, 0x695F00),
        "action_callback": u32(pid, 0x695F04),
        "control1_type": u32(pid, 0x692FB0),
        "control1_left": u32(pid, 0x692FB4),
        "control1_top": u32(pid, 0x692FB8),
        "control1_right": u32(pid, 0x692FBC),
        "control1_bottom": u32(pid, 0x692FC0),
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


def drive_oracle_checkpoints(pid, helpers):
    hwnd = find_window(pid)
    initial = drive_oracle_to_session(pid)
    key_press(hwnd, 0x0D, settle=0.6)
    started = wait_oracle(pid, lambda s: s["word66e508"] == 0x300, "started session")
    client_click(hwnd, 595, 444, settle=0.6)
    paused = wait_oracle(pid, lambda s: s["word66e508"] == 0x200, "paused session")
    key_press(hwnd, 0x0D, settle=0.6)
    resumed = wait_oracle(pid, lambda s: s["word66e508"] == 0x300, "resumed session")
    key_press(hwnd, 0x1B, settle=0.7)
    dialog = helpers.find_dialog_by_pid(pid, "End Session")
    if not dialog:
        raise RuntimeError("oracle End Session dialog did not appear")
    dialog_active = oracle_state(pid)
    helpers.click_dialog_button(dialog, helpers.IDOK)
    practice_end = wait_oracle(
        pid,
        lambda s: s["control_count"] == 2 and s["session_type"] == 2 and s["word66e508"] == 0,
        "type-two hub after End Session",
    )
    key_press(hwnd, 0x0D, settle=0.8)
    qualifying_one_enter = wait_oracle(
        pid,
        lambda s: s["control_count"] == 27 and s["session_type"] == 2,
        "qualifying session after one hub Enter",
    )
    client_click(hwnd, 595, 444, settle=0.6)
    qualifying_paused = wait_oracle(pid, lambda s: s["word66e508"] == 0x200, "paused qualifying session")
    key_press(hwnd, 0x0D, settle=0.6)
    qualifying_resumed = wait_oracle(pid, lambda s: s["word66e508"] == 0x300, "resumed qualifying session")
    key_press(hwnd, 0x1B, settle=0.7)
    qualifying_dialog = helpers.find_dialog_by_pid(pid, "End Session")
    if not qualifying_dialog:
        raise RuntimeError("oracle qualifying End Session dialog did not appear")
    helpers.click_dialog_button(qualifying_dialog, helpers.IDOK)
    qualifying_results = wait_oracle(
        pid,
        lambda s: s["control_count"] == 2 and s["session_type"] == 2,
        "qualifying results after End Session",
    )
    return {
        "initial": initial,
        "started": started,
        "paused": paused,
        "resumed": resumed,
        "dialog_active": dialog_active,
        "practice_end": practice_end,
        "qualifying_one_enter": qualifying_one_enter,
        "qualifying_paused": qualifying_paused,
        "qualifying_resumed": qualifying_resumed,
        "qualifying_results": qualifying_results,
    }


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
        initial_entry_state = "session_start_preprocess_tail byte66d1a8=0 dword66d3b8=1 controlled=1" in chr(10).join(lines)
        helpers.press_enter(hwnd, 0.2)
        helpers.wait_for_trace(TRACE, "race_session_ready ticks=active", process)
        helpers.press_enter(hwnd, 0.2)
        lines = helpers.wait_for_trace(
            TRACE, "race_session_action FUN_00483730 case=0x1d pause_sim genuine=1", process
        )
        pause_count = len(lines)
        helpers.press_enter(hwnd, 0.2)
        lines = helpers.wait_for_trace_count(
            TRACE, "race_session_action FUN_00483730 case=0x1d start_sim genuine=1", 2, process
        )
        resumed = "race_tick_register divisor=5" in chr(10).join(lines[pause_count:])
        helpers.press_key_escape(hwnd)
        dialog = helpers.wait_for_dialog(process, "End Session")
        helpers.click_dialog_button(dialog, helpers.IDOK)
        lines = helpers.wait_for_trace(TRACE, "weekend_hub_ready type=2", process)
        end_confirmed = "end_session_confirm result=1" in chr(10).join(lines)
        type2_marker = len(lines)
        helpers.press_enter(hwnd, 0.2)
        time.sleep(0.7)
        lines = helpers.trace_lines(TRACE)
        helpers.press_enter(hwnd, 0.2)
        time.sleep(0.5)
        lines = helpers.trace_lines(TRACE)
        qualifying_pause_tail = chr(10).join(lines[type2_marker:])
        helpers.press_enter(hwnd, 0.2)
        time.sleep(0.5)
        lines = helpers.trace_lines(TRACE)
        qualifying_resume_tail = chr(10).join(lines[type2_marker:])
        helpers.press_key_escape(hwnd)
        dialog = helpers.wait_for_dialog(process, "End Session")
        helpers.click_dialog_button(dialog, helpers.IDOK)
        lines = helpers.wait_for_trace(TRACE, "qualifying_end_results_ready type=2", process)
        qualifying_end_text = chr(10).join(lines)
        helpers.press_enter(hwnd, 0.2)
        lines = helpers.wait_for_trace(TRACE, "weekend_hub_ready type=3", process)
        type3_marker = len(lines)
        type3_end_text = chr(10).join(lines)
        helpers.press_enter(hwnd, 0.2)
        time.sleep(0.7)
        lines = helpers.trace_lines(TRACE)
        type3_tail = chr(10).join(lines[type3_marker:])
        type2_tail = qualifying_resume_tail
        text = chr(10).join(lines)
        return {
            "initial_control_count": 27 if "race_session_population controls=27" in text else None,
            "initial_waits_for_start_control": initial_waits,
            "initial_entry_state_observed": initial_entry_state,
            "start_case_observed": "case=0x1d start_sim" in text,
            "pause_case_observed": "case=0x1d pause_sim" in text,
            "pause_clears_0x100": "clear_modebit=0x100" in text,
            "resume_case_observed": resumed,
            "end_dialog_confirm_observed": end_confirmed,
            "type2_hub_observed": "weekend_hub_ready type=2" in text,
            "type2_one_enter_population": "race_session_population controls=27" in type2_tail,
            "type2_one_enter_started": "race_session_ready ticks=active" in type2_tail,
            "qualifying_pause_case_observed": "case=0x1d pause_sim" in qualifying_pause_tail,
            "qualifying_resume_case_observed": "case=0x1d start_sim" in qualifying_resume_tail,
            "type3_end_dialog_confirm_observed": "end_session_confirm result=1" in type3_end_text,
            "qualifying_end_results_observed": "qualifying_end_results_ready type=2" in qualifying_end_text,
            "qualifying_results_continue_observed": "qualifying_skip_results_action FUN_004aa050 type=2" in type3_end_text,
            "type3_hub_observed": "weekend_hub_ready type=3" in type3_end_text,
            "type3_one_enter_population": "race_session_population controls=27" in type3_tail,
            "type3_one_enter_started": "race_session_ready ticks=active" in type3_tail,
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
            report["oracle"] = drive_oracle_checkpoints(oracle_pid, helpers)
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
            "initial_waits_match": (
                oracle["initial"]["word66e508"] == 0
                and oracle["initial"]["dword66d3b8"] == 1
                and oracle["initial"]["dword638cf4"] == 0
                and shell["initial_waits_for_start_control"]
                and shell["initial_entry_state_observed"]
            ),
            "start_transition_match": (
                oracle["started"]["word66e508"] == 0x300
                and oracle["started"]["dword66d3b8"] == 0
                and oracle["started"]["dword638cf4"] == 1
                and shell["start_case_observed"]
            ),
            "pause_transition_match": (
                oracle["paused"]["word66e508"] == 0x200
                and oracle["paused"]["dword66d3b8"] == 1
                and oracle["paused"]["dword638cf4"] == 0
                and shell["pause_case_observed"]
                and shell["pause_clears_0x100"]
            ),
            "resume_transition_match": (
                oracle["resumed"]["word66e508"] == 0x300
                and oracle["resumed"]["dword66d3b8"] == 0
                and oracle["resumed"]["dword638cf4"] == 1
                and shell["resume_case_observed"]
            ),
            "end_session_match": (
                oracle["practice_end"]["control_count"] == 2
                and oracle["practice_end"]["session_type"] == 2
                and oracle["practice_end"]["word66e508"] == 0
                and oracle["practice_end"]["dword66d3b8"] == 0
                and oracle["practice_end"]["dword638cf4"] == 1
                and shell["end_dialog_confirm_observed"]
                and shell["type2_hub_observed"]
            ),
            "qualifying_pause_transition_match": (
                oracle["qualifying_paused"]["word66e508"] == 0x200
                and oracle["qualifying_paused"]["dword66d3b8"] == 1
                and oracle["qualifying_paused"]["dword638cf4"] == 0
                and shell["qualifying_pause_case_observed"]
            ),
            "qualifying_resume_transition_match": (
                oracle["qualifying_resumed"]["word66e508"] == 0x300
                and oracle["qualifying_resumed"]["dword66d3b8"] == 0
                and oracle["qualifying_resumed"]["dword638cf4"] == 1
                and shell["qualifying_resume_case_observed"]
            ),
            "qualifying_results_match": (
                oracle["qualifying_results"]["control_count"] == 2
                and oracle["qualifying_results"]["session_type"] == 2
                and shell["type3_end_dialog_confirm_observed"]
                and shell["qualifying_end_results_observed"]
            ),
            "qualifying_population_match": oracle["qualifying_one_enter"]["control_count"] == shell["initial_control_count"] and shell["type2_one_enter_population"],
            "qualifying_one_enter_start_match": (
                (oracle["qualifying_one_enter"]["word66e508"] == 0x300) == shell["type2_one_enter_started"]
                and oracle["qualifying_one_enter"]["dword66d3b8"] == 0
                and oracle["qualifying_one_enter"]["dword638cf4"] == 1
            ),
        }
        report["match"] = all(report["comparison"].values())
    print(json.dumps(report, indent=2, sort_keys=True))
    return 0 if report.get("match", True) else 1


if __name__ == "__main__":
    raise SystemExit(main())
