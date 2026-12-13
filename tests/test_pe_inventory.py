import unittest
from pathlib import Path

from tools.pe_inventory import PEImage

ROOT = Path(__file__).resolve().parents[1]
EXE = ROOT / 'GPM2' / 'GPM2.EXE'

@unittest.skipUnless(EXE.is_file(), "oracle executable not present")
class PEInventoryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.image = PEImage(EXE)

    def test_identity_and_entrypoint(self):
        self.assertEqual(self.image.image_base, 0x400000)
        self.assertEqual(self.image.entry_rva, 0x139D08)
        self.assertEqual(self.image.entry_va, 0x539D08)
        self.assertEqual(self.image.section_count, 8)

    def test_imports_include_wing32_and_directplay(self):
        imports = {item['dll'].lower(): item for item in self.image.imports()}
        self.assertIn('wing32.dll', imports)
        self.assertIn('dplayx.dll', imports)
        self.assertIn('msvcrt20.dll', imports)
        wing_imports = {entry.get('name') for entry in imports['wing32.dll']['entries']}
        self.assertIn('WinGCreateDC', wing_imports)
        self.assertIn('WinGBitBlt', wing_imports)

    def test_debug_directory_recovers_original_names(self):
        entries = {entry['type_name']: entry for entry in self.image.debug_entries()}
        self.assertEqual(entries['MISC']['misc']['executable_name'], 'Gpm32.exe')
        self.assertEqual(entries['CODEVIEW']['codeview']['pdb_path'], r'C:\GPM2\WinDebug\GPM32.pdb')
        self.assertEqual(entries['FPO']['fpo']['records'], 95)

    def test_resources_and_string_table(self):
        resources = self.image.resource_summary()
        self.assertEqual(len(resources), 336)
        strings = self.image.resource_strings()
        self.assertEqual(len(strings), 2902)
        by_id = {row['id']: row['value'] for row in strings}
        self.assertEqual(by_id[1], 'PUT IT RIGHT')
        self.assertEqual(by_id[3], 'THE DRIVER')

    def test_relocation_seeded_discovery_and_classification(self):
        self.assertEqual(len(self.image.relocations()), 52954)
        result = self.image.discover_code_entries()
        self.assertEqual(len(result['import_thunks']), 259)
        self.assertEqual(len(result['direct_called_functions']), 1650)
        self.assertEqual(len(result['reloc_only_callbacks']), 418)
        self.assertEqual(len(result['dead_scan_candidates']), 206)
        functions_tsv = ROOT / 'analysis' / 'ghidra' / 'baseline-initial' / 'exports' / 'functions.tsv'
        if functions_tsv.exists():
            ghidra_functions = []
            for line in functions_tsv.read_text(encoding='utf-8').splitlines()[1:]:
                column = line.split('\t')[0]
                if column:
                    ghidra_functions.append(int(column, 16))
            comparison = self.image.discover_code_entries(ghidra_functions)['ghidra_comparison']
            self.assertEqual(len(comparison['thunks_missing_from_ghidra']), 149)
            self.assertEqual(comparison['prologues_missing_from_ghidra'], [])

if __name__ == '__main__':
    unittest.main()
