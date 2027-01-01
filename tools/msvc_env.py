"""Locate Visual Studio x86 build tools and run Win32 test binaries on Windows or Wine."""
import os
import shutil
import subprocess
from pathlib import Path

VSWHERE = Path(os.environ.get("ProgramFiles(x86)", r"C:\Program Files (x86)")) / (
    "Microsoft Visual Studio/Installer/vswhere.exe"
)
FALLBACK_VCVARS = (
    Path(r"C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvarsall.bat"),
    Path(r"C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvarsall.bat"),
    Path(r"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat"),
    Path(r"C:\Program Files\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat"),
    Path(r"C:\Program Files (x86)\Microsoft Visual Studio\2019\Enterprise\VC\Auxiliary\Build\vcvarsall.bat"),
    Path(r"C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\VC\Auxiliary\Build\vcvarsall.bat"),
    Path(r"C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat"),
    Path(r"C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvarsall.bat"),
)


def find_vcvars():
    """Return the path to vcvarsall.bat for an installed Visual Studio with x86 C++ tools, or None."""
    if os.name != "nt":
        return None
    if VSWHERE.is_file():
        result = subprocess.run(
            [
                str(VSWHERE),
                "-latest",
                "-products",
                "*",
                "-requires",
                "Microsoft.VisualStudio.Component.VC.Tools.x86.x64",
                "-property",
                "installationPath",
            ],
            capture_output=True,
            text=True,
        )
        install = result.stdout.strip()
        if result.returncode == 0 and install:
            candidate = Path(install) / "VC" / "Auxiliary" / "Build" / "vcvarsall.bat"
            if candidate.is_file():
                return candidate
    for candidate in FALLBACK_VCVARS:
        if candidate.is_file():
            return candidate
    return None


def find_windows_sdk():
    """Return the newest installed Windows 10/11 SDK with 32-bit x86 libraries, or '' to use VS's default."""
    if os.name != "nt":
        return ""
    libraries = Path(os.environ.get("ProgramFiles(x86)", r"C:\Program Files (x86)")) / "Windows Kits/10/Lib"
    if not libraries.is_dir():
        return ""
    needed = ("ucrt/x86/ucrtd.lib", "um/x86/user32.lib")
    complete = [
        folder.name
        for folder in libraries.glob("10.*")
        if all((folder / name).is_file() for name in needed)
    ]
    if not complete:
        return ""
    return max(complete, key=lambda name: [int(part) for part in name.split(".")])


def vcvars_call(vcvars):
    """Return the batch line that initialises the x86 MSVC build environment."""
    sdk = find_windows_sdk()
    if sdk:
        return 'call "%s" x86 %s >nul' % (vcvars, sdk)
    return 'call "%s" x86 >nul' % vcvars


def win32_command(executable, *args):
    """Command list to execute a 32-bit Windows binary natively on Windows or through Wine on POSIX."""
    if os.name == "nt":
        return [str(executable), *args]
    wine = shutil.which("wine")
    if wine:
        return [wine, str(executable), *args]
    return [str(executable), *args]


def win32_env():
    """Environment for running a Win32 test binary (strips TMPDIR and silences Wine logs on POSIX)."""
    env = dict(os.environ)
    if os.name != "nt":
        env.pop("TMPDIR", None)
        env.setdefault("WINEDEBUG", "-all")
        env.setdefault("WINEDLLOVERRIDES", "mscoree,mshtml=")
    return env
