import json
from io import StringIO
import re

import pytest

from tools import gpm2_progress as atlas


def test_export_keeps_only_inventory_metadata():
    inventory = atlas.read_inventory(StringIO(
        "entry_va\tname\tbody_bytes\tsignature\n"
        "00402000\tORIGINAL_NAME\t0\tORIGINAL_SIGNATURE\n"
        "00401000\tOTHER_NAME\t42\tOTHER_SIGNATURE\n"
    ))
    html = atlas.render({"inventory": list(inventory.items()), "label": "</script><script>bad()</script>"}, "../../")
    payload = re.search(r'<script id="atlas-data" type="application/json">(.*?)</script>', html)[1]
    assert json.loads(payload) == {
        "inventory": [["00401000", 42], ["00402000", 0]],
        "label": "</script><script>bad()</script>", "repo_prefix": "../../",
    }
    assert "<" not in payload
    assert "ORIGINAL_NAME" not in html
    assert "ORIGINAL_SIGNATURE" not in html


def test_progress_atlas_displays_evidence_percentage():
    html = atlas.render({"inventory": [["00401000", 42]], "evidence": {"00401000": {}}}, "../../")
    assert "const evidenceCount" in html
    assert "evidenceCount / inventory.length * 100" in html
    assert "evidencePercent.toFixed(1)" in html


def test_duplicate_inventory_entry_is_rejected():
    with pytest.raises(ValueError, match="duplicate function"):
        atlas.read_inventory(StringIO("entry_va\tbody_bytes\n00401000\t40\n00401000\t42\n"))


def test_check_counts_follow_suite_entry_points():
    pins = """
def test_unrelated(): pass
class CommunityClaimEvidenceTests:
    def test_first(self): pass
    def helper(self): pass
"""
    native = """
static void test_live(void) {
    run_fixture();
}
static void test_unused(void) {
    run_other_fixture();
}
int main(void) {
    test_live();
    test_live();
    return 0;
}
"""
    assert atlas.byte_tests(pins) == {"test_first"}
    assert set(atlas.native_tests(native)) == {"test_live"}
    compact = native.replace("static void test_live(void) {", "static void test_live(void){", 1)
    assert set(atlas.native_tests(compact)) == {"test_live"}


def test_implementation_definition_pattern_accepts_pointer_return_types():
    pattern = atlas.implementation_definition_pattern("gpm2_race_driver_surname")
    assert re.search(
        pattern,
        "const char *gpm2_race_driver_surname(const char *name) {\n"
        "    return name;\n"
        "}\n",
        re.M,
    )


def test_implementation_definition_lookup_rejects_prototypes_and_calls():
    source = """
int32_t gpm2_example(const void *in, void *out);
static int32_t helper(void) {
    return gpm2_example(in, out);
}
int32_t gpm2_example(const void *in, void *out) {
    return in != out;
}
"""
    assert atlas.implementation_defines_symbol(source, "gpm2_example")
    assert not atlas.implementation_defines_symbol(source, "gpm2_missing")


def test_implementation_definition_lookup_scales_with_large_sources():
    source = "\n".join(f"static int filler_{index}(void) {{ return {index}; }}" for index in range(2000))
    source += "\nint32_t gpm2_target(int value) { return value; }\n"
    assert atlas.implementation_defines_symbol(source, "gpm2_target")
