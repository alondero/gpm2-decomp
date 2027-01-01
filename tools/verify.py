"""Run the local verification gate for the current decompilation workspace.

``python tools/verify.py`` runs the full gate. ``python tools/verify.py --fast``
runs the same full gate unless every change since ``origin/main`` is confined
to byte-matching sources and documentation, in which case it runs only the
checks those files can affect.
"""
import argparse
import os
import py_compile
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT / "tools") not in sys.path:
    sys.path.insert(0, str(ROOT / "tools"))
from msvc_env import win32_command, win32_env  # noqa: E402

FULL_GREEN = "verification green: python compile, shim build, native shim test, Python tests"
MATCH_GREEN = "verification green (match scope): python compile, match check, match tests"
MATCH_SCOPE = ("src/match/", "src/scaffold/", "docs/", "PROGRESS.html", "NEXT_SESSION_PROMPT.md", "README.md")


def run(command, cwd=ROOT, env=None):
    result = subprocess.run(command, cwd=cwd, capture_output=True, text=True, env=env)
    if result.returncode != 0:
        print(result.stdout, end="")
        print(result.stderr, end="", file=sys.stderr)
        raise SystemExit(result.returncode)
    return result


def test_parts():
    """[(pytest arguments, shard or None)]: parts of the suite that share no files, so they can run at once.

    The boot tests mostly wait on the timers of a real program, so they are
    split further; each shard keeps its traces in a folder of its own.
    """
    shards = min(6, max(1, (os.cpu_count() or 2) // 3))
    boot = "tests/test_boot_input_timer.py"
    parts = [([boot], "%d/%d" % (index, shards) if shards > 1 else None) for index in range(shards)]
    decompiler = "tests/test_match_decomp.py"
    return parts + [([decompiler], None), (["tests", "--ignore=" + boot, "--ignore=" + decompiler], None)]


def run_parts(parts):
    """Run pytest on every part at the same time; every part has to pass."""
    running = []
    for index, (arguments, shard) in enumerate(parts):
        env = {key: value for key, value in os.environ.items() if key != "GPM2_TEST_SHARD"}
        if shard:
            env["GPM2_TEST_SHARD"] = shard
        log = tempfile.TemporaryFile("w+", encoding="utf-8", errors="replace")
        command = [sys.executable, "-m", "pytest", *arguments, "-q", "-p", "no:cacheprovider"]
        running.append((subprocess.Popen(command, cwd=ROOT, stdout=log, stderr=subprocess.STDOUT, env=env), log))
    failed = 0
    for process, log in running:
        code = process.wait()
        if code:
            failed = failed or code
            log.seek(0)
            print(log.read(), end="")
        log.close()
    if failed:
        raise SystemExit(failed)


def changed_files():
    """Paths changed since origin/main, including uncommitted and untracked files; None if Git cannot say."""
    commands = (
        ["git", "diff", "--name-only", "origin/main...HEAD"],
        ["git", "diff", "--name-only", "HEAD"],
        ["git", "ls-files", "--others", "--exclude-standard"],
    )
    paths = set()
    for command in commands:
        result = subprocess.run(command, cwd=ROOT, capture_output=True, text=True)
        if result.returncode != 0:
            return None
        paths.update(line.strip() for line in result.stdout.splitlines() if line.strip())
    return paths


def match_scope_only(paths):
    return paths is not None and all(path.startswith(MATCH_SCOPE) or path.startswith(".agents/") for path in paths)


def compile_tools():
    for script in (ROOT / "tools").glob("*.py"):
        py_compile.compile(str(script), doraise=True)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--fast", action="store_true", help="run only the match checks when nothing else changed")
    arguments = parser.parse_args(argv)
    compile_tools()
    if arguments.fast and match_scope_only(changed_files()):
        run([sys.executable, "tools/match.py", "check"])
        run([sys.executable, "-m", "pytest", "tests/test_match.py", "tests/test_match_asmlift.py", "tests/test_match_masm.py", "-q"])
        if (ROOT / "GPM2" / "GPM2.EXE").is_file():
            print(MATCH_GREEN)
        else:
            print("verification green (match scope, no oracle): python compile, match-source compile, oracle-dependent tests skipped")
        return
    run([sys.executable, "tools/build_wing32_shim.py"])
    run([sys.executable, "tools/build_boot.py"])
    test = run(
        win32_command(ROOT / "build" / "wing32-shim-test.exe"),
        cwd=ROOT / "runtime" / "shim",
        env=win32_env(),
    )
    if test.stdout.strip() != "ok":
        raise SystemExit(f"unexpected native test output: {test.stdout!r}")
    run_parts(test_parts())
    print(FULL_GREEN)


if __name__ == "__main__":
    main()
