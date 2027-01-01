import argparse
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT / 'tools') not in sys.path:
    sys.path.insert(0, str(ROOT / 'tools'))
from msvc_env import find_vcvars, vcvars_call  # noqa: E402


def build_with_mingw():
    compiler = shutil.which('i686-w64-mingw32-gcc')
    if compiler is None:
        return False
    (ROOT / 'build').mkdir(exist_ok=True)
    (ROOT / 'runtime' / 'shim').mkdir(parents=True, exist_ok=True)
    commands = [
        [
            compiler, '-O2', '-Wall', '-Wextra', '-shared',
            'src/wing32_shim/wing32.c', 'src/wing32_shim/wing32.def',
            '-o', 'runtime/shim/WING32.DLL', '-lgdi32', '-luser32',
        ],
        [
            compiler, '-O2', '-Wall', '-Wextra',
            'tests/native/wing32_shim_test.c',
            '-o', 'build/wing32-shim-test.exe', '-lgdi32', '-luser32',
        ],
    ]
    output = ''
    for command in commands:
        result = subprocess.run(command, cwd=ROOT, capture_output=True, text=True)
        output += result.stdout + result.stderr
        if result.returncode:
            (ROOT / 'build' / 'build-wing32-shim.log').write_text(output, encoding='utf-8')
            raise SystemExit('Build failed; inspect build/build-wing32-shim.log')
    (ROOT / 'build' / 'build-wing32-shim.log').write_text(output, encoding='utf-8')
    print('Built runtime/shim/WING32.DLL and build/wing32-shim-test.exe with MinGW-w64')
    return True


def main():
    parser = argparse.ArgumentParser(description='Build the 32-bit WinG compatibility shim and its native test.')
    parser.add_argument('--keep-going-on-test-warning', action='store_true')
    args = parser.parse_args()
    vcvars = find_vcvars()
    if vcvars is None:
        if build_with_mingw():
            return
        raise SystemExit('Visual Studio C++ x86 build tools not found and i686-w64-mingw32-gcc is not installed')
    (ROOT / 'build').mkdir(exist_ok=True)
    (ROOT / 'runtime' / 'shim').mkdir(parents=True, exist_ok=True)
    batch = ROOT / 'build' / 'build-wing32-shim.bat'
    test_flags = '/W4' if args.keep_going_on_test_warning else '/W4 /WX'
    content = '\r\n'.join([
        '@echo off',
        vcvars_call(vcvars),
        'cl /nologo /W4 /WX /O2 /LD src\\wing32_shim\\wing32.c /link /DLL /DEF:src\\wing32_shim\\wing32.def gdi32.lib user32.lib /OUT:runtime\\shim\\WING32.DLL || exit /b 1',
        'cl /nologo %s tests\\native\\wing32_shim_test.c /link gdi32.lib user32.lib /OUT:build\\wing32-shim-test.exe || exit /b 1' % test_flags,
        'exit /b 0',
        ''
    ])
    batch.write_text(content, encoding='ascii')
    result = subprocess.run(['cmd.exe', '/c', str(batch)], cwd=ROOT, capture_output=True, text=True)
    (ROOT / 'build' / 'build-wing32-shim.log').write_text(result.stdout + result.stderr, encoding='utf-8')
    if result.returncode:
        raise SystemExit('Build failed; inspect build/build-wing32-shim.log')
    print('Built runtime/shim/WING32.DLL and build/wing32-shim-test.exe')


if __name__ == '__main__':
    main()
