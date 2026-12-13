"""Regression coverage for Windows process cleanup in the boot integration tests."""
from pathlib import Path


def test_every_boot_process_kill_is_reaped_before_the_next_statement():
    lines = (Path(__file__).parent / "test_boot_input_timer.py").read_text(encoding="utf-8").splitlines()
    offenders = []
    for index, line in enumerate(lines):
        if "process.kill()" not in line:
            continue
        indent = len(line) - len(line.lstrip())
        following = lines[index + 1] if index + 1 < len(lines) else ""
        following_indent = len(following) - len(following.lstrip())
        if following.strip() != "process.wait()" or following_indent != indent:
            offenders.append(index + 1)
    assert offenders == []
