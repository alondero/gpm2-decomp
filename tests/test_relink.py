"""Regression tests for the oracle-order Visual C++ 2.0 relink harness."""
import json
from pathlib import Path
from types import SimpleNamespace

import pytest

from tools import match, relink
from tools.pe_inventory import PEImage

ROOT = Path(__file__).resolve().parents[1]


def test_coff_writer_roundtrip(tmp_path):
    output = tmp_path / "roundtrip.obj"
    sections = [{
        "name": ".text",
        "data": bytes.fromhex("558beca100000000c3"),
        "size": 9,
        "flags": relink.TEXT_FLAGS,
        "relocations": [(4, 2, relink.REL_DIR32)],
    }]
    symbols = [
        {"name": ".text", "value": 0, "section": 1, "type": 0, "storage": 3},
        {"name": "_FUN_00401000", "value": 0, "section": 1, "type": 0x20, "storage": 2},
        {"name": "_DAT_00715004", "value": 0, "section": 0, "type": 0, "storage": 2},
    ]
    relink.write_coff(output, sections, symbols)
    parsed = relink.read_coff(output)
    assert parsed["sections"][0]["data"] == sections[0]["data"]
    assert parsed["sections"][0]["relocations"] == [(4, 2, relink.REL_DIR32)]
    assert [entry["name"] for entry in parsed["symbols"]] == [entry["name"] for entry in symbols]


def test_tail_text_is_packed_without_being_a_comdat():
    # Import-library thunks use two-byte alignment and no function padding.
    # They are COMDATs in real import libraries, but a COMDAT section symbol
    # needs an auxiliary record; the generated tail object must not set that bit.
    assert relink.THUNK_TEXT_FLAGS & 0x00200000
    assert not relink.THUNK_TEXT_FLAGS & 0x00001000


def test_import_names_are_canonicalised_to_period_library_symbols():
    oracle = SimpleNamespace(
        import_names={0x007208F0: "GetDC"},
        thunk_names={0x00539852: "GetDC"},
        section_name=lambda va: ".idata" if 0x00720000 <= va < 0x00722000 else ".text",
    )
    imp = {"GetDC": "__imp__GetDC@4"}
    direct = {"GetDC": "_GetDC@4", "DdeClientTransaction": "_DdeClientTransaction@32"}
    assert relink.normalize_external("_DAT_007208f0", oracle, imp, direct) == "__imp__GetDC@4"
    assert relink.normalize_external("_FUN_00539852@4", oracle, imp, direct) == "_GetDC@4"
    assert relink.normalize_external("_DdeClientTransaction", oracle, imp, direct) == "_DdeClientTransaction@32"
    assert relink.normalize_external("_DAT_00720510", oracle, imp, direct) == "__imp__DirectPlayCreate"


def relink_prerequisites():
    if not (match.ORACLE.is_file() and relink.linker_path().is_file()):
        return False
    try:
        relink.exact_source_selection(match.Session())
    except RuntimeError:
        return False
    return True


@pytest.mark.skipif(not relink_prerequisites(), reason="oracle, MSVC 2.0 linker, or a source for some function missing")
def test_oracle_order_relink_reproduces_the_whole_text_section():
    assert relink.main(["--strict"]) == 0
    report = json.loads((ROOT / "build" / "relink" / "report.json").read_text(encoding="utf-8"))
    comparison = report["text_comparison"]
    assert comparison["different_bytes"] == 0
    assert comparison["game_range_different_bytes"] == 0
    assert comparison["different_data_bytes"] == 0
    assert comparison["different_idata_bytes"] == 0
    # Only the C runtime and one picture still come from the oracle; this number may only fall.
    assert report["data_object"]["bytes"]["missing"] == 0
    sections = {entry["name"]: entry for entry in comparison["sections"]}
    assert (sections[".text"]["va"], sections[".text"]["virtual_size"]) == (0x00401000, 0x13CB4A)
    assert (sections[".bss"]["va"], sections[".bss"]["virtual_size"]) == (0x0053E000, 0x1D5E88)
    assert (sections[".rdata"]["va"], sections[".rdata"]["virtual_size"]) == (0x00714000, 0x150)
    assert (sections[".data"]["va"], sections[".data"]["virtual_size"]) == (0x00715000, 0xAA60)
    assert (sections[".idata"]["va"], sections[".idata"]["virtual_size"]) == (0x00720000, 0x1828)
    rebuilt = PEImage(ROOT / "build" / "relink" / "gpm2-relink.exe")
    assert rebuilt.entry_va == 0x00539D08

    def section_bytes(image, name):
        section = next(entry for entry in image.sections if entry["name"] == name)
        return image.data[section["raw_offset"]:section["raw_offset"] + section["virtual_size"]]

    assert section_bytes(rebuilt, ".idata") == section_bytes(PEImage(match.ORACLE), ".idata")
    response = (ROOT / "build" / "relink" / "link.rsp").read_text(encoding="utf-8")
    inputs = [line.lower() for line in response.splitlines() if line]
    assert not any(line.endswith("idata.obj") for line in inputs)
    for library in ("user32.lib", "winmm.lib", "kernel32.lib", "comdlg32.lib", "wing32.lib",
                    "shell32.lib", "msvcrt.lib", "gdi32.lib", "dplayx.lib"):
        assert any(line.endswith(library) for line in inputs)
    log = (ROOT / "build" / "relink" / "link.log").read_text(encoding="utf-8")
    assert "unresolved external" not in log
    assert "INTERNAL ERROR" not in log
