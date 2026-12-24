"""Regression tests for the oracle-order Visual C++ 2.0 relink harness."""
import json
from pathlib import Path
from types import SimpleNamespace

import pytest

from tools import link_inputs, match, relink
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


def test_library_members_are_numbered_by_their_place_in_the_import_table():
    ranks = {("A.dll", "Second"): 0, ("A.dll", "First"): 1, ("A.dll", None): 2, ("B.dll", "Other"): 3, ("B.dll", None): 4,
             ("DPLAYX.dll", "Ordinal_1"): 5, ("DPLAYX.dll", None): 6}
    assert link_inputs.member_rank(["_First@4", "__imp__First@4"], "A.dll", ranks) == 1
    assert link_inputs.member_rank(["\x7fA_NULL_THUNK_DATA"], "A.dll", ranks) == 2
    # The descriptor finds its tables by the member name of the first entry.
    assert link_inputs.member_rank(["B_IMPORT_DESCRIPTOR"], "B.dll", ranks) == 3
    assert link_inputs.member_rank(["__imp__DirectPlayCreate"], "DPLAYX.dll", ranks) == 5
    assert link_inputs.member_rank(["__imp__Unused@8"], "A.dll", ranks) is None
    assert link_inputs.member_rank(["NULL_IMPORT_DESCRIPTOR"], "A.dll", ranks) is None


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
def test_the_relinked_program_is_the_original():
    """Every section, and no input that hides copied bytes."""
    assert relink.main(["--strict"]) == 0
    folder = ROOT / "build" / "relink"
    sections = json.loads((folder / "report.json").read_text(encoding="utf-8"))["sections"]
    assert {name: item["different"] for name, item in sections.items()} == dict.fromkeys(
        (".text", ".bss", ".rdata", ".data", ".idata", ".edata", ".rsrc", ".reloc", "entry"), 0)
    assert (sections[".text"]["va"], sections[".text"]["size"]) == (0x00401000, 0x13CB4A)
    assert (sections[".bss"]["va"], sections[".bss"]["size"]) == (0x0053E000, 0x1D5E88)
    assert (sections[".data"]["va"], sections[".data"]["size"]) == (0x00715000, 0xAA60)
    response = (folder / "link.rsp").read_text(encoding="utf-8").lower()
    assert "/force" not in response
    assert "tail.obj" not in response and "imports.obj" not in response
    log = (folder / "link.log").read_text(encoding="utf-8")
    assert "error" not in log and "INTERNAL" not in log


@pytest.mark.skipif(not match.ORACLE.is_file(), reason="oracle missing")
def test_the_comparison_sees_one_changed_byte(tmp_path):
    image = PEImage(match.ORACLE)
    data = bytearray(match.ORACLE.read_bytes())
    data[image.rva_to_offset(0x00715100 - image.image_base)] ^= 1
    changed = tmp_path / "changed.exe"
    changed.write_bytes(data)
    result = relink.compare_images(match.ORACLE, changed)
    assert {name: item["different"] for name, item in result.items() if item["different"]} == {".data": 1}
    assert result[".data"]["first"] == 0x00715100
