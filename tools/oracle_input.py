"""Interact with the running oracle: input automation and memory probing."""
import argparse
import ctypes
import struct
import time
from ctypes import wintypes

user32 = ctypes.windll.user32
kernel32 = ctypes.windll.kernel32

def find_window(pid, title="Grand Prix Manager 2"):
    result = []
    @ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    def callback(hwnd, _lparam):
        window_pid = wintypes.DWORD()
        user32.GetWindowThreadProcessId(hwnd, ctypes.byref(window_pid))
        if window_pid.value == pid and user32.IsWindowVisible(hwnd):
            length = user32.GetWindowTextLengthW(hwnd)
            buf = ctypes.create_unicode_buffer(length + 1)
            user32.GetWindowTextW(hwnd, buf, length + 1)
            if title is None or title in buf.value:
                result.append(hwnd)
        return True
    user32.EnumWindows(callback, 0)
    return result[0] if result else 0

def mouse_move(hwnd, x, y, settle=0.15):
    lparam = (y << 16) | x
    user32.PostMessageW(hwnd, 0x0200, 0, lparam)   # WM_MOUSEMOVE
    time.sleep(settle)

def client_click(hwnd, x, y, settle=0.4):
    lparam = (y << 16) | x
    mouse_move(hwnd, x, y)
    user32.PostMessageW(hwnd, 0x0201, 1, lparam)   # WM_LBUTTONDOWN
    time.sleep(0.05)
    user32.PostMessageW(hwnd, 0x0202, 0, lparam)   # WM_LBUTTONUP
    time.sleep(settle)

def key_press(hwnd, vk, settle=0.4):
    user32.PostMessageW(hwnd, 0x0100, vk, 0)  # WM_KEYDOWN
    time.sleep(0.05)
    user32.PostMessageW(hwnd, 0x0101, vk, 0)  # WM_KEYUP
    time.sleep(settle)


def real_click(hwnd, x, y, settle=0.6):
    """Move the actual cursor to client coords x,y and click."""
    pt = wintypes.POINT()
    pt.x, pt.y = x, y
    user32.ClientToScreen(hwnd, ctypes.byref(pt))
    user32.SetCursorPos(pt.x, pt.y)
    time.sleep(0.15)
    ctypes.windll.user32.mouse_event(0x0002, 0, 0, 0, 0)  # LEFTDOWN
    time.sleep(0.06)
    ctypes.windll.user32.mouse_event(0x0004, 0, 0, 0, 0)  # LEFTUP
    time.sleep(settle)

def read_memory(pid, address, size):
    PROCESS_VM_READ = 0x0010
    handle = kernel32.OpenProcess(PROCESS_VM_READ, False, pid)
    if not handle:
        raise SystemExit("OpenProcess failed")
    buf = ctypes.create_string_buffer(size)
    read = ctypes.c_size_t(0)
    ok = kernel32.ReadProcessMemory(handle, ctypes.c_void_p(address), buf, size, ctypes.byref(read))
    kernel32.CloseHandle(handle)
    if not ok:
        raise SystemExit("ReadProcessMemory failed at %#x" % address)
    return buf.raw[:read.value]


def write_memory(pid, address, data):
    PROCESS_VM_WRITE = 0x0020
    PROCESS_VM_OPERATION = 0x0008
    handle = kernel32.OpenProcess(PROCESS_VM_WRITE | PROCESS_VM_OPERATION, False, pid)
    if not handle:
        raise SystemExit("OpenProcess failed")
    buf = ctypes.create_string_buffer(bytes(data), len(data))
    written = ctypes.c_size_t(0)
    ok = kernel32.WriteProcessMemory(handle, ctypes.c_void_p(address), buf, len(data), ctypes.byref(written))
    kernel32.CloseHandle(handle)
    if not ok or written.value != len(data):
        raise SystemExit("WriteProcessMemory failed at %#x" % address)

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("pid", type=int)
    sub = parser.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("click"); c.add_argument("x", type=int); c.add_argument("y", type=int)
    rc = sub.add_parser("rclick"); rc.add_argument("x", type=int); rc.add_argument("y", type=int)
    k = sub.add_parser("key"); k.add_argument("vk", type=lambda v: int(v, 0))
    r = sub.add_parser("read"); r.add_argument("address", type=lambda v: int(v, 0)); r.add_argument("size", type=int)
    args = parser.parse_args()
    if args.cmd == "read":
        data = read_memory(args.pid, args.address, args.size)
        print(data.hex())
        return
    hwnd = find_window(args.pid)
    if not hwnd:
        raise SystemExit("window not found")
    if args.cmd == "click":
        client_click(hwnd, args.x, args.y)
    elif args.cmd == "rclick":
        real_click(hwnd, args.x, args.y)
    elif args.cmd == "key":
        key_press(hwnd, args.vk)

if __name__ == "__main__":
    main()
