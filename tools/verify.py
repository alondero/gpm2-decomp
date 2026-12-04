"""Run the local verification gate for the current decompilation workspace."""
import py_compile
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def run(command, cwd=ROOT):
    result = subprocess.run(command, cwd=cwd, capture_output=True, text=True)
    if result.returncode != 0:
        print(result.stdout, end="")
        print(result.stderr, end="", file=sys.stderr)
        raise SystemExit(result.returncode)
    return result


def main():
    for script in (ROOT / "tools").glob("*.py"):
        py_compile.compile(str(script), doraise=True)
    run([sys.executable, "tools/build_wing32_shim.py"])
    run([sys.executable, "tools/build_boot.py"])
    test = run([str(ROOT / "build" / "wing32-shim-test.exe")], cwd=ROOT / "runtime" / "shim")
    if test.stdout.strip() != "ok":
        raise SystemExit(f"unexpected native test output: {test.stdout!r}")
    run([sys.executable, "-m", "pytest", "tests", "-q"])
    print("verification green: python compile, shim build, native shim test, Python tests")


if __name__ == "__main__":
    main()
