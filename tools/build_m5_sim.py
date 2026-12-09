import argparse
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VCVARS = Path(r'C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat')
SDK_VERSION = '10.0.18362.0'


def main():
    parser = argparse.ArgumentParser(description='Build the faithful M5 simulation core and its native test.')
    parser.parse_args()
    if not VCVARS.is_file():
        raise SystemExit('MSVC vcvarsall.bat not found: %s' % VCVARS)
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
