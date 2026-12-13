import argparse
import shutil
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VCVARS = Path(r'C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat')
SDK_VERSION = '10.0.18362.0'
M5_SOURCES = [
    'src/game/m5_sim.c', 'src/game/m5_career.c', 'src/game/m5_race.c', 'src/game/m5_track.c',
    'src/game/m5_pcx.c', 'src/game/m5_ui.c', 'tests/native/m5_sim_test.c',
]


def build_with_mingw():
    compiler = shutil.which('i686-w64-mingw32-gcc')
    if compiler is None:
        return False
    (ROOT / 'build').mkdir(exist_ok=True)
    # Keep the generated monolithic test harness out of line; GCC otherwise
    # merges hundreds of fixtures into one frame and trips over its dense test writes.
    command = [compiler, '-w', '-O2', '-fno-inline', '-Isrc/game', *M5_SOURCES, '-o', 'build/m5-sim-test.exe']
    result = subprocess.run(command, cwd=ROOT, capture_output=True, text=True)
    (ROOT / 'build' / 'build-m5-sim.log').write_text(result.stdout + result.stderr, encoding='utf-8')
    if result.returncode:
        raise SystemExit('Build failed; inspect build/build-m5-sim.log')
    print('Built build/m5-sim-test.exe with MinGW-w64')
    return True


def main():
    parser = argparse.ArgumentParser(description='Build the faithful M5 simulation core and its native test.')
    parser.parse_args()
    if not VCVARS.is_file():
        if build_with_mingw():
            return
        raise SystemExit('MSVC vcvarsall.bat not found: %s; i686-w64-mingw32-gcc is not installed' % VCVARS)
    (ROOT / 'build' / 'obj').mkdir(parents=True, exist_ok=True)
    batch = ROOT / 'build' / 'build-m5-sim.bat'
    content = '\r\n'.join([
        '@echo off',
        'call "%s" x86 %s >nul' % (VCVARS, SDK_VERSION),
        'cl /nologo /W4 /WX /O2 /Fobuild\\obj\\ /Isrc\\game src\\game\\m5_sim.c src\\game\\m5_career.c src\\game\\m5_race.c src\\game\\m5_track.c src\\game\\m5_pcx.c src\\game\\m5_ui.c tests\\native\\m5_sim_test.c /link /OUT:build\\m5-sim-test.exe || exit /b 1',
        'exit /b 0',
        ''
    ])
    batch.write_text(content, encoding='ascii')
    result = subprocess.run(['cmd.exe', '/c', str(batch)], cwd=ROOT, capture_output=True, text=True)
    (ROOT / 'build' / 'build-m5-sim.log').write_text(result.stdout + result.stderr, encoding='utf-8')
    if result.returncode:
        raise SystemExit('Build failed; inspect build/build-m5-sim.log')
    print('Built build/m5-sim-test.exe')


if __name__ == '__main__':
    main()
