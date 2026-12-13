"""Boot loader integration test: the reconstructed startup chain must pass CD
validation and load the documented interface preload table from the supplied
GPM2 installation."""
import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
BOOT_EXE = ROOT / "build" / "gpm2-boot.exe"
ASSET_ROOT = ROOT / "GPM2"
REPORT = ROOT / "build" / "selftest-report.txt"


@pytest.fixture()
def report():
    if not BOOT_EXE.is_file():
        build = subprocess.run(
            [sys.executable, "tools/build_boot.py"], cwd=ROOT, capture_output=True, text=True
        )
        assert build.returncode == 0, build.stdout + build.stderr
    if not ASSET_ROOT.is_dir():
        pytest.skip("supplied GPM2 asset directory not present")
    REPORT.unlink(missing_ok=True)
    result = subprocess.run(
        [str(BOOT_EXE), "--selftest", str(ASSET_ROOT), str(REPORT)],
        cwd=ROOT,
        capture_output=True,
    )
    assert REPORT.is_file(), "selftest wrote no report"
    lines = {}
    preloads = {}
    for line in REPORT.read_text().splitlines():
        parts = line.split()
        if parts[0] == "preload":
            preloads[parts[1]] = (int(parts[2]), int(parts[3]))
        else:
            lines[parts[0]] = parts[1] if len(parts) > 1 else ""
    return {"scalars": lines, "preloads": preloads, "exit_code": result.returncode}


def test_cd_validation_passes_through_wav_probe(report):
    """clear.bat is absent from the supplied installation, so validation must
    succeed through the genuine wal\\igN_m.wav two-byte probe path."""
    assert report["scalars"]["clear_bat_bypass"] == "0"
    assert report["scalars"]["cd_validation"] == "1"


def test_all_interface_assets_load(report):
    """Every preload entry except gpm.pal must open successfully. gpm.pal is
    documented as absent from the local English installation."""
    assert len(report["preloads"]) == 19
    for filename, (requested, open_ok) in report["preloads"].items():
        if filename == "gpm.pal":
            assert open_ok == 0, "gpm.pal unexpectedly present"
        else:
            assert open_ok == 1, f"{filename} failed to open"
    assert report["scalars"]["missing"] == "1"


def test_requested_byte_counts_match_documented_table(report):
    expected = {
        "gpm.pal": 0x300,
        "menubox.edy": 0xC00,
        "panel.edy": 0x5C00,
        "panel8.edy": 0x480,
        "panel16.edy": 0x600,
        "panel20.edy": 0x960,
        "thinfont.edy": 0x6780,
        "mini_std.edy": 0x960,
        "red_over.edy": 0x14A0,
        "genlarge.edy": 0xCE40,
        "fontgsm.edy": 0xE000,
        "hexhots.edy": 0x5400,
        "mc_mono.edy": 0xF04C,
        "mc_color.edy": 0xF04C,
        "mc_mono2.edy": 0xF04C,
        "mc_colo2.edy": 0xF04C,
        "fontglg.edy": 0xE000,
        "font15.edy": 0xE000,
        "letter2.edy": 0xE000,
    }
    for filename, requested in expected.items():
        assert report["preloads"][filename][0] == requested, filename


def test_title_screen_decodes_and_matches_pinned_checksum(report):
    """The boot title-screen pipeline — fallback-path open, RLE decode into
     the framebuffer, palette reversal to BGR0 — must produce exactly the
     pinned framebuffer content."""
    assert report["scalars"]["screen_decode"] == "1"
    assert report["scalars"]["palette_valid"] == "1"
    assert report["scalars"]["framebuffer_checksum"] == "3992870173"
