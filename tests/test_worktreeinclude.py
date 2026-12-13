import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MANIFEST = ROOT / '.worktreeinclude'


def manifest_entries():
    entries = []
    for line in MANIFEST.read_text(encoding='utf-8').splitlines():
        entry = line.strip()
        if entry and not entry.startswith('#'):
            entries.append(entry)
    return entries


class WorktreeIncludeTests(unittest.TestCase):
    def test_required_static_recovery_inputs_are_listed(self):
        entries = manifest_entries()
        self.assertIn('GPM2/GPM2.EXE', entries)
        self.assertIn('GPM2/SYSTEM', entries)
        self.assertIn('GPM2/DEFAULTS.GPS', entries)
        self.assertIn('GPM2/TRACKS', entries)
        self.assertIn('CLAUDE.local.md', entries)
        self.assertIn('analysis/ghidra/baseline-initial', entries)

    def test_listed_paths_exist_in_hydrated_workspace(self):
        missing = [entry for entry in manifest_entries() if not (ROOT / entry).exists()]
        if missing and not (ROOT / 'GPM2' / 'GPM2.EXE').exists():
            self.skipTest('local oracle and hydrated reverse-engineering inputs not present')
        self.assertEqual(missing, [])

    def test_full_game_asset_tree_is_not_listed(self):
        self.assertNotIn('GPM2', manifest_entries())
        self.assertNotIn('GPM2/', manifest_entries())


if __name__ == '__main__':
    unittest.main()
