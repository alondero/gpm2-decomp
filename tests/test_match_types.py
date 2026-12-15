"""Tests for the type ledger in tools/match_types.py."""
from types import SimpleNamespace

from tools import match, match_types


def write(directory, name, stamp, body):
    path = directory / name
    path.write_text("// MATCH: %s\n%s" % (stamp, body), encoding="utf-8")
    return path


def test_collect_reads_exact_files_and_normalises_ghidra_aliases(tmp_path):
    paths = [
        write(tmp_path, "fn_a.c", "exact", "extern uint DAT_006f7348;\nextern byte DAT_006dace0[];\n"),
        write(tmp_path, "fn_b.c", "exact", "extern int DAT_006f7348;\n"),
        write(tmp_path, "fn_c.c", "partial (masked 90.0%, 3 differ)", "extern short DAT_006f7348;\n"),
    ]
    ledger = match_types.collect(paths)
    assert dict(ledger["DAT_006f7348"]) == {"unsigned int": ["fn_a.c"], "int": ["fn_b.c"]}
    assert dict(ledger["DAT_006dace0"]) == {"unsigned char[]": ["fn_a.c"]}


def test_classify_separates_signedness_arrays_and_widths():
    assert match_types.classify({"int": ["a"]}) == "consistent"
    assert match_types.classify({"int": ["a"], "unsigned int": ["b"]}) == "sign-conflict"
    assert match_types.classify({"char": ["a"], "char[]": ["b"]}) == "array-vs-scalar"
    assert match_types.classify({"short": ["a"], "int": ["b"]}) == "width-conflict"


def test_flipped_source_changes_only_the_named_declaration():
    source = "extern unsigned int DAT_006f7348;\nextern unsigned char DAT_006dace0[];\nint x;\n"
    assert match_types.flipped_source(source, "DAT_006f7348", "int") == (
        "extern int DAT_006f7348;\nextern unsigned char DAT_006dace0[];\nint x;\n")
    assert match_types.flipped_source(source, "DAT_006dace0", "char[]") == (
        "extern unsigned int DAT_006f7348;\nextern char DAT_006dace0[];\nint x;\n")


def test_prove_marks_a_sign_conflict_proven_when_minority_files_stay_exact(tmp_path, monkeypatch):
    monkeypatch.setattr(match, "SRC", tmp_path / "src")
    monkeypatch.setattr(match, "OUT", tmp_path / "out")
    (tmp_path / "src").mkdir()
    for name, body in (("fn_a.c", "extern int DAT_00000001;\n"), ("fn_b.c", "extern int DAT_00000001;\n"),
                       ("fn_c.c", "extern unsigned int DAT_00000001;\nextern char DAT_00000002;\n"),
                       ("fn_d.c", "extern unsigned char DAT_00000002;\n"), ("fn_e.c", "extern unsigned char DAT_00000002;\n")):
        write(tmp_path / "src", name, "exact", body)
    ledger = match_types.collect(sorted((tmp_path / "src").glob("*.c")))

    def evaluate(paths, cache="obj"):
        # fn_c.c stays exact when DAT_00000001 becomes int, but not when DAT_00000002 becomes unsigned char.
        report = {}
        for path in paths:
            text = path.read_text(encoding="utf-8")
            exact = "extern unsigned char DAT_00000002" not in text or "DAT_00000001" not in text
            report[path] = {"error": None, "functions": [{"exact": exact}]}
        return "original", "fake", report

    needs, checked = match_types.prove(SimpleNamespace(evaluate_sources=evaluate), ledger, log=lambda *_: None)
    table = {row[0]: row for row in match_types.rows(ledger, needs, checked)}
    assert table["DAT_00000001"][1:3] == ("int", "proven")
    assert table["DAT_00000002"][1:3] == ("unsigned char", "sign-conflict")
    assert table["DAT_00000002"][5] == "fn_c.c"
