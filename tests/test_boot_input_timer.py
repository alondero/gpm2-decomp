"""Executable boot-integration tests for the recovered mode-11 input,
timer ownership, modal FLI filtering and primary control path."""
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
ASSET_ROOT = ROOT / "GPM2"
SCRATCH = ROOT / "build"
if os.environ.get("GPM2_TEST_SHARD"):
    SCRATCH = SCRATCH / ("boot-shard-" + os.environ["GPM2_TEST_SHARD"].replace("/", "-of-"))
    SCRATCH.mkdir(parents=True, exist_ok=True)
TRACE = SCRATCH / "boot-input-trace.txt"
CONTROL_TRACE = SCRATCH / "boot-control-trace.txt"

user32 = ctypes.windll.user32
user32.GetWindowThreadProcessId.argtypes = [wintypes.HWND, ctypes.POINTER(wintypes.DWORD)]
user32.GetWindowThreadProcessId.restype = wintypes.DWORD
user32.IsWindowVisible.argtypes = [wintypes.HWND]
user32.IsWindowVisible.restype = wintypes.BOOL
user32.GetDlgItem.argtypes = [wintypes.HWND, ctypes.c_int]
user32.GetDlgItem.restype = wintypes.HWND
user32.GetDlgCtrlID.argtypes = [wintypes.HWND]
user32.GetDlgCtrlID.restype = ctypes.c_int

WNDENUMPROC = ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
WM_CLOSE = 0x0010
WM_KEYDOWN = 0x0100
WM_KEYUP = 0x0101
WM_MOUSEMOVE = 0x0200
WM_LBUTTONDOWN = 0x0201
WM_LBUTTONUP = 0x0202
BM_CLICK = 0x00F5
IDOK = 1
IDCANCEL = 2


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


def find_dialog_by_pid(pid, title):
    found = []

    @WNDENUMPROC
    def callback(hwnd, lparam):
        window_pid = wintypes.DWORD()
        user32.GetWindowThreadProcessId(hwnd, ctypes.byref(window_pid))
        if window_pid.value != pid:
            return True
        class_bytes = ctypes.create_string_buffer(64)
        user32.GetClassNameA(hwnd, class_bytes, 64)
        text_bytes = ctypes.create_string_buffer(256)
        user32.GetWindowTextA(hwnd, text_bytes, 256)
        if class_bytes.value == b"#32770" and text_bytes.value == title.encode("ascii"):
            found.append(hwnd)
        return True

    user32.EnumWindows(callback, 0)
    return found[0] if found else 0


def wait_for_dialog(process, title, timeout=10):
    deadline = time.time() + timeout
    while time.time() < deadline:
        hwnd = find_dialog_by_pid(process.pid, title)
        if hwnd:
            return hwnd
        if process.poll() is not None:
            pytest.fail(f"boot process exited before dialog {title!r}")
        time.sleep(0.05)
    pytest.fail(f"timed out waiting for dialog {title!r}")


def click_dialog_button(hwnd, control_id, timeout=10):
    deadline = time.time() + timeout
    while time.time() < deadline:
        button = user32.GetDlgItem(hwnd, control_id)
        if not button:
            matching = []
            buttons = []

            @WNDENUMPROC
            def callback(child, lparam):
                class_bytes = ctypes.create_string_buffer(64)
                user32.GetClassNameA(child, class_bytes, 64)
                if class_bytes.value != b"Button":
                    return True
                buttons.append(child)
                if user32.GetDlgCtrlID(child) == control_id:
                    matching.append(child)
                return True

            user32.EnumChildWindows(hwnd, callback, 0)
            if matching:
                button = matching[0]
            elif control_id == IDOK and len(buttons) == 1:
                button = buttons[0]
        if button:
            user32.PostMessageW(button, BM_CLICK, control_id, 0)
            return
        time.sleep(0.05)
    pytest.fail(f"timed out waiting for dialog button {control_id}")


def press_enter(hwnd, delay=0.0):
    post_key(hwnd, WM_KEYDOWN, 0x0d)
    post_key(hwnd, WM_KEYUP, 0x0d)
    if delay:
        time.sleep(delay)


def start_running_session(process, hwnd):
    """Hub activation enters the session screen; its id-0x1d control then starts the sim.
    Race type five first runs the genuine start-light/timer chain. After a
    running session is ended, the 0x638cf4 latch makes the next hub activation
    auto-start, so the second Enter is only sent when no start is present."""
    before = trace_lines(TRACE)
    population_count = sum("race_session_population controls=27" in line for line in before)
    ready_count = sum("race_session_ready ticks=active" in line for line in before)
    press_enter(hwnd, 0.2)
    if any("race_startlights_register FUN_0050b920" in line for line in trace_lines(TRACE)):
        for _ in range(6):
            post_key(hwnd, 0x113, 1)
        wait_for_trace(TRACE, "race_startlights_complete green=5 timer3=700", process, timeout=30)
        post_key(hwnd, 0x113, 3)
    lines = wait_for_trace_count(TRACE, "race_session_population controls=27", population_count + 1, process)
    population = max(index for index, line in enumerate(lines) if "race_session_population controls=27" in line)
    if any("race_session_ready ticks=active" in line for line in lines[population + 1:]):
        return lines
    press_enter(hwnd)
    return wait_for_trace_count(TRACE, "race_session_ready ticks=active", ready_count + 1, process)


def complete_empty_mode4_session(process, hwnd):
    """The compressed instant-session progression leaves every car without a
    qualifying time, so the genuine formation-lap frame has no active cars and
    completes itself. Wait for that oracle completion and the type-five hub
    instead of demanding the obsolete manual End Session path."""
    lines = wait_for_trace(TRACE, "race_mode4_completion", process, timeout=10)
    completion = next(line for line in lines if "race_mode4_completion" in line)
    assert "active=0" in completion, completion
    return wait_for_trace(TRACE, "weekend_hub_ready type=5", process, timeout=10)


def end_running_session_ok(process, hwnd, continue_qualifying_results=True):
    before = trace_lines(TRACE)
    dialog = 0
    for _ in range(4):
        press_key_escape(hwnd)
        deadline = time.time() + 10
        while time.time() < deadline:
            dialog = find_dialog_by_pid(process.pid, "End Session")
            if dialog:
                break
            if process.poll() is not None:
                pytest.fail("boot process exited before dialog 'End Session'")
            time.sleep(0.05)
        if dialog:
            break
    if not dialog:
        pytest.fail("timed out waiting for dialog 'End Session'")
    click_dialog_button(dialog, IDOK)
    # Every ended session traces where it continues; type two shows the results page, which waits for Enter.
    ended = sum("session_continue target=" in line for line in before)
    lines = wait_for_trace_count(TRACE, "session_continue target=", ended + 1, process)
    if continue_qualifying_results and any(
        "session_continue target=FUN_004a8f30 type=2" in line for line in lines[len(before):]
    ):
        shown = sum("qualifying_end_results_ready type=2" in line for line in before)
        wait_for_trace_count(TRACE, "qualifying_end_results_ready type=2", shown + 1, process)
        press_enter(hwnd, 0.3)
        deadline = time.time() + 10
        while time.time() < deadline:
            continued = trace_lines(TRACE)[len(before):]
            if any("qualifying_detail_ready" in line for line in continued):
                press_enter(hwnd, 0.3)
                break
            if any("qualifying_skip_results_continue" in line for line in continued):
                break
            if process.poll() is not None:
                pytest.fail("boot process exited before qualifying results continuation")
            time.sleep(0.05)
        else:
            pytest.fail("timed out waiting for qualifying detail or direct continuation")


def press_key_escape(hwnd):
    post_key(hwnd, WM_KEYDOWN, 0x1b)
    post_key(hwnd, WM_KEYUP, 0x1b)


def trace_lines(path):
    if not path.is_file():
        return []
    return path.read_text(encoding="utf-8", errors="ignore").splitlines()


class TraceLines(list):
    """The lines of a trace as they were read, and where to read again."""
    def __init__(self, path, process):
        super().__init__(trace_lines(path))
        self.path, self.process = path, process


def wait_for_trace(path, needle, process, timeout=60):
    deadline = time.time() + timeout
    while time.time() < deadline:
        lines = TraceLines(path, process)
        if any(needle in line for line in lines):
            return lines
        if process.poll() is not None:
            pytest.fail(
                f"boot process exited before trace {needle!r}; "
                f"exit={process.returncode}, trace={lines!r}"
            )
        time.sleep(0.05)
    pytest.fail(f"timed out waiting for trace {needle!r}; trace={trace_lines(path)!r}")


def wait_for_trace_count(path, needle, count, process, timeout=60):
    deadline = time.time() + timeout
    while time.time() < deadline:
        lines = TraceLines(path, process)
        if sum(needle in line for line in lines) >= count:
            return lines
        if process.poll() is not None:
            pytest.fail(f"boot process exited before {count} trace copies of {needle!r}; trace={lines!r}")
        time.sleep(0.05)
    pytest.fail(f"timed out waiting for {count} trace copies of {needle!r}; trace={trace_lines(path)!r}")


def wait_for_window(process):
    deadline = time.time() + 60
    while time.time() < deadline:
        hwnd = find_window_by_pid(process.pid)
        if hwnd:
            return hwnd
        if process.poll() is not None:
            pytest.fail("boot process exited before creating a window")
        time.sleep(0.05)
    pytest.fail("boot process did not create a visible window")


def post_mouse(hwnd, message, x=320, y=230):
    user32.PostMessageW(hwnd, message, 0, (y << 16) | x)


def post_key(hwnd, message, key):
    user32.PostMessageW(hwnd, message, key, 0)


def system_menu_captions(hwnd):
    """Return caption text for positions in the process window's system menu."""
    user32.GetSystemMenu.argtypes = [wintypes.HWND, wintypes.BOOL]
    user32.GetSystemMenu.restype = wintypes.HMENU
    user32.GetMenuItemCount.argtypes = [wintypes.HMENU]
    user32.GetMenuItemCount.restype = ctypes.c_int
    user32.GetMenuStringW.argtypes = [wintypes.HMENU, ctypes.c_uint, wintypes.LPWSTR, ctypes.c_int, ctypes.c_uint]
    user32.GetMenuStringW.restype = ctypes.c_int
    menu = user32.GetSystemMenu(hwnd, False)
    assert menu, "window has no system menu"
    count = user32.GetMenuItemCount(menu)
    captions = []
    for position in range(count):
        text = ctypes.create_unicode_buffer(256)
        user32.GetMenuStringW(menu, position, text, 256, 0x400)
        captions.append(text.value)
    return captions


def click_and_wait(hwnd, path, process, stage):
    post_mouse(hwnd, WM_LBUTTONDOWN)
    return wait_for_trace(path, stage, process)


def assert_ordered(lines, needles, patience=5):
    """The needles stand in the lines in this order.

    The program can still be writing the last ones, so a trace that a running process grows is read again
    for a few seconds. New lines only follow the old ones, so this finds no order that is not there.
    """
    deadline = time.time() + patience
    while True:
        try:
            return check_ordered(lines, needles)
        except AssertionError:
            if not isinstance(lines, TraceLines) or time.time() > deadline:
                raise
            ended = lines.process.poll() is not None
            lines = TraceLines(lines.path, lines.process)
            if ended:
                return check_ordered(lines, needles)
            time.sleep(0.05)


def check_ordered(lines, needles):
    position = -1
    for needle in needles:
        for candidate in range(position + 1, len(lines)):
            if needle in lines[candidate]:
                position = candidate
                break
        else:
            raise AssertionError(f"{needle!r} missing after line {position}; trace={lines!r}")


class RunningProcess:
    """Stands for a boot process; returncode is what poll() answers."""
    def __init__(self, returncode=None):
        self.returncode = returncode

    def poll(self):
        return self.returncode


def test_ordered_lines_may_still_be_on_their_way(tmp_path):
    """The program writes several lines for one event, and the trace can be read between two of them."""
    trace = tmp_path / "trace.log"
    trace.write_text("row_input\n", encoding="utf-8")
    lines = wait_for_trace(trace, "row_input", RunningProcess())
    with trace.open("a", encoding="utf-8") as log:
        log.write("row_redraw\n")
    assert_ordered(lines, ["row_input", "row_redraw"])


def test_ordered_lines_in_the_wrong_order_still_fail(tmp_path):
    trace = tmp_path / "trace.log"
    trace.write_text("row_redraw\nrow_input\n", encoding="utf-8")
    lines = wait_for_trace(trace, "row_input", RunningProcess(returncode=0))
    with pytest.raises(AssertionError, match="row_redraw"):
        assert_ordered(lines, ["row_input", "row_redraw"])


def reach_first_interactive_screen(process, hwnd):
    wait_for_trace(TRACE, "stage mplogo", process)
    click_and_wait(hwnd, TRACE, process, "stage edcom")
    click_and_wait(hwnd, TRACE, process, "stage intro_fli")
    post_key(hwnd, WM_KEYDOWN, ord("A"))
    wait_for_trace(TRACE, "stage attract", process)
    post_key(hwnd, WM_KEYUP, ord("A"))
    post_key(hwnd, WM_KEYDOWN, ord("X"))
    wait_for_trace(TRACE, "stage title", process)
    post_key(hwnd, WM_KEYUP, ord("X"))
    post_mouse(hwnd, WM_LBUTTONDOWN)
    wait_for_trace(TRACE, "menu_entry FUN_0043b8a0", process)
    return wait_for_trace(TRACE, "menu_ready timers=none mode=11", process)


@pytest.fixture()
def boot_exe():
    if not BOOT_EXE.is_file():
        build = subprocess.run(
            [sys.executable, "tools/build_boot.py"], cwd=ROOT, capture_output=True, text=True
        )
        assert build.returncode == 0, build.stdout + build.stderr
    return BOOT_EXE


@pytest.fixture()
def boottrace_process(boot_exe):
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    try:
        hwnd = wait_for_window(process)
        yield process, hwnd
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()
        if process.poll() is None:
            process.kill()
            process.wait()
        process.wait()


@pytest.fixture()
def boottrace_process_stable_race(boot_exe):
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SUPPRESS_SWERVE"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    try:
        hwnd = wait_for_window(process)
        yield process, hwnd
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()
        if process.poll() is None:
            process.kill()
            process.wait()
        process.wait()


def test_type4_activation_uses_timer3_callback_ownership(boottrace_process):
    process, hwnd = boottrace_process
    lines = wait_for_trace(TRACE, "timer_set id=3 interval=3000 owner=slot0 callback=FUN_004eeb00", process)
    assert any(line.startswith("palette_create411de0 ") for line in lines)
    assert any(line.startswith("palette_select411de0 ") for line in lines)
    assert any(line.startswith("palette_realize411de0 ") for line in lines)
    assert_ordered(
        lines,
        [
            "personnel_names file=persname.dat teams=14 first_team='Benetton'",
            "control_init count=1 active=9999 mode=11",
            "control_create index=1 type=4 id=2 left=0 top=0 right=640 bottom=460 key=32",
            "stage mplogo",
            "pcx411de0 file=mplogo.pcx result=1 rows=460 width=640 decode=1 repaint=1",
            "timer_set id=3 interval=3000 owner=slot0 callback=FUN_004eeb00",
        ],
    )

    post_mouse(hwnd, WM_MOUSEMOVE)
    post_mouse(hwnd, WM_LBUTTONDOWN)
    lines = wait_for_trace(
        TRACE, "timer_set id=3 interval=5000 owner=slot0 callback=FUN_004eeb90", process
    )
    assert_ordered(
        lines,
        [
            "input kind=lbutton_down x=320 y=230",
            "control_hit index=1",
            "control_activate index=1 type=4 callback=FUN_00407730",
            "timer3_dispatch mode=11",
            "timer1_close",
            "timer3_callback FUN_004eeb00",
            "stage edcom",
            "pcx411de0 file=edcom.pcx result=1 rows=460 width=640 decode=1 repaint=1",
            "timer_set id=3 interval=5000 owner=slot0 callback=FUN_004eeb90",
        ],
    )


def test_network_close_path_closes_active_intro_media_with_completion(boot_exe):
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
    )
    try:
        hwnd = wait_for_window(process)
        wait_for_trace(TRACE, "stage intro_fli", process)
        post_key(hwnd, 0x113, 3)
        lines = wait_for_trace(
            TRACE,
            "completion_callback FUN_004eebf0",
            process,
        )
    finally:
        if process.poll() is None:
            if hwnd:
                user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                try:
                    process.wait(timeout=3)
                except subprocess.TimeoutExpired:
                    process.kill()
                    process.wait()
            else:
                process.kill()
                process.wait()
        if process.poll() is None:
            process.kill()
            process.wait()
        process.wait()
    assert_ordered(
        lines,
        [
            "stage intro_fli",
            "timer3_dispatch mode=11",
            "timer1_close",
            "fli_close completion=1",
            "media_cleanup4edd10 caller=FUN_00407920 invoke=1 close=1 sound=1 final=1",
            "completion_callback FUN_004eebf0",
        ],
    )


def test_shutdown_chain_closes_intro_media_without_completion(boot_exe):
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
    )
    try:
        hwnd = wait_for_window(process)
        wait_for_trace(TRACE, "stage intro_fli", process)
        user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
        process.wait(timeout=5)
    finally:
        if process.poll() is None:
            process.kill()
            process.wait()
    lines = trace_lines(TRACE)
    assert_ordered(
        lines,
        [
            "stage intro_fli",
            "shutdown_chain FUN_00402a10",
            "media_cleanup4edd10 caller=FUN_00402a10 invoke=0 close=1 sound=1 final=0",
            "shutdown_network_close FUN_00407920",
        ],
    )
    assert not any("completion_callback FUN_004eebf0" in line for line in lines)


def test_natural_timer3_message_drives_first_boot_transition(boottrace_process):
    process, _hwnd = boottrace_process
    wait_for_trace(TRACE, "stage mplogo", process)
    lines = wait_for_trace(TRACE, "stage edcom", process, timeout=8)
    edcom_index = next(index for index, line in enumerate(lines) if "stage edcom" in line)
    assert not any("input kind=lbutton_down" in line for line in lines[:edcom_index])
    assert_ordered(
        lines,
        [
            "timer_set id=3 interval=3000 owner=slot0 callback=FUN_004eeb00",
            "timer3_dispatch mode=11",
            "timer3_callback FUN_004eeb00",
            "stage edcom",
        ],
    )


def test_modal_fli_filter_completion_attract_and_title_chain(boottrace_process):
    process, hwnd = boottrace_process
    wait_for_trace(TRACE, "stage mplogo", process)
    click_and_wait(hwnd, TRACE, process, "stage edcom")
    click_and_wait(hwnd, TRACE, process, "stage intro_fli")

    post_mouse(hwnd, WM_MOUSEMOVE)
    wait_for_trace(TRACE, "modal_ignore kind=mouse_move", process)
    assert not any("stage attract" in line for line in trace_lines(TRACE))
    post_mouse(hwnd, WM_LBUTTONUP)
    wait_for_trace(TRACE, "modal_ignore kind=lbutton_up", process)
    assert not any("stage attract" in line for line in trace_lines(TRACE))

    post_key(hwnd, WM_KEYDOWN, ord("A"))
    lines = wait_for_trace(
        TRACE, "timer_set id=1 interval=1000 owner=slot0 callback=FUN_004eeec0", process
    )
    assert_ordered(
        lines,
        [
            "modal_ignore kind=mouse_move",
            "modal_ignore kind=lbutton_up",
            "modal_skip kind=keydown key=65",
            "fli_close completion=1",
            "media_cleanup4edd10 caller=FUN_00402730 invoke=1 close=1 sound=1 final=1",
            "completion_callback FUN_004eebf0",
            "stage attract",
            "timer_set id=1 interval=1000 owner=slot0 callback=FUN_004eeec0",
        ],
    )

    post_key(hwnd, WM_KEYDOWN, ord("X"))
    lines = wait_for_trace(
        TRACE, "timer_set id=3 interval=7000 owner=slot0 callback=FUN_004ef140", process
    )
    assert_ordered(
        lines,
        [
            "input kind=keydown key=88",
            "keyboard_fallback FUN_004eec70",
            "timer1_close",
            "stage title",
            "timer_set id=3 interval=7000 owner=slot0 callback=FUN_004ef140",
        ],
    )
    post_key(hwnd, WM_KEYUP, ord("X"))

    post_mouse(hwnd, WM_LBUTTONDOWN)
    lines = wait_for_trace(TRACE, "menu_ready timers=none mode=11", process)
    assert_ordered(
        lines,
        [
            "stage title",
            "input kind=lbutton_down x=320 y=230",
            "control_activate index=1 type=4 callback=FUN_00407730",
            "timer3_callback FUN_004ef140",
            "menu_entry FUN_0043b8a0",
            "menu_ready timers=none mode=11",
        ],
    )


def test_first_interactive_screen_layout_and_click_activation(boottrace_process):
    process, hwnd = boottrace_process
    lines = reach_first_interactive_screen(process, hwnd)
    assert_ordered(
        lines,
        [
            "menu_entry FUN_0043b8a0",
            "pcx dumgame.pcx flags=260",
            "pcx411de0 file=dumgame.pcx result=1 rows=4 width=6 decode=0 repaint=0",
            "pcx main3.pcx flags=4",
            "pcx411de0 file=main3.pcx result=1 rows=460 width=640 decode=1 repaint=0",
            "control_init count=1 active=9999 mode=11",
            "menu_control index=1 type=1 id=1 text=Quick Start left=34 top=113 right=226 bottom=139 key=113",
            "menu_control index=2 type=1 id=2 text=Long Term Contract left=34 top=162 right=226 bottom=188 key=108",
            "menu_control index=3 type=1 id=3 text=Short Term Contract left=34 top=197 right=226 bottom=223 key=115",
            "menu_control index=4 type=1 id=5 text=Link Play left=34 top=232 right=226 bottom=258 key=107",
            "menu_control index=5 type=1 id=2 text=Load Game left=34 top=281 right=226 bottom=307 key=111",
            "menu_window_activation4f7d80 slot=0 object_set=1 enabled=1 callbacks=0x43bc80,0x43bcf0,0x43bc70 genuine=1",
            "menu_draw FUN_0043bc80 screen=custom.pcx heading=CAREER OPTIONS",
            "menu_ready timers=none mode=11",
        ],
    )

    post_mouse(hwnd, WM_MOUSEMOVE, 100, 120)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 120)
    post_mouse(hwnd, WM_LBUTTONUP, 100, 120)
    lines = wait_for_trace(
        TRACE, "menu_action index=1 target=FUN_004499a0 arg=0 state716254=10", process
    )
    assert_ordered(
        lines,
        [
            "menu_ready timers=none mode=11",
            "input kind=lbutton_down x=100 y=120",
            "control_hit index=1",
            "input kind=lbutton_up x=100 y=120",
            "menu_action index=1 target=FUN_004499a0 arg=0 state716254=10",
        ],
    )
    assert any("menu_action index=1" in line and "state716254=10" in line for line in lines)


def test_mode11_button_press_release_redraw_order(boottrace_process):
    process, hwnd = boottrace_process
    reach_first_interactive_screen(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 100, 120)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 120)
    lines = wait_for_trace(TRACE, "control_redraw index=1 type=1 flags=64 sprite=12", process)
    assert_ordered(
        lines,
        [
            "input kind=lbutton_down x=100 y=120",
            "control_hit index=1",
            "control_redraw index=1 type=1 flags=64 sprite=12",
        ],
    )
    post_mouse(hwnd, WM_LBUTTONUP, 100, 120)
    lines = wait_for_trace(TRACE, "menu_action index=1 target=FUN_004499a0", process)
    assert_ordered(
        lines,
        [
            "control_redraw index=1 type=1 flags=64 sprite=12",
            "input kind=lbutton_up x=100 y=120",
            "control_redraw index=1 type=1 flags=0 sprite=9",
            "menu_action index=1 target=FUN_004499a0",
        ],
    )


def test_mode11_captured_mouse_move_redraws_pressed_edge_transitions(boottrace_process):
    process, hwnd = boottrace_process
    reach_first_interactive_screen(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 100, 120)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 120)
    wait_for_trace(TRACE, "control_redraw index=1 type=1 flags=64 sprite=12", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 100, 120)
    lines = wait_for_trace_count(TRACE, "control_redraw index=1 type=1 flags=64 sprite=12", 2, process)
    assert_ordered(
        lines,
        [
            "input kind=lbutton_down x=100 y=120",
            "control_redraw index=1 type=1 flags=64 sprite=12",
            "input kind=mouse_move x=100 y=120",
            "control_redraw index=1 type=1 flags=64 sprite=12",
        ],
    )
    post_mouse(hwnd, WM_MOUSEMOVE, 10, 300)
    lines = wait_for_trace(TRACE, "control_redraw index=1 type=1 flags=0 sprite=9", process)
    assert_ordered(
        lines,
        [
            "input kind=mouse_move x=100 y=120",
            "control_redraw index=1 type=1 flags=64 sprite=12",
            "input kind=mouse_move x=10 y=300",
            "control_redraw index=1 type=1 flags=0 sprite=9",
        ],
    )


def test_mode11_screen_refresh_redraws_controls_in_oracle_order(boottrace_process):
    process, hwnd = boottrace_process
    lines = reach_first_interactive_screen(process, hwnd)
    assert_ordered(
        lines,
        [
            "menu_draw FUN_0043bc80 screen=custom.pcx heading=CAREER OPTIONS",
            "control_redraw index=0 type=4 flags=4",
            "control_redraw index=1 type=1 flags=4 sprite=9",
            "control_redraw index=2 type=1 flags=4 sprite=9",
            "control_redraw index=3 type=1 flags=4 sprite=9",
            "control_redraw index=4 type=1 flags=4 sprite=9",
            "control_redraw index=5 type=1 flags=4 sprite=9",
            "control_refresh_tail timer_flags=4 present=full",
            "menu_ready timers=none mode=11",
        ],
    )


def test_quick_start_activation_advances_to_difficulty_selection(boottrace_process):
    process, hwnd = boottrace_process
    reach_first_interactive_screen(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 100, 120)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 120)
    post_mouse(hwnd, WM_LBUTTONUP, 100, 120)
    lines = wait_for_trace(
        TRACE, "difficulty_ready mode=10 selected=0 active=9999 timer1=inactive", process
    )
    assert_ordered(
        lines,
        [
            "menu_action index=1 target=FUN_004499a0 arg=0 state716254=10",
            "difficulty_entry FUN_004499a0 arg=0 initial=0",
            "timer1_close_slot1",
            "panel_mode_write mode=10",
            "panel_create FUN_00405b30 title=SELECT DIFFICULTY width=280 height=320 flags=0 draw=FUN_00449a90 action=FUN_00449c40",
            "difficulty_panel_position x=34 y=83 flags=32",
            "difficulty_standard_control index=0 left=210 top=355",
            "difficulty_standard_control index=1 left=130 top=355",
            "difficulty_row index=2 selection=0 left=34 top=113 right=226 bottom=141 id=49",
            "difficulty_row index=3 selection=1 left=34 top=145 right=226 bottom=173 id=50",
            "difficulty_row index=4 selection=2 left=34 top=177 right=226 bottom=205 id=51",
            "difficulty_row index=5 selection=3 left=34 top=209 right=226 bottom=237 id=52",
            "difficulty_row index=6 selection=4 left=34 top=241 right=226 bottom=269 id=53",
            "difficulty_key_control index=7 key=16393",
            "difficulty_draw FUN_00449a90 title=SELECT DIFFICULTY rows=5 selected=0 labels=Rookie|Amateur|Semi Pro|Pro|Ace",
            "difficulty_ready mode=10 selected=0 active=9999 timer1=inactive",
        ],
    )


def reach_difficulty_panel_for_menu_row(process, hwnd, y):
    reach_first_interactive_screen(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 100, y)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, y)
    post_mouse(hwnd, WM_LBUTTONUP, 100, y)
    return wait_for_trace(
        TRACE, "difficulty_ready mode=10 selected=0 active=9999 timer1=inactive", process
    )


def reach_difficulty_panel(process, hwnd):
    return reach_difficulty_panel_for_menu_row(process, hwnd, 120)


def test_mode10_difficulty_rows_render_panel_cells_and_text(boottrace_process):
    process, hwnd = boottrace_process
    lines = reach_difficulty_panel(process, hwnd)
    assert_ordered(
        lines,
        [
            "difficulty_draw FUN_00449a90 title=SELECT DIFFICULTY rows=5 selected=0",
            "difficulty_row_render selection=0 selected=1 first_cell=12 cells=6 x=34 y=113",
            "difficulty_row_render selection=1 selected=0 first_cell=9 cells=6 x=34 y=145",
            "difficulty_row_render selection=4 selected=0 first_cell=9 cells=6 x=34 y=241",
            "difficulty_ready mode=10 selected=0 active=9999 timer1=inactive",
        ],
    )
    assert any("difficulty_row_text selection=0 text=Rookie x=115 y=120" in line for line in lines)
    assert any("difficulty_row_text selection=1 text=Amateur x=109 y=151" in line for line in lines)


def test_mode10_mouse_down_selects_difficulty_row_immediately(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 100, 215)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 215)
    lines = wait_for_trace(TRACE, "difficulty_row_render selection=3 selected=1 first_cell=12 cells=6 x=34 y=209", process)
    assert_ordered(
        lines,
        [
            "difficulty_ready mode=10 selected=0 active=9999 timer1=inactive",
            "panel_input kind=lbutton_down x=100 y=215",
            "panel_hit index=5 type=4",
            "panel_action active=5 input_state=0",
            "difficulty_selection previous=0 selected=3",
            "difficulty_row_render selection=0 selected=0 first_cell=9 cells=6 x=34 y=113",
            "difficulty_row_render selection=3 selected=1 first_cell=12 cells=6 x=34 y=209",
        ],
    )
    assert not any("panel_input kind=lbutton_up" in line for line in lines)


def test_mode10_tab_cycles_difficulty_and_wraps(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel(process, hwnd)

    post_key(hwnd, WM_KEYDOWN, 0x09)
    lines = wait_for_trace(TRACE, "difficulty_selection previous=0 selected=1", process)
    assert_ordered(
        lines,
        [
            "difficulty_ready mode=10 selected=0 active=9999 timer1=inactive",
            "panel_input kind=keydown key=9",
            "panel_key_match index=7 type=4 key=16393",
            "panel_action active=7 input_state=0",
            "difficulty_selection previous=0 selected=1",
        ],
    )
    post_key(hwnd, WM_KEYUP, 0x09)

    for previous, selected in ((1, 2), (2, 3), (3, 4), (4, 0)):
        post_key(hwnd, WM_KEYDOWN, 0x09)
        wait_for_trace(
            TRACE, f"difficulty_selection previous={previous} selected={selected}", process
        )
        post_key(hwnd, WM_KEYUP, 0x09)


def test_mode10_enter_accepts_selection_to_controlled_quick_start_destination(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel(process, hwnd)

    post_key(hwnd, WM_KEYDOWN, 0x0D)
    wait_for_trace(TRACE, "panel_key_match index=0 type=1 key=16397", process)
    post_key(hwnd, WM_KEYUP, 0x0D)
    lines = wait_for_trace(TRACE, "difficulty_accept selected=0 target=FUN_00446130 controlled=1", process)
    assert_ordered(
        lines,
        [
            "difficulty_ready mode=10 selected=0 active=9999 timer1=inactive",
            "panel_input kind=keydown key=13",
            "panel_key_match index=0 type=1 key=16397",
            "panel_input kind=keyup key=13",
            "panel_action active=0 input_state=0",
            "difficulty_accept selected=0 target=FUN_00446130 controlled=1",
        ],
    )


def test_short_term_contract_accepts_into_scenario_panel(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel_for_menu_row(process, hwnd, 210)

    post_key(hwnd, WM_KEYDOWN, 0x0D)
    wait_for_trace(TRACE, "panel_key_match index=0 type=1 key=16397", process)
    post_key(hwnd, WM_KEYUP, 0x0D)
    lines = wait_for_trace(TRACE, "scenario_ready mode=10 selected=0 active=9999", process)
    assert_ordered(
        lines,
        [
            "difficulty_accept selected=0 target=FUN_00446900",
            "scenario_entry FUN_00446900 selected=0",
            "panel_create FUN_00405b30 title=SHORT TERM CONTRACTS width=480 height=288 flags=0 draw=FUN_004469f0 action=FUN_00446e70",
            "scenario_panel_position x=15 y=34 flags=32",
            "scenario_standard_control index=0 left=415 top=274",
            "scenario_standard_control index=1 left=335 top=274",
            "scenario_row index=2 selection=0 left=35 top=89 right=195 bottom=121 id=49",
            "scenario_row index=6 selection=4 left=35 top=229 right=195 bottom=261 id=53",
            "scenario_key_control index=7 key=16393",
            "scenario_draw FUN_004469f0 title=SHORT TERM CONTRACTS rows=5 selected=0 labels=PUT IT RIGHT|DEVICES & DESIRES|THE DRIVER|EXTRA POWER|TOMORROW THE WORLD",
            "scenario_ready mode=10 selected=0 active=9999",
        ],
    )


def press_difficulty_enter(process, hwnd):
    post_key(hwnd, WM_KEYDOWN, 0x0D)
    wait_for_trace(TRACE, "panel_key_match index=0 type=1 key=16397", process)
    post_key(hwnd, WM_KEYUP, 0x0D)


def test_long_term_contract_accepts_into_team_selection_panel(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel_for_menu_row(process, hwnd, 175)
    press_difficulty_enter(process, hwnd)
    lines = wait_for_trace(TRACE, "team_selection_ready mode=10 active=9999", process)
    assert_ordered(
        lines,
        [
            "difficulty_accept selected=0 target=FUN_0043be40",
            "team_selection_entry FUN_0043be40 difficulty=0 selected=2",
            "panel_create FUN_00405b30 title=TEAM SELECTION width=344 height=390 flags=0 draw=FUN_0043bff0 action=FUN_0043c260",
            "team_selection_panel_position x=15 y=34 flags=32",
            "team_selection_row index=2 team=0 left=33 top=64 right=317 bottom=80 id=49",
            "team_selection_row index=14 team=12 left=33 top=268 right=317 bottom=284 id=61",
            "team_selection_ready mode=10 active=9999",
        ],
    )


def test_link_play_accepts_into_link_panel(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel_for_menu_row(process, hwnd, 245)
    press_difficulty_enter(process, hwnd)
    lines = wait_for_trace(TRACE, "link_play_ready mode=10 active=9999", process)
    assert_ordered(
        lines,
        [
            "difficulty_accept selected=0 target=FUN_0044b210",
            "link_play_entry FUN_0044b210",
            "link_play_cleanup FUN_00504ca0 controlled=1",
            "loader file=callcanc.edy bytes=21120",
            "panel_create FUN_00405b30 title=LINK PLAY width=288 height=224 flags=0 draw=FUN_0044b5f0 action=FUN_0044bad0",
            "link_play_control index=0 left=570 top=409 key=16411",
            "link_play_control index=1 left=500 top=409 key=50",
            "link_play_control index=2 left=430 top=409 key=49",
            "link_play_key_control index=3 key=16393",
            "link_play_key_control index=4 key=16393",
            "directplay_enumerate callback=FUN_0044b3c0 controlled=1",
            "link_play_ready mode=10 active=9999",
        ],
    )


def reach_main_interface_after_quick_start(process, hwnd):
    reach_difficulty_panel_for_menu_row(process, hwnd, 120)
    press_difficulty_enter(process, hwnd)
    wait_for_trace(TRACE, "quick_start_ready mode=11 active=9999", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 600, 430)
    post_mouse(hwnd, WM_LBUTTONDOWN, 600, 430)
    post_mouse(hwnd, WM_LBUTTONUP, 600, 430)
    return wait_for_trace(TRACE, "main_interface_ready mode=11 active=9999 controls=23", process)


def test_quick_start_accepts_into_mode11_team_entry_screen(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel_for_menu_row(process, hwnd, 120)
    press_difficulty_enter(process, hwnd)
    lines = wait_for_trace(TRACE, "quick_start_ready mode=11 active=9999", process)
    assert_ordered(
        lines,
        [
            "startup_asset FUN_00518b30 file=race_30.edy bytes=62840 result=1",
            "career_init_mbex file=mbex.edy bytes=15840 result=1",
            "career_init_mainbutt file=mainbutt.edy bytes=52800 result=1",
            "career_init_mbex_reload file=mbex.edy bytes=15840 result=1",
            "difficulty_accept selected=0 target=FUN_00446130",
            "quick_start_entry FUN_00446130",
            "loader file=compicon.edy bytes=40960",
            "control_init count=1 active=9999 mode=11",
            "quick_start_control index=1 type=1 id=3 left=570 top=409 right=630 bottom=453 key=16397 image=1 draw_mode=4 draw_state=5 text_x=602",
            "quick_start_control index=2 type=1 id=3 left=500 top=409 right=560 bottom=453 key=16411 image=1 draw_mode=8 draw_state=9 text_x=532",
            "type3_row_render index=3 flags=8 clear=1 border=1 text_x=33 text_y=106 color=11 text='Benetton' cursor=0 present=0",
            "quick_start_driver_row index=3 type=3 id=0 left=28 top=104 right=156 bottom=123 key=0 input_flags=8 text_y=106 max_length=9 right2=156",
            "quick_start_driver_row_context index=3 left=28 top=104 right=156 bottom=123 text_left=33 text_y=106 max_length=9 render_flags=8",
            "quick_start_driver_row_text index=3 len=8 text='Benetton'",
            "type3_row_render index=4 flags=8 clear=1 border=1 text_x=171 text_y=17 color=11 text='Flavio Briatore    ' cursor=0 present=0",
            "quick_start_driver_row index=4 type=3 id=0 left=166 top=104 right=299 bottom=123 key=0 input_flags=8 text_y=17 max_length=17 right2=299",
            "quick_start_driver_row_context index=4 left=166 top=104 right=299 bottom=123 text_left=171 text_y=17 max_length=17 render_flags=8",
            "quick_start_driver_row_text index=4 len=19 text='Flavio Briatore    '",
            "quick_start_control index=5 type=1 id=3 text=Change Logo left=166 top=140 right=262 bottom=166 key=108 image=0 draw_mode=12 draw_state=9 text_x=181 accelerator_width=5 accelerator_offset=41",
            "quick_start_control index=6 type=1 id=3 text=Select Team left=28 top=140 right=156 bottom=166 key=115 image=0 draw_mode=12 draw_state=9 text_x=61 accelerator_width=6 accelerator_offset=0",
            "quick_start_ready mode=11 active=9999",
        ],
    )


def test_quick_start_select_team_enters_quick_team_panel(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel_for_menu_row(process, hwnd, 120)
    press_difficulty_enter(process, hwnd)
    wait_for_trace(TRACE, "quick_start_ready mode=11 active=9999", process)

    post_key(hwnd, WM_KEYDOWN, ord("S"))
    wait_for_trace(TRACE, "input kind=keydown key=83", process)
    post_key(hwnd, WM_KEYUP, ord("S"))
    lines = wait_for_trace(TRACE, "quick_team_selection_ready mode=10 active=9999 selected=0", process)
    assert_ordered(
        lines,
        [
            "quick_start_ready mode=11 active=9999",
            "input kind=keydown key=83",
            "input kind=keyup key=83",
            "quick_start_action active=6 target=FUN_004463c0",
            "quick_team_selection_entry FUN_00446550 selected=0",
            "panel_mode_write mode=10",
            "panel_create FUN_00405b30 title=SELECT TEAM width=288 height=320 flags=0 draw=FUN_00446620 action=FUN_004467f0",
            "quick_team_selection_panel_position x=15 y=34",
            "quick_team_selection_control index=0 left=223 top=306 key=16397",
            "quick_team_selection_control index=1 left=143 top=306 key=16411",
            "quick_team_selection_row index=2 team=0 left=32 top=66 right=286 bottom=82",
            "quick_team_selection_row index=14 team=12 left=32 top=258 right=286 bottom=274",
            "quick_team_selection_row_text team=0 x=20 y=32 color=220 team='Benetton' principal='Flavio Briatore    '",
            "quick_team_selection_row_text team=1 x=20 y=48 color=11 team='Williams' principal='Frank Williams     '",
            "quick_team_selection_row_text team=12 x=20 y=224 color=11 team='Tsunami' principal='Tyrone Falconer    '",
            "quick_team_selection_ready mode=10 active=9999 selected=0",
        ],
    )


def reach_quick_team_panel(process, hwnd):
    reach_difficulty_panel_for_menu_row(process, hwnd, 120)
    press_difficulty_enter(process, hwnd)
    wait_for_trace(TRACE, "quick_start_ready mode=11 active=9999", process)
    post_key(hwnd, WM_KEYDOWN, ord("S"))
    post_key(hwnd, WM_KEYUP, ord("S"))
    return wait_for_trace(TRACE, "quick_team_selection_ready mode=10 active=9999 selected=0", process)


def test_quick_team_mouse_down_selects_row_immediately(boottrace_process):
    process, hwnd = boottrace_process
    reach_quick_team_panel(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 100, 90)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 90)
    lines = wait_for_trace(TRACE, "quick_team_selection_row_text team=1 x=20 y=48 color=220 team='Williams' principal='Frank Williams     '", process)
    assert_ordered(
        lines,
        [
            "quick_team_selection_ready mode=10 active=9999 selected=0",
            "panel_input kind=lbutton_down x=100 y=90",
            "panel_hit index=3 type=4",
            "panel_action active=3 input_state=0",
            "quick_team_selection_action active=3 target=FUN_004467f0",
            "quick_team_selection_select previous=0 selected=1",
            "quick_team_selection_row_redraw team=0 selected=0 repaint=1",
            "quick_team_selection_row_text team=0 x=20 y=32 color=11 team='Benetton' principal='Flavio Briatore    '",
            "quick_team_selection_row_redraw team=1 selected=1 repaint=1",
            "quick_team_selection_row_text team=1 x=20 y=48 color=220 team='Williams' principal='Frank Williams     '",
        ],
    )


def test_quick_team_escape_closes_panel_and_returns_to_quick_start(boottrace_process):
    process, hwnd = boottrace_process
    reach_quick_team_panel(process, hwnd)

    post_key(hwnd, WM_KEYDOWN, 0x1B)
    wait_for_trace(TRACE, "panel_key_match index=1 type=1 key=16411", process)
    post_key(hwnd, WM_KEYUP, 0x1B)
    lines = wait_for_trace_count(TRACE, "quick_start_ready mode=11 active=9999", 2, process)
    assert_ordered(
        lines,
        [
            "quick_team_selection_ready mode=10 active=9999 selected=0",
            "panel_input kind=keydown key=27",
            "panel_key_match index=1 type=1 key=16411",
            "panel_input kind=keyup key=27",
            "quick_team_selection_action active=1 target=FUN_004467f0",
            "quick_team_selection_cancel target=FUN_00446130",
            "panel_close FUN_00406e20 flags=4 mode=11",
            "quick_start_entry FUN_00446130",
            "quick_start_ready mode=11 active=9999",
        ],
    )


def test_quick_team_accept_updates_quick_start_team_and_principal(boottrace_process):
    process, hwnd = boottrace_process
    reach_quick_team_panel(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 100, 90)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 90)
    wait_for_trace(TRACE, "quick_team_selection_select previous=0 selected=1", process)
    post_key(hwnd, WM_KEYDOWN, 0x0D)
    wait_for_trace(TRACE, "panel_key_match index=0 type=1 key=16397", process)
    post_key(hwnd, WM_KEYUP, 0x0D)
    lines = wait_for_trace_count(TRACE, "quick_start_ready mode=11 active=9999", 2, process)
    assert_ordered(
        lines,
        [
            "quick_team_selection_select previous=0 selected=1",
            "panel_input kind=keydown key=13",
            "panel_input kind=keyup key=13",
            "quick_team_selection_action active=0 target=FUN_004467f0",
            "quick_team_selection_accept previous=0 selected=1 difficulty=0",
            "quick_team_selection_mutation controlled_previous=0 selected=1 difficulty=0 record_offset=3674",
            "career_record_reorder FUN_00444910",
            "career_record_scan start=0 result=1",
            "career_record_swap first=0 second=1 record_bytes=3704 copies=3 preserve_offset=1908",
            "career_record_scan start=1 result=0",
            "panel_close FUN_00406e20 flags=4 mode=11",
            "quick_start_entry FUN_00446130",
            "quick_start_driver_row_text index=3 len=8 text='Williams'",
            "quick_start_driver_row_text index=4 len=19 text='Frank Williams     '",
            "quick_start_ready mode=11 active=9999",
        ],
    )

    post_key(hwnd, WM_KEYDOWN, ord("S"))
    wait_for_trace(TRACE, "input kind=keydown key=83", process)
    post_key(hwnd, WM_KEYUP, ord("S"))
    reopened = wait_for_trace_count(TRACE, "quick_team_selection_ready mode=10 active=9999 selected=0", 2, process)
    assert_ordered(
        reopened,
        [
            "quick_start_ready mode=11 active=9999",
            "quick_team_selection_entry FUN_00446550 selected=0",
            "quick_team_selection_row_text team=0 x=20 y=32 color=220 team='Williams' principal='Frank Williams     '",
            "quick_team_selection_row_text team=1 x=20 y=48 color=11 team='Benetton' principal='Flavio Briatore    '",
        ],
    )


def test_quick_team_reorder_does_not_change_static_first_team_logo_check(boottrace_process):
    process, hwnd = boottrace_process
    reach_quick_team_panel(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 100, 90)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 90)
    wait_for_trace(TRACE, "quick_team_selection_select previous=0 selected=1", process)
    post_key(hwnd, WM_KEYDOWN, 0x0D)
    wait_for_trace(TRACE, "panel_key_match index=0 type=1 key=16397", process)
    post_key(hwnd, WM_KEYUP, 0x0D)
    wait_for_trace_count(TRACE, "quick_start_ready mode=11 active=9999", 2, process)

    post_mouse(hwnd, WM_MOUSEMOVE, 200, 150)
    post_mouse(hwnd, WM_LBUTTONDOWN, 200, 150)
    wait_for_trace(TRACE, "input kind=lbutton_down x=200 y=150", process)
    post_mouse(hwnd, WM_LBUTTONUP, 200, 150)
    lines = wait_for_trace(TRACE, "quick_start_change_logo target=FUN_0043d810", process)
    assert_ordered(
        lines,
        [
            "quick_start_driver_row_text index=3 len=8 text='Williams'",
            "control_hit index=5",
            "quick_start_action active=5 target=FUN_004463c0",
            "quick_start_change_logo_state first_team='Benetton' test_mode=0 logo_mode=0 logo_type=2",
            "quick_start_change_logo target=FUN_0043d810",
        ],
    )


def test_quick_start_enter_accepts_to_controlled_team_entry_destination(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel_for_menu_row(process, hwnd, 120)
    press_difficulty_enter(process, hwnd)
    wait_for_trace(TRACE, "quick_start_ready mode=11 active=9999", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 600, 430)
    post_mouse(hwnd, WM_LBUTTONDOWN, 600, 430)
    wait_for_trace(TRACE, "input kind=lbutton_down x=600 y=430", process)
    post_mouse(hwnd, WM_LBUTTONUP, 600, 430)
    lines = wait_for_trace(TRACE, "main_interface_ready mode=11 active=9999", process)
    assert_ordered(
        lines,
        [
            "quick_start_ready mode=11 active=9999",
            "control_hit index=1",
            "quick_start_action active=1 target=FUN_004463c0",
            "screen_close FUN_00406e20 flags=4 mode=11",
            "quick_start_accept_entry FUN_0043c3a0 scenario=0",
            "career_record_reorder FUN_00444910",
            "career_record_scan start=1 result=0",
            "quick_start_sponsor_reset FUN_00430f10 input=0 scaled=0 rows=26",
            "quick_start_sponsor index=0 x4_status=14 x6_pending=0 category_x10=3 x12=2500000 x16=2500000",
            "quick_start_sponsor index=25 x4_status=14 x6_pending=0 category_x10=0 x12=13500000 x16=13500000",
            "quick_start_accept_difficulty_copy skipped=1 scenario=0",
            "quick_start_accept_finance_row team=0 difficulty=0 budget=20000000 quarter=5000000 controlled=1 x14=4 x15=10 x20=5",
            "quick_start_accept_finance_row team=13 difficulty=0 budget=20000000 quarter=5000000 controlled=0 x14=0 x15=0 x20=0",
            "quick_start_accept_finance rows=14",
            "quick_start_driver_ids FUN_00430b50 rows=13 entries=3",
            "quick_start_driver_id team=0 entry=0 team_index=0 previous=0 serial=1 stored=0 text='Be00001'",
            "quick_start_driver_id team=0 entry=2 team_index=0 previous=0 serial=1 stored=0 text='Be00001'",
            "quick_start_driver_id team=12 entry=2 team_index=12 previous=0 serial=1 stored=0 text='Ts00001'",
            "main_interface_entry FUN_0040b0a0",
            "main_interface_entry_state copy6be73c=0 cheat_index=0 byte6ba645=0 word645d02=0",
            "main_interface_control index=1 control=0 type=11 id=0 left=490 top=152 right=550 bottom=196 key=49 config=7",
            "main_interface_control index=6 control=5 type=1 id=0 left=490 top=335 right=550 bottom=379 key=54 image=11 config=1",
            "main_interface_control index=10 control=9 type=11 id=-2 left=565 top=396 right=625 bottom=440 key=61 config=4",
            "main_interface_control index=11 control=10 type=11 id=-3 left=490 top=396 right=550 bottom=440 key=45 config=5",
            "main_interface_control index=12 control=11 type=1 id=0 left=10 top=340 right=70 bottom=384 key=32 image=-1",
            "main_interface_finish FUN_004508f0 y=21 flags=0",
            "control_setup4508f0_icon slot=0 id=201 x=0 y=21 state=0 mode=1 flags=4",
            "control_setup4508f0_icon slot=9 id=242 x=180 y=21 state=82 mode=83 flags=4",
            "control_setup4508f0_complete icons=10 hit=10",
            "main_interface_activate FUN_0044ead0 arg=0",
            "control_refresh_tail timer_flags=4 present=full",
            "main_interface_ready mode=11 active=9999 controls=23",
        ],
    )

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 350)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 350)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 350)
    lines = wait_for_trace(TRACE, "main_interface_action_case case=6 write645d02=0 target=FUN_004e78e0 arg=0 controlled=1", process)
    assert_ordered(
        lines,
        [
            "control_hit index=6",
            "main_interface_action active=6 copy6e8ed0=0",
            "main_interface_action_case case=6 write645d02=0 target=FUN_004e78e0 arg=0 controlled=1",
        ],
    )

    refresh_count = sum("control_refresh_tail timer_flags=4 present=full" in line for line in trace_lines(TRACE))
    post_mouse(hwnd, WM_MOUSEMOVE, 20, 350)
    post_mouse(hwnd, WM_LBUTTONDOWN, 20, 350)
    post_mouse(hwnd, WM_LBUTTONUP, 20, 350)
    lines = wait_for_trace_count(TRACE, "control_refresh_tail timer_flags=4 present=full", refresh_count + 1, process)
    assert_ordered(
        lines,
        [
            "control_hit index=12",
            "main_interface_action active=12 copy6e8ed0=0",
            "main_interface_action_case case=12 helpers=FUN_0040bbf0,FUN_00448530 controlled=1",
            "main_interface_action_case12 team_word=0 out693210=-1 out693214=-2 finish=FUN_0044ead0",
            "main_interface_draw FUN_0040b2f0 target=FUN_0040bd30 arg=1 controlled=1",
            "control_redraw index=0 type=4 flags=4 sprite=0 image=0",
            "control_redraw index=22 type=10 flags=4 sprite=82 image=0",
            "control_refresh_tail timer_flags=4 present=full",
        ],
    )


    for key in (ord("I"), ord("A"), ord("M"), ord("A"), ord("C"), ord("H"), ord("E"), ord("A"), ord("T")):
        post_key(hwnd, WM_KEYDOWN, key)
        post_key(hwnd, WM_KEYUP, key)
    lines = wait_for_trace(TRACE, "main_interface_cheat_complete target=FUN_0040fc10 controlled=1", process)
    assert_ordered(
        lines,
        [
            "keyboard_fallback FUN_0040bc70",
            "main_interface_cheat key=105 index=1 matched=1 complete=0 helper=FUN_0040bd00",
            "main_interface_cheat key=116 index=0 matched=1 complete=1 helper=FUN_0040bd00",
            "main_interface_cheat_complete target=FUN_0040fc10 controlled=1",
        ],
    )


def test_main_interface_dropdown_creation_geometry(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    lines = wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    assert_ordered(
        lines,
        [
            "main_interface_action_case case=1 target=FUN_0044a170 first=1 second=0 callback=FUN_0040b450",
            "main_interface_dropdown FUN_0044a170 control=1 menu=0 items=7 base=9560",
            "main_interface_dropdown_helper FUN_0044ac50 control=1 arg=66",
            "control_icon44ac50 index=1 metadata=0 sprite=0 x=490 y=152 source=active pressed=1",
            "race_message_present52e910 x=490 y=152 width=60 height=44 genuine=FUN_004f8630",
            "main_interface_dropdown_item menu=0 index=0 id=9560 text='Car Internals' width=95",
            "main_interface_dropdown_item menu=0 index=6 id=9566 text='Manufacturing' width=102",
            "main_interface_dropdown_measure menu=0 width=102 separators=0 height=112 x=490 y=196",
            "main_interface_dropdown_panel FUN_00405b30 flags=1 draw=FUN_0044a4c0 action=FUN_0044a6e0 mode=10",
            "main_interface_dropdown_row menu=0 index=0 x=490 y=196 width=102 height=16",
            "main_interface_dropdown_row menu=0 index=6 x=490 y=292 width=102 height=16",
            "main_interface_dropdown_keys count=5 keys=16422,16424,16397,16416,16411",
            "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10",
        ],
    )


def test_main_interface_dropdown_mouse_row_accept(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 236)
    lines = wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=2 highlight=2", process)
    assert_ordered(
        lines,
        [
            "panel_input kind=mouse_move x=500 y=236",
            "panel_hit index=2 type=10",
            "main_interface_dropdown_action FUN_0044a6e0 active=2 selector=2 state=1",
            "main_interface_dropdown_hover state=1 hit=2 highlight=2",
        ],
    )

    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 236)
    lines = wait_for_trace(TRACE, "main_interface_dropdown_press state=5 highlight=2", process)
    assert_ordered(
        lines,
        [
            "main_interface_dropdown_action FUN_0044a6e0 active=2 selector=2 state=5",
            "main_interface_dropdown_press state=5 highlight=2",
        ],
    )

    post_mouse(hwnd, WM_LBUTTONUP, 500, 236)
    lines = wait_for_trace(TRACE, "car_menu_row2_ready mode=11", process)
    assert_ordered(
        lines,
        [
            "main_interface_dropdown_action FUN_0044a6e0 active=2 selector=2 state=4",
            "main_interface_dropdown_accept row=2 menu=0",
            "main_interface_dropdown_close FUN_0044ac00 restore=FUN_0044ac50 control=1 arg=2",
            "panel_close FUN_00406e20 flags=0 mode=11",
            "main_interface_menu_select FUN_0040b450 row=2 menu=0",
            "main_interface_menu_case case=0 target=FUN_00453970 row=2",
            "car_menu_dispatch FUN_00453970 row=2 word6dc7e0=0 copy69c994=0",
            "car_menu_case case=2 target=FUN_00458c60",
        ],
    )


def test_main_interface_dropdown_escape_cancels_without_selection(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)

    post_key(hwnd, WM_KEYDOWN, 0x1B)
    wait_for_trace(TRACE, "panel_key_match index=12 type=24 key=16411", process)
    post_key(hwnd, WM_KEYUP, 0x1B)
    lines = wait_for_trace(TRACE, "main_interface_menu_select FUN_0040b450 row=-1 menu=0 cancel=1", process)
    assert any("bitmap4082b0_bitblt direction=capture x=0 y=0 width=640 height=460" in ln for ln in lines), (
        "panel open did not capture the real memory-device bitmap"
    )
    assert_ordered(
        lines,
        [
            "main_interface_dropdown_action FUN_0044a6e0 active=12 selector=24 state=0",
            "main_interface_dropdown_key type=24 highlight=-1",
            "main_interface_dropdown_close FUN_0044ac00 restore=FUN_0044ac50 control=1 arg=2",
            "panel_close FUN_00406e20 flags=0 mode=11",
            "bitmap4082b0_bitblt direction=restore x=0 y=0 width=640 height=460",
            "bitmap4082b0_delete_dc",
            "window_blit_getdc4f8630",
            "palette_select411de0",
            "palette_realize411de0",
            "race_message_present52e910 x=0 y=0 width=640 height=459 genuine=FUN_004f8630",
            "window_blit_releasedc4f8630",
            "main_interface_menu_select FUN_0040b450 row=-1 menu=0 cancel=1",
        ],
    )


def test_main_interface_dropdown_close_redraws_origin_icon_through_window_blit(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)

    post_key(hwnd, WM_KEYDOWN, 0x1B)
    wait_for_trace(TRACE, "panel_key_match index=12 type=24 key=16411", process)
    post_key(hwnd, WM_KEYUP, 0x1B)
    lines = wait_for_trace(TRACE, "main_interface_menu_select FUN_0040b450 row=-1 menu=0 cancel=1", process)
    assert_ordered(
        lines,
        [
            "main_interface_dropdown_close FUN_0044ac00 restore=FUN_0044ac50 control=1 arg=2",
            "panel_close FUN_00406e20 flags=0 mode=11",
            "race_message_present52e910 x=0 y=0 width=640 height=459 genuine=FUN_004f8630",
            "control_icon44ac50 index=1 metadata=0 sprite=1 x=490 y=152 source=active pressed=0",
            "race_message_present52e910 x=490 y=152 width=60 height=44 genuine=FUN_004f8630",
            "main_interface_menu_select FUN_0040b450 row=-1 menu=0 cancel=1",
        ],
    )


def test_main_interface_dropdown_keyboard_down_enter_selects_row(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)

    post_key(hwnd, WM_KEYDOWN, 0x28)
    wait_for_trace(TRACE, "panel_key_match index=9 type=22 key=16424", process)
    post_key(hwnd, WM_KEYUP, 0x28)
    lines = wait_for_trace(TRACE, "main_interface_dropdown_row_redraw row=0 arg=1 controlled=1", process)
    assert_ordered(
        lines,
        [
            "main_interface_dropdown_action FUN_0044a6e0 active=9 selector=22 state=0",
            "main_interface_dropdown_key type=22 highlight=0",
            "main_interface_dropdown_row_redraw row=0 arg=1 controlled=1",
        ],
    )

    post_key(hwnd, WM_KEYDOWN, 0x0D)
    wait_for_trace(TRACE, "panel_key_match index=10 type=23 key=16397", process)
    post_key(hwnd, WM_KEYUP, 0x0D)
    lines = wait_for_trace(TRACE, "car_internals_ready mode=11", process)
    assert_ordered(
        lines,
        [
            "main_interface_dropdown_key type=23 highlight=0",
            "main_interface_dropdown_accept row=0 menu=0",
            "main_interface_menu_select FUN_0040b450 row=0 menu=0",
            "main_interface_menu_case case=0 target=FUN_00453970 row=0",
            "car_menu_case case=0 target=FUN_00453c40",
        ],
    )


def test_main_interface_car_menu_row_dispatches_second_level(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 204)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=0 highlight=0", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 204)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 204)
    lines = wait_for_trace(TRACE, "car_internals_ready mode=11", process)
    assert_ordered(
        lines,
        [
            "main_interface_menu_select FUN_0040b450 row=0 menu=0",
            "main_interface_menu_case case=0 target=FUN_00453970 row=0",
            "car_menu_dispatch FUN_00453970 row=0 word6dc7e0=0 copy69c994=0",
            "car_menu_case case=0 target=FUN_00453c40",
            "car_internals_prelude FUN_00453c40",
        ],
    )


def test_main_interface_dropdown_outside_click_cancels(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)

    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 400)
    post_mouse(hwnd, WM_LBUTTONUP, 100, 400)
    lines = wait_for_trace(TRACE, "main_interface_menu_select FUN_0040b450 row=-1 menu=0 cancel=1", process)
    assert_ordered(
        lines,
        [
            "main_interface_dropdown_press state=5 highlight=-1",
            "main_interface_dropdown_close FUN_0044ac00",
            "main_interface_menu_select FUN_0040b450 row=-1 menu=0 cancel=1",
        ],
    )


def test_car_internals_entry_prelude(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 204)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=0 highlight=0", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 204)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 204)
    lines = wait_for_trace(TRACE, "car_internals_ready mode=11", process)
    assert_ordered(
        lines,
        [
            "car_menu_case case=0 target=FUN_00453c40",
            "car_internals_prelude FUN_00453c40",
            "car_internals_copy index=0 size=5280 source_offset=52736 controlled=1",
            "car_internals_copy index=1 size=2560 source_offset=58080 controlled=1",
            "car_internals_copy index=2 size=768 source_base=6f7378 source_offset=36960 controlled=1",
            "car_internals_state copy6dc704=0 word645d02=0 out69c998=0",
            "car_internals_copy index=3 size=5280 source_offset=47520 controlled=1",
            "car_internals_copy index=4 size=10560 source_base=6f7378 source_offset=15840 controlled=1",
            "car_internals_copy index=5 size=5280 source_base=6f7378 source_offset=26400 controlled=1",
            "car_internals_table FUN_00453b20",
            "car_internals_part index=0 record_offset=0 lookup=FUN_00456dc0 value=2 genuine=1",
            "car_internals_part index=7 record_offset=36960 lookup=FUN_00456dc0 value=2 genuine=1",
            "car_internals_part_final index=8 record_offset=42240 stat=10 lookup=FUN_00456dc0 value=6 genuine=1",
            "car_internals_entry FUN_00453db0 word645d02=0",
        ],
    )


def test_car_internals_control_population(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 204)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=0 highlight=0", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 204)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 204)
    lines = wait_for_trace(TRACE, "car_internals_ready mode=11", process)
    assert_ordered(
        lines,
        [
            "car_internals_entry FUN_00453db0 word645d02=0",
            "car_internals_cursor wait=1 controlled=1",
            "car_internals_init FUN_0044e0e0 draw=FUN_004544d0 action=FUN_00455820 fallback=FUN_0040bd00",
            "control_init count=1 active=9999 mode=11",
            "car_internals_create index=1 key=108 x=570 y=359 image=-9",
            "car_internals_plansresource resource=0x19e7 result=5",
            "car_internals_create index=2 key=112 x=480 y=425 image=0",
            "car_internals_control_flag FUN_00450010 index=2",
            "car_internals_create index=3 key=16397 x=570 y=409 image=-7",
            "car_internals_create index=4 key=32 x=146 y=425 image=0 flags=2",
            "car_internals_create index=5 key=57 x=468 y=334 image=1",
            "car_internals_create index=13 key=53 x=523 y=88 image=17",
            "car_internals_create index=14 key=48 x=570 y=259 image=19",
            "car_internals_control_flag FUN_00450010 index=14",
            "car_internals_create index=15 key=0 x=67 y=58 image=87 flags=32768",
            "car_internals_create index=16 key=108 x=570 y=309 image=-11",
            "car_internals_finish FUN_004508f0 y=21 flags=0",
            "control_setup4508f0_icon slot=0 id=201 x=0 y=21 state=0 mode=1 flags=4",
            "control_setup4508f0_icon slot=9 id=242 x=180 y=21 state=82 mode=83 flags=4",
            "control_setup4508f0_complete icons=10 hit=9999",
            "car_internals_activate FUN_0044ea90 arg=0",
            "control_cursor509e50 resource=0x7f02 result=1",
            "control_refresh_tail timer_flags=4 present=full",
            "control_cursor509e50 resource=0x7f00 result=1",
            "notification_finalize FUN_004e06a0 arg=22",
            "notification_finalize_gate wordbit3=0 skipped=1",
            "car_internals_finalize FUN_004e06a0 arg=22",
            "car_internals_ready mode=11",
        ],
    )


def test_car_internals_back_returns_to_main_interface(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 204)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=0 highlight=0", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 204)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 204)
    wait_for_trace(TRACE, "car_internals_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 600, 420)
    post_mouse(hwnd, WM_LBUTTONDOWN, 600, 420)
    post_mouse(hwnd, WM_LBUTTONUP, 600, 420)
    lines = wait_for_trace_count(TRACE, "main_interface_ready mode=11", 2, process)
    assert_ordered(
        lines,
        [
            "car_internals_action FUN_00455820 active=3",
            "car_internals_back FUN_00453950 write645d02=0 target=FUN_0040b0a0",
            "main_interface_entry FUN_0040b0a0",
            "main_interface_ready mode=11",
        ],
    )


def test_car_internals_team_switch_panel_entry(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 204)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=0 highlight=0", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 204)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 204)
    wait_for_trace(TRACE, "car_internals_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 600, 370)
    post_mouse(hwnd, WM_LBUTTONDOWN, 600, 370)
    post_mouse(hwnd, WM_LBUTTONUP, 600, 370)
    lines = wait_for_trace(TRACE, "car_internals_teamswitch_ready mode=10", process)
    assert_ordered(
        lines,
        [
            "car_internals_action FUN_00455820 active=1",
            "car_internals_teamswitch FUN_0045ebd0",
            "car_internals_teamswitch_titleresource resource=0x1ac2 result=25",
            "car_internals_teamswitch_panel FUN_00405b30 x=320 y=384 draw=FUN_0045ed60 action=FUN_0045efe0",
            "panel_open FUN_00405b30 width=320 height=384 flags=0 left=160 top=50 mode=10 selector=9999",
            "car_internals_teamswitch_row team=0 row=0 key=49 type=4 left=178 top=100 right=462 bottom=118",
            "car_internals_teamswitch_remap team=0 row=0 copy69c994=0",
            "car_internals_teamswitch_row team=13 row=13 key=121 type=4 left=178 top=334 right=462 bottom=352",
            "panel_finalize FUN_00406770 arg=0",
            "panel_finalize_mode byte6e8ef0=11",
            "panel_finalize_layout skipped flags=0x34",
            "panel_finalize_mode byte6e8ef0=10",
            "car_internals_teamswitch_draw FUN_0045ed60 controlled=1",
            "panel_redraw index=0 state=4 controlled=1",
            "panel_redraw index=15 state=4 controlled=1",
            "panel_finalize_dispatch FUN_004079d0 arg=5 mode=5 callbacks=none",
            "panel_finalize_present FUN_0044d670 x=0 y=0 width=640 height=459",
            "car_internals_teamswitch_finish FUN_00406770 arg=0",
            "car_internals_teamswitch_ready mode=10",
        ],
    )
    assert any("panel_open FUN_00405b30 width=320 height=384 flags=0 left=160 top=50 mode=10 selector=9999 title=CAR DESIGNS FOR ALL TEAMS" in line for line in lines), lines
    assert any("panel_standard_resource FUN_00405c90 resource=0x12f0 result=2" in line for line in lines), lines
    assert any("panel_standard_resource FUN_00405c90 resource=0x12f1 result=6" in line for line in lines), lines
    assert any("panel_standard_buttons FUN_00405c90 mode=2 first=0 second=1" in line for line in lines), lines


def test_car_internals_team_switch_selects_team(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 204)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=0 highlight=0", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 204)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 204)
    wait_for_trace(TRACE, "car_internals_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 600, 370)
    post_mouse(hwnd, WM_LBUTTONDOWN, 600, 370)
    post_mouse(hwnd, WM_LBUTTONUP, 600, 370)
    lines = wait_for_trace(TRACE, "car_internals_teamswitch_finish FUN_00406770 arg=0", process)
    assert any("car_internals_teamswitch_ready mode=10" in line for line in lines)

    post_mouse(hwnd, WM_MOUSEMOVE, 200, 125)
    post_mouse(hwnd, WM_LBUTTONDOWN, 200, 125)
    post_mouse(hwnd, WM_LBUTTONUP, 200, 125)
    lines = wait_for_trace(TRACE, "car_internals_teamswitch_highlight row=1 copy69c994=1", process)
    assert_ordered(
        lines,
        [
            "car_internals_teamswitch_highlight_redraw row=0 arg=1",
            "car_internals_teamswitch_highlight_redraw row=1 arg=1",
            "car_internals_teamswitch_highlight row=1 copy69c994=1",
        ],
    )

    post_mouse(hwnd, WM_MOUSEMOVE, 430, 400)
    post_mouse(hwnd, WM_LBUTTONDOWN, 430, 400)
    post_mouse(hwnd, WM_LBUTTONUP, 430, 400)
    lines = wait_for_trace(TRACE, "car_internals_teamswitch_refresh FUN_00453b20", process)
    assert_ordered(
        lines,
        [
            "car_internals_teamswitch_action FUN_0045efe0 selector=0",
            "car_internals_teamswitch_accept row=1 team=1",
            "car_internals_teamswitch_close FUN_00406e20 mode=11",
            "car_internals_teamswitch_refresh FUN_00453b20",
        ],
    )


def test_car_internals_team_switch_cancel_restores_team(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 204)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=0 highlight=0", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 204)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 204)
    wait_for_trace(TRACE, "car_internals_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 600, 370)
    post_mouse(hwnd, WM_LBUTTONDOWN, 600, 370)
    post_mouse(hwnd, WM_LBUTTONUP, 600, 370)
    wait_for_trace(TRACE, "car_internals_teamswitch_ready mode=10", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 200, 125)
    post_mouse(hwnd, WM_LBUTTONDOWN, 200, 125)
    post_mouse(hwnd, WM_LBUTTONUP, 200, 125)
    wait_for_trace(TRACE, "car_internals_teamswitch_highlight row=1 copy69c994=1", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 350, 400)
    post_mouse(hwnd, WM_LBUTTONDOWN, 350, 400)
    post_mouse(hwnd, WM_LBUTTONUP, 350, 400)
    lines = wait_for_trace(TRACE, "car_internals_teamswitch_close FUN_00406e20 mode=11", process)
    assert_ordered(
        lines,
        [
            "car_internals_teamswitch_action FUN_0045efe0 selector=1 cancel_button=1",
            "car_internals_teamswitch_cancel restore69c994=0",
            "car_internals_teamswitch_close FUN_00406e20 mode=11",
        ],
    )
    assert not any("car_internals_teamswitch_refresh" in line for line in lines[-8:])


def test_car_internals_part_detail_option_rows(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 204)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=0 highlight=0", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 204)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 204)
    wait_for_trace(TRACE, "car_internals_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 345)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 345)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 345)
    lines = wait_for_trace(TRACE, "car_internals_part_detail_ready mode=10", process)
    assert_ordered(
        lines,
        [
            "car_internals_part_detail_value FUN_00456dc0 value=2 genuine=1",
            "car_internals_part_detail_highlight index=0 write6909e0=0",
            "car_internals_part_detail_option_row option=0 index=3 value=0 type=10 left=182 top=88 right=248 bottom=156",
            "car_internals_part_detail_option_row option=1 index=4 value=1 type=10 left=251 top=88 right=317 bottom=156",
            "car_internals_part_detail_option_row option=2 index=5 value=2 type=10 left=320 top=88 right=386 bottom=156",
            "car_internals_part_detail_rows_complete count=3",
        ],
    )


def test_car_internals_part_detail_option_row_click(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 204)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=0 highlight=0", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 204)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 204)
    wait_for_trace(TRACE, "car_internals_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 345)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 345)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 345)
    wait_for_trace(TRACE, "car_internals_part_detail_ready mode=10", process)

    # With genuine career state only options 0/1/2 carry non-sentinel matrix
    # bytes, so three rows exist at control indices 3/4/5. Option 0 sits at
    # x 182..248, y 88..156; clicking it scans value zero back to option zero,
    # matching the entry highlight and producing the unchanged path.
    post_mouse(hwnd, WM_MOUSEMOVE, 190, 100)
    lines = wait_for_trace(TRACE, "car_internals_part_detail_row_input selector=3 state=1", process)
    assert_ordered(
        lines,
        [
            "car_internals_part_detail_row_input selector=3 state=1",
            "car_internals_part_detail_row_redraw FUN_0045b1e0 index=2 arg=1 controlled=1",
        ],
    )

    post_mouse(hwnd, WM_LBUTTONDOWN, 190, 100)
    lines = wait_for_trace(TRACE, "car_internals_part_detail_row_scan match=0 current=0 unchanged=1", process)
    assert_ordered(
        lines,
        [
            "car_internals_part_detail_row_input selector=3 state=5",
            "car_internals_part_detail_row_redraw FUN_0045b1e0 index=2 arg=1 controlled=1",
            "car_internals_part_detail_row_scan match=0 current=0 unchanged=1",
        ],
    )


def test_car_internals_part_detail_accept_closes_and_refreshes(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 204)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=0 highlight=0", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 204)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 204)
    wait_for_trace(TRACE, "car_internals_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 345)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 345)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 345)
    wait_for_trace(TRACE, "car_internals_part_detail_ready mode=10", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 430, 397)
    post_mouse(hwnd, WM_LBUTTONDOWN, 430, 397)
    post_mouse(hwnd, WM_LBUTTONUP, 430, 397)
    lines = wait_for_trace(TRACE, "car_internals_part_detail_accept_done FUN_0040d630 arg=1 controlled=1", process)
    assert_ordered(
        lines,
        [
            "car_internals_part_detail_action FUN_0045ad50 selector=0 accept_button=1",
            "car_internals_part_detail_close FUN_00406e20 arg=0 mode=11",
            "car_internals_part_detail_accept_value highlight=0 byte=0",
            "car_internals_part_detail_fit FUN_0045bae0 team=0 car=0 stat=0 value=0 controlled=1 result=0",
            "car_internals_part_detail_accept_done FUN_0040d630 arg=1 controlled=1",
        ],
    )


def test_car_menu_row2_entry_prelude(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 236)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=2 highlight=2", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 236)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 236)
    lines = wait_for_trace(TRACE, "car_menu_row2_populate_entry FUN_00458d90", process)
    assert_ordered(
        lines,
        [
            "car_menu_case case=2 target=FUN_00458c60",
            "car_menu_row2_prelude FUN_00458c60",
            "car_menu_row2_state copy6dc704=",
            "car_menu_row2_copy index=0 size=52800 source_base=6e8ed0 source_offset=0 controlled=1",
            "car_menu_row2_copy index=1 size=7040 source_base=6f7344 source_offset=15000 controlled=1",
            "car_menu_row2_copy index=2 size=768 source_base=6f7378 source_offset=36960 controlled=1",
            "car_menu_row2_copy index=3 size=10560 source_base=6f7378 source_offset=15840 controlled=1",
            "car_menu_row2_mode write69c998=0",
            "car_menu_row2_populate_entry FUN_00458d90",
        ],
    )


def test_car_menu_row3_entry_prelude(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 252)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=3 highlight=3", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 252)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 252)
    lines = wait_for_trace(TRACE, "car_menu_row3_populate_entry FUN_0046a260", process)
    assert_ordered(
        lines,
        [
            "car_menu_case case=3 write589fdc=0 target=FUN_0046a170",
            "car_menu_row3_prelude FUN_0046a170",
            "car_menu_row3_mode write69c998=0",
            "car_menu_row3_copy index=0 size=36960 source_base=6e8ed0 source_offset=0 controlled=1",
            "car_menu_row3_copy index=1 size=5280 source_base=6e8ed0 source_offset=31680 controlled=1",
            "car_menu_row3_copy index=2 size=300 source_base=6f7378 source_offset=31680 controlled=1",
            "car_menu_row3_copy index=3 size=768 source_base=6f7378 source_offset=36960 controlled=1",
            "car_menu_row3_copy index=4 size=1440 source_base=6e8ed0 source_offset=36960 controlled=1",
            "car_menu_row3_populate_entry FUN_0046a260",
        ],
    )


def test_car_menu_row3_entry_population(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 252)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=3 highlight=3", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 252)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 252)
    lines = wait_for_trace(TRACE, "car_menu_row3_ready mode=11", process)
    assert_ordered(
        lines,
        [
            "car_menu_case case=3 write589fdc=0 target=FUN_0046a170",
            "car_menu_row3_prelude FUN_0046a170",
            "car_menu_row3_populate_entry FUN_0046a260",
            "car_menu_row3_init FUN_0044e0e0 draw=FUN_0046ac90 action=FUN_0046b130 fallback=FUN_0040bd00",
            "car_menu_row3_create index=1 key=16397 x=570 y=409 image=1",
            "car_menu_row3_create index=2 key=115 x=570 y=359 image=5",
            "car_menu_row3_create index=3 key=108 x=570 y=309 image=3",
            "car_menu_row3_create index=4 key=32 x=146 y=425 flags=2",
            "car_menu_row3_create index=5 key=99 x=570 y=259 image=7",
            "car_menu_row3_create index=6 key=116 x=570 y=159 image=9",
            "car_menu_row3_create index=7 key=116 x=570 y=209 image=13",
            "car_menu_row3_create index=8 key=97 x=500 y=409 image=11",
            "car_menu_row3_control_flag FUN_00450010",
            "car_menu_row3_stat sprintf table=6b47aa value=7",
            "car_menu_row3_create index=9 key=16422 x=74 y=140 flags=8",
            "car_menu_row3_create index=10 key=16424 x=54 y=140 flags=16",
            "car_menu_row3_statrow index=11 left=19 top=140 right=53 bottom=160 text=7",
            "car_menu_row3_controlmeta index=11 value=4",
            "car_menu_row3_rowhelper FUN_0044e980 id=3 x=105 y=102 width=101 height=60 index=12 type=9",
            "car_menu_row3_stat sprintf table=6b4796 value=55",
            "car_menu_row3_create index=13 key=16422 x=168 y=199 flags=8",
            "car_menu_row3_create index=14 key=16424 x=148 y=199 flags=16",
            "car_menu_row3_statrow index=15 left=148 top=220 right=188 bottom=238 text=55",
            "car_menu_row3_controlmeta index=15 value=13",
            "car_menu_row3_rowhelper FUN_0044e980 id=14 x=197 y=185 width=65 height=65 index=16 type=9",
            "car_menu_row3_stat sprintf table=6b4798 value=62",
            "car_menu_row3_create index=17 key=16422 x=347 y=199 flags=8",
            "car_menu_row3_create index=18 key=16424 x=327 y=199 flags=16",
            "car_menu_row3_statrow index=19 left=327 top=220 right=365 bottom=238 text=62",
            "car_menu_row3_controlmeta index=19 value=23",
            "car_menu_row3_rowhelper FUN_0044e980 id=24 x=377 y=185 width=60 height=60 index=20 type=9",
            "car_menu_row3_rowhelper FUN_0044e980 id=32 x=449 y=262 width=90 height=90 index=21 type=9",
            "car_menu_row3_rowhelper FUN_0044e980 id=35 x=32 y=357 width=509 height=21 index=24 type=9",
            "car_menu_row3_rowhelper FUN_0044e980 id=52 x=6 y=180 width=20 height=164 index=27 type=9",
            "car_menu_row3_stat sprintf table=6b47f6 value=0",
            "car_menu_row3_statrow index=32 left=184 top=327 right=231 bottom=347 text=0",
            "car_menu_row3_controlmeta index=32 value=42",
            "car_menu_row3_image index=33 x=67 y=57 image=87 flags=32768",
            "car_menu_row3_strip index=34 x=505 y=63 flags=32",
            "car_menu_row3_strip index=35 x=505 y=134 flags=32",
            "car_menu_row3_strip index=36 x=376 y=63 flags=32",
            "car_menu_row3_strip index=37 x=376 y=134 flags=32",
            "car_menu_row3_helper FUN_0046aad0 controlled=1",
            "car_menu_row3_finish FUN_004508f0 y=21 flags=0",
            "control_setup4508f0_icon slot=0 id=201 x=0 y=21 state=0 mode=1 flags=4",
            "control_setup4508f0_icon slot=9 id=242 x=180 y=21 state=82 mode=83 flags=4",
            "control_setup4508f0_complete icons=10 hit=9999",
            "car_menu_row3_activate FUN_0044ead0 arg=0",
            "control_redraw index=0 type=4 flags=4 sprite=0 image=0",
            "control_refresh_tail timer_flags=4 present=full",
            "car_menu_row3_ready mode=11",
        ],
    )


def test_car_menu_row5_entry_population(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 284)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=5 highlight=5", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 284)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 284)
    lines = wait_for_trace(TRACE, "car_menu_row5_ready mode=11", process)
    assert_ordered(
        lines,
        [
            "car_menu_case case=5 target=FUN_004601a0",
            "car_menu_row5_prelude FUN_004601a0",
            "car_menu_row5_copy index=0 size=21120 source_base=6dc704 controlled=1",
            "car_menu_row5_copy index=1 size=50700 source_base=6f7344 source_offset=0 controlled=1",
            "car_menu_row5_copy index=2 size=400 source_base=6f7344 source_offset=50700 controlled=1",
            "car_menu_row5_init FUN_0044e0e0 draw=FUN_00460350 action=FUN_00460720 fallback=FUN_0040bd00",
            "car_menu_row5_create index=1 key=16397 x=570 y=409 image=1",
            "car_menu_row5_create index=2 key=99 x=360 y=409 image=5",
            "car_menu_row5_create index=3 key=115 x=290 y=409 image=7",
            "car_menu_row5_row index=4 id=0 x=210 y=92 image=89 byte=0",
            "car_menu_row5_row index=5 id=1 x=210 y=112 image=89 byte=0",
            "car_menu_row5_row index=6 id=2 x=210 y=132 image=89 byte=0",
            "car_menu_row5_row index=7 id=3 x=210 y=152 image=89 byte=0",
            "car_menu_row5_row index=8 id=4 x=210 y=172 image=89 byte=0",
            "car_menu_row5_row index=9 id=5 x=210 y=192 image=89 byte=0",
            "car_menu_row5_finish FUN_004508f0 y=21 flags=0",
            "control_setup4508f0_icon slot=0 id=201 x=0 y=21 state=0 mode=1 flags=4",
            "control_setup4508f0_icon slot=9 id=242 x=180 y=21 state=82 mode=83 flags=4",
            "control_setup4508f0_complete icons=10 hit=9999",
            "car_menu_row5_activate FUN_0044ead0 arg=0",
            "control_redraw index=0 type=4 flags=4 sprite=0 image=0",
            "control_refresh_tail timer_flags=4 present=full",
            "notification_finalize FUN_004e06a0 arg=29",
            "notification_finalize_gate wordbit3=0 skipped=1",
            "car_menu_row5_finalize FUN_004e06a0 arg=29",
            "car_menu_row5_ready mode=11",
        ],
    )


def test_car_menu_row6_entry_prelude(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 300)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=6 highlight=6", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 300)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 300)
    lines = wait_for_trace(TRACE, "car_menu_row6_populate_entry FUN_00461900", process)
    assert_ordered(
        lines,
        [
            "car_menu_case case=6 target=FUN_004618a0",
            "car_menu_row6_prelude FUN_004618a0",
            "car_menu_row6_mode write69c994=0 write69c998=9",
            "car_menu_row6_copy index=0 size=31680 source_base=6e8ed0 source_offset=0 controlled=1",
            "car_menu_row6_copy index=1 size=2560 source_base=6f7344 source_offset=0 controlled=1",
            "car_menu_row6_populate_entry FUN_00461900",
        ],
    )


def test_car_menu_row6_entry_population(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 300)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=6 highlight=6", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 300)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 300)
    lines = wait_for_trace(TRACE, "car_menu_row6_ready mode=11", process)
    assert_ordered(
        lines,
        [
            "car_menu_case case=6 target=FUN_004618a0",
            "car_menu_row6_prelude FUN_004618a0",
            "car_menu_row6_populate_entry FUN_00461900",
            "car_menu_row6_init FUN_0044e0e0 draw=FUN_00461b80 action=FUN_00462210 fallback=FUN_0040bd00",
            "car_menu_row6_create index=1 key=16397 x=570 y=409 image=1",
            "car_menu_row6_create index=2 key=16423 x=500 y=409 image=9",
            "car_menu_row6_create index=3 key=61 x=243 y=80 flags=8",
            "car_menu_row6_create index=4 key=45 x=223 y=80 flags=16",
            "car_menu_row6_pair row=0 key=49 x=270 y=142 flags=8",
            "car_menu_row6_pair row=0 key=113 x=250 y=142 flags=16",
            "car_menu_row6_rowhelper FUN_0044e980 id=0 x=120 y=143 width=130 height=16 index=7 type=9",
            "car_menu_row6_pair row=1 key=50 x=270 y=162 flags=8",
            "car_menu_row6_pair row=1 key=119 x=250 y=162 flags=16",
            "car_menu_row6_rowhelper FUN_0044e980 id=1 x=120 y=163 width=130 height=16 index=10 type=9",
            "car_menu_row6_pair row=2 key=51 x=270 y=182 flags=8",
            "car_menu_row6_pair row=2 key=101 x=250 y=182 flags=16",
            "car_menu_row6_rowhelper FUN_0044e980 id=2 x=120 y=183 width=130 height=16 index=13 type=9",
            "car_menu_row6_pair row=3 key=52 x=270 y=202 flags=8",
            "car_menu_row6_pair row=3 key=114 x=250 y=202 flags=16",
            "car_menu_row6_rowhelper FUN_0044e980 id=3 x=120 y=203 width=130 height=16 index=16 type=9",
            "car_menu_row6_pair row=4 key=53 x=270 y=222 flags=8",
            "car_menu_row6_pair row=4 key=116 x=250 y=222 flags=16",
            "car_menu_row6_rowhelper FUN_0044e980 id=4 x=120 y=223 width=130 height=16 index=19 type=9",
            "car_menu_row6_pair row=5 key=54 x=270 y=242 flags=8",
            "car_menu_row6_pair row=5 key=121 x=250 y=242 flags=16",
            "car_menu_row6_rowhelper FUN_0044e980 id=5 x=120 y=243 width=130 height=16 index=22 type=9",
            "car_menu_row6_pair row=6 key=55 x=270 y=262 flags=8",
            "car_menu_row6_pair row=6 key=117 x=250 y=262 flags=16",
            "car_menu_row6_rowhelper FUN_0044e980 id=6 x=120 y=263 width=130 height=16 index=25 type=9",
            "car_menu_row6_pair row=7 key=56 x=270 y=282 flags=8",
            "car_menu_row6_pair row=7 key=105 x=250 y=282 flags=16",
            "car_menu_row6_rowhelper FUN_0044e980 id=7 x=120 y=283 width=130 height=16 index=28 type=9",
            "car_menu_row6_finish FUN_004508f0 y=21 flags=0",
            "control_setup4508f0_icon slot=0 id=201 x=0 y=21 state=0 mode=1 flags=4",
            "control_setup4508f0_icon slot=9 id=242 x=180 y=21 state=82 mode=83 flags=4",
            "control_setup4508f0_complete icons=10 hit=9999",
            "car_menu_row6_activate FUN_0044ead0 arg=0",
            "control_redraw index=0 type=4 flags=4 sprite=0 image=0",
            "control_refresh_tail timer_flags=4 present=full",
            "notification_finalize FUN_004e06a0 arg=41",
            "notification_finalize_gate wordbit3=0 skipped=1",
            "car_menu_row6_finalize FUN_004e06a0 arg=41",
            "car_menu_row6_ready mode=11",
        ],
    )


def test_car_menu_row2_entry_population(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 236)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=2 highlight=2", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 236)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 236)
    lines = wait_for_trace(TRACE, "car_menu_row2_ready mode=11", process)
    assert_ordered(
        lines,
        [
            "car_menu_case case=2 target=FUN_00458c60",
            "car_menu_row2_prelude FUN_00458c60",
            "car_menu_row2_populate_entry FUN_00458d90",
            "car_menu_row2_init FUN_0044e0e0 draw=FUN_00459110 action=FUN_00459890 fallback=FUN_0040bd00",
            "car_menu_row2_create index=1 key=108 x=570 y=359 image=-9",
            "car_menu_row2_plansresource resource=0x19e7 result=5",
            "car_menu_row2_create index=2 key=112 x=480 y=425 image=0",
            "car_menu_row2_control_flag FUN_00450010 index=2",
            "car_menu_row2_create index=3 key=16397 x=570 y=409 image=-7",
            "car_menu_row2_create index=4 key=32 x=146 y=425 image=0 flags=2",
            "car_menu_row2_grid row=0 key=49 x=135 y=119 image=1",
            "car_menu_row2_grid_flag FUN_00450010 index=5",
            "car_menu_row2_grid row=1 key=50 x=300 y=119 image=3",
            "car_menu_row2_grid_flag FUN_00450010 index=6",
            "car_menu_row2_grid row=2 key=51 x=465 y=119 image=5",
            "car_menu_row2_grid_flag FUN_00450010 index=7",
            "car_menu_row2_grid row=3 key=52 x=135 y=215 image=7",
            "car_menu_row2_grid_flag FUN_00450010 index=8",
            "car_menu_row2_grid row=4 key=53 x=300 y=215 image=9",
            "car_menu_row2_grid_flag FUN_00450010 index=9",
            "car_menu_row2_grid row=5 key=54 x=465 y=215 image=11",
            "car_menu_row2_grid_flag FUN_00450010 index=10",
            "car_menu_row2_grid row=6 key=55 x=135 y=310 image=13",
            "car_menu_row2_grid_flag FUN_00450010 index=11",
            "car_menu_row2_grid row=7 key=56 x=300 y=310 image=15",
            "car_menu_row2_grid_flag FUN_00450010 index=12",
            "car_menu_row2_grid row=8 key=57 x=465 y=310 image=17",
            "car_menu_row2_grid_flag FUN_00450010 index=13",
            "car_menu_row2_finish FUN_004508f0 y=21 flags=0",
            "control_setup4508f0_icon slot=0 id=201 x=0 y=21 state=0 mode=1 flags=4",
            "control_setup4508f0_icon slot=9 id=242 x=180 y=21 state=82 mode=83 flags=4",
            "control_setup4508f0_complete icons=10 hit=10",
            "car_menu_row2_activate FUN_0044ead0 arg=0",
            "control_redraw index=0 type=4 flags=4 sprite=0 image=0",
            "control_refresh_tail timer_flags=4 present=full",
            "notification_finalize FUN_004e06a0 arg=24",
            "notification_finalize_gate wordbit3=0 skipped=1",
            "car_menu_row2_finalize FUN_004e06a0 arg=24",
            "car_menu_row2_ready mode=11",
        ],
    )


def test_car_externals_team_switch_panel_entry(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 220)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=1 highlight=1", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 220)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 220)
    wait_for_trace(TRACE, "car_externals_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 600, 370)
    post_mouse(hwnd, WM_LBUTTONDOWN, 600, 370)
    post_mouse(hwnd, WM_LBUTTONUP, 600, 370)
    lines = wait_for_trace(TRACE, "car_internals_teamswitch_finish FUN_00406770 arg=0", process)
    assert_ordered(
        lines,
        [
            "car_externals_action FUN_004585a0 active=1",
            "car_externals_teamswitch target=FUN_0045ebd0",
            "car_internals_teamswitch FUN_0045ebd0",
            "car_internals_teamswitch_finish FUN_00406770 arg=0",
        ],
    )


def test_car_externals_back_returns_to_main_interface(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 220)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=1 highlight=1", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 220)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 220)
    wait_for_trace(TRACE, "car_externals_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 600, 419)
    post_mouse(hwnd, WM_LBUTTONDOWN, 600, 419)
    post_mouse(hwnd, WM_LBUTTONUP, 600, 419)
    lines = wait_for_trace_count(TRACE, "main_interface_ready mode=11", 2, process)
    assert_ordered(
        lines,
        [
            "car_externals_action FUN_004585a0 active=3",
            "car_externals_back_teardown FUN_0042cbf0 file=mbex.edy bytes=15840 result=1",
            "car_externals_back FUN_00453950 write645d02=0 target=FUN_0040b0a0",
            "main_interface_entry FUN_0040b0a0",
            "main_interface_ready mode=11",
        ],
    )


def test_team_menu_row0_dispatch(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    # Open the team-menu dropdown (toolbar control at x=565 y=30).
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 50)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 50)
    lines = wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    dropdown = [l for l in lines if "dropdown_ready" in l][-1]
    with open('build/team_dropdown_pos.txt', 'w') as f:
        f.write(dropdown)
    post_mouse(hwnd, WM_MOUSEMOVE, 570, 90)
    post_mouse(hwnd, WM_LBUTTONDOWN, 570, 90)
    post_mouse(hwnd, WM_LBUTTONUP, 570, 90)
    lines = wait_for_trace(TRACE, "team_menu_ready mode=11", process)
    assert_ordered(
        lines,
        [
            "main_interface_menu_select FUN_0040b450 row=0 menu=1",
            "team_menu_dispatch FUN_00412a50 row=0",
            "team_menu_prelude write6dd4f8=11 copy6dc704=0",
            "team_menu_file file=persbutt.edy dest=6dc704 offset=0 size=0x6720 result=1 genuine=FUN_00403340",
            "team_menu_entry_row0 write6e9328=4 target=FUN_0041b090",
            "team_menu_init FUN_0044e0e0 draw=FUN_0041b680 action=FUN_0041c8d0 fallback=FUN_0040bd00",
            "team_menu_labelrow row=0 index=6 x=179 y=270 flags=8",
            "team_menu_valuerow row=0 index=11 x=107 y=270 flags=16",
            "team_menu_create index=16 key=16397 x=570 y=409 image=0",
            "team_menu_create index=17 key=16411 x=570 y=359 image=9",
            "team_menu_activate FUN_0044ead0 arg=0",
            "team_menu_activation_loop FUN_0041b640",
            "team_menu_activation_statrow FUN_0041d970 index=1 arg=0 controlled=1",
            "team_menu_activation_statrow FUN_0041d970 index=5 arg=0 controlled=1",
            "team_menu_activation_loop_complete count=5",
            "team_menu_ready mode=11",
        ],
    )


def test_team_menu_staffstat_increment(boottrace_process):
    """FUN_0041c8d0 entry three: the staff-stat word at the personnel index
    times 76 plus row times two increments when below 0x32 with byte
    0x6b3d28 written, verified through repeated activation."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 50)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 50)
    wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 570, 90)
    post_mouse(hwnd, WM_LBUTTONDOWN, 570, 90)
    post_mouse(hwnd, WM_LBUTTONUP, 570, 90)
    wait_for_trace(TRACE, "team_menu_ready mode=11", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 185, 272)
    post_mouse(hwnd, WM_LBUTTONDOWN, 185, 272)
    post_mouse(hwnd, WM_LBUTTONUP, 185, 272)
    lines = wait_for_trace(TRACE, "team_menu_staffstat", process)
    assert_ordered(
        lines,
        [
            "team_menu_action FUN_0041c8d0 active=6",
            "team_menu_action_case case=3 row=4 mode=4",
            "team_menu_staffstat row=4 write6b3d28=1 value=1",
        ],
    )
    post_mouse(hwnd, WM_MOUSEMOVE, 185, 272)
    post_mouse(hwnd, WM_LBUTTONDOWN, 185, 272)
    post_mouse(hwnd, WM_LBUTTONUP, 185, 272)
    lines = wait_for_trace_count(TRACE, "team_menu_staffstat row=4 write6b3d28=1 value=2", 1, process)


def test_team_menu_staffvalue_edit_apply(boottrace_process):
    """FUN_0041c8d0 entry two: editing a stat row and clicking away commits
    the text, validates against the record value dwords and applies every
    row back into the record through the FUN_0041d550 loop, refreshing the
    row texts through the static %ld format."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 50)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 50)
    wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 570, 90)
    post_mouse(hwnd, WM_LBUTTONDOWN, 570, 90)
    post_mouse(hwnd, WM_LBUTTONUP, 570, 90)
    wait_for_trace(TRACE, "team_menu_ready mode=11", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 230, 315)
    post_mouse(hwnd, WM_LBUTTONDOWN, 230, 315)
    post_mouse(hwnd, WM_LBUTTONUP, 230, 315)
    wait_for_trace(TRACE, "type3_edit_context", process)
    post_key(hwnd, WM_KEYDOWN, ord("0"))
    wait_for_trace(TRACE, "type3_edit_key key=48", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 420, 200)
    post_mouse(hwnd, WM_LBUTTONDOWN, 420, 200)
    post_mouse(hwnd, WM_LBUTTONUP, 420, 200)
    lines = wait_for_trace(TRACE, "team_menu_staffvalue", process)
    assert_ordered(
        lines,
        [
            "team_menu_action FUN_0041c8d0 active=3",
            "team_menu_action_case case=2 row=3 apply=FUN_0041d550 target=FUN_00412b30 controlled=1",
            "team_menu_staffvalue row=4 value=0 text=0 refresh=chain controlled=1",
        ],
    )
    post_mouse(hwnd, WM_MOUSEMOVE, 230, 315)
    post_mouse(hwnd, WM_LBUTTONDOWN, 230, 315)
    post_mouse(hwnd, WM_LBUTTONUP, 230, 315)
    wait_for_trace_count(TRACE, "type3_edit_context", 2, process)
    post_key(hwnd, WM_KEYDOWN, ord("9"))
    wait_for_trace(TRACE, "type3_edit_key key=57", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 420, 200)
    post_mouse(hwnd, WM_LBUTTONDOWN, 420, 200)
    post_mouse(hwnd, WM_LBUTTONUP, 420, 200)
    lines = wait_for_trace(TRACE, "target=FUN_00428040 dialog", process)
    assert_ordered(
        lines,
        [
            "team_menu_action_case case=2 row=3 parsed=9 stored=0 target=FUN_00428040 dialog controlled=1",
        ],
    )


def test_team_menu_negotiation_decrements_stat(boottrace_process):
    """FUN_0041c8d0 entry four: after the label-row increment raises the
    row-four stat word to one, clicking the value row runs the FUN_0041de80
    aggregation - total one differs from two, so the negotiation path
    decrements the word back to zero and a second click is a noop."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 50)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 50)
    wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 570, 90)
    post_mouse(hwnd, WM_LBUTTONDOWN, 570, 90)
    post_mouse(hwnd, WM_LBUTTONUP, 570, 90)
    wait_for_trace(TRACE, "team_menu_ready mode=11", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 185, 272)
    post_mouse(hwnd, WM_LBUTTONDOWN, 185, 272)
    post_mouse(hwnd, WM_LBUTTONUP, 185, 272)
    wait_for_trace(TRACE, "team_menu_staffstat row=4 write6b3d28=1 value=1", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 110, 272)
    post_mouse(hwnd, WM_LBUTTONDOWN, 110, 272)
    post_mouse(hwnd, WM_LBUTTONUP, 110, 272)
    lines = wait_for_trace(TRACE, "team_menu_negotiate", process)
    assert_ordered(
        lines,
        [
            "team_menu_action FUN_0041c8d0 active=11",
            "team_menu_action_case case=4 row=4 word=1 total=1 target=FUN_004c1b80 costbase=100 cost1=20 cost2=80 money=572/2288",
            "team_menu_negotiate row=4 write6b3d28=1 word=0 refresh=chain controlled=1",
        ],
    )
    post_mouse(hwnd, WM_MOUSEMOVE, 110, 272)
    post_mouse(hwnd, WM_LBUTTONDOWN, 110, 272)
    post_mouse(hwnd, WM_LBUTTONUP, 110, 272)
    lines = wait_for_trace_count(TRACE, "team_menu_action_case case=4 row=4 word=0 noop=1", 1, process)


def test_team_menu_row1_mode5_staffstat_table(boottrace_process):
    """Rows one through three share the row-zero screen with mode bytes
    five through seven: entry three's increment genuinely selects the
    mode-indexed staff-stat table, verified for mode five (table one)."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 50)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 50)
    wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 570, 106)
    post_mouse(hwnd, WM_LBUTTONDOWN, 570, 106)
    post_mouse(hwnd, WM_LBUTTONUP, 570, 106)
    wait_for_trace(TRACE, "team_menu_ready mode=11", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 185, 272)
    post_mouse(hwnd, WM_LBUTTONDOWN, 185, 272)
    post_mouse(hwnd, WM_LBUTTONUP, 185, 272)
    lines = wait_for_trace(TRACE, "team_menu_staffstat", process)
    assert_ordered(
        lines,
        [
            "team_menu_entry_row1 write6e9328=5 target=FUN_0041b090",
            "team_menu_staffstat row=4 write6b3d28=1 value=1 table=1",
        ],
    )


def test_team_menu_aggregate_tracks_incremented_stat(boottrace_process):
    """FUN_0041e2a0: the entry aggregation scans all 32 personnel records
    per stat row and tracks min/max of the current words - after the
    row-zero increment raises one record's row-four word to one, the
    re-entered aggregation reports maxcur one for row four."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 50)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 50)
    wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 570, 90)
    post_mouse(hwnd, WM_LBUTTONDOWN, 570, 90)
    post_mouse(hwnd, WM_LBUTTONUP, 570, 90)
    wait_for_trace(TRACE, "team_menu_ready mode=11", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 185, 272)
    post_mouse(hwnd, WM_LBUTTONDOWN, 185, 272)
    post_mouse(hwnd, WM_LBUTTONUP, 185, 272)
    wait_for_trace(TRACE, "team_menu_staffstat row=4 write6b3d28=1 value=1", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 570, 410)
    post_mouse(hwnd, WM_LBUTTONDOWN, 570, 410)
    post_mouse(hwnd, WM_LBUTTONUP, 570, 410)
    wait_for_trace_count(TRACE, "main_interface_entry FUN_0040b0a0", 2, process)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 50)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 50)
    wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 570, 90)
    post_mouse(hwnd, WM_LBUTTONDOWN, 570, 90)
    post_mouse(hwnd, WM_LBUTTONUP, 570, 90)
    lines = wait_for_trace_count(TRACE, "team_menu_aggregate row=4", 1, process)
    assert_ordered(
        lines,
        [
            "team_menu_aggregate FUN_0041e2a0 rows=7 written=42",
            "team_menu_aggregate row=4 minmax=0 maxmax=0 mincur=0 maxcur=1",
        ],
    )


def test_probe_menu2_dropdown(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 355)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 355)
    lines = wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    print('DD:', [l[:90] for l in lines if 'dropdown_ready' in l])




def test_menu3_row2_gate_flat_routes_to_screen(boottrace_process):
    """FUN_00475820 row two: the team-record byte at +0xe0 gates the
    screen - zero in genuine first-init state, routing to FUN_00476b50
    instead of the notification dialog."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 170)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 170)
    wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 520, 240)
    post_mouse(hwnd, WM_LBUTTONDOWN, 520, 240)
    post_mouse(hwnd, WM_LBUTTONUP, 520, 240)
    lines = wait_for_trace(TRACE, "menu3_row2", process)
    assert_ordered(
        lines,
        [
            "main_interface_menu_select FUN_0040b450 row=2 menu=3",
            "menu3_dispatch FUN_00475820 row=2",
            "menu3_row2 gate=0 target=FUN_00476b50",
        ],
    )



def test_menu3_rows012_rd_screens(boottrace_process):
    """Menu-three R&D rows zero through two execute their genuine entries:
    row zero copies dword 0x6be738 (distinct from 0x6e8ed0), row one copies
    two consecutive 0x14a0-byte streams, row two performs the dead-code
    write quirk overwriting dword 0x69c994 with 0xffffffff."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    for row, needle in ((0, "menu3_row0_spinners"), (1, "menu3_row1_create key=8"), (2, "menu3_row2_create key=9")):
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 170)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 170)
        lines = wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
        dd = [l for l in lines if 'dropdown_ready' in l and 'menu=3' in l]
        parts = dd[-1].rsplit('x=', 1)[1]
        xpos = int(parts.split()[0]) + 10
        ypos = int(parts.split('y=')[1].split()[0]) + 8
        post_mouse(hwnd, WM_MOUSEMOVE, xpos, ypos + row * 16)
        post_mouse(hwnd, WM_LBUTTONDOWN, xpos, ypos + row * 16)
        post_mouse(hwnd, WM_LBUTTONUP, xpos, ypos + row * 16)
        lines = wait_for_trace(TRACE, needle, process)
    assert_ordered(
        lines,
        [
            "menu3_row0 target=FUN_00477e70",
            "menu3_row0_write copy6be738=",
            "menu3_row0_init FUN_0044e0e0 draw=0x477fe0 action=0x478620 fallback=FUN_0040bd00",
            "menu3_row0_create key=1 x=570 y=409 image=0x400d",
            "menu3_row0_spinners key=0x8000 image=0x57 type=0x3c",
            "menu3_row1 target=FUN_00462980",
            "menu3_row1_write copy6dc704=",
            "menu3_row1_init FUN_0044e0e0 draw=0x462a80 action=0x462cf0 fallback=FUN_0040bd00",
            "menu3_row1_create key=1 x=570 y=409 image=0x400d",
            "menu3_row1_create key=8 x=155 y=122 image=0x3d",
            "menu3_row2 gate=0 target=FUN_00476b50",
            "menu3_row2_write dword69c994=-1 deadcode=1",
            "menu3_row2_init FUN_0044e0e0 draw=0x476ea0 action=0x4771b0 fallback=FUN_0040bd00",
            "menu3_row2_create key=9 x=500 y=409 image=0x71",
        ],
    )


def test_menu4_row0_dispatch(boottrace_process):
    """FUN_0047f430: the menu-four row dispatcher enters through the
    prelude and routes row zero toward FUN_0047e7d0 through the
    byte-pinned compressed jump table at 0x47f48a. Control four sits
    at x 490-550 y 91-135; the dropdown opens at its bottom edge."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 520, 110)
    post_mouse(hwnd, WM_LBUTTONDOWN, 520, 110)
    lines = wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    dd = [l for l in lines if 'dropdown_ready' in l]
    assert 'menu=4' in dd[-1], dd[-1]
    parts = dd[-1].rsplit('x=', 1)[1]
    xpos = int(parts.split()[0]) + 10
    ypos = int(parts.split('y=')[1].split()[0]) + 8
    post_mouse(hwnd, WM_MOUSEMOVE, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONDOWN, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONUP, xpos, ypos)
    lines = wait_for_trace(TRACE, "menu4_row0", process)
    assert_ordered(
        lines,
        [
            "main_interface_menu_select FUN_0040b450 row=0 menu=4",
            "menu4_dispatch FUN_0047f430 row=0",
            "menu4_prelude target=FUN_0047e770 controlled=1",
            "menu4_row0 target=FUN_0047e7d0",
        ],
    )



def test_menu4_rows01_sponsor_screens(boottrace_process):
    """Menu-four sponsor rows zero and one execute their genuine entries:
    row zero chains the prelude, resource preload and screen body; row one
    zeroes dword 0x69c998 and builds the interleaved digit/qwerty key
    table."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    for row, needle in ((0, "menu4_row0_chain"), (1, "menu4_row1_create")):
        post_mouse(hwnd, WM_MOUSEMOVE, 520, 110)
        post_mouse(hwnd, WM_LBUTTONDOWN, 520, 110)
        lines = wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
        dd = [l for l in lines if 'dropdown_ready' in l and 'menu=4' in l]
        parts = dd[-1].rsplit('x=', 1)[1]
        xpos = int(parts.split()[0]) + 10
        ypos = int(parts.split('y=')[1].split()[0]) + 8
        post_mouse(hwnd, WM_MOUSEMOVE, xpos, ypos + row * 16)
        post_mouse(hwnd, WM_LBUTTONDOWN, xpos, ypos + row * 16)
        post_mouse(hwnd, WM_LBUTTONUP, xpos, ypos + row * 16)
        lines = wait_for_trace(TRACE, needle, process)
    assert_ordered(
        lines,
        [
            "menu4_row0 target=FUN_0047e7d0",
            "menu4_row0_chain prelude=FUN_0047e770 preload=FUN_0040bd30(0xd) body=FUN_0047e8e0",
            "menu4_row1 target=FUN_0047f7e0",
            "menu4_row1_write dword69c998=0 key0=0x31 key17=0x6f",
            "menu4_row1_init FUN_0044e0e0 draw=0x47f9b0 action=0x47fef0 fallback=FUN_0040bd00",
            "menu4_row1_create key=1 x=570 y=409 image=0x400d",
        ],
    )



def test_menu4_rows23_sponsor_screens(boottrace_process):
    """Menu-four sponsor rows two and three execute their genuine entries:
    row two gates on the save/load dword 0x57b2ee (zero in flat state,
    routing to the screen body), row three writes dword 0x69c99c to
    0xffffffff and creates its control layout."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    for row, needle in ((2, "menu4_row2_gate"), (3, "menu4_row3_slots")):
        post_mouse(hwnd, WM_MOUSEMOVE, 520, 110)
        post_mouse(hwnd, WM_LBUTTONDOWN, 520, 110)
        lines = wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
        dd = [l for l in lines if 'dropdown_ready' in l and 'menu=4' in l]
        parts = dd[-1].rsplit('x=', 1)[1]
        xpos = int(parts.split()[0]) + 10
        ypos = int(parts.split('y=')[1].split()[0]) + 8
        post_mouse(hwnd, WM_MOUSEMOVE, xpos, ypos + row * 16)
        post_mouse(hwnd, WM_LBUTTONDOWN, xpos, ypos + row * 16)
        post_mouse(hwnd, WM_LBUTTONUP, xpos, ypos + row * 16)
        lines = wait_for_trace(TRACE, needle, process)
    assert_ordered(
        lines,
        [
            "menu4_row2 target=FUN_004793d0",
            "menu4_row2_gate dword57b2ee=0 branch=screen target=FUN_00479430(1)",
            "menu4_row3 target=FUN_0047c680",
            "menu4_row3_write dword69c99c=0xffffffff",
            "menu4_row3_init FUN_0044e0e0 draw=0x47c9d0 action=0x47cfa0 fallback=FUN_0040bd00",
            "menu4_row3_create key=1 x=570 y=409 image=0x400d",
            "menu4_row3_slots count=20 tables=0x718150,0x7181a0",
        ],
    )


def test_menu9_row0_dispatch(boottrace_process):
    """FUN_004d71d0: the personnel dispatcher copies dword 0x6e8ed0 and
    routes row zero toward FUN_004e3460 through the byte-pinned jump
    table at 0x4d7276. Control nine sits at x 565-625 y 396-440."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 415)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 415)
    lines = wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    dd = [l for l in lines if 'dropdown_ready' in l]
    assert 'menu=9' in dd[-1], dd[-1]
    parts = dd[-1].rsplit('x=', 1)[1]
    xpos = int(parts.split()[0]) + 10
    ypos = int(parts.split('y=')[1].split()[0]) + 8
    post_mouse(hwnd, WM_MOUSEMOVE, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONDOWN, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONUP, xpos, ypos)
    lines = wait_for_trace(TRACE, "menu9_row0_finalize", process)
    # The finalize marker is written before the draw/redraw lines it triggers;
    # waiting on the redraw line itself keeps the capture complete instead of
    # racing the wall-clock write order.
    lines = wait_for_trace(TRACE, "control_redraw index=13 type=10", process)
    assert_ordered(
        lines,
        [
            "main_interface_menu_select FUN_0040b450 row=0 menu=9",
            "menu9_dispatch FUN_004d71d0 row=0",
            "menu9_row0 target=FUN_004e3460",
            "menu9_row0_write dword69c994=0",
            "menu9_row0_init FUN_0044e0e0 draw=0x4e3510 action=0x4e46f0 fallback=FUN_0040bd00",
            "control_create index=1 type=1 id=0 left=570 top=409 right=630 bottom=453 key=16397",
            "menu9_row0_create key=1 x=570 y=409 image=0x400d",
            "control_create index=3 type=1 id=0 left=430 top=409 right=490 bottom=453 key=16421",
            "menu9_row0_create key=3 x=430 y=409 image=0x4025",
            "menu9_row0_finish FUN_004508f0 y=21 flags=0",
            "control_setup4508f0_icon slot=0 id=201 x=0 y=21 state=0 mode=1 flags=4",
            "control_setup4508f0_icon slot=9 id=242 x=180 y=21 state=82 mode=83 flags=4",
            "control_setup4508f0_complete icons=10 hit=9999",
            "menu9_row0_finalize target=FUN_0044ead0",
            "menu9_row0_draw FUN_004e3510 controlled=1",
            "control_redraw index=1 type=1 flags=4 sprite=1 image=1",
            "control_redraw index=13 type=10 flags=4 sprite=82 image=0",
            "control_refresh_tail timer_flags=4 present=full",
        ],
    )




def open_menu9_row(process, hwnd, row):
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 415)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 415)
    lines = wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    dd = [l for l in lines if 'dropdown_ready' in l and 'menu=9' in l]
    parts = dd[-1].rsplit('x=', 1)[1]
    xpos = int(parts.split()[0]) + 10
    ypos = int(parts.split('y=')[1].split()[0]) + 8 + row * 16
    post_mouse(hwnd, WM_MOUSEMOVE, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONDOWN, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONUP, xpos, ypos)


def test_menu9_row1_staff_screen(boottrace_process):
    """FUN_004df7b0 executes its genuine entry control population, the
    unconditional index-three FUN_0044fe20 mark, the icon strip and direct
    screen activation."""
    process, hwnd = boottrace_process
    open_menu9_row(process, hwnd, 1)
    lines = wait_for_trace(TRACE, "menu9_row1_finalize", process)
    lines = wait_for_trace(TRACE, "control_redraw index=13 type=10", process)
    assert_ordered(
        lines,
        [
            "menu9_row1 target=FUN_004df7b0",
            "menu9_row1_write dword69c994=0",
            "menu9_row1_init FUN_0044e0e0 draw=0x4df870 action=0x4e0580 fallback=FUN_0040bd00",
            "control_create index=1 type=1 id=0 left=570 top=409 right=630 bottom=453 key=16397",
            "menu9_row1_create key=1 x=570 y=409 image=0x400d",
            "control_create index=3 type=1 id=0 left=430 top=409 right=490 bottom=453 key=16421",
            "control_mark44fe20 index=3 redraw=0 flags=3",
            "menu9_row1_finish FUN_004508f0 y=21 flags=0",
            "control_setup4508f0_complete icons=10 hit=9999",
            "menu9_row1_finalize target=FUN_0044ead0",
            "menu9_row1_draw FUN_004df870 controlled=1",
            "control_redraw index=13 type=10 flags=4 sprite=82 image=0",
            "control_refresh_tail timer_flags=4 present=full",
        ],
    )


def test_menu9_row2_staff_screen(boottrace_process):
    """FUN_004de950 row two copies dword 0x6e8ed0 and builds the seventeen-key
    accelerator table. Control nine sits at x 565-625 y 396-440."""
    process, hwnd = boottrace_process
    open_menu9_row(process, hwnd, 2)
    lines = wait_for_trace(TRACE, "menu9_row2_rows", process)
    assert_ordered(
        lines,
        [
            "menu9_row2 target=FUN_004de950",
            "menu9_row2_write copy6dc704=",
            "menu9_row2_init FUN_0044e0e0 draw=0x4deaa0 action=0x4ded40 fallback=FUN_0040bd00",
            "control_create index=1 type=1 id=0 left=570 top=409 right=630 bottom=453 key=16397",
            "menu9_row2_create key=1 x=570 y=409 image=0x400d",
            "menu9_row2_row row=0 index=2 id=15 x=42 y=108 key=0x31",
            "menu9_row2_row row=15 index=17 id=14 x=42 y=408 key=0x79",
            "menu9_row2_rows bound=byte69cf0c tablekeys=17",
            "menu9_row2_finish FUN_004508f0 y=21 flags=0",
            "control_setup4508f0_complete icons=10 hit=9999",
            "menu9_row2_finalize target=FUN_0044ead0",
            "menu9_row2_draw FUN_004deaa0 controlled=1",
            "control_redraw index=27 type=10 flags=4 sprite=82 image=0",
            "control_refresh_tail timer_flags=4 present=full",
        ],
    )



def test_menu9_row3_staff_screen(boottrace_process):
    """FUN_004d7290 row three executes its genuine entry: the 0xe000-byte
    stream copy, registration, two keyed controls and the fourteen-row
    rectangle loop."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 415)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 415)
    lines = wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    dd = [l for l in lines if 'dropdown_ready' in l and 'menu=9' in l]
    parts = dd[-1].rsplit('x=', 1)[1]
    xpos = int(parts.split()[0]) + 10
    ypos = int(parts.split('y=')[1].split()[0]) + 8 + 3 * 16
    post_mouse(hwnd, WM_MOUSEMOVE, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONDOWN, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONUP, xpos, ypos)
    lines = wait_for_trace(TRACE, "menu9_row3_finalize", process)
    assert_ordered(
        lines,
        [
            "menu9_row3 target=FUN_004d7290",
            "menu9_row3_stream src=0x705cf0 dst=0x71a830 len=0xe000",
            "menu9_row3_init FUN_0044e0e0 draw=0x4d7390 action=0x4d75a0 fallback=FUN_0040bd00",
            "control_create index=1 type=1 id=0 left=570 top=359 right=630 bottom=403 key=16430",
            "menu9_row3_create key=7 x=570 y=359 image=0x402e",
            "control_create index=2 type=1 id=0 left=570 top=409 right=630 bottom=453 key=16397",
            "menu9_row3_create key=1 x=570 y=409 image=0x400d",
            "menu9_row3_row row=1 index=3 x=72 y=96 width=385 height=16",
            "menu9_row3_row row=14 index=16 x=72 y=304 width=385 height=16",
            "menu9_row3_rows count=14 pitch=16",
            "menu9_row3_finish FUN_004508f0 y=21 flags=0",
            "control_setup4508f0_complete icons=10 hit=9999",
            "menu9_row3_finalize target=FUN_0044ead0",
            "menu9_row3_draw FUN_004d7390 controlled=1",
            "control_redraw index=26 type=10 flags=4 sprite=82 image=0",
            "control_refresh_tail timer_flags=4 present=full",
        ],
    )


def test_menu2_row0_championship_scan(boottrace_process):
    """FUN_004e9040 row zero: the FUN_004e9dd0 championship scan genuinely
    builds the category-ordered driver table - twenty-six passes over
    seventy-seven stride-174 records with the status/team/points
    inclusion rules - and stores the count into dword 0x69c99c."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 355)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 355)
    lines = wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    dd = [l for l in lines if 'dropdown_ready' in l]
    assert 'menu=2' in dd[-1], dd[-1]
    parts = dd[-1].rsplit('x=', 1)[1]
    xpos = int(parts.split()[0]) + 10
    ypos = int(parts.split('y=')[1].split()[0]) + 8
    post_mouse(hwnd, WM_MOUSEMOVE, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONDOWN, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONUP, xpos, ypos)
    lines = wait_for_trace(TRACE, "menu2_row0_create key=0x4025", process)
    assert_ordered(
        lines,
        [
            "menu2_dispatch FUN_004e8470 row=0",
            "menu2_file file=general.edy dest=6dc704 offset=0 size=0x7bc0 result=1 genuine=FUN_00403340",
            "menu2_row0 target=FUN_004e9040 scan=FUN_004e9dd0 count=",
            "menu2_row0_create key=0x400d x=570 y=409",
            "menu2_row0_create key=0x4025 x=430 y=409",
        ],
    )
    scanline = [l for l in lines if 'scan=FUN_004e9dd0 count=' in l][-1]
    assert 'count=6 ' in scanline, scanline



def test_menu2_row1_constructors_scan(boottrace_process):
    """FUN_004e9750 row one: the constructors' table scan genuinely walks
    sixteen position passes over the thirteen stride-3704 team records,
    applying the byte-plus-eleven/points inclusion rule and tracing the
    display order with positions, name indices and points."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 355)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 355)
    lines = wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    dd = [l for l in lines if 'dropdown_ready' in l]
    assert 'menu=2' in dd[-1], dd[-1]
    parts = dd[-1].rsplit('x=', 1)[1]
    xpos = int(parts.split()[0]) + 10
    ypos = int(parts.split('y=')[1].split()[0]) + 8 + 16
    post_mouse(hwnd, WM_MOUSEMOVE, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONDOWN, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONUP, xpos, ypos)
    lines = wait_for_trace(TRACE, "menu2_row1_scan_done", process)
    assert_ordered(
        lines,
        [
            "menu2_dispatch FUN_004e8470 row=1",
            "menu2_row1 target=FUN_004e9750",
            "menu2_row1_scan row=0",
            "menu2_row1_scan_done count=",
        ],
    )
    done = [l for l in lines if 'menu2_row1_scan_done' in l][-1]
    print('CONSTR:', done.strip()[-100:])



def test_menu2_row2_yearly_scan_reuse(boottrace_process):
    """FUN_004e9f30 row two: the yearly-table entry genuinely reuses the
    FUN_004e9dd0 championship scan (byte-pinned call site), zeroing
    dwords 0x69c994/0x69c998 and storing the count in 0x69c99c."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 355)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 355)
    lines = wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    dd = [l for l in lines if 'dropdown_ready' in l]
    assert 'menu=2' in dd[-1], dd[-1]
    parts = dd[-1].rsplit('x=', 1)[1]
    xpos = int(parts.split()[0]) + 10
    ypos = int(parts.split('y=')[1].split()[0]) + 8 + 32
    post_mouse(hwnd, WM_MOUSEMOVE, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONDOWN, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONUP, xpos, ypos)
    lines = wait_for_trace(TRACE, "menu2_row2_create key=0x4027", process)
    assert_ordered(
        lines,
        [
            "menu2_dispatch FUN_004e8470 row=2",
            "menu2_row2 target=FUN_004e9f30 scan=FUN_004e9dd0 count=6 ",
            "menu2_row2_create key=0x400d x=570 y=409",
            "menu2_row2_create key=0x70 x=360 y=409",
        ],
    )



def test_menu2_row4_lastrace_gate_flat(boottrace_process):
    """FUN_004e85a0 row four: the season word at 0x69eb24 and the race-run
    byte at 0x6adb1e are both zero in genuine first-init state, routing
    to the notification dialog instead of the last-race screen."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 355)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 355)
    lines = wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    dd = [l for l in lines if 'dropdown_ready' in l]
    assert 'menu=2' in dd[-1], dd[-1]
    parts = dd[-1].rsplit('x=', 1)[1]
    xpos = int(parts.split()[0]) + 10
    ypos = int(parts.split('y=')[1].split()[0]) + 8 + 64
    post_mouse(hwnd, WM_MOUSEMOVE, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONDOWN, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONUP, xpos, ypos)
    lines = wait_for_trace(TRACE, "notify505030_window", process)
    assert_ordered(
        lines,
        [
            "menu2_dispatch FUN_004e8470 row=4",
            "menu2_row4 gate=0 dialog=0x1b96/0x1b95 flags=0x30 notify=FUN_00505030 result=1",
        ],
    )
    notify_lines = [l for l in lines if l.startswith("notify505030_window hwnd=")]
    assert notify_lines, lines[-20:]
    notify_hwnd_value = int(notify_lines[-1].split("hwnd=")[1].split()[0])
    assert notify_hwnd_value != 0, notify_lines[-1]
    find_window = user32.FindWindowA
    find_window.argtypes = [ctypes.c_char_p, ctypes.c_char_p]
    find_window.restype = wintypes.HWND
    found = find_window(b"CMBClass", None)
    assert found, "expected a genuine CMBClass notification window"
    user32.PostMessageW(found, 0x100, 0x0d, 0)
    deadline = time.time() + 5
    while time.time() < deadline and find_window(b"CMBClass", None):
        time.sleep(0.05)
    assert not find_window(b"CMBClass", None), "Enter keypress must close the notification window"



def test_menu2_row5_pastwinners_navgate(boottrace_process):
    """FUN_004ea7b0 row five: the navigation control pair is genuinely
    gated on the race-run byte at 0x6adb1e - zero in first-init state,
    below the 0x10 threshold, so the keyed pair is skipped."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 355)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 355)
    lines = wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    dd = [l for l in lines if 'dropdown_ready' in l]
    assert 'menu=2' in dd[-1], dd[-1]
    parts = dd[-1].rsplit('x=', 1)[1]
    xpos = int(parts.split()[0]) + 10
    ypos = int(parts.split('y=')[1].split()[0]) + 8 + 80
    post_mouse(hwnd, WM_MOUSEMOVE, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONDOWN, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONUP, xpos, ypos)
    lines = wait_for_trace(TRACE, "menu2_row5_navskip", process)
    assert_ordered(
        lines,
        [
            "menu2_dispatch FUN_004e8470 row=5",
            "menu2_row5 target=FUN_004ea7b0 write69c994=0",
            "menu2_row5_create key=0x400d x=570 y=409",
            "menu2_row5_create key=0x72 x=570 y=359",
            "menu2_row5_navskip gate=0 below=0x10",
        ],
    )



def test_control0_game_advance_gate(boottrace_process):
    """FUN_00409dc0 control zero: the oracle registration initializes
    control zero as a type-4 immediate-activation strip at left 10,
    top 0, right 0xe5, bottom 0x13. The strip is banded: clicking
    x 10-47/50-100/115-190 selects phases 1/2/3 through the FUN_00409c50
    band predicate, while clicks outside the bands run the plain advance.
    A click at x 200 is outside every band: flat-state phase zero reaches
    the FUN_0040a840 refresh through the dispatch default. A click at
    x 100 lands in band two: the transition writes phase byte two and
    resets both calendar counters to 9999, byte-pinned oracle structure."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 200, 10)
    post_mouse(hwnd, WM_LBUTTONDOWN, 200, 10)
    post_mouse(hwnd, WM_LBUTTONUP, 200, 10)
    lines = wait_for_trace(TRACE, "game_advance_refresh_writes", process)
    assert_ordered(
        lines,
        [
            "control_hit index=0",
            "main_interface_action active=0",
            "game_advance FUN_00409dc0 arg=0 byte7153fc=1",
            "game_advance_band x=200 y=10 result=0",
            "game_advance_phase byte715074=0",
            "game_advance_phase_default refresh=1",
        ],
    )
    post_mouse(hwnd, WM_MOUSEMOVE, 100, 10)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 10)
    post_mouse(hwnd, WM_LBUTTONUP, 100, 10)
    lines = wait_for_trace(TRACE, "calendar_render_walk", process)
    assert_ordered(
        lines,
        [
            "game_advance_band x=100 y=10 result=2",
            "game_advance_transition_write byte715074=2",
            "game_advance_transition_reset counters=9999 byte6e8ef0=2",
            "calendar_screen FUN_0040a8e0 phase=2",
            "calendar_render FUN_0040a980 x=40 y=20 width=10 rows=13 stream=0x71cc78",
            "calendar_render_zero slots=15 byte6dd4f8=0xa dword6b9554=0",
        ],
    )
    counter_lines = [line for line in lines if "game_advance_transition_write" in line]
    assert counter_lines, "the phase-two transition must write the phase byte"




def test_calendar_hover_reaches_race_entry(boottrace_process):
    """The race-entry chain end to end: the band-one click transitions
    into phase one, the DOWN arrow adopts counter zero from the
    sentinel, and mouse movement in calendar mode generates the hover
    argument 0xd - adopting counter+1 as the argument, mapping key zero
    to terminal state zero through the byte-pinned compressed table,
    refreshing and reaching the FUN_004114f0 race-entry call with the
    genuine byte 0x6dc700 bracketing."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 20, 10)
    post_mouse(hwnd, WM_LBUTTONDOWN, 20, 10)
    post_mouse(hwnd, WM_LBUTTONUP, 20, 10)
    lines = wait_for_trace(TRACE, "calendar_render_walk", process)
    assert any("byte715074=1" in l for l in lines), "band one must transition into phase one"
    post_key(hwnd, WM_KEYDOWN, 0x28)
    post_key(hwnd, WM_KEYUP, 0x28)
    lines = wait_for_trace(TRACE, "game_advance_down counter=0", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 300, 200)
    lines = wait_for_trace(TRACE, "game_advance_race_entry state=0", process)
    assert_ordered(
        lines,
        [
            "mouse_route mode=2 hover target=FUN_00409dc0 arg=0xd",
            "game_advance_hover arg=1",
            "game_advance_phase1_mapping arg=1 key=0 state=0",
            "game_advance_terminal_state state=0 refresh=1",
            "game_advance_race_entry state=0 target=FUN_004114f0 controlled=1",
        ],
    )


def test_calendar_phase2_hover_reaches_state0(boottrace_process):
    """Phase-two terminal dispatch: the band-two click transitions into
    phase two, the DOWN arrow adopts counter zero, and the hover then
    maps key zero to state zero through the genuine compressed table -
    refreshing and reaching the FUN_0040e1c0 entry."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 100, 10)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 10)
    post_mouse(hwnd, WM_LBUTTONUP, 100, 10)
    lines = wait_for_trace(TRACE, "calendar_render_walk", process)
    assert any("byte715074=2" in l for l in lines)
    post_key(hwnd, WM_KEYDOWN, 0x28)
    post_key(hwnd, WM_KEYUP, 0x28)
    lines = wait_for_trace(TRACE, "game_advance_down counter=0", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 300, 200)
    lines = wait_for_trace(TRACE, "racepanel_rows", process)
    assert_ordered(
        lines,
        [
            "game_advance_hover arg=1",
            "game_advance_phase2_mapping arg=1 key=0 state=0",
            "game_advance_terminal_state state=0 refresh=1",
            "game_advance_phase2_entry state=0 target=FUN_0040e1c0",
            "racepanel_write dword6ba640=0 copy6be738=",
            "racepanel_create FUN_00405b30 width=0x180 height=0xc0 draw=0x40e2d0 action=0x40e390",
            "racepanel_rows count=3 x=30,78,126 y=0xb4 state0=1 state1=1 state2=1",
        ],
    )



def test_calendar_phase2_down_navigation_reaches_state2(boottrace_process):
    """The genuine menu streams make row-count dword 0x6b9554 nonzero, so
    DOWN navigation genuinely increments the counter within the bound:
    three downs adopt counter two, and hover maps key two to state two
    through the compressed table, reaching the FUN_0040e920 entry."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 100, 10)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 10)
    post_mouse(hwnd, WM_LBUTTONUP, 100, 10)
    lines = wait_for_trace(TRACE, "calendar_render_walk entries=5 dword6b9554=4", process)
    for _ in range(3):
        post_key(hwnd, WM_KEYDOWN, 0x28)
        post_key(hwnd, WM_KEYUP, 0x28)
    lines = wait_for_trace(TRACE, "game_advance_down counter=2", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 300, 200)
    lines = wait_for_trace(TRACE, "race2_init", process)
    assert_ordered(
        lines,
        [
            "game_advance_hover arg=3",
            "game_advance_phase2_mapping arg=3 key=2 state=2",
            "game_advance_terminal_state state=2 refresh=1",
            "game_advance_phase2_entry state=2 target=FUN_0040e920",
            "race2_write byte71540c=copy6b4757",
            "race2_tableloop count=10 src=0x6b4748 dst=0x69c880 stride=4",
            "race2_init fallback=0x407550",
        ],
    )



def test_calendar_phase2_click_row_activates_menu_item(boottrace_process):
    """Mode-two mouse clicks pass argument zero into the game advance: the
    strip hit-test fails inside the menu area and the scan writes the
    row under the cursor into the counter - highlight only, no activation.
    The genuine oracle activation model is scan-then-adopt: the next
    mouse-move routes argument 0xd, adopts counter+1 and fires the mapped
    terminal state. Clicking the &Sound row at (100,35) then nudging the
    mouse reaches state zero's race panel chain."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 100, 10)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 10)
    post_mouse(hwnd, WM_LBUTTONUP, 100, 10)
    lines = wait_for_trace(TRACE, "calendar_render_walk entries=5 dword6b9554=4", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 100, 35)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 35)
    post_mouse(hwnd, WM_LBUTTONUP, 100, 35)
    lines = wait_for_trace(TRACE, "game_advance_scan_slot index=0 hit=1", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 101, 35)
    lines = wait_for_trace(TRACE, "racepanel_rows", process)
    assert_ordered(
        lines,
        [
            "click_route mode=2 target=FUN_00409dc0 arg=0",
            "game_advance_scan_slot index=0 hit=1 byte6f737c=0 result=0",
            "game_advance_hover arg=1",
            "game_advance_phase2_entry state=0 target=FUN_0040e1c0",
            "racepanel_rows count=3 x=30,78,126 y=0xb4",
        ],
    )



def test_calendar_phase1_restart_menu_item_fires(boottrace_process):
    """The Game menu: band-one click transitions into phase one, four
    DOWNs walk the counter to row three - the &Restart row, since the
    parse counts five entries (Open/Save/Save As/Restart/Exit) and skips
    the separator - and the hover adopt fires the genuine FUN_00411700
    restart action entry."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 25, 10)
    post_mouse(hwnd, WM_LBUTTONDOWN, 25, 10)
    post_mouse(hwnd, WM_LBUTTONUP, 25, 10)
    lines = wait_for_trace(TRACE, "calendar_render_walk entries=5 dword6b9554=4", process)
    assert any("byte715074=1" in l for l in lines)
    for _ in range(4):
        post_key(hwnd, WM_KEYDOWN, 0x28)
        post_key(hwnd, WM_KEYUP, 0x28)
    lines = wait_for_trace(TRACE, "game_advance_down counter=3", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 300, 200)
    lines = wait_for_trace(TRACE, "restart_", process)
    assert_ordered(
        lines,
        [
            "game_advance_hover arg=4",
            "game_advance_race_entry state=3 target=FUN_00411700",
        ],
    )
    assert any("restart_confirm" in l or "restart_direct" in l for l in lines)



def test_main_interface_advance_reaches_calendar_build(boottrace_process):
    """The player advance chain: clicking the advance image control at
    (595,296) - array index nine, the type-one icon button - routes
    through FUN_00451200 argument 32, decrementing to key 31 which the
    compressed table maps to case eight, the calendar advance. The build
    runs the genuine FUN_004a8d0-style seat eligibility computation
    (oracle fetcher data, genuine sentinel scans). In the shell's flat
    career state the seat-record region is not yet initialised - the
    documented data blocker - so every seat computes eligible=1, no
    type-0xa events append, and the walk exhausts immediately into the
    genuine context-one controlled-team scan."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    lines = wait_for_trace(TRACE, "calendar_build_noevents", process)
    assert_ordered(
        lines,
        [
            "main_interface_action_case case=9 target=FUN_00451200 arg=32",
            "race_action FUN_00451200 arg=32 key=31 case=8",
            "race_action_case8 singleplayer=1",
            "calendar_build FUN_004a8b90",
            "calendar_reset FUN_004c3c10 counts=0 first=0xff",
            "calendar_build_seat team=0 seat=0 eligible=1 avail=0",
            "calendar_build_seat team=0 seat=2 eligible=1 avail=0",
            "calendar_build_seat team=12 seat=2 eligible=1 avail=0",
            "calendar_build_noevents target=FUN_004488d0+FUN_004a3d80",
        ],
    )
    # The oracle-truthful flat-state endpoint: with no controlled-team
    # events appended the no-events path runs (0x4a8cbb-0x4a8ccf -
    # FUN_004488d0 timer kill, dword 0x69c994 clear, FUN_004a3d80)
    # instead of finalising and walking an empty calendar.

def test_main_interface_race_click_enters_race_announcement(boottrace_process):
    """The race-announcement chain, empirically validated against the live
    oracle: with no controlled-team events the no-events path of the build
    runs FUN_004a3d80, which for a single-player game (dword 0x57b2ee == 0,
    jump taken at oracle 0x4a3d90) falls straight into FUN_004a3e80 - the
    race announcement entry. The entry writes byte 0x645dd7 zero, clears
    the 0x27-byte customise flags at 0x647460, writes word 0x66d26a zero,
    copies dword 0x6be738 into 0x6dc704, writes byte 0x589fa2 one, then
    registers the screen with action callback FUN_004a4c90. The live oracle
    control table shows five type-one customise checkboxes at
    (136,220)-(196,264), (136,268)-(196,312), (136,316)-(196,360),
    (320,220)-(380,264), (320,268)-(380,312), the OK control at
    (570,409)-(630,453) key 0x400d and the cancel control at
    (500,409)-(560,453) key 0x401b."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    lines = wait_for_trace(TRACE, "race_announcement_ready", process)
    assert_ordered(
        lines,
        [
            "race_action_case8 singleplayer=1",
            "calendar_build_noevents",
            "noevents_wrapper FUN_004a3d80 singleplayer=1 target=FUN_004a3e80",
            "race_announcement_venue text=Melbourne source=0x6ac440",
            "race_announcement_entry FUN_004a3e80 write645dd7=0 clear647460=0x27 write66d26a=0",
            "race_announcement_control index=1 kind=ok key=16397 left=570 top=409 right=630 bottom=453",
            "race_announcement_control index=2 kind=cancel key=16411 left=500 top=409 right=560 bottom=453",
            "race_announcement_control index=3 kind=checkbox left=136 top=220 right=196 bottom=264",
            "race_announcement_control index=5 kind=checkbox left=136 top=316 right=196 bottom=360",
            "race_announcement_control index=6 kind=checkbox left=320 top=220 right=380 bottom=264",
            "race_announcement_ready",
        ],
    )


def test_race_announcement_a_key_cycles_fixture_record(boottrace_process):
    """FUN_004a41b0 key 0x61 increments the current fixture-permutation word,
    wraps twenty venue records, copies the selected record into 0x6ac440 and
    redraws. Fresh-career Melbourne (record 15) therefore becomes Hungaroring
    (record 16), matching the oracle data flow rather than a fixed venue."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    lines = wait_for_trace(TRACE, "race_announcement_ready", process)
    assert "race_announcement_venue text=Melbourne source=0x6ac440" in "\n".join(lines)
    refresh_count = sum("control_refresh_tail timer_flags=4 present=full" in line for line in lines)
    post_key(hwnd, WM_KEYDOWN, 0x41)
    post_key(hwnd, WM_KEYUP, 0x41)
    lines = wait_for_trace_count(TRACE, "control_refresh_tail timer_flags=4 present=full", refresh_count + 1, process)
    assert_ordered(
        lines,
        [
            "keyboard_fallback FUN_004a41b0",
            "race_announcement_cycle key=61 fixture_slot=0 old_record=15 new_record=16 copy_slot=0 venue=Hungaroring",
            "race_announcement_refresh target=FUN_0044ead0 arg=0",
            "race_announcement_draw FUN_004a42c0 controlled=1",
            "control_redraw index=0 type=4 flags=4 sprite=0 image=0",
            "control_redraw index=7 type=4 flags=4 sprite=0 image=0",
            "control_refresh_tail timer_flags=4 present=full",
        ],
    )


def test_race_announcement_accept_bypasses_transport_when_no_team_is_unavailable(boottrace_process):
    """FUN_004a4ed0 counts nonzero team-record availability bytes at
    +0x771. Fresh career initialization clears all thirteen bytes, so the
    oracle entry bypasses the transport screen entirely and calls the
    FUN_004a5360 accept chain directly; the session-select screen appears
    after only the race-announcement Enter."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    post_key(hwnd, WM_KEYDOWN, 0x0d)
    post_key(hwnd, WM_KEYUP, 0x0d)
    lines = wait_for_trace(TRACE, "write_session_type byte66dc37=1", process)
    assert_ordered(
        lines,
        [
            "race_announcement_action FUN_004a4c90 control=1",
            "race_announcement_accept dword69c994=0 target=FUN_004a4ed0",
            "transport_options_entry FUN_004a4ed0 unavailable=0",
            "transport_options_bypass count=0 target=FUN_004a5360",
            "transport_accept FUN_004a5360 write69c994=0",
            "session_select_entry draw=FUN_004a6590 action=FUN_004a68a0",
            "session_select_ready",
            "write_session_type byte66dc37=1",
        ],
    )
    text = "\n".join(lines)
    assert "transport_options_ready" not in text
    assert "transport_options_control" not in text


def test_race_announcement_cancel_returns_to_main_interface(boottrace_process):
    """Case one of FUN_004a4c90 - the cancel control - runs FUN_00448530
    then re-enters the main interface FUN_0040b0a0, the exact ordering at
    oracle 0x4a4dab-0x4a4db5."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    post_key(hwnd, WM_KEYDOWN, 0x1b)
    post_key(hwnd, WM_KEYUP, 0x1b)
    wait_for_trace(TRACE, "race_announcement_action FUN_004a4c90 control=2", process)
    lines = wait_for_trace_count(TRACE, "main_interface_ready", 2, process)
    assert_ordered(
        lines,
        [
            "race_announcement_action FUN_004a4c90 control=2",
            "race_announcement_cancel target=FUN_00448530+FUN_0040b0a0",
            "main_interface_entry FUN_0040b0a0",
        ],
    )


def test_transport_accept_chain_enters_session_select_after_bypass(boottrace_process):
    """The bypassed transport path still runs the genuine FUN_004a5360
    accept chain: dword 0x69c994 zero, the FUN_004a7780 race-state buffer
    allocation, the thirteen-team controlled processing loop, the
    0xffffffff write and then the session-select screen."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    post_key(hwnd, WM_KEYDOWN, 0x0d)
    post_key(hwnd, WM_KEYUP, 0x0d)
    lines = wait_for_trace(TRACE, "session_select_ready", process)
    assert_ordered(
        lines,
        [
            "transport_options_bypass count=0 target=FUN_004a5360",
            "transport_accept FUN_004a5360 write69c994=0",
            "transport_accept_alloc FUN_004a7780 alloc1=(0x27,0x606) alloc2=(0x1,0x47b80)",
            "transport_accept_teams write69c994=0xffffffff",
            "session_select_entry draw=FUN_004a6590 action=FUN_004a68a0",
            "session_select_row row=0 key=49 index=1 x=250 y=98 flags=8",
            "session_select_row row=0 key=113 index=2 x=230 y=98 flags=16",
            "session_select_rowhelper row=0 index=3 x=110 y=100 width=120 height=16 type=9",
            "session_select_row row=6 key=55 index=19 x=250 y=278 flags=8",
            "session_select_row row=6 key=117 index=20 x=230 y=278 flags=16",
            "session_select_rowhelper row=6 index=21 x=110 y=280 width=120 height=16 type=9",
            "session_select_control index=22 kind=ok key=16397 image=7",
            "session_select_control index=23 kind=cancel key=16411 image=9",
            "session_select_activate FUN_0044ead0 arg=0",
            "session_select_ready",
        ],
    )


def test_rules_infringement_writer_enables_conditional_transport_screen(boot_exe):
    """The +0x771 writer is the rules-infringement action FUN_004c54d0:
    calendar argument dwords three/four/five are the fine, exclusion byte
    and severe-penalty flag. Activating the type-one screen's accept
    control with exclusion value two writes byte two into team zero record
    offset 0x771 at oracle instruction 0x4c58dc. The transport entry then
    counts one nonzero availability byte and shows the oracle conditional
    one-control screen - the image-five Enter control at (570,409), with
    no seven-row live-capture model."""
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    trace = SCRATCH / "transporttest-trace.txt"
    trace.unlink(missing_ok=True)
    result = subprocess.run(
        [str(boot_exe), "--transporttest", str(trace)],
        cwd=ASSET_ROOT,
        capture_output=True,
        timeout=60,
    )
    assert result.returncode == 0
    lines = trace.read_text(encoding="latin-1").splitlines()
    assert_ordered(
        lines,
        [
            "transporttest begin",
            "career_init genuine seed=1",
            "transporttest_seed initial_nonzero=0 args0=2 fine=50000 exclusion=2 severe=1",
            "calendar_append FUN_004c3c40 slot=0 type=1 subject=0 context=1 count=1",
            "calendar_event cursor=0 type=1 subject=0 context=1 case=0",
            "choice_event_entry FUN_004c4720 type=1 args0=2",
            "choice_event_file file=scruits.edy dest=6dc704 offset=0 size=0x2940 result=1 genuine=FUN_00403340",
            "choice_event_control index=1 key=16397 image=1 left=570 top=409 right=630 bottom=453",
            "choice_event_control index=2 key=97 image=3 left=500 top=409 right=560 bottom=453",
            "choice_event_ready",
            "transporttest_activate control=1",
            "choice_event_action FUN_004c54d0 control=1 args0=2 fine=50000 exclusion=2 severe=1",
            "choice_event_money FUN_00475390 team=0 kind=0x18 amount=50000 controlled=1",
            "team_availability_write FUN_004c58dc team=0 offset=0x771 value=2",
            "choice_event_severe FUN_004c59e0 team=0 controlled=1",
            "choice_event_news FUN_004e59b0 type=0x10 team=0 code=2",
            "transport_options_entry FUN_004a4ed0 unavailable=1",
            "transport_options_control index=1 kind=ok key=16397 image=5 left=570 top=409 right=630 bottom=453",
            "transport_options_ready mode=11",
            "transporttest_transport_activate control=1",
            "transport_options_action FUN_004a5140 control=1",
            "transport_accept_scan team=0 availability=2 controlled=1 excluded=1",
            "transport_accept_exclusion_write team=0 offset=0x24 value=1",
            "transport_accept_uncontrolled team=1 helper=FUN_004a7600 score=121040 write9e2=121040",
            "transport_accept_uncontrolled team=12 helper=FUN_004a7600",
            "transport_accept_tail dword69c994=-1 target=FUN_004a8310+FUN_00480000(4)",
            "race_weekend FUN_00480000 arg=4",
            "transporttest end",
        ],
    )
    text = "\n".join(lines)
    news_line = next(line for line in lines if "choice_event_news FUN_004e59b0" in line)
    import re
    match = re.search(r"code=(\d+) value=0x([0-9a-f]+) controlled=1 rand=(\d+)", news_line)
    assert match, news_line
    assert int(match.group(2), 16) == ((int(match.group(3)) << 2) | int(match.group(1))), news_line
    assert "kind=cancel" not in text
    assert "kind=arrow" not in text
    assert "session_select_entry" not in text


def test_session_accept_validation_copy_cascade(boot_exe, tmp_path):
    """The transport/session accept cascade is executable: row mutations obey
    caps, an eleven-person pit-crew validation failure blocks the weekend,
    and a valid accept scores, scales, copies back and enters FUN_00480000."""
    trace = tmp_path / "sessionaccept.trace"
    result = subprocess.run(
        [str(boot_exe), "--sessionaccepttest", str(trace)],
        cwd=ASSET_ROOT,
        capture_output=True,
        timeout=60,
    )
    assert result.returncode == 0
    lines = trace.read_text(encoding="latin-1").splitlines()
    assert_ordered(
        lines,
        [
            "sessionaccepttest begin",
            "sessionaccepttest_sponsor_unified before=0 after=14",
            "transport_accept_defaults FUN_004a51a0 team=0 rows=(6,5,4,3,3,100) quality=4",
            "transport_accept_init team=0 rows=(6,5,4,3,2,100) caps=(6,5,4,3,2,100) cars=3 weights=(1080,21600,336) resultcount=3 racematch=1",
            "sessionaccepttest_decrement control=2 iteration=1",
            "session_select_row_decrement control=2 row=0 value=5",
            "session_select_row_decrement control=2 row=0 value=1",
            "sessionaccepttest_invalid_activate control=22",
            "session_select_accept_validate team=0 crew=10 valid=0 resource=0x2403",
            "session_select_accept_loadstring resource=0x2404 result=3 text=FIA",
            "session_select_accept_loadstring resource=0x2403 result=49 text=You need at least 11 people to act as a pit crew.",
            "session_select_accept_dialog44d760 resource=0x2403 title=0x2404 style=0 path=FUN_00505030 genuine=1",
            "sessionaccepttest_increment control=1 iteration=1",
            "session_select_row_increment control=1 row=0 value=2",
            "session_select_row_increment control=1 row=0 value=6",
            "sessionaccepttest_valid_activate control=22",
            "session_select_accept_validate team=0 crew=15 valid=1",
            "session_select_accept_write6b3d28 team=0 value=1",
            "session_select_accept_staffdist team=0 row=0 count=6 weights=(1,1,1,2,0,1) alloc=(1,1,1,2,0,1)",
            "session_select_accept_staffdist team=0 row=1 count=5 weights=(1,1,0,1,2,0) alloc=(1,1,0,1,2,0)",
            "session_select_accept_staffdist team=0 row=2 count=4 weights=(1,0,0,2,0,1) alloc=(1,0,0,2,0,1)",
            "session_select_accept_score team=0 helper=FUN_004a7600 score=116240 write9e2=116240",
            "session_select_accept_carscale team=0 car=0 quality=4 required=3 before=100 after=105",
            "session_select_accept_carscale team=0 car=1 quality=4 required=5 before=100 after=90",
            "session_select_accept_carscale team=0 car=2 quality=4 required=4 before=100 after=105",
            "session_select_accept_copyback team=0 rows=(6,5,4,3,2,100) quality=4",
            "session_select_accept_third_driver_random team=0 roll=0 scan=3 write14=1 target=FUN_005022a0(3,9,1)+FUN_00507f90(1500)",
            "session_select_accept_tail dword69c994=13 target=FUN_004a8310+FUN_00480000(4)",
            "race_weekend FUN_00480000 arg=4",
            "race_weekend_track_select FUN_004a8720 modebit=0 fixture_slot=0 fixture_record=15 trackno=16 genuine=1",
            "race_weekend_session_head FUN_00480090 input=4 output_reset=FUN_0045c0a0(1) controlled=1",
            "race_weekend_network_reset FUN_0050bd90+FUN_0050be40 team=0 controlled=1",
            "race_message_history_init result=1 header=3 sentinel=1 genuine=FUN_0052bc30",
            "race_command_reset FUN_0051dff0 zeros=4 controlled=1",
            "race_session_state_reset word66d3bc=0 word66de62=0 byte66d3d0=20 byte66d260=0 word67d82e=0 genuine=1",
            "race_weather_setup FUN_00480090 target=0 current=0 volatility=20 wetflag=0 raceindex=0 genuine=1",
            "race_track_asset file=flagpics.edy index=10 bytes=0x800 result=1 genuine=FUN_00403460",
            "race_track_asset file=tinycars.edy bytes=0x5a68 result=1 genuine=FUN_00403340",
            "race_track_load mask=0x7 length=2912 trk_bytes=5840 trd_bytes=63038 trd_rows=1459 trackno=16",
            "race_track_geometry FUN_00489800 length=2912 word638800=363 split1=970 split2=1940 genuine=1",
            "race_weekend_global_head word661208=395 dword67dbd0=53 dword66d40c=7342 word645fe0=1 word645fe2=0 reset489770=1 car0_57c=-1 car38_594=-1 genuine=1",
            "race_weekend_baseline FUN_00488930 arg=0 result=1 cars=39 scale=58 cap0=23 controlled=1",
            "race_weekend_grid_placement gate=0 cars=39 car0pos=2910 car0xy=296,381 car0head=4 car0delta=-4 car1xy=301,373 genuine=1",
            "race_weekend_baseline_drivers car0=22 car1=23 car2=2 car3=0 scan=FUN_004417d0 genuine=1",
            "race_weekend_eligibility eligible=26 rejected=13 car0state=0 car0part=0 car1part=0 car2state=142 car2part=100 genuine=1",
            "race_seat_mapping result=1 teams=13 rotations=39 writes=39 team0=0,1,-1 genuine=FUN_00526e60",
            "race_weekend_raceinit byte66dc37=1 cars=39 marked=3 scored=35 car0score=-528 target=FUN_004952d0 genuine=1",
            "race_weekend_prepare FUN_00486220 controlled=1",
            "race_weekend_focus FUN_0050bbd0+FUN_004a1f20 seat=0 team=0 car=0 byte661100=9 genuine=1",
            "race_system_menu FUN_00523150 reset=0 menu=0 separator=0 genuine=1",
            "race_system_menu_popup menures=0x84 textres=0x2524 text=Help loadmenu=1 loadstring=4 insert=0",
            "race_system_menu_popup menures=0x81 textres=0x2523 text=Options loadmenu=1 loadstring=7 insert=0",
            "race_system_menu_popup menures=0x83 textres=0x2522 text=File loadmenu=1 loadstring=4 insert=0",
            "race_weekend_orchestrate target=FUN_0050add0 arg=0 genuine=1",
            "weekend_orchestrator_prepare FUN_00486220 controlled=1",
            "race_prepare_head FUN_00486220 ai_teams=12 first=1 last=12 focus=0 word66d1ac=12 genuine=1",
            "race_session_race_init applied=1 active=26 inactive=0 weather_resets=39 carbound=39 nonrace=39 setup=39 setupx=39 tyres=36 genuine=FUN_00486220",
            "race_session_finance_scan486cb7 result=1 teams=13 simple=0 weighted=13 first=75 last=0 genuine=FUN_00486220",
            "race_release_setup interval=968 base=242 countdown=16 teams=12 current=1 first=1 genuine=FUN_00486160",
            "race_tables_reset FUN_00511a30 arrays=6 rows=10 slot=151 position=9 genuine=1",
            "session_prepare_copy FUN_00487020 rows=0 byte645dda=0 pole_driver638ba7=0 source=0x6b1ca2 genuine=1",
            "race_prepare_tail FUN_00486220 stuck=99 ticks=0 genuine=1",
            "sessionaccepttest_staffalloc row0=(1,1,1,2,0,1) row1=(1,1,0,1,2,0) row2=(1,0,0,2,0,1)",
            "sessionaccepttest_team1_score9e2=0",
            "sessionaccepttest end",
        ],
    )
    text = "\n".join(lines)
    assert text.count("race_weekend FUN_00480000 arg=4") == 1
    assert "race_session_baseline" not in text
    assert "race_participation_setup" not in text
    assert "race_session_race_init applied=1 active=26" in text


def test_session_accept_cash_warning_native_dialog(boot_exe, tmp_path):
    """A valid accept whose travel score exceeds the unsigned team budget
    loads the oracle cash-flow resources and opens the direct FUN_0044d8a0
    modal dialog before staff allocation and the rest of the cascade."""
    trace = tmp_path / "sessioncash.trace"
    process = subprocess.Popen(
        [str(boot_exe), "--sessioncashtest", str(trace)],
        cwd=ASSET_ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
    )
    try:
        dialog = wait_for_dialog(process, "Cash Flow Disaster", timeout=10)
        click_dialog_button(dialog, IDOK)
        result = process.wait(timeout=30)
    finally:
        if process.poll() is None:
            process.kill()
            process.wait()
    assert result == 0
    lines = trace.read_text(encoding="latin-1").splitlines()
    assert_ordered(
        lines,
        [
            "sessionaccepttest begin",
            "sessionaccepttest_valid_activate control=22",
            "session_select_accept_validate team=0 crew=15 valid=1",
            "session_select_accept_write6b3d28 team=0 value=1",
            "session_select_accept_cash_warning team=0 budget=1000 score=116240 resource=0x1c59 title=0x1c5a",
            "session_select_accept_loadstring resource=0x1c5a result=18 text=Cash Flow Disaster",
            "session_select_accept_loadstring resource=0x1c59 result=58 text=You haven't got enough money to travel to the Grand Prix!",
            "session_select_accept_cash_dialog FUN_0044d8a0 style=0x30 result=1",
            "session_select_accept_staffdist team=0 row=0 count=6",
            "session_select_accept_score team=0 helper=FUN_004a7600 score=116240 write9e2=116240",
            "race_weekend FUN_00480000 arg=4",
            "sessionaccepttest end",
        ],
    )


def test_session_select_accept_enters_race_weekend(boottrace_process):
    """The session-select accept enters the race-weekend entry FUN_00480000
    (arg four, controlled seam pending the FUN_004a5ce0 activation decode),
    whose genuine mode logic clears mode word 0x66e508 for arg four and
    then reaches the FUN_0050add0 session orchestrator. Each enabled type
    presents the genuine FUN_0050b100 hub; start and End Session activations
    progress the compressed session body until the type-five completion
    enters the post-session screen FUN_004a77e0."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    post_key(hwnd, WM_KEYDOWN, 0x0d)
    post_key(hwnd, WM_KEYUP, 0x0d)
    wait_for_trace(TRACE, "session_select_ready", process)
    post_key(hwnd, WM_KEYDOWN, 0x0d)
    post_key(hwnd, WM_KEYUP, 0x0d)
    wait_for_trace(TRACE, "weekend_hub_ready type=1", process)
    # Types one through three use the two-stage session screen and native
    # End Session dialog. Type four is the formation dialog pair, and type
    # five additionally passes through the genuine start-light chain.
    import time as _time
    for _ in range(3):
        start_running_session(process, hwnd)
        end_running_session_ok(process, hwnd)
        _time.sleep(0.2)
    complete_formation_pit_confirm(process, hwnd)
    start_running_session(process, hwnd)
    complete_empty_mode4_session(process, hwnd)
    start_running_session(process, hwnd)
    end_running_session_ok(process, hwnd)
    lines = wait_for_trace(TRACE, "post_session_screen FUN_004a77e0", process)
    assert_ordered(
        lines,
        [
            "session_select_action FUN_004a68a0 control=22",
            "session_select_accept_validate team=0 crew=95 valid=1 resource=0x0",
            "session_select_accept_tail dword69c994=13 target=FUN_004a8310+FUN_00480000(4)",
            "race_weekend FUN_00480000 arg=4 modeword66e508=0x0",
            "race_weekend_orchestrate target=FUN_0050add0 arg=0 genuine=1",
            "weekend_orchestrator FUN_0050add0 arg=0 type=1",
            "weekend_hub_screen FUN_0050b100 type=1",
            "weekend_hub_action FUN_0050bab0 type=1 start=1",
            "race_session_end",
            "write_session_type inc byte66dc37=6",
            "race_weekend_launcher FUN_0050bf00",
            "race_weekend_tail target=FUN_004a77e0 post_session genuine=1",
            "post_session_screen FUN_004a77e0",
        ],
    )


def test_race_weekend_system_menu_inserted(boottrace_process):
    """FUN_00523150 mutates the real window system menu: Help, Options and
    File are each inserted at position six in oracle order, so the visible
    popup sequence is File, Options, Help after the separator reset."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    for _ in range(2):
        post_key(hwnd, WM_KEYDOWN, 0x0d)
        post_key(hwnd, WM_KEYUP, 0x0d)
        time.sleep(0.3)
    lines = wait_for_trace(TRACE, "weekend_hub_ready type=1", process)
    assert_ordered(
        lines,
        [
            "race_system_menu FUN_00523150 reset=0 menu=1 separator=1 genuine=1",
            "race_system_menu_popup menures=0x84 textres=0x2524 text=Help loadmenu=1 loadstring=4 insert=1",
            "race_system_menu_popup menures=0x81 textres=0x2523 text=Options loadmenu=1 loadstring=7 insert=1",
            "race_system_menu_popup menures=0x83 textres=0x2522 text=File loadmenu=1 loadstring=4 insert=1",
        ],
    )
    captions = system_menu_captions(hwnd)
    for index, caption in enumerate(captions):
        if caption == "File":
            assert captions[index + 1:index + 3] == ["Options", "Help"], captions
            break
    else:
        raise AssertionError(f"File/Options/Help system-menu popups missing: {captions}")


def test_weekend_hub_draws_visible_track_view_shell(boottrace_process):
    """The first hub paint is genuine FUN_0050b460 structure, not the old
    empty draw stub: load pgmfont/stlites, paint pit_boy.pcx, copy the
    framebuffer into the composition buffer, draw the venue plus the two
    session resource strings in the 20x16 pgmfont glyph format, then draw
    the weather sprite and present. This test initially reproduces the
    missing-visible-shell defect through the trace contract."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    for _ in range(2):
        post_key(hwnd, WM_KEYDOWN, 0x0d)
        post_key(hwnd, WM_KEYUP, 0x0d)
        time.sleep(0.3)
    lines = wait_for_trace(TRACE, "weekend_hub_ready type=1", process)
    assert_ordered(
        lines,
        [
            "weekend_hub_assets file=pgmfont.edy bytes=0x2e40 result=1",
            "weekend_hub_assets file=stlites.edy bytes=0x1a40 result=1",
            "weekend_hub_draw FUN_0050b460 type=1",
            "pcx411de0 file=pit_boy.pcx result=1 rows=460 width=640 decode=1 repaint=0",
            "weekend_hub_background file=pit_boy.pcx flags=4 decoded=1",
            "weekend_hub_framebuffer_copy FUN_004126e0 bytes=0x47b80",
            "weekend_hub_text role=venue x=128 y=347",
            "weekend_hub_text text=FREE x=128 y=372",
            "weekend_hub_text text=PRACTICE x=128 y=398",
            "weekend_hub_weather sprite=0x4e x=128 y=420",
            "weekend_hub_render_probe venue=1 session0=1 session1=1 weather=1",
            "weekend_hub_present type=1",
        ],
    )


def test_weekend_hub_start_enters_live_session_control_screen(boottrace_process):
    """The first hub activation is the real FUN_0050bca0 chain: FUN_00480420
    enters FUN_004805b0, whose live-observed control population is control
    zero plus twenty-six session controls. This initially exposes the shell's
    compressed direct-to-sim start."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    for _ in range(2):
        post_key(hwnd, WM_KEYDOWN, 0x0d)
        post_key(hwnd, WM_KEYUP, 0x0d)
        time.sleep(0.3)
    wait_for_trace(TRACE, "weekend_hub_ready type=1", process)
    post_key(hwnd, WM_KEYDOWN, 0x0d)
    post_key(hwnd, WM_KEYUP, 0x0d)
    lines = wait_for_trace(TRACE, "race_session_entry_final FUN_004a1850", process)
    assert_ordered(
        lines,
        [
            "weekend_hub_action FUN_0050bab0 type=1 start=1",
            "session_start_chain FUN_0050bca0",
            "session_start_preprocess FUN_00480420 focus=0",
            "session_transition FUN_004a2080 target=FUN_004805b0 restore=1",
            "session_palette_probe FUN_004112e0 result=0",
            "session_palette_fade FUN_004a2100 target=FUN_004805b0 steps=0x16 decrement=0x0c",
            "race_session_screen_entry FUN_004805b0 draw=FUN_00481250 action=FUN_00483730",
            "race_session_entry_state byte67db2a=1 dword71be78=0 word61b262=2",
            "race_session_entry_copy count=39 stride=0x606 fields=0,2,10 target=0x645d10",
            "race_session_prepare481050 result=1 calls=1 genuine=1",
            "race_window_state4f5890 id=1 index=-1 active=0 genuine=1",
            "race_key_one_icon_cycle4810e0 result=1 control_write=1 code=0x27 cycle=1 window=0 genuine=1",
            "race_session_prepare_sound4b3530 index=0x27 result=0 playback=0 current=0 loadstring=0 fileplay=0 genuine=1",
            "control_registration44e120 draw=0x481250 action=0x483730 fallback=0x480d60 modebyte=0xb genuine=FUN_0044e0e0",
            "race_session_control index=1 type=17 id=25 left=359 top=400 right=389 bottom=428 key=112 image=1",
            "race_session_control index=9 type=9 id=7 left=580 top=400 right=634 bottom=430 key=0",
            "race_session_control index=16 type=4 id=29 left=580 top=429 right=610 bottom=459 key=16397",
            "race_session_control index=18 type=17 id=31 left=609 top=0 right=639 bottom=28 key=119 image=51",
            "race_session_control index=19 type=3 id=55 left=420 top=408 right=449 bottom=428 key=0",
            "race_session_control index=23 type=4 id=80 left=420 top=408 right=440 bottom=428 key=0",
            "race_session_population controls=27",
            "race_window_activation4f7d80 slot=0 object_set=1 enabled=1 callbacks=0x481250,0x483730,0x480d60 genuine=1",
            "race_session_entry_tail calls=FUN_00509e50,FUN_0050ac70,FUN_0050abc0,FUN_004f8c70",
            "race_session_entry_modebranch byte66d264=0 target=FUN_004f4b70",
            "race_session_entry_restore FUN_004f55b0",
            "race_session_entry_final FUN_004a1850 word61b26e=1 uibatch=1 uirestore=1",
            "session_transition_restore FUN_004f55b0",
            "session_start_preprocess_tail byte66d1a8=0 dword66d3b8=1 controlled=1",
            "session_wait1500 FUN_00507f90 mode=0 dormant=1",
        ],
    )
    population_position = next(
        index for index, line in enumerate(lines) if "race_session_population controls=27" in line
    )
    assert not any("race_tick_register" in line for line in lines[population_position:]), (
        "the genuine session screen must wait for its own id-0x1d start control"
    )
    post_key(hwnd, WM_KEYDOWN, 0x0d)
    post_key(hwnd, WM_KEYUP, 0x0d)
    lines = wait_for_trace(TRACE, "race_session_ready ticks=active", process)
    assert_ordered(
        lines,
        [
            "race_session_population controls=27",
            "race_session_action FUN_00483730 case=0x1d start_sim genuine=1",
            "session_sim_start FUN_004875c0",
            "race_tick_register divisor=5 slot=0 genuine=FUN_00407790",
            "race_session_ready ticks=active",
        ],
    )


def test_type1_window_creation_lane_populates_oracle_record(boot_exe):
    """The nonzero word-0x66d264 session-entry lane reaches FUN_004f6310.
    The test seam only selects that already-oracle lane; allocation and the
    type/object/enabled writes must come from genuine shared creator memory."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_TYPE1_WINDOW"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    hwnd = None
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        wait_for_trace(TRACE, "weekend_hub_ready type=1", process)
        press_enter(hwnd, 0.2)
        lines = wait_for_trace(TRACE, "race_session_entry_restore FUN_004f55b0", process)
        assert_ordered(
            lines,
            [
                "race_session_entry_modebranch byte66d264=1 target=FUN_004f6310",
                "race_type1_window_create4f6310 result=1 slot=1 duplicate=0 memory=14 object=controlled genuine=FUN_004f78a0",
                "race_window_state4f5890 id=1 index=1 active=1 genuine=1",
                "race_session_entry_restore FUN_004f55b0",
            ],
        )
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()
        if process.poll() is None:
            process.kill()
            process.wait()
        process.wait()


def test_race_screen_control_reachable_through_dynamic_session_icons(boottrace_process):
    """Ordinary mouse input reaches the race-screen transition: in the type-five
    race session, the id-0x46 anchor icon cycles the dynamic icon bank through FUN_00481810,
    and bank two makes the first repurposed icon the visible id-0x1a control."""
    import time as _time
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    for _ in range(2):
        post_key(hwnd, WM_KEYDOWN, 0x0d)
        post_key(hwnd, WM_KEYUP, 0x0d)
        time.sleep(0.3)
    wait_for_trace(TRACE, "weekend_hub_ready type=1", process)
    for _ in range(3):
        start_running_session(process, hwnd)
        end_running_session_ok(process, hwnd)
        _time.sleep(0.2)
    complete_formation_pit_confirm(process, hwnd)
    start_running_session(process, hwnd)
    complete_empty_mode4_session(process, hwnd)

    before = trace_lines(TRACE)
    population_count = sum("race_session_population controls=27" in line for line in before)
    press_enter(hwnd, 0.2)
    if any("race_startlights_register FUN_0050b920" in line for line in trace_lines(TRACE)):
        for _ in range(6):
            post_key(hwnd, 0x113, 1)
        wait_for_trace(TRACE, "race_startlights_complete green=5 timer3=700", process, timeout=30)
        post_key(hwnd, 0x113, 3)
    wait_for_trace_count(TRACE, "race_session_population controls=27", population_count + 1, process)

    for bank in (1, 2):
        post_mouse(hwnd, WM_MOUSEMOVE, 405, 440)
        post_mouse(hwnd, WM_LBUTTONDOWN, 405, 440)
        post_mouse(hwnd, WM_LBUTTONUP, 405, 440)
        wait_for_trace(TRACE, f"race_session_dynamic_bank bank={bank} lane=1", process)

    for toggle_count in (1, 2, 3):
        post_mouse(hwnd, WM_MOUSEMOVE, 560, 440)
        post_mouse(hwnd, WM_LBUTTONDOWN, 560, 440)
        post_mouse(hwnd, WM_LBUTTONUP, 560, 440)
        wait_for_trace_count(TRACE, "race_type1_toggle_tail", toggle_count, process)

    post_mouse(hwnd, WM_MOUSEMOVE, 440, 440)
    post_mouse(hwnd, WM_LBUTTONDOWN, 440, 440)
    post_mouse(hwnd, WM_LBUTTONUP, 440, 440)
    lines = wait_for_trace(TRACE, "race_screen_transition result=1", process)
    assert_ordered(
        lines,
        [
            "race_session_prepare481050 result=1 calls=1 genuine=1",
            "race_window_state4f5890 id=1 index=-1 active=0 genuine=1",
            "race_key_one_icon_cycle4810e0 result=1 control_write=1 code=0x27 cycle=1 window=0 genuine=1",
            "race_session_prepare_sound4b3530 index=0x27 result=0 playback=0 current=0 loadstring=0 fileplay=0 genuine=1",
            "race_session_action FUN_00483730 case=0x46 dynamic_bank=2 genuine=1",
            "race_session_dynamic481810 result=1 bank=2 lane=1",
            "race_session_action FUN_00483730 case=0x1b type1_toggle index=-1 active=0 genuine=1",
            "race_type1_window_create4f6310 result=1 slot=1 duplicate=0 memory=14 object=controlled genuine=FUN_004f78a0",
            "race_window_state4f5890 id=1 index=1 active=1 genuine=1",
            "race_type1_toggle_tail",
            "race_session_action FUN_00483730 case=0x1b type1_toggle index=1 active=1 genuine=1",
            "race_type1_window_close4f4b70 id=1 slot=1 memory=4 genuine=FUN_004f5250",
            "race_type1_toggle_tail",
            "race_session_action FUN_00483730 case=0x1b type1_toggle index=-1 active=0 genuine=1",
            "race_type1_window_create4f6310 result=1 slot=1 duplicate=0 memory=14 object=controlled genuine=FUN_004f78a0",
            "race_window_state4f5890 id=1 index=1 active=1 genuine=1",
            "race_type1_toggle_tail",
            "race_session_action FUN_00483730 case=0x1a race_screen genuine=1",
            "race_screen_modebranch result=1 state54df34=1 session=0 transition=1",
            "race_screen_transition result=1",
            "race_screen_transition_media4edd10 close=0 sound=1 final=0 genuine=FUN_004edd10",
            "race_screen_transition_tail target=FUN_004875c0 genuine=1",
        ],
    )


def test_end_session_native_dialog_confirm(boottrace_process):
    """Escape in the running session is the genuine FUN_00483730 case 0x16:
    it opens the native End Session MessageBox and OK completes the session."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    for _ in range(2):
        post_key(hwnd, WM_KEYDOWN, 0x0d)
        post_key(hwnd, WM_KEYUP, 0x0d)
        time.sleep(0.3)
    wait_for_trace(TRACE, "weekend_hub_ready type=1", process)
    for _ in range(2):
        post_key(hwnd, WM_KEYDOWN, 0x0d)
        post_key(hwnd, WM_KEYUP, 0x0d)
        time.sleep(0.2)
    wait_for_trace(TRACE, "race_session_ready ticks=active", process)
    post_key(hwnd, WM_KEYDOWN, 0x1b)
    post_key(hwnd, WM_KEYUP, 0x1b)
    dialog = wait_for_dialog(process, "End Session")
    click_dialog_button(dialog, IDOK)
    lines = wait_for_trace(TRACE, "weekend_hub_ready type=2", process)
    assert_ordered(
        lines,
        [
            "race_session_action FUN_00483730 case=0x16 end_session_dialog genuine=1",
            "end_session_dialog FUN_0044d760 title=End Session style=0x2001",
            "end_session_confirm result=1 cleanup=FUN_004f4b30 controlled=1",
            "write_session_type inc byte66dc37=2",
            "weekend_hub_ready type=2",
        ],
    )


def test_type2_hub_entry_resumes_after_prior_end_session(boottrace_process):
    """FUN_0050bca0 ends in FUN_004875a0. Because the End Session pause path
    leaves the genuine 0x638cf4 resume latch set, one Enter at the type-two
    hub both enters qualifying and restarts the sim without a second press."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    for _ in range(2):
        press_enter(hwnd, 0.3)
    wait_for_trace(TRACE, "weekend_hub_ready type=1", process)
    start_running_session(process, hwnd)
    end_running_session_ok(process, hwnd)
    wait_for_trace(TRACE, "weekend_hub_ready type=2", process)
    press_enter(hwnd, 0.2)
    lines = wait_for_trace_count(TRACE, "race_session_ready ticks=active", 2, process, timeout=5)
    hub_index = next(index for index, line in enumerate(lines) if "weekend_hub_ready type=2" in line)
    tail = lines[hub_index:]
    assert sum("input kind=keydown key=13" in line for line in tail) == 1
    assert_ordered(
        tail,
        [
            "race_session_population controls=27",
            "race_session_resume FUN_004875a0 target=FUN_004875c0 genuine=1",
            "race_session_ready ticks=active",
        ],
    )


def test_session_start_control_pauses_and_end_dialog_cancel_resumes(boottrace_process):
    """The id-0x1d control is pause/resume while running, not End Session.
    Escape opens the native dialog; Cancel resumes through FUN_004875a0."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    for _ in range(2):
        press_enter(hwnd, 0.3)
    wait_for_trace(TRACE, "weekend_hub_ready type=1", process)
    start_running_session(process, hwnd)
    press_enter(hwnd)
    lines = wait_for_trace(TRACE, "race_control_strip_draw control=0x1d cell=0x24 x=580 y=429 repaint=1", process)
    assert_ordered(
        lines,
        [
            "race_session_action FUN_00483730 case=0x1d start_sim genuine=1",
            "race_control_strip_draw control=0x1d cell=0x25 x=580 y=429 repaint=1",
            "race_session_action FUN_00483730 case=0x1d pause_sim genuine=1",
            "race_session_pause FUN_00487760 clear_modebit=0x100 close_timer genuine=1",
            "race_control_strip_draw control=0x1d cell=0x24 x=580 y=429 repaint=1",
        ],
    )
    press_enter(hwnd)
    lines = wait_for_trace_count(
        TRACE, "race_session_action FUN_00483730 case=0x1d start_sim genuine=1", 2, process
    )
    lines = wait_for_trace_count(
        TRACE, "race_tick_register divisor=5 slot=0 genuine=FUN_00407790", 2, process
    )
    assert_ordered(
        lines,
        [
            "race_session_pause FUN_00487760 clear_modebit=0x100 close_timer genuine=1",
            "race_session_action FUN_00483730 case=0x1d start_sim genuine=1",
            "race_tick_register divisor=5 slot=0 genuine=FUN_00407790",
        ],
    )
    press_key_escape(hwnd)
    dialog = wait_for_dialog(process, "End Session")
    click_dialog_button(dialog, IDCANCEL)
    lines = wait_for_trace(TRACE, "end_session_cancel result=2", process)
    assert_ordered(
        lines,
        [
            "race_session_action FUN_00483730 case=0x16 end_session_dialog genuine=1",
            "end_session_dialog FUN_0044d760 title=End Session style=0x2001",
            "end_session_cancel result=2",
            "race_session_resume FUN_004875a0 target=FUN_004875c0 genuine=1",
        ],
    )
    cancel_index = next(index for index, line in enumerate(lines) if "end_session_cancel result=2" in line)
    tail = '\n'.join(lines[cancel_index:])
    assert "write_session_type inc byte66dc37=2" not in tail


def test_race_type5_start_lights_gate_session_screen(boot_exe):
    """The race hub does not enter FUN_00480420 directly. FUN_0050bab0
    registers the FUN_0050b920 light animation; only the completed light
    sequence schedules FUN_0050bcc0, which then enters the session screen."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "5"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        wait_for_trace(TRACE, "weekend_hub_ready type=5", process)
        press_enter(hwnd)
        lines = wait_for_trace(TRACE, "race_startlights_register FUN_0050b920 divisor=8", process)
        assert "race_session_population controls=27" not in '\n'.join(lines), (
            "the race session screen appeared before the start-light sequence"
        )
        for _ in range(6):
            post_key(hwnd, 0x113, 1)
        lines = wait_for_trace(TRACE, "race_startlights_complete green=5 timer3=700", process)
        assert_ordered(
            lines,
            [
                "race_startlight count=1 sprite=4 x=436",
                "race_startlight count=5 sprite=0 x=176",
                "race_startlights_complete green=5 timer3=700",
            ],
        )
        post_key(hwnd, 0x113, 3)
        lines = wait_for_trace(TRACE, "race_session_population controls=27", process)
        assert_ordered(
            lines,
            [
                "race_start_go FUN_0050bcc0",
                # Oracle head: FUN_004076a0 is KillTimer(window,3).
                "race_start_killtimer FUN_004076a0 timer=3 genuine=1",
                "race_start_prepare FUN_0050bd90 lane=local team=0 genuine=1",
                # FUN_0050bd90 resolves the local team first; oracle
                # FUN_0050bcc0 then invokes FUN_0050be40(0) unconditionally,
                # so both resolutions appear in order before the state writes.
                "race_focus_resolve50be40 team=0 seat=0 car=0 genuine=1",
                "race_focus_resolve50be40 team=0 seat=0 car=0 genuine=1",
                "race_start_state word66d3bc=0 word66de62=0 byte66d260=0 word67d82e=0 copy6dc704=0 genuine=1",
                # Genuine FUN_0045c0a0 head: the weighted caps sum is
                # caps[14]*10+caps[13]*7+caps[11]*5+caps[17]*3+caps[12]+caps[18]
                # = 70+49+30+18+16+2 = 185 from the static caps table; the
                # unconditional 13-team/3-seat/19-attribute normalization
                # reads 741 bytes and skips all of them in the fresh-career
                # state because the initialized per-team availability table
                # already accepts most generated attribute values. The genuine
                # attribute accessor's 7/8 column swap makes eighteen probes
                # normalize transiently; the oracle stack-copy writeback means
                # those normalization writes do not persist after each seat.
                "mass_recompute45c0a0 arg=1 weighted=185 attr_reads=741 skips=723 writes=18 genuine_head=1 tail_genuine=1",
                # Oracle tail: every team/seat pair resolves its driver
                # through genuine FUN_004417d0 (team byte 0x6adb21, seat
                # byte 0x6adb22). 36 of 39 seats resolve - exactly matching
                # the 36-car race session bound, since seats without an
                # assigned driver never enter the session.
                "mass_recompute45c0a0_drivers scans=39 resolved=36 lookup=FUN_004417d0 genuine=1",
                # Driver-form reconciliation (oracle 0x45c61c-0x45c7bd):
                # team zero is the controlled team, all three seats resolve,
                # race byte +0x93 is two and current weather is zero. The
                # unified 0x6b4780 backing carries the initialized form bytes
                # 3/2/3/2 for seats zero and one and 2/1/2/1 for seat two,
                # exactly the FUN_004d1cb0 targets, so no difference, flag or
                # accumulator penalty is produced.
                "mass_recompute45c0a0_form controlled=3 drivers=3 racebyte93=2 weather=0 seatbytes=(03020302,03020302,02010201) diffs=(0,0,0) flags=0 genuine=1",
                # The genuine controlled-team tail subtracts sixteen missing
                # part penalties per controlled seat and both zeroed team
                # shortfall penalties, then adds the position/mode/setup terms.
                # Non-controlled team twelve seat two is unchanged at 4761.
                "mass_recompute45c0a0_tail wear=48 classpen=0 reliability=0 first=(3611,513,2612,784) last=(4761,513,2552,779) genuine=1",
                "mass_recompute45c0a0_acc first=3611 last=4761 genuine_sections=1",
                # Oracle FUN_0050c2f0 rescores the 39-car session bound through
                # genuine FUN_004952d0 (the three driverless seats return
                # without writes) and copies the six setup table words; the
                # harness setup-table producer is a controlled boundary, so
                # the copied words are honestly zero here.
                "race_setup_copy50c2f0 cars=39 rescored=36 car0_3a=0 car0_2e=0 genuine=1",
                # Oracle lane selection: word 0x67d9d6 is zero at race start,
                # so the ordinary FUN_00518b90 asset-load lane runs before
                # the FUN_00480420 session entry.
                # FUN_00518b90 loads the six session asset files through real
                # reads; lrgslide.edy is genuinely absent from the supplied
                # assets and the oracle ignores the read result.
                "race_start_lane word67d9d6=0 target=FUN_00518b90 tmprace=1 phasebut=1 general=1 racebutt=1 slidebar=1 carcrash=1 lrgslide=0 genuine=1",
                "race_start_entry FUN_00480420",
                "session_transition FUN_004a2080 target=FUN_004805b0 restore=1",
                "session_palette_fade FUN_004a2100 target=FUN_004805b0 steps=0x16 decrement=0x0c",
                "race_session_population controls=27",
            ],
        )
        press_enter(hwnd)
        wait_for_trace(TRACE, "race_session_ready ticks=active", process)
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()


def test_race_type61_network_packet_uses_root_dispatch(boot_exe):
    """With the controlled network object seam present, the genuine type-0x61
    producer must lower its send through reconstructed FUN_00506c40 rather
    than stopping at counted send arguments."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "2"
    env["GPM2_BOOT_TEST_NETWORK"] = "0"
    env["GPM2_BOOT_TEST_NETWORK_OBJECT"] = "1"
    env["GPM2_BOOT_TEST_NETWORK_PACKET"] = "1"
    env["GPM2_BOOT_TEST_RELEASE_FINISH"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        start_running_session(process, hwnd)
        lines = wait_for_trace(TRACE, "network_car_packet FUN_004a9310", process, timeout=10)
        line = next(line for line in lines if "network_car_packet FUN_004a9310" in line)
        assert "count=1 length=2 type=0x61 target=0xfd" in line, line
        assert "root=1 entered=1 early=0 payload=2 recips=1-1 mask=2 object=controlled genuine=1" in line, line
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()
        if process.poll() is None:
            process.kill()
            process.wait()
        process.wait()


def test_race_type5_start_networkhead_send(boot_exe):
    """Oracle head at 0x50bccb-0x50bce7: with the network primary nonzero the
    race start-go invokes FUN_005329d0 directly with type 0x73 before the
    focus resolution, bypassing the FUN_00532960 freeze/session/bit-8 gate.
    The send composition is genuine; lower transport stays counted."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "5"
    env["GPM2_BOOT_TEST_NETWORK"] = "0"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        wait_for_trace(TRACE, "weekend_hub_ready type=5", process)
        press_enter(hwnd)
        wait_for_trace(TRACE, "race_startlights_register FUN_0050b920 divisor=8", process)
        for _ in range(6):
            post_key(hwnd, 0x113, 1)
        wait_for_trace(TRACE, "race_startlights_complete green=5 timer3=700", process)
        post_key(hwnd, 0x113, 3)
        lines = wait_for_trace(TRACE, "race_start_networkhead", process)
        assert_ordered(
            lines,
            [
                "race_start_go FUN_0050bcc0",
                "race_start_killtimer FUN_004076a0 timer=3 genuine=1",
                "race_start_networkhead FUN_005329d0 type=0x73 result=",
                "race_start_prepare FUN_0050bd90",
            ],
        )
        assert any("race_start_networkhead FUN_005329d0 type=0x73 result=1" in line
                   for line in lines), lines[-40:]
        # With the secondary dword clear the genuine FUN_0050bd90 network lane
        # fires; the override seeds no players, so the per-player loop is empty
        # and the zero-team resolution quirk follows.
        lines = wait_for_trace(TRACE, "race_start_prepare", process)
        assert any("race_start_prepare FUN_0050bd90 lane=network players=0 genuine=1" in line
                   for line in lines), lines[-40:]
    finally:
        if process.poll() is None:
            try:
                user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()
        if process.poll() is None:
            process.kill()
            process.wait()
        process.wait()


def test_race_weekend_bit3_network_preparation(boot_exe):
    """Argument two sets mode bit three in FUN_00480000. The oracle FUN_00480090
    then invokes FUN_00486220 and FUN_00487180 before focus selection and enters
    FUN_00523130 rather than the local FUN_0050add0 orchestrator. The entry
    argument is a harness seam because the real network setup path is outside
    the single-player boot flow; the preparation mutations are genuine."""
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_RACE_ENTRY_ARG"] = "2"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    hwnd = 0
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        press_enter(hwnd)
        wait_for_trace(TRACE, "session_select_ready", process)
        press_enter(hwnd)
        lines = wait_for_trace(TRACE, "race_system_menu_reset523130", process, timeout=15)
        assert_ordered(
            lines,
            [
                "race_weekend_entry test_override arg=2",
                "race_weekend FUN_00480000 arg=2 modeword66e508=0x8",
                "race_session_network_init486220 lane=1 limit=90 tail=26 marker=2 carbound=12 genuine=FUN_00486220",
                "race_network_prepare487180 result=1 cars=39",
                "race_system_menu_reset523130 FUN_00523130 window=1 genuine=1",
            ],
        )
        prepare_lines = [line for line in lines if "race_network_prepare487180 result=1" in line]
        assert prepare_lines, lines[-40:]
        assert "carbound=39" in prepare_lines[-1]
        assert "timing=39" in prepare_lines[-1]
        prepare_index = max(index for index, line in enumerate(lines)
                            if "race_network_prepare487180" in line)
        assert not any("race_weekend_orchestrate target=FUN_0050add0" in line
                       for line in lines[prepare_index:]), lines[prepare_index:]
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()
        if process.poll() is None:
            process.kill()
            process.wait()
        process.wait()


def test_weekend_hub_waits_for_start_before_sim(boottrace_process):
    """The track-view weekend hub is a genuine oracle screen, not a direct
    jump into the running session: FUN_00480000 reaches the FUN_0050add0
    orchestrator and FUN_0050b100 registers the hub whose continue control
    is FUN_0050bab0. No sim timer exists before that start control fires;
    the first activation starts the session and only then does the shell
    register the per-tick race loop."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    for _ in range(2):
        post_key(hwnd, WM_KEYDOWN, 0x0d)
        post_key(hwnd, WM_KEYUP, 0x0d)
        import time as _time
        _time.sleep(0.3)
    lines = wait_for_trace(TRACE, "weekend_hub_ready type=1", process)
    assert_ordered(
        lines,
        [
            "race_weekend FUN_00480000 arg=4 modeword66e508=0x0",
            "weekend_orchestrator FUN_0050add0 arg=0 type=1",
            "weekend_hub_screen FUN_0050b100 type=1",
            "weekend_hub_ready type=1",
        ],
    )
    text = TRACE.read_text(encoding="latin-1")
    assert "race_tick_register" not in text, (
        "the sim timer started before the genuine hub start control"
    )
    lines = start_running_session(process, hwnd)
    assert_ordered(
        lines,
        [
            "weekend_hub_action FUN_0050bab0 type=1 start=1",
            "race_tick_register divisor=5 slot=0 genuine=FUN_00407790",
            "race_session_ready",
        ],
    )


def test_weekend_hub_skips_disabled_practice(boottrace_process):
    """Customise bits feed the genuine FUN_0050b100 bit test: clearing the
    Free Practice checkbox clears bit zero of byte 0x6b4756, so the hub
    skips type one, increments the session byte and enters qualifying
    (type two) without ever presenting a type-one hub."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    # First customise checkbox: inclusive rectangle (136,220)-(196,264).
    post_mouse(hwnd, WM_MOUSEMOVE, 150, 230)
    post_mouse(hwnd, WM_LBUTTONDOWN, 150, 230)
    post_mouse(hwnd, WM_LBUTTONUP, 150, 230)
    lines = wait_for_trace(TRACE, "race_announcement_checkbox control=3 state=0", process)
    assert_ordered(lines, ["race_announcement_checkbox control=3 state=0"])
    for _ in range(2):
        post_key(hwnd, WM_KEYDOWN, 0x0d)
        post_key(hwnd, WM_KEYUP, 0x0d)
        import time as _time
        _time.sleep(0.3)
    lines = wait_for_trace(TRACE, "weekend_hub_ready type=2", process)
    assert_ordered(
        lines,
        [
            "weekend_orchestrator FUN_0050add0 arg=0 type=1",
            "weekend_hub_skip type=1 bit=0 next=2",
            "weekend_orchestrator FUN_0050add0 arg=0 type=2",
            "weekend_hub_ready type=2",
        ],
    )
    assert "weekend_hub_ready type=1" not in TRACE.read_text(encoding="latin-1")


def test_weekend_end_qualifying_enters_results_before_type3(boottrace_process):
    """Oracle end-session behavior for normal qualifying is type-special:
    FUN_00483730's confirmed type-two branch enters FUN_004a8f30/FUN_004a8f00
    rather than FUN_0050beb0, so byte 0x66dc37 does not increment until the
    results-screen FUN_004aa050 continue action."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    import time as _time
    for _ in range(2):
        post_key(hwnd, WM_KEYDOWN, 0x0d)
        post_key(hwnd, WM_KEYUP, 0x0d)
        _time.sleep(0.3)
    wait_for_trace(TRACE, "weekend_hub_ready type=1", process)
    start_running_session(process, hwnd)
    end_running_session_ok(process, hwnd)
    wait_for_trace(TRACE, "weekend_hub_ready type=2", process)
    start_running_session(process, hwnd)
    end_running_session_ok(process, hwnd, continue_qualifying_results=False)
    lines = wait_for_trace(TRACE, "qualifying_end_results_ready type=2", process)
    assert_ordered(
        lines,
        [
            "write_session_type inc byte66dc37=2",
            "end_session_confirm result=1",
            "qualifying_end_results_entry FUN_004a8f30 type=2",
            "qualifying_end_results_tail FUN_004a8f00 word651b48=1",
            "qualifying_end_results_ready type=2",
        ],
    )
    text = TRACE.read_text(encoding="latin-1")
    assert "write_session_type inc byte66dc37=3" not in text
    press_enter(hwnd, 0.2)
    lines = wait_for_trace(TRACE, "weekend_hub_ready type=3", process)
    assert_ordered(
        lines,
        [
            "qualifying_skip_results_action FUN_004aa050 type=2",
            "write_session_type inc byte66dc37=3",
            "weekend_hub_ready type=3",
        ],
    )


def test_weekend_hub_disabled_qualifying_uses_results_autosession(boottrace_process):
    """A disabled qualifying session is not a dead end in the oracle.
    FUN_0050b100 deliberately exits after FUN_0050c410 because the type-two
    preprocessing chain FUN_0050c5f0/FUN_0050c600 owns the path: it opens
    the FUN_004a8f30 results screen and starts the sim through FUN_004875c0.
    That screen's genuine FUN_004aa050 continue increments byte 0x66dc37 and
    returns to FUN_0050b100 for the next session."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    # Second customise checkbox (Qualifying): inclusive rectangle
    # (136,268)-(196,312).
    post_mouse(hwnd, WM_MOUSEMOVE, 150, 278)
    post_mouse(hwnd, WM_LBUTTONDOWN, 150, 278)
    post_mouse(hwnd, WM_LBUTTONUP, 150, 278)
    wait_for_trace(TRACE, "race_announcement_checkbox control=4 state=0", process)
    import time as _time
    for _ in range(2):
        post_key(hwnd, WM_KEYDOWN, 0x0d)
        post_key(hwnd, WM_KEYUP, 0x0d)
        _time.sleep(0.3)
    wait_for_trace(TRACE, "weekend_hub_ready type=1", process)
    # Start and end practice; completion makes the orchestrator enter the
    # disabled type-two hub branch.
    start_running_session(process, hwnd)
    end_running_session_ok(process, hwnd)
    lines = wait_for_trace(TRACE, "qualifying_skip_results_ready type=2", process)
    assert_ordered(
        lines,
        [
            "write_session_type inc byte66dc37=2",
            "weekend_orchestrator FUN_0050add0 arg=0 type=2",
            "weekend_hub_skip type=2 bit=0 target=FUN_0050c5f0",
            "qualifying_skip_results_entry FUN_004a8f30 type=2",
            "race_tick_register divisor=5 slot=0 genuine=FUN_00407790",
            "qualifying_skip_results_ready type=2",
        ],
    )
    # One continue activation performs the genuine FUN_004aa050 increment
    # and returns to the hub logic, where enabled warm-up type three is
    # presented normally.
    post_key(hwnd, WM_KEYDOWN, 0x0d)
    post_key(hwnd, WM_KEYUP, 0x0d)
    lines = wait_for_trace(TRACE, "weekend_hub_ready type=3", process)
    assert_ordered(
        lines,
        [
            "qualifying_skip_results_action FUN_004aa050 type=2",
            "write_session_type inc byte66dc37=3",
            "qualifying_results_scan FUN_004aa140 state2=0 detail=0 count=",
            "qualifying_skip_results_continue FUN_004aa140 target=FUN_0050b100",
            "weekend_hub_ready type=3",
            "qualifying_results_posthub FUN_00526e60",
        ],
    )


def test_weekend_hub_formation_direct_and_skip_tail(boottrace_process):
    """The formation edge inside FUN_0050b100 is conditional, not automatic:
    when warm-up, formation and race are all disabled, the skip from type
    three to type four takes the direct FUN_0050add0 path; the later disabled
    type five enters FUN_0050bf20 directly rather than the FUN_0050bf00
    launcher used by normal race completion."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    # Disable warm-up (control 5), formation lap (control 6) and race
    # (control 7), leaving practice and qualifying enabled.
    for x, y in ((150, 326), (330, 230), (330, 278)):
        post_mouse(hwnd, WM_MOUSEMOVE, x, y)
        post_mouse(hwnd, WM_LBUTTONDOWN, x, y)
        post_mouse(hwnd, WM_LBUTTONUP, x, y)
    import time as _time
    _time.sleep(0.3)
    for _ in range(2):
        post_key(hwnd, WM_KEYDOWN, 0x0d)
        post_key(hwnd, WM_KEYUP, 0x0d)
        _time.sleep(0.3)
    wait_for_trace(TRACE, "weekend_hub_ready type=1", process)
    for _ in range(2):
        start_running_session(process, hwnd)
        end_running_session_ok(process, hwnd)
        _time.sleep(0.2)
    lines = wait_for_trace(TRACE, "post_session_screen FUN_004a77e0", process)
    assert_ordered(
        lines,
        [
            "write_session_type inc byte66dc37=3",
            "weekend_hub_skip type=3 bit=0 next=4",
            "weekend_hub_formation_direct target=FUN_0050add0",
            "weekend_orchestrator FUN_0050add0 arg=0 type=4",
            "weekend_hub_skip type=4 bit=0 next=5",
            "weekend_orchestrator FUN_0050add0 arg=0 type=5",
            "weekend_orchestrator_type5_word66d252=0 genuine=1",
            "weekend_orchestrator_carpack FUN_00522300 arg=0 type=5 scanned=39 controlled=3 writes=3 preserved=0 firstfuel=21 dead489a20=0 genuine=1",
            "weekend_hub_skip type=5 bit=0 target=FUN_0050bf20",
            "race_weekend_tail target=FUN_004a77e0 post_session genuine=1",
            "post_session_screen FUN_004a77e0",
        ],
    )
    text = TRACE.read_text(encoding="latin-1")
    assert "race_weekend_baseline FUN_00488930 arg=0 result=1 cars=39 scale=58 cap0=23" in text
    assert "race_weekend_launcher FUN_0050bf00" not in text


def test_race_weekend_session_ticks_advance_the_sim(boottrace_process):
    """The per-tick race loop integration: the genuine hub start action
    registers the tick callback through the FUN_00407790-divisor path
    (timer1 slot 0), and each tick runs the reconstructed
    frame tick over the 39-car array - lap clock cascade, session timer
    jitter and minute rollovers are genuine reconstructed arithmetic.
    WM_TIMER posts pump sim time faster than real time."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    for _ in range(2):
        post_key(hwnd, WM_KEYDOWN, 0x0d)
        post_key(hwnd, WM_KEYUP, 0x0d)
        import time as _time
        _time.sleep(0.3)
    wait_for_trace(TRACE, "weekend_hub_ready type=1", process)
    lines = start_running_session(process, hwnd)
    assert_ordered(
        lines,
        [
            "race_session_setup cars=0x27 stride=0x606 tilemap=0x47b80",
            "weekend_hub_action FUN_0050bab0 type=1 start=1",
            "race_tick_register divisor=5 slot=0 genuine=FUN_00407790",
        ],
    )
    release_both_player_cars_input(process, hwnd)
    for _ in range(1300):
        post_key(hwnd, 0x113, 1)  # WM_TIMER wParam=1 pumps the tick
    lines = wait_for_trace(TRACE, "race_minute", process, timeout=20)
    assert_ordered(
        lines,
        [
            "race_tick first=1",
            "race_minute",
        ],
    )
    first_tick = next(line for line in lines if "race_tick first=1" in line)
    assert "result=2 scanned=39 selected_skipped=37 lapclock=2 speedsteps=2 helpercalls=2" in first_tick, first_tick
    lines = trace_lines(TRACE)
    assert any("race_manual_release52f410 car=0 seat=0 team=0" in line for line in lines), lines[-80:]
    assert any("race_manual_release52f410 car=1 seat=1 team=0" in line for line in lines), lines[-80:]
    assert any("race_release tick=17 seat=0 team=1 car=3" in line for line in lines), lines[-20:]


def test_manual_player_release_networkhead_packet_replaces_local_release(boot_exe):
    """Oracle head lane at 0x52f41c-0x52f462: with both network dwords
    nonzero the manual release emits the type-0x39 packet carrying the seat
    and team bytes and returns before any local processing - no positioning,
    no validation, no control redraw."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "2"
    env["GPM2_BOOT_TEST_NETWORK"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        start_running_session(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 470, 440)
        post_mouse(hwnd, WM_LBUTTONDOWN, 470, 440)
        post_mouse(hwnd, WM_LBUTTONUP, 470, 440)
        lines = wait_for_trace(TRACE, "race_manual_release52f410_networkhead", process, timeout=10)
        # The packet bytes mirror the harness flat focus state under the network
        # override; the oracle-ordering evidence is the lane firing with no local
        # release processing after it.
        assert any(
            "race_manual_release52f410_networkhead FUN_00506c40 id=0x39 arg=(0,0xfc,0,payload,2) seat=0 team=1 controlled=send" in line
            for line in lines
        ), lines[-60:]
        assert not any("race_manual_release52f410 car=" in line for line in lines), lines[-60:]
        assert not any("race_manual_release52fb30_validation" in line for line in lines), lines[-60:]
    finally:
        if process.poll() is None:
            try:
                user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()
        if process.poll() is None:
            process.kill()
            process.wait()
        process.wait()


def test_manual_player_release_networktail_forwards_action(boot_exe):
    """Oracle tail lane at 0x52fab6-0x52fae5: with network active but the team
    dword clear, positioning is followed by the genuine FUN_00532960 gate
    evaluation for the code-0x74 action before the control redraw. In the
    flat state the gate forwards genuinely because freeze word 0x66d40a is nonzero
    in a running session, producing one composed send."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "2"
    env["GPM2_BOOT_TEST_NETWORK"] = "0"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        start_running_session(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 470, 440)
        post_mouse(hwnd, WM_LBUTTONDOWN, 470, 440)
        post_mouse(hwnd, WM_LBUTTONUP, 470, 440)
        lines = wait_for_trace(TRACE, "race_manual_release52f410_networktail", process, timeout=10)
        assert any(
            "race_manual_release52f410 car=0 seat=0 team=0 state=0x85 positioning=1 genuine=1" in line
            for line in lines
        ), lines[-60:]
        tail_index = next(
            index for index, line in enumerate(lines)
            if "race_manual_release52f410_networktail FUN_00532960 code=0x74 car=0" in line
        )
        positioning_index = next(
            index for index, line in enumerate(lines)
            if "race_manual_release52f410 car=0 seat=0" in line
        )
        controls_index = next(
            index for index, line in enumerate(lines)
            if "race_release_controls484bc0 car=0" in line
        )
        assert positioning_index < tail_index < controls_index, (
            positioning_index, tail_index, controls_index)
        assert "forward=1 sends=1" in lines[tail_index], lines[tail_index]
    finally:
        if process.poll() is None:
            try:
                user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()
        if process.poll() is None:
            process.kill()
            process.wait()
        process.wait()


def test_manual_player_release_control_sends_focused_car_out(boot_exe):
    """FUN_00483730 control id 0x21 is the genuine non-race player release
    command. With the controlled-team harness pre-release disabled, clicking
    the second dynamic session icon sends focused car zero through the
    FUN_0052f410/FUN_00489aa0 path into pit-exit state 0x85."""
    import os
    import re
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "2"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        start_running_session(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 470, 440)
        post_mouse(hwnd, WM_LBUTTONDOWN, 470, 440)
        post_mouse(hwnd, WM_LBUTTONUP, 470, 440)
        lines = wait_for_trace(TRACE, "race_manual_release52f410", process, timeout=10)
        assert any(
            "race_manual_release52f410 car=0 seat=0 team=0 state=0x85 positioning=1 genuine=1" in line
            for line in lines
        ), lines[-80:]
        validation = next(
            line for line in lines
            if "race_manual_release52fb30_validation car=0 team=0 seat=0 eligible=1" in line
        )
        assert " score=672 " in validation, validation
        assert sum("session_sim_start FUN_004875c0" in line for line in lines) >= 2
        assert sum("race_window_activation4f7d80" in line for line in lines) >= 2
        assert any("race_release_controls484bc0 car=0 rows=4" in line for line in lines)
        assert any("race_redraw482840 mask=0x80 now=1 target=FUN_00482880" in line for line in lines)
        post_mouse(hwnd, WM_MOUSEMOVE, 50, 410)
        post_mouse(hwnd, WM_LBUTTONDOWN, 50, 410)
        post_mouse(hwnd, WM_LBUTTONUP, 50, 410)
        lines = wait_for_trace(TRACE, "race_focus_cycle4a1d00", process, timeout=10)
        assert any("race_focus_cycle4a1d00 seat=1 team=0 car=1 genuine=1" in line for line in lines), lines[-80:]
        post_mouse(hwnd, WM_MOUSEMOVE, 470, 440)
        post_mouse(hwnd, WM_LBUTTONDOWN, 470, 440)
        post_mouse(hwnd, WM_LBUTTONUP, 470, 440)
        lines = wait_for_trace_count(TRACE, "race_manual_release52f410 car=", 2, process, timeout=10)
        assert any(
            "race_manual_release52f410 car=1 seat=1 team=0 state=0x85 positioning=1 genuine=1" in line
            for line in lines
        ), lines[-80:]
        for _ in range(1200):
            post_key(hwnd, 0x113, 1)
        lines = wait_for_trace(TRACE, "race_progress minute=1", process, timeout=15)
        states = [
            int(match.group(1))
            for match in re.finditer(r"race_progress minute=\d+ car0pos=-?\d+ car0state=(\d+)", "\n".join(lines))
        ]
        assert any(state == 8 for state in states), states
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()


def test_manual_player_release_lap_limit_warning_blocks_second_release(boot_exe):
    """A focused car that has reached the non-race lap limit cannot be
    released again. In session type two FUN_0052f410 selects resource
    0x240e and returns before the positioning helper."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "2"
    env["GPM2_BOOT_TEST_LAPS"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        start_running_session(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 470, 440)
        post_mouse(hwnd, WM_LBUTTONDOWN, 470, 440)
        post_mouse(hwnd, WM_LBUTTONUP, 470, 440)
        wait_for_trace(TRACE, "race_manual_release52f410 car=0 seat=0 team=0", process, timeout=10)
        for _chunk in range(180):
            for _ in range(10):
                post_key(hwnd, 0x113, 1)
            import time as _time
            _time.sleep(0.01)
            if TRACE.exists() and "race_progress minute=2" in TRACE.read_text(encoding="latin-1"):
                break
        wait_for_trace(TRACE, "race_progress minute=2", process, timeout=15)
        post_mouse(hwnd, WM_MOUSEMOVE, 470, 440)
        post_mouse(hwnd, WM_LBUTTONDOWN, 470, 440)
        post_mouse(hwnd, WM_LBUTTONUP, 470, 440)
        lines = wait_for_trace(TRACE, "race_manual_release52f410_warning resource=0x240e", process, timeout=10)
        warning = next(line for line in lines if "race_manual_release52f410_warning resource=0x240e" in line)
        assert "car=0" in warning, warning
        assert "lap=1 limit=1" in warning, warning
        assert "body=Jean Alesi's qualifying laps are over. title=Chief Mechanic" in warning, warning
        assert sum("race_manual_release52f410 car=0 seat=0 team=0 state=" in line for line in lines) == 1
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()


def test_race_cars_move_along_the_track(boottrace_process):
    """Movement integration: with the genuine grid seeding (TTD five-word
    groups), the track tilemap decoded from TRACK16.PCX and the collision
    scan inputs wired, cars in state 8 advance their track positions
    through the reconstructed normal-driving tick. The first automatically
    released computer-team car is car three; the controlled team's cars wait
    for the player-release seam. Positions wrap at the track end, so the
    evidence is changing positions plus lap-byte progression rather than a
    strictly increasing raw position."""
    import re
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    for _ in range(2):
        post_key(hwnd, WM_KEYDOWN, 0x0d)
        post_key(hwnd, WM_KEYUP, 0x0d)
        import time as _time
        _time.sleep(0.3)
    lines = start_running_session(process, hwnd)
    assert_ordered(
        lines,
        [
            "race_session_race_init applied=1 active=26 inactive=0 weather_resets=39 carbound=39 nonrace=39 setup=39 setupx=39",
            "race_release_setup interval=968 base=242 countdown=16 teams=12 current=1 first=1",
            "race_grid_seeded",
            "race_track_scan",
            "weekend_hub_action FUN_0050bab0 type=1 start=1",
        ],
    )
    for _ in range(2600):
        post_key(hwnd, 0x113, 1)
    wait_for_trace(TRACE, "race_progress minute=4", process, timeout=20)
    text = TRACE.read_text(encoding="latin-1")
    positions = [int(m.group(1)) for m in re.finditer(r"race_progress minute=\d+ .*car3pos=(-?\d+)", text)]
    states = [int(m.group(1)) for m in re.finditer(r"race_progress minute=\d+ .*car3pos=-?\d+ car3state=(\d+)", text)]
    laps = [int(m.group(1)) for m in re.finditer(r"race_progress minute=\d+ .*car3pos=-?\d+ car3state=\d+ car3lap=(\d+)", text)]
    assert len(positions) >= 4, f"expected at least four progress reports, got {positions}"
    assert any(positions[i + 1] != positions[i] for i in range(len(positions) - 1)), positions
    assert laps and max(laps) > min(laps), f"car three lap byte did not advance: {laps}"
    assert any(s == 8 for s in states), f"car three never in normal driving state: {states}"
    post_tail = [ln for ln in text.splitlines() if "race_lap_post_tail" in ln]
    assert post_tail, "lap completion never reached the ordinary FUN_004972e0 post-lap tail"
    assert any("genuine=postlap" in ln and "rand=" in ln for ln in post_tail), post_tail[:3]
    assert any("laps=58" in ln for ln in post_tail), (
        f"post-lap tail did not receive the session race-length byte: {post_tail[:3]}"
    )
    assert any(
        "ui=1" in ln and "uitext=" in ln and "uicycle=" in ln and "uirestore=1" in ln
        for ln in post_tail
    ), post_tail[:3]
    # Lap progression: at 1140 positions per race minute car three crosses
    # the 2912-length track during minute three; the wrap arithmetic in the
    # movement integration must return the position to the track start.
    wrapped = any(positions[i + 1] < positions[i] for i in range(len(positions) - 1))
    assert wrapped, f"car three never wrapped past the track end: {positions}"


def test_weekend_session_type_progresses_across_sessions(boottrace_process):
    """Weekend progression: the oracle increments byte66dc37 as each
    session completes (pinned at 0x4aa06d/0x50bec6). Ending the first
    free-practice session must advance the type to two and re-enter the
    type-two weekend hub rather than closing the weekend or starting the
    next sim automatically - the genuine FUN_0050beb0 continuation shape."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    for _ in range(2):
        post_key(hwnd, WM_KEYDOWN, 0x0d)
        post_key(hwnd, WM_KEYUP, 0x0d)
        import time as _time
        _time.sleep(0.3)
    start_running_session(process, hwnd)
    end_running_session_ok(process, hwnd)
    lines = wait_for_trace(TRACE, "write_session_type inc byte66dc37=2", process)
    assert_ordered(
        lines,
        [
            "race_session_end",
            "write_session_type inc byte66dc37=2",
        ],
    )
    lines = wait_for_trace(TRACE, "weekend_hub_ready type=2", process)
    assert_ordered(
        lines,
        [
            "write_session_type inc byte66dc37=2",
            "weekend_orchestrator FUN_0050add0 arg=0 type=2",
            "weekend_hub_ready type=2",
        ],
    )


def test_weekend_progression_reaches_mode5_race_session(boottrace_process):
    """Full progression evidence: ending sessions one through four in turn
    advances byte66dc37 to five. Because the compressed early session exits
    leave every car without a qualifying time, the genuine race session starts
    with no active cars and the oracle session-five completion branch fires
    immediately instead of fabricating further race simulation."""
    import os
    import re
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    import time as _time
    for _ in range(2):
        post_key(hwnd, WM_KEYDOWN, 0x0d)
        post_key(hwnd, WM_KEYUP, 0x0d)
        _time.sleep(0.3)
    for _ in range(3):
        start_running_session(process, hwnd)
        end_running_session_ok(process, hwnd)
        _time.sleep(0.2)
    complete_formation_pit_confirm(process, hwnd)
    start_running_session(process, hwnd)
    lines = complete_empty_mode4_session(process, hwnd)
    start_running_session(process, hwnd)
    lines = wait_for_trace(TRACE, "race_session_ready ticks=active", process)
    assert_ordered(
        lines,
        [
            "write_session_type inc byte66dc37=2",
            "write_session_type inc byte66dc37=3",
            "write_session_type inc byte66dc37=4",
            "write_session_type inc byte66dc37=5",
        ],
    )
    for _ in range(10):
        post_key(hwnd, 0x113, 1)
    lines = wait_for_trace(TRACE, "race_session5_completion", process, timeout=20)
    completion = next(ln for ln in lines if "race_session5_completion" in ln)
    assert "first=-1" in completion and "active=0" in completion, completion
    text = TRACE.read_text(encoding="latin-1")
    assert "race_weekend_launcher FUN_0050bf00" in text
    assert "post_session_screen FUN_004a77e0" in text


def release_both_player_cars_input(process, hwnd):
    """Release both controlled cars through the genuine session controls."""
    post_mouse(hwnd, WM_MOUSEMOVE, 470, 440)
    post_mouse(hwnd, WM_LBUTTONDOWN, 470, 440)
    post_mouse(hwnd, WM_LBUTTONUP, 470, 440)
    wait_for_trace(TRACE, "race_manual_release52f410 car=0 seat=0 team=0", process, timeout=10)
    post_mouse(hwnd, WM_MOUSEMOVE, 50, 410)
    post_mouse(hwnd, WM_LBUTTONDOWN, 50, 410)
    post_mouse(hwnd, WM_LBUTTONUP, 50, 410)
    wait_for_trace(TRACE, "race_focus_cycle4a1d00 seat=1 team=0 car=1", process, timeout=10)
    post_mouse(hwnd, WM_MOUSEMOVE, 470, 440)
    post_mouse(hwnd, WM_LBUTTONDOWN, 470, 440)
    post_mouse(hwnd, WM_LBUTTONUP, 470, 440)
    wait_for_trace(TRACE, "race_manual_release52f410 car=1 seat=1 team=0", process, timeout=10)


def pump_qualifying_to_complete_table(process, hwnd):
    """Pump the qualifying session in bounded chunks so the Windows message
    queue is not left full of timer posts after the table reaches 26 rows.
    Player-message screens are acknowledged through their genuine Enter path
    whenever they appear."""
    import time as _time
    release_both_player_cars_input(process, hwnd)
    player_messages_seen = 0
    if TRACE.exists():
        player_messages_seen = TRACE.read_text(encoding="latin-1").count(
            "player_message_screen FUN_00513690 entry")
    for _ in range(90):
        for _ in range(200):
            post_key(hwnd, 0x113, 1)
        _time.sleep(0.1)
        if TRACE.exists():
            pump_text = TRACE.read_text(encoding="latin-1")
            message_count = pump_text.count("player_message_screen FUN_00513690 entry")
            while message_count > player_messages_seen:
                press_enter(hwnd, 0.1)
                press_enter(hwnd, 0.1)
                player_messages_seen += 1
            if "count=26" in pump_text:
                # End at a saturated sim point: keep pumping until no new
                # qualifying insertions appear across three consecutive
                # chunks. The copied grid depends on how much the field
                # improves after the table completes, so ending anywhere
                # before saturation oscillates with wall-clock timing; at
                # saturation further ticks change nothing and the outcome is
                # deterministic.
                quiet_chunks = 0
                last_inserts = -1
                for _ in range(120):
                    for _ in range(200):
                        post_key(hwnd, 0x113, 1)
                    _time.sleep(0.1)
                    if not TRACE.exists():
                        continue
                    sat_text = TRACE.read_text(encoding="latin-1")
                    inserts = sat_text.count("qualifying_insert")
                    if inserts == last_inserts:
                        quiet_chunks += 1
                        if quiet_chunks >= 3:
                            return
                    else:
                        quiet_chunks = 0
                        last_inserts = inserts
                pytest.fail("qualifying insertions never saturated after the complete table")
                return
        if process.poll() is not None:
            pytest.fail("boot process exited before qualifying reached the complete 26-car table")
    pytest.fail("timed out pumping qualifying to the complete 26-car table")


def test_end_session_helper_waits_for_a_results_page_that_comes_late(monkeypatch, tmp_path):
    """On a loaded computer the page came after the helper had looked, so nobody pressed Enter and the test hung.
    The trace already holds the end of an earlier session, which must not count as the end of this one."""
    import threading
    trace = tmp_path / "trace.txt"
    earlier = ["race_session_end tickcount=0 minute=0", "session_continue target=FUN_0050add0 arg=0 genuine=0x50bed4"]
    trace.write_text("\n".join(earlier) + "\n", encoding="utf-8")

    def say(*lines):
        with trace.open("a", encoding="utf-8") as stream:
            stream.write("\n".join(lines) + "\n")

    def late_page():
        time.sleep(0.6)
        say("race_session_end tickcount=9 minute=1", "session_continue target=FUN_004a8f30 type=2 genuine=0x48ba08")
        time.sleep(0.6)
        say("qualifying_end_results_ready type=2")

    class Running:
        pid, returncode = 0, None

        def poll(self):
            return None

    entered = []

    def enter(hwnd, delay=0.0):
        entered.append("qualifying_end_results_ready" in trace.read_text(encoding="utf-8"))
        say("qualifying_skip_results_continue FUN_004aa140 target=FUN_0050b100")

    page = threading.Thread(target=late_page)
    module = globals()
    monkeypatch.setitem(module, "TRACE", trace)
    monkeypatch.setitem(module, "press_key_escape", lambda hwnd: None)
    monkeypatch.setitem(module, "find_dialog_by_pid", lambda pid, title: 1)
    monkeypatch.setitem(module, "click_dialog_button", lambda dialog, button: page.start())
    monkeypatch.setitem(module, "press_enter", enter)
    end_running_session_ok(Running(), 0)
    page.join()
    assert entered == [True]


def test_formation_dialog_visible_shell_and_action_chain(boottrace_process_stable_race):
    """FUN_00519340 is a real asset-backed formation screen, not the generic
    stub: it loads resulcar/redbloks/dumgame, registers the divisor-0xf
    FUN_0051c0e0 timer, paints the FUN_0040bd30 case-U background, and the
    continue action runs the decoded grid/start chain."""
    process, hwnd = boottrace_process_stable_race
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    import time as _time
    for _ in range(2):
        press_enter(hwnd, 0.3)
    for session_index in range(3):
        start_running_session(process, hwnd)
        if session_index == 1:
            pump_qualifying_to_complete_table(process, hwnd)
        end_running_session_ok(process, hwnd)
        if session_index < 2:
            wait_for_trace(TRACE, f"weekend_hub_ready type={session_index + 2}", process)
        _time.sleep(0.2)
    lines = wait_for_trace(TRACE, "formation_dialog_ready type=4", process)
    joined = '\n'.join(lines)
    assert "formation_assets file=resulcar.edy bytes=62000" in joined
    assert "formation_assets file=redbloks.edy bytes=0x6e9a" in joined
    assert "formation_background file=dumgame.pcx flags=0x104" in joined
    assert "formation_draw FUN_0051bbc0 case=0x55 file=im0012_2.pcx" in joined
    assert "pcx411de0 file=im0012_2.pcx result=1 rows=459 width=640 decode=1 repaint=0" in joined
    assert "formation_timer_register FUN_0051c0e0 divisor=15" in joined
    assert sum("race_release tick=" in line for line in lines) == 24
    assert sum("race_manual_release52f410 car=" in line for line in lines) >= 2
    # Anchors follow the genuine suitability threshold word 0x69cefa=600 (oracle
    # write at 0x42d87a) reaching race scoring. The pump ends at saturation -
    # insertions stop before End Session - because mid-session end points made
    # the copied grid oscillate with wall-clock timing. At saturation the
    # slowest three cars fall outside the 107 percent cutoff: 23 rows, driver 23
    # on pole.
    assert "session_prepare_copy FUN_00487020 rows=23 byte645dda=23 pole_driver638ba7=23" in joined
    assert "qualifying_results_apply FUN_004877e0 result=1 rows=26 applied=26 defaulted=39" in joined
    assert "qualifying_frame_classify rows=26" in joined
    assert "genuine=FUN_004a9060" in joined
    assert "qualifying_event_producer" in joined
    assert "genuine=FUN_00528120" in joined
    grid_lines = [ln for ln in lines if "race_grid_seeded" in ln]
    assert len(grid_lines) >= 3
    seeds = [int(ln.split("rngseed=")[1].split()[0]) for ln in grid_lines[:3] if "rngseed=" in ln]
    assert len(seeds) == 3 and len(set(seeds)) == 3, grid_lines[:3]
    post_key(hwnd, 0x113, 1)
    lines = wait_for_trace(TRACE, "formation_timer_tick FUN_0051c0e0 row=0 y=350", process)
    assert_ordered(
        lines,
        [
            "formation_timer_restore FUN_0049d850 x=50 y=35 width=580 height=35",
            "formation_timer_restore FUN_0049d850 x=50 y=360 width=580 height=26",
            "formation_row_draw row=0 car_cell=0 x=50 y=347 result_cell=0 x=100 y=350 driver=23 team=0 table=0x6b1ca0",
            "formation_timer_tick FUN_0051c0e0 row=0 y=350",
        ],
    )
    formation_begins_before = trace_lines(TRACE).count(
        "formation_begin FUN_005131c0 team=0 seat=0 resets=3 branch=FUN_00513690_direct detailed=1")
    session_ready_before_action = trace_lines(TRACE).count("race_session_ready ticks=active")
    press_enter(hwnd)
    wait_for_trace(TRACE, "formation_dialog_action FUN_0051bbe0 type=4 start=1", process)
    # The genuine FUN_0051bbe0 start path performs no session sim start:
    # the player-message screen owns the flow until the pit confirm tail.
    lines = wait_for_trace_count(TRACE, "formation_begin FUN_005131c0 team=0 seat=0 resets=3 branch=FUN_00513690_direct detailed=1",
                                 formation_begins_before + 1, process)
    assert_ordered(
        lines,
        [
            "formation_dialog_action FUN_0051bbe0 type=4 start=1",
            "formation_timer_close FUN_00407920",
            "formation_assets file=tinycars.edy bytes=0x5a68",
            "formation_prepare FUN_005117d0 order_helper=FUN_00511670(6) writes=13 value_stride=5 controlled_order=0 order=11,6,12,7,8,10,9,5,3,4,1,2,0",
            "formation_gridseed FUN_00487f10 controlled=1",
            "formation_start FUN_0051bd00 team=0 seat=0 participation=3",
            "player_message_prepare FUN_00513600 first=0 second=0 third=1 group=0 display=0 helper489940=1 mirror54dfcc=0 mirror54dfc4=0 mirror54dfc0=1 byte511=0 genuine=1",
            "formation_begin FUN_005131c0 team=0 seat=0 resets=3 branch=FUN_00513690_direct detailed=1",
        ],
    )
    joined0 = chr(10).join(lines)
    assert joined0.count("race_session_ready ticks=active") == session_ready_before_action
    joined = '\n'.join(lines)
    assert "player_message_screen FUN_00513690 entry copy606=1 word61b262=3" in joined
    assert "player_message_component_scan FUN_00513690 components=14,13,18,17" in joined
    assert "player_message_screen_control seq=0 role=continue rect=(570,409)-(630,453) key=0x400d image=1 flags=0" in joined
    assert "player_message_screen_control seq=1 role=driver rect=(275,107)-(339,133) key=0x64 image=0 flags=0" in joined
    assert "player_message_screen_rows count=8 x=132 first_y=222 step=22 flags=0x20" in joined
    assert "player_message_screen_compound_rows count=4 xs=56,130,204,278 y=171" in joined
    assert "player_message_slot_result FUN_005134f0 result=" in joined
    assert "player_message_value_text FUN_0046f600 rect=(101,95)-(141,115) maxlen=2" in joined
    assert "player_message_compound_text row=0 rect=(77,171)-(117,189) maxlen=2" in joined
    assert "player_message_visibility FUN_00513690 hide=23,22 reason=nonrace" in joined
    assert "player_message_screen_complete refresh=FUN_0044ead0" in joined


def test_formation_transition_bit_invokes_detailed_516460(boot_exe):
    """When the stride-0x62 session-control word has bit zero set,
    FUN_005131c0 must enter the detailed FUN_00516460 branch machine rather
    than preparing FUN_00513600 or dispatching FUN_00513690."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_TRANSITION_BIT"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        import time as _time
        for _ in range(2):
            press_enter(hwnd, 0.3)
        for session_index in range(3):
            start_running_session(process, hwnd)
            end_running_session_ok(process, hwnd)
            if session_index < 2:
                wait_for_trace(TRACE, f"weekend_hub_ready type={session_index + 2}", process)
            _time.sleep(0.2)
        wait_for_trace(TRACE, "formation_dialog_ready type=4", process)
        press_enter(hwnd)
        lines = wait_for_trace(TRACE, "bit_blocked_screen FUN_00516460", process, timeout=8)
        joined = "\n".join(lines)
        assert "bit_blocked_screen FUN_00516460 clear71be78=1" in joined
        assert "player_message_prepare FUN_00513600" not in joined
    finally:
        if process.poll() is None:
            process.terminate()
        process.wait(timeout=5)


def drive_to_formation_dialog(process, hwnd):
    """Shared drive: quick start into the race weekend and complete session
    types one through three so the type-four formation dialog appears."""
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    import time as _time
    for _ in range(2):
        press_enter(hwnd, 0.3)
    for session_index in range(3):
        start_running_session(process, hwnd)
        if session_index == 1:
            pump_qualifying_to_complete_table(process, hwnd)
        end_running_session_ok(process, hwnd)
        if session_index < 2:
            wait_for_trace(TRACE, f"weekend_hub_ready type={session_index + 2}", process)
        _time.sleep(0.2)
    wait_for_trace(TRACE, "formation_dialog_ready type=4", process)


def complete_formation_pit_confirm(process, hwnd):
    """Genuine formation flow: start the formation dialog, then confirm the
    pit screen per team through the genuine case-one tail (the FUN_00516460
    chain recurses across the type-one teams) until the type-four hub."""
    import time as _time
    press_enter(hwnd)
    wait_for_trace(TRACE, "player_message_screen FUN_00513690 entry copy606=1", process)
    for _ in range(16):
        if "weekend_hub_ready type=4" in TRACE.read_text(encoding="latin-1"):
            return
        press_enter(hwnd, 0.4)
        _time.sleep(0.3)
    wait_for_trace(TRACE, "weekend_hub_ready type=4", process)


def test_player_message_genuine_pit_strategy_path(boottrace_process_stable_race):
    """FUN_00514fd0 genuine action body replaces the compressed continue:
    the type-four formation start performs no session sim start; the lane
    rows dispatch the genuine case-six mutation path, the Driver control
    commits fuel and navigates to the next seat, and the continue control
    runs the genuine case-one commit whose tail chains through FUN_00516460
    across the type-one teams back into the type-four session hub."""
    import time as _time
    process, hwnd = boottrace_process_stable_race
    drive_to_formation_dialog(process, hwnd)
    ready_before_action = trace_lines(TRACE).count("race_session_ready ticks=active")
    press_enter(hwnd)
    lines = wait_for_trace(TRACE, "player_message_screen FUN_00513690 entry copy606=1", process)
    joined = chr(10).join(lines)
    assert "player_message_compressed_continue" not in joined
    # The oracle performs no session sim start in the initial formation action.
    assert joined.count("race_session_ready ticks=active") == ready_before_action
    # Lane row clicks dispatch the genuine case-six state machine; whether
    # the assign or select branch fires depends on the lane command bytes.
    post_mouse(hwnd, WM_MOUSEMOVE, 140, 230)
    post_mouse(hwnd, WM_LBUTTONDOWN, 140, 230)
    post_mouse(hwnd, WM_LBUTTONUP, 140, 230)
    lines = wait_for_trace(TRACE, "player_message_lane_redraw", process)
    joined = chr(10).join(lines)
    lane_lines = [line for line in lines
                  if line.startswith("player_message_lane_assign") or
                  line.startswith("player_message_lane_select")]
    assert lane_lines, "expected a genuine lane mutation trace"
    assert "genuine=1" in lane_lines[0]
    # The Driver control commits the fuel value and navigates to seat one.
    post_mouse(hwnd, WM_MOUSEMOVE, 300, 120)
    post_mouse(hwnd, WM_LBUTTONDOWN, 300, 120)
    post_mouse(hwnd, WM_LBUTTONUP, 300, 120)
    lines = wait_for_trace(TRACE, "player_message_case2_commit", process)
    joined = chr(10).join(lines)
    assert "player_message_case2_commit" in joined
    assert "player_message_case2_navigate nextseat=1 genuine=1" in joined
    # The continue control runs the genuine case-one commit; its tail
    # invokes FUN_00516460, recursing across the type-one teams until the
    # display-copy branch re-enters the type-four weekend hub.
    for _ in range(16):
        if "weekend_hub_ready type=4" in TRACE.read_text(encoding="latin-1"):
            break
        press_enter(hwnd, 0.4)
        _time.sleep(0.3)
    lines = wait_for_trace(TRACE, "weekend_hub_ready type=4", process)
    assert_ordered(
        lines,
        [
            "player_message_case1_commit",
            "player_message_case1_tail invoke=FUN_00516460 genuine=1",
            "bit_blocked_screen FUN_00516460",
            "bit_blocked_display_copy target=FUN_00518b90+FUN_0050add0 genuine=1",
            "weekend_orchestrator FUN_0050add0 arg=0 type=4",
            "weekend_hub_ready type=4",
        ],
    )
    joined = chr(10).join(lines)
    assert "player_message_compressed_continue" not in joined


def test_weekend_type4_uses_formation_dialog_path(boottrace_process):
    """FUN_0050add0 has a special formation-lap edge: with the default
    customise bits all set, type four does not enter the ordinary
    FUN_0050b100 hub. It toggles the session byte down to three and back,
    writes the 0xc dialog state and enters the FUN_005191d0 formation
    dialog path. The ordinary type-four hub must therefore never appear."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    import time as _time
    for _ in range(2):
        post_key(hwnd, WM_KEYDOWN, 0x0d)
        post_key(hwnd, WM_KEYUP, 0x0d)
        _time.sleep(0.3)
    wait_for_trace(TRACE, "weekend_hub_ready type=1", process)
    # Start/end types one, two and three. Completion of type three makes
    # the orchestrator enter type four with the default customise bits.
    for _ in range(3):
        start_running_session(process, hwnd)
        end_running_session_ok(process, hwnd)
        _time.sleep(0.2)
    lines = wait_for_trace(TRACE, "formation_dialog_ready type=4", process)
    assert_ordered(
        lines,
        [
            "write_session_type inc byte66dc37=4",
            "weekend_orchestrator FUN_0050add0 arg=0 type=4",
            "formation_dialog_prepare FUN_00486220 controlled=1",
            "race_prepare_head FUN_00486220",
            "formation_dialog_state byte66dc37=3 restored=4 dword69c994=0xc",
            "formation_dialog_entry FUN_005191d0 type=4",
            "media_cleanup4edd10 caller=FUN_005191d0 invoke=0 close=0 sound=1 final=0",
            "formation_dialog_ready type=4",
        ],
    )
    carpack4 = next(line for line in lines
                    if "weekend_orchestrator_carpack" in line and "type=4" in line)
    assert "writes=2 preserved=1" in carpack4
    assert "weekend_hub_ready type=4" not in TRACE.read_text(encoding="latin-1")
    # The formation screen identity must not leak into the following race
    # hub: after the genuine formation pit-confirm plus the type-four
    # session start/end pair, type five uses the ordinary FUN_0050bab0 hub
    # action again.
    complete_formation_pit_confirm(process, hwnd)
    start_running_session(process, hwnd)
    lines = complete_empty_mode4_session(process, hwnd)
    assert_ordered(
        lines,
        [
            "formation_dialog_action FUN_0051bbe0 type=4 start=1",
            "write_session_type inc byte66dc37=5",
            "weekend_hub_startlights count=5 source=stlites.edy",
            "weekend_hub_ready type=5",
        ],
    )
    lines = start_running_session(process, hwnd)
    assert_ordered(lines, ["weekend_hub_action FUN_0050bab0 type=5 start=1"])


def test_weekend_disabled_qualifying_detail_cutoff_integration(boot_exe):
    """With a controlled pre-seeded state-two qualifying table, the shell must
    execute the genuine detail branch: FUN_004aa140 opens FUN_004aa1c0, the
    continue action runs the FUN_004aae80 107-percent cutoff, then the
    FUN_00526e60/FUN_0050b100 chain returns to the type-three hub."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_QUALIFY_DETAIL"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    hwnd = 0
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        post_mouse(hwnd, WM_MOUSEMOVE, 150, 278)
        post_mouse(hwnd, WM_LBUTTONDOWN, 150, 278)
        post_mouse(hwnd, WM_LBUTTONUP, 150, 278)
        wait_for_trace(TRACE, "race_announcement_checkbox control=4 state=0", process)
        for _ in range(2):
            post_key(hwnd, WM_KEYDOWN, 0x0d)
            post_key(hwnd, WM_KEYUP, 0x0d)
            time.sleep(0.3)
        wait_for_trace(TRACE, "weekend_hub_ready type=1", process)
        start_running_session(process, hwnd)
        end_running_session_ok(process, hwnd)
        wait_for_trace(TRACE, "qualifying_skip_results_ready type=2", process)
        post_key(hwnd, WM_KEYDOWN, 0x0d)
        post_key(hwnd, WM_KEYUP, 0x0d)
        lines = wait_for_trace(TRACE, "qualifying_detail_ready count=4", process)
        assert_ordered(
            lines,
            [
                "qualifying_results_scan FUN_004aa140 state2=1 detail=1 count=4",
                "qualifying_skip_results_continue FUN_004aa140 target=FUN_004aa1c0",
                "qualifying_detail_entry FUN_004aa1c0 count=4",
                "qualifying_detail_control index=1 rect=(570,409) key=0x400d genuine=1",
                "qualifying_detail_ready count=4",
            ],
        )
        post_key(hwnd, WM_KEYDOWN, 0x0d)
        post_key(hwnd, WM_KEYUP, 0x0d)
        lines = wait_for_trace(TRACE, "weekend_hub_ready type=3", process)
        assert_ordered(
            lines,
            [
                "qualifying_detail_action FUN_004aae50 active=1",
                "qualifying_cutoff FUN_004aae80 initial=4 over107=2 eliminated=2 final=2",
                "qualifying_cutoff_row row=2 car=2 active=0 participation+=0x14",
                "qualifying_cutoff_row row=3 car=3 active=0 participation+=0x14",
                "qualifying_detail_continue FUN_00526e60 target=FUN_0050b100",
                "weekend_hub_ready type=3",
            ],
        )
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()


def test_qualifying_lap_completion_inserts_timing_row(boot_exe):
    """A mode-two lap completion feeds the genuine 0x6b1ca0 timing table:
    the row is ordered by the simulated lap time and carries the completing
    car index, driver id and team through FUN_00522da0's record layout."""
    import os
    import re
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_LAPS"] = "1"
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "2"
    env["GPM2_BOOT_TEST_SUPPRESS_SWERVE"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            post_key(hwnd, WM_KEYDOWN, 0x0d)
            post_key(hwnd, WM_KEYUP, 0x0d)
            import time as _time
            _time.sleep(0.3)
        start_running_session(process, hwnd)
        for _ in range(2400):
            post_key(hwnd, 0x113, 1)
        lines = wait_for_trace(TRACE, "qualifying_insert row=", process, timeout=25)
        insert_lines = [ln for ln in lines if "qualifying_insert row=" in ln]
        assert insert_lines, "qualifying lap completion did not insert a timing row"
        first = insert_lines[0]
        match = re.search(
            r"qualifying_insert row=(\d+) car=(\d+) driver=(\d+) team=(\d+) minute=(\d+) second=(\d+) fraction=(\d+) count=(\d+)",
            first,
        )
        assert match, f"unparseable qualifying insertion trace: {first}"
        assert int(match.group(1)) == int(match.group(8)) - 1, first
        assert int(match.group(2)) >= 0 and int(match.group(3)) >= 0, first
        assert int(match.group(8)) >= 1, first
        assert "genuine_table=0x6b1ca0" in first
        completion_lines = [ln for ln in lines if "qualifying_completion_write" in ln]
        assert completion_lines, "qualifying lap completion did not write word 0x0064604c"
        completion_first = completion_lines[0]
        assert "writes=1" in completion_first and "copies=1" in completion_first, completion_first
        assert "current=1" in completion_first and "season=1" in completion_first, completion_first
        assert "drivers=3" in completion_first, completion_first
        assert "word=1" in completion_first and "backing=live" in completion_first, completion_first
        assert "res=3b97" in completion_first and "loads=2" in completion_first, completion_first
        assert "fmt=1" in completion_first and "cboundary=0" in completion_first, completion_first
        assert "comm=1" in completion_first, completion_first
        assert "fia=1" in completion_first and "direct=1" in completion_first, completion_first
        assert "net=0" in completion_first, completion_first
        assert "genuine=FUN_004972e0" in completion_first, completion_first
        assert any("race_release tick=17 seat=0 team=1 car=3" in ln for ln in lines), lines[-80:]
        assert any("race_movement_threshold scalar=5761 trackword=1456 value=395" in ln for ln in lines)
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()


def test_race_mode5_global_loop_integrates_order_weather_and_safety(boot_exe):
    """Milestone-six race-loop integration evidence. The weekend weather
    setup must use the genuine FUN_00480090 volatility/target/current writes;
    once the mode-five race is running the giant frame must sort the global
    car order before scanning cars and must run the safety-car deployment and
    commentary random chain. The session-mode override is only the existing
    test seam that avoids driving four earlier weekend sessions; the loop
    arithmetic under test is genuine reconstruction."""
    import os
    import re
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "5"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    hwnd = None
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            post_key(hwnd, WM_KEYDOWN, 0x0d)
            post_key(hwnd, WM_KEYUP, 0x0d)
            import time as _time
            _time.sleep(0.3)
        start_running_session(process, hwnd)
        for _ in range(700):
            post_key(hwnd, 0x113, 1)
        wait_for_trace(TRACE, "race_safety_commentary", process, timeout=20)
        text = TRACE.read_text(encoding="latin-1")

        setup = [ln for ln in text.splitlines() if "race_weather_setup" in ln]
        assert setup, "FUN_00480090 weather setup did not run at weekend entry"
        assert any("volatility=20" in ln for ln in setup), setup
        weather = re.search(r"target=(\d+) current=(\d+)", setup[-1])
        assert weather, setup[-1]
        assert weather.group(1) == weather.group(2), setup[-1]

        order = [ln for ln in text.splitlines() if "race_frame_order" in ln]
        assert order, "the giant frame never sorted the global race order"
        first_order = order[0]
        active = re.search(r"active=(\d+)", first_order)
        positions = [int(m) for m in re.findall(r"(?:firstpos|secondpos)=(-?\d+)", first_order)]
        assert active and int(active.group(1)) > 5, first_order
        assert len(positions) == 2 and positions[0] >= 0 and positions[1] >= 0, first_order
        sorted_active = re.search(r"sortedactive=(\d+)", first_order)
        assert active and int(active.group(1)) == 26, first_order
        assert sorted_active and int(sorted_active.group(1)) == 26, first_order
        assert "count67d82c=26 overtake638a32=0" in first_order, first_order

        assert "race_weekend_baseline FUN_00488930 arg=0 result=1 cars=39" in text, "FUN_00488930 baseline car field initialization did not run"
        assert "race_weekend_eligibility eligible=26 rejected=13" in text, "genuine participation/driver population did not run"
        assert "race_session_race_init applied=1 active=26 inactive=13" in text, "FUN_00486220 race initialization did not run"
        assert "race_state0f_transition" in text, "formation state 0x0f never reached driving state 8 through the movement tile tail"
        assert "race_collision_interaction flag=1" in text, "live collision scanning never received the genuine DAT_0066d40a interaction gate"
        assert "race_post_collision_inputs" in text and "drivers=78" in text, "post-collision resolution never received oracle-layout driver and overtake backing"
        pace_lines = [ln for ln in text.splitlines() if "race_pace_inputs" in ln]
        assert pace_lines, "the movement hook never exposed genuine FUN_00494890 input wiring"
        pace = re.search(r"car=0 pace=(-?\d+) mod=(-?\d+) quickness=(\d+) overtaking=(\d+) morale=(\d+) push=(\d+) heat=(\d+)", pace_lines[0])
        assert pace, pace_lines[0]
        assert int(pace.group(1)) > 0, pace_lines[0]
        assert "race_safety_deploy" in text, "safety-car stage never deployed"
        assert "race_safety_commentary" in text, "safety-car commentary random chain never fired"
        assert "race_frame_tail" in text, "post-scan frame tail never ran"
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()



def test_race_player_pitstop_queue_opens_player_message(boot_exe):
    """A player-team car reaching its pit box appends its car index through
    FUN_004816c0. The same frame tail must consume that positive queue entry,
    pause the race tick and open the genuine FUN_005131c0/FUN_00513690 player
    message screen. GPM2_BOOT_TEST_PLAYER_PIT only places the car at the pit
    box so the short executable test reaches that already-genuine branch."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "5"
    env["GPM2_BOOT_TEST_PLAYER_PIT"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    hwnd = None
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        start_running_session(process, hwnd)
        for _ in range(8):
            post_key(hwnd, 0x113, 1)
        wait_for_trace(TRACE, "player_message_screen FUN_00513690 entry", process, timeout=10)
        lines = wait_for_trace(TRACE, "race_frame_tail tick=1 screens=0", process, timeout=5)
        assert_ordered(
            lines,
            [
                "race_pit_queue_append car=0",
                "race_positive_shutdown tick=1 flags=1 close_timer=1 genuine=FUN_00487760",
                "race_positive_queue_presenter tick=1 team=0 seat=0 arg=1",
                "player_message_prepare FUN_00513600",
                "player_message_screen FUN_00513690 entry",
                "player_message_window_activation4f7d80 slot=0 object_set=1 enabled=1 callbacks=0x513da0,0x514fd0,0x514450 genuine=1",
                "race_frame_tail",
            ],
        )
        tail_lines = [ln for ln in lines if "race_frame_tail" in ln and "presenter=1" in ln]
        assert tail_lines, "positive queue was not consumed by the post-scan presenter"
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()

def test_race_session5_completion_uses_live_frame_backing(boot_exe):
    """A first-finisher write in race mode must enter the oracle completion
    tail before downstream frame scanning. The hook only seeds the first-
    finisher word and initial window depth; timer-stop flags, context-depth
    mutation, branch selection and early return remain genuine."""
    import os
    import re
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "5"
    env["GPM2_BOOT_TEST_RACE_FIRST_FINISHER"] = "0"
    env["GPM2_BOOT_TEST_WINDOW_DEPTH"] = "2"
    env["GPM2_BOOT_TEST_SUPPRESS_SWERVE"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    hwnd = None
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        start_running_session(process, hwnd)
        for _ in range(12):
            post_key(hwnd, 0x113, 1)
        lines = wait_for_trace(TRACE, "race_session5_completion", process, timeout=10)
        first = next(ln for ln in lines if "race_session5_completion" in ln)
        assert "first=0" in first and "depth=1" in first, first
        assert "timer=1" in first and "weekend=1" in first, first
        assert "backing=live" in first and "genuine=0x48b350-completion" in first, first
        match = re.search(r"flags=0x([0-9a-fA-F]+)", first)
        assert match, first
        flags = int(match.group(1), 16)
        assert flags & 0x20, first
        assert not flags & 0x100, first
        lines = wait_for_trace(TRACE, "race_tick first=1", process, timeout=10)
        completion_index = max(index for index, line in enumerate(lines) if "race_session5_completion" in line)
        tick_line = next((line for line in lines[completion_index + 1:] if "race_tick first=1" in line), None)
        assert tick_line is not None, first
        assert "scanned=0" in tick_line, tick_line
        assert any("post_session_screen FUN_004a77e0" in line for line in lines)
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()


def test_race_state8c_timeout_uses_live_oracle_incident_state(boot_exe):
    """A stopped wreck must leave state 0x8c through the live terminal-crash
    inputs. GPM2_BOOT_TEST_CRASH8C only places one already-active car at the
    timeout boundary; the counter, incident-byte and team-record writes under
    test are genuine race-loop integration."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "5"
    env["GPM2_BOOT_TEST_CRASH8C"] = "1"
    env["GPM2_BOOT_TEST_CRASH8C_PLAYER"] = "1"
    env["GPM2_BOOT_TEST_CRASH8C_DRIVER12"] = "-128"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    hwnd = None
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        start_running_session(process, hwnd)
        for _ in range(12):
            post_key(hwnd, 0x113, 1)
        lines = wait_for_trace(TRACE, "race_state8c_timeout", process, timeout=10)
        first = next(ln for ln in lines if "race_state8c_timeout" in ln)
        assert "result=2" in first and "timeout=1" in first, first
        assert "incident=12" in first and "teamwrite=1" in first, first
        assert "fx=1" in first and "fxxy=" in first, first
        assert "state=0x82" in first and "backing=live" in first, first
        assert "sev=1" in first and "q17=1" in first, first
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()


def test_practice_state8c_substitution_queue_production(boot_exe):
    """A non-severe state-0x8c timeout in practice must propagate the genuine
    replacement roll and successful-substitution queue-0x18 production through live backing.
    The hook only places a player car at the crash timeout boundary."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "2"
    env["GPM2_BOOT_TEST_CRASH8C"] = "1"
    env["GPM2_BOOT_TEST_CRASH8C_PLAYER"] = "1"
    env["GPM2_BOOT_TEST_CRASH8C_RNG_SEED"] = "323"
    env["GPM2_BOOT_TEST_FIA_EXISTING_POPUP"] = "1"
    env["GPM2_BOOT_TEST_SUPPRESS_SWERVE"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    hwnd = None
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        start_running_session(process, hwnd)
        for _ in range(12):
            post_key(hwnd, 0x113, 1)
        lines = wait_for_trace(TRACE, "race_state8c_timeout", process, timeout=10)
        first = next(ln for ln in lines if "race_state8c_timeout" in ln)
        assert "sev=0" in first and "repl=1" in first, first
        assert "q18=1" in first and "q0a=0" in first, first
        assert "pxclose=1" in first, first
        assert "eventq=1" in first and "uiq=1" in first, first
        assert "backing=live" in first, first
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()

def test_practice_state8c_component_damage_allocation(boot_exe):
    """A non-severe practice crash that does not take the replacement-driver
    roll must reach the oracle component-damage allocation branch. The hook only
    places a player car at the timeout boundary and selects the random seed;
    component selection, stock-cost arithmetic and repair/retirement ordering
    remain genuine."""
    import os
    import re
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "2"
    env["GPM2_BOOT_TEST_CRASH8C"] = "1"
    env["GPM2_BOOT_TEST_CRASH8C_PLAYER"] = "1"
    env["GPM2_BOOT_TEST_CRASH8C_RNG_SEED"] = "19"
    env["GPM2_BOOT_TEST_SUPPRESS_SWERVE"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    hwnd = None
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        start_running_session(process, hwnd)
        for _ in range(12):
            post_key(hwnd, 0x113, 1)
        lines = wait_for_trace(TRACE, "race_state8c_timeout", process, timeout=10)
        first = next(ln for ln in lines if "race_state8c_timeout" in ln)
        assert "sev=0" in first and "repl=0" in first, first
        assert "cdmg=1" in first and "cdcost=3" in first, first
        assert "cdrep=1 cdins=0 q1a=0" in first, first
        match = re.search(r"cdrep=(\d+) cdins=(\d+) q1a=(\d+)", first)
        assert match, first
        assert int(match.group(1)) + int(match.group(2)) == 1, first
        assert "backing=live" in first, first
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()


def test_practice_state80_loads_dynamic_trouble_reason(boot_exe):
    """A non-race state-0x80 transition must load the reason text selected by
    a pre-existing incident byte. The test hooks only place the car and incident
    byte at the boundary; kind dispatch and resource selection are genuine."""
    import os
    import re
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "2"
    env["GPM2_BOOT_TEST_PIT_SWERVE"] = "1"
    env["GPM2_BOOT_TEST_PIT_SWERVE_INCIDENT"] = "12"
    env["GPM2_BOOT_TEST_FIA_EXISTING_POPUP"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    hwnd = None
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        start_running_session(process, hwnd)
        lines = wait_for_trace(TRACE, "race_radio_reason_resource", process, timeout=10)
        line = next(ln for ln in lines if "race_radio_reason_resource" in ln)
        assert "id=0x2327" in line and "text=Spun Off" in line, line
        assert "backing=live" in line, line
        lines = wait_for_trace(TRACE, "race_pit_swerve_radio", process, timeout=5)
        radio = next(ln for ln in lines if "race_pit_swerve_radio" in ln)
        assert "fia=1 direct=1 popup=0" in radio, radio
        assert "pxclose=1" in radio, radio
        assert "popuplen=" in radio and "backing=live" in radio, radio
        entry = next(ln for ln in lines if "race_frame_entry" in ln)
        assert "resets=3" in entry and "backing=live" in entry, entry
        assert re.search(r"copies=[1-9]", entry), entry
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()


def test_race_pit_swerve_queues_live_incident_event(boot_exe):
    """A locked pit decision must enter state 0x80 and append the incident
    event through FUN_00528070 using live per-car incident/team state.
    GPM2_BOOT_TEST_PIT_SWERVE only places one player car at the decision
    boundary; the transition, incident write and queue production are genuine."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "5"
    env["GPM2_BOOT_TEST_PIT_SWERVE"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    hwnd = None
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        start_running_session(process, hwnd)
        lines = wait_for_trace(TRACE, "race_pit_swerve_queue", process, timeout=10)
        first = next(ln for ln in lines if "race_pit_swerve_queue" in ln)
        assert "code=12" in first and "pushes=1" in first, first
        assert "state=0x80" in first and "backing=live" in first, first
        lines = wait_for_trace(TRACE, "race_pit_swerve_radio", process, timeout=5)
        radio = next(ln for ln in lines if "race_pit_swerve_radio" in ln)
        assert "kind=0x67" in radio and "appends=1" in radio, radio
        assert "backing=live" in radio, radio
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()


def test_race_zero_count_command_consumer_processes_command6(boot_exe):
    """A queued operation-six command must flow through the live frame tail,
    FUN_00517190 and genuine FUN_00517340. GPM2_BOOT_TEST_COMMAND6 only seeds
    the already documented queue entry so the executable reaches the consumer
    deterministically; the consumption path under test is genuine."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "5"
    env["GPM2_BOOT_TEST_COMMAND6"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    hwnd = None
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        start_running_session(process, hwnd)
        for _ in range(12):
            post_key(hwnd, 0x113, 1)
        lines = wait_for_trace(TRACE, "race_zero_command_consumer", process, timeout=10)
        consumer = [ln for ln in lines if "race_zero_command_consumer" in ln]
        assert consumer, "zero-count command consumer never ran"
        first = consumer[0]
        assert "count=1" in first and "main=1" in first, first
        assert "result=1" in first and "command=6" in first and "index=1" in first, first
        assert "file=flis" in first and "tyre" in first and "pal.fli" in first, first
        assert "palette=1" in first and "sound=ftwoc0.wav!" in first, first
        assert "media=1" in first and "flopen=1" in first and "magic=af11" in first, first
        assert any("command_bitblt x=125 y=350 width=383 height=20 oracle=WinGBitBlt" in ln for ln in lines), lines
        assert any("palette_fill_entries427b70" in ln and " result=256" in ln for ln in lines), (
            "command rectangle fill did not read the current real logical palette"
        )
        assert any("palette_fill_brush427b70" in ln for ln in lines), (
            "command rectangle fill did not create a real solid brush"
        )
        assert any(
            "palette_fill_rect427b70" in ln and
            "left=158 top=350 right=473 bottom=366" in ln
            for ln in lines
        ), (
            "command rectangle fill did not target the real memory device context"
        )
        assert any("palette_fill_delete427b70" in ln for ln in lines), (
            "command rectangle fill did not delete its real brush"
        )
        assert any("window_region_path411d80 oracle=0x71bfcc file=tv_set.pcx" in ln for ln in lines), lines
        assert any("window_region_present411de0 x=0 y=0 width=640 rows=459" in ln for ln in lines), lines
        assert "decode=1" in first and "timer=1" in first and "active=1" in first, first
        assert "current=flis" in first and "pal.fli" in first.split("current=", 1)[1], first
        center_x = int(first.split("centerx=", 1)[1].split(" ", 1)[0]) if "centerx=" in first else -1
        assert center_x == 0x140, first
        message = first.split("msg=", 1)[1].split(" genuine=", 1)[0] if "msg=" in first else ""
        assert " and " in message and "collided!" in message, first
        assert "controlled=popup-display" not in first, first
        assert any("timer_set id=1 interval=100 owner=slot0 callback=FUN_004ee1b0" in ln for ln in lines), lines
        assert any("command_popup_open FUN_00405b30 mode=10 controls=2 key0=16397 key1=16416" in ln for ln in lines), lines
        assert any("race_message_present52e910 x=0 y=0 width=640 height=459" in ln for ln in lines), (
            "zero-command control redraw did not present its full-screen rectangle through FUN_004f8630"
        )
        def first_index(needle):
            for index, line in enumerate(lines):
                if needle in line:
                    return index
            return -1
        pause_index = first_index("race_session_pause FUN_00487760")
        popup_index = first_index("command_popup_open FUN_00405b30")
        media_timer_index = first_index("timer_set id=1 interval=100 owner=slot0 callback=FUN_004ee1b0")
        assert pause_index >= 0 and popup_index >= 0 and media_timer_index >= 0, lines
        assert pause_index < popup_index < media_timer_index, (
            "oracle lifetime order must pause the race, open the command panel, then start command media",
            pause_index, popup_index, media_timer_index)
        close_seen = False
        for _ in range(6):
            press_enter(hwnd, 0.15)
            if TRACE.exists() and "command_popup_close FUN_00518200" in TRACE.read_text(errors="replace"):
                close_seen = True
                break
        assert close_seen, "command popup did not close through FUN_00518200"
        lines = TRACE.read_text(errors="replace").splitlines()
        assert any("command_popup_close FUN_00518200" in ln and "fbrestore=293760" in ln for ln in lines), lines
        assert any("panel_close FUN_00406e20 flags=4 mode=11" in ln for ln in lines), lines
        assert any("race_session_resume FUN_004875a0 target=FUN_004875c0 genuine=1" in ln for ln in lines), lines
        time.sleep(1.0)
        lines = TRACE.read_text(errors="replace").splitlines()
        reopen_count = sum("command_popup_open FUN_00405b30" in ln for ln in lines)
        assert reopen_count == 1, (
            "FUN_00518200 must clear command-count dword 0x0066e50c through FUN_00520e30, "
            "so the exhausted queue must not reopen the popup", reopen_count)
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()


def test_race_mode4_frame_incident_commentary_is_wired(boot_exe):
    """Mode-four global-frame incident randomness: the oracle warm-up frame
    consumes per-car notification manoeuvre/commentary rolls before state
    dispatch. This executable test uses the existing session-mode seam only to
    reach mode four quickly; the random arithmetic under test is genuine."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "4"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    hwnd = None
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            post_key(hwnd, WM_KEYDOWN, 0x0d)
            post_key(hwnd, WM_KEYUP, 0x0d)
            import time as _time
            _time.sleep(0.3)
        start_running_session(process, hwnd)
        for _ in range(700):
            post_key(hwnd, 0x113, 1)
        wait_for_trace(TRACE, "race_mode4_commentary", process, timeout=20)
        wait_for_trace(TRACE, "race_message_display52e910 tick=50 count=0 emptyhelpers=0 kind=0 dispatch=0 handler=0x481250 resource=0x0 reslen=0 reshook=0 genuine=head", process, timeout=20)
        text = TRACE.read_text(encoding="latin-1")
        assert "race_mode4_commentary" in text
        pace_lines = [ln for ln in text.splitlines() if "race_mode4_pace_head" in ln]
        assert pace_lines, "mode-four movement never used the genuine FUN_00494890 formation-lap head"
        assert "car=0" in pace_lines[0] and "genuine=1" in pace_lines[0], pace_lines[0]
        assert "race_message_history_init result=1 header=3 sentinel=1 genuine=FUN_0052bc30" in text
        assert "race_stall_producer" in text and "mode=4" in text and "history=" in text and "genuine=FUN_0051eff0" in text
        assert "race_message_display52e910 tick=50 count=0 emptyhelpers=0 kind=0 dispatch=0 handler=0x481250 resource=0x0 reslen=0 reshook=0 genuine=head" in text
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()



def test_race_mode4_empty_field_completion_uses_live_frame_backing(boot_exe):
    """A mode-four frame with no active cars must enter the oracle completion
    tail before downstream scanning. The harness only forces the empty-field
    input; timer-stop flags, context-depth mutation, session completion and
    conditional race preparation remain genuine composition."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "4"
    env["GPM2_BOOT_TEST_MODE4_EMPTY_FIELD"] = "1"
    env["GPM2_BOOT_TEST_WINDOW_DEPTH"] = "2"
    env["GPM2_BOOT_TEST_SUPPRESS_SWERVE"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    hwnd = None
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        start_running_session(process, hwnd)
        for _ in range(12):
            post_key(hwnd, 0x113, 1)
        lines = wait_for_trace(TRACE, "race_mode4_completion", process, timeout=10)
        first = next(ln for ln in lines if "race_mode4_completion" in ln)
        assert "depth=1" in first and "timer=1" in first, first
        assert "complete=1" in first and "reprepare=1" in first, first
        assert "backing=live" in first and "genuine=0x48b350-mode4-completion" in first, first
        lines = wait_for_trace(TRACE, "race_tick first=1", process, timeout=10)
        completion_index = max(index for index, line in enumerate(lines) if "race_mode4_completion" in line)
        tick_line = next((line for line in lines[completion_index + 1:] if "race_tick first=1" in line), None)
        assert tick_line is not None, first
        assert "scanned=0" in tick_line, tick_line
        text = TRACE.read_text(encoding="latin-1")
        assert "session_complete FUN_0050beb0" in text
        assert "write_session_type inc byte66dc37=5" in text
        assert "race_mode4_reprepare FUN_00486220" in text
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()

def test_race_frame_preserves_typed_control_flags_without_network_completion(boot_exe):
    """Oracle-layout control-table projection must not erase typed control
    flags during an ordinary race frame. The test seam only creates the same
    flags/disabled divergence produced by FUN_00450010; frame execution is genuine."""
    import os
    import re
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "5"
    env["GPM2_BOOT_TEST_CONTROL_FLAG_PROBE"] = "1"
    env["GPM2_BOOT_TEST_SUPPRESS_SWERVE"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    hwnd = None
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        start_running_session(process, hwnd)
        post_key(hwnd, 0x113, 1)
        lines = wait_for_trace(TRACE, "race_control_projection_probe", process, timeout=10)
        probe = next(ln for ln in lines if "race_control_projection_probe" in ln)
        before = re.search(r"before=([0-9]+)", probe)
        after = re.search(r"after=([0-9]+)", probe)
        assert before and after and before.group(1) == "1", probe
        assert after.group(1) == "1", probe
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()


def test_race_network_empty_field_completion_uses_live_frame_backing(boot_exe):
    """A network-mode frame with no active cars must take the oracle network
    completion branch before the session-five gate. The harness only forces
    the empty field, network bit and initial depth; depth mutation, timer stops,
    control-flag clearing, window capture and early return remain genuine composition."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "5"
    env["GPM2_BOOT_TEST_NETWORK_EMPTY_FIELD"] = "1"
    env["GPM2_BOOT_TEST_WINDOW_DEPTH"] = "2"
    env["GPM2_BOOT_TEST_SUPPRESS_SWERVE"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    hwnd = None
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        start_running_session(process, hwnd)
        for _ in range(12):
            post_key(hwnd, 0x113, 1)
        lines = wait_for_trace(TRACE, "race_network_completion", process, timeout=10)
        first = next(ln for ln in lines if "race_network_completion" in ln)
        import re
        flags_match = re.search(r"flags=0x([0-9a-fA-F]+)", first)
        assert flags_match is not None, first
        flags_value = int(flags_match.group(1), 16)
        assert "depth=1" in first, first
        assert (flags_value & 0x28) == 0x28 and (flags_value & 0x100) == 0, first
        assert "timer=2" in first and "fc400=1" in first, first
        assert "ctlclear=" in first and "capture=1" in first, first
        assert "backing=live" in first and "genuine=0x48b350-network-completion" in first, first
        lines = wait_for_trace(TRACE, "race_tick first=1", process, timeout=10)
        completion_index = max(index for index, line in enumerate(lines) if "race_network_completion" in line)
        tick_line = next((line for line in lines[completion_index + 1:] if "race_tick first=1" in line), None)
        assert tick_line is not None, first
        assert "scanned=0" in tick_line, tick_line
        text = TRACE.read_text(encoding="latin-1")
        assert "race_session5_completion" not in text
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()


def test_race_mode2_empty_field_completion_uses_live_frame_backing(boot_exe):
    """A mode-two frame with no active cars, a clear interaction word and a
    release counter crossing 60 must take the oracle empty-completion branch.
    The harness only forces those inputs; the counter increment, timer stops,
    screen update, FIA ordering, depth mutation and FUN_004a8f00 tail remain genuine."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "2"
    env["GPM2_BOOT_TEST_MODE2_EMPTY_FIELD"] = "1"
    env["GPM2_BOOT_TEST_WINDOW_DEPTH"] = "2"
    env["GPM2_BOOT_TEST_SUPPRESS_SWERVE"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    hwnd = None
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        start_running_session(process, hwnd)
        for _ in range(12):
            post_key(hwnd, 0x113, 1)
        lines = wait_for_trace(TRACE, "race_mode2_completion", process, timeout=10)
        first = next(ln for ln in lines if "race_mode2_completion" in ln)
        assert "counter=61" in first and "depth=1" in first, first
        assert "timer=2" in first and "screen=1" in first, first
        assert "fia=1" in first and "dialog=1" in first and "results=1" in first, first
        assert "scan=39" in first and "resultmsg=2" in first, first
        assert "cerase=0x44eb90" in first and "ceflags=" in first, first
        assert "backing=live" in first and "genuine=0x48b350-mode2-completion" in first, first
        lines = wait_for_trace(TRACE, "race_tick first=1", process, timeout=10)
        completion_index = max(index for index, line in enumerate(lines) if "race_mode2_completion" in line)
        tick_line = next((line for line in lines[completion_index + 1:] if "race_tick first=1" in line), None)
        assert tick_line is not None, first
        assert "scanned=0" in tick_line, tick_line
        text = TRACE.read_text(encoding="latin-1")
        assert "race_session5_completion" not in text
        assert "race_mode4_completion" not in text
        assert "race_network_completion" not in text
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()


def test_race_release_timeout_completion_uses_live_frame_backing(boot_exe):
    """A release counter crossing 5999 must take the oracle pre-scan timeout
    completion branch even while cars remain active. The harness only seeds the
    counter and depth; incrementing, branch selection and completion ordering remain genuine."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "2"
    env["GPM2_BOOT_TEST_RELEASE_TIMEOUT"] = "1"
    env["GPM2_BOOT_TEST_WINDOW_DEPTH"] = "2"
    env["GPM2_BOOT_TEST_SUPPRESS_SWERVE"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    hwnd = None
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            press_enter(hwnd, 0.3)
        start_running_session(process, hwnd)
        for _ in range(12):
            post_key(hwnd, 0x113, 1)
        lines = wait_for_trace(TRACE, "race_release_timeout_completion", process, timeout=10)
        first = next(ln for ln in lines if "race_release_timeout_completion" in ln)
        assert "counter=6000" in first and "depth=1" in first, first
        assert "timer=2" in first and "screen=1" in first, first
        assert "fia=1" in first and "prepare=1" in first and "results=1" in first, first
        assert "seen=39" in first and "copy=1" in first and "reg=0x4a9420" in first, first
        assert "create=1" in first and "cindex=1" in first and "ckey=0x400d" in first, first
        assert "act=1" in first and "cap=1" in first, first
        assert "wclose=4" in first and "region=1" in first and "menu=1" in first, first
        assert "scan=39" in first and "resultmsg=2" in first, first
        assert "cerase=0x44eb90" in first and "ceflags=" in first, first
        assert "backing=live" in first and "genuine=0x48b350-release-timeout" in first, first
        assert any("control_registration44e0e0_focus result=1 setlong=1 closemsg=1 top=1 active=1" in line for line in lines), lines
        lines = wait_for_trace(TRACE, "race_tick first=1", process, timeout=10)
        completion_index = max(index for index, line in enumerate(lines) if "race_release_timeout_completion" in line)
        tick_line = next((line for line in lines[completion_index + 1:] if "race_tick first=1" in line), None)
        assert tick_line is not None, first
        assert "scanned=0" in tick_line, tick_line
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()


def test_race_mode5_finish_cascade_fires_on_final_lap(boot_exe):
    """Mode-5 finish cascade: with the session-mode test seam forcing
    byte66dc37=5 (the genuine weekend progression to the race session
    is still a controlled frontier) and the lap target overridden to
    two, the first car completing lap two must fire the genuine finish
    transition: the check qualifies the finisher, increments the
    finish count and stamps the positions-frozen ordering. The finish
    arithmetic is untouched genuine reconstruction - only the session
    mode and lap target inputs are test seams."""
    import os
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_LAPS"] = "2"
    env["GPM2_BOOT_TEST_SUPPRESS_SWERVE"] = "1"
    env["GPM2_BOOT_TEST_SESSION_MODE"] = "5"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            post_key(hwnd, WM_KEYDOWN, 0x0d)
            post_key(hwnd, WM_KEYUP, 0x0d)
            import time as _time
            _time.sleep(0.3)
        start_running_session(process, hwnd)
        # The message consumer is genuinely gated on the registered race-screen
        # callback. Reach that screen through the dynamic session icon bank
        # before the finish rather than bypassing the screen-state predicate.
        for bank in (1, 2):
            post_mouse(hwnd, WM_MOUSEMOVE, 405, 440)
            post_mouse(hwnd, WM_LBUTTONDOWN, 405, 440)
            post_mouse(hwnd, WM_LBUTTONUP, 405, 440)
            wait_for_trace(TRACE, f"race_session_dynamic_bank bank={bank} lane=1", process)
        post_mouse(hwnd, WM_MOUSEMOVE, 440, 440)
        post_mouse(hwnd, WM_LBUTTONDOWN, 440, 440)
        post_mouse(hwnd, WM_LBUTTONUP, 440, 440)
        wait_for_trace(TRACE, "race_screen_transition result=1", process)
        # lap one wraps near tick 2200; the mode-five finish requires the
        # lap byte strictly past the target, so the third wrap (~tick 4400)
        # is the first finish opportunity.
        for _ in range(4900):
            post_key(hwnd, 0x113, 1)
        lines = wait_for_trace(TRACE, "race_session5_completion", process, timeout=25)
        completion_lines = [ln for ln in lines if "race_session5_completion" in ln]
        assert completion_lines, "finish completion never fired"
        first = completion_lines[0]
        import re
        firstfin = re.search(r"first=(-?\d+)", first)
        active = re.search(r"active=(\d+)", first)
        assert firstfin and int(firstfin.group(1)) >= 0, f"no first finisher recorded: {first}"
        assert active and int(active.group(1)) == 0, (
            f"first-finisher cascade did not leave every car inactive: {first}"
        )
        text = TRACE.read_text(encoding="latin-1")
        assert "post_session_screen FUN_004a77e0" in text
        assert "race_stalled_restore result=1 scanned=39 restored=0 active=0 car=0 genuine=FUN_0051f690" in text
        assert "race_start_stalled_restore" in text
        assert "race_stall_producer" in text and "mode=5" in text and "history=" in text
        display_lines = [ln for ln in text.splitlines() if "race_message_display52e910" in ln and "kind=6" in ln]
        assert any("resource=0x3ad7" in ln and "reslen=17" in ln and "reshook=1" in ln for ln in display_lines), (
            f"first-finisher display did not load its genuine resource text: {display_lines[-3:]}"
        )
        assert any(re.search(r"driverlen=([1-9][0-9]*)", ln) for ln in display_lines), (
            f"first-finisher display did not resolve a nonempty career driver name: {display_lines[-3:]}"
        )
        assert any(re.search(r"textglyphs=([1-9][0-9]*)", ln) for ln in display_lines), (
            f"first-finisher display did not render genuine message glyphs: {display_lines[-3:]}"
        )
        assert "race_message_asset52e910 file=helm1.edy" in text and " result=1 " in next(
            ln for ln in text.splitlines() if "race_message_asset52e910 file=helm1.edy" in ln
        )
        assert "race_message_asset52e910 file=resulcar.edy" in text and " result=1 " in next(
            ln for ln in text.splitlines() if "race_message_asset52e910 file=resulcar.edy" in ln
        )
        assert "race_message_image52e910" in text and "draws=1" in text and "rectangle=1" in text
        present_lines = [ln for ln in text.splitlines() if "race_message_present52e910" in ln]
        assert any("x=277" in ln and "y=37" in ln and "width=320" in ln and "height=200" in ln for ln in present_lines), (
            f"first-finisher display did not present its genuine rectangle chain: {present_lines[-3:]}"
        )
        assert "window_blit_getdc4f8630" in text and "window_blit_releasedc4f8630" in text, (
            "first-finisher rectangle chain did not use real window device-context boundaries"
        )
        image_decode_lines = [ln for ln in text.splitlines() if "race_message_image_decode52e910" in ln]
        assert any(r"file=tvs\end" in ln and " result=1 " in ln for ln in image_decode_lines), image_decode_lines[-3:]
        wear_lines = [ln for ln in text.splitlines() if "race_raw_wear " in ln]
        assert wear_lines, "raw lap wear was not applied in the live race frame"
        assert any("applied=1" in ln and "preq=" in ln for ln in wear_lines), (
            f"raw lap-wear evidence incomplete: {wear_lines[:3]}"
        )
        assert any("displayargs=24/1" in ln and "displaytarget=0x" in ln for ln in wear_lines), (
            f"raw lap-wear display dispatch evidence incomplete: {wear_lines[:3]}"
        )
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()


def test_race_session_clock_accumulates_without_garbage_jump(boot_exe):
    """Session-clock coherence: the car+0x4ea..+0x4f0 fields are the
    running race-time total, advanced per tick by the genuine jitter
    cascade and re-synced at each lap completion from the per-car
    persistent total records. Before the per-car record fix the records
    were a shared single word, so the lap-completion write-back copied
    out-of-bounds memory into the clock - a garbage jump from 0:03 to
    3:56 that tripped the genuine hour-two time-up freeze at minute
    five. With per-car records the clock accumulates smoothly and no
    premature freeze fires: cars must still be racing in state 8 past
    minute six with positions advancing."""
    import os
    import re
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    TRACE.unlink(missing_ok=True)
    env = dict(os.environ)
    env["GPM2_BOOT_TEST_LAPS"] = "2"
    env["GPM2_BOOT_TEST_SUPPRESS_SWERVE"] = "1"
    process = subprocess.Popen(
        [str(boot_exe), "--boottrace", str(ASSET_ROOT), str(TRACE)],
        cwd=ROOT,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        env=env,
    )
    try:
        hwnd = wait_for_window(process)
        reach_main_interface_after_quick_start(process, hwnd)
        post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
        post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
        post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
        wait_for_trace(TRACE, "race_announcement_ready", process)
        for _ in range(2):
            post_key(hwnd, WM_KEYDOWN, 0x0d)
            post_key(hwnd, WM_KEYUP, 0x0d)
            import time as _time
            _time.sleep(0.3)
        start_running_session(process, hwnd)
        release_both_player_cars_input(process, hwnd)
        for _ in range(3600):
            post_key(hwnd, 0x113, 1)
        wait_for_trace(TRACE, "race_progress minute=6", process, timeout=25)
        text = TRACE.read_text(encoding="latin-1")
        states = [int(m.group(1)) for m in re.finditer(r"race_progress minute=\d+ car0pos=-?\d+ car0state=(\d+)", text)]
        positions = [int(m.group(1)) for m in re.finditer(r"race_progress minute=\d+ car0pos=(-?\d+)", text)]
        jumps = re.findall(r"race_clock_jump", text)
        assert not jumps, "session clock still jumps through garbage record memory"
        assert 0x87 not in states, f"premature time-up freeze still fires: {states}"
        assert any(s == 8 for s in states), f"car zero never drove normally: {states}"
        assert positions[-1] != positions[-2] or positions[-2] != positions[-3], (
            f"car zero stopped advancing without any freeze: {positions}"
        )
    finally:
        if process.poll() is None:
            try:
                if hwnd:
                    user32.PostMessageW(hwnd, WM_CLOSE, 0, 0)
                    process.wait(timeout=3)
            except Exception:
                process.kill()
                process.wait()


def test_season_loop_closes_through_post_session_continue(boottrace_process):
    """The season loop executable end to end: after the weekend chain
    reaches the post-session screen, its continue control runs the genuine
    post-session action FUN_004a8080 - the generator FUN_004b82a0 fires,
    appends the fresh-career fixture events in oracle order and the
    calendar walk dispatches the first event. This is the loop closure:
    race weekend -> post-session -> generator -> calendar."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 296)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 296)
    post_mouse(hwnd, WM_LBUTTONUP, 595, 296)
    wait_for_trace(TRACE, "race_announcement_ready", process)
    # Two enters walk the bypassed transport/session-select chain into the
    # first hub. Each session then takes one activation to start and one to end.
    import time as _time
    for _ in range(2):
        post_key(hwnd, WM_KEYDOWN, 0x0d)
        post_key(hwnd, WM_KEYUP, 0x0d)
        _time.sleep(0.3)
    wait_for_trace(TRACE, "weekend_hub_ready type=1", process)
    for _ in range(3):
        start_running_session(process, hwnd)
        end_running_session_ok(process, hwnd)
        _time.sleep(0.2)
    complete_formation_pit_confirm(process, hwnd)
    start_running_session(process, hwnd)
    complete_empty_mode4_session(process, hwnd)
    start_running_session(process, hwnd)
    end_running_session_ok(process, hwnd)
    lines = wait_for_trace(TRACE, "post_session_screen FUN_004a77e0", process)
    post_key(hwnd, WM_KEYDOWN, 0x0d)
    post_key(hwnd, WM_KEYUP, 0x0d)
    lines = wait_for_trace(TRACE, "generator_", process, timeout=20)
    assert_ordered(
        lines,
        [
            "post_session_action FUN_004a8080",
        ],
    )


def test_generator_segment_spine_appends_fixture_events(boot_exe):
    """The genuine generator spine: fresh-career state (race index zero,
    season counter zero, fixture count modelled 16) appends the oracle
    per-race sequence types 0xc/0x17/0x18/8/6/7 in order for subject zero
    context one, the last-race-only types correctly absent, then the
    finalise converts the count and the dispatcher fires the first event
    (type 0xc routes to case six)."""
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    trace = SCRATCH / "gentest-trace.txt"
    trace.unlink(missing_ok=True)
    result = subprocess.run(
        [str(boot_exe), "--gentest", str(trace), "1"],
        cwd=ASSET_ROOT,
        capture_output=True,
        timeout=60,
    )
    assert result.returncode == 0
    lines = trace.read_text(encoding="latin-1").splitlines()
    assert_ordered(
        lines,
        [
            "fixture_order_source file=defaults.gcf count=16 first=15",
            "career_init genuine seed=1",
            "generator_segment FUN_004b82a0 raceindex=0 fixtures=16",
            "calendar_reset FUN_004c3c10 counts=0 first=0xff",
            "calendar_append FUN_004c3c40 slot=0 type=12 subject=0 context=1 count=1",
            "calendar_append FUN_004c3c40 slot=1 type=23 subject=0 context=1 count=2",
            "calendar_append FUN_004c3c40 slot=2 type=24 subject=0 context=1 count=3",
            "calendar_append FUN_004c3c40 slot=3 type=8 subject=0 context=1 count=4",
            "calendar_append FUN_004c3c40 slot=4 type=6 subject=0 context=1 count=5",
            "calendar_append FUN_004c3c40 slot=5 type=7 subject=0 context=1 count=6",
            "calendar_finalise FUN_004c3dc0 count=6 cursor=0xff",
            "calendar_event cursor=0 type=12 subject=0 context=1 case=6",
        ],
    )


def test_generator_season_transition_mutates_fixtures(boot_exe):
    """The season-transition tail of FUN_004b82a0: sixteen generator
    iterations walk the race index 0..15; the sixteenth increments it to
    the fixture count and fires the season-complete branch - the oracle
    79-percent mutation gate, the FUN_004c8a80 fixture mutation, the
    type-0x64 season-end append and the race index reset to zero. The
    mutated permutation must remain a duplicate-free arrangement of valid
    venue indices."""
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    trace = SCRATCH / "gentest-trace.txt"
    trace.unlink(missing_ok=True)
    result = subprocess.run(
        [str(boot_exe), "--gentest", str(trace), "32"],
        cwd=ASSET_ROOT,
        capture_output=True,
        timeout=60,
    )
    assert result.returncode == 0
    lines = trace.read_text(encoding="latin-1").splitlines()
    assert_ordered(
        lines,
        [
            "generator_tail raceindex_inc=1",
            "generator_tail raceindex_inc=15",
            "generator_tail raceindex_inc=16",
            "season_complete fixtures=16",
            "fixture_mutation FUN_004c8a80",
            "season_transition type=100 raceindex_reset=0",
        ],
    )
    mut = [l for l in lines if l.startswith("fixture_mutation FUN_004c8a80")]
    assert len(mut) == 1, mut

def test_calendar_arrow_key_navigation(boottrace_process):
    """Calendar-mode keyboard routing: after the band-two click
    transitions the game into phase two, byte 0x6e8ef0 is 2 and the
    oracle WndProc key-down routing passes key codes directly to
    FUN_00409dc0 through the compressed mode table at 0x401e0d. The
    DOWN arrow 0x28 adopts counter zero from the 9999 sentinel; the
    UP arrow 0x26 then cannot decrement below zero; the RIGHT arrow
    0x27 adjusts the transition byte toward phase three through the
    redraw path."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 100, 10)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 10)
    post_mouse(hwnd, WM_LBUTTONUP, 100, 10)
    lines = wait_for_trace(TRACE, "calendar_render_walk", process)
    assert "game_advance_transition_write byte715074=2" in [l.strip()[-45:] for l in lines][-1] or any(
        "byte715074=2" in l for l in lines)
    post_key(hwnd, WM_KEYDOWN, 0x28)
    post_key(hwnd, WM_KEYUP, 0x28)
    lines = wait_for_trace(TRACE, "game_advance_highlight_write dword715404=0", process)
    assert_ordered(
        lines,
        [
            "key_route mode=2 key=0x28 target=FUN_00409dc0",
            "game_advance FUN_00409dc0 arg=40 byte7153fc=1",
            "game_advance_down counter=0 from=9999",
            "game_advance_highlight_write dword715404=0",
        ],
    )
    post_key(hwnd, WM_KEYDOWN, 0x27)
    post_key(hwnd, WM_KEYUP, 0x27)
    lines = wait_for_trace(TRACE, "game_advance_transition_write byte715074=3", process)
    assert_ordered(
        lines,
        [
            "key_route mode=2 key=0x27 target=FUN_00409dc0",
            "game_advance_right localc=3",
            "game_advance_transition_write byte715074=3",
        ],
    )


def test_menu10_row0_engine_byte_read(boottrace_process):
    """FUN_004ef360: the contracts dispatcher writes the mode byte and
    team dword, then row zero genuinely reads the team-record engine
    byte at +5 (oracle absolute 0x69eb35 under the 0x69eb30 record
    base) before routing toward FUN_00451710. Control ten sits at
    x 490-550 y 396-440."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 520, 415)
    post_mouse(hwnd, WM_LBUTTONDOWN, 520, 415)
    lines = wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    dd = [l for l in lines if 'dropdown_ready' in l]
    assert 'menu=10' in dd[-1], dd[-1]
    parts = dd[-1].rsplit('x=', 1)[1]
    xpos = int(parts.split()[0]) + 10
    ypos = int(parts.split('y=')[1].split()[0]) + 8
    post_mouse(hwnd, WM_MOUSEMOVE, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONDOWN, xpos, ypos)
    post_mouse(hwnd, WM_LBUTTONUP, xpos, ypos)
    lines = wait_for_trace(TRACE, "menu10_row0_finish4e06a0", process)
    assert_ordered(
        lines,
        [
            "main_interface_menu_select FUN_0040b450 row=0 menu=10",
            "menu10_dispatch FUN_004ef360 row=0",
            "menu10_entry write6dd4f8=0xb copy69994=",
            "menu10_row0 enginebyte=",
            "menu10_row0_write copy6dc704=",
            "menu10_row0_init FUN_0044e0e0 draw=0x452030 action=0x451830 fallback=",
            "control_create index=1 type=1 id=0 left=500 top=409 right=560 bottom=453 key=108",
            "menu10_row0_create key=3 x=500 y=409 image=0x6c",
            "control_create index=2 type=1 id=0 left=570 top=359 right=630 bottom=403 key=111",
            "menu10_row0_create key=5 x=570 y=359 image=0x6f",
            "control_create index=3 type=1 id=0 left=570 top=409 right=630 bottom=453 key=16397",
            "menu10_row0_create key=1 x=570 y=409 image=0x400d",
            "menu10_row0_strip FUN_004508f0 y=21 flags=0",
            "control_setup4508f0_complete icons=10 hit=9999",
            "menu10_row0_finalize target=FUN_0044ead0",
            "menu10_row0_draw FUN_00452030 controlled=1",
            "control_redraw index=13 type=10 flags=4 sprite=82 image=0",
            "control_refresh_tail timer_flags=4 present=full",
            "notification_finalize FUN_004e06a0 arg=30",
            "notification_finalize_gate wordbit3=0 skipped=1",
            "menu10_row0_finish4e06a0 arg=30",
        ],
    )



def test_menu10_row2_driver_contract_screen(boottrace_process):
    """FUN_004ef440 row two creates its keyed enter control and five
    driver-row controls before the icon strip and direct activation."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 520, 415)
    post_mouse(hwnd, WM_LBUTTONDOWN, 520, 415)
    lines = wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    dd = [l for l in lines if 'dropdown_ready' in l and 'menu=10' in l]
    parts = dd[-1].rsplit('x=', 1)[1]
    xpos = int(parts.split()[0]) + 10
    ypos = int(parts.split('y=')[1].split()[0]) + 8
    post_mouse(hwnd, WM_MOUSEMOVE, xpos, ypos + 32)
    post_mouse(hwnd, WM_LBUTTONDOWN, xpos, ypos + 32)
    post_mouse(hwnd, WM_LBUTTONUP, xpos, ypos + 32)
    lines = wait_for_trace(TRACE, "menu10_row2_tail", process)
    assert_ordered(
        lines,
        [
            "menu10_row2 target=FUN_004ef440",
            "menu10_row2_write dword69c994=",
            "menu10_row2_init FUN_0044e0e0 draw=0x4ef570 action=0x4efa60 fallback=",
            "control_create index=1 type=1 id=0 left=570 top=409 right=630 bottom=453 key=16397",
            "menu10_row2_create key=1 x=570 y=409 image=0x400d",
            "control_create index=2 type=1 id=0 left=28 top=88 right=188 bottom=114 key=0",
            "menu10_row2_row row=0 index=2 id=0 x=28 y=88",
            "control_create index=6 type=1 id=4 left=28 top=128 right=188 bottom=154 key=0",
            "menu10_row2_row row=4 index=6 id=4 x=28 y=128",
            "menu10_row2_rows count=5 imagebase=0x1c",
            "menu10_row2_strip FUN_004508f0 y=21 flags=0",
            "control_setup4508f0_complete icons=10 hit=9999",
            "menu10_row2_finalize target=FUN_0044ead0",
            "menu10_row2_draw FUN_004ef570 controlled=1",
            "control_redraw index=16 type=10 flags=4 sprite=82 image=0",
            "control_refresh_tail timer_flags=4 present=full",
            "menu10_row2_tail gate=word6b4754bit3",
        ],
    )


def test_menu10_row1_driver_contract_screen(boottrace_process):
    """FUN_004eff60 row one registers its screen, creates the keyed enter
    control, creates the non-mode-ten icon strip and activates directly."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 520, 415)
    post_mouse(hwnd, WM_LBUTTONDOWN, 520, 415)
    lines = wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    dd = [l for l in lines if 'dropdown_ready' in l and 'menu=10' in l]
    parts = dd[-1].rsplit('x=', 1)[1]
    xpos = int(parts.split()[0]) + 10
    ypos = int(parts.split('y=')[1].split()[0]) + 8
    post_mouse(hwnd, WM_MOUSEMOVE, xpos, ypos + 16)
    post_mouse(hwnd, WM_LBUTTONDOWN, xpos, ypos + 16)
    post_mouse(hwnd, WM_LBUTTONUP, xpos, ypos + 16)
    lines = wait_for_trace(TRACE, "menu10_row1_finish4e06a0", process)
    assert_ordered(
        lines,
        [
            "menu10_row1 target=FUN_004eff60",
            "menu10_row1_write dword69c994=",
            "menu10_row1_init FUN_0044e0e0 draw=0x4f00f0 action=0x4f0ae0 fallback=",
            "control_create index=1 type=1 id=0 left=570 top=409 right=630 bottom=453 key=16397",
            "menu10_row1_create key=1 x=570 y=409 image=0x400d",
            "menu10_row1_rows count=5 imagebase=0x56",
            "menu10_row1_strip FUN_004508f0 y=21 flags=0",
            "control_setup4508f0_complete icons=10 hit=9999",
            "menu10_row1_finalize target=FUN_0044ead0",
            "menu10_row1_draw FUN_004f00f0 controlled=1",
            "control_redraw index=11 type=10 flags=4 sprite=82 image=0",
            "control_refresh_tail timer_flags=4 present=full",
            "notification_finalize FUN_004e06a0 arg=25",
            "notification_finalize_gate wordbit3=0 skipped=1",
            "menu10_row1_finish4e06a0 arg=25",
        ],
    )



def test_menu10_rows34_contract_screens(boottrace_process):
    """FUN_004f0f90 and FUN_004f2070 rows three and four execute their
    genuine entries. Row four genuinely reads and clamps the team-record
    byte at +0x20 (stride 3704) before the stream copy."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    for row, needle in ((3, "menu10_row3_series"), (4, "menu10_row4_rows")):
        post_mouse(hwnd, WM_MOUSEMOVE, 520, 415)
        post_mouse(hwnd, WM_LBUTTONDOWN, 520, 415)
        lines = wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
        dd = [l for l in lines if 'dropdown_ready' in l and 'menu=10' in l]
        parts = dd[-1].rsplit('x=', 1)[1]
        xpos = int(parts.split()[0]) + 10
        ypos = int(parts.split('y=')[1].split()[0]) + 8
        post_mouse(hwnd, WM_MOUSEMOVE, xpos, ypos + row * 16)
        post_mouse(hwnd, WM_LBUTTONDOWN, xpos, ypos + row * 16)
        post_mouse(hwnd, WM_LBUTTONUP, xpos, ypos + row * 16)
        lines = wait_for_trace(TRACE, needle, process)
    assert_ordered(
        lines,
        [
            "menu10_row3 target=FUN_004f0f90",
            "menu10_row3_write dword69c994=",
            "menu10_row3_init FUN_0044e0e0 draw=0x4f1110 action=0x4f17c0 fallback=",
            "menu10_row3_create key=1 x=570 y=409 image=0x400d",
            "menu10_row3_series base=0x6e8b10 stride=0x24",
            "menu10_row4 target=FUN_004f2070",
            "menu10_row4_write dword69c994=",
            "menu10_row4_stream copy6dc704=",
            "menu10_row4_rows count=5 recordwords=0x6dfa4e stride=36",
        ],
    )
    row4 = [l for l in lines if 'menu10_row4_write' in l]
    assert 'byte20raw=5 byte20=5' in row4[-1], row4[-1]


def test_menu7_row1_screen_skeleton(boottrace_process):
    """FUN_004707e0 row one: the small screen population - dword 0x69c994
    set, the registration and the enter/escape keyed controls."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 115)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 115)
    lines = wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    dd = [l for l in lines if 'dropdown_ready' in l]
    post_mouse(hwnd, WM_MOUSEMOVE, 560, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 560, 160)
    post_mouse(hwnd, WM_LBUTTONUP, 560, 160)
    lines = wait_for_trace(TRACE, "menu7_row1_ready mode=11", process, timeout=2.0)
    assert_ordered(
        lines,
        [
            "menu7_dispatch FUN_004707e0 row=1",
            "menu7_row1 write645d02=0 target=FUN_00470860",
            "control_create index=1 type=1 id=0 left=570 top=409 right=630 bottom=453 key=16397",
            "menu7_row1_create key=0x400d x=570 y=409",
            "control_create index=2 type=1 id=0 left=500 top=409 right=560 bottom=453 key=16411",
            "menu7_row1_create key=0x401b x=500 y=409",
            "menu7_row1_finish FUN_004508f0 y=21 flags=0",
            "control_setup4508f0_icon slot=0 id=201 x=0 y=21 state=0 mode=1 flags=4",
            "control_setup4508f0_icon slot=8 id=236 x=160 y=21 state=70 mode=71 flags=4",
            "control_setup4508f0_complete icons=10 hit=9999",
            "menu7_row1_finalize target=FUN_0044ead0",
            "menu7_row1_draw FUN_00470920 controlled=1",
            "control_redraw index=1 type=1 flags=4 sprite=1 image=1",
            "control_redraw index=12 type=10 flags=4 sprite=82 image=0",
            "control_refresh_tail timer_flags=4 present=full",
            "menu7_row1_ready mode=11",
        ],
    )


def test_menu2_row3_year_gate_notification(boottrace_process):
    """FUN_004e8470 row three: the season-year word gates the screen -
    genuine first-init year 1996 routes to the LoadString pair through
    the non-blocking notification instead of the FUN_004dee50 screen."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 355)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 355)
    wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 303)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 303)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 303)
    lines = wait_for_trace(TRACE, "menu2_row3", process)
    assert_ordered(
        lines,
        [
            "main_interface_menu_select FUN_0040b450 row=3 menu=2",
            "menu2_dispatch FUN_004e8470 row=3",
            "menu2_row3 year=1996 dialog=0x9c5/0x1b92 flags=0x30 notify=FUN_00505030 result=1",
        ],
    )


def test_team_menu_keyindex_dialog_gate(boottrace_process):
    """FUN_0041c8d0 entry eight: the keyindex control reads the team
    record personnel-slot byte at 0x3b4 + 52 * (mode - 4) - byte 0x21
    suppresses the notification dialog, anything else shows it. The
    genuine first-init byte is 0x21, so the dialog is genuinely
    suppressed."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 50)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 50)
    wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 570, 90)
    post_mouse(hwnd, WM_LBUTTONDOWN, 570, 90)
    post_mouse(hwnd, WM_LBUTTONUP, 570, 90)
    wait_for_trace(TRACE, "team_menu_ready mode=11", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 240, 110)
    post_mouse(hwnd, WM_LBUTTONDOWN, 240, 110)
    post_mouse(hwnd, WM_LBUTTONUP, 240, 110)
    lines = wait_for_trace(TRACE, "team_menu_action_case case=7", process)
    assert_ordered(
        lines,
        [
            "team_menu_action FUN_0041c8d0 active=18",
            "team_menu_action_case case=7 slot=0x21 suppressed=1",
        ],
    )


def test_team_menu_enter_exits_to_main_interface(boottrace_process):
    """FUN_0041c8d0 entry five: the enter control routes through the
    FUN_00412a40 thunk into FUN_0040b0a0, which in mode zero genuinely
    re-enters the main interface - the team menu is not a dead end."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 50)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 50)
    wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 570, 90)
    post_mouse(hwnd, WM_LBUTTONDOWN, 570, 90)
    post_mouse(hwnd, WM_LBUTTONUP, 570, 90)
    wait_for_trace(TRACE, "team_menu_ready mode=11", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 570, 410)
    post_mouse(hwnd, WM_LBUTTONDOWN, 570, 410)
    post_mouse(hwnd, WM_LBUTTONUP, 570, 410)
    lines = wait_for_trace_count(TRACE, "main_interface_entry FUN_0040b0a0", 2, process)
    assert_ordered(
        lines,
        [
            "team_menu_action FUN_0041c8d0 active=16",
            "team_menu_action_case case=5 target=FUN_00412a40 accept=FUN_0040b0a0 mode0=maininterface",
        ],
    )


def test_team_menu_escape_restores_snapshot(boottrace_process):
    """FUN_0041c8d0 entry six cancel semantics: incrementing a label-row
    stat then clicking escape restores the snapshot zeros, so a further
    increment reads one again rather than two - executable-verifying
    the FUN_0041e790 copy-back loop end to end."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 50)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 50)
    wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 570, 90)
    post_mouse(hwnd, WM_LBUTTONDOWN, 570, 90)
    post_mouse(hwnd, WM_LBUTTONUP, 570, 90)
    wait_for_trace(TRACE, "team_menu_ready mode=11", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 185, 272)
    post_mouse(hwnd, WM_LBUTTONDOWN, 185, 272)
    post_mouse(hwnd, WM_LBUTTONUP, 185, 272)
    wait_for_trace(TRACE, "team_menu_staffstat row=4 write6b3d28=1 value=1", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 570, 359)
    post_mouse(hwnd, WM_LBUTTONDOWN, 570, 359)
    post_mouse(hwnd, WM_LBUTTONUP, 570, 359)
    lines = wait_for_trace(TRACE, "team_menu_action_case case=6", process)
    assert_ordered(
        lines,
        [
            "team_menu_action FUN_0041c8d0 active=17",
            "team_menu_action_case case=6 target=FUN_0041e790 mode=4 restore=snapshot",
        ],
    )
    post_mouse(hwnd, WM_MOUSEMOVE, 185, 272)
    post_mouse(hwnd, WM_LBUTTONDOWN, 185, 272)
    post_mouse(hwnd, WM_LBUTTONUP, 185, 272)
    lines = wait_for_trace_count(TRACE, "team_menu_staffstat row=4 write6b3d28=1 value=1", 2, process)


def test_team_menu_action_routing(boottrace_process):
    """FUN_0041c8d0 compressed-table routing. The oracle increments the
    active control and indexes the byte sub-table, pinned at
    0x41d466-0x41d48a: with the genuine control inventory the stat rows
    1-5 route to entry two, the label rows 6-10 to the staff-stat
    increment, the value rows 11-15 to the negotiation cascade, enter
    16 to the accept thunk, escape 17 to the snapshot restore and the
    keyindex control 18 to the dialog entry. Executable-verified
    clicking the first value row routing control eleven to case four."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 50)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 50)
    wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 570, 90)
    post_mouse(hwnd, WM_LBUTTONDOWN, 570, 90)
    post_mouse(hwnd, WM_LBUTTONUP, 570, 90)
    wait_for_trace(TRACE, "team_menu_ready mode=11", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 110, 272)
    post_mouse(hwnd, WM_LBUTTONDOWN, 110, 272)
    post_mouse(hwnd, WM_LBUTTONUP, 110, 272)
    lines = wait_for_trace(TRACE, "team_menu_action_case case=4", process)
    assert_ordered(
        lines,
        [
            "team_menu_action FUN_0041c8d0 active=11",
            "team_menu_action_case case=4 row=4 word=0 noop=1",
        ],
    )


def test_team_menu_row0_entry_prelude(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 595, 50)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 50)
    wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 570, 90)
    post_mouse(hwnd, WM_LBUTTONDOWN, 570, 90)
    post_mouse(hwnd, WM_LBUTTONUP, 570, 90)
    lines = wait_for_trace(TRACE, "team_menu_ready mode=11", process)
    assert_ordered(
        lines,
        [
            "team_menu_entry_row0 write6e9328=4 target=FUN_0041b090",
            "team_menu_entry FUN_0041b090 mode=4",
            "team_menu_aggregate FUN_0041e2a0 rows=7 written=42",
            "team_menu_lookup team=0 result=0 target=FUN_00441650",
            "team_menu_finish FUN_004508f0 y=21 flags=0",
            "control_setup4508f0_icon slot=0 id=201 x=0 y=21 state=0 mode=1 flags=4",
            "control_setup4508f0_icon slot=9 id=242 x=180 y=21 state=82 mode=83 flags=4",
            "control_setup4508f0_complete icons=10 hit=9999",
            "team_menu_activate FUN_0044ead0 arg=0",
            "control_refresh_tail timer_flags=4 present=full",
        ],
    )


def test_team_menu_row5_entry_prelude(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 595, 50)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 50)
    wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    # Row five is the sixth dropdown row: 16-pixel rows under y=74.
    post_mouse(hwnd, WM_MOUSEMOVE, 570, 170)
    post_mouse(hwnd, WM_LBUTTONDOWN, 570, 170)
    post_mouse(hwnd, WM_LBUTTONUP, 570, 170)
    lines = wait_for_trace(TRACE, "team_menu_row5_entry_tail", process)
    assert_ordered(
        lines,
        [
            "team_menu_entry_row5 target=FUN_0041a990",
            "team_menu_row5_entry FUN_0041a990",
            "team_menu_row5_file file=general.edy dest=6dc704 offset=0 size=0x7bc0 result=1 genuine=FUN_00403340",
            "team_menu_row5_scan FUN_0041a8f0 count=0",
            "team_menu_row5_entry_tail target=FUN_0044d760 dialog 0x1922 controlled=1",
        ],
    )


def test_team_menu_row4_entry_prelude(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 595, 50)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 50)
    wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    # Row four is the fifth dropdown row: 16-pixel rows under y=74.
    post_mouse(hwnd, WM_MOUSEMOVE, 570, 154)
    post_mouse(hwnd, WM_LBUTTONDOWN, 570, 154)
    post_mouse(hwnd, WM_LBUTTONUP, 570, 154)
    lines = wait_for_trace(TRACE, "team_menu_row4_tail", process)
    assert_ordered(
        lines,
        [
            "team_menu_entry_row4 write6e8b04=0 write6e9328=8 target=FUN_00413200",
            "team_menu_row4_entry FUN_00413200",
            "team_menu_row4_zero write6b7570=0",
            "team_menu_row4_file file=persbutt.edy dest=6dc704 offset=0 size=0x5280 result=1 genuine=FUN_00403340",
            "team_menu_row4_file file=flagpics.edy dest=6f7344 offset=0 size=0xc004 result=1 genuine=FUN_00403340",
            "team_menu_row4_init FUN_0044e0e0 draw=FUN_004134c0 action=FUN_004148c0 fallback=FUN_0040bd00",
            "team_menu_row4_create index=1 key=110 x=340 y=425 keyindex=1",
            "team_menu_row4_create index=4 key=49 x=5 y=387 keyindex=0",
            "team_menu_row4_create index=6 key=51 x=432 y=387 keyindex=0",
            "team_menu_row4_mutations skipped team=0 selected=0",
            "team_menu_row4_finalize target=FUN_0044ead0",
            "team_menu_row4_draw FUN_004134c0 controlled=1",
            "control_redraw index=6 type=1 flags=4 sprite=9 image=0",
            "control_refresh_tail timer_flags=4 present=full",
            "team_menu_row4_tail mutations=3 slots=FUN_004417d0 textdraws controlled=1",
        ],
    )


def test_team_menu_row4_next_navigation(boottrace_process):
    """FUN_004148c0 case one: the key-0x6e control increments the personnel
    index wrapping thirteen to zero and skipping type-two records, verified
    through repeated clicks in flat first-init state."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 50)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 50)
    wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 570, 154)
    post_mouse(hwnd, WM_LBUTTONDOWN, 570, 154)
    post_mouse(hwnd, WM_LBUTTONUP, 570, 154)
    wait_for_trace(TRACE, "team_menu_row4_tail", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 341, 426)
    post_mouse(hwnd, WM_LBUTTONDOWN, 341, 426)
    post_mouse(hwnd, WM_LBUTTONUP, 341, 426)
    lines = wait_for_trace(TRACE, "team_menu_row4_case case=1", process)
    assert_ordered(
        lines,
        [
            "team_menu_row4_action FUN_004148c0 active=1",
            "team_menu_row4_case case=1 next index=1 refresh=FUN_004148b0/FUN_00416e20 controlled=1",
        ],
    )
    post_mouse(hwnd, WM_MOUSEMOVE, 341, 426)
    post_mouse(hwnd, WM_LBUTTONDOWN, 341, 426)
    post_mouse(hwnd, WM_LBUTTONUP, 341, 426)
    lines = wait_for_trace_count(TRACE, "team_menu_row4_case case=1 next index=2", 1, process)


def test_team_menu_row4_slot_select(boottrace_process):
    """FUN_004148c0 cases four through six: clicking the second digit slot
    stores control minus four into dword 0x69c998, verified through the
    slot rect at (221,387)."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 595, 50)
    post_mouse(hwnd, WM_LBUTTONDOWN, 595, 50)
    wait_for_trace(TRACE, "main_interface_dropdown_ready", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 570, 154)
    post_mouse(hwnd, WM_LBUTTONDOWN, 570, 154)
    post_mouse(hwnd, WM_LBUTTONUP, 570, 154)
    wait_for_trace(TRACE, "team_menu_row4_tail", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 222, 388)
    post_mouse(hwnd, WM_LBUTTONDOWN, 222, 388)
    post_mouse(hwnd, WM_LBUTTONUP, 222, 388)
    lines = wait_for_trace(TRACE, "panel_finalize_mode byte6e8ef0=11", process)
    assert_ordered(
        lines,
        [
            "team_menu_row4_action FUN_004148c0 active=5",
            "team_menu_row4_case case=slot control=5 write69c998=1",
            "team_menu_row4_panel FUN_00414a10 slot=1 height=0xdc slotbyte=0 scanhit=0 res=0x79 draw=0x414cd0",
            "team_menu_row4_panel_button res=0x1fd9 key=0x73 x=5 y=105",
            "panel_finalize FUN_00406770 arg=0",
            "panel_finalize_mode byte6e8ef0=11",
        ],
    )


def test_car_menu_row6_spinner_increment_decrement(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 300)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=6 highlight=6", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 300)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 300)
    wait_for_trace(TRACE, "car_menu_row6_ready mode=11", process)

    # Case four (key 0x2d control at x=223) increments the genuine seeded stat (20 at init).
    post_mouse(hwnd, WM_MOUSEMOVE, 225, 82)
    post_mouse(hwnd, WM_LBUTTONDOWN, 225, 82)
    post_mouse(hwnd, WM_LBUTTONUP, 225, 82)
    wait_for_trace(TRACE, "car_menu_row6_spinner case=4 stat=21 redraw=FUN_00461de0 arg=1 controlled=1", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 225, 82)
    post_mouse(hwnd, WM_LBUTTONDOWN, 225, 82)
    post_mouse(hwnd, WM_LBUTTONUP, 225, 82)
    wait_for_trace(TRACE, "car_menu_row6_spinner case=4 stat=22 redraw=FUN_00461de0 arg=1 controlled=1", process)
    # Case three (key 0x3d control at x=243) decrements when positive.
    post_mouse(hwnd, WM_MOUSEMOVE, 245, 82)
    post_mouse(hwnd, WM_LBUTTONDOWN, 245, 82)
    post_mouse(hwnd, WM_LBUTTONUP, 245, 82)
    wait_for_trace(TRACE, "car_menu_row6_spinner case=3 stat=21 redraw=FUN_00461de0 arg=1 controlled=1", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 245, 82)
    post_mouse(hwnd, WM_LBUTTONDOWN, 245, 82)
    post_mouse(hwnd, WM_LBUTTONUP, 245, 82)
    wait_for_trace(TRACE, "car_menu_row6_spinner case=3 stat=20 redraw=FUN_00461de0 arg=1 controlled=1", process)


def test_car_menu_row6_teamview_toggle_repopulates(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 300)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=6 highlight=6", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 300)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 300)
    wait_for_trace(TRACE, "car_menu_row6_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 530, 420)
    post_mouse(hwnd, WM_LBUTTONDOWN, 530, 420)
    post_mouse(hwnd, WM_LBUTTONUP, 530, 420)
    lines = wait_for_trace_count(TRACE, "car_menu_row6_ready mode=11", 2, process)
    assert_ordered(
        lines,
        [
            "car_menu_row6_action FUN_00462210 active=2",
            "car_menu_row6_teamview write69c994=11 write69c998=7",
            "car_menu_row6_populate_entry FUN_00461900",
            "car_menu_row6_create index=2 key=16421 x=500 y=409 image=7",
            "car_menu_row6_pair row=0 key=49 x=270 y=142 flags=8",
            "car_menu_row6_pair row=4 key=53 x=270 y=222 flags=8",
            "car_menu_row6_pair row=6 key=54 x=270 y=242 flags=8",
            "car_menu_row6_finish FUN_004508f0 y=21 flags=0",
            "control_setup4508f0_icon slot=0 id=201 x=0 y=21 state=0 mode=1 flags=4",
            "control_setup4508f0_icon slot=9 id=242 x=180 y=21 state=82 mode=83 flags=4",
            "control_setup4508f0_complete icons=10 hit=2",
            "car_menu_row6_ready mode=11",
        ],
    )


def test_car_menu_row6_rowclick_reaches_purchase_dialog(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 300)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=6 highlight=6", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 300)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 300)
    wait_for_trace(TRACE, "car_menu_row6_ready mode=11", process)

    # Click the row-zero digit control (x=270 y=142, 20x20 box). With the
    # genuine seeded matrix every validation gate passes and the path derives purchase
    # flag two, ending at the controlled confirmation-dialog boundary. The cost is
    # genuine: entry fifteen of bucket zero carries 12600 from the procedural cost
    # loop (row fourteen 6300 doubled), doubled again by the purchase path.
    post_mouse(hwnd, WM_MOUSEMOVE, 275, 150)
    post_mouse(hwnd, WM_LBUTTONDOWN, 275, 150)
    post_mouse(hwnd, WM_LBUTTONUP, 275, 150)
    lines = wait_for_trace(TRACE, "car_menu_row6_purchase_dialog FUN_0044d760 type=4 controlled=1", process)
    assert_ordered(
        lines,
        [
            "car_menu_row6_action FUN_00462210 active=5",
            "car_menu_row6_rowclick control=5 controlslot=0",
            "car_menu_row6_rowclick_tablebyte labelbyte=16 entry=16 pass=1",
            "car_menu_row6_rowclick_countbyte value=0 pass=1",
            "car_menu_row6_rowclick_flag flag=2",
            "car_menu_row6_purchase cost=25200",
            "car_menu_row6_purchase_deselect write717610=9999",
            "car_menu_row6_purchase_dialog FUN_0044d760 type=4 controlled=1",
        ],
    )


def test_car_menu_row6_rowhelper_is_mouse_active(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 300)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=6 highlight=6", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 300)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 300)
    wait_for_trace(TRACE, "car_menu_row6_ready mode=11", process)

    # The type-nine row helper is a real control in the oracle population:
    # row zero occupies x 120-250, y 143-159. Clicking its interior activates
    # control seven with the same row-zero metadata as the digit/letter pair.
    post_mouse(hwnd, WM_MOUSEMOVE, 150, 150)
    post_mouse(hwnd, WM_LBUTTONDOWN, 150, 150)
    post_mouse(hwnd, WM_LBUTTONUP, 150, 150)
    lines = wait_for_trace(TRACE, "car_menu_row6_purchase_dialog FUN_0044d760 type=4 controlled=1", process)
    assert_ordered(
        lines,
        [
            "control_hit index=7",
            "car_menu_row6_action FUN_00462210 active=7",
            "car_menu_row6_rowclick control=7 controlslot=0",
            "car_menu_row6_purchase cost=25200",
            "car_menu_row6_purchase_dialog FUN_0044d760 type=4 controlled=1",
        ],
    )


def test_car_menu_row6_back_returns_to_main_interface(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 300)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=6 highlight=6", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 300)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 300)
    wait_for_trace(TRACE, "car_menu_row6_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 600, 419)
    post_mouse(hwnd, WM_LBUTTONDOWN, 600, 419)
    post_mouse(hwnd, WM_LBUTTONUP, 600, 419)
    lines = wait_for_trace_count(TRACE, "main_interface_ready mode=11", 2, process)
    assert_ordered(
        lines,
        [
            "car_menu_row6_action FUN_00462210 active=1",
            "car_menu_row6_back FUN_00453950 write645d02=0 target=FUN_0040b0a0",
            "main_interface_entry FUN_0040b0a0",
            "main_interface_ready mode=11",
        ],
    )


def test_car_menu_row2_team_switch_panel_entry(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 236)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=2 highlight=2", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 236)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 236)
    wait_for_trace(TRACE, "car_menu_row2_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 600, 370)
    post_mouse(hwnd, WM_LBUTTONDOWN, 600, 370)
    post_mouse(hwnd, WM_LBUTTONUP, 600, 370)
    lines = wait_for_trace(TRACE, "car_internals_teamswitch_finish FUN_00406770 arg=0", process)
    assert_ordered(
        lines,
        [
            "car_menu_row2_action FUN_00459890 active=1",
            "car_menu_row2_teamswitch target=FUN_0045ebd0",
            "car_internals_teamswitch FUN_0045ebd0",
            "car_internals_teamswitch_finish FUN_00406770 arg=0",
        ],
    )


def test_car_menu_row2_back_returns_to_main_interface(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 236)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=2 highlight=2", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 236)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 236)
    wait_for_trace(TRACE, "car_menu_row2_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 600, 419)
    post_mouse(hwnd, WM_LBUTTONDOWN, 600, 419)
    post_mouse(hwnd, WM_LBUTTONUP, 600, 419)
    lines = wait_for_trace_count(TRACE, "main_interface_ready mode=11", 2, process)
    assert_ordered(
        lines,
        [
            "car_menu_row2_action FUN_00459890 active=3",
            "car_menu_row2_back FUN_00453950 write645d02=0 target=FUN_0040b0a0",
            "main_interface_entry FUN_0040b0a0",
            "main_interface_ready mode=11",
        ],
    )


def test_car_menu_row2_accept_resolver(boottrace_process):
    """FUN_00459890 control two - the key-0x70 control at (480,425). Mode
    zero with the viewed team equal to the player team runs the
    FUN_004655a0 resolver with the viewed team and car indices; a nonzero
    result fires the FUN_0045f220 refresh boundary."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 236)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=2 highlight=2", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 236)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 236)
    wait_for_trace(TRACE, "car_menu_row2_ready mode=11", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 480, 425)
    post_mouse(hwnd, WM_LBUTTONDOWN, 480, 425)
    post_mouse(hwnd, WM_LBUTTONUP, 480, 425)
    lines = wait_for_trace(TRACE, "car_menu_row2_accept resolver=FUN_004655a0", process)
    assert_ordered(
        lines,
        [
            "car_menu_row2_action FUN_00459890 active=2",
            "car_menu_row2_accept resolver=FUN_004655a0 team=0 car=0 result=1 refresh=FUN_0045f220 controlled=1",
        ],
    )


def test_car_menu_row2_grid_rows(boottrace_process):
    """FUN_00459890 grid-row dispatch. In mode zero the grid rows are
    controls five through thirteen (control zero is the base screen
    control, one through four the keyed controls); they share the grid
    logic, which in flat first-init state resolves through the equal-team
    path into the buy/manufacture cascade boundary."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 236)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=2 highlight=2", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 236)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 236)
    wait_for_trace(TRACE, "car_menu_row2_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 300, 125)
    post_mouse(hwnd, WM_LBUTTONDOWN, 300, 125)
    post_mouse(hwnd, WM_LBUTTONUP, 300, 125)
    lines = wait_for_trace(TRACE, "car_menu_row2_gridrow_redraw", process)
    assert_ordered(
        lines,
        [
            "car_menu_row2_action FUN_00459890 active=6",
            "car_menu_row2_gridrow control=6 metadata=1",
            "car_menu_row2_gridrow resolver=FUN_004655a0 team=0 car=0 result=1",
            "car_menu_row2_gridrow_mechanic write6b3d28=1",
            "car_menu_row2_gridrow_toggle bit=1",
            "car_menu_row2_gridrow_recompute FUN_00459eb0",
        ],
    )
    toggles = [l for l in lines if "car_menu_row2_gridrow_toggle" in l]
    before = int(toggles[0].split("word_before=")[1].split()[0])
    after = int(toggles[0].split("word_after=")[1].split()[0])
    assert after == (before ^ 2), (before, after)

    # a second click on the same row toggles the bit back off
    post_mouse(hwnd, WM_MOUSEMOVE, 300, 125)
    post_mouse(hwnd, WM_LBUTTONDOWN, 300, 125)
    post_mouse(hwnd, WM_LBUTTONUP, 300, 125)
    lines = wait_for_trace_count(TRACE, "car_menu_row2_gridrow_toggle", 2, process)
    toggles = [l for l in lines if "car_menu_row2_gridrow_toggle" in l]
    before2 = int(toggles[-1].split("word_before=")[1].split()[0])
    after2 = int(toggles[-1].split("word_after=")[1].split()[0])
    assert before2 == after, (before2, after)
    assert after2 == before, (after2, before)


def test_car_menu_row3_back_returns_to_main_interface(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 252)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=3 highlight=3", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 252)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 252)
    wait_for_trace(TRACE, "car_menu_row3_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 600, 419)
    post_mouse(hwnd, WM_LBUTTONDOWN, 600, 419)
    post_mouse(hwnd, WM_LBUTTONUP, 600, 419)
    lines = wait_for_trace_count(TRACE, "main_interface_ready mode=11", 2, process)
    assert_ordered(
        lines,
        [
            "car_menu_row3_action FUN_0046b130 active=1",
            "car_menu_row3_back target=FUN_00409dc0 arg=0 mode0=maininterface",
            "main_interface_entry FUN_0040b0a0",
            "main_interface_ready mode=11",
        ],
    )


def test_car_menu_row4_back_returns_to_main_interface(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 268)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=4 highlight=4", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 268)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 268)
    wait_for_trace(TRACE, "car_menu_row4_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 600, 419)
    post_mouse(hwnd, WM_LBUTTONDOWN, 600, 419)
    post_mouse(hwnd, WM_LBUTTONUP, 600, 419)
    lines = wait_for_trace_count(TRACE, "main_interface_ready mode=11", 2, process)
    assert_ordered(
        lines,
        [
            "car_menu_row4_action FUN_00469d60 active=1",
            "car_menu_row4_back FUN_0040b0a0",
            "main_interface_entry FUN_0040b0a0",
            "main_interface_ready mode=11",
        ],
    )


def test_car_menu_row4_digit_row_opens_click_panel(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 268)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=4 highlight=4", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 268)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 268)
    wait_for_trace(TRACE, "car_menu_row4_ready mode=11", process)

    post_key(hwnd, WM_KEYDOWN, ord("1"))
    post_key(hwnd, WM_KEYUP, ord("1"))
    lines = wait_for_trace(TRACE, "car_menu_row4_clickpanel_ready digit=1", process)
    assert_ordered(
        lines,
        [
            "car_menu_row4_action FUN_00469d60 active=3",
            "car_menu_row4_row row=0 write69c998=0 write69c99c=0 target=FUN_004158a0",
            "car_menu_row4_clickpanel FUN_004158a0",
            "car_menu_row4_clickpanel_write6b7588 byte=0",
            "car_menu_row4_clickpanel_titleresource resource=0x79 result=7",
            "car_menu_row4_clickpanel_panel FUN_00405b30 width=256 height=216 draw=FUN_004159b0 action=FUN_00415b20",
            "car_menu_row4_clickpanel_okresource resource=0x12f0 result=2",
            "car_menu_row4_clickpanel_row x=17 y=40 width=215",
            "car_menu_row4_clickpanel_row x=17 y=60 width=215",
            "car_menu_row4_clickpanel_row x=17 y=80 widthpanel=1 scan=6",
            "panel_finalize FUN_00406770 arg=0",
            "panel_finalize_layout FUN_00405830 x=192 y=50 widthunits=8 heightunits=6 controlled=1",
            "car_menu_row4_digitpanel_draw FUN_004159b0 controlled=1",
            "panel_redraw index=0 state=4 controlled=1",
            "panel_redraw index=3 state=4 controlled=1",
            "panel_finalize_present FUN_0044d670 x=0 y=0 width=640 height=459",
            "car_menu_row4_clickpanel_finish FUN_00406770 arg=0",
            "car_menu_row4_clickpanel_ready digit=1",
        ],
    )
    assert any("panel_open FUN_00405b30 width=256 height=192 flags=0 left=192 top=50 mode=10 selector=9999 title=DRIVERS" in line for line in lines), lines


def test_car_menu_row4_letter_row_opens_click_panel(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 268)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=4 highlight=4", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 268)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 268)
    wait_for_trace(TRACE, "car_menu_row4_ready mode=11", process)

    # Virtual-key codes: the oracle key scan compares VkKeyScanA output, so
    # the letter row activates on VK 0x51 rather than the ASCII lowercase.
    post_key(hwnd, WM_KEYDOWN, ord("Q"))
    post_key(hwnd, WM_KEYUP, ord("Q"))
    lines = wait_for_trace(TRACE, "car_menu_row4_clickpanel_ready digit=0", process)
    assert_ordered(
        lines,
        [
            "car_menu_row4_action FUN_00469d60 active=6",
            "car_menu_row4_row row=0 write69c998=0 write69c99c=0 target=FUN_00469e30",
            "car_menu_row4_clickpanel FUN_00469e30",
            "car_menu_row4_clickpanel_titleresource resource=0x3ae1 result=8",
            "car_menu_row4_clickpanel_panel FUN_00405b30 width=256 height=216 draw=FUN_00469f20 action=FUN_0046a030",
            "car_menu_row4_clickpanel_okresource resource=0x12f0 result=2",
            "car_menu_row4_clickpanel_row x=17 y=40 widthpanel=1",
            "car_menu_row4_clickpanel_row x=17 y=60 widthpanel=1",
            "car_menu_row4_clickpanel_row x=17 y=80 widthpanel=1 scan=1",
            "car_menu_row4_clickpanel_ready digit=0",
        ],
    )
    assert any("panel_open FUN_00405b30 width=256 height=192 flags=0 left=192 top=50 mode=10 selector=9999 title=SWAP CAR" in line for line in lines), lines


def test_car_menu_row5_back_returns_to_main_interface(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 284)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=5 highlight=5", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 284)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 284)
    wait_for_trace(TRACE, "car_menu_row5_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 600, 419)
    post_mouse(hwnd, WM_LBUTTONDOWN, 600, 419)
    post_mouse(hwnd, WM_LBUTTONUP, 600, 419)
    lines = wait_for_trace_count(TRACE, "main_interface_ready mode=11", 2, process)
    assert_ordered(
        lines,
        [
            "car_menu_row5_action FUN_00460720 active=1",
            "car_menu_row5_back FUN_00453950 write645d02=0 target=FUN_0040b0a0",
            "main_interface_entry FUN_0040b0a0",
            "main_interface_ready mode=11",
        ],
    )


def test_car_externals_rowclick_enters_part_detail(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 220)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=1 highlight=1", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 220)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 220)
    wait_for_trace(TRACE, "car_externals_ready mode=11", process)

    post_key(hwnd, WM_KEYDOWN, ord("3"))
    post_key(hwnd, WM_KEYUP, ord("3"))
    lines = wait_for_trace(TRACE, "car_internals_part_detail FUN_0045a3c0 stat=11", process)
    assert_ordered(
        lines,
        [
            "car_externals_action FUN_004585a0 active=5",
            "car_externals_rowclick control=5 metadata=0",
            "car_externals_rowclick_state FUN_004655a0 word7a=0 result=1",
            "car_externals_rowclick_partdetail control=5 write69c99c=11 target=FUN_0045a3c0",
            "car_internals_part_detail FUN_0045a3c0 stat=11",
        ],
    )


def test_car_externals_part_detail_stat11_sentinel_gate(boottrace_process):
    """Stat-11 scan skips rows six through fifteen: the oracle sentinel pass
    writes 0xffffffff over the gate dwords of bucket-eleven entries whose
    staff names are dash placeholders, and the stride-6-byte gate scan
    (pinned in test_part_detail_gate_scan_stride6_indexing) skips them."""
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 220)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=1 highlight=1", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 220)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 220)
    wait_for_trace(TRACE, "car_externals_ready mode=11", process)

    post_key(hwnd, WM_KEYDOWN, ord("3"))
    post_key(hwnd, WM_KEYUP, ord("3"))
    lines = wait_for_trace(TRACE, "car_internals_part_detail_rows_complete", process)
    assert_ordered(
        lines,
        [
            "car_internals_part_detail FUN_0045a3c0 stat=11",
            "car_internals_part_detail_option_row option=0 index=3 value=0 type=10 left=182 top=88 right=248 bottom=156",
            "car_internals_part_detail_option_row option=1 index=4 value=1 type=10 left=251 top=88 right=317 bottom=156",
            "car_internals_part_detail_rows_complete count=3",
        ],
    )


def test_car_externals_navigation_cycles_part_index(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 220)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=1 highlight=1", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 220)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 220)
    wait_for_trace(TRACE, "car_externals_ready mode=11", process)

    post_key(hwnd, WM_KEYDOWN, ord(" "))
    post_key(hwnd, WM_KEYUP, ord(" "))
    lines = wait_for_trace_count(TRACE, "control_cursor509e50 resource=0x7f00 result=1", 2, process)
    assert_ordered(
        lines,
        [
            "car_externals_action FUN_004585a0 active=4",
            "car_externals_navigate FUN_00459df0 write69c998=1 result=1",
            "car_externals_navigate_redraw FUN_0044ea90 arg=0",
            "control_cursor509e50 resource=0x7f02 result=1",
            "control_refresh_tail timer_flags=4 present=full",
            "control_cursor509e50 resource=0x7f00 result=1",
        ],
    )

    post_key(hwnd, WM_KEYDOWN, ord(" "))
    post_key(hwnd, WM_KEYUP, ord(" "))
    wait_for_trace(TRACE, "car_externals_navigate FUN_00459df0 write69c998=2 result=1", process)

    post_key(hwnd, WM_KEYDOWN, ord(" "))
    post_key(hwnd, WM_KEYUP, ord(" "))
    lines = wait_for_trace_count(TRACE, "car_externals_navigate FUN_00459df0 write69c998=0 result=1", 1, process)
    assert_ordered(
        lines,
        [
            "car_externals_navigate FUN_00459df0 write69c998=2 result=1",
            "car_externals_navigate FUN_00459df0 write69c998=0 result=1",
        ],
    )


def test_car_menu_row5_case2_helper_panel(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 284)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=5 highlight=5", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 284)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 284)
    wait_for_trace(TRACE, "car_menu_row5_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 390, 419)
    post_mouse(hwnd, WM_LBUTTONDOWN, 390, 419)
    post_mouse(hwnd, WM_LBUTTONUP, 390, 419)
    lines = wait_for_trace(TRACE, "car_menu_row5_helper_ready helper=FUN_00460c70", process)
    panel_index = next(
        index for index, line in enumerate(lines)
        if "car_menu_row5_helper_panel FUN_00405b30" in line
    )
    key_index = next(
        index for index, line in enumerate(lines)
        if "car_menu_row5_helper_keycontrol input_key=99 flags=20480" in line
    )
    creation_lines = [
        line for line in lines[panel_index:key_index]
        if "panel_create FUN_00405f00" in line
    ]
    assert len(creation_lines) == 2, (
        "FUN_00460c70 passes flags one to FUN_00405c90, so the oracle creates "
        "standalone OK before the explicit resource-backed key control",
        creation_lines,
    )
    assert "key=111" in creation_lines[0], creation_lines
    assert "key=98" in creation_lines[1], creation_lines
    assert any("panel_standard_resource FUN_00405c90 resource=0x12f0 result=2" in line for line in lines), lines
    assert any("panel_standard_buttons FUN_00405c90 mode=1 first=0 second=9999" in line for line in lines), lines
    assert any("car_menu_row5_helper_titleresource resource=0x2432 result=10" in line for line in lines), lines
    assert any("panel_open FUN_00405b30 width=320 height=224 flags=0 left=160 top=50 mode=10 selector=9999 title=FACILITIES" in line for line in lines), lines
    assert any("car_menu_row5_helper_resource resource=0x2772 result=5" in line for line in lines), lines
    assert_ordered(
        lines,
        [
            "car_menu_row5_action FUN_00460720 active=2",
            "car_menu_row5_helper FUN_00460c70 filter=0",
            "car_menu_row5_helper_gate FUN_00461830 count=6",
            "car_menu_row5_helper_write69c994=-1 write69c998=0",
            "car_menu_row5_helper_panel FUN_00405b30 width=320 height=224 draw=FUN_00460e50 action=FUN_00460f80",
            "car_menu_row5_helper_keycontrol input_key=99 flags=20480",
            "car_menu_row5_helper_row row=0 id=0 x=18 y=50",
            "car_menu_row5_helper_first69c994 row=0",
            "car_menu_row5_helper_row row=1 id=1 x=18 y=68",
            "car_menu_row5_helper_row row=2 id=2 x=18 y=86",
            "car_menu_row5_helper_row row=3 id=3 x=18 y=104",
            "car_menu_row5_helper_row row=4 id=4 x=18 y=122",
            "car_menu_row5_helper_row row=5 id=5 x=18 y=140",
            "panel_finalize FUN_00406770 arg=0",
            "panel_finalize_mode byte6e8ef0=11",
            "panel_finalize_layout FUN_00405830 x=160 y=50 widthunits=10 heightunits=7 controlled=1",
            "panel_finalize_mode byte6e8ef0=10",
            "car_menu_row5_helper_draw FUN_00460e50 controlled=1",
            "panel_redraw index=0 state=4 controlled=1",
            "panel_redraw index=7 state=4 controlled=1",
            "panel_finalize_dispatch FUN_004079d0 arg=5 mode=5 callbacks=none",
            "panel_finalize_present FUN_0044d670 x=0 y=0 width=640 height=459",
            "car_menu_row5_helper_finish FUN_00406770 arg=0",
            "car_menu_row5_helper_ready helper=FUN_00460c70",
        ],
    )


def test_car_menu_row5_case3_helper_dialog_path(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 284)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=5 highlight=5", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 284)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 284)
    wait_for_trace(TRACE, "car_menu_row5_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 320, 419)
    post_mouse(hwnd, WM_LBUTTONDOWN, 320, 419)
    post_mouse(hwnd, WM_LBUTTONUP, 320, 419)
    lines = wait_for_trace(TRACE, "car_menu_row5_helper_dialog FUN_0044d760 resource=7955 controlled=1", process)
    assert_ordered(
        lines,
        [
            "car_menu_row5_action FUN_00460720 active=3",
            "car_menu_row5_helper FUN_00461290 filter=2",
            "car_menu_row5_helper_gate FUN_004617c0 count=0",
            "car_menu_row5_helper_dialog FUN_0044d760 resource=7955 controlled=1",
        ],
    )


def test_car_menu_row3_navigation_cycles_stat_index(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 252)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=3 highlight=3", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 252)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 252)
    wait_for_trace(TRACE, "car_menu_row3_ready mode=11", process)

    # Navigation is control 5 in oracle creation order, dispatched through
    # jump-table entry six at 0x46b301. An earlier revision of this test
    # encoded the wrong control because the shell dispatched navigation on
    # control 4. Keyboard activation of the keyed controls is a documented
    # unresolved seam (the oracle derives accelerator keys from label text
    # in FUN_00450380 and the creation-time labels are empty), so this test
    # activates control 5 through its mouse rectangle at x 570-602
    # y 259-285 - executable-verified as the control the click resolves.
    # Space activates the focused control through the focus shortcut, which
    # is control 4 - the load-picker entry.
    post_key(hwnd, WM_KEYDOWN, ord(" "))
    post_key(hwnd, WM_KEYUP, ord(" "))
    lines = wait_for_trace(TRACE, "car_menu_row3_loadpicker", process)
    assert_ordered(
        lines,
        [
            "car_menu_row3_action FUN_0046b130 active=4",
            "car_menu_row3_loadpicker target=FUN_004ac150 arg=0x200 controlled=1",
        ],
    )

    cursor_restores = sum("control_cursor509e50 resource=0x7f00 result=1" in line for line in trace_lines(TRACE))
    post_mouse(hwnd, WM_MOUSEMOVE, 575, 265)
    post_mouse(hwnd, WM_LBUTTONDOWN, 575, 265)
    post_mouse(hwnd, WM_LBUTTONUP, 575, 265)
    lines = wait_for_trace_count(TRACE, "control_cursor509e50 resource=0x7f00 result=1", cursor_restores + 1, process)
    assert_ordered(
        lines,
        [
            "car_menu_row3_action FUN_0046b130 active=5",
            "car_menu_row3_navigate FUN_00459df0 write69c998=1 result=1",
            "car_menu_row3_navigate_refresh FUN_0046aad0 controlled=1",
            "car_menu_row3_navigate_redraw FUN_0044ea90 arg=0",
            "control_cursor509e50 resource=0x7f02 result=1",
            "control_refresh_tail timer_flags=4 present=full",
            "control_cursor509e50 resource=0x7f00 result=1",
        ],
    )

    post_mouse(hwnd, WM_MOUSEMOVE, 575, 265)
    post_mouse(hwnd, WM_LBUTTONDOWN, 575, 265)
    post_mouse(hwnd, WM_LBUTTONUP, 575, 265)
    wait_for_trace(TRACE, "car_menu_row3_navigate FUN_00459df0 write69c998=2 result=1", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 575, 265)
    post_mouse(hwnd, WM_LBUTTONDOWN, 575, 265)
    post_mouse(hwnd, WM_LBUTTONUP, 575, 265)
    wait_for_trace(TRACE, "car_menu_row3_navigate FUN_00459df0 write69c998=0 result=1", process)


def test_car_menu_row3_statrow_value_entry(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 252)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=3 highlight=3", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 252)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 252)
    wait_for_trace(TRACE, "car_menu_row3_ready mode=11", process)

    # Metadata four is direct value entry on the column-one stat row at
    # [19,140]-[53,160]: the oracle atoi-parses the row text, clamps to
    # [4,7], and when different from the current stat charges the flat
    # cost 25 regardless of direction before writing +0x2a and recomputing
    # the curve. Editing the row to 5 and committing should mutate the
    # genuine stat 7 to 5 with the team budget dropping 102 to 77.
    post_mouse(hwnd, WM_MOUSEMOVE, 36, 150)
    post_mouse(hwnd, WM_LBUTTONDOWN, 36, 150)
    post_mouse(hwnd, WM_LBUTTONUP, 36, 150)
    wait_for_trace(TRACE, "type3_edit_start", process)
    post_key(hwnd, WM_KEYDOWN, ord("5"))
    post_key(hwnd, WM_KEYUP, ord("5"))
    post_key(hwnd, WM_KEYDOWN, 0x0D)
    post_key(hwnd, WM_KEYUP, 0x0D)
    lines = wait_for_trace(TRACE, "car_menu_row3_spinner_curve target=FUN_00455c60", process, timeout=5)
    assert_ordered(
        lines,
        [
            "type3_edit_finish index=11 restore_mode=11 commit=1",
            "car_menu_row3_action FUN_0046b130 active=11",
            "car_menu_row3_valueentry meta=4 parsed=5 clamped=5 cost=25 budget=2648 stat=7",
            "car_menu_row3_spinner_curve target=FUN_00455c60",
        ],
    )


def test_car_menu_row3_statrow_value_entry_column2(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 252)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=3 highlight=3", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 252)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 252)
    wait_for_trace(TRACE, "car_menu_row3_ready mode=11", process)

    # Metadata 13 is direct value entry on the column-two stat row at
    # [148,220]-[188,238] with genuinely different arithmetic from column
    # one: the cost 1 is charged UPFRONT before parsing, then the text is
    # atoi-parsed, clamped to [0,90] and written unconditionally with no
    # equality skip and no curve recompute. Editing the row to 30 mutates
    # the genuine stat +0x16 from 55 with the budget dropping 102 to 101.
    post_mouse(hwnd, WM_MOUSEMOVE, 168, 229)
    post_mouse(hwnd, WM_LBUTTONDOWN, 168, 229)
    post_mouse(hwnd, WM_LBUTTONUP, 168, 229)
    wait_for_trace(TRACE, "type3_edit_start", process)
    post_key(hwnd, WM_KEYDOWN, ord("3"))
    post_key(hwnd, WM_KEYUP, ord("3"))
    post_key(hwnd, WM_KEYDOWN, ord("0"))
    post_key(hwnd, WM_KEYUP, ord("0"))
    post_key(hwnd, WM_KEYDOWN, 0x0D)
    post_key(hwnd, WM_KEYUP, 0x0D)
    lines = wait_for_trace(TRACE, "car_menu_row3_valueentry meta=13", process, timeout=5)
    assert_ordered(
        lines,
        [
            "type3_edit_finish index=15 restore_mode=11 commit=1",
            "car_menu_row3_action FUN_0046b130 active=15",
            "car_menu_row3_valueentry meta=13 parsed=30 clamped=30 cost=1 budget=2648 upfront=1",
        ],
    )


def test_car_menu_row3_statrow_value_entry_column4(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 252)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=3 highlight=3", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 252)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 252)
    wait_for_trace(TRACE, "car_menu_row3_ready mode=11", process)

    # Metadata 42 is direct value entry on the column-four stat row at
    # [184,327]-[231,347] with genuinely different arithmetic: no clamp,
    # an equality skip, and the cost is abs(parsed - current) times five.
    # The genuine first-init stat +0x76 is zero, so editing the row to 10
    # costs 50 and writes the unclamped value with budget 102 dropping
    # to 52.
    post_mouse(hwnd, WM_MOUSEMOVE, 207, 337)
    post_mouse(hwnd, WM_LBUTTONDOWN, 207, 337)
    post_mouse(hwnd, WM_LBUTTONUP, 207, 337)
    wait_for_trace(TRACE, "type3_edit_start", process)
    post_key(hwnd, WM_KEYDOWN, ord("1"))
    post_key(hwnd, WM_KEYUP, ord("1"))
    post_key(hwnd, WM_KEYDOWN, ord("0"))
    post_key(hwnd, WM_KEYUP, ord("0"))
    post_key(hwnd, WM_KEYDOWN, 0x0D)
    post_key(hwnd, WM_KEYUP, 0x0D)
    lines = wait_for_trace(TRACE, "car_menu_row3_valueentry meta=42", process, timeout=5)
    assert_ordered(
        lines,
        [
            "type3_edit_finish index=32 restore_mode=11 commit=1",
            "car_menu_row3_action FUN_0046b130 active=32",
            "car_menu_row3_valueentry meta=42 parsed=10 cost=50 budget=2648 stat=0",
        ],
    )


def test_car_menu_row3_curve_click_selects_index(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 252)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=3 highlight=3", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 252)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 252)
    wait_for_trace(TRACE, "car_menu_row3_ready mode=11", process)

    # Metadata three is the column-one curve display at [105,102]-[206,162].
    # Mouse-down on the type-nine control enters drag state five with input
    # flag bit one set, firing the action: FUN_00455f10 scans the curve
    # table at +0x1c for the entry nearest to mouse_x - 0x66 and writes the
    # index into dword 0x69c99c. The genuine first-init stat is 7, so the
    # curve step is 16 with values 16/32/48/64/80/96; clicking at x=150
    # gives offset 48 exactly matching curve index 2. The cost check
    # verifies affordability of 1 through the check-only FUN_004c1760 -
    # there is no deduction for curve selection.
    post_mouse(hwnd, WM_MOUSEMOVE, 150, 130)
    post_mouse(hwnd, WM_LBUTTONDOWN, 150, 130)
    lines = wait_for_trace(TRACE, "car_menu_row3_curveselect", process, timeout=5)
    assert_ordered(
        lines,
        [
            "car_menu_row3_action FUN_0046b130 active=12",
            "car_menu_row3_curveselect meta=3 offset=48 index=2 budget=2648",
        ],
    )


def test_car_menu_row3_gauge_click_writes_angle(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 252)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=3 highlight=3", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 252)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 252)
    wait_for_trace(TRACE, "car_menu_row3_ready mode=11", process)

    # Metadata 24 (0x18) is the column-three rotary gauge at [377,185]-
    # [437,245]: the angle of the mouse relative to the gauge center
    # (376, 239) feeds atan2(dy, dx) scaled by -59.0, clamped to [0, 90]
    # and truncated through _ftol before writing +0x18, with cost 1
    # deducted when affordable. Clicking at (415, 200) gives dx=39,
    # dy=-39, atan2 = -pi/4, scaled to 46.32... truncating to 46.
    post_mouse(hwnd, WM_MOUSEMOVE, 415, 200)
    post_mouse(hwnd, WM_LBUTTONDOWN, 415, 200)
    lines = wait_for_trace(TRACE, "car_menu_row3_gauge meta=24", process, timeout=5)
    assert_ordered(
        lines,
        [
            "car_menu_row3_action FUN_0046b130 active=20",
            "car_menu_row3_gauge meta=24 written=46 cost=1 budget=2648",
        ],
    )

    # The column-two gauge (metadata 14) uses gauge center x 195 writing
    # +0x16: clicking at (234, 200) inside [197,185]-[262,250] gives the
    # same dx=39 dy=-39 angle, truncating to 46 with another cost 1.
    post_mouse(hwnd, WM_MOUSEMOVE, 234, 200)
    post_mouse(hwnd, WM_LBUTTONUP, 234, 200)
    post_mouse(hwnd, WM_MOUSEMOVE, 234, 200)
    post_mouse(hwnd, WM_LBUTTONDOWN, 234, 200)
    lines = wait_for_trace(TRACE, "car_menu_row3_gauge meta=14", process, timeout=5)
    assert_ordered(
        lines,
        [
            "car_menu_row3_action FUN_0046b130 active=16",
            "car_menu_row3_gauge meta=14 written=46 cost=1 budget=2647",
        ],
    )


def test_car_menu_row3_hstrip_position_conversion(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 252)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=3 highlight=3", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 252)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 252)
    lines = wait_for_trace(TRACE, "car_menu_row3_ready mode=11", process)
    # The horizontal strip position initialises from the component word at
    # +0x2c through (stat * 127 * 4) floor-divided by 128 plus 0x18: the
    # genuine first-init signed stat -5 produces position 4.
    assert_ordered(lines, ["car_menu_row3_hstripinit write68118c=4 stat2c=-5"])

    # Metadata 35 is the wide horizontal rowhelper strip at
    # [32,357]-[541,378]: clicking its unobstructed segment at (210, 365)
    # sets the position from mouse_x - 8 = 202, converting back through
    # (202 - 24) * 128 / 508 = 44 with the [0,128] clamp.
    post_mouse(hwnd, WM_MOUSEMOVE, 210, 365)
    post_mouse(hwnd, WM_LBUTTONDOWN, 210, 365)
    lines = wait_for_trace(TRACE, "car_menu_row3_hstrip meta=35", process, timeout=5)
    assert_ordered(
        lines,
        [
            "car_menu_row3_hstrip meta=35 position=202 stat2c=44",
        ],
    )

    # Dragging while the button is held re-fires the action on every move
    # over the type-9 strip with input-flag bit value 1 cleared - the
    # position tracks the drag: mouse_x 300 gives position 292 and
    # (292 - 24) * 128 / 508 = 67.
    post_mouse(hwnd, WM_MOUSEMOVE, 300, 365)
    lines = wait_for_trace(TRACE, "car_menu_row3_hstrip meta=35 position=292", process, timeout=5)
    assert_ordered(
        lines,
        [
            "car_menu_row3_hstrip meta=35 position=292 stat2c=67",
        ],
    )
    post_mouse(hwnd, WM_LBUTTONUP, 300, 365)


def test_car_menu_row3_wrapangle_gauge(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 252)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=3 highlight=3", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 252)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 252)
    wait_for_trace(TRACE, "car_menu_row3_ready mode=11", process)

    # Metadata 32 is the rowhelper rotary gauge at x=449 y=262 width=90
    # height=90: clicking (530, 280) computes atan2(-21, 37) scaled by the
    # -57.0 constant at 0x7140a0, truncated through _ftol to exactly 29.
    # The bit-one bracket is active on the type-9 mouse-down, so cost 1 is
    # deducted from the genuine first-init budget 102.
    post_mouse(hwnd, WM_MOUSEMOVE, 530, 280)
    post_mouse(hwnd, WM_LBUTTONDOWN, 530, 280)
    lines = wait_for_trace(TRACE, "car_menu_row3_wrapangle meta=32", process, timeout=5)
    assert_ordered(
        lines,
        [
            "car_menu_row3_wrapgauge meta=32 cost=1 budget=2648 deduct=1",
            "car_menu_row3_wrapangle meta=32 written=29 old=90",
        ],
    )


def test_car_menu_row3_slider_arrows_clamp_position(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 252)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=3 highlight=3", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 252)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 252)
    lines = wait_for_trace(TRACE, "car_menu_row3_ready mode=11", process)
    assert_ordered(lines, ["car_menu_row3_sliderinit write680f60=-44 stat72=382"])

    # Metadata 50 is the up slider arrow at (47,327): type-zero controls
    # fire on mouse-up. The genuine init position is -44 (stat 382
    # inverted), far below the clamp floor, so the decrement snaps the
    # shared-tail clamp to the floor 0xce = 206.
    post_mouse(hwnd, WM_MOUSEMOVE, 47, 330)
    post_mouse(hwnd, WM_LBUTTONDOWN, 47, 330)
    post_mouse(hwnd, WM_LBUTTONUP, 47, 330)
    lines = wait_for_trace(TRACE, "car_menu_row3_slider meta=50", process, timeout=5)
    assert_ordered(
        lines,
        [
            "car_menu_row3_slider meta=50 position=206 stat72=132",
        ],
    )

    # Metadata 52 is the vertical strip at [6,180]-[26,344]: clicking at
    # (15, 250) sets the position directly from mouse_y - 6 = 244, inside
    # the clamp range, and the tail writes the inverse stat 338 - 244 = 94
    # back into +0x72.
    post_mouse(hwnd, WM_MOUSEMOVE, 15, 250)
    post_mouse(hwnd, WM_LBUTTONDOWN, 15, 250)
    lines = wait_for_trace(TRACE, "car_menu_row3_strip meta=52 position", process, timeout=5)
    assert_ordered(
        lines,
        [
            "car_menu_row3_strip meta=52 position=244 stat72=94",
        ],
    )


def test_car_menu_row3_spinner_down_mutates_stat(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 252)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=3 highlight=3", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 252)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 252)
    wait_for_trace(TRACE, "car_menu_row3_ready mode=11", process)

    # The column-one down arrow is control index 10 with metadata id 2;
    # VK_DOWN (0x28) matches its 0x4028 key. First-init stat +0x2a is 7,
    # above the floor of 4, so the cost check runs against team record
    # +0x606 and the mutation decrements the genuine component word.
    post_key(hwnd, WM_KEYDOWN, 0x28)
    post_key(hwnd, WM_KEYUP, 0x28)
    lines = wait_for_trace(TRACE, "car_menu_row3_spinner meta=2 stat=7 mutate=6", process)
    assert_ordered(
        lines,
        [
            "car_menu_row3_action FUN_0046b130 active=10",
            "car_menu_row3_spinner meta=2 stat=7 mutate=6",
        ],
    )

    # A second press reads the mutated state: stat 6 decrements to 5 with the
    # budget reduced by the first deduction (102 - 25 = 77).
    post_key(hwnd, WM_KEYDOWN, 0x28)
    post_key(hwnd, WM_KEYUP, 0x28)
    lines = wait_for_trace(TRACE, "car_menu_row3_spinner meta=2 stat=6 mutate=5 cost=25 budget=2623", process)
    assert_ordered(
        lines,
        [
            "car_menu_row3_spinner meta=2 stat=7 mutate=6",
            "car_menu_row3_spinner meta=2 stat=6 mutate=5 cost=25 budget=2623",
        ],
    )

    # The up arrow (control 9, metadata 1, key 0x4026 matching VK_UP)
    # increments back while below the cap of 7.
    post_key(hwnd, WM_KEYDOWN, 0x26)
    post_key(hwnd, WM_KEYUP, 0x26)
    lines = wait_for_trace(TRACE, "car_menu_row3_spinner meta=1 stat=5 mutate=6 cost=25 budget=2598", process)
    assert_ordered(
        lines,
        [
            "car_menu_row3_spinner meta=2 stat=6 mutate=5 cost=25 budget=2623",
            "car_menu_row3_spinner meta=1 stat=5 mutate=6 cost=25 budget=2598",
        ],
    )

    # A mouse click on the column-two down arrow (control 12, metadata 0xc,
    # rectangle 148-162 x 199-213) fires the action immediately through the
    # timer-10/11 hover pipeline on button-down: stat +0x16 starts at the
    # genuine 55 and decrements at cost 1 against the remaining budget of 27.
    post_mouse(hwnd, WM_MOUSEMOVE, 155, 206)
    post_mouse(hwnd, WM_LBUTTONDOWN, 155, 206)
    lines = wait_for_trace(TRACE, "car_menu_row3_spinner meta=12 stat=55 mutate=54 cost=1 budget=2573", process)
    assert_ordered(
        lines,
        [
            "car_menu_row3_spinner meta=1 stat=5 mutate=6 cost=25 budget=2598",
            "car_menu_row3_spinner meta=12 stat=55 mutate=54 cost=1 budget=2573",
        ],
    )
    post_mouse(hwnd, WM_LBUTTONUP, 155, 206)


def test_car_menu_row4_entry_population(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 268)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=4 highlight=4", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 268)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 268)
    lines = wait_for_trace(TRACE, "car_menu_row4_ready mode=11", process)
    assert_ordered(
        lines,
        [
            "career_init_icon_table count=10 active=1 first=0 last=41",
            "car_menu_case case=4 target=FUN_004695a0",
            "car_menu_row4_prelude FUN_004695a0",
            "car_menu_row4_file file=general.edy dest=6e8ed0 offset=0 size=5280 result=1",
            "car_menu_row4_file file=chasbutt.edy dest=6e8ed0 offset=5280 size=10560 result=1",
            "car_menu_row4_file file=colflags.edy dest=6f7344 offset=15000 size=7040 result=1",
            "car_menu_row4_init FUN_0044e0e0 draw=FUN_00469930 action=FUN_00469d60 fallback=FUN_0040bd00",
            "car_menu_row4_create index=1 key=16397 x=570 y=409 image=1",
            "car_menu_row4_create index=2 key=16397 x=570 y=359 image=5",
            "car_menu_row4_rowresource resource=0x1bfb result=6",
            "car_menu_row4_row key=49 x=6 y=419",
            "car_menu_row4_row key=50 x=200 y=419",
            "car_menu_row4_row key=51 x=420 y=419",
            "car_menu_row4_rowresource resource=0x3ae0 result=3",
            "car_menu_row4_row key=113 x=6 y=386",
            "car_menu_row4_row key=119 x=200 y=386",
            "car_menu_row4_row key=101 x=420 y=386",
            "car_menu_row4_block file=redbloks.edy row=0 index=3 size=1089 result=1",
            "car_menu_row4_driver row=0 FUN_004417d0 result=23 driver=22",
            "car_menu_row4_driver_helmet row=0 driver=22 FUN_00414580 result=22",
            "car_menu_row4_driver_image file=helm1.edy row=0 driver=22 helmet=22 size=4096 result=1",
            "car_menu_row4_block file=redbloks.edy row=1 index=4 size=1089 result=1",
            "car_menu_row4_driver row=1 FUN_004417d0 result=24 driver=23",
            "car_menu_row4_driver_helmet row=1 driver=23 FUN_00414580 result=23",
            "car_menu_row4_driver_image file=helm1.edy row=1 driver=23 helmet=23 size=4096 result=1",
            "car_menu_row4_block file=redbloks.edy row=2 index=30 size=1089 result=1",
            "car_menu_row4_driver row=2 FUN_004417d0 result=6 driver=5",
            "car_menu_row4_driver_helmet row=2 driver=5 FUN_00414580 result=28",
            "car_menu_row4_driver_image file=helm1.edy row=2 driver=5 helmet=28 size=4096 result=1",
            "car_menu_row4_block file=redbloks.edy row=final index=28 size=1089 result=1",
            "car_menu_row4_finish FUN_004508f0 y=21 flags=0",
            "control_setup4508f0_icon slot=0 id=201 x=0 y=21 state=0 mode=1 flags=4",
            "control_setup4508f0_icon slot=9 id=242 x=180 y=21 state=82 mode=83 flags=4",
            "control_setup4508f0_complete icons=10 hit=9999",
            "car_menu_row4_activate FUN_0044ea90 arg=0",
            "control_cursor509e50 resource=0x7f02 result=1",
            "control_refresh_tail timer_flags=4 present=full",
            "control_cursor509e50 resource=0x7f00 result=1",
            "car_menu_row4_ready mode=11",
        ],
    )


def test_car_externals_nonzero_difficulty_marks_control(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel_for_menu_row(process, hwnd, 120)
    post_mouse(hwnd, WM_MOUSEMOVE, 100, 215)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 215)
    wait_for_trace(TRACE, "difficulty_selection previous=0 selected=3", process)
    press_difficulty_enter(process, hwnd)
    wait_for_trace(TRACE, "quick_start_ready mode=11 active=9999", process)

    post_key(hwnd, WM_KEYDOWN, ord("S"))
    post_key(hwnd, WM_KEYUP, ord("S"))
    wait_for_trace(TRACE, "quick_team_selection_ready mode=10 active=9999 selected=0", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 100, 90)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 90)
    wait_for_trace(TRACE, "quick_team_selection_select previous=0 selected=1", process)
    post_key(hwnd, WM_KEYDOWN, 0x0D)
    post_key(hwnd, WM_KEYUP, 0x0D)
    wait_for_trace_count(TRACE, "quick_start_ready mode=11 active=9999", 2, process)

    post_mouse(hwnd, WM_MOUSEMOVE, 600, 430)
    post_mouse(hwnd, WM_LBUTTONDOWN, 600, 430)
    post_mouse(hwnd, WM_LBUTTONUP, 600, 430)
    wait_for_trace(TRACE, "main_interface_ready mode=11 active=9999 controls=23", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 220)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=1 highlight=1", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 220)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 220)
    lines = wait_for_trace(TRACE, "car_externals_ready mode=11", process)
    assert_ordered(
        lines,
        [
            "quick_team_selection_accept previous=0 selected=1 difficulty=3",
            "car_externals_conditional FUN_0044fe20 teambyte=3 mode=0 call=index1,redraw0",
            "control_mark44fe20 index=1 redraw=0 flags=3",
        ],
    )


def test_car_externals_entry_prelude(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 220)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=1 highlight=1", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 220)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 220)
    lines = wait_for_trace(TRACE, "car_externals_ready mode=11", process)
    assert_ordered(
        lines,
        [
            "car_menu_case case=1 target=FUN_00457140",
            "car_externals_prelude FUN_00457140",
            "car_externals_table FUN_00453a20 controlled=1",
            "car_externals_entry FUN_004572b0 word645d02=0",
            "car_externals_init FUN_0044e0e0 draw=FUN_00457870 action=FUN_004585a0 fallback=FUN_0040bd00",
            "car_externals_create index=1 key=108 x=570 y=359 image=-11",
            "car_externals_plansresource resource=0x19e7 result=5",
            "car_externals_create index=2 key=112 x=480 y=425 image=0",
            "car_externals_control_flag FUN_00450010 index=2",
            "car_externals_create index=3 key=16397 x=570 y=409 image=-9",
            "car_externals_create index=4 key=32 x=146 y=425 image=0 flags=2",
            "car_externals_create index=5 key=51 x=182 y=65 image=1",
            "car_externals_create index=6 key=50 x=262 y=65 image=3",
            "car_externals_create index=7 key=49 x=182 y=245 image=5",
            "car_externals_create index=8 key=52 x=422 y=65 image=7",
            "car_externals_create index=9 key=53 x=342 y=65 image=9",
            "car_externals_create index=10 key=54 x=0 y=0 image=11",
            "car_externals_control_flag FUN_00450010 index=10",
            "car_externals_create index=11 key=55 x=182 y=155 image=13",
            "car_externals_create index=12 key=56 x=182 y=335 image=15",
            "car_externals_create index=13 key=97 x=570 y=209 image=-7",
            "car_externals_control_flag FUN_00450010 index=13",
            "car_externals_create index=14 key=119 x=570 y=309 image=21",
            "car_externals_create index=15 key=0 x=67 y=58 image=87 flags=32768",
            "car_externals_create index=16 key=110 x=570 y=259 image=-13",
            "car_externals_conditional FUN_0044fe20 teambyte=0 mode=0 skipped=1",
            "car_externals_finish FUN_004508f0 y=21 flags=0",
            "control_setup4508f0_icon slot=0 id=201 x=0 y=21 state=0 mode=1 flags=4",
            "control_setup4508f0_icon slot=9 id=242 x=180 y=21 state=82 mode=83 flags=4",
            "control_setup4508f0_complete icons=10 hit=9999",
            "car_externals_activate FUN_0044ea90 arg=0",
            "control_cursor509e50 resource=0x7f02 result=1",
            "control_refresh_tail timer_flags=4 present=full",
            "control_cursor509e50 resource=0x7f00 result=1",
            "notification_finalize FUN_004e06a0 arg=23",
            "notification_finalize_gate wordbit3=0 skipped=1",
            "car_externals_finalize FUN_004e06a0 arg=23",
            "car_externals_ready mode=11",
        ],
    )


def test_car_internals_part_detail_cancel_keyboard_accelerator(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 204)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=0 highlight=0", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 204)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 204)
    wait_for_trace(TRACE, "car_internals_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 345)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 345)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 345)
    wait_for_trace(TRACE, "car_internals_part_detail_ready mode=10", process)

    post_key(hwnd, WM_KEYDOWN, ord("C"))
    post_key(hwnd, WM_KEYUP, ord("C"))
    lines = wait_for_trace(TRACE, "car_internals_part_detail_close FUN_00406e20 arg=0 mode=11", process)
    assert_ordered(
        lines,
        [
            "panel_input kind=keydown key=67",
            "car_internals_part_detail_action FUN_0045ad50 selector=1 cancel_button=1",
            "car_internals_part_detail_close FUN_00406e20 arg=0 mode=11",
        ],
    )


def test_car_internals_part_detail_cancel_closes(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 204)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=0 highlight=0", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 204)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 204)
    wait_for_trace(TRACE, "car_internals_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 345)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 345)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 345)
    wait_for_trace(TRACE, "car_internals_part_detail_ready mode=10", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 350, 397)
    post_mouse(hwnd, WM_LBUTTONDOWN, 350, 397)
    post_mouse(hwnd, WM_LBUTTONUP, 350, 397)
    lines = wait_for_trace(TRACE, "car_internals_part_detail_close FUN_00406e20 arg=0 mode=11", process)
    assert_ordered(
        lines,
        [
            "car_internals_part_detail_action FUN_0045ad50 selector=1 cancel_button=1",
            "car_internals_part_detail_close FUN_00406e20 arg=0 mode=11",
        ],
    )


def test_car_internals_part_detail_third_button_closes_with_stat_helper(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 204)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=0 highlight=0", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 204)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 204)
    wait_for_trace(TRACE, "car_internals_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 345)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 345)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 345)
    wait_for_trace(TRACE, "car_internals_part_detail_ready mode=10", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 280, 397)
    post_mouse(hwnd, WM_LBUTTONDOWN, 280, 397)
    post_mouse(hwnd, WM_LBUTTONUP, 280, 397)
    lines = wait_for_trace(TRACE, "car_internals_part_detail_stat_helper FUN_00456290 stat=0 controlled=1", process)
    assert_ordered(
        lines,
        [
            "car_internals_part_detail_action FUN_0045ad50 selector=2 third_button=1",
            "car_internals_part_detail_close FUN_00406e20 arg=4 mode=11",
            "car_internals_part_detail_stat_helper FUN_00456290 stat=0 controlled=1",
        ],
    )


def test_car_internals_part_row_cross_team_warning(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 204)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=0 highlight=0", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 204)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 204)
    wait_for_trace(TRACE, "car_internals_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 600, 370)
    post_mouse(hwnd, WM_LBUTTONDOWN, 600, 370)
    post_mouse(hwnd, WM_LBUTTONUP, 600, 370)
    wait_for_trace(TRACE, "car_internals_teamswitch_ready mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 200, 125)
    post_mouse(hwnd, WM_LBUTTONDOWN, 200, 125)
    post_mouse(hwnd, WM_LBUTTONUP, 200, 125)
    wait_for_trace(TRACE, "car_internals_teamswitch_highlight row=1 copy69c994=1", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 430, 400)
    post_mouse(hwnd, WM_LBUTTONDOWN, 430, 400)
    post_mouse(hwnd, WM_LBUTTONUP, 430, 400)
    wait_for_trace(TRACE, "car_internals_teamswitch_close FUN_00406e20 mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 345)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 345)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 345)
    lines = wait_for_trace(TRACE, "car_internals_partgate write717610=9999", process)
    assert_ordered(
        lines,
        [
            "car_internals_action FUN_00455820 active=5",
            "car_internals_partgate player=0 viewed=1 warning=1",
            "car_internals_partgate_loadstring resource=6663",
            "car_internals_partgate_loadstring resource=6662",
            "car_internals_partgate_dialog FUN_0044d760 controlled=1",
            "car_internals_partgate write717610=9999",
        ],
    )
    assert not any("car_internals_part_detail" in line for line in lines[-12:])


def test_car_internals_part_detail_entry(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 204)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=0 highlight=0", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 204)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 204)
    wait_for_trace(TRACE, "car_internals_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 345)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 345)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 345)
    lines = wait_for_trace(TRACE, "car_internals_part_detail_ready mode=10", process)
    assert_ordered(
        lines,
        [
            "car_internals_part_select write69c99c=0",
            "car_internals_part_detail FUN_0045a3c0 stat=0",
            "car_internals_part_detail_titletable stat=0 title=Electrical System",
            "car_internals_part_detail_panel FUN_00405b30 width=320 height=384 left=160 top=50",
            "car_internals_part_detail_adjust6be744 top=42",
            "car_internals_part_detail_buttonresource resource=0x12f0 result=2",
            "car_internals_part_detail_button key=111 flags=256 left=400 top=384 right=464 bottom=410",
            "car_internals_part_detail_buttonresource resource=0x12f1 result=6",
            "car_internals_part_detail_button key=99 flags=4096 left=326 top=384 right=390 bottom=410",
            "car_internals_part_detail_buttonresource resource=0x1ef3 result=4",
            "car_internals_part_detail_button key=108 flags=8192 left=252 top=384 right=316 bottom=410",
            "car_internals_part_detail_rows_complete count=3",
            "panel_finalize FUN_00406770 arg=0",
            "panel_finalize_layout FUN_00405830 x=160 y=42 widthunits=10 heightunits=12 controlled=1",
            "car_internals_part_detail_draw FUN_0045a680 controlled=1",
            "panel_redraw index=0 state=4 controlled=1",
            "panel_redraw index=5 state=4 controlled=1",
            "panel_finalize_present FUN_0044d670 x=0 y=0 width=640 height=459",
            "car_internals_part_detail_finish FUN_00406770 arg=0",
            "car_internals_part_detail_ready mode=10",
        ],
    )
    assert any("panel_open FUN_00405b30 width=320 height=384 flags=0 left=160 top=50 mode=10 selector=9999 title=ELECTRICAL SYSTEM" in line for line in lines), lines


def test_car_internals_part_row_dispatch(boottrace_process):
    process, hwnd = boottrace_process
    reach_main_interface_after_quick_start(process, hwnd)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 160)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 160)
    wait_for_trace(TRACE, "main_interface_dropdown_ready menu=0 items=7 width=102 height=112 x=490 y=196 mode=10", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 500, 204)
    wait_for_trace(TRACE, "main_interface_dropdown_hover state=1 hit=0 highlight=0", process)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 204)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 204)
    wait_for_trace(TRACE, "car_internals_ready mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 500, 345)
    post_mouse(hwnd, WM_LBUTTONDOWN, 500, 345)
    post_mouse(hwnd, WM_LBUTTONUP, 500, 345)
    lines = wait_for_trace(TRACE, "car_internals_part_detail FUN_0045a3c0 stat=0", process)
    assert_ordered(
        lines,
        [
            "car_internals_action FUN_00455820 active=5",
            "car_internals_part_select write69c99c=0",
            "car_internals_part_detail FUN_0045a3c0 stat=0",
        ],
    )

    post_mouse(hwnd, WM_MOUSEMOVE, 350, 397)
    post_mouse(hwnd, WM_LBUTTONDOWN, 350, 397)
    post_mouse(hwnd, WM_LBUTTONUP, 350, 397)
    wait_for_trace(TRACE, "car_internals_part_detail_close FUN_00406e20 arg=0 mode=11", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 550, 100)
    post_mouse(hwnd, WM_LBUTTONDOWN, 550, 100)
    post_mouse(hwnd, WM_LBUTTONUP, 550, 100)
    lines = wait_for_trace(TRACE, "car_internals_part_detail FUN_0045a3c0 stat=10", process)
    assert_ordered(
        lines,
        [
            "car_internals_action FUN_00455820 active=13",
            "car_internals_part_select write69c99c=10",
        ],
    )


def reference_intro_frame0_palette():
    """Independent reference decode of the supplied intro animation frame-0
    type-11 palette chunk into the rearranged Windows-order 1024-byte table."""
    data = (ROOT / "GPM2" / "FLIS" / "intro.fli").read_bytes()
    frame = data[128:]
    chunk = frame[16:]
    assert int.from_bytes(chunk[4:6], "little") == 11
    at = chunk[6:]
    packets = int.from_bytes(at[0:2], "little")
    pos = 2
    index = 0
    table = bytearray(256 * 4)
    for _ in range(packets):
        index += at[pos]
        count = at[pos + 1] or 256
        pos += 2
        for _ in range(count):
            r, g, b = at[pos] << 2, at[pos + 1] << 2, at[pos + 2] << 2
            pos += 3
            if index < 256:
                table[index * 4:index * 4 + 4] = bytes((b, g, r, 0))
            index += 1
    total = sum(table)
    possum = sum(b * (i & 0xFFFF) for i, b in enumerate(table)) & 0xFFFFFFFF
    return total, possum


def test_intro_fli_frame_decoder(boottrace_process):
    process, hwnd = boottrace_process
    click_and_wait(hwnd, TRACE, process, "stage intro_fli")
    pal_sum, pal_possum = reference_intro_frame0_palette()
    lines = wait_for_trace(TRACE, "fli_frame index=0 chunks=2 nonzero=0 sum=0 possum=0", process)
    assert_ordered(
        lines,
        [
            "fli_frame index=0 offset=128 size=2200 magic=f1fa chunks=2",
            "fli_chunk frame=0 type=11 size=778",
            "fli_palette type=11 shift=2 packets=1",
            "fli_palette_applied entries=256 sum=%d possum=%d" % (pal_sum, pal_possum),
            "fli_chunk frame=0 type=15 size=1406",
            "fli_frame index=0 chunks=2 nonzero=0 sum=0 possum=0",
        ],
    )
    lines = wait_for_trace(TRACE, "fli_frame index=6 chunks=1 nonzero=388 sum=16149 possum=54958679", process)
    assert_ordered(
        lines,
        [
            "fli_frame index=1 offset=2328 size=16 magic=f1fa chunks=0",
            "fli_frame index=6 chunks=1 nonzero=388 sum=16149 possum=54958679",
        ],
    )
    lines = wait_for_trace(TRACE, "fli_frame index=10 chunks=1 nonzero=3598 sum=152609 possum=3876972696", process)
    assert any("fli_chunk frame=10 type=12 size=5110" in line for line in lines)


def build_synthetic_ss2_fli():
    """One-frame FLI whose single chunk is a type-7 SS2 stream exercising a
    literal run, a replicate run and a line-skip word."""
    stream = bytes([
        0x02, 0x00,              # lines = 2
        0x02, 0x00,              # line A packets = 2
        0x03, 0x02, 20, 21, 22, 23,  # skip 3, literal count +2 (4 pixels)
        0x01, 0xFF, 0x2B, 0x2A,  # skip 1, count -1 replicate word 0x2A2B
        0xFF, 0xFF,              # line B: skip-one-line word (-1 with bit 0x4000)
        0x01, 0x00,              # packets = 1
        0x00, 0x01, 30, 31,      # skip 0, literal count +1 (2 pixels)
    ])
    chunk = len(stream + bytes(6)).to_bytes(4, "little") + (7).to_bytes(2, "little") + stream
    frame_size = 16 + len(chunk)
    frame = frame_size.to_bytes(4, "little") + (0xF1FA).to_bytes(2, "little") + (1).to_bytes(2, "little") + bytes(8) + chunk
    header = bytearray(128)
    header[4:6] = (0xAF11).to_bytes(2, "little")
    header[6:8] = (1).to_bytes(2, "little")
    header[8:10] = (320).to_bytes(2, "little")
    header[10:12] = (200).to_bytes(2, "little")
    return bytes(header) + frame


def reference_ss2_decode():
    """Independent SS2 reference decode of the synthetic stream above into a
    320x200 buffer, used to checksum-verify the shell decoder."""
    image = bytearray(320 * 200)
    image[0 * 320 + 3] = 20
    image[0 * 320 + 4] = 21
    image[0 * 320 + 5] = 22
    image[0 * 320 + 6] = 23
    image[0 * 320 + 8] = 0x2B
    image[0 * 320 + 9] = 0x2A
    image[2 * 320 + 0] = 30
    image[2 * 320 + 1] = 31
    nonzero = sum(1 for b in image if b)
    total = sum(image)
    possum = sum(b * (i & 0xFFFF) for i, b in enumerate(image)) & 0xFFFFFFFF
    return nonzero, total, possum


def test_intro_fli_ss2_type7_decoder():
    # The boot executable changes its working directory to the asset root at
    # startup, so a synthetic intro.fli can only be injected by building a
    # minimal asset root: the four files the boot reads before the intro
    # stage plus the synthetic animation. The root must be short because the
    # oracle-faithful fixed 100-byte fallback path buffer would overflow with
    # pytest's long temporary paths, so the root lives under build/.
    tmp_path = SCRATCH / "ss2assets"
    if tmp_path.exists():
        for stale in sorted(tmp_path.rglob("*"), reverse=True):
            if stale.is_file():
                stale.unlink()
            else:
                stale.rmdir()
    tmp_path.mkdir(exist_ok=True)
    for name in ("scr_cfg.scg", "persname.dat", "mplogo.pcx", "edcom.pcx"):
        source = ASSET_ROOT / name
        if not source.is_file():
            source = ASSET_ROOT / name.upper()
        (tmp_path / name).write_bytes(source.read_bytes())
    (tmp_path / "flis").mkdir()
    (tmp_path / "flis" / "intro.fli").write_bytes(build_synthetic_ss2_fli())
    process = None
    try:
        TRACE.unlink(missing_ok=True)
        process = subprocess.Popen(
            [str(BOOT_EXE), "--boottrace", str(tmp_path), str(TRACE)],
            cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
        )
        hwnd = None
        deadline = time.time() + 10
        while time.time() < deadline and not hwnd:
            hwnd = find_window_by_pid(process.pid)
            time.sleep(0.1)
        assert hwnd, "boot window not found"
        nonzero, total, possum = reference_ss2_decode()
        click_and_wait(hwnd, TRACE, process, "stage intro_fli")
        lines = wait_for_trace(
            TRACE,
            f"fli_frame index=0 chunks=1 nonzero={nonzero} sum={total} possum={possum}",
            process,
        )
        assert_ordered(
            lines,
            [
                "fli_frame index=0 offset=128 size=44 magic=f1fa chunks=1",
                "fli_chunk frame=0 type=7 size=28",
                f"fli_frame index=0 chunks=1 nonzero={nonzero} sum={total} possum={possum}",
            ],
        )
    finally:
        if process is not None and process.poll() is None:
            process.kill()
            process.wait()


def test_quick_start_accept_finance_uses_difficulty_scaled_budget(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel_for_menu_row(process, hwnd, 120)
    post_mouse(hwnd, WM_MOUSEMOVE, 100, 215)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 215)
    wait_for_trace(TRACE, "difficulty_selection previous=0 selected=3", process)
    post_mouse(hwnd, WM_LBUTTONUP, 100, 215)
    press_difficulty_enter(process, hwnd)
    wait_for_trace(TRACE, "quick_start_ready mode=11 active=9999", process)

    post_key(hwnd, WM_KEYDOWN, ord("S"))
    post_key(hwnd, WM_KEYUP, ord("S"))
    wait_for_trace(TRACE, "quick_team_selection_ready mode=10 active=9999 selected=0", process)
    post_key(hwnd, WM_KEYDOWN, 0x0D)
    wait_for_trace(TRACE, "panel_key_match index=0 type=1 key=16397", process)
    post_key(hwnd, WM_KEYUP, 0x0D)
    wait_for_trace_count(TRACE, "quick_start_ready mode=11 active=9999", 2, process)

    post_mouse(hwnd, WM_MOUSEMOVE, 600, 430)
    post_mouse(hwnd, WM_LBUTTONDOWN, 600, 430)
    post_mouse(hwnd, WM_LBUTTONUP, 600, 430)
    lines = wait_for_trace(TRACE, "main_interface_ready mode=11 active=9999 controls=23", process)
    assert_ordered(
        lines,
        [
            "quick_team_selection_mutation controlled_previous=0 selected=0 difficulty=3 record_offset=3674",
            "quick_start_accept_finance_row team=0 difficulty=3 budget=7000000 quarter=1750000 controlled=1 x14=4 x15=10 x20=5",
            "quick_start_accept_finance_row team=1 difficulty=0 budget=20000000 quarter=5000000 controlled=0 x14=0 x15=5 x20=0",
            "quick_start_accept_finance rows=14",
        ],
    )


def test_quick_start_change_logo_enters_logo_screen_destination(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel_for_menu_row(process, hwnd, 120)
    press_difficulty_enter(process, hwnd)
    wait_for_trace(TRACE, "quick_start_ready mode=11 active=9999", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 200, 150)
    post_mouse(hwnd, WM_LBUTTONDOWN, 200, 150)
    wait_for_trace(TRACE, "input kind=lbutton_down x=200 y=150", process)
    post_mouse(hwnd, WM_LBUTTONUP, 200, 150)
    lines = wait_for_trace(TRACE, "quick_start_change_logo target=FUN_0043d810", process)
    assert_ordered(
        lines,
        [
            "quick_start_ready mode=11 active=9999",
            "control_hit index=5",
            "quick_start_action active=5 target=FUN_004463c0",
            "quick_start_change_logo_state first_team='Benetton' test_mode=0 logo_mode=0 logo_type=2",
            "screen_close FUN_00406e20 flags=4 mode=11",
            "quick_start_change_logo target=FUN_0043d810",
        ],
    )


def test_change_logo_enters_oracle_logo_grid_panel(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel_for_menu_row(process, hwnd, 120)
    press_difficulty_enter(process, hwnd)
    wait_for_trace(TRACE, "quick_start_ready mode=11 active=9999", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 200, 150)
    post_mouse(hwnd, WM_LBUTTONDOWN, 200, 150)
    wait_for_trace(TRACE, "input kind=lbutton_down x=200 y=150", process)
    post_mouse(hwnd, WM_LBUTTONUP, 200, 150)
    lines = wait_for_trace(TRACE, "logo_screen_ready mode=10 active=9999 selected=0", process)
    assert_ordered(
        lines,
        [
            "quick_start_change_logo target=FUN_0043d810",
            "logo_screen_entry FUN_0043d810 record=0 type=2 selected=0",
            "panel_create FUN_00405b30 width=352 height=320 flags=8 draw=FUN_0043da90 action=FUN_0043dcb0",
            "logo_screen_panel_position x=15 y=34 flags=32",
            "logo_screen_standard_control index=0 left=287 top=306",
            "logo_screen_standard_control index=1 left=207 top=306",
            "logo_screen_grid_control index=2 row=0 left=40 top=89 right=344 bottom=127 key=0",
            "logo_screen_grid_control index=6 row=4 left=40 top=241 right=344 bottom=279 key=0",
            "logo_screen_arrow_control index=7 row=0 key=16421",
            "logo_screen_arrow_control index=8 row=1 key=16423",
            "logo_screen_arrow_control index=9 row=2 key=16422",
            "logo_screen_arrow_control index=10 row=3 key=16424",
            "logo_screen_cell logo=0 x=40 y=89",
            "logo_screen_cell logo=39 x=306 y=241",
            "logo_screen_selection selected=0 x=38 y=87 color=11",
            "logo_screen_ready mode=10 active=9999 selected=0",
        ],
    )


def test_logo_grid_mouse_selection_accept_persists_record_logo(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel_for_menu_row(process, hwnd, 120)
    press_difficulty_enter(process, hwnd)
    wait_for_trace(TRACE, "quick_start_ready mode=11 active=9999", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 200, 150)
    post_mouse(hwnd, WM_LBUTTONDOWN, 200, 150)
    post_mouse(hwnd, WM_LBUTTONUP, 200, 150)
    wait_for_trace(TRACE, "logo_screen_ready mode=10 active=9999 selected=0", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 164, 137)
    post_mouse(hwnd, WM_LBUTTONDOWN, 164, 137)
    wait_for_trace(TRACE, "panel_hit index=3 type=1", process)
    post_mouse(hwnd, WM_LBUTTONUP, 164, 137)
    lines = wait_for_trace(TRACE, "logo_screen_redraw previous=0 selected=11", process)
    assert_ordered(
        lines,
        [
            "panel_input kind=lbutton_up x=164 y=137",
            "logo_screen_action active=3 target=FUN_0043dcb0",
            "logo_screen_grid_select row=1 column=3 previous=0 selected=11",
            "logo_screen_move previous=0 selected=11",
            "logo_screen_redraw previous=0 selected=11 old_x=38 old_y=87 new_x=152 new_y=125 present=1",
        ],
    )

    post_key(hwnd, WM_KEYDOWN, 0x0D)
    wait_for_trace(TRACE, "panel_key_match index=0 type=1 key=16397", process)
    post_key(hwnd, WM_KEYUP, 0x0D)
    lines = wait_for_trace_count(TRACE, "quick_start_ready mode=11 active=9999", 2, process)
    assert_ordered(
        lines,
        [
            "logo_screen_action active=0 target=FUN_0043dcb0",
            "logo_screen_accept record=0 logo=11",
            "panel_close FUN_00406e20 flags=4 mode=11",
            "quick_start_entry FUN_00446130",
            "quick_start_ready mode=11 active=9999",
        ],
    )

    post_mouse(hwnd, WM_MOUSEMOVE, 200, 150)
    post_mouse(hwnd, WM_LBUTTONDOWN, 200, 150)
    post_mouse(hwnd, WM_LBUTTONUP, 200, 150)
    lines = wait_for_trace(TRACE, "logo_screen_ready mode=10 active=9999 selected=11", process)
    assert_ordered(
        lines,
        [
            "logo_screen_entry FUN_0043d810 record=0 type=2 selected=11",
            "logo_screen_selection selected=11 x=152 y=125 color=11",
            "logo_screen_ready mode=10 active=9999 selected=11",
        ],
    )


def test_logo_grid_arrow_keys_and_cancel_do_not_persist_selection(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel_for_menu_row(process, hwnd, 120)
    press_difficulty_enter(process, hwnd)
    wait_for_trace(TRACE, "quick_start_ready mode=11 active=9999", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 200, 150)
    post_mouse(hwnd, WM_LBUTTONDOWN, 200, 150)
    post_mouse(hwnd, WM_LBUTTONUP, 200, 150)
    wait_for_trace(TRACE, "logo_screen_ready mode=10 active=9999 selected=0", process)

    post_key(hwnd, WM_KEYDOWN, 0x27)
    wait_for_trace(TRACE, "panel_key_match index=8 type=1 key=16423", process)
    post_key(hwnd, WM_KEYUP, 0x27)
    lines = wait_for_trace(TRACE, "logo_screen_redraw previous=0 selected=1 old_x=38 old_y=87 new_x=76 new_y=87 present=1", process)
    assert_ordered(
        lines,
        [
            "logo_screen_action active=8 target=FUN_0043dcb0",
            "logo_screen_move previous=0 selected=1",
            "logo_screen_redraw previous=0 selected=1 old_x=38 old_y=87 new_x=76 new_y=87 present=1",
        ],
    )

    post_key(hwnd, WM_KEYDOWN, 0x28)
    wait_for_trace(TRACE, "panel_key_match index=10 type=1 key=16424", process)
    post_key(hwnd, WM_KEYUP, 0x28)
    lines = wait_for_trace(TRACE, "logo_screen_redraw previous=1 selected=9 old_x=76 old_y=87 new_x=76 new_y=125 present=1", process)
    assert_ordered(
        lines,
        [
            "logo_screen_action active=10 target=FUN_0043dcb0",
            "logo_screen_move previous=1 selected=9",
            "logo_screen_redraw previous=1 selected=9 old_x=76 old_y=87 new_x=76 new_y=125 present=1",
        ],
    )

    post_key(hwnd, WM_KEYDOWN, 0x1B)
    wait_for_trace(TRACE, "panel_key_match index=1 type=1 key=16411", process)
    post_key(hwnd, WM_KEYUP, 0x1B)
    lines = wait_for_trace_count(TRACE, "quick_start_ready mode=11 active=9999", 2, process)
    assert_ordered(
        lines,
        [
            "logo_screen_action active=1 target=FUN_0043dcb0",
            "logo_screen_cancel record=0 logo=9",
            "panel_close FUN_00406e20 flags=4 mode=11",
            "quick_start_entry FUN_00446130",
            "quick_start_ready mode=11 active=9999",
        ],
    )

    post_mouse(hwnd, WM_MOUSEMOVE, 200, 150)
    post_mouse(hwnd, WM_LBUTTONDOWN, 200, 150)
    post_mouse(hwnd, WM_LBUTTONUP, 200, 150)
    lines = wait_for_trace_count(TRACE, "logo_screen_ready mode=10 active=9999 selected=0", 2, process)
    assert_ordered(
        lines,
        [
            "logo_screen_entry FUN_0043d810 record=0 type=2 selected=0",
            "logo_screen_selection selected=0 x=38 y=87 color=11",
            "logo_screen_ready mode=10 active=9999 selected=0",
        ],
    )


def test_quick_start_type3_action_copies_names_before_logo_check(boottrace_process):
    process, hwnd = boottrace_process
    enter_quick_type3_edit(process, hwnd)

    for key in "FLITEST":
        post_key(hwnd, WM_KEYDOWN, ord(key))
    wait_for_trace(TRACE, "type3_edit_key key=84 char=t cursor=7 text=flitest", process)
    post_key(hwnd, WM_KEYDOWN, 0x0D)
    wait_for_trace(TRACE, "quick_start_action active=3 target=FUN_004463c0", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 200, 150)
    post_mouse(hwnd, WM_LBUTTONDOWN, 200, 150)
    wait_for_trace(TRACE, "input kind=lbutton_down x=200 y=150", process)
    post_mouse(hwnd, WM_LBUTTONUP, 200, 150)
    lines = wait_for_trace(TRACE, "quick_start_change_logo_state first_team='flitest' test_mode=1 target=FUN_00449e00 controlled=1", process)
    assert_ordered(
        lines,
        [
            "type3_edit_finish index=3 restore_mode=11 commit=1",
            "quick_start_name_sync team_index=0 team='flitest' principal_index=0",
            "quick_start_action active=3 target=FUN_004463c0",
            "control_hit index=5",
            "quick_start_name_sync team_index=0 team='flitest' principal_index=0",
            "quick_start_action active=5 target=FUN_004463c0",
            "quick_start_change_logo_state first_team='flitest' test_mode=1 target=FUN_00449e00 controlled=1",
        ],
    )


def test_quick_start_escape_cancels_back_to_career_options(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel_for_menu_row(process, hwnd, 120)
    press_difficulty_enter(process, hwnd)
    wait_for_trace(TRACE, "quick_start_ready mode=11 active=9999", process)

    post_key(hwnd, WM_KEYDOWN, 0x1B)
    wait_for_trace(TRACE, "input kind=keydown key=27", process)
    post_key(hwnd, WM_KEYUP, 0x1B)
    lines = wait_for_trace_count(TRACE, "menu_ready timers=none mode=11", 2, process)
    assert_ordered(
        lines,
        [
            "quick_start_ready mode=11 active=9999",
            "input kind=keydown key=27",
            "input kind=keyup key=27",
            "quick_start_action active=2 target=FUN_004463c0",
            "quick_start_cancel target=FUN_0043b8a0",
            "menu_entry FUN_0043b8a0",
            "menu_ready timers=none mode=11",
        ],
    )


def test_quick_start_type3_mouse_down_enters_edit_mode12(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel_for_menu_row(process, hwnd, 120)
    press_difficulty_enter(process, hwnd)
    wait_for_trace(TRACE, "quick_start_ready mode=11 active=9999", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 100, 110)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 110)
    lines = wait_for_trace(TRACE, "type3_edit_context index=3 left=28 top=104 right=156 bottom=123 text_left=33 text_y=106 max_length=9 cursor=8 editing=1 visible=1", process)
    assert_ordered(
        lines,
        [
            "quick_start_ready mode=11 active=9999",
            "input kind=lbutton_down x=100 y=110",
            "control_hit index=3",
            "type3_edit_start index=3 base_active=3 mode_before=11 mode=12 flags=26 text_len=8",
            "type3_edit_render flags=31 clear=1 border=1 text_x=33 text_y=106 color=11 text='Benetton' cursor_position=8 cursor_visible=1 present=1",
            "type3_edit_context index=3 left=28 top=104 right=156 bottom=123 text_left=33 text_y=106 max_length=9 cursor=8 editing=1 visible=1",
        ],
    )


def test_quick_start_type3_initial_click_left_edge_still_places_cursor_at_end(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel_for_menu_row(process, hwnd, 120)
    press_difficulty_enter(process, hwnd)
    wait_for_trace(TRACE, "quick_start_ready mode=11 active=9999", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 35, 110)
    post_mouse(hwnd, WM_LBUTTONDOWN, 35, 110)
    lines = wait_for_trace(TRACE, "type3_edit_context index=3", process)
    assert_ordered(
        lines,
        [
            "input kind=lbutton_down x=35 y=110",
            "control_hit index=3",
            "type3_edit_start index=3 base_active=3 mode_before=11 mode=12 flags=26 text_len=8",
            "type3_edit_render flags=31 clear=1 border=1 text_x=33 text_y=106 color=11 text='Benetton' cursor_position=8 cursor_visible=1 present=1",
            "type3_edit_context index=3 left=28 top=104 right=156 bottom=123 text_left=33 text_y=106 max_length=9 cursor=8 editing=1 visible=1",
        ],
    )


def test_quick_start_type3_outside_click_finishes_edit_and_reprocesses_mouse(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel_for_menu_row(process, hwnd, 120)
    press_difficulty_enter(process, hwnd)
    wait_for_trace(TRACE, "quick_start_ready mode=11 active=9999", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 100, 110)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 110)
    wait_for_trace(TRACE, "type3_edit_context index=3", process)
    post_mouse(hwnd, WM_LBUTTONUP, 100, 110)

    post_mouse(hwnd, WM_MOUSEMOVE, 320, 230)
    post_mouse(hwnd, WM_LBUTTONDOWN, 320, 230)
    lines = wait_for_trace(TRACE, "type3_edit_reprocess_mouse x=320 y=230", process)
    lines = wait_for_trace(TRACE, "control_hit index=9999", process)
    assert_ordered(
        lines,
        [
            "type3_edit_context index=3",
            "input kind=lbutton_down x=320 y=230",
            "type3_edit_finish index=3 restore_mode=11 commit=1",
            "type3_edit_render flags=26 clear=1 border=1 text_x=33 text_y=106 color=11 text='Benetton' cursor_position=8 cursor_visible=0 present=1",
            "quick_start_action active=3 target=FUN_004463c0",
            "type3_edit_reprocess_mouse x=320 y=230",
            "control_hit index=9999",
        ],
    )


def enter_quick_type3_edit(process, hwnd):
    reach_difficulty_panel_for_menu_row(process, hwnd, 120)
    press_difficulty_enter(process, hwnd)
    wait_for_trace(TRACE, "quick_start_ready mode=11 active=9999", process)
    post_mouse(hwnd, WM_MOUSEMOVE, 100, 110)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 110)
    return wait_for_trace(TRACE, "type3_edit_context index=3", process)


def test_quick_start_type3_digit_key_enters_edit_text(boottrace_process):
    process, hwnd = boottrace_process
    enter_quick_type3_edit(process, hwnd)

    post_key(hwnd, WM_KEYDOWN, ord("1"))
    lines = wait_for_trace(TRACE, "type3_edit_render flags=31 clear=1 border=1 text_x=33 text_y=106 color=11 text='1' cursor_position=1 cursor_visible=1 present=1", process)
    assert_ordered(
        lines,
        [
            "type3_edit_context index=3",
            "input kind=keydown key=49",
            "type3_edit_key key=49 char=1 cursor=1 text=1",
            "type3_edit_render flags=31 clear=1 border=1 text_x=33 text_y=106 color=11 text='1' cursor_position=1 cursor_visible=1 present=1",
        ],
    )


def test_quick_start_type3_left_and_backspace_edit_text(boottrace_process):
    process, hwnd = boottrace_process
    enter_quick_type3_edit(process, hwnd)

    post_key(hwnd, WM_KEYDOWN, ord("1"))
    wait_for_trace(TRACE, "type3_edit_key key=49 char=1 cursor=1 text=1", process)
    post_key(hwnd, WM_KEYDOWN, ord("2"))
    wait_for_trace(TRACE, "type3_edit_key key=50 char=2 cursor=2 text=12", process)
    post_key(hwnd, WM_KEYDOWN, 0x25)
    wait_for_trace(TRACE, "type3_edit_cursor key=37 cursor=1", process)
    post_key(hwnd, WM_KEYDOWN, 0x08)
    lines = wait_for_trace(TRACE, "type3_edit_render flags=31 clear=1 border=1 text_x=33 text_y=106 color=11 text='2' cursor_position=0 cursor_visible=1 present=1", process)
    assert_ordered(
        lines,
        [
            "type3_edit_key key=50 char=2 cursor=2 text=12",
            "input kind=keydown key=37",
            "type3_edit_cursor key=37 cursor=1",
            "input kind=keydown key=8",
            "type3_edit_backspace cursor=0 text=2",
            "type3_edit_render flags=31 clear=1 border=1 text_x=33 text_y=106 color=11 text='2' cursor_position=0 cursor_visible=1 present=1",
        ],
    )


def test_quick_start_type3_inside_click_repositions_cursor(boottrace_process):
    process, hwnd = boottrace_process
    enter_quick_type3_edit(process, hwnd)
    post_key(hwnd, WM_KEYDOWN, ord("1"))
    wait_for_trace(TRACE, "type3_edit_key key=49 char=1 cursor=1 text=1", process)
    post_key(hwnd, WM_KEYDOWN, ord("2"))
    wait_for_trace(TRACE, "type3_edit_key key=50 char=2 cursor=2 text=12", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 40, 110)
    post_mouse(hwnd, WM_LBUTTONDOWN, 40, 110)
    lines = wait_for_trace(TRACE, "type3_edit_render flags=31 clear=1 border=1 text_x=33 text_y=106 color=11 text='12' cursor_position=1 cursor_visible=1 present=1", process)
    assert_ordered(
        lines,
        [
            "type3_edit_key key=50 char=2 cursor=2 text=12",
            "input kind=lbutton_down x=40 y=110",
            "type3_edit_reposition index=3 x=40 cursor=1",
            "type3_edit_render flags=31 clear=1 border=1 text_x=33 text_y=106 color=11 text='12' cursor_position=1 cursor_visible=1 present=1",
        ],
    )


def test_quick_start_type3_completion_preserves_commas_with_alphanumeric_flag(boottrace_process):
    process, hwnd = boottrace_process
    enter_quick_type3_edit(process, hwnd)
    post_key(hwnd, WM_KEYDOWN, ord("1"))
    wait_for_trace(TRACE, "type3_edit_key key=49 char=1 cursor=1 text=1", process)
    post_key(hwnd, WM_KEYDOWN, 0xBC)
    wait_for_trace(TRACE, "type3_edit_key key=188 char=, cursor=2 text=1,", process)
    post_key(hwnd, WM_KEYDOWN, ord("2"))
    wait_for_trace(TRACE, "type3_edit_key key=50 char=2 cursor=3 text=1,2", process)

    post_key(hwnd, WM_KEYDOWN, 0x0D)
    lines = wait_for_trace(TRACE, "type3_edit_render flags=26 clear=1 border=1 text_x=33 text_y=106 color=11 text='1,2' cursor_position=3 cursor_visible=0 present=1", process)
    assert_ordered(
        lines,
        [
            "type3_edit_key key=50 char=2 cursor=3 text=1,2",
            "input kind=keydown key=13",
            "type3_edit_finish index=3 restore_mode=11 commit=1",
            "type3_edit_render flags=26 clear=1 border=1 text_x=33 text_y=106 color=11 text='1,2' cursor_position=3 cursor_visible=0 present=1",
        ],
    )


def test_quick_start_type3_tab_commits_and_advances_to_second_row(boottrace_process):
    process, hwnd = boottrace_process
    enter_quick_type3_edit(process, hwnd)
    post_key(hwnd, WM_KEYDOWN, ord("1"))
    wait_for_trace(TRACE, "type3_edit_key key=49 char=1 cursor=1 text=1", process)
    post_key(hwnd, WM_KEYDOWN, ord("2"))
    wait_for_trace(TRACE, "type3_edit_key key=50 char=2 cursor=2 text=12", process)

    post_key(hwnd, WM_KEYDOWN, 0x09)
    lines = wait_for_trace(TRACE, "type3_edit_context index=4", process)
    assert_ordered(
        lines,
        [
            "type3_edit_key key=50 char=2 cursor=2 text=12",
            "input kind=keydown key=9",
            "type3_edit_finish index=3 restore_mode=11 commit=1",
            "type3_edit_render flags=26 clear=1 border=1 text_x=33 text_y=106 color=11 text='12' cursor_position=2 cursor_visible=0 present=1",
            "quick_start_action active=3 target=FUN_004463c0",
            "quick_start_action_case active=3 target=none",
            "quick_start_action active=-1 target=FUN_004463c0",
            "quick_start_edit_advance lower=3 upper=4 index=4 x=168 y=106",
            "type3_edit_start index=4 base_active=4 mode_before=11 mode=12 flags=26 text_len=19",
            "type3_edit_context index=4 left=166 top=104 right=299 bottom=123 text_left=171 text_y=17 max_length=17 cursor=19 editing=1 visible=1",
        ],
    )


def test_quick_start_type3_enter_commits_and_reclick_measures_cursor(boottrace_process):
    process, hwnd = boottrace_process
    enter_quick_type3_edit(process, hwnd)
    post_key(hwnd, WM_KEYDOWN, ord("1"))
    wait_for_trace(TRACE, "type3_edit_key key=49 char=1 cursor=1 text=1", process)
    post_key(hwnd, WM_KEYDOWN, ord("2"))
    wait_for_trace(TRACE, "type3_edit_key key=50 char=2 cursor=2 text=12", process)
    post_key(hwnd, WM_KEYDOWN, 0x0D)
    wait_for_trace(TRACE, "type3_edit_finish index=3 restore_mode=11 commit=1", process)

    post_mouse(hwnd, WM_MOUSEMOVE, 100, 110)
    post_mouse(hwnd, WM_LBUTTONDOWN, 100, 110)
    lines = wait_for_trace(TRACE, "type3_edit_context index=3 left=28 top=104 right=156 bottom=123 text_left=33 text_y=106 max_length=9 cursor=2 editing=1 visible=1", process)
    assert_ordered(
        lines,
        [
            "input kind=keydown key=13",
            "type3_edit_finish index=3 restore_mode=11 commit=1",
            "quick_start_action active=3 target=FUN_004463c0",
            "input kind=lbutton_down x=100 y=110",
            "type3_edit_start index=3 base_active=3 mode_before=11 mode=12 flags=26 text_len=2",
            "type3_edit_context index=3 left=28 top=104 right=156 bottom=123 text_left=33 text_y=106 max_length=9 cursor=2 editing=1 visible=1",
        ],
    )


def test_mode10_escape_closes_panel_and_returns_to_career_options(boottrace_process):
    process, hwnd = boottrace_process
    reach_difficulty_panel(process, hwnd)

    post_key(hwnd, WM_KEYDOWN, 0x1B)
    wait_for_trace(TRACE, "panel_key_match index=1 type=1 key=16411", process)
    post_key(hwnd, WM_KEYUP, 0x1B)
    lines = wait_for_trace_count(TRACE, "menu_ready timers=none mode=11", 2, process)
    assert_ordered(
        lines,
        [
            "difficulty_ready mode=10 selected=0 active=9999 timer1=inactive",
            "panel_input kind=keydown key=27",
            "panel_key_match index=1 type=1 key=16411",
            "panel_input kind=keyup key=27",
            "panel_action active=1 input_state=0",
            "difficulty_cancel target=FUN_0043b8a0",
            "panel_close FUN_00406e20 flags=4 mode=11",
            "menu_entry FUN_0043b8a0",
            "menu_ready timers=none mode=11",
        ],
    )


def test_first_interactive_screen_keyboard_accelerator_activation(boottrace_process):
    process, hwnd = boottrace_process
    reach_first_interactive_screen(process, hwnd)
    post_key(hwnd, WM_KEYDOWN, ord("Q"))
    post_key(hwnd, WM_KEYUP, ord("Q"))
    lines = wait_for_trace(
        TRACE, "menu_action index=1 target=FUN_004499a0 arg=0 state716254=10", process
    )
    assert_ordered(
        lines,
        [
            "menu_ready timers=none mode=11",
            "input kind=keydown key=81",
            "control_redraw index=1 type=1 flags=64 sprite=12",
            "input kind=keyup key=81",
            "control_redraw index=1 type=1 flags=0 sprite=9",
            "menu_action index=1 target=FUN_004499a0 arg=0 state716254=10",
        ],
    )


def test_control_selftest_covers_hit_testing_type4_and_hover_timers(boot_exe):
    CONTROL_TRACE.unlink(missing_ok=True)
    result = subprocess.run(
        [str(boot_exe), "--controltest", str(CONTROL_TRACE)],
        cwd=ROOT,
        capture_output=True,
        text=True,
        timeout=8,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    lines = trace_lines(CONTROL_TRACE)
    assert_ordered(
        lines,
        [
            "control_create index=1 type=4",
            "control_create index=2 type=8",
            "placement index=3 flag=128 left=16 top=50 right=144 bottom=76",
            "placement index=4 flag=256 left=496 top=50 right=624 bottom=76",
            "placement index=5 flag=512 left=256 top=50 right=384 bottom=76",
            "placement index=6 flag=1024 left=128 top=50 right=256 bottom=76",
            "placement index=7 flag=2048 left=384 top=50 right=512 bottom=76",
            "placement index=8 flag=4096 left=422 top=50 right=550 bottom=76",
            "placement index=9 flag=8192 left=348 top=50 right=476 bottom=76",
            "placement index=10 flag=16384 left=300 top=414 right=428 bottom=440",
            "hit_inside index=2",
            "hit_outside index=9999",
            "hit_disabled index=9999",
            "control_sprite_origin index=2 x=300 y=300",
            "race_message_present52e910 x=300 y=300 width=20 height=20 genuine=FUN_004f8630",
            "mouse_down type=8 active=2 timer=10 interval=500",
            "timer10 kill=10 timer=11 interval=25",
            "timer11 hit=2 callback=screen",
            "control_sprite_origin index=2 x=300 y=300",
            "mouse_up active=9999 killed=10,11",
            "type4_activate immediate=1 capture=0 active=9999",
            "type3_row_fill index=11 x=21 y=200 width=80 height=19 remap=0x700",
            "type3_row_border_line index=11 x1=20 y1=200 x2=100 y2=200 color=10",
            "type3_row_border_line index=11 x1=100 y1=200 x2=100 y2=219 color=10",
            "type3_row_border_line index=11 x1=100 y1=219 x2=20 y2=219 color=11",
            "type3_row_border_line index=11 x1=20 y1=219 x2=20 y2=200 color=11",
            "type3_row_fill index=11 x=25 y=202 width=75 height=1 remap=0x700",
            "type3_row_text index=11 x=25 y=202 font=0 color=11 text=''",
            "type3_numeric_start index=11 flags=18",
            "type3_edit_key key=49 char=1 cursor=1 text=1",
            "type3_row_caret index=11 x1=29 x2=34 y=214 color=11",
            "type3_row_text index=11 x=25 y=202 font=0 color=11 text='1'",
            "type3_row_present index=11 left=20 top=200 right=100 bottom=219",
            "race_message_present52e910 x=20 y=200 width=100 height=219 genuine=FUN_004f8630",
            "type3_edit_key key=188 char=, cursor=2 text=1,",
            "type3_edit_key key=50 char=2 cursor=3 text=1,2",
            "type3_edit_finish index=11 restore_mode=11 commit=1",
            "type3_edit_render flags=18 clear=1 border=1 text_x=25 text_y=202 color=11 text='12' cursor_position=3 cursor_visible=0 present=1",
            "control_redraw index=11 type=3 flags=0 sprite=202 image=0",
            "type3_row_render index=11 flags=0 clear=1 border=1 text_x=25 text_y=202 color=11 text='12' cursor=0 present=0",
            "race_message_present52e910 x=20 y=200 width=100 height=220 genuine=FUN_004f8630",
            "type3_edit_start index=11 base_active=9999 mode_before=10 mode=12 flags=18 text_len=2",
            "type3_edit_finish index=11 restore_mode=10 commit=1",
            "control_redraw index=12 type=2 flags=0 sprite=15 image=0",
            "control_focus index=12 cell=1 x=100 y=100 state=normal",
            "control_redraw_text index=12 x=140 y=108 color=11 text=Test",
            "control_accelerator_line index=12 line=0 x1=139 x2=144 y=119 color=10",
            "control_accelerator_line index=12 line=1 x1=140 x2=145 y=120 color=11",
            "race_message_present52e910 x=100 y=100 width=132 height=130 genuine=FUN_004f8630",
            "control_redraw index=12 type=2 flags=64 sprite=18 image=0",
            "control_focus index=12 cell=0 x=100 y=100 state=pressed",
            "control_redraw_text index=12 x=140 y=108 color=11 text=Test",
            "control_accelerator_line index=12 line=0 x1=139 x2=144 y=120 color=10",
            "control_accelerator_line index=12 line=1 x1=140 x2=145 y=121 color=11",
            "control_create index=13 type=1 id=60 left=450 top=300",
            "controltest_action input_state=5 active=13",
            "type10_mouse_down index=13 active=13 input_state=5",
            "controltest_action input_state=3 active=13",
            "type10_drag_outside active=9999 input_state=3",
            "control_create index=14 type=1 id=61 left=520 top=300",
            "controltest_action input_state=5 active=13",
            "controltest_action input_state=3 active=13",
            "type10_drag_transfer_abandoned active=9999 input_state=3 target=14",
            "controltest_action input_state=1 active=14",
            "type10_drag_transfer active=14 input_state=1 target=14",
            "control_redraw index=15 type=11 flags=0 sprite=0 image=0",
            "type11_icon index=15 metadata=3 sprite=7 x=140 y=200 source=active pressed=0",
            "type11_focus index=15 cell=1 x=140 y=200 state=normal",
            "type11_present index=15 x=140 y=200 width=60 height=44",
            "race_message_present52e910 x=140 y=200 width=60 height=44 genuine=FUN_004f8630",
            "control_redraw index=16 type=11 flags=64 sprite=0 image=0",
            "type11_icon index=16 metadata=-2 sprite=3 x=210 y=200 source=workspace pressed=0",
            "type11_present index=16 x=210 y=200 width=60 height=44",
            "control_redraw index=15 type=11 flags=64 sprite=0 image=0",
            "type11_icon index=15 metadata=3 sprite=7 x=140 y=200 source=active pressed=0",
            "type11_focus index=15 cell=0 x=140 y=200 state=pressed",
            "type11_present index=15 x=140 y=200 width=60 height=44",
            "control_redraw index=17 type=17 flags=0 sprite=7 image=1",
            "type17_icon index=17 sprite=7 x=300 y=100 width=30 height=28",
            "type17_present index=17 x=300 y=100 width=30 height=28",
            "race_message_present52e910 x=300 y=100 width=330 height=30 genuine=FUN_004f8630",
            "control_redraw index=17 type=17 flags=64 sprite=6 image=1",
            "type17_icon index=17 sprite=6 x=300 y=100 width=30 height=28",
            "type17_present index=17 x=300 y=100 width=30 height=28",
            "control_redraw index=18 type=1 flags=0 sprite=-3 image=1",
            "control_large_sprite index=18 sprite=-3 cell=2 x=350 y=100 source=workspace pressed=0",
            "control_focus index=18 cell=1 x=350 y=100 state=normal",
            "race_message_present52e910 x=350 y=100 width=410 height=148 genuine=FUN_004f8630",
            "control_redraw index=18 type=1 flags=64 sprite=-2 image=1",
            "control_large_sprite index=18 sprite=-2 cell=1 x=350 y=100 source=workspace pressed=1",
            "control_focus index=18 cell=0 x=350 y=100 state=pressed",
            "control_remap_probe name=ordinary_negative x=370 y=120 background=10 value=83",
            "control_remap_probe name=special81 x=440 y=120 background=10 fixed=14 value=77",
            "race_screen FUN_004e8650 dword69c99c=0",
            "race_screen_control index=1 rect=(570,409) key=0x400d",
            "race_screen_alt FUN_004508f0 y=21 flags=0",
            "control_setup4508f0_icon slot=0 id=201 x=0 y=21 state=0 mode=1 flags=4",
            "control_setup4508f0_icon slot=9 id=242 x=180 y=21 state=82 mode=83 flags=4",
            "control_setup4508f0_complete icons=10 hit=9999",
            "notification_finalize FUN_004e06a0 arg=26",
            "notification_finalize_gate team=0 bit=0x40 repeat=0",
            "notification_finalize_resources arg=26 bodyresource=0x22b7 bodyresult=30 titleresource=0x3b01 titleresult=6",
            "panel_open FUN_00405b30 width=416 height=224 flags=0 left=112 top=50 mode=10 selector=9999 title=ADVICE",
            "notification_finalize_adjust6be744 top=60",
            "notification_finalize_write5c80fa byte=26",
            "panel_standard_buttons FUN_00405c90 mode=1 first=0 second=9999",
            "panel_finalize_layout FUN_00405830 x=112 y=60 widthunits=13 heightunits=7 controlled=1",
            "notification_draw FUN_004e0b10 kind=26 controlled=1",
            "panel_redraw index=0 state=4 controlled=1",
            "panel_finalize_present FUN_0044d670 x=0 y=0 width=640 height=459",
        ],
    )
    assert not any("control_focus index=2" in line for line in lines)
