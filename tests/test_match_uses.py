import unittest
from pathlib import Path

from tools import match_uses

ROOT = Path(__file__).resolve().parents[1]


class Uses(unittest.TestCase):
    def test_declarations_are_left_out_and_context_is_joined(self):
        lines = ["extern int DAT_00680f80;", "int FUN_00401000();", "{", "    a = 1;", "    DAT_00680f80 = a;", "    b = 2;", "}"]
        self.assertEqual(match_uses.uses(lines, "DAT_00680f80", 1), [[3, 4, 5]])
        self.assertEqual(match_uses.uses(lines, "FUN_00401000", 1), [])

    def test_uses_far_apart_are_separate_groups(self):
        lines = ["    _x = 1;", "    ;", "    ;", "    x = 2;"]
        self.assertEqual(match_uses.uses(lines, "x", 0), [[0], [3]])

    def test_rank_leaves_out_names_and_tables(self):
        texts = {"a": "DAT_00000010 DAT_00000020 DAT_00000030 FUN_00000040", "b": "_DAT_00000030 DAT_00000010"}
        self.assertEqual(match_uses.rank(texts, {0x10}, [(0x20, 0x28)]), [(2, "DAT_00000030"), (1, "FUN_00000040")])

    def test_unknown_string_numbers_are_marked(self):
        self.assertIn('<<"?">>', match_uses.annotated("LoadStringA(app_instance, 0x1a90, text_buffer, 0xff);", {}))

    def test_string_numbers_inside_a_call_are_read_too(self):
        line = match_uses.annotated("    show_message(1, load_text(7), load_title(0x12ef), 0);", {7: "Sure?", 0x12ef: "Quit"})
        self.assertIn("Sure?", line)
        self.assertIn("Quit", line)

    @unittest.skipUnless((ROOT / "GPM2" / "GPM2.EXE").exists(), "needs the oracle")
    def test_string_table_of_the_oracle(self):
        strings = match_uses.string_table((ROOT / "GPM2" / "GPM2.EXE").read_bytes())
        self.assertEqual((strings[0x1A90], strings[0x1A91]), ("Straights:", "Corners:"))


if __name__ == "__main__":
    unittest.main()
