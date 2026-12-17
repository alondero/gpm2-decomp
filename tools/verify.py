"""Run the local verification gate for the current decompilation workspace.

``python tools/verify.py`` runs the full gate. ``python tools/verify.py --fast``
runs the same full gate unless every change since ``origin/main`` is confined
to byte-matching sources and documentation, in which case it runs only the
checks those files can affect.
"""
import argparse
import py_compile
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
FULL_GREEN = "verification green: python compile, shim build, native shim test, Python tests"
MATCH_GREEN = "verification green (match scope): python compile, match check, match tests"
MATCH_SCOPE = ("src/match/", "src/scaffold/", "docs/", "PROGRESS.html", "NEXT_SESSION_PROMPT.md", "README.md")


def run(command, cwd=ROOT):
    result = subprocess.run(command, cwd=cwd, capture_output=True, text=True)
    if result.returncode != 0:
        print(result.stdout, end="")
        print(result.stderr, end="", file=sys.stderr)
        raise SystemExit(result.returncode)
    return result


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
    test = run([str(ROOT / "build" / "wing32-shim-test.exe")], cwd=ROOT / "runtime" / "shim")
    if test.stdout.strip() != "ok":
        raise SystemExit(f"unexpected native test output: {test.stdout!r}")
    run([sys.executable, "-m", "pytest", "tests", "-q"])
    print(FULL_GREEN)


if __name__ == "__main__":
    main()
