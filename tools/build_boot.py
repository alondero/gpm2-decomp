import argparse
import shutil
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
VCVARS = Path(r'C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat')
SDK_VERSION = '10.0.18362.0'
GAME_SOURCES = [
    'src/game/m2_boot.c', 'src/game/m2_startup.c', 'src/game/m2_platform_win32.c',
    'src/game/m3_loader.c', 'src/game/m2_render.c', 'src/game/m2_input.c',
    'src/game/m5_sim.c', 'src/game/m5_career.c', 'src/game/m5_race.c', 'src/game/m5_track.c',
    'src/game/m5_pcx.c', 'src/game/m5_ui.c',
]


def build_with_mingw():
    compiler = shutil.which('i686-w64-mingw32-gcc')
    if compiler is None:
        return False
    (ROOT / 'build').mkdir(exist_ok=True)
    command = [
        compiler, '-w', '-O2', '-Isrc/game', *GAME_SOURCES,
        '-o', 'build/gpm2-boot.exe', '-mwindows', '-luser32', '-lgdi32', '-lkernel32',
    ]
    result = subprocess.run(command, cwd=ROOT, capture_output=True, text=True)
    (ROOT / 'build' / 'build-boot.log').write_text(result.stdout + result.stderr, encoding='utf-8')
    if result.returncode:
        raise SystemExit('Build failed; inspect build/build-boot.log')
    print('Built build/gpm2-boot.exe with MinGW-w64')
    return True


def main():
    parser = argparse.ArgumentParser(description='Build the bootable faithful game shell.')
    parser.parse_args()
    if not VCVARS.is_file():
        if build_with_mingw():
            return
        raise SystemExit('MSVC vcvarsall.bat not found: %s; i686-w64-mingw32-gcc is not installed' % VCVARS)
    (ROOT / 'build' / 'obj').mkdir(parents=True, exist_ok=True)
    batch = ROOT / 'build' / 'build-boot.bat'
    content = '\r\n'.join([
        '@echo off',
        'call "%s" x86 %s >nul' % (VCVARS, SDK_VERSION),
        'cl /nologo /W4 /WX /O2 /Fobuild\\obj\\ /Isrc\\game'
        ' src\\game\\m2_boot.c src\\game\\m2_startup.c src\\game\\m2_platform_win32.c src\\game\\m3_loader.c src\\game\\m2_render.c src\\game\\m2_input.c'
        ' src\\game\\m5_sim.c src\\game\\m5_career.c src\\game\\m5_race.c src\\game\\m5_track.c'
        ' src\\game\\m5_pcx.c src\\game\\m5_ui.c'
        ' /link /SUBSYSTEM:WINDOWS user32.lib gdi32.lib kernel32.lib /OUT:build\\gpm2-boot.exe || exit /b 1',
        'exit /b 0',
        ''
    ])
    batch.write_text(content, encoding='ascii')
    result = subprocess.run(['cmd.exe', '/c', str(batch)], cwd=ROOT, capture_output=True, text=True)
    (ROOT / 'build' / 'build-boot.log').write_text(result.stdout + result.stderr, encoding='utf-8')
    if result.returncode:
        raise SystemExit('Build failed; inspect build/build-boot.log')
    print('Built build/gpm2-boot.exe')


if __name__ == '__main__':
    main()
