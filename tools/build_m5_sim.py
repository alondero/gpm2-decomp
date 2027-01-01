import argparse
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT / 'tools') not in sys.path:
    sys.path.insert(0, str(ROOT / 'tools'))
from msvc_env import find_vcvars, vcvars_call  # noqa: E402

M5_SOURCES = [
    'src/game/m5_sim.c', 'src/game/m5_career.c', 'src/game/m5_race.c', 'src/game/m5_track.c',
    'src/game/m5_pcx.c', 'src/game/m5_ui.c', 'tests/native/m5_sim_test.c',
]


def build_with_mingw():
    compiler = shutil.which('i686-w64-mingw32-gcc')
    if compiler is None:
        return False
    (ROOT / 'build').mkdir(exist_ok=True)
    # Keep test boundaries intact: the fully inlined O2 build of this generated
    # monolithic harness crashes under MinGW/Wine.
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
    vcvars = find_vcvars()
    if vcvars is None:
        if build_with_mingw():
            return
        raise SystemExit('Visual Studio C++ x86 build tools not found and i686-w64-mingw32-gcc is not installed')
    (ROOT / 'build' / 'obj').mkdir(parents=True, exist_ok=True)
    batch = ROOT / 'build' / 'build-m5-sim.bat'
    content = '\r\n'.join([
        '@echo off',
        vcvars_call(vcvars),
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
