import unittest
from pathlib import Path

from tools.pe_inventory import PEImage

ROOT = Path(__file__).resolve().parents[1]
EXE = ROOT / "GPM2" / "GPM2.EXE"
IMAGE_BASE = 0x400000
TEXT_RVA = 0x1000
TEXT_RAW_OFFSET = 0x400
DATA_RVA = 0x315000
DATA_RAW_OFFSET = 0x13D200


def text_file_offset(va):
    return (va - IMAGE_BASE) - TEXT_RVA + TEXT_RAW_OFFSET


def text_va(file_offset):
    return IMAGE_BASE + (file_offset - TEXT_RAW_OFFSET) + TEXT_RVA


def data_file_offset(va):
    return (va - IMAGE_BASE) - DATA_RVA + DATA_RAW_OFFSET


class CommunityClaimEvidenceTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.data = EXE.read_bytes()

    def assert_bytes_at_va(self, va, expected):
        offset = text_file_offset(va)
        actual = self.data[offset:offset + len(expected)]
        self.assertEqual(actual, expected, f"at VA {va:08x} / file offset {offset:x}")

    def test_107_percent_divisor_patch_location(self):
        self.assertEqual(self.data[0xAA1DC], 0x64)
        self.assertEqual(text_va(0xAA1DC), 0x004AADDC)
        self.assert_bytes_at_va(0x004AADDB, bytes.fromhex("b9 64 00 00 00"))

    def test_spin_threshold_patch_location(self):
        self.assertEqual(self.data[0x9B41D], 0x50)
        self.assertEqual(text_va(0x9B41D), 0x0049C01D)
        self.assert_bytes_at_va(0x0049C01B, bytes.fromhex("83 f8 50"))

    def test_financial_rollover_season_patch_location(self):
        self.assertEqual(self.data[0xC330A], 0x0A)
        self.assertEqual(text_va(0xC330A), 0x004C3F0A)
        self.assert_bytes_at_va(0x004C3F08, bytes.fromhex("83 f8 0a"))

    def test_manager_career_check_is_a_separate_duplicate_check(self):
        self.assert_bytes_at_va(0x004D2167, bytes.fromhex("83 f8 0a"))

    def test_retirement_team_and_flag_writes(self):
        self.assert_bytes_at_va(0x004BE5F6, bytes.fromhex("c6 80 21 db 6a 00 0e"))
        self.assert_bytes_at_va(0x004BE714, bytes.fromhex("c6 80 8e db 6a 00 01"))

    def test_season_end_points_and_race_count_evidence(self):
        self.assert_bytes_at_va(0x004BE3FE, bytes.fromhex("83 f8 0d"))
        self.assert_bytes_at_va(0x004C5ECD, bytes.fromhex("fe 80 52 db 6a 00"))

    def test_emergency_seat_filler_reads_retired_flag(self):
        self.assert_bytes_at_va(0x004CC9C0, bytes.fromhex("8a 80 8e db 6a 00"))

    def test_result_count_read_and_result_record_layout(self):
        self.assert_bytes_at_va(0x004C5CE8, bytes.fromhex("0f bf 05 bc ce 69 00"))
        self.assert_bytes_at_va(0x004C5D1B, bytes.fromhex("0f bf 84 08 b0 cb 69 00"))
        self.assertEqual(0x0069CEBC - 0x0069CBB0, 30 * 0x1A)
        self.assertEqual(0x30E, 30 * 0x1A + 2)

    def test_season_end_copies_and_resets_race_result_count(self):
        self.assert_bytes_at_va(0x004BE901, bytes.fromhex("8a 80 52 db 6a 00"))
        self.assert_bytes_at_va(0x004BE919, bytes.fromhex("88 81 51 db 6a 00"))
        self.assert_bytes_at_va(0x004BE931, bytes.fromhex("c6 80 52 db 6a 00 00"))

    def test_experience_like_attribute_and_random_skill_increment_bytes(self):
        self.assert_bytes_at_va(0x004BE419, bytes.fromhex("0f be 80 34 db 6a 00"))
        self.assert_bytes_at_va(0x004BE43B, bytes.fromhex("fe 80 34 db 6a 00"))
        self.assert_bytes_at_va(0x004BE492, bytes.fromhex("0f be 84 08 2b db 6a 00"))
        self.assert_bytes_at_va(0x004BE4BB, bytes.fromhex("fe 84 08 2b db 6a 00"))

    def test_retirement_replacement_uses_one_past_end_driver_index(self):
        self.assert_bytes_at_va(0x004BE6F8, bytes.fromhex("6a 4e"))
        self.assertEqual(0x006B1024 - 0x006ADB20, 78 * 0xAE)

    def test_emergency_filler_scratch_index_comparison(self):
        self.assert_bytes_at_va(0x004CC9F9, bytes.fromhex("83 7d fc 4e"))

    def test_result_table_count_is_capped_at_30_and_incremented(self):
        self.assert_bytes_at_va(0x00522D39, bytes.fromhex("0f bf 80 0c 03 00 00"))
        self.assert_bytes_at_va(0x00522D40, bytes.fromhex("83 f8 1e"))
        self.assert_bytes_at_va(0x00522D72, bytes.fromhex("66 ff 80 0c 03 00"))
        self.assert_bytes_at_va(0x0052301A, bytes.fromhex("66 ff 80 0c 03 00"))

    def test_race_finish_insertion_uses_lap_count_and_result_table(self):
        self.assert_bytes_at_va(0x004973F0, bytes.fromhex("fe 44 08 21"))
        self.assert_bytes_at_va(0x0049A0AA, bytes.fromhex("fe 4c 08 21"))
        self.assert_bytes_at_va(0x0049A118, bytes.fromhex("66 c7 44 08 06 87 00"))
        self.assert_bytes_at_va(0x0049A1C1, bytes.fromhex("68 b0 cb 69 00 e8 d5 8b 08 00"))

    def test_retired_race_cars_are_included_in_final_results(self):
        self.assert_bytes_at_va(0x004961EE, bytes.fromhex("83 c0 14"))
        self.assert_bytes_at_va(0x00496206, bytes.fromhex("88 84 11 14 05 00 00"))
        self.assert_bytes_at_va(0x0051004F, bytes.fromhex("83 f8 05"))
        self.assert_bytes_at_va(0x0051007C, bytes.fromhex("83 f8 19"))
        self.assert_bytes_at_va(0x0050F3F1, bytes.fromhex("68 b0 cb 69 00 e8 a5 39 01 00"))

    def test_season_end_attribute_growth_and_decay_offsets(self):
        self.assert_bytes_at_va(0x004BE2AC, bytes.fromhex("fe 80 2f db 6a 00"))
        self.assert_bytes_at_va(0x004BE30C, bytes.fromhex("fe 80 2c db 6a 00"))
        self.assert_bytes_at_va(0x004BE3DB, bytes.fromhex("fe 80 2c db 6a 00"))
        self.assert_bytes_at_va(0x004BE578, bytes.fromhex("fe 88 2c db 6a 00"))
        self.assert_bytes_at_va(0x004BE75E, bytes.fromhex("fe 88 2d db 6a 00"))
        self.assert_bytes_at_va(0x004BE797, bytes.fromhex("fe 88 2e db 6a 00"))
        self.assert_bytes_at_va(0x004BE7D0, bytes.fromhex("fe 88 32 db 6a 00"))
        self.assert_bytes_at_va(0x004BE809, bytes.fromhex("fe 88 2f db 6a 00"))

    def test_calendar_event_table_layout_and_reset(self):
        self.assertEqual(0xDC0, 80 * 0x2C)
        self.assertEqual(0x005CA180 + 0xDC0, 0x005CAF40)
        self.assert_bytes_at_va(0x004C3C16, bytes.fromhex("c6 05 08 a0 5c 00 00"))
        self.assert_bytes_at_va(0x004C3C1D, bytes.fromhex("c7 05 98 a0 5c 00 00 00 00 00"))
        self.assert_bytes_at_va(0x004C3C27, bytes.fromhex("c6 05 82 a1 5c 00 01"))

    def test_calendar_appenders_increment_build_and_final_counts(self):
        self.assert_bytes_at_va(0x004C3D19, bytes.fromhex("ff 05 98 a0 5c 00"))
        self.assert_bytes_at_va(0x004C3D1F, bytes.fromhex("fe 05 08 a0 5c 00"))
        self.assert_bytes_at_va(0x004CBC87, bytes.fromhex("ff 05 98 a0 5c 00"))
        self.assert_bytes_at_va(0x004CBC8D, bytes.fromhex("fe 05 08 a0 5c 00"))
        self.assert_bytes_at_va(0x004C3DCB, bytes.fromhex("a0 98 a0 5c 00"))
        self.assert_bytes_at_va(0x004C3DD0, bytes.fromhex("a2 08 a0 5c 00"))
        self.assert_bytes_at_va(0x004C3DDF, bytes.fromhex("c6 05 94 a0 5c 00 ff"))

    def test_calendar_serialization_uses_fixed_80_record_block(self):
        self.assert_bytes_at_va(0x004FE540, bytes.fromhex("68 c0 0d 00 00 68 80 a1 5c 00"))

    def test_season_rollover_has_explicit_season_10_status_check(self):
        self.assert_bytes_at_va(0x004BC122, bytes.fromhex("83 f8 0a"))
        self.assert_bytes_at_va(0x004BC15D, bytes.fromhex("c6 04 85 3b eb 69 00 05"))

    def test_team_balance_initialisation_and_adjustment_bytes(self):
        self.assertEqual(0x0069F4EC - 0x0069EB20, 0x9CC)
        self.assert_bytes_at_va(0x0042F82B, bytes.fromhex("c7 04 85 ec f4 69 00 00 2d 31 01"))
        self.assert_bytes_at_va(0x00407B3C, bytes.fromhex("01 04 8d ec f4 69 00"))
        self.assert_bytes_at_va(0x00407B07, bytes.fromhex("c7 04 85 ec f4 69 00 00 00 00 00"))
        self.assert_bytes_at_va(0x00407AB0, bytes.fromhex("c7 04 85 ec f4 69 00 ff ff ff ff"))

    def test_financial_transaction_log_offsets_and_wrapper_calls(self):
        self.assertEqual(0x0069F51A - 0x0069EB20, 0x9FA)
        self.assertEqual(0x0069F59A - 0x0069EB20, 0xA7A)
        self.assert_bytes_at_va(0x00475359, bytes.fromhex("01 84 8a 1a f5 69 00"))
        self.assert_bytes_at_va(0x0047537C, bytes.fromhex("01 84 8a 9a f5 69 00"))
        self.assert_bytes_at_va(0x004753A2, bytes.fromhex("e8 19 ff ff ff"))
        self.assert_bytes_at_va(0x004753D0, bytes.fromhex("e8 7b 26 f9 ff"))
        self.assert_bytes_at_va(0x004753EC, bytes.fromhex("e8 5f 26 f9 ff"))

    def test_driver_contract_expiry_event_evidence(self):
        self.assert_bytes_at_va(0x004CC506, bytes.fromhex("fe 88 29 db 6a 00"))
        self.assert_bytes_at_va(0x004CC551, bytes.fromhex("c6 80 21 db 6a 00 0e"))
        self.assert_bytes_at_va(0x004CC8AB, bytes.fromhex("e8 10 00 00 00"))

    def test_supplier_contract_review_scans_three_season_records(self):
        self.assert_bytes_at_va(0x004D0182, bytes.fromhex("0f bf 84 08 fa 47 6b 00"))
        self.assert_bytes_at_va(0x004D018C, bytes.fromhex("8a 0d 1e db 6a 00"))
        self.assert_bytes_at_va(0x004D01B3, bytes.fromhex("8a 84 08 08 48 6b 00"))
        self.assert_bytes_at_va(0x004D01E1, bytes.fromhex("e8 1a 01 00 00"))

    def test_sponsor_master_table_is_26_fixed_size_records(self):
        self.assertEqual(26 * 0x1A, 0x2A4)
        self.assert_bytes_at_va(0x004AFA30, bytes.fromhex("68 a4 02 00 00"))
        self.assert_bytes_at_va(0x004B01AC, bytes.fromhex("68 a4 02 00 00"))
        self.assert_bytes_at_va(0x0047B1DF, bytes.fromhex("66 89 84 11 34 2e 6b 00"))
        self.assert_bytes_at_va(0x0042D917, bytes.fromhex("66 89 84 11 30 2e 6b 00"))

    def test_race_prize_money_is_points_formula_not_season_table(self):
        self.assert_bytes_at_va(0x004C63CE, bytes.fromhex("8d 04 80 8d 04 80 8d 04 80 8d 04 80 c1 e0 04 50"))
        self.assert_bytes_at_va(0x004C63DE, bytes.fromhex("6a 08"))
        self.assert_bytes_at_va(0x004C640B, bytes.fromhex("68 10 27 00 00"))
        self.assert_bytes_at_va(0x004C6E00, bytes.fromhex("68 88 13 00 00"))
        self.assert_bytes_at_va(0x0042D9B3, bytes.fromhex("66 89 04 4d d0 37 6b 00"))

    def test_calendar_append_requires_controlled_subject_team(self):
        self.assert_bytes_at_va(0x004C3C4F, bytes.fromhex("a0 08 a0 5c 00"))
        self.assert_bytes_at_va(0x004C3C6C, bytes.fromhex("8a 04 85 3b eb 69 00"))
        self.assert_bytes_at_va(0x004C3C78, bytes.fromhex("83 f8 01"))
        self.assert_bytes_at_va(0x004C3C7B, bytes.fromhex("0f 84 05 00 00 00"))

    def test_calendar_generation_static_call_inventory(self):
        target = 0x004C3C40
        hits = []
        for offset in range(len(self.data) - 5):
            if self.data[offset] != 0xE8:
                continue
            source = text_va(offset)
            relative = int.from_bytes(self.data[offset + 1:offset + 5], "little", signed=True)
            if (source + 5 + relative) & 0xFFFFFFFF == target:
                hits.append(source)
        self.assertEqual(len(hits), 34)
        self.assertEqual(sum(0x004B82A0 <= hit < 0x004BC0B0 for hit in hits), 21)
        self.assertEqual(sum(0x004BC0B0 <= hit < 0x004BC6B0 for hit in hits), 2)
        self.assertEqual(sum(0x004BC6B0 <= hit < 0x004C34B0 for hit in hits), 1)
        self.assertEqual(sum(0x004C3A60 <= hit < 0x004C3C10 for hit in hits), 1)
        self.assertEqual(sum(0x004C9E00 <= hit < 0x004CBD90 for hit in hits), 1)
        self.assertEqual(sum(0x004CBD90 <= hit < 0x004CC4B0 for hit in hits), 4)

    def test_human_player_limit_and_calendar_queue_count_model(self):
        message = "In Grand Prix Manager 2, you must have at least 13 teams, and between 1 and 4 human players."
        self.assertNotEqual(self.data.find(message.encode("utf-16le")), -1)
        single_player_generated = 17 + 13 * 1
        four_player_generated = 17 + 13 * 4
        self.assertEqual(single_player_generated, 30)
        self.assertEqual(four_player_generated, 69)
        self.assertLess(four_player_generated, 80)

    def test_driver_career_stat_layout_initial_values(self):
        self.assert_bytes_at_va(
            0x00431CB0,
            bytes.fromhex(
                "66 c7 05 40 db 6a 00 33 00"
                "66 c7 05 42 db 6a 00 0d 00"
                "66 c7 05 44 db 6a 00 e5 00"
                "66 c7 05 46 db 6a 00 0b 00"
                "66 c7 05 48 db 6a 00 0e 00"
                "66 c7 05 4a db 6a 00 21 00"
            ),
        )

    def test_race_result_processing_updates_driver_career_statistics(self):
        self.assert_bytes_at_va(0x004C5EB4, bytes.fromhex("66 ff 80 40 db 6a 00"))
        self.assert_bytes_at_va(0x004C61FE, bytes.fromhex("66 ff 80 4a db 6a 00"))
        self.assert_bytes_at_va(0x004C6884, bytes.fromhex("66 ff 80 42 db 6a 00"))
        self.assert_bytes_at_va(0x004C6DA1, bytes.fromhex("66 ff 80 48 db 6a 00"))
        self.assert_bytes_at_va(0x004C6217, bytes.fromhex("66 8b 80 5a db 6a 00"))
        self.assert_bytes_at_va(0x004C625B, bytes.fromhex("66 8b 80 44 db 6a 00"))

    def test_pole_and_fastest_lap_bonus_evidence(self):
        self.assert_bytes_at_va(0x00487088, bytes.fromhex("a0 a2 1c 6b 00 a2 a7 8b 63 00"))
        self.assertNotEqual(self.data.find("%s is the fastest.".encode("utf-16le")), -1)
        self.assert_bytes_at_va(0x004C81E9, bytes.fromhex("6a 1e"))

    def test_race_result_processing_updates_morale_and_bonus_transactions(self):
        self.assert_bytes_at_va(0x004C7E0A, bytes.fromhex("c6 80 36 db 6a 00 04"))
        self.assert_bytes_at_va(0x004C69A1, bytes.fromhex("6a 0b"))
        self.assert_bytes_at_va(0x004C69C9, bytes.fromhex("6a 0c"))
        self.assert_bytes_at_va(0x004C69F1, bytes.fromhex("6a 0d"))
        self.assert_bytes_at_va(0x004C6A18, bytes.fromhex("6a 0e"))

    def test_driver_performance_formula_reads_validated_attributes(self):
        self.assert_bytes_at_va(0x0051136D, bytes.fromhex("0f be 80 2c db 6a 00"))
        self.assert_bytes_at_va(0x0051138B, bytes.fromhex("0f be 80 34 db 6a 00"))
        self.assert_bytes_at_va(0x005113A7, bytes.fromhex("0f be 80 2f db 6a 00"))
        self.assert_bytes_at_va(0x005113C6, bytes.fromhex("0f be 80 30 db 6a 00"))
        self.assert_bytes_at_va(0x005113E8, bytes.fromhex("0f be 80 2d db 6a 00"))
        self.assert_bytes_at_va(0x0051141A, bytes.fromhex("0f be 80 2e db 6a 00"))

    def test_overtaking_and_morale_are_read_in_race_score_adjustment(self):
        self.assert_bytes_at_va(0x00495198, bytes.fromhex("0f be 80 35 db 6a 00"))
        self.assert_bytes_at_va(0x004951D4, bytes.fromhex("0f be 80 36 db 6a 00"))
        self.assert_bytes_at_va(0x0048FBFC, bytes.fromhex("0f be 80 30 db 6a 00"))
        self.assert_bytes_at_va(0x00490024, bytes.fromhex("0f be 80 34 db 6a 00"))

    def test_character_and_ambition_are_read_in_contract_negotiation(self):
        self.assert_bytes_at_va(0x00419DB1, bytes.fromhex("0f be 92 2b db 6a 00"))
        self.assert_bytes_at_va(0x00419DFA, bytes.fromhex("0f be 92 31 db 6a 00"))

    def test_leadership_development_loop_has_uninitialised_seat_read(self):
        self.assert_bytes_at_va(0x004BC43D, bytes.fromhex("8b 45 fc"))
        self.assert_bytes_at_va(0x004BC462, bytes.fromhex("0f be 80 33 db 6a 00"))
        self.assert_bytes_at_va(0x004BC46C, bytes.fromhex("c7 45 fc 01 00 00 00"))
        self.assert_bytes_at_va(0x004BC517, bytes.fromhex("fe 84 08 2b db 6a 00"))

    def test_car_status_session_and_final_result_bytes(self):
        self.assert_bytes_at_va(0x004FDA9D, bytes.fromhex("c6 84 08 14 05 00 00 02"))
        self.assert_bytes_at_va(0x00500FF1, bytes.fromhex("c6 84 08 14 05 00 00 08"))
        self.assert_bytes_at_va(0x005010F9, bytes.fromhex("c6 84 08 14 05 00 00 05"))
        self.assert_bytes_at_va(0x0050FA8A, bytes.fromhex("25 ff 00 00 00 83 f8 05"))
        self.assert_bytes_at_va(0x0050FAB7, bytes.fromhex("25 ff 00 00 00 83 f8 19"))

    def test_session_type_resource_mapping_bytes(self):
        self.assert_bytes_at_va(0x004F756B, bytes.fromhex("83 f8 01"))
        self.assert_bytes_at_va(0x004F757B, bytes.fromhex("83 f8 03"))
        self.assert_bytes_at_va(0x004F758B, bytes.fromhex("83 f8 04"))
        self.assert_bytes_at_va(0x004F7632, bytes.fromhex("83 f8 02"))
        self.assert_bytes_at_va(0x004F75A5, bytes.fromhex("05 61 02 00 00"))
        rows = {}
        for line in (ROOT / "analysis" / "ghidra" / "baseline-initial" / "exports" / "resource-strings.tsv").read_text(encoding="utf-8").splitlines()[1:]:
            parts = line.split("	")
            if len(parts) == 5:
                rows[int(parts[0])] = parts[4]
        self.assertEqual(rows[610], '"Free Practice"')
        self.assertEqual(rows[611], '"Qualifying"')
        self.assertEqual(rows[612], '"Pre-Race Warm Up"')
        self.assertEqual(rows[613], '"Formation Lap"')
        self.assertEqual(rows[614], '"Race"')

    def test_car_status_availability_and_session_plus_retired_bytes(self):
        self.assert_bytes_at_va(0x00489394, bytes.fromhex("c6 84 08 14 05 00 00 64"))
        self.assert_bytes_at_va(0x004893B6, bytes.fromhex("c6 84 08 14 05 00 00 00"))
        self.assert_bytes_at_va(0x004F9EAB, bytes.fromhex("c6 84 08 14 05 00 00 01"))
        self.assert_bytes_at_va(0x00528EF1, bytes.fromhex("8a 84 08 14 05 00 00"))
        self.assert_bytes_at_va(0x00528EFF, bytes.fromhex("8a 0d 37 dc 66 00"))
        self.assert_bytes_at_va(0x00528F05, bytes.fromhex("3b c1"))
        self.assert_bytes_at_va(0x00528F3A, bytes.fromhex("83 c1 14"))
        self.assert_bytes_at_va(0x00528F3D, bytes.fromhex("3b c1"))

    def test_network_calendar_replication_bytes(self):
        self.assert_bytes_at_va(0x004CBBBE, bytes.fromhex("83 f8 01"))
        self.assert_bytes_at_va(0x004CBBCC, bytes.fromhex("85 c0"))
        self.assert_bytes_at_va(0x004CBC39, bytes.fromhex("6a 2c"))
        self.assert_bytes_at_va(0x004CBC49, bytes.fromhex("6a 53"))
        self.assert_bytes_at_va(0x004CBC80, bytes.fromhex("b9 0b 00 00 00"))
        self.assert_bytes_at_va(0x004CBC85, bytes.fromhex("f3 a5"))
        self.assert_bytes_at_va(0x004CBC87, bytes.fromhex("ff 05 98 a0 5c 00"))
        self.assert_bytes_at_va(0x004CBC8D, bytes.fromhex("fe 05 08 a0 5c 00"))
        self.assert_bytes_at_va(0x0050135B, bytes.fromhex("e8 00 a9 fc ff"))

    def test_session_activation_assigns_current_session_to_available_cars(self):
        self.assert_bytes_at_va(0x0050B173, bytes.fromhex("83 f8 08"))
        self.assert_bytes_at_va(0x0050B17C, bytes.fromhex("a0 37 dc 66 00"))
        self.assert_bytes_at_va(0x0050B196, bytes.fromhex("88 84 11 14 05 00 00"))

    def test_session_end_marks_cars_without_a_time_inactive(self):
        self.assert_bytes_at_va(0x004AA0A9, bytes.fromhex("3d 0f 27 00 00"))
        self.assert_bytes_at_va(0x004AA0FF, bytes.fromhex("83 c0 14"))

    def test_107_percent_exclusion_marks_at_most_three_cars_inactive(self):
        self.assert_bytes_at_va(0x004AB05B, bytes.fromhex("83 bd 38 ff ff ff 03"))
        self.assert_bytes_at_va(0x004AB068, bytes.fromhex("66 ff 0d ac 1f 6b 00"))
        self.assert_bytes_at_va(0x004AB0A8, bytes.fromhex("83 c0 14"))
        self.assert_bytes_at_va(0x004AB0C0, bytes.fromhex("88 84 11 14 05 00 00"))

    def test_free_agent_fallback_scan_ignores_retired_flag(self):
        self.assert_bytes_at_va(0x00427AC8, bytes.fromhex("83 7d fc 4e"))
        self.assert_bytes_at_va(0x00427AEF, bytes.fromhex("83 f8 0e"))
        self.assert_bytes_at_va(0x00427AFC, bytes.fromhex("e8 2f 34 00 00"))
        self.assert_bytes_at_va(0x00427B28, bytes.fromhex("83 7d fc 4e"))
        self.assert_bytes_at_va(0x00427B4F, bytes.fromhex("83 f8 0e"))
        scan_asm = (ROOT / "analysis" / "ghidra" / "baseline-initial" / "functions" / "fn_427ab0.asm.tsv").read_text(encoding="utf-8")
        self.assertNotIn("006adb8e", scan_asm)

    def test_driver_record_swap_random_free_agent_fallback_ignores_retired_flag(self):
        self.assert_bytes_at_va(0x004275F2, bytes.fromhex("83 f8 0e"))
        self.assert_bytes_at_va(0x00427619, bytes.fromhex("b9 2b 00 00 00"))
        self.assert_bytes_at_va(0x00427652, bytes.fromhex("b9 2b 00 00 00"))
        swap_asm = (ROOT / "analysis" / "ghidra" / "baseline-initial" / "functions" / "fn_427580.asm.tsv").read_text(encoding="utf-8")
        self.assertNotIn("006adb8e", swap_asm)

    def test_driver_negotiation_scan_shape(self):
        self.assert_bytes_at_va(0x0042AF78, bytes.fromhex("83 f8 02"))
        self.assert_bytes_at_va(0x0042B002, bytes.fromhex("3b 45 08"))

    def test_contract_offer_completion_ignores_retired_flag(self):
        self.assert_bytes_at_va(0x004CC506, bytes.fromhex("fe 88 29 db 6a 00"))
        self.assert_bytes_at_va(0x004CC551, bytes.fromhex("c6 80 21 db 6a 00 0e"))
        self.assert_bytes_at_va(0x004CC795, bytes.fromhex("83 f8 0e"))
        self.assert_bytes_at_va(0x004CC7B6, bytes.fromhex("88 81 21 db 6a 00"))
        self.assert_bytes_at_va(0x004CC7D4, bytes.fromhex("88 81 22 db 6a 00"))
        contract_asm = (ROOT / "analysis" / "ghidra" / "baseline-initial" / "functions" / "fn_4cc4b0.asm.tsv").read_text(encoding="utf-8")
        self.assertNotIn("006adb8e", contract_asm)

    def test_contract_offer_interface_functions_have_no_direct_retired_check(self):
        for name in [
            "fn_414580.asm.tsv",
            "fn_414cd0.asm.tsv",
            "fn_415ee0.asm.tsv",
            "fn_416180.asm.tsv",
            "fn_416490.asm.tsv",
            "fn_4bf8a0.asm.tsv",
            "fn_4bfa50.asm.tsv",
        ]:
            asm = (ROOT / "analysis" / "ghidra" / "baseline-initial" / "functions" / name).read_text(encoding="utf-8")
            self.assertNotIn("006adb8e", asm, name)

    def test_illegal_parts_user_action_appends_type10_calendar_events(self):
        self.assert_bytes_at_va(0x004A8C51, bytes.fromhex("6a 0a"))
        self.assert_bytes_at_va(0x004A8C59, bytes.fromhex("6a 0a"))
        self.assert_bytes_at_va(0x004A8C5B, bytes.fromhex("e8 e0 af 01 00"))
        self.assert_bytes_at_va(0x004A8D7A, bytes.fromhex("6a 0a"))
        self.assert_bytes_at_va(0x004A8D82, bytes.fromhex("6a 0a"))
        self.assert_bytes_at_va(0x004A8D84, bytes.fromhex("e8 b7 ae 01 00"))

    def test_calendar_queue_is_immediately_followed_by_race_and_speech_state(self):
        self.assertEqual(0x005CA180 + 80 * 0x2C, 0x005CAF40)
        self.assert_bytes_at_va(0x004B82C6, bytes.fromhex("a2 40 af 5c 00"))
        self.assert_bytes_at_va(0x004C5C04, bytes.fromhex("a0 40 af 5c 00"))
        self.assert_bytes_at_va(0x004B2DA3, bytes.fromhex("68 50 af 5c 00"))
        self.assert_bytes_at_va(0x004B3027, bytes.fromhex("c7 05 dc b0 5c 00 e0 b0 5c 00"))

    def test_network_calendar_copy_has_exactly_one_direct_caller(self):
        target = 0x004CBC60
        hits = []
        for offset in range(len(self.data) - 5):
            if self.data[offset] != 0xE8:
                continue
            source = text_va(offset)
            relative = int.from_bytes(self.data[offset + 1:offset + 5], "little", signed=True)
            if (source + 5 + relative) & 0xFFFFFFFF == target:
                hits.append(source)
        self.assertEqual(hits, [0x0050135B])

    def test_driver_performance_cap_and_part_wear_minimum_bytes(self):
        self.assert_bytes_at_va(0x00511560, bytes.fromhex("83 7d fc 05"))
        self.assert_bytes_at_va(0x00511576, bytes.fromhex("83 7d fc 28"))
        self.assert_bytes_at_va(0x00511584, bytes.fromhex("83 7d e8 37"))
        self.assert_bytes_at_va(0x0051158E, bytes.fromhex("c7 45 e8 32 00 00 00"))
        asm = (ROOT / "analysis" / "ghidra" / "baseline-initial" / "functions" / "fn_511300.asm.tsv").read_text(encoding="utf-8")
        first_read = asm.index("00511549")
        first_write = asm.index("00511558")
        self.assertLess(first_read, first_write)

    def test_overtake_states_select_opposite_lateral_directions(self):
        self.assert_bytes_at_va(0x0049037D, bytes.fromhex("83 bd e8 f7 ff ff 71"))
        self.assert_bytes_at_va(0x0049038A, bytes.fromhex("83 bd e8 f7 ff ff 72"))
        self.assert_bytes_at_va(0x0048FB29, bytes.fromhex("6a 09"))
        self.assert_bytes_at_va(0x0048FF51, bytes.fromhex("6a f7"))

    def test_driver_profile_screen_validates_attributes_and_points_finishes(self):
        rows = {}
        for line in (ROOT / "analysis" / "ghidra" / "baseline-initial" / "exports" / "resource-strings.tsv").read_text(encoding="utf-8").splitlines()[1:]:
            parts = line.split("	")
            if len(parts) == 5:
                rows[int(parts[0])] = parts[4]
        self.assertEqual(rows[6372], '"Driver Attributes"')
        self.assertEqual(rows[6387], '"Ch:"')
        self.assertEqual(rows[6388], '"Qu:"')
        self.assertEqual(rows[6389], '"Re:"')
        self.assertEqual(rows[6390], '"Ww:"')
        self.assertEqual(rows[6391], '"St:"')
        self.assertEqual(rows[6392], '"In:"')
        self.assertEqual(rows[6393], '"Am:"')
        self.assertEqual(rows[6394], '"Lu:"')
        self.assertEqual(rows[6395], '"Le:"')
        self.assertEqual(rows[6396], '"Ex:"')
        self.assertEqual(rows[6397], '"Ov:"')
        self.assertEqual(rows[6398], '"Mo:"')
        self.assertEqual(rows[6379], '"Pts Finishes (c) :"')
        self.assert_bytes_at_va(0x0041386E, bytes.fromhex("68 eb 18 00 00"))
        self.assert_bytes_at_va(0x00414252, bytes.fromhex("66 8b 80 4a db 6a 00"))
        self.assert_bytes_at_va(0x00413EA1, bytes.fromhex("0f be 84 08 2b db 6a 00"))

    def test_contract_response_codes_map_to_resource_strings(self):
        rows = {}
        for line in (ROOT / "analysis" / "ghidra" / "baseline-initial" / "exports" / "resource-strings.tsv").read_text(encoding="utf-8").splitlines()[1:]:
            parts = line.split("	")
            if len(parts) == 5:
                rows[int(parts[0])] = parts[4]
        expected = {
            1: "I need a much better basic salary.",
            2: "I would like to join, but I'm looking for a higher basic salary.",
            3: "I am interested in joining, but need a better salary incentive.",
            4: "You must offer a competitive salary if we're to agree a deal.",
            5: "Sorry, I am looking for a longer contract.",
            6: "I expect a more competitive bonus as part of the package.",
            7: "I will not join your team as a test driver.",
            8: "I'll only join if I can be your Number One Driver!",
            9: "We're close to a deal. The basic salary is not good enough.",
            10: "I'd like to stay, but I need a much better salary package.",
            11: "I am not happy about this salary package.",
            12: "My contract must run for at least a year.",
            13: "The contract must be for a longer period of time.",
            14: "I must consider other offers, I'm looking for a higher basic salary.",
            15: "You've a reputation for breaking contracts - I must refuse this offer.",
            16: "I will not commit to a long term contract.",
            17: "Your team is not competitive enough to consistently win races.",
            18: "Sorry, I haven't got enough sponsorship.",
        }
        for code, message in expected.items():
            self.assertEqual(rows[700 + code], '"' + message + '"')
        self.assertEqual(rows[15093], '"I can only commit to a maximum of %d races."')
        self.assert_bytes_at_va(0x00427245, bytes.fromhex("05 bc 02 00 00"))
        self.assert_bytes_at_va(0x004271CC, bytes.fromhex("68 f5 3a 00 00"))

    def test_central_file_helper_unchecked_read_and_fallback_path(self):
        self.assert_bytes_at_va(0x00403349, bytes.fromhex("6a 00"))
        self.assert_bytes_at_va(0x0040334F, bytes.fromhex("ff 15 1c 06 72 00"))
        self.assert_bytes_at_va(0x00403362, bytes.fromhex("68 08 50 71 00"))
        self.assert_bytes_at_va(0x00403383, bytes.fromhex("6a 00"))
        self.assert_bytes_at_va(
            0x004033A3,
            bytes.fromhex(
                "8b 45 10 50 8b 45 0c 50 8b 45 fc 50 "
                "ff 15 20 06 72 00 8b 45 fc 50 ff 15 e0 05 72 00"
            ),
        )
        self.assert_bytes_at_va(0x004033BF, bytes.fromhex("b8 01 00 00 00"))

    def test_initial_interface_preload_requests(self):
        self.assert_bytes_at_va(0x00403116, bytes.fromhex("68 00 03 00 00"))
        self.assert_bytes_at_va(0x0040312D, bytes.fromhex("68 00 0c 00 00"))
        self.assert_bytes_at_va(0x00403144, bytes.fromhex("68 00 5c 00 00"))
        self.assert_bytes_at_va(0x004031A0, bytes.fromhex("68 80 67 00 00"))
        self.assert_bytes_at_va(0x0040322C, bytes.fromhex("68 4c f0 00 00"))
        self.assert_bytes_at_va(0x004032BA, bytes.fromhex("68 00 e0 00 00"))

    def test_cd_validation_seek_read_and_path_rewrite_evidence(self):
        self.assert_bytes_at_va(0x00408413, bytes.fromhex("68 e0 52 71 00"))
        self.assert_bytes_at_va(0x00408447, bytes.fromhex("a2 08 50 71 00"))
        self.assert_bytes_at_va(0x004084B6, bytes.fromhex("68 18 53 71 00"))
        self.assert_bytes_at_va(0x0040854F, bytes.fromhex("68 5c a4 1e 00"))
        self.assert_bytes_at_va(0x00408577, bytes.fromhex("83 f8 02"))
        self.assert_bytes_at_va(0x00408646, bytes.fromhex("68 3c 53 71 00"))

    def test_startup_window_and_message_loop_evidence(self):
        self.assert_bytes_at_va(0x00401073, bytes.fromhex("6a 26"))
        self.assert_bytes_at_va(0x0040107F, bytes.fromhex("25 00 01 00 00"))
        self.assert_bytes_at_va(0x004010FF, bytes.fromhex("c7 45 cc 03 10 00 00"))
        self.assert_bytes_at_va(0x00401106, bytes.fromhex("c7 45 d0 10 17 40 00"))
        self.assert_bytes_at_va(0x004011A3, bytes.fromhex("68 80 02 00 00"))
        self.assert_bytes_at_va(0x004011B2, bytes.fromhex("68 00 00 0a 00"))
        self.assert_bytes_at_va(0x0040222E, bytes.fromhex("c7 40 18 80 02 00 00"))
        self.assert_bytes_at_va(0x00402244, bytes.fromhex("c7 40 1c e0 01 00 00"))
        self.assert_bytes_at_va(0x0040155C, bytes.fromhex("6a 01"))
        self.assert_bytes_at_va(0x00401576, bytes.fromhex("83 7d e8 12"))
        self.assert_bytes_at_va(0x00401589, bytes.fromhex("ff 15 c8 08 72 00"))
        self.assert_bytes_at_va(0x00401593, bytes.fromhex("ff 15 cc 08 72 00"))

    def test_idle_policy_function_always_returns_one(self):
        self.assert_bytes_at_va(0x004015F6, bytes.fromhex("83 3d 00 e0 53 00 00"))
        self.assert_bytes_at_va(0x00401603, bytes.fromhex("b8 01 00 00 00"))
        self.assert_bytes_at_va(0x00401612, bytes.fromhex("b8 01 00 00 00"))

    def test_font_sprite_copy_validates_fixed_cell_edy_layout(self):
        self.assert_bytes_at_va(0x00408C41, bytes.fromhex("c7 45 f4 40 93 6e 00"))
        self.assert_bytes_at_va(0x00408DDB, bytes.fromhex("8b 45 14 0f af 45 10 0f af 05 08 fb 6d 00"))
        self.assert_bytes_at_va(0x00408E46, bytes.fromhex("83 f8 0f"))
        self.assert_bytes_at_va(0x00408E66, bytes.fromhex("85 c0"))
        self.assert_bytes_at_va(0x00408E8D, bytes.fromhex("81 45 f8 80 02 00"))

    def test_text_cell_dimensions_and_font_file_arithmetic(self):
        self.assert_bytes_at_va(0x00408B87, bytes.fromhex("6a 18 6a 10"))
        self.assert_bytes_at_va(0x00408BAD, bytes.fromhex("6a 10 6a 14"))
        self.assert_bytes_at_va(0x00408BD3, bytes.fromhex("6a 1a 6a 1a"))
        self.assert_bytes_at_va(0x00408BF9, bytes.fromhex("6a 1a 6a 1a"))
        self.assert_bytes_at_va(0x00408C12, bytes.fromhex("6a 10 6a 10"))
        self.assertEqual(0xE000, 224 * 0x10 * 0x10)
        self.assertEqual(0x6600, 68 * 0x10 * 0x18)
        self.assertEqual(0xF04C, 91 * 0x1A * 0x1A)
        self.assertEqual(0xF04C - 0xABA4, 26 * 0x1A * 0x1A)

    def test_font_clipping_helper_never_increments_clip_x(self):
        self.assert_bytes_at_va(0x00408F04, bytes.fromhex("a1 14 57 6e 00 89 45 ec"))
        self.assert_bytes_at_va(0x00408F18, bytes.fromhex("ff 45 e8"))
        self.assert_bytes_at_va(0x00408F27, bytes.fromhex("81 7d ec 80 02 00 00"))
        self.assert_bytes_at_va(0x00408F70, bytes.fromhex("ff 45 08 ff 45 f4"))

    def test_menu_box_sprites_are_sixteen_by_sixteen_fixed_cells(self):
        self.assert_bytes_at_va(0x00409005, bytes.fromhex("a1 08 fb 6d 00 c1 e0 08"))
        self.assert_bytes_at_va(0x00409039, bytes.fromhex("83 7d f0 10"))
        self.assert_bytes_at_va(0x00409052, bytes.fromhex("83 7d f4 10"))
        self.assert_bytes_at_va(0x00409087, bytes.fromhex("81 45 f8 80 02 00"))

    def test_renderer_copy_palette_fade_and_blit_evidence(self):
        self.assert_bytes_at_va(0x004126F9, bytes.fromhex("68 80 7b 04 00"))
        self.assert_bytes_at_va(0x0041282F, bytes.fromhex("83 7d f0 3c"))
        self.assert_bytes_at_va(0x004128AC, bytes.fromhex("83 c0 05"))
        self.assert_bytes_at_va(0x00412903, bytes.fromhex("83 c0 05"))
        self.assert_bytes_at_va(0x00412958, bytes.fromhex("83 c0 05"))
        self.assert_bytes_at_va(0x004129C5, bytes.fromhex("68 cc 01 00 00 68 80 02 00 00"))
        self.assert_bytes_at_va(0x004F863F, bytes.fromhex("83 3d 3c b3 71 00 00"))

    def test_window_procedure_message_dispatch_evidence(self):
        self.assert_bytes_at_va(0x004023EC, bytes.fromhex("83 bd a4 fe ff ff 1c"))
        self.assert_bytes_at_va(0x00402440, bytes.fromhex("81 bd a4 fe ff ff 00 01 00 00"))
        self.assert_bytes_at_va(0x00402471, bytes.fromhex("81 bd a4 fe ff ff 01 01 00 00"))
        self.assert_bytes_at_va(0x00402496, bytes.fromhex("81 bd a4 fe ff ff 00 02 00 00"))
        self.assert_bytes_at_va(0x004024AC, bytes.fromhex("81 bd a4 fe ff ff 13 01 00 00"))
        self.assert_bytes_at_va(0x004024C1, bytes.fromhex("81 bd a4 fe ff ff 33 02 00 00"))
        self.assert_bytes_at_va(0x004024D7, bytes.fromhex("81 bd a4 fe ff ff 01 02 00 00"))
        self.assert_bytes_at_va(0x004024E7, bytes.fromhex("81 bd a4 fe ff ff 02 02 00 00"))
        self.assert_bytes_at_va(0x004024F7, bytes.fromhex("81 bd a4 fe ff ff 04 02 00 00"))
        self.assert_bytes_at_va(0x00402522, bytes.fromhex("81 bd a4 fe ff ff 0f 03 00 00"))
        self.assert_bytes_at_va(0x00402547, bytes.fromhex("81 bd a4 fe ff ff 6b 04 00 00"))

    def test_timer_dispatch_and_primary_hit_test_evidence(self):
        self.assert_bytes_at_va(0x00402AE2, bytes.fromhex("c6 05 84 50 71 00 01"))
        self.assert_bytes_at_va(0x00402AE9, bytes.fromhex("83 7d 08 0b"))
        self.assert_bytes_at_va(0x00402AFD, bytes.fromhex("83 7d 08 0a"))
        self.assert_bytes_at_va(0x00402B11, bytes.fromhex("83 7d 08 03"))
        self.assert_bytes_at_va(0x00402B25, bytes.fromhex("83 7d 08 47"))
        self.assert_bytes_at_va(0x00402B39, bytes.fromhex("83 7d 08 01"))
        self.assert_bytes_at_va(0x00402C3A, bytes.fromhex("83 7d 08 06"))
        self.assert_bytes_at_va(0x00402C4E, bytes.fromhex("83 7d 08 1f"))
        self.assert_bytes_at_va(0x00402C62, bytes.fromhex("83 7d 08 0c"))
        self.assert_bytes_at_va(0x00402C76, bytes.fromhex("83 7d 08 1e"))
        self.assert_bytes_at_va(0x00402C8A, bytes.fromhex("83 7d 08 11"))
        self.assert_bytes_at_va(0x00402C99, bytes.fromhex("c6 05 84 50 71 00 00"))
        self.assert_bytes_at_va(0x0045068F, bytes.fromhex("6a 19"))
        self.assert_bytes_at_va(0x004506A6, bytes.fromhex("6a 19"))
        self.assert_bytes_at_va(0x0044FD09, bytes.fromhex("c1 e0 06"))
        self.assert_bytes_at_va(0x0044FD6E, bytes.fromhex("b8 0f 27 00 00"))

    def test_primary_control_mouse_and_keyboard_dispatch_evidence(self):
        self.assert_bytes_at_va(0x0044F594, bytes.fromhex("83 b8 70 2f 69 00 04"))
        self.assert_bytes_at_va(0x0044F5A9, bytes.fromhex("83 b8 70 2f 69 00 0b"))
        self.assert_bytes_at_va(0x0044F5D3, bytes.fromhex("83 b8 70 2f 69 00 03"))
        self.assert_bytes_at_va(0x0044F630, bytes.fromhex("83 b8 70 2f 69 00 09"))
        self.assert_bytes_at_va(0x0044F68D, bytes.fromhex("83 b8 70 2f 69 00 08"))
        self.assert_bytes_at_va(0x0044F6A2, bytes.fromhex("83 b8 70 2f 69 00 10"))
        self.assert_bytes_at_va(0x0044FA90, bytes.fromhex("83 3d 78 50 71 00 20"))
        self.assert_bytes_at_va(0x0044FA9D, bytes.fromhex("83 3d 78 50 71 00 0d"))
        self.assert_bytes_at_va(0x0044FAE0, bytes.fromhex("83 3d 78 50 71 00 70"))
        self.assert_bytes_at_va(0x0044FAF7, bytes.fromhex("83 3d 78 50 71 00 09"))
        self.assert_bytes_at_va(0x0044FB57, bytes.fromhex("83 f8 3c"))

    def test_fli_player_header_frame_and_timer_evidence(self):
        self.assert_bytes_at_va(0x004EDC54, bytes.fromhex("3d 12 af 00 00"))
        self.assert_bytes_at_va(0x004EDCA7, bytes.fromhex("3d 11 af 00 00"))
        self.assert_bytes_at_va(0x004EDCB5, bytes.fromhex("c7 40 50 80 00 00 00"))
        self.assert_bytes_at_va(0x004EDEFC, bytes.fromhex("3d fa f1 00 00"))
        self.assert_bytes_at_va(0x004EDF0A, bytes.fromhex("83 e8 10"))
        self.assert_bytes_at_va(0x004EE849, bytes.fromhex("b8 f0 ff 00 00"))
        self.assert_bytes_at_va(0x004ED484, bytes.fromhex("b8 e8 03 00 00"))

    def test_fli_decoder_black_copy_and_ss2_special_evidence(self):
        self.assert_bytes_at_va(0x004EDA1B, bytes.fromhex("8b 45 e8 50 8b 45 f8 50 0f bf 45 fc 50 e8 33 0b 00 00"))
        self.assert_bytes_at_va(0x004EDB6B, bytes.fromhex("6a 0a a1 d8 03 5b 00"))

    def test_track_loader_sizes_and_derived_position_bytes(self):
        self.assert_bytes_at_va(0x00489852, bytes.fromhex("68 20 4e 00 00"))
        self.assert_bytes_at_va(0x00489899, bytes.fromhex("68 40 01 00 00"))
        self.assert_bytes_at_va(0x004898E0, bytes.fromhex("68 3e f6 00 00"))
        self.assert_bytes_at_va(0x004898AF, bytes.fromhex("0f bf 05 00 8a 67 00 03 c0 66 a3 b4 d3 66 00"))
        self.assert_bytes_at_va(0x004898F6, bytes.fromhex("b9 03 00 00 00 0f bf 05 b4 d3 66 00 99 f7 f9 a3 58 d2 66 00"))
        self.assert_bytes_at_va(0x0048990A, bytes.fromhex("0f bf 05 b4 d3 66 00 03 c0 b9 03 00 00 00 99 f7 f9 a3 5c d2 66 00"))
        self.assert_bytes_at_va(0x00489920, bytes.fromhex("83 25 58 d2 66 00 fe 83 25 5c d2 66 00 fe"))
        self.assert_bytes_at_va(0x0048EC84, bytes.fromhex("0f bf 04 45 00 8a 67 00 83 e8 04"))
        self.assert_bytes_at_va(0x0048ECB2, bytes.fromhex("0f bf 04 45 02 8a 67 00 83 e8 04"))
        self.assert_bytes_at_va(0x0048F44C, bytes.fromhex("3d e8 03 00 00"))
        self.assert_bytes_at_va(0x0048F4A0, bytes.fromhex("66 89 44 11 0a"))

    def test_tilemap_framebuffer_copy_helper_bytes(self):
        self.assert_bytes_at_va(0x00412720, bytes.fromhex("55 8b ec 83 ec 08 53 56 57 a1 f4 d4 6d 00 89 45 fc a1 20 d8 67 00 89 45 f8 68 80 7b 04 00"))
        self.assert_bytes_at_va(0x00412746, bytes.fromhex("e8 97 74 12 00"))

    def test_track_graphics_loader_bytes(self):
        self.assert_bytes_at_va(0x004815CC, bytes.fromhex("0f bf 05 78 87 71 00 50 68 dc 87 71 00"))
        self.assert_bytes_at_va(0x004815E8, bytes.fromhex("6a 14 8d 85 38 ff ff ff 50 e8 8a 07 f9 ff"))
        self.assert_bytes_at_va(0x004815F9, bytes.fromhex("e8 22 11 f9 ff"))
        self.assert_bytes_at_va(0x004815FE, bytes.fromhex("83 7d 08 00 0f 84 46 00 00 00"))
        self.assert_bytes_at_va(0x00481624, bytes.fromhex("6a 04 8d 85 38 ff ff ff 50 e8 4e 07 f9 ff"))
        self.assert_bytes_at_va(0x00481635, bytes.fromhex("6a 34 68 04 88 71 00 e8 3f 07 f9 ff"))
        self.assert_bytes_at_va(0x00481644, bytes.fromhex("e8 97 10 f9 ff"))
        self.assert_bytes_at_va(0x0048166A, bytes.fromhex("6a 14 8d 85 38 ff ff ff 50 e8 08 07 f9 ff"))
        self.assert_bytes_at_va(0x0048168F, bytes.fromhex("c6 05 80 50 71 00 12"))
        self.assert_bytes_at_va(0x004126E0, bytes.fromhex("55 8b ec 83 ec 08 53 56 57 a1 f4 d4 6d 00 89 45 fc a1 f0 75 6b 00 89 45 f8 68 80 7b 04 00"))

    def test_pcx_rle_decoder_bytes(self):
        self.assert_bytes_at_va(0x00412389, bytes.fromhex("f6 45 1d 02"))
        self.assert_bytes_at_va(0x0041251E, bytes.fromhex("f6 45 1c 20"))
        self.assert_bytes_at_va(0x00412563, bytes.fromhex("25 c0 00 00 00"))
        self.assert_bytes_at_va(0x00412573, bytes.fromhex("83 e0 3f"))
        self.assert_bytes_at_va(0x0041259D, bytes.fromhex("8a 45 f4 8b 4d 08 88 01 ff 45 08"))
        self.assert_bytes_at_va(0x004124D6, bytes.fromhex("33 c0 8a 45 f4 85 c0"))
        self.assert_bytes_at_va(0x00412445, bytes.fromhex("8b 45 fc 39 45 e4"))
        self.assert_bytes_at_va(0x004125C5, bytes.fromhex("33 c0 8b 4d 14 2b 4d 10 2b c1 f7 d8 29 45 08 81 45 08"))

    def test_initial_tyre_set_bytes(self):
        self.assert_bytes_at_va(0x00487136, bytes.fromhex("0f be 05 b6 d3 66 00 83 f8 02 0f 8d 10 00 00 00 0f be 05 ca 5f 64 00 83 f8 02"))
        self.assert_bytes_at_va(0x00487156, bytes.fromhex("b8 06 00 00 00"))
        self.assert_bytes_at_va(0x00487165, bytes.fromhex("b8 09 00 00 00"))
        self.assert_bytes_at_va(0x004870A6, bytes.fromhex("e8 85 00 00 00 8b 4d 08"))
        self.assert_bytes_at_va(0x004870C0, bytes.fromhex("88 84 11 17 05 00 00"))
        self.assert_bytes_at_va(0x004870DC, bytes.fromhex("c6 84 08 19 05 00 00 64"))
        self.assert_bytes_at_va(0x004870F9, bytes.fromhex("c6 84 08 18 05 00 00 00"))
        self.assert_bytes_at_va(0x00487116, bytes.fromhex("c6 84 08 11 05 00 00 00"))

    def test_grid_car_initialization_tail_bytes(self):
        self.assert_bytes_at_va(0x004884D8, bytes.fromhex("83 f8 01 0f 84 92 00 00 00"))
        self.assert_bytes_at_va(0x004884F6, bytes.fromhex("c6 44 08 7e 14"))
        self.assert_bytes_at_va(0x00488573, bytes.fromhex("0f be 05 37 11 66 00 85 c0 0f 85 b5 00 00 00"))
        self.assert_bytes_at_va(0x00488597, bytes.fromhex("0f be 44 08 7e 83 f8 0a 0f 8d 1a 00 00 00"))
        self.assert_bytes_at_va(0x004885BA, bytes.fromhex("c6 44 08 7e 14"))
        self.assert_bytes_at_va(0x0048860E, bytes.fromhex("66 c7 84 08 80 00 00 00 00 00"))
        self.assert_bytes_at_va(0x0048862D, bytes.fromhex("66 c7 84 08 12 05 00 00 00 00"))

    def test_pit_schedule_and_fuel_seed_bytes(self):
        self.assert_bytes_at_va(0x0048868C, bytes.fromhex("0f be 05 37 11 66 00 85 c0 0f 84 10 00 00 00 33 c0 a0 40 12 65 00 83 f8 01"))
        self.assert_bytes_at_va(0x004886DE, bytes.fromhex("c6 44 08 5e ff"))
        self.assert_bytes_at_va(0x004886F2, bytes.fromhex("e8 c1 14 0b 00 8d 04 40 b9 ff 7f 00 00 99 f7 f9 85 c0"))
        self.assert_bytes_at_va(0x0048870A, bytes.fromhex("83 7d ec 32 0f 8e a3 00 00 00"))
        self.assert_bytes_at_va(0x00488714, bytes.fromhex("8b 45 ec 99 83 e2 03 03 c2 c1 f8 02 89 45 ec"))
        self.assert_bytes_at_va(0x00488723, bytes.fromhex("8b 5d ec e8 8d 14 0b 00 8d 04 40 b9 ff 7f 00 00 99 f7 f9 2b d8"))
        self.assert_bytes_at_va(0x00488751, bytes.fromhex("8b 5d ec 03 db e8 5d 14 0b 00 8d 04 40 b9 ff 7f 00 00 99 f7 f9 2b d8"))
        self.assert_bytes_at_va(0x00488781, bytes.fromhex("8b 5d ec 8d 1c 5b e8 2c 14 0b 00 8d 04 40 b9 ff 7f 00 00 99 f7 f9 2b d8"))
        self.assert_bytes_at_va(0x004887B7, bytes.fromhex("b9 03 00 00 00 8b 45 ec 99 f7 f9 89 45 ec"))
        self.assert_bytes_at_va(0x004887E1, bytes.fromhex("8b 5d ec 03 db e8 cd 13 0b 00 8d 04 40 b9 ff 7f 00 00 99 f7 f9 2b d8"))
        self.assert_bytes_at_va(0x00488826, bytes.fromhex("8a 44 08 26 25 ff 00 00 00 83 f8 01"))
        self.assert_bytes_at_va(0x00488899, bytes.fromhex("8a 44 08 5e 25 ff 00 00 00 83 e8 03"))
        self.assert_bytes_at_va(0x004888C8, bytes.fromhex("8b 45 e8 50 e8 5f bc 08 00 83 c4 04"))

    def test_track_init_scan_bytes(self):
        self.assert_bytes_at_va(0x004894B6, bytes.fromhex("b9 dc 00 00 00 0f bf 05 b4 d3 66 00 99 f7 f9 99 2b c2 c1 f8 01"))
        self.assert_bytes_at_va(0x00481287, bytes.fromhex("c6 45 f4 b4 c6 45 f5 b8 c6 45 f6 bb c6 45 f7 bf c6 45 f8 c2"))
        self.assert_bytes_at_va(0x0048131C, bytes.fromhex("8b 45 d8 0f bf 04 45 02 8a 67 00 8d 04 80 c1 e0 07 8b 4d d8 0f bf 0c 4d 00 8a 67 00 03 c1 8b 0d 20 d8 67 00 8a 04 08"))
        self.assert_bytes_at_va(0x0048134B, bytes.fromhex("83 7d e0 69 0f 8c 22 00 00 00 83 7d e0 6d 0f 8f 18 00 00 00"))
        self.assert_bytes_at_va(0x00481377, bytes.fromhex("83 7d e0 70 0f 85 13 00 00 00"))
        self.assert_bytes_at_va(0x004813A5, bytes.fromhex("0f bf 05 78 2c 66 00 3b 45 ec 0f 8f 5f 00 00 00"))
        self.assert_bytes_at_va(0x004813BC, bytes.fromhex("8b 45 d8 83 e0 fe c1 f8 00 8b c8 c1 e0 03 2b c1 0f bf 80 aa 11 68 00"))
        self.assert_bytes_at_va(0x004813D3, bytes.fromhex("b9 88 13 00 00 2d d0 07 00 00 99 f7 f9"))
        self.assert_bytes_at_va(0x004813E3, bytes.fromhex("8b 45 dc 83 f8 04 0f 8c 05 00 00 00 b8 04 00 00 00 85 c0 0f 8f 02 00 00 00 33 c0"))
        self.assert_bytes_at_va(0x00481404, bytes.fromhex("8a 44 05 f4 8b 4d e8 88 81 10 11 65 00"))
        self.assert_bytes_at_va(0x00481459, bytes.fromhex("8b 45 dc 39 45 fc 0f 84 13 00 00 00 8b 45 dc 8b 4d f0 89 04 8d 90 74 64 00 8b 45 dc 89 45 fc"))
        self.assert_bytes_at_va(0x00481478, bytes.fromhex("83 45 f0 02 e9 87 fe ff ff"))

    def test_movement_xy_tile_integration_bytes(self):
        self.assert_bytes_at_va(0x004904E4, bytes.fromhex("83 f8 05"))
        self.assert_bytes_at_va(0x0049050E, bytes.fromhex("83 f8 01"))
        self.assert_bytes_at_va(0x00490526, bytes.fromhex("0f be c0 83 f8 01"))
        self.assert_bytes_at_va(0x00490537, bytes.fromhex("83 bd 88 f8 ff ff 00 0f 84 17 00 00 00 0f 8e 0b 00 00 00 ff 8d 88 f8 ff ff"))
        self.assert_bytes_at_va(0x0049055B, bytes.fromhex("83 bd 8c f8 ff ff 00 0f 84 17 00 00 00 0f 8e 0b 00 00 00 ff 8d 8c f8 ff ff"))
        self.assert_bytes_at_va(0x0049082A, bytes.fromhex("8b 85 5c ff ff ff 03 85 88 f8 ff ff 8b 8d b0 f8 ff ff 66 89 01 8b 85 40 ff ff ff 03 85 8c f8 ff ff 8b 8d 9c f8 ff ff 66 89 01"))
        self.assert_bytes_at_va(0x004908A4, bytes.fromhex("8d 44 80 0f c1 e0 07"))
        self.assert_bytes_at_va(0x004908B4, bytes.fromhex("83 c1 03 03 c1 8b 0d 20 d8 67 00 8a 04 08"))
        self.assert_bytes_at_va(0x004908F7, bytes.fromhex("8d 44 80 f1 c1 e0 07"))
        self.assert_bytes_at_va(0x00490907, bytes.fromhex("83 e9 03 03 c1 8b 0d 20 d8 67 00 8a 04 08"))
        self.assert_bytes_at_va(0x0049096D, bytes.fromhex("83 f8 0f"))
        self.assert_bytes_at_va(0x004909AD, bytes.fromhex("66 c7 44 08 6c 73 00"))

    def test_track1_pcx_centerline_surface_evidence(self):
        data = (ROOT / "GPM2" / "TRACKS" / "TRACK1.PCX").read_bytes()
        rows = int.from_bytes(data[10:12], "little")
        width = int.from_bytes(data[66:68], "little")
        image = bytearray(640 * rows)
        cursor = 0x80
        for row in range(rows):
            x = 0
            while x < width:
                token = data[cursor]
                cursor += 1
                if (token & 0xC0) == 0xC0:
                    count = token & 0x3F
                    value = data[cursor]
                    cursor += 1
                    image[row * 640 + x:row * 640 + x + count] = bytes([value]) * count
                    x += count
                else:
                    image[row * 640 + x] = token
                    x += 1
        trd = (ROOT / "GPM2" / "TRACKS" / "FILE1.TRD").read_bytes()
        row_count = int.from_bytes(trd[:2], "little")
        invalid = []
        probes = [0, 0, 0]
        for row in range(row_count):
            base = 2 + row * 14
            x = int.from_bytes(trd[base:base + 2], "little", signed=True)
            y = int.from_bytes(trd[base + 2:base + 4], "little", signed=True)
            if not 0x60 <= image[y * 640 + x] <= 0x75:
                invalid.append((row, x, y, image[y * 640 + x]))
            positive = image[(y + 3) * 640 + x + 3] if 0 <= y + 3 < rows and 0 <= x + 3 < 640 else 0
            negative = image[(y - 3) * 640 + x - 3] if 0 <= y - 3 and 0 <= x - 3 else 0
            valid_count = (0x60 <= positive <= 0x75) + (0x60 <= negative <= 0x75)
            probes[2 - valid_count] += 1
        self.assertEqual(invalid, [])
        self.assertEqual(probes, [1941, 234, 0])

    def test_track_asset_container_sizes_and_counts(self):
        root = Path(__file__).resolve().parents[1] / "GPM2" / "tracks"
        for index in range(1, 21):
            trk = (root / f"TRACK{index}.TRK").read_bytes()
            logical_length = int.from_bytes(trk[:4], "little")
            point_count = (len(trk) - 4) // 4
            self.assertEqual((len(trk) - 4) % 4, 0)
            self.assertEqual(point_count, logical_length + 3)
            self.assertEqual((root / f"TRACK{index}.TTD").stat().st_size, 32 * 10)
            trd = (root / f"FILE{index}.TRD").read_bytes()
            self.assertEqual(len(trd), 2 + 4502 * 14 + 8)
            self.assertLessEqual(int.from_bytes(trd[:2], "little"), 4502)

    def test_save_compression_container_and_signature_evidence(self):
        self.assert_bytes_at_va(0x004B26F9, bytes.fromhex("c6 45 e4 5a"))
        self.assert_bytes_at_va(0x004B26FD, bytes.fromhex("c6 45 f8 58"))
        self.assert_bytes_at_va(0x004B275C, bytes.fromhex("68 50 c3 00 00"))
        self.assert_bytes_at_va(0x004B2919, bytes.fromhex("83 f8 5a"))
        self.assert_bytes_at_va(0x004B2930, bytes.fromhex("83 f8 58"))
        self.assert_bytes_at_va(0x004B2A66, bytes.fromhex("83 e8 7f"))
        defaults = Path(__file__).resolve().parents[1] / "GPM2" / "DEFAULTS.GPS"
        data = defaults.read_bytes()
        self.assertTrue(data.startswith(b"GPM: AWEsome!\x00"))
        self.assertTrue(data.endswith(b"GPM: Written by Steven Goodwin - (C) 1995 Edcom Ltd/Microprose\x00"))

    def test_control_metadata_forces_large_sprite_cells_and_copies_text(self):
        self.assert_bytes_at_va(0x00450393, bytes.fromhex("c1 e0 06"))
        self.assert_bytes_at_va(0x00450508, bytes.fromhex("83 c0 3c"))
        self.assert_bytes_at_va(0x00450523, bytes.fromhex("83 c0 2c"))
        self.assert_bytes_at_va(0x00450585, bytes.fromhex("89 81 90 2f 69 00"))
        self.assert_bytes_at_va(0x00450594, bytes.fromhex("89 81 94 2f 69 00"))
        self.assert_bytes_at_va(0x004505B7, bytes.fromhex("8d 04 45 10 0a 69 00"))

    def test_control_table_stride_creation_and_default_sprite_pairs(self):
        self.assert_bytes_at_va(0x0044E270, bytes.fromhex("c1 e1 06"))
        self.assert_bytes_at_va(0x0044E61A, bytes.fromhex("c7 80 94 2f 69 00 09 00 00 00"))
        self.assert_bytes_at_va(0x0044E631, bytes.fromhex("c7 80 90 2f 69 00 12 00 00 00"))
        self.assert_bytes_at_va(0x0044E6BE, bytes.fromhex("c7 80 94 2f 69 00 00 00 00 00"))
        self.assert_bytes_at_va(0x0044E76C, bytes.fromhex("ff 05 0c 76 71 00"))

    def test_common_button_edy_sizes_are_exact_60_by_44_cell_multiples(self):
        self.assertEqual(0x14A0, 2 * 0x3C * 0x2C)
        self.assertEqual(0x2940, 4 * 0x3C * 0x2C)
        self.assertEqual(0x5280, 8 * 0x3C * 0x2C)
        self.assertEqual(0xA500, 16 * 0x3C * 0x2C)
        self.assertEqual(0xB9A0, 18 * 0x3C * 0x2C)
        self.assertEqual(0xCE40, 20 * 0x3C * 0x2C)

    def test_wind_tunnel_wtd_layout_is_count_plus_mouse_pairs(self):
        self.assertEqual(2402, 2 + 0x960)
        self.assertEqual(0x960 // 4, 600)
        self.assert_bytes_at_va(0x0045D52C, bytes.fromhex("68 60 09 00 00 68 00 06 68 00"))
        self.assert_bytes_at_va(0x0045DC62, bytes.fromhex("66 89 04 8d 00 06 68 00"))
        self.assert_bytes_at_va(0x0045DC80, bytes.fromhex("66 ff 05 e4 09 69 00"))
        self.assert_bytes_at_va(0x0045DCB9, bytes.fromhex("68 60 09 00 00 68 00 06 68 00"))

    def test_dynamic_selector3_buffer_is_reused_for_screen_assets(self):
        self.assert_bytes_at_va(0x004A780E, bytes.fromhex("a1 f0 3c 71 00"))
        self.assert_bytes_at_va(0x004FA496, bytes.fromhex("a1 f0 3c 71 00"))
        self.assert_bytes_at_va(0x0052F289, bytes.fromhex("a1 f0 3c 71 00"))
        self.assertEqual(0x6270, 25200)

    def test_genlarge_sprite_file_is_twenty_60_by_44_cells(self):
        self.assertEqual(0xCE40, 20 * 0x3C * 0x2C)
        self.assertEqual(0x14A0, 2 * 0x3C * 0x2C)
        self.assertEqual(0x7BC0 // (0x3C * 0x2C), 12)
        self.assertEqual(0x9060 // (0x3C * 0x2C), 14)
        self.assert_bytes_at_va(0x0046599B, bytes.fromhex("68 a0 14 00 00 a1 38 e7 6b 00 05 60 90 00 00"))
        self.assert_bytes_at_va(0x004659C3, bytes.fromhex("68 a0 14 00 00 a1 38 e7 6b 00 05 c0 7b 00 00"))

    def test_mini_std_sprite_file_is_four_20_by_20_cells(self):
        self.assertEqual(0x640, 4 * 0x14 * 0x14)
        self.assertEqual(0x960, 6 * 0x14 * 0x14)
        self.assert_bytes_at_va(0x0044809C, bytes.fromhex("68 90 73 6f 00 6a 14 6a 14"))
        self.assert_bytes_at_va(0x004480C1, bytes.fromhex("6a 01"))
        self.assert_bytes_at_va(0x004DFD0E, bytes.fromhex("6a 02"))
        self.assert_bytes_at_va(0x004DFFE6, bytes.fromhex("6a 03"))

    def test_red_over_sprite_file_is_two_60_by_44_cells(self):
        self.assertEqual(0x14A0, 2 * 0x3C * 0x2C)
        self.assert_bytes_at_va(0x0044F3FB, bytes.fromhex("68 20 5f 69 00 6a 2c 6a 3c"))
        self.assert_bytes_at_va(0x0044F41B, bytes.fromhex("68 20 5f 69 00 6a 2c 6a 3c"))

    def test_hexhots_sprite_file_is_16_by_16_cell_pairs(self):
        self.assertEqual(0x5400, 84 * 0x10 * 0x10)
        self.assert_bytes_at_va(0x0044A61B, bytes.fromhex("68 50 74 69 00 6a 10 6a 10"))
        self.assert_bytes_at_va(0x0044A65D, bytes.fromhex("68 50 74 69 00 6a 10 6a 10"))
        self.assert_bytes_at_va(0x0044A5E2, bytes.fromhex("8b 45 08 03 c0 03 05 3c 74 69 00"))

    def test_extended_panel_cells_21_and_22_are_used_by_dropdowns(self):
        self.assertEqual(0x5C00 // (0x20 * 0x20), 23)
        self.assert_bytes_at_va(0x00448C83, bytes.fromhex("6a 15"))
        self.assert_bytes_at_va(0x004489FA, bytes.fromhex("6a 16"))

    def test_palette_map_files_and_overlay_lookup_evidence(self):
        self.assert_bytes_at_va(0x004089D4, bytes.fromhex("05 00 04 00 00"))
        self.assert_bytes_at_va(0x00408ABC, bytes.fromhex("05 00 0e 00 00"))
        self.assert_bytes_at_va(0x0040981C, bytes.fromhex("c7 45 c0 00 01 00 00"))
        self.assert_bytes_at_va(0x0040984D, bytes.fromhex("c7 45 dc 00 0c 00 00"))
        self.assert_bytes_at_va(0x0040987E, bytes.fromhex("8b 45 18 0f af 45 14 0f af 45 08"))
        self.assert_bytes_at_va(0x004098DF, bytes.fromhex("83 f8 06"))
        self.assert_bytes_at_va(0x00409915, bytes.fromhex("8a 84 08 e0 d6 6b 00"))

    def test_general_sprite_blitter_zero_transparency_evidence(self):
        self.assert_bytes_at_va(0x004092A4, bytes.fromhex("85 c0"))
        self.assert_bytes_at_va(0x004092D4, bytes.fromhex("81 05 f4 a6 6b 00 80 02 00 00"))

    def test_startup_allocation_sizes_and_screen_copy_stride(self):
        self.assert_bytes_at_va(0x00407F60, bytes.fromhex("c7 45 c8 80 7b 04 00"))
        self.assert_bytes_at_va(0x00407F67, bytes.fromhex("c7 45 cc 40 ce 00 00"))
        self.assert_bytes_at_va(0x00407F8A, bytes.fromhex("c7 45 e0 80 67 00 00"))
        self.assert_bytes_at_va(0x00407F98, bytes.fromhex("c7 45 e8 30 f2 00 00"))
        self.assert_bytes_at_va(0x00407F05, bytes.fromhex("8d 04 80 c1 e0 07"))
        self.assert_bytes_at_va(0x00407F29, bytes.fromhex("8d 04 80 c1 e0 07"))

    def test_pcx_loader_header_quirks_and_missing_file_fill(self):
        self.assert_bytes_at_va(0x00411EC8, bytes.fromhex("0f be 85 64 f7 ff ff 3d a0 00 00 00"))
        self.assert_bytes_at_va(0x00411EDA, bytes.fromhex("0f be 85 65 f7 ff ff 83 f8 05"))
        self.assert_bytes_at_va(0x00411F59, bytes.fromhex("0f bf 85 6e f7 ff ff"))
        self.assert_bytes_at_va(0x00411FBE, bytes.fromhex("0f bf 85 a6 f7 ff ff"))
        self.assert_bytes_at_va(0x00411E7E, bytes.fromhex("81 bd 60 f7 ff ff 80 7b 04 00"))

    def test_pcx_loader_positioning_and_update_flag_evidence(self):
        self.assert_bytes_at_va(0x00411F8C, bytes.fromhex("f6 45 1c 02"))
        self.assert_bytes_at_va(0x00411FC8, bytes.fromhex("f6 45 1c 01"))
        self.assert_bytes_at_va(0x00411FF5, bytes.fromhex("f6 45 1c 40"))
        self.assert_bytes_at_va(0x004122EA, bytes.fromhex("f6 45 1d 01"))
        self.assert_bytes_at_va(0x0041234F, bytes.fromhex("f6 45 1c 04"))

    def test_pcx_rle_decoder_core_evidence(self):
        self.assert_bytes_at_va(0x00412563, bytes.fromhex("25 c0 00 00 00 3c c0"))
        self.assert_bytes_at_va(0x00412573, bytes.fromhex("83 e0 3f"))
        self.assert_bytes_at_va(0x004125D4, bytes.fromhex("81 45 08 80 02 00"))
        self.assert_bytes_at_va(0x0041264C, bytes.fromhex("85 c0"))
        self.assert_bytes_at_va(0x004126A4, bytes.fromhex("ff 45 08"))

    def test_profit_loss_screen_validates_transaction_category_slots(self):
        self.assertEqual(0x0069F5A6 - 0x0069F59A, 3 * 4)
        self.assertEqual(0x0069F58A - 0x0069F51A, 28 * 4)
        self.assertEqual(0x0069F60A - 0x0069F59A, 28 * 4)
        self.assert_bytes_at_va(0x00471C36, bytes.fromhex("8b 04 85 0a f6 69 00"))
        self.assert_bytes_at_va(0x00471C7C, bytes.fromhex("8b 04 85 8a f5 69 00"))
        rows = {}
        for line in (ROOT / "analysis" / "ghidra" / "baseline-initial" / "exports" / "resource-strings.tsv").read_text(encoding="utf-8").splitlines()[1:]:
            parts = line.split("	")
            if len(parts) == 5:
                rows[int(parts[0])] = parts[4]
        self.assertEqual(rows[2150], '"Sponsors (Regular) :"')
        self.assertEqual(rows[2159], '"Prize Money:"')
        self.assertEqual(rows[2171], '"Drivers:"')
        self.assertEqual(rows[2187], '"Fines:"')
        self.assertEqual(rows[2371], '"Overheads"')
        self.assertEqual(rows[10092], '"Sponsors (Drivers) :"')

    def test_save_core_schema_sizes_and_record_division(self):
        self.assertEqual(0xCA90 // 0xE78, 14)
        self.assertEqual(0xCA90 % 0xE78, 0)
        self.assertEqual(0x3504 // 0xAE, 78)
        self.assertEqual(0x3504 % 0xAE, 0)
        self.assertEqual(0x118 // 0x14, 14)
        self.assertEqual(0x980 // 0x4C, 32)
        self.assertEqual(0x9C0 // 0x4E, 32)
        self.assertEqual(0xB90 // 0x94, 20)
        self.assert_bytes_at_va(0x004AF71F, bytes.fromhex("68 90 ca 00 00"))
        self.assert_bytes_at_va(0x004AF733, bytes.fromhex("68 04 35 00 00"))
        self.assert_bytes_at_va(0x004AF809, bytes.fromhex("6a 10"))
        self.assert_bytes_at_va(0x004AF80B, bytes.fromhex("68 68 d1 71 00"))
        self.assert_bytes_at_va(0x004AF814, bytes.fromhex("e8 27 e2 ff ff"))

    def test_save_version_and_conditional_state_schema_evidence(self):
        self.assert_bytes_at_va(0x004AF894, bytes.fromhex("68 c8 91 71 00"))
        self.assert_bytes_at_va(0x004AF899, bytes.fromhex("68 70 b2 61 00"))
        self.assert_bytes_at_va(0x004AF8A6, bytes.fromhex("85 c0"))
        self.assert_bytes_at_va(0x004AFC37, bytes.fromhex("0f bf 45 fc 83 f8 03"))
        self.assert_bytes_at_va(0x004AFC44, bytes.fromhex("6a 27"))
        self.assert_bytes_at_va(0x004AFC5A, bytes.fromhex("6a 27"))
        self.assert_bytes_at_va(0x004AFC9F, bytes.fromhex("b9 25 00 00 00"))
        self.assert_bytes_at_va(0x004AFCA4, bytes.fromhex("f3 a5"))
        self.assert_bytes_at_va(0x004AFCB2, bytes.fromhex("e8 a9 0f f8 ff"))

    def test_new_game_database_is_procedurally_initialized(self):
        self.assertEqual(0x67B // 0x15, 79)
        self.assertEqual(0x67B % 0x15, 0)
        self.assertEqual(0x200 // 0x20, 16)
        self.assertEqual(0x200 % 0x20, 0)
        self.assert_bytes_at_va(0x0043B8D9, bytes.fromhex("c6 05 39 74 69 00 01"))
        self.assert_bytes_at_va(0x0043B909, bytes.fromhex("e8 12 13 ff ff"))
        self.assert_bytes_at_va(0x0042D9D5, bytes.fromhex("83 bd 88 fd ff ff 20"))
        self.assert_bytes_at_va(0x0042DC53, bytes.fromhex("83 bd 88 fd ff ff 20"))
        self.assert_bytes_at_va(0x0042DECE, bytes.fromhex("83 bd 88 fd ff ff 20"))
        self.assert_bytes_at_va(0x0042E149, bytes.fromhex("83 bd 88 fd ff ff 20"))
        self.assert_bytes_at_va(0x0042E3FC, bytes.fromhex("83 bd 88 fd ff ff 4e"))
        self.assert_bytes_at_va(0x00430717, bytes.fromhex("83 bd 88 fd ff ff 4e"))

    def test_race_save_schema_inventory_and_allocation_evidence(self):
        rows = (ROOT / "analysis" / "race-save-schema.tsv").read_text(encoding="utf-8").splitlines()[1:]
        self.assertEqual(len(rows), 121)
        self.assertEqual(rows[0].split("\t"), ["1", "2", "local_8"])
        self.assertEqual(rows[3].split("\t"), ["4", "local_c & 0xffff", "DAT_00638ba8"])
        self.assertEqual(rows[5].split("\t"), ["6", "local_c & 0xffff", "&DAT_006515b0"])
        self.assertEqual(rows[6].split("\t"), ["7", "0x1f8", "&DAT_006907e0"])
        self.assertEqual(rows[-1].split("\t"), ["121", "2", "&DAT_0061b262"])
        self.assertEqual(0x27 * 0x606, 0xEAEA)
        self.assertEqual(0x1F8, 14 * 36)
        self.assertEqual(0x222, 14 * 39)
        self.assertEqual(0xDB6, 39 * 90)
        self.assertEqual(0x138, 8 * 39)
        self.assertEqual(0x186, 10 * 39)
        self.assert_bytes_at_va(0x004A7790, bytes.fromhex("68 06 06 00 00"))
        self.assert_bytes_at_va(0x004A7795, bytes.fromhex("6a 27"))
        self.assert_bytes_at_va(0x004A779F, bytes.fromhex("a3 a8 8b 63 00"))
        self.assert_bytes_at_va(0x004A77A9, bytes.fromhex("a3 3c e5 66 00"))
        self.assert_bytes_at_va(0x004A77AE, bytes.fromhex("68 80 7b 04 00"))

    def test_race_save_header_and_variable_length_evidence(self):
        self.assert_bytes_at_va(0x004B07F9, bytes.fromhex("66 c7 45 fc 01 00"))
        self.assert_bytes_at_va(0x004B081F, bytes.fromhex("66 c7 45 fc 00 00"))
        self.assert_bytes_at_va(0x004B08A0, bytes.fromhex("66 c7 45 f8 5c 05"))
        self.assert_bytes_at_va(0x004B0877, bytes.fromhex("8b 45 f8 25 ff ff 00 00 50 a1 a8 8b 63 00"))
        self.assert_bytes_at_va(0x004B1819, bytes.fromhex("c6 05 4e 60 64 00 00"))
        self.assert_bytes_at_va(0x004B1840, bytes.fromhex("e8 3b 5f ff ff"))
        self.assert_bytes_at_va(0x004B1855, bytes.fromhex("8b 45 f8 25 ff ff 00 00 50 a1 a8 8b 63 00"))

    def test_race_car_identity_and_tyre_initialization_bytes(self):
        self.assert_bytes_at_va(0x00488B2A, bytes.fromhex("66 89 44 11 24"))
        self.assert_bytes_at_va(0x00488B4F, bytes.fromhex("88 54 08 26"))
        self.assert_bytes_at_va(0x00488BAB, bytes.fromhex("66 89 44 11 22"))
        self.assert_bytes_at_va(0x00488C18, bytes.fromhex("c6 44 08 21 00"))
        self.assert_bytes_at_va(0x00488E50, bytes.fromhex("66 c7 84 08 02 05 00 00 00 00"))
        self.assert_bytes_at_va(0x004891E7, bytes.fromhex("c6 84 08 17 05 00 00 09"))
        self.assert_bytes_at_va(0x00489204, bytes.fromhex("c6 84 08 19 05 00 00 64"))
        self.assert_bytes_at_va(0x00489221, bytes.fromhex("c6 84 08 18 05 00 00 00"))
        self.assert_bytes_at_va(0x0048923E, bytes.fromhex("c6 84 08 11 05 00 00 00"))

    def test_ttd_grid_word_to_car_state_mapping_bytes(self):
        self.assert_bytes_at_va(0x004880C9, bytes.fromhex("66 89 44 11 04"))
        self.assert_bytes_at_va(0x00488118, bytes.fromhex("66 89 44 11 02"))
        self.assert_bytes_at_va(0x00488142, bytes.fromhex("66 89 44 11 0a"))
        self.assert_bytes_at_va(0x0048816A, bytes.fromhex("66 89 44 11 66"))
        self.assert_bytes_at_va(0x0048819E, bytes.fromhex("66 89 44 11 62"))
        self.assert_bytes_at_va(0x004881F9, bytes.fromhex("66 89 44 11 1c"))
        self.assert_bytes_at_va(0x00488219, bytes.fromhex("66 89 44 11 1e"))
        self.assert_bytes_at_va(0x00488236, bytes.fromhex("66 89 44 11 0c"))

    def test_grid_seed_scan_and_initialization_bytes(self):
        self.assert_bytes_at_va(0x00487F82, bytes.fromhex("83 7d fc 1a"))
        self.assert_bytes_at_va(0x00487F9B, bytes.fromhex("83 7d e8 27"))
        self.assert_bytes_at_va(0x00487FEC, bytes.fromhex("83 f8 08"))
        self.assert_bytes_at_va(0x00487FFF, bytes.fromhex("83 7d e8 27"))
        self.assert_bytes_at_va(0x00488084, bytes.fromhex("fe 80 fa 15 65 00"))
        self.assert_bytes_at_va(0x004880A2, bytes.fromhex("66 c7 44 08 68 00 00"))
        self.assert_bytes_at_va(0x004881BB, bytes.fromhex("66 c7 44 08 28 00 00"))
        self.assert_bytes_at_va(0x004881D7, bytes.fromhex("66 c7 44 08 1a 00 00"))
        self.assert_bytes_at_va(0x00488250, bytes.fromhex("66 c7 84 08 e8 04 00 00 00 00"))
        self.assert_bytes_at_va(0x0048831D, bytes.fromhex("66 c7 84 08 f0 04 00 00 00 00"))
        self.assert_bytes_at_va(0x004883EA, bytes.fromhex("66 c7 84 08 f8 04 00 00 0f 27"))

    def test_timing_sentinel_and_best_lap_copy_bytes(self):
        self.assert_bytes_at_va(0x00488DF3, bytes.fromhex("66 c7 84 08 fc 04 00 00 0f 27"))
        self.assert_bytes_at_va(0x00488E12, bytes.fromhex("66 c7 84 08 fe 04 00 00 0f 27"))
        self.assert_bytes_at_va(0x00488E31, bytes.fromhex("66 c7 84 08 00 05 00 00 0f 27"))
        self.assert_bytes_at_va(0x00498D9B, bytes.fromhex("66 8b 84 08 e4 04 00 00"))
        self.assert_bytes_at_va(0x00498DB8, bytes.fromhex("66 89 84 11 f4 04 00 00"))
        self.assert_bytes_at_va(0x00498DD5, bytes.fromhex("66 8b 84 08 e6 04 00 00"))
        self.assert_bytes_at_va(0x00498DF2, bytes.fromhex("66 89 84 11 f6 04 00 00"))
        self.assert_bytes_at_va(0x00498E0F, bytes.fromhex("66 8b 84 08 e8 04 00 00"))
        self.assert_bytes_at_va(0x00498E2C, bytes.fromhex("66 89 84 11 f8 04 00 00"))
        self.assert_bytes_at_va(0x00499F36, bytes.fromhex("66 c7 84 08 e8 04 00 00 00 00"))
        self.assert_bytes_at_va(0x00499F55, bytes.fromhex("66 c7 84 08 e6 04 00 00 00 00"))
        self.assert_bytes_at_va(0x00499F74, bytes.fromhex("66 c7 84 08 e4 04 00 00 00 00"))

    def test_speed_and_zone_sample_array_bytes(self):
        self.assert_bytes_at_va(0x004A1136, bytes.fromhex("3d dc 00 00 00"))
        self.assert_bytes_at_va(0x004A11DE, bytes.fromhex("88 84 11 82 00 00 00"))
        self.assert_bytes_at_va(0x004A121B, bytes.fromhex("88 84 11 b2 02 00 00"))
        self.assert_bytes_at_va(0x004A1A13, bytes.fromhex("68 18 01 00 00"))
        self.assert_bytes_at_va(0x004A1A48, bytes.fromhex("05 9a 01 00 00"))
        self.assert_bytes_at_va(0x004A1A8B, bytes.fromhex("05 ca 03 00 00"))
        self.assert_bytes_at_va(0x004A1AFB, bytes.fromhex("68 18 01 00 00"))
        self.assert_bytes_at_va(0x0052050B, bytes.fromhex("81 7d 84 18 01 00 00"))
        self.assert_bytes_at_va(0x005206D5, bytes.fromhex("88 84 11 b2 02 00 00"))
        self.assert_bytes_at_va(0x00520700, bytes.fromhex("88 84 11 ca 03 00 00"))
        self.assert_bytes_at_va(0x00489131, bytes.fromhex("68 dc 00 00 00"))
        self.assert_bytes_at_va(0x0048915B, bytes.fromhex("68 dc 00 00 00"))

    def test_manufacturing_rates_use_three_personnel_roles(self):
        self.assert_bytes_at_va(0x004C2D53, bytes.fromhex("0f be 04 85 40 3d 6b"))
        self.assert_bytes_at_va(0x004C2DDC, bytes.fromhex("0f bf 84 41 a0 ee 69 00"))
        self.assert_bytes_at_va(0x004C2DF7, bytes.fromhex("0f bf 0c 8d 9c ee 69"))
        self.assert_bytes_at_va(0x004C2E06, bytes.fromhex("b9 90 01 00 00"))
        self.assert_bytes_at_va(0x004C2EBA, bytes.fromhex("0f bf 84 41 b8 ee 69 00"))
        self.assert_bytes_at_va(0x004C2ED5, bytes.fromhex("0f bf 0c 8d b4 ee 69"))
        self.assert_bytes_at_va(0x004C2F93, bytes.fromhex("0f bf 84 41 d0 ee 69 00"))
        self.assert_bytes_at_va(0x004C2FAE, bytes.fromhex("0f bf 0c 8d cc ee 69"))

    def test_manufacturing_allocation_budget_controls(self):
        self.assert_bytes_at_va(0x00476704, bytes.fromhex("0f bf 84 81 9c ee 69 00"))
        self.assert_bytes_at_va(0x00476738, bytes.fromhex("66 ff 84 81 9c ee 69 00"))
        self.assert_bytes_at_va(0x004767F2, bytes.fromhex("0f bf 84 c8 a0 ee 69 00"))
        self.assert_bytes_at_va(0x00476857, bytes.fromhex("66 ff 84 c8 a0 ee 69 00"))
        self.assert_bytes_at_va(0x00476AEB, bytes.fromhex("0f bf 84 81 9e ee 69 00"))
        self.assert_bytes_at_va(0x00476B20, bytes.fromhex("0f bf 8c 51 a0 ee 69 00"))

    def test_manufacturing_completed_line_blocks_adjustment(self):
        self.assert_bytes_at_va(0x0047654C, bytes.fromhex("0f bf 84 81 9c ee 69 00"))
        self.assert_bytes_at_va(0x004765EB, bytes.fromhex("b8 64 00 00 00"))
        self.assert_bytes_at_va(0x00478F2E, bytes.fromhex("8a 84 81 50 f0 69 00"))
        self.assert_bytes_at_va(0x00478F3A, bytes.fromhex("83 f8 64"))

    def test_technology_level_byte_display_scaling(self):
        self.assert_bytes_at_va(0x00463279, bytes.fromhex("8a 84 88 3d f0 69 00"))

    def test_technology_copy_and_trade_indexing(self):
        self.assert_bytes_at_va(0x00464AB0, bytes.fromhex("8a 84 88 3d f0 69 00"))
        self.assert_bytes_at_va(0x00464B1A, bytes.fromhex("88 84 91 3d f0 69 00"))
        self.assert_bytes_at_va(0x00464D2D, bytes.fromhex("8a 84 81 50 f0 69 00"))
        self.assert_bytes_at_va(0x00464D52, bytes.fromhex("8a 84 81 50 f0 69 00"))

    def test_covert_technology_acquisition_mode(self):
        self.assert_bytes_at_va(0x00463B39, bytes.fromhex("81 3d 00 5f 69 00 10 91 45 00"))
        self.assert_bytes_at_va(0x00463B4E, bytes.fromhex("83 e8 13"))
        self.assert_bytes_at_va(0x0046448E, bytes.fromhex("83 7d fc 04"))
        self.assert_bytes_at_va(0x004644A8, bytes.fromhex("c6 05 96 03 68 00 01"))

    def test_covert_acquisition_penalty_escalation(self):
        self.assert_bytes_at_va(0x00463F91, bytes.fromhex("8a 04 85 50 eb 69 00"))
        self.assert_bytes_at_va(0x00463FB3, bytes.fromhex("66 8b 04 85 24 f6 69 00"))
        self.assert_bytes_at_va(0x00464003, bytes.fromhex("b9 ff 7f 00 00"))
        self.assert_bytes_at_va(0x00477B7E, bytes.fromhex("c6 05 96 03 68 00 00"))

    def test_security_enquiry_rating_and_failure_mask(self):
        self.assert_bytes_at_va(0x0047732D, bytes.fromhex("8a 0c 8d 50 eb 69"))
        self.assert_bytes_at_va(0x00477576, bytes.fromhex("66 8b 04 85 26 f6 69 00"))
        self.assert_bytes_at_va(0x004775A9, bytes.fromhex("66 89 04 8d 26 f6 69"))
        self.assert_bytes_at_va(0x004779C2, bytes.fromhex("8a 0c 8d 50 eb 69"))
        self.assert_bytes_at_va(0x00477A53, bytes.fromhex("66 8b 04 85 26 f6 69 00"))

    def test_security_state_reset_and_adviser_clamp(self):
        self.assert_bytes_at_va(0x004B833C, bytes.fromhex("66 c7 04 85 26 f6 69 00 00 00"))
        self.assert_bytes_at_va(0x00430D25, bytes.fromhex("66 c7 04 85 26 f6 69 00 00 00"))
        self.assert_bytes_at_va(0x00430D42, bytes.fromhex("66 c7 04 85 24 f6 69 00 00 00"))
        self.assert_bytes_at_va(0x004F2131, bytes.fromhex("c6 04 85 50 eb 69 00 05"))

    def test_security_adviser_record_initialization(self):
        self.assert_bytes_at_va(0x0042D688, bytes.fromhex("66 c7 05 4e fa 6d 00 09 00"))
        self.assert_bytes_at_va(0x0042D691, bytes.fromhex("c7 05 50 fa 6d 00 10 27 00 00"))
        self.assert_bytes_at_va(0x0042D6D4, bytes.fromhex("66 c7 05 de fa 6d 00 00 00"))
        self.assert_bytes_at_va(0x0042D6DD, bytes.fromhex("c7 05 e0 fa 6d 00 e8 03 00 00"))

    def test_security_adviser_contract_writes(self):
        self.assert_bytes_at_va(0x004F4901, bytes.fromhex("88 04 8d 51 eb 69 00"))
        self.assert_bytes_at_va(0x004F493D, bytes.fromhex("88 04 8d 52 eb 69 00"))
        self.assert_bytes_at_va(0x004F4960, bytes.fromhex("88 04 8d 50 eb 69 00"))
        self.assert_bytes_at_va(0x004F4984, bytes.fromhex("89 04 8d 54 eb 69 00"))
        self.assert_bytes_at_va(0x004F2BCF, bytes.fromhex("c6 04 85 50 eb 69 00 05"))

    def test_security_contract_race_processing(self):
        self.assert_bytes_at_va(0x004CC312, bytes.fromhex("fe 0c 85 52 eb 69 00"))
        self.assert_bytes_at_va(0x004CC3E8, bytes.fromhex("c6 04 85 50 eb 69 00 05"))
        self.assert_bytes_at_va(0x004CC46B, bytes.fromhex("c6 04 85 51 eb 69 00 10"))
        self.assert_bytes_at_va(0x004CC4A0, bytes.fromhex("88 04 8d 52 eb 69 00"))

    def test_finance_ledger_categories_and_signs(self):
        self.assert_bytes_at_va(0x004753AA, bytes.fromhex("83 7d 0c 09"))
        self.assert_bytes_at_va(0x004753B4, bytes.fromhex("83 7d 0c 1c"))
        self.assert_bytes_at_va(0x004753BE, bytes.fromhex("83 7d 0c 1e"))
        self.assert_bytes_at_va(0x00475359, bytes.fromhex("01 84 8a 1a f5 69 00"))
        self.assert_bytes_at_va(0x0047537C, bytes.fromhex("01 84 8a 9a f5 69 00"))

    def test_technology_manufacturing_progress_state(self):
        self.assert_bytes_at_va(0x004C1FAF, bytes.fromhex("83 f8 64"))
        self.assert_bytes_at_va(0x004C2233, bytes.fromhex("39 94 81 5a f0 69 00"))
        self.assert_bytes_at_va(0x004C2262, bytes.fromhex("01 84 8a 5a f0 69 00"))
        self.assert_bytes_at_va(0x004C279C, bytes.fromhex("66 c7 84 81 a0 ee 69 00 00 00"))
        self.assert_bytes_at_va(0x004C2B71, bytes.fromhex("c6 84 81 50 f0 69 00 64"))

    def test_development_allocation_control_writes(self):
        self.assert_bytes_at_va(0x00462510, bytes.fromhex("8a 84 81 6d eb 69 00"))
        self.assert_bytes_at_va(0x004627B8, bytes.fromhex("c6 84 81 f2 eb 69 00 01"))
        self.assert_bytes_at_va(0x00462834, bytes.fromhex("e8 a7 f7 ff ff"))
        self.assert_bytes_at_va(0x004628DD, bytes.fromhex("fe 00"))
        self.assert_bytes_at_va(0x0046290C, bytes.fromhex("fe 08"))
        self.assert_bytes_at_va(0x00462898, bytes.fromhex("88 01"))

    def test_development_input_display_pairing(self):
        self.assert_bytes_at_va(0x004556E6, bytes.fromhex("8b 04 85 52 f1 69 00"))
        self.assert_bytes_at_va(0x00455705, bytes.fromhex("8b 04 85 4e f1 69 00"))

    def test_component_development_progress_logic(self):
        self.assert_bytes_at_va(0x004BA193, bytes.fromhex("0f af 04 8d 4e f1 69 00 b9 64 00 00 00 99"))
        self.assert_bytes_at_va(0x004BA1F0, bytes.fromhex("66 89 84 8a 80 eb 69 00"))
        self.assert_bytes_at_va(0x004BA24B, bytes.fromhex("3b c1"))
        self.assert_bytes_at_va(0x004BA338, bytes.fromhex("fe 84 81 6d eb 69 00"))
        self.assert_bytes_at_va(0x004BA38C, bytes.fromhex("3b c1"))
        self.assert_bytes_at_va(0x004BA3CD, bytes.fromhex("83 3c 45 50 22 6b 00 00"))
        self.assert_bytes_at_va(0x004BA40A, bytes.fromhex("83 f8 10"))

    def test_part_development_row_maintenance(self):
        self.assert_bytes_at_va(0x004BF7F0, bytes.fromhex("83 7d 0c 0a"))
        self.assert_bytes_at_va(0x004BF7FA, bytes.fromhex("83 7d 0c 12"))
        self.assert_bytes_at_va(0x004BF822, bytes.fromhex("83 3c 45 50 22 6b 00 00"))
        self.assert_bytes_at_va(0x004BF86A, bytes.fromhex("8a 45 f4 8b 4d fc 88 01"))

    def test_part_performance_table_copy_loop(self):
        self.assert_bytes_at_va(0x0043ADF8, bytes.fromhex("83 7d f8 13"))
        self.assert_bytes_at_va(0x0043AE17, bytes.fromhex("83 bd 34 fb ff ff 10"))
        self.assert_bytes_at_va(0x0043AE3D, bytes.fromhex("66 89 04 4d 54 22 6b 00"))
        rows = (ROOT / "analysis" / "part-performance-values.tsv").read_text(encoding="utf-8").splitlines()
        self.assertEqual(len(rows), 20)
        self.assertEqual(rows[1].split("	")[2:], ["15", "15", "15", "16", "16", "17", "16", "16", "15", "15", "14", "14", "13", "12", "10", "8"])
        self.assertEqual(rows[11].split("	")[2:], ["10", "9", "8", "7", "6", "5", "4", "-1", "-1", "-1", "-1", "-1", "-1", "-1", "-1", "-1"])
        self.assertEqual(rows[19].split("	")[2:], ["20", "19", "-1", "-1", "-1", "-1", "-1", "-1", "-1", "-1", "-1", "-1", "-1", "-1", "-1", "-1"])

    def test_part_cost_generation_and_performance_reads(self):
        self.assert_bytes_at_va(0x0042C4C4, bytes.fromhex("83 bd d8 fe ff ff 13"))
        self.assert_bytes_at_va(0x0042C838, bytes.fromhex("89 84 49 50 22 6b 00"))
        self.assert_bytes_at_va(0x0042C874, bytes.fromhex("8b 04 45 50 22 6b 00"))
        self.assert_bytes_at_va(0x0042C893, bytes.fromhex("89 04 4d 50 22 6b 00"))
        self.assert_bytes_at_va(0x00459EE2, bytes.fromhex("8d 04 40 0f bf 04 45 54 22 6b 00"))
        self.assert_bytes_at_va(0x0045A1B7, bytes.fromhex("81 45 fc e8 00 00 00"))

    def test_part_purchase_cost_and_condition_writes(self):
        self.assert_bytes_at_va(
            0x0045BCE3,
            bytes.fromhex("8b 45 10 c1 e0 04 03 45 14 8d 04 40 8b 04 45 50 22 6b 00"),
        )
        self.assert_bytes_at_va(0x0045BD15, bytes.fromhex("39 0c 85 ec f4 69 00"))
        self.assert_bytes_at_va(0x0045BD73, bytes.fromhex("66 c7 84 08 ae 47 6b 00 64 00"))
        self.assert_bytes_at_va(0x0045BDFC, bytes.fromhex("66 89 84 11 f4 47 6b 00"))
        self.assert_bytes_at_va(0x0045BE66, bytes.fromhex("88 84 8a 59 f1 69 00"))
        self.assert_bytes_at_va(0x0045BE16, bytes.fromhex("e8 a5 af ff ff"))

    def test_component_name_table_exactly_28_entries(self):
        table = bytes.fromhex(
            "a8 d1 71 00 bc d1 71 00 cc d1 71 00 d8 d1 71 00 "
            "e4 d1 71 00 f4 d1 71 00 04 d2 71 00 0c d2 71 00 "
            "1c d2 71 00 2c d2 71 00 38 d2 71 00 44 d2 71 00 "
            "50 d2 71 00 58 d2 71 00 64 d2 71 00 70 d2 71 00 "
            "80 d2 71 00 88 d2 71 00 90 d2 71 00 9c d2 71 00 "
            "b0 d2 71 00 c4 d2 71 00 cc d2 71 00 e0 d2 71 00 "
            "e8 d2 71 00 00 d3 71 00 18 d3 71 00 2c d3 71 00"
        )
        self.assertEqual(self.data[0x145530:0x145530 + len(table)], table)
        self.assertEqual(self.data[0x145530 + len(table):0x145530 + len(table) + 4], b"Dyna")

    def test_testing_action_callback_state_writes(self):
        self.assert_bytes_at_va(
            0x00459C66, bytes.fromhex("ba 01 00 00 00 8a 4d d8 d3 e2 33 c2")
        )
        self.assert_bytes_at_va(0x00459C8D, bytes.fromhex("66 89 84 11 94 47 6b 00"))
        self.assert_bytes_at_va(
            0x004588B4, bytes.fromhex("a1 10 76 71 00 83 c0 06 a3 9c c9 69 00")
        )
        self.assert_bytes_at_va(0x00455B3A, bytes.fromhex("c7 05 9c c9 69 00 0a 00 00 00"))

    def test_testing_subscreen_loader_pins(self):
        self.assert_bytes_at_va(0x0046A1C3, bytes.fromhex("68 60 90 00 00"))
        self.assert_bytes_at_va(0x0046A24F, bytes.fromhex("e8 0c 00 00 00"))
        self.assert_bytes_at_va(0x00458C70, bytes.fromhex("68 40 ce 00 00"))
        self.assert_bytes_at_va(0x00458D78, bytes.fromhex("e8 13 00 00 00"))
        self.assert_bytes_at_va(0x004571CD, bytes.fromhex("68 00 0a 00 00"))
        self.assert_bytes_at_va(0x004572A1, bytes.fromhex("e8 0a 00 00 00"))
        self.assert_bytes_at_va(0x00453C63, bytes.fromhex("68 00 0a 00 00"))
        self.assert_bytes_at_va(0x00453DA1, bytes.fromhex("e8 0a 00 00 00"))

    def test_testing_screen_action_jump_table(self):
        self.assert_bytes_at_va(0x00467E0C, bytes.fromhex("83 f8 07"))
        self.assert_bytes_at_va(0x00467FE7, bytes.fromhex("ff 24 85 ee 7f 46 00"))
        self.assert_bytes_at_va(
            0x00467FEE,
            bytes.fromhex(
                "76 7e 46 00 e5 7e 46 00 ef 7e 46 00 4e 7f 46 00 "
                "6e 7f 46 00 84 7f 46 00 9a 7f 46 00 b0 7f 46 00"
            ),
        )
        self.assert_bytes_at_va(0x00467EDB, bytes.fromhex("e8 10 4e 09 00"))
        self.assert_bytes_at_va(0x00467EE5, bytes.fromhex("e8 26 1e 09 00"))
        self.assert_bytes_at_va(0x00467F64, bytes.fromhex("e8 07 22 00 00"))
        self.assert_bytes_at_va(0x00467F7A, bytes.fromhex("e8 e1 0c ff ff"))
        self.assert_bytes_at_va(0x00467F90, bytes.fromhex("e8 ab f1 fe ff"))
        self.assert_bytes_at_va(0x00467FA6, bytes.fromhex("e8 95 bc fe ff"))
        self.assert_bytes_at_va(0x00467FB6, bytes.fromhex("e8 f5 1d 09 00"))

    def test_regulation_generation_is_dynamic_and_serialized_state(self):
        self.assert_bytes_at_va(0x004AF9FD, bytes.fromhex("6a 60"))
        self.assert_bytes_at_va(0x004B0149, bytes.fromhex("6a 60"))
        self.assert_bytes_at_va(0x004BB321, bytes.fromhex("83 f8 0d"))
        self.assert_bytes_at_va(0x004BB32A, bytes.fromhex("e8 81 81 00 00"))
        self.assert_bytes_at_va(0x004C3675, bytes.fromhex("e8 3e 65 07 00"))
        self.assert_bytes_at_va(0x004C366F, bytes.fromhex("66 a3 02 cf 69 00"))
        self.assert_bytes_at_va(0x004C36FB, bytes.fromhex("66 a3 00 cf 69 00"))
        self.assert_bytes_at_va(0x004C3764, bytes.fromhex("66 a3 fe ce 69 00"))

    def test_staged_regulations_are_applied_without_season_table_lookup(self):
        self.assert_bytes_at_va(0x004C3A8C, bytes.fromhex("66 a3 fc ce 69 00"))
        self.assert_bytes_at_va(0x004C3B1D, bytes.fromhex("66 a3 d0 ce 69 00"))
        self.assert_bytes_at_va(0x004C3B46, bytes.fromhex("66 a3 fa ce 69 00"))
        self.assert_bytes_at_va(0x004C3B4F, bytes.fromhex("a3 08 cf 69 00"))
        self.assert_bytes_at_va(0x004C3B96, bytes.fromhex("e8 a5 00 00 00"))

    def test_calendar_type1_result_processing_dispatch_bytes(self):
        self.assert_bytes_at_va(0x004C412C, bytes.fromhex("83 b8 84 a1 5c 00 64"))
        self.assert_bytes_at_va(0x004C4158, bytes.fromhex("e8 83 1a 00 00"))
        self.assert_bytes_at_va(0x004C41FE, bytes.fromhex("e8 1d 05 00 00"))
        self.assert_bytes_at_va(0x004B83D4, bytes.fromhex("6a ff 6a 64 6a 01 6a 00 6a 01"))

    def test_calendar_type30_next_season_preview_evidence(self):
        self.assert_bytes_at_va(0x004B858C, bytes.fromhex("83 f8 09"))
        self.assert_bytes_at_va(0x004B85AC, bytes.fromhex("6a ff 6a 01 6a 00 6a 1e"))
        self.assert_bytes_at_va(0x004C452D, bytes.fromhex("e8 5e 8a 02 00"))
        self.assert_bytes_at_va(0x004ED014, bytes.fromhex("68 80 d0 4e 00"))

    def test_finance_ledger_control_types_and_clear_callers(self):
        self.assert_bytes_at_va(
            0x004752C6,
            bytes.fromhex("83 7d 0c 02 0f 8f 6d 00 00 00 83 7d 0c 01 0f 85 2f 00 00 00"),
        )
        self.assert_bytes_at_va(0x004752FB, bytes.fromhex("05 6a 0a 00 00 50 e8 e8 48 0c 00 83 c4 0c"))
        self.assert_bytes_at_va(0x0047532A, bytes.fromhex("05 ea 09 00 00 50 e8 b9 48 0c 00 83 c4 0c"))
        target = 0x004752C0
        hits = []
        text_end = TEXT_RAW_OFFSET + 0x13CB4A
        for offset in range(TEXT_RAW_OFFSET, text_end - 5):
            if self.data[offset] != 0xE8:
                continue
            source = text_va(offset)
            relative = int.from_bytes(self.data[offset + 1:offset + 5], "little", signed=True)
            if (source + 5 + relative) & 0xFFFFFFFF == target:
                hits.append(source)
        self.assertEqual(
            hits,
            [0x004306D7, 0x004753A2, 0x00477428, 0x004B8310, 0x004B8D19, 0x004B8D34, 0x004C44F4],
        )
        self.assertEqual(self.data.count(bytes.fromhex("c0 52 47 00")), 0)
        text = self.data[TEXT_RAW_OFFSET:text_end]
        self.assertEqual(text.count(bytes.fromhex("96 f5 69 00")), 0)
        self.assertEqual(text.count(bytes.fromhex("16 f6 69 00")), 0)
        self.assert_bytes_at_va(0x0042E7E1, bytes.fromhex("83 bd 88 fd ff ff 0d 0f 8d 5d 18 00 00"))
        self.assert_bytes_at_va(0x0042F5F2, bytes.fromhex("05 ea 09 00 00 50 e8 f1 a5 10 00 83 c4 0c"))
        self.assert_bytes_at_va(0x0042F624, bytes.fromhex("05 6a 0a 00 00 50 e8 bf a5 10 00 83 c4 0c"))
        self.assert_bytes_at_va(0x00430617, bytes.fromhex("83 bd 88 fd ff ff 0d 0f 8d de 00 00 00"))
        self.assert_bytes_at_va(
            0x004306CC,
            bytes.fromhex("6a 00 6a 01 8b 85 88 fd ff ff 50 e8 e4 4b 04 00 83 c4 0c"),
        )
        self.assert_bytes_at_va(
            0x004B82FE,
            bytes.fromhex("83 7d c8 0d 0f 8d 43 00 00 00 6a 00 6a 02 8b 45 c8 50 e8 ab cf fb ff 83 c4 0c"),
        )
        self.assert_bytes_at_va(
            0x004BB8E3,
            bytes.fromhex(
                "83 7d c8 0d 0f 8d 19 00 00 00 6a ff 6a 00 6a 01 8b 45 c8 50 6a 21 "
                "e8 42 83 00 00 83 c4 14 e9 da ff ff ff 6a ff 6a 64 6a 01 6a 00 "
                "6a 21 e8 2b 83 00 00"
            ),
        )
        self.assert_bytes_at_va(
            0x004C44C6,
            bytes.fromhex(
                "83 b8 84 a1 5c 00 64 0f 85 3a 00 00 00 c7 45 f4 00 00 00 00 "
                "e9 03 00 00 00 ff 45 f4 83 7d f4 0d 0f 8d 15 00 00 00 6a 00 "
                "6a 01 8b 45 f4 50 e8 c7 0d fb ff 83 c4 0c e9 de"
            ),
        )
        self.assert_bytes_at_va(
            0x004C450D,
            bytes.fromhex("83 7d f0 00 0f 84 0c 00 00 00 c7 45 fc 01 00 00 00 e9 05 00 00 00 e8 38 c3 fa ff"),
        )
        self.assert_bytes_at_va(
            0x004AF71F,
            bytes.fromhex("68 90 ca 00 00 68 30 eb 69 00 8b 45 08 50 ff 15 20 06 72 00"),
        )

    def test_finance_ledger_ordering_quirks_and_direct_accesses(self):
        self.assert_bytes_at_va(0x004B8CD4, bytes.fromhex("e8 77 ed f4 ff"))
        self.assert_bytes_at_va(0x004B8D0F, bytes.fromhex("6a 04 0f bf 05 e0 c7 6d 00 50 e8 a2 c5 fb ff 83 c4 0c"))
        self.assert_bytes_at_va(0x004B8D2A, bytes.fromhex("6a 03 0f bf 05 e0 c7 6d 00 50 e8 87 c5 fb ff 83 c4 0c"))
        self.assert_bytes_at_va(0x0047741E, bytes.fromhex("6a 16 0f bf 05 e0 c7 6d 00 50 e8 93 de ff ff 83 c4 0c"))
        self.assert_bytes_at_va(0x004774D1, bytes.fromhex("e8 7a 05 f9 ff"))
        self.assert_bytes_at_va(0x004C6E69, bytes.fromhex("83 3c 85 3a f5 69 00 00"))
        self.assert_bytes_at_va(0x004B2188, bytes.fromhex("8b 04 85 56 f5 69 00"))
        self.assert_bytes_at_va(0x004B21A9, bytes.fromhex("8b 04 85 d6 f5 69 00"))
        self.assert_bytes_at_va(0x004B22D5, bytes.fromhex("89 04 8d 56 f5 69 00"))
        self.assert_bytes_at_va(0x004B22F7, bytes.fromhex("89 04 8d d6 f5 69 00"))

    def test_security_adviser_breach_roll_and_season_end_espionage_bytes(self):
        self.assert_bytes_at_va(
            0x004BAD45,
            bytes.fromhex(
                "8a 04 85 50 eb 69 00 25 ff 00 00 00 c1 f8 01 83 c0 02 89 45 d0 "
                "e8 59 ee 07 00 0f af 45 d0 b9 ff 7f 00 00 99 f7 f9 85 c0 0f 85 6b 00 00 00"
            ),
        )
        self.assert_bytes_at_va(
            0x004BADC8,
            bytes.fromhex("8b 45 e4 50 0f bf 05 e0 c7 6d 00 50 6a 2c e8 d5 ab 02 00 83 c4 0c"),
        )
        self.assert_bytes_at_va(
            0x004BF12B,
            bytes.fromhex(
                "8a 1c 85 50 eb 69 00 43 e8 80 aa 07 00 0f af d8 b9 ff 7f 00 00 "
                "8b c3 99 f7 f9 85 c0 0f 8e 14 00 00 00 8b 45 98 50 8b 45 e8 50 "
                "8b 45 9c 50 e8 22 59 fa ff 83 c4 0c"
            ),
        )
        self.assert_bytes_at_va(
            0x004F2D99,
            bytes.fromhex("83 7d 10 01 0f 8d 05 00 00 00 e9 75 00 00 00 83 7d 10 10 0f 8e 61 00 00 00"),
        )
        self.assert_bytes_at_va(
            0x004F2D39,
            bytes.fromhex(
                "8b 45 0c 83 e8 08 99 83 e2 03 03 c2 c1 f8 02 03 c0 89 45 f8 "
                "8b 45 08 c1 e0 02 8b 84 c0 50 fa 6d 00 89 45 fc 68 fa 00 00 00 "
                "8b 45 f8 50 8b 45 fc 50 e8 f1 ef ff ff 83 c4 0c"
            ),
        )
        self.assert_bytes_at_va(
            0x004F1DC6,
            bytes.fromhex("83 7d 0c 00 0f 8c 1c 00 00 00 8b 45 10 50 8b 45 0c 50 8b 45 08 50 e8 1f ff ff ff"),
        )
        self.assert_bytes_at_va(
            0x004F1D06,
            bytes.fromhex("8b 45 0c 83 c0 64 0f af 45 08 89 45 08 b9 64 00 00 00 8b 45 08 2b d2 f7 f1 89 45 08"),
        )
        self.assert_bytes_at_va(
            0x004F1D66,
            bytes.fromhex("b8 64 00 00 00 2b 45 0c 0f af 45 08 89 45 08 b9 64 00 00 00 8b 45 08 2b d2 f7 f1 89"),
        )

    def test_gpm2_mac_bug_pins_and_fastest_lap_evidence(self):
        self.assertEqual(self.data[0x30992], 0x02)
        self.assertEqual(text_va(0x30992), 0x00431592)
        self.assertEqual(self.data[0x30996], 0x02)
        self.assertEqual(text_va(0x30996), 0x00431596)
        self.assert_bytes_at_va(
            0x0043158F,
            bytes.fromhex("c6 45 9c 02 c6 45 9d 02 c6 45 9e 0e c6 45 9f 0f"),
        )
        self.assert_bytes_at_va(
            0x00431632,
            bytes.fromhex("8b 45 8c 8a 44 05 90 8b 4d 8c c1 e1 05 88 81 fd de 69 00"),
        )
        self.assert_bytes_at_va(
            0x004AE345,
            bytes.fromhex(
                "c7 85 f4 fe ff ff 10 00 00 00 0f bf 45 fc 83 f8 01 0f 85 0a 00 00 00 "
                "c7 85 f4 fe ff ff 1e 00 00 00"
            ),
        )
        self.assert_bytes_at_va(0x004AE647, bytes.fromhex("66 c7 45 fc 03 00"))
        self.assert_bytes_at_va(0x004AEEEE, bytes.fromhex("83 f8 10 0f 8d 34 00 00 00"))
        self.assert_bytes_at_va(
            0x004F51B8,
            bytes.fromhex("8b 84 80 cc ab 58 00 50 ff 15 cc 07 72 00 8b 45 08 50 e8 21 30 00 00 83 c4 04"),
        )
        self.assert_bytes_at_va(0x0049845C, bytes.fromhex("89 04 4d 18 88 63 00 8b 45 08"))
        self.assert_bytes_at_va(
            0x00499399,
            bytes.fromhex("0f bf 04 45 18 88 63 00 50 6a 00 e8 87 9e 02 00 83 c4 20 85 c0"),
        )
        self.assert_bytes_at_va(
            0x004996D2,
            bytes.fromhex("66 8b 84 08 f4 04 00 00 66 a3 58 c4 6a 00"),
        )
        self.assert_bytes_at_va(
            0x00499770,
            bytes.fromhex("66 8b 84 08 f4 04 00 00 66 a3 28 d1 66 00"),
        )
        self.assert_bytes_at_va(
            0x0049980E,
            bytes.fromhex(
                "66 8b 84 08 f4 04 00 00 0f bf 0d 24 eb 69 00 0f bf 0c 4d 0e cf 69 00 "
                "8b d1 8d 0c c9 8d 0c 8a 66 89 04 8d 08 66 6b 00"
            ),
        )

    def test_post_race_economy_overheads_loans_and_prizes(self):
        self.assert_bytes_at_va(
            0x004B9A35,
            bytes.fromhex(
                "c7 45 fc 05 00 00 00 8b 45 e0 0f af 45 e0 0f af 45 fc 89 45 fc "
                "8b 45 fc 50 6a 1b 0f bf 05 e0 c7 6d 00 50 e8 33 b9 fb ff"
            ),
        )
        self.assert_bytes_at_va(
            0x004B9A9A,
            bytes.fromhex(
                "8a 84 81 5a eb 69 00 25 ff 00 00 00 89 45 d0 83 7d d0 00 0f 84 0d 00 00 00 "
                "8b 45 d0 8b 04 85 b0 76 71 00 01 45 f8"
            ),
        )
        self.assert_bytes_at_va(
            0x004B9AC5,
            bytes.fromhex("8b 45 f8 01 45 fc 8b 45 fc 50 6a 1b 0f bf 05 e0 c7 6d 00 50 e8 b2 b8 fb ff"),
        )
        self.assert_bytes_at_va(
            0x004BA89B,
            bytes.fromhex(
                "85 c0 0f 85 3c 00 00 00 0f bf 05 e0 c7 6d 00 8b c8 8d 04 c0 8d 04 81 "
                "8d 04 80 8d 04 80 03 c1 8b 04 85 04 f5 69 00 0f bf 0d e0 c7 6d 00 "
                "8b d1 8d 0c c9 8d 0c 8a 8d 0c 89 8d 0c 89 03 ca 89 04 8d ec f4 69 00"
            ),
        )
        self.assert_bytes_at_va(
            0x004B8900,
            bytes.fromhex(
                "03 ca 8a 0c 8d a8 f2 69 00 81 e1 ff 00 00 00 2b c1 8b c8 c1 e0 05 "
                "2b c1 8d 04 81 8d 04 80 8d 04 80 c1 e0 03 50 6a 08 0f bf 05 e0 c7 6d 00 "
                "50 e8 5c ca fb ff"
            ),
        )
        self.assert_bytes_at_va(
            0x004B9354,
            bytes.fromhex("8a 04 85 a8 f2 69 00 25 ff 00 00 00 83 f8 0a"),
        )
        self.assert_bytes_at_va(
            0x004B93AC,
            bytes.fromhex("b9 0a 00 00 00 8b 04 85 12 f5 69 00 2b d2 f7 f1 50 6a 09 0f bf 05 e0 c7 6d 00 50 e8 c4 bf fb ff"),
        )
        self.assert_bytes_at_va(
            0x004B95C0,
            bytes.fromhex(
                "8d 04 c0 8d 04 81 8d 04 80 8d 04 80 03 c1 c7 04 85 00 f5 69 00 "
                "00 00 00 00 e9 5f 00 00 00 0f bf"
            ),
        )
        self.assert_bytes_at_va(
            0x004C63C3,
            bytes.fromhex("8b 45 c0 0f bf 04 45 d0 37 6b 00 8d 04 80 8d 04 80 8d 04 80 8d 04 80 c1 e0 04 50 6a"),
        )
        self.assert_bytes_at_va(0x004C640B, bytes.fromhex("68 10 27 00 00 6a 08 33 c0 a0"))
        self.assert_bytes_at_va(0x004C6E00, bytes.fromhex("68 88 13 00 00 6a 08 8b 45 a4"))
        self.assert_bytes_at_va(
            0x004C81D6,
            bytes.fromhex("33 c9 8a 0d 0c cf 69 00 8b 80 24 db 6a 00 2b d2 f7 f1 50 6a 1e"),
        )

    def test_wave1_insurance_workforce_suppliers_and_tech_dev(self):
        self.assert_bytes_at_va(
            0x00475057,
            bytes.fromhex("f6 84 81 20 ec 69 00 04 0f 84 c2 00 00 00 b8 1b 00 00 00 8b 4d f4 8b d1 c1"),
        )
        self.assert_bytes_at_va(
            0x004750BA,
            bytes.fromhex("81 7d f0 10 27 00 00 0f 8d 07 00 00 00 c7 45 f0 10 27 00 00"),
        )
        self.assert_bytes_at_va(
            0x00475175,
            bytes.fromhex("f6 84 81 20 ec 69 00 02 0f 84 c0 00 00 00 b8 07 00 00 00 8b 4d"),
        )
        self.assert_bytes_at_va(
            0x004751D6,
            bytes.fromhex("81 7d f0 88 13 00 00 0f 8d 07 00 00 00 c7 45 f0 88 13 00 00"),
        )
        self.assert_bytes_at_va(
            0x00475296,
            bytes.fromhex("05 09 3d 00 00 8b 4d 08 8b d1 8d 0c c9 8d 0c 8a 8d 0c 89 8d 0c 89 03 ca 89 04 8d 2c ec 69 00"),
        )
        self.assert_bytes_at_va(
            0x004C1171,
            bytes.fromhex("0f bf 04 85 cc ee 69 00 0f af 45 f8 b9 64 00 00 00 99 f7 f9"),
        )
        self.assert_bytes_at_va(
            0x004C15B6,
            bytes.fromhex("0f be 04 85 60 d1 6a 00 8d 04 80 8d 04 80 03 c0 89 45 fc"),
        )
        self.assert_bytes_at_va(
            0x004C1292,
            bytes.fromhex(
                "8b 45 08 8b c8 8d 04 c0 8d 04 81 8d 04 80 8d 04 80 03 c1 8a 04 85 5a eb 69 00 "
                "25 ff 00 00 00 83 f8 02 0f 85 0d 00 00 00 8b 45"
            ),
        )
        self.assert_bytes_at_va(
            0x004C1415,
            bytes.fromhex(
                "25 ff 00 00 00 83 f8 02 0f 85 0d 00 00 00 8b 45 f8 8d 04 40 89 45 f8 "
                "c1 7d f8 01 8b 45 08 50 e8 b7 00 01 00 83 c4 04 85 c0 0f 84 21 00 00 00 "
                "8b 45 f8 8b c8 8d 04 c0 8d 04 81 8d 04 40 2b c1 89 45 f8 b9 64 00 00"
            ),
        )
        self.assert_bytes_at_va(
            0x004C1478,
            bytes.fromhex("0f bf 04 85 b4 ee 69 00 0f af 45 f8 b9 64 00 00 00 99 f7 f9"),
        )
        self.assert_bytes_at_va(0x004CBDA9, bytes.fromhex("fe 0c 85 4b eb 69 00"))
        self.assert_bytes_at_va(
            0x004C1F2A,
            bytes.fromhex("c7 45 dc 00 00 00 00 c7 85 2c ff ff ff 00 00 00 00 e9 06 00 00 00 ff 85"),
        )
        self.assert_bytes_at_va(
            0x004C216B,
            bytes.fromhex("ff 45 dc 83 7d dc 0a 0f 8e 05 00 00 00 e9 05 00 00 00 e9 90"),
        )


    def test_waves2_to_6_negotiation_race_wear_fuel_and_results_bytes(self):
        self.assert_bytes_at_va(
            0x00419E6B,
            bytes.fromhex(
                "c7 45 e8 32 00 00 00 e9 5d 00 00 00 c7 45 e8 64 00 00 00 e9 51 00 00 00 "
                "c7 45 e8 69 00 00 00 e9 45 00 00 00 c7 45 e8 6e 00 00 00 e9 39 00 00 00 "
                "c7 45 e8 7d 00 00 00"
            ),
        )
        self.assert_bytes_at_va(
            0x00487136,
            bytes.fromhex(
                "0f be 05 b6 d3 66 00 83 f8 02 0f 8d 10 00 00 00 0f be 05 ca 5f 64 00 "
                "83 f8 02 0f 8c 0f 00 00 00 b8 06 00 00 00 e9 0f 00 00 00 e9 0a 00 00 00 "
                "b8 09 00 00 00"
            ),
        )
        self.assert_bytes_at_va(
            0x00514662,
            bytes.fromhex(
                "83 45 f8 02 8b 45 08 8b c8 c1 e0 09 03 c1 03 c1 8d 04 40 8b 0d a8 8b 63 00 "
                "0f be 44 08 7f 8b 4d f8 3b c1 0f 8c 02 00 00 00 8b c1 85 c0 0f 8f 02 00 00 00 "
                "33 c0 89 45 f8"
            ),
        )
        self.assert_bytes_at_va(
            0x004952A7,
            bytes.fromhex(
                "81 7d f8 b8 0b 00 00 0f 8d 07 00 00 00 c7 45 f8 a0 0f 00 00 8b 45 f8 e9 00"
            ),
        )
        self.assert_bytes_at_va(
            0x0049C64B,
            bytes.fromhex(
                "23 00 00 00 e8 64 d5 09 00 8d 04 80 8d 04 80 03 c0 b9 ff 7f 00 00 99 f7 f9 "
                "83 c0 14 8b 4d f4 66 89 01 e9"
            ),
        )
        self.assert_bytes_at_va(
            0x0049C672,
            bytes.fromhex("8b 45 f4 66 c7 00 00 00 6a 04 8b 45 08 50 e8 5b 31 08 00 83 c4 08"),
        )
        self.assert_bytes_at_va(
            0x004C643E,
            bytes.fromhex(
                "a0 a7 8b 63 00 8b c8 c1 e0 03 2b c1 8d 04 80 8d 04 80 2b c1 66 8b 80 "
                "5a db 6a 00 25 ff ff 00 00 0f bf 0d fa 37 6b 00 03 c1 33 c9 8a 0d a7 8b "
                "63 00 8b d1 c1 e1 03 2b ca 8d 0c 89 8d"
            ),
        )
        self.assert_bytes_at_va(
            0x004C6485,
            bytes.fromhex(
                "0f bf 05 24 eb 69 00 8b 4d ec 8b d1 c1 e1 03 2b ca 8d 0c 89 8d 0c 89 "
                "2b c2 8a 84 08 6d db 6a 00 25 ff 00 00 00 0f bf 0d fa 37 6b 00 03 c1 "
                "0f bf 0d 24 eb 69 00 8b 55 ec 8b da c1 e2 03 2b d3 8d 14 92 8d 14 92 "
                "2b cb 88 84 11 6d db 6a 00"
            ),
        )


    def test_wave7_driver_performance_supplier_and_timing_table_bytes(self):
        # Driver performance: team-quality cube root adjustment, car-age penalty,
        # the uninitialized minimum-local consume, final cap and excluded components.
        self.assert_bytes_at_va(
            0x00511343,
            bytes.fromhex("c7 45 e8 00 00 00 00 83 7d f8 ff 0f 85 07 00 00 00 33 c0 e9 42 02 00 00"),
        )
        self.assert_bytes_at_va(
            0x0051135B,
            bytes.fromhex("8b 45 f8 8b c8 c1 e0 03 2b c1 8d 04 80 8d 04 80 2b c1 0f be 80 2c db 6a 00 03 c0 01 45 e8"),
        )
        self.assert_bytes_at_va(
            0x00511379,
            bytes.fromhex("8b 45 f8 8b c8 c1 e0 03 2b c1 8d 04 80 8d 04 80 2b c1 0f be 80 34 db 6a 00 01 45 e8"),
        )
        self.assert_bytes_at_va(
            0x00511395,
            bytes.fromhex("8b 45 f8 8b c8 c1 e0 03 2b c1 8d 04 80 8d 04 80 2b c1 0f be 80 2f db 6a 00 83 e8 02 01 45 e8"),
        )
        self.assert_bytes_at_va(
            0x005113B4,
            bytes.fromhex("8b 45 f8 8b c8 c1 e0 03 2b c1 8d 04 80 8d 04 80 2b c1 0f be 80 30 db 6a 00 99 2b c2 c1 f8 01 01 45 e8"),
        )
        self.assert_bytes_at_va(
            0x005113D6,
            bytes.fromhex("8b 45 f8 8b c8 c1 e0 03 2b c1 8d 04 80 8d 04 80 2b c1 0f be 80 2d db 6a 00 99 2b c2 c1 f8 01 01 45 e8"),
        )
        self.assert_bytes_at_va(
            0x005113F8,
            bytes.fromhex("0f be 05 b6 d3 66 00 83 f8 02 0f 8c 1e 00 00 00 8b 45 f8 8b c8 c1 e0 03 2b c1 8d 04 80 8d 04 80 2b c1 0f be 80 2e db 6a 00 03 c0 01 45 e8"),
        )
        self.assert_bytes_at_va(
            0x00511426,
            bytes.fromhex(
                "b8 09 00 00 00 8b 4d e0 8b d1 8d 0c c9 8d 0c 8a 8d 0c 89 8d 0c 89 03 ca "
                "8a 0c 8d a3 f2 69 00 81 e1 ff 00 00 00 2b c1 89 45 dc db 45 dc dd 55 f0 "
                "dc 4d f0 dc 4d f0 dd 5d f0 8b 45 f4 50 8b 45 f0 50 e8 24 88 02 00 83 c4 08 "
                "dd 55 f0 e8 c5 87 02 00 01 45 e8"
            ),
        )
        self.assert_bytes_at_va(
            0x0051148F,
            bytes.fromhex(
                "8a 44 08 26 25 ff 00 00 00 8d 04 c0 c1 e0 04 8b 4d e0 8d 0c 49 8d 0c c9 "
                "c1 e1 04 0f bf 84 08 fa 47 6b 00 33 c9 8a 0d 1e db 6a 00 3b c1 0f 8d 04 "
                "00 00 00 83 6d e8 32"
            ),
        )
        self.assert_bytes_at_va(
            0x00511523,
            bytes.fromhex(
                "8b 45 e4 8b 4d 08 8d 0c c9 c1 e1 04 8d 04 41 8b 4d e0 8d 0c 49 8d 0c c9 "
                "c1 e1 04 0f bf 84 08 ae 47 6b 00 89 45 ec 8b 45 fc 39 45 ec 0f 8d 06 00 "
                "00 00 8b 45 ec 89 45 fc e9 9a ff ff ff 83 7d fc 05 0f 8d 0c 00 00 00 c7 "
                "45 e8 00 00 00 00 e9 0e 00 00 00 83 7d fc 28 0f 8d 04 00 00 00 83 6d e8 14"
            ),
        )
        self.assert_bytes_at_va(
            0x00511584,
            bytes.fromhex("83 7d e8 37 0f 8e 07 00 00 00 c7 45 e8 32 00 00 00"),
        )
        self.assert_bytes_at_va(
            0x005115B6,
            bytes.fromhex(
                "83 7d 10 09 0f 84 1e 00 00 00 83 7d 10 08 0f 84 14 00 00 00 83 7d 10 0a "
                "0f 84 0a 00 00 00 83 7d 10 10 0f 85 0c 00 00 00 33 c0 e9 1e 00 00 00 e9 "
                "19 00 00 00"
            ),
        )

        # Supplier length gates and exact expected-price formulae. The two 8..48
        # suppliers share the divide-by-eight-times-five discount; parts use the
        # subtract-four/divide-four/times-two form; security uses subtract-eight.
        self.assert_bytes_at_va(0x004F07E9, bytes.fromhex("83 7d 10 08 0f 8d 61 00 00 00"))
        self.assert_bytes_at_va(0x004F0854, bytes.fromhex("83 7d 10 30 0f 8e 61 00 00 00"))
        self.assert_bytes_at_va(0x004F08E9, bytes.fromhex("83 7d 10 08 0f 8d 61 00 00 00"))
        self.assert_bytes_at_va(0x004F0954, bytes.fromhex("83 7d 10 30 0f 8e 61 00 00 00"))
        self.assert_bytes_at_va(0x004F09E9, bytes.fromhex("83 7d 10 10 0f 8d 61 00 00 00"))
        self.assert_bytes_at_va(0x004F0A54, bytes.fromhex("83 7d 10 30 0f 8e 61 00 00 00"))
        self.assert_bytes_at_va(0x004F2D99, bytes.fromhex("83 7d 10 01 0f 8d 05 00 00 00 e9 75 00 00 00 83 7d 10 10"))
        self.assert_bytes_at_va(
            0x004F0F39,
            bytes.fromhex(
                "8b 45 0c 83 e8 08 99 83 e2 07 03 c2 c1 f8 03 8d 04 80 89 45 f8 8b 45 08 "
                "c1 e0 02 8b 84 c0 30 ec 6b 00 89 45 fc 68 fa 00 00 00 8b 45 f8 50 8b 45 "
                "fc 50 e8 f0 0d 00 00 83 c4 0c"
            ),
        )
        self.assert_bytes_at_va(
            0x004F1B29,
            bytes.fromhex(
                "8b 45 0c 83 e8 08 99 83 e2 07 03 c2 c1 f8 03 8d 04 80 89 45 f8 8b 45 08 "
                "c1 e0 02 8b 84 c0 30 8b 6e 00 89 45 fc 68 fa 00 00 00 8b 45 f8 50 8b 45 "
                "fc 50 e8 00 02 00 00 83 c4 0c"
            ),
        )
        self.assert_bytes_at_va(
            0x004F2019,
            bytes.fromhex(
                "8b 45 0c 83 e8 04 99 83 e2 03 03 c2 c1 f8 02 03 c0 89 45 f8 8b 45 08 c1 "
                "e0 02 8b 84 c0 70 e7 6b 00 89 45 fc 68 fa 00 00 00 8b 45 f8 50 8b 45 fc "
                "50 e8 11 fd ff ff 83 c4 0c"
            ),
        )
        self.assert_bytes_at_va(
            0x004F2D39,
            bytes.fromhex(
                "8b 45 0c 83 e8 08 99 83 e2 03 03 c2 c1 f8 02 03 c0 89 45 f8 8b 45 08 c1 "
                "e0 02 8b 84 c0 50 fa 6d 00 89 45 fc 68 fa 00 00 00 8b 45 f8 50 8b 45 fc "
                "50 e8 f1 ef ff ff 83 c4 0c"
            ),
        )

        # Screen/helper mapping is pinned by the unique validator and price-helper calls.
        self.assert_bytes_at_va(0x004F3911, bytes.fromhex("e8 ca ce ff ff"))
        self.assert_bytes_at_va(0x004F39A1, bytes.fromhex("e8 8a d5 ff ff"))
        self.assert_bytes_at_va(0x004F3D81, bytes.fromhex("e8 5a cb ff ff"))
        self.assert_bytes_at_va(0x004F3E0F, bytes.fromhex("e8 0c dd ff ff"))
        self.assert_bytes_at_va(0x004F41D1, bytes.fromhex("e8 0a c8 ff ff"))
        self.assert_bytes_at_va(0x004F425A, bytes.fromhex("e8 b1 dd ff ff"))
        self.assert_bytes_at_va(0x004F4641, bytes.fromhex("e8 4a e7 ff ff"))
        self.assert_bytes_at_va(0x004F46CD, bytes.fromhex("e8 5e e6 ff ff"))

        # The four contract screens adjust expected price by the team's signed
        # negotiation percentage, round to 100, then reject offers below that floor.
        self.assert_bytes_at_va(
            0x004F3B0C,
            bytes.fromhex(
                "6a 64 0f bf 05 e0 c7 6d 00 8b c8 8d 04 c0 8d 04 81 8d 04 80 8d 04 80 03 "
                "c1 0f bf 04 85 68 f9 69 00 50 8b 45 fc 50 e8 89 e2 ff ff 83 c4 0c 89 45 "
                "fc 8b 45 fc 39 85 c0 fe ff ff 0f 82 87 01 00 00"
            ),
        )
        self.assert_bytes_at_va(
            0x004F3F70,
            bytes.fromhex(
                "6a 64 0f bf 05 e0 c7 6d 00 8b c8 8d 04 c0 8d 04 81 8d 04 80 8d 04 80 03 "
                "c1 0f bf 04 85 6a f9 69 00 50 8b 45 fc 50 e8 25 de ff ff 83 c4 0c 89 45 "
                "fc 8b 45 fc 39 85 c4 fe ff ff 0f 82 69 01 00 00"
            ),
        )
        self.assert_bytes_at_va(
            0x004F43C5,
            bytes.fromhex(
                "6a 64 0f bf 05 e0 c7 6d 00 8b c8 8d 04 c0 8d 04 81 8d 04 80 8d 04 80 03 "
                "c1 0f bf 04 85 6c f9 69 00 50 8b 45 fc 50 e8 d0 d9 ff ff 83 c4 0c 89 45 "
                "fc 8b 45 fc 39 85 c4 fe ff ff 0f 82 87 01 00 00"
            ),
        )
        self.assert_bytes_at_va(
            0x004F4838,
            bytes.fromhex(
                "6a 64 0f bf 05 e0 c7 6d 00 8b c8 8d 04 c0 8d 04 81 8d 04 80 8d 04 80 03 "
                "c1 0f bf 04 85 6e f9 69 00 50 8b 45 fc 50 e8 5d d5 ff ff 83 c4 0c 89 45 "
                "fc 8b 45 fc 39 85 c4 fe ff ff 0f 82 69 01 00 00"
            ),
        )

        # Qualifying timing insertion: 13-word records, capacity 30, constructor copies
        # car/driver/team and six timing/selector words, then insertion marks qualifying rows.
        self.assertEqual(13 * 2, 0x1A)
        self.assertEqual(30 * 0x1A, 0x30C)
        self.assert_bytes_at_va(
            0x00522DA9,
            bytes.fromhex(
                "8b 45 0c 66 89 45 e4 8b 45 0c 8b c8 c1 e0 09 03 c1 03 c1 8d 04 40 8b 0d "
                "a8 8b 63 00 66 8b 44 08 22 66 89 45 e6 8b 45 0c 8b c8 c1 e0 09 03 c1 03 "
                "c1 8d 04 40 8b 0d a8 8b 63 00 66 8b 44 08 24 66 89 45 e8 8b 45 10 66 89 "
                "45 ea 8b 45 14 66 89 45 ec 8b 45 18 66 89 45 ee 8b 45 1c 66 89 45 f0 8b "
                "45 20 66 89 45 f2 8d 45 e4 50 8b 45 08 50 e8 14 00 00 00"
            ),
        )
        self.assert_bytes_at_va(
            0x00522E6E,
            bytes.fromhex(
                "8b 45 0c 66 8b 40 0e 8b 4d 08 0f bf 89 0c 03 00 00 8b d1 8d 0c 89 8d 0c "
                "89 03 ca 8b 55 08 66 89 44 11 0e 8b 45 08 0f bf 80 0c 03 00 00 8b c8 8d "
                "04 80 8d 04 80 03 c1 8b 4d 08 66 c7 44 08 06 0f 27"
            ),
        )
        self.assert_bytes_at_va(
            0x00522FF3,
            bytes.fromhex(
                "81 7d 08 a0 1c 6b 00 0f 85 17 00 00 00 8b 45 f0 8b c8 8d 04 80 8d 04 80 "
                "03 c1 8b 4d 08 66 c7 44 08 10 01 00 8b 45 08 66 ff 80 0c 03 00 00"
            ),
        )
        self.assert_bytes_at_va(
            0x0052302B,
            bytes.fromhex(
                "8b 45 f0 8b c8 8d 04 80 8d 04 80 03 c1 8b 4d 08 0f bf 44 08 02 8b 4d 0c "
                "0f bf 49 02 3b c1 0f 85 07 00 00 00 33 c0 e9 d2 00 00 00"
            ),
        )
        # FUN_0050cd80 is pinned only as an ordering/scoring lead. These bytes prove
        # the condition/performance inputs, adjustment thresholds, negated score and
        # six-byte qsort records; they do not prove a qualifying lap-time generator.
        self.assert_bytes_at_va(
            0x0050D086,
            bytes.fromhex(
                "0f bf 84 08 02 48 6b 00 89 85 94 fe ff ff b9 64 00 00 00 8b 85 94 fe ff "
                "ff 2b d2 f7 f1 8d 0c 45 00 00 00 00 8b 85 80 fe ff ff 8b d0 c1 e0 09 03 "
                "c2 03 c2 8d 04 40 8b 15 a8 8b 63 00 bb 0a 00 00 00 0f bf 84 10 a2 05 00 "
                "00 2b d2 f7 f3 2b c8 8b 85 80 fe ff ff 8d 04 40 89 8c 45 94 fd ff ff"
            ),
        )
        self.assert_bytes_at_va(
            0x0050D110,
            bytes.fromhex(
                "8b 85 80 fe ff ff 50 e8 e4 41 00 00 83 c4 04 8b 8d 80 fe ff ff 8d 0c 49 "
                "01 84 4d 94 fd ff ff 33 db 8b 85 80 fe ff ff 50 e8 a3 40 00 00 83 c4 04 "
                "2b d8 f7 db 8b 85 80 fe ff ff 8d 04 40 29 9c 45 94 fd ff ff"
            ),
        )
        self.assert_bytes_at_va(0x0050D16C, bytes.fromhex("8a 44 08 21 25 ff 00 00 00 83 f8 32"))
        self.assert_bytes_at_va(0x0050D1D7, bytes.fromhex("8a 44 08 21 25 ff 00 00 00 83 f8 1e"))
        self.assert_bytes_at_va(0x0050D240, bytes.fromhex("8a 44 08 21 25 ff 00 00 00 83 f8 0a"))
        self.assert_bytes_at_va(0x0050D2A1, bytes.fromhex("0f bf 84 08 02 05 00 00 83 f8 08"))
        self.assert_bytes_at_va(
            0x0050D3DC,
            bytes.fromhex(
                "8b 85 80 fe ff ff 8d 04 40 83 bc 45 94 fd ff ff 0a 0f 83 14 00 00 00 "
                "8b 85 80 fe ff ff 8d 04 40 c7 84 45 94 fd ff ff 0a 00 00 00 b8 ff ff ff "
                "ff 8b 8d 80 fe ff ff 8d 0c 49 2b 84 4d 94 fd ff ff 8b 8d 80 fe ff ff 8d "
                "0c 49 89 84 4d 94 fd ff ff"
            ),
        )
        self.assert_bytes_at_va(
            0x0050D431,
            bytes.fromhex("68 10 16 51 00 6a 06 0f bf 05 6a d2 66 00 50 8d 85 94 fd ff ff 50 e8 d8 c7 02 00"),
        )

        self.assert_bytes_at_va(0x00499279, bytes.fromhex("0f bf 84 08 e8 04 00 00"))
        self.assert_bytes_at_va(0x00499297, bytes.fromhex("0f bf 84 08 e6 04 00 00"))
        self.assert_bytes_at_va(0x004992B5, bytes.fromhex("0f bf 84 08 e4 04 00 00"))
        self.assert_bytes_at_va(
            0x004992BE,
            bytes.fromhex("6a 00 8b 45 08 50 68 a0 1c 6b 00 e8 d2 9a 08 00"),
        )


    def test_wave8_race_tick_timer_weather_and_retirement_bytes(self):
        # per-tick minute pacing: 600 ticks per race minute, 5-minute backup cadence, 50-tick save scan
        self.assert_bytes_at_va(0x00493A77, bytes.fromhex("3d 58 02 00 00"))
        self.assert_bytes_at_va(0x00493A9B, bytes.fromhex("b9 05 00 00 00"))
        self.assert_bytes_at_va(0x00493A52, bytes.fromhex("b9 32 00 00 00"))
        # weather change rolls: rand*3 scaling, ==1 compare, increment wrap to 1, decrement wrap to 4
        self.assert_bytes_at_va(0x00493C3A, bytes.fromhex("8d 04 40"))
        self.assert_bytes_at_va(0x00493C3D, bytes.fromhex("b9 ff 7f 00 00"))
        self.assert_bytes_at_va(0x00493C45, bytes.fromhex("83 f8 01"))
        self.assert_bytes_at_va(0x00493C4E, bytes.fromhex("fe 05 b6 d3 66 00"))
        self.assert_bytes_at_va(0x00493C64, bytes.fromhex("c6 05 b6 d3 66 00 01"))
        self.assert_bytes_at_va(0x00493C93, bytes.fromhex("fe 0d b6 d3 66 00"))
        self.assert_bytes_at_va(0x00493CA9, bytes.fromhex("c6 05 b6 d3 66 00 04"))
        self.assert_bytes_at_va(0x00493C8A, bytes.fromhex("83 f8 01"))
        # lap/session fraction jitter: rand*90 via x9 x5 x2 chain, tenths half flag at 5, freeze at 10
        self.assert_bytes_at_va(0x0048C8D4, bytes.fromhex("8d 04 c0 8d 04 80 03 c0"))
        self.assert_bytes_at_va(0x0048C8DC, bytes.fromhex("b9 ff 7f 00 00"))
        self.assert_bytes_at_va(0x0048C8BF, bytes.fromhex("83 f8 05"))
        self.assert_bytes_at_va(0x0048C9C1, bytes.fromhex("83 f8 0a"))
        # Both the no-rollover path and the post-whole-second path join the
        # jitter roll: VA 0x0048c89a is an unconditional jump to 0x0048c8cf.
        # Thus non-retired cars consume the jitter rand even when the stripped
        # lap fraction rolls at ten.
        self.assert_bytes_at_va(0x0048C2AB, bytes.fromhex("0f 8c ee 05 00 00"))
        self.assert_bytes_at_va(0x0048C89A, bytes.fromhex("e9 30 00 00 00"))
        # session time cascade: seconds and minutes roll at 60, hours at 2, freeze state 0x87
        self.assert_bytes_at_va(0x0048CA2C, bytes.fromhex("83 f8 3c"))
        self.assert_bytes_at_va(0x0048CA97, bytes.fromhex("83 f8 3c"))
        self.assert_bytes_at_va(0x0048CB02, bytes.fromhex("83 f8 02"))
        self.assert_bytes_at_va(0x0048CC62, bytes.fromhex("66 8b 44 08 06"))
        self.assert_bytes_at_va(0x0048CC7F, bytes.fromhex("66 89 44 11 08"))
        self.assert_bytes_at_va(0x0048CC9C, bytes.fromhex("66 c7 44 08 06 87 00"))
        # wreck state 0x8c timeout: counter increments at car+0x62, terminal at 9, out state 0x82
        self.assert_bytes_at_va(0x0048D915, bytes.fromhex("66 c7 44 08 06 8c 00"))
        self.assert_bytes_at_va(0x0048D9CD, bytes.fromhex("83 f8 09"))
        self.assert_bytes_at_va(0x0048DA12, bytes.fromhex("66 c7 44 08 06 82 00"))
        # retirement severity: threshold base 10, rand*300 chain, driver byte at 0x006adb32 lane
        self.assert_bytes_at_va(0x0048DB4C, bytes.fromhex("bb 0a 00 00 00"))
        self.assert_bytes_at_va(0x0048DB8D, bytes.fromhex("c1 e0 02 8d 04 80 8d 04 40 8d 04 80"))
        self.assert_bytes_at_va(0x0048DBA1, bytes.fromhex("3b d8"))
        # severity rolls: rand*7+1 via x7 lea chain, two rand*a terms plus 2, catastrophic ==1 compare
        self.assert_bytes_at_va(0x0048DBED, bytes.fromhex("8d 0c c5 00 00 00"))
        self.assert_bytes_at_va(0x0048DC00, bytes.fromhex("40"))
        self.assert_bytes_at_va(0x0048DC0C, bytes.fromhex("0f af 85 ac f8 ff ff"))
        self.assert_bytes_at_va(0x0048DC22, bytes.fromhex("0f af 85 ac f8 ff ff"))
        self.assert_bytes_at_va(0x0048DC31, bytes.fromhex("03 d8 83 c3 02"))
        self.assert_bytes_at_va(0x0048DC52, bytes.fromhex("83 f8 01"))
        # participation byte penalty: car+0x514 += 0x14 on terminal mechanical retirement
        self.assert_bytes_at_va(0x0048DD7E, bytes.fromhex("83 c0 14"))

    def test_wave9_sponsor_negotiation_arithmetic(self):
        # FUN_0047e590 zone rates are the five immediates 45,25,15,10,5.
        self.assert_bytes_at_va(0x0047E599, bytes.fromhex(
            "c7 45 e4 2d 00 00 00 c7 45 e8 19 00 00 00 c7 45 ec 0f 00 00 00"
            "c7 45 f0 0a 00 00 00 c7 45 f4 05 00 00 00 c7 45 e0 00 00 00 00"
            "c7 45 f8 00 00 00 00"))
        # Zone tier lookup, sponsor initial-budget multiply, unsigned /100.
        self.assert_bytes_at_va(0x0047E5CA, bytes.fromhex(
            "8b 45 10 8b 04 85 f0 80 71 00 8b 44 85 e4 8b 4d 0c 8b d1"
            "8d 0c 89 8d 0c 89 0f af 84 11 46 2e 6b 00 b9 64 00 00 00"
            "2b d2 f7 f1 89 45 dc"))
        # Relationship scaling: relationship*4*5*5 / exposure table, capped at 100.
        self.assert_bytes_at_va(0x0047E646, bytes.fromhex(
            "8b 45 0c 8b 4d 08 8b d1 8d 0c c9 8d 0c 8a 8d 0c 89 8d 0c 89"
            "03 ca c1 e1 02 66 8b 84 41 cc ec 69 00 25 ff ff 00 00 c1 e0 02"
            "8d 04 80 8d 04 80 8b 4d 0c 8b d1 8d 0c 89 8d 0c 89"
            "0f bf 8c 11 40 2e 6b 00 2b d2 f7 34 8d c8 7e 71 00 89 45 fc"))
        # Scaled value adds truncating sponsor/10*1000, then rounds down to a 1000 multiple.
        self.assert_bytes_at_va(0x0047E6E1, bytes.fromhex(
            "8b 45 dc 0f af 45 fc 89 45 dc b9 64 00 00 00 8b 45 dc 2b d2"
            "f7 f1 89 45 dc b9 0a 00 00 00 8b 45 0c 99 f7 f9 8d 04 80"
            "8d 04 80 8d 04 80 c1 e0 03 01 45 dc b9 e8 03 00 00 8b 45 dc"
            "2b d2 f7 f1 89 45 dc 8b 45 dc 8d 04 80 8d 04 80 8d 04 80"
            "c1 e0 03 89 45 dc"))
        # Final value is capped by remaining sponsor budget.
        self.assert_bytes_at_va(0x0047E735, bytes.fromhex(
            "8b 45 0c 8b c8 8d 04 80 8d 04 80 8b 84 08 42 2e 6b 00"
            "8b 4d dc 3b c1 0f 82 02 00 00 00 8b c1 89 45 dc 8b 45 dc"))
        # Availability position rule: 14-(4-category)*2 must be greater than team position.
        self.assert_bytes_at_va(0x0047E489, bytes.fromhex(
            "b8 0e 00 00 00 b9 04 00 00 00 8b 55 0c 8b da 8d 14 92"
            "8d 14 92 0f bf 94 1a 40 2e 6b 00 2b ca 03 c9 2b c1"
            "8b 4d 08 8b d1 8d 0c c9 8d 0c 8a 8d 0c 89 8d 0c 89 03 ca"
            "8a 0c 8d a8 f2 69 00 81 e1 ff 00 00 00 3b c1 0f 8f 07 00 00 00"))
        # Relationship must be strictly greater than half the category exposure entry.
        self.assert_bytes_at_va(0x0047E4DB, bytes.fromhex(
            "8b 45 0c 8b c8 8d 04 80 8d 04 80 0f bf 84 08 40 2e 6b 00"
            "8b 04 85 c8 7e 71 00 66 89 45 f4 8b 45 0c 8b 4d 08 8b d1"
            "8d 0c c9 8d 0c 8a 8d 0c 89 8d 0c 89 03 ca c1 e1 02"
            "66 8b 84 41 cc ec 69 00 25 ff ff 00 00 8b 4d f4"
            "81 e1 ff ff 00 00 c1 f9 01 3b c1 0f 8f 07 00 00 00"))
        # Remaining budget must exceed 1000 and zone 7 must produce a nonzero value.
        self.assert_bytes_at_va(0x0047E53A, bytes.fromhex(
            "8b 45 0c 8b c8 8d 04 80 8d 04 80 81 bc 08 42 2e 6b 00"
            "e8 03 00 00 0f 8f 07 00 00 00 33 c0 e9 2b 00 00 00 6a 07"
            "8b 45 0c 50 8b 45 08 50 e8 24 00 00 00 83 c4 0c 85 c0"))
        # Offer acceptance divides money by races and compares against zone value >> 4.
        self.assert_bytes_at_va(0x0047B09E, bytes.fromhex(
            "8b 45 14 99 f7 7d 18 8b 4d fc c1 f9 04 3b c1 0f 8f 2b 00 00 00"))
        # Recommendation term: relationship*16 / exposure, signed division.
        self.assert_bytes_at_va(0x0047B3B8, bytes.fromhex(
            "0f bf 05 e0 c7 6d 00 8b c8 8d 04 c0 8d 04 81 8d 04 80"
            "8d 04 80 03 c1 8b 4d b4 03 c9 66 8b 84 81 cc ec 69 00"
            "25 ff ff 00 00 c1 e0 04 8b 4d b4 8b d1 8d 0c 89 8d 0c 89"
            "0f bf 8c 11 40 2e 6b 00 99 f7 3c 8d c8 7e 71 00 89 45 f8"))
        # Clamp 4..16, round down to even with SAR/SHL, then length = 20 - value.
        self.assert_bytes_at_va(0x0047B402, bytes.fromhex(
            "83 7d f8 04 0f 8d 0c 00 00 00 c7 45 f8 04 00 00 00"
            "e9 11 00 00 00 83 7d f8 10 0f 8e 07 00 00 00 c7 45 f8 10 00 00 00"
            "c1 7d f8 01 c1 65 f8 01 b8 14 00 00 00 2b 45 f8 89 45"))
        # .data tables: sponsor exposure [750,500,350,175,0] and 22 zone tiers.
        off = data_file_offset(0x00717EC8)
        self.assertEqual(self.data[off:off + 20], bytes.fromhex(
            "ee 02 00 00 f4 01 00 00 5e 01 00 00 af 00 00 00 00 00 00 00"))
        off = data_file_offset(0x007180F0)
        self.assertEqual(self.data[off:off + 88], bytes.fromhex(
            "00 00 00 00 00 00 00 00 01 00 00 00 01 00 00 00"
            "00 00 00 00 01 00 00 00 01 00 00 00 04 00 00 00"
            "04 00 00 00 04 00 00 00 04 00 00 00 04 00 00 00"
            "04 00 00 00 03 00 00 00 03 00 00 00 03 00 00 00"
            "03 00 00 00 03 00 00 00 03 00 00 00 02 00 00 00"
            "01 00 00 00 01 00 00 00"))

    def test_wave10_staff_offer_evaluation(self):
        # FUN_00423180 (VA 0x00423180) staff contract offer evaluation.
        # Exhausted-attempts special: attempts byte >= 3, then 0x47/-1 split.
        self.assert_bytes_at_va(0x00423546, bytes.fromhex(
            "8b 45 f8 8a 00 25 ff 00 00 00 83 f8 03 0f 8c 2f 00 00 00"
            "8b 45 e4 39 45 08 0f 85 19 00 00 00 83 7d e0 00 0f 85 0f 00 00 00 b8"))
        # Attempt counter increments before checks; contract length above 5 -> 0xe.
        self.assert_bytes_at_va(0x004235B4, bytes.fromhex(
            "8b 45 f8 fe 00 83 7d 18 05 0f 8e 0a 00 00 00 b8 0e 00 00 00 e9 6d"))
        # Lowball tiers: offered*100/90 >= current -> 7, offered*100/75 >= current -> 8.
        self.assert_bytes_at_va(0x004236E7, bytes.fromhex(
            "8b 45 14 c1 e0 02 8d 04 80 8d 04 80 b9 5a 00 00 00 99 f7 f9"
            "3b 45 f0 0f 8c 0a 00 00 00 b8 07 00 00 00 e9 2c 04 00 00"
            "8b 45 14 c1 e0 02 8d 04 80 8d 04 80 b9 4b 00 00 00 99 f7 f9 3b 45 f0"))
        # Renegotiation counter-offer: (drop*5+100)*current/100 vs offered.
        self.assert_bytes_at_va(0x004236A2, bytes.fromhex(
            "8b 45 e8 8d 04 80 83 c0 64 0f af 45 f0 b9 64 00 00 00 99 f7 f9"
            "3b 45 14 0f 8e 0a"))
        # Renegotiation threshold: fin_b0>>2 times quality>>2, signed /32, plus fin_a8.
        self.assert_bytes_at_va(0x004235F2, bytes.fromhex(
            "a1 b0 74 6b 00 c1 f8 02 89 45 e8 8b 45 e4 8b c8 8d 04 c0"
            "8d 04 81 8d 04 80 8d 04 80 03 c1 8a 04 85 a6 f2 69 00"
            "25 ff 00 00 00 c1 f8 02 0f af 45 e8 89 45 e8"))
        # Negotiation-rounds percent ladder 50,100,102,105,110.
        self.assert_bytes_at_va(0x004237B4, bytes.fromhex(
            "c7 45 e8 32 00 00 00 e9 5d 00 00 00 c7 45 e8 64 00 00 00"
            "e9 51 00 00 00 c7 45 e8 66 00 00 00 e9 45 00 00 00"
            "c7 45 e8 69 00 00 00 e9 39 00 00 00 c7 45 e8 6e"))
        # Player team (0xd) override: percent = personality*20+20.
        self.assert_bytes_at_va(0x0042381D, bytes.fromhex(
            "83 7d 08 0d 0f 85 0f 00 00 00 8b 45 fc c1 e0 02 8d 04 80"
            "83 c0 14 89 45"))
        # Quality diff scales percent by 10 per point; clamped to minimum 1.
        self.assert_bytes_at_va(0x00423875, bytes.fromhex(
            "2b c1 8d 04 80 03 c0 01 45 e8 8b 45 e8 83 f8 01"
            "0f 8f 05 00 00 00 b8 01 00 00 00 89 45 e8 8b 45 f0 0f"))
        # Counter demand: current*percent/100 compared against offered.
        self.assert_bytes_at_va(0x00423893, bytes.fromhex(
            "8b 45 f0 0f af 45 e8 b9 64 00 00 00 99 f7 f9 3b 45 14 0f 8c"))
        # Budget-proportional demand: 75% of fin_b8/fin_d0 vs offered params.
        self.assert_bytes_at_va(0x00423A6A, bytes.fromhex(
            "a1 b8 74 6b 00 8d 04 80 8d 04 40 8d 04 80 b9 64 00 00 00"
            "99 f7 f9 3b 45 1c 0f 8f 1f 00 00 00 a1 d0 74 6b 00"
            "8d 04 80 8d 04 40 8d 04 80 b9 64 00 00 00 99 f7"))
        # Terminal gates: facility byte > 5 -> 0xc, age >= 0x41 -> 0xd.
        self.assert_bytes_at_va(0x00423B0C, bytes.fromhex(
            "83 f8 05 0f 8e 0a 00 00 00 b8 0c 00 00 00 e9 1b 00 00 00"
            "83 7d f4 41 0f 8c 0a 00 00 00 b8 0d 00 00 00 e9 07 00 00 00 33"))

        # FUN_0048b350 alternate per-tick clock cascade: car+0x4e6 increments by
        # one per tick with rollover at 0x3c into car+0x4e4, then into car+0x4e2.
        self.assert_bytes_at_va(0x0048C458, bytes.fromhex(
            "66 ff 84 08 e6 04 00 00 8b 85 80 f8 ff ff 8b c8 c1 e0 09"
            "03 c1 03 c1 8d 04 40 8b 0d a8 8b 63 00 0f bf 84 08 e6 04 00 00"))
        self.assert_bytes_at_va(0x0048C4C3, bytes.fromhex(
            "66 ff 84 08 e4 04 00 00 8b 85 80 f8 ff ff 8b c8 c1 e0 09"
            "03 c1 03 c1 8d 04 40 8b 0d a8 8b 63 00 0f bf 84 08 e4 04 00 00"
            "83 f8 3c 0f"))
        # Slow-lap retirement: car+0x4e4 minute word above 4 forces state 0x82.
        self.assert_bytes_at_va(0x0048C795, bytes.fromhex(
            "0f bf 84 08 e4 04 00 00 83 f8 04 0f 8e f4 00 00 00"
            "8b 85 80 f8 ff ff 8b c8 c1 e0 09 03 c1 03 c1 8d 04 40"
            "8b 0d a8 8b 63 00 66 c7 44 08 06 82 00"))
        # Retirement severity byte car+0x514 gains 0x14 (byte-wide addition).
        self.assert_bytes_at_va(0x0048C7DD, bytes.fromhex(
            "8a 84 08 14 05 00 00 25 ff 00 00 00 83 c0 14"
            "8b 8d 80 f8 ff ff 8b d1 c1 e1 09 03 ca 03 ca 8d 0c 49"
            "8b 15 a8 8b 63 00 88"))

    def test_wave11_movement_integration_bytes(self):
        # FUN_0048b350 movement integration: per-tick speed delta uses the
        # pace*0x6e0 LEA chain (x5, x11, x55, shl 5 = x1760) divided by
        # 3600000 (dead result) and by 36000 (0x8ca0) for the accumulator.
        self.assert_bytes_at_va(0x0048EB83, bytes.fromhex(
            "8b c8 8d 04 80 8d 04 41 8d 04 80 c1 e0 05 b9 80 ee 36 00 99 f7 f9"))
        self.assert_bytes_at_va(0x0048EBC2, bytes.fromhex(
            "8b d0 8d 04 80 8d 04 42 8d 04 80 c1 e0 05 bb a0 8c 00 00 99 f7 fb"))
        # Accumulator threshold compare against word DAT_00661208.
        self.assert_bytes_at_va(0x0048EC53, bytes.fromhex(
            "0f bf 44 08 0e 0f bf 0d 08 12 66 00 3b c1 0f 8c 86 28 00 00"))
        # Track-table byte offset: AND 0xfffffffe, shl 3 - sub = (pos&~1)*7,
        # then movswl at 0x006811aa (speed class field).
        self.assert_bytes_at_va(0x0048ED3E, bytes.fromhex(
            "0f bf 44 08 04 83 e0 fe c1 f8 00 8b c8 c1 e0 03 2b c1"
            "0f bf 80 aa 11 68 00"))
        # Position advance car+4 += 2.
        self.assert_bytes_at_va(0x0048ED75, bytes.fromhex(
            "0f bf 44 08 04 83 c0 02 8b 8d 80 f8 ff ff 8b d1 c1 e1 09"
            "03 ca 03 ca 8d 0c 49 8b 15 a8 8b 63 00 66 89 44 11"))
        # Sector marker compare against DAT_0066d258 then call with argument 1.
        self.assert_bytes_at_va(0x0048EDB2, bytes.fromhex(
            "0f bf 44 08 04 3b 05 58 d2 66 00 0f 85 16 00 00 00 6a 01"
            "8b 85 80 f8 ff ff 50 e8 1f bb 00 00 83 c4 08"))
        # Wrap compare against track length word DAT_0066d3b4.
        self.assert_bytes_at_va(0x0048F30E, bytes.fromhex(
            "0f bf 44 08 04 0f bf 0d b4 d3 66 00 3b c1 0f 8c 87 00 00 00"))
        # Wrap subtracts the track length then adds 2 again.
        self.assert_bytes_at_va(0x0048F33F, bytes.fromhex(
            "0f bf 0d b4 d3 66 00 2b c1"))
        self.assert_bytes_at_va(0x0048F37D, bytes.fromhex(
            "0f bf 44 08 04 83 c0 02"))
        # Blocked-behind-slower-car clamp: threshold*2 compare, reset to
        # threshold - 0x1e.
        self.assert_bytes_at_va(0x004903BE, bytes.fromhex(
            "0f bf 0d 08 12 66 00 03 c9 3b c1 0f 8e 6b 00 00 00"
            "0f bf 05 08 12 66 00 83 e8"))

    def test_wave11_overtake_bytes(self):
        # State 0x71 resolution: crash threshold 4 - driverbyte (lane
        # 0x006adb30, driver record stride 0xae), crash roll scale 0xfa
        # emitted as three LEA x5 chains plus a final ADD EAX,EAX doubling.
        self.assert_bytes_at_va(0x0048FBCB, bytes.fromhex(
            "bb 04 00 00 00 8b 85 80 f8 ff ff 8b c8 c1 e0 09 03 c1 03 c1"
            "8d 04 40 8b 0d a8 8b 63 00 0f bf 44 08 22 8b c8 c1 e0 03 2b c1"
            "8d 04 80 8d 04 80 2b c1 0f be 80 30 db 6a 00 2b d8 e8 ae 9f 0a 00"
            "8d 04 80 8d 04 80 8d 04 80 03 c0 b9 ff 7f 00 00 99 f7 f9 3b d8 0f"))
        # Incident byte: (rand()*3)/0x7fff + 10 into DAT_00647460 lane.
        self.assert_bytes_at_va(0x0048FC9B, bytes.fromhex(
            "e8 18 9f 0a 00 8d 04 40 b9 ff 7f 00 00 99 f7 f9 83 c0 0a"
            "8b 8d 80 f8 ff ff"))
        # Both-crash gate: second (rand()*3)/0x7fff roll compared to zero.
        self.assert_bytes_at_va(0x0048FCD4, bytes.fromhex(
            "e8 df 9e 0a 00 8d 04 40 b9 ff 7f 00 00 99 f7 f9 85 c0 0f"))

    def test_wave11_pit_decision_bytes(self):
        # FUN_004972e0 pit decision: first roll scaled x100 (shl 2 then two
        # LEA x5), strictly below the desire byte car+0x50d.
        self.assert_bytes_at_va(0x0049A532, bytes.fromhex(
            "e8 81 f6 09 00 c1 e0 02 8d 04 80 8d 04 80 b9 ff 7f 00 00"
            "99 f7 f9 3b d8 0f"))
        # Driver byte gate: second rand scaled x6 (LEA x3 then ADD EAX,EAX),
        # driver byte lane 0x006adb2d must not exceed the roll.
        self.assert_bytes_at_va(0x0049A5AA, bytes.fromhex(
            "e8 09 f6 09 00 8d 04 40 03 c0 b9 ff 7f 00 00 99 f7 f9 3b d8 0f"))
        # Decision lock: desire byte becomes 0x64 (100).
        self.assert_bytes_at_va(0x0049A5D9, bytes.fromhex(
            "c6 84 08 0d 05 00 00 64"))
        # Entry position: third rand times (tracklen - 4), /0x7fff, + 2.
        self.assert_bytes_at_va(0x0049A5E1, bytes.fromhex(
            "e8 d2 f5 09 00 0f bf 0d b4 d3 66 00 83 e9 04 0f af c1"
            "b9 ff 7f 00 00 99 f7 f9 83"))

    def test_wave11_pitlane_and_probe_bytes(self):
        # FUN_00495a20 pit-lane progress: car+0x57a times dword DAT_0068ec62
        # truncated to 32 bits, then unsigned divide by 0xbe (190) --
        # note SUB EDX,EDX + DIV (unsigned), not IDIV.
        self.assert_bytes_at_va(0x00495AA3, bytes.fromhex(
            "0f bf 84 08 7a 05 00 00 0f af 05 62 ec 68 00 b9 be 00 00 00"
            "2b d2 f7"))
        # FUN_0049b730 probe clamps: x and y clamped to zero below and to
        # 0x27e / 0x1b7 above.
        self.assert_bytes_at_va(0x0049B867, bytes.fromhex(
            "83 7d 0c 00 0f 8d 07 00 00 00 c7 45 0c 00 00 00 00"
            "83 7d 10 00 0f 8d 07 00 00 00 c7 45 10 00 00 00 00"))
        self.assert_bytes_at_va(0x0049B889, bytes.fromhex(
            "81 7d 0c 7e 02 00 00 0f 8e 07 00 00 00 c7 45 0c 7e 02 00 00"
            "81 7d 10 b7 01 00 00 0f 8e 07 00 00 00 c7 45 10 b7 01 00 00"))
        # Pit-service delay roll: x100 scale, strictly below 4 - driver byte
        # triggers the 0x32 tick delay.
        self.assert_bytes_at_va(0x00495F8F, bytes.fromhex(
            "c1 e0 02 8d 04 80 8d 04 80 b9 ff 7f 00 00 99 f7 f9 3b d8"))
        self.assert_bytes_at_va(0x00495FBD, bytes.fromhex(
            "66 c7 44 08 64 32 00"))
        # Pit exit: car+0x530 = 0x1b58 (7000), car+0x536 dword = 0x3e80
        # (16000); car+0x80 scaling x220 (x5 x9 -pos x5 chain) divided by
        # the signed word at 0x006811a0 with signed division.
        self.assert_bytes_at_va(0x00496E11, bytes.fromhex(
            "66 c7 84 08 30 05 00 00 58 1b"))
        self.assert_bytes_at_va(0x00496E30, bytes.fromhex(
            "c7 84 08 36 05 00 00 80 3e 00 00"))
        self.assert_bytes_at_va(0x00496E57, bytes.fromhex(
            "8d 04 80 8d 04 c0 2b c1 8d 04 80 0f bf 0d a0 11 68 00 99 f7"))
        # State 0x80 tile probes and tick limit: tile_plus below 0x60 exits,
        # tile_minus above 0x75 exits, tick byte reaches 0x14 exits.
        self.assert_bytes_at_va(0x0048D895, bytes.fromhex("83 f8 60 0f 8c 5f 00 00 00"))
        self.assert_bytes_at_va(0x0048D8CA, bytes.fromhex("83 f8 75 0f 8f 2a 00 00 00"))
        self.assert_bytes_at_va(0x0048D8F4, bytes.fromhex("83 f8 14 0f 8c 5b"))
        # Heading translation table inside .text at VA 0x0049b857.
        self.assert_bytes_at_va(0x0049B857, bytes.fromhex(
            "00 00 01 02 02 02 03 04 04 04 05 06 06 06 07 08"))
        # Nine-way jump table at VA 0x0049b82f; entries 0 and 8 share the
        # y += 3 case and class 5 falls into the same net (-3,-3) adjustment
        # as class 3, so the (+3,-3) diagonal probe never occurs.
        self.assert_bytes_at_va(0x0049B82F, bytes.fromhex(
            "bd b7 49 00 b3 b7 49 00 eb b7 49 00 c8 b7 49 00 d2 b7 49 00"
            "e1 b7 49 00 00 b8 49 00 fa b7 49 00 bd b7 49 00"))
        # State 0x80 exit comparisons: band [5, 0x1c2] / [5, 0x276].
        self.assert_bytes_at_va(0x0048D826, bytes.fromhex(
            "83 f8 05 0f 8c ce 00 00 00 8b 85 9c f8 ff ff 0f bf 00"
            "3d c2 01 00 00 0f 8f ba 00 00 00 8b 85 b0 f8 ff ff 0f bf 00"
            "83 f8 05 0f 8c a8 00 00 00 8b 85 b0 f8 ff ff 0f bf 00 3d 76 02 00 00"))

    def test_wave13_interaction_probe_bytes(self):
        # FUN_0049b730 aborts immediately for self states 0x8c/0x80, and its
        # heading dispatch is an unsigned <= 15 range test.
        self.assert_bytes_at_va(0x0049B75A, bytes.fromhex(
            "3d 8c 00 00 00 0f 84 25 00 00 00"))
        self.assert_bytes_at_va(0x0049B77F, bytes.fromhex(
            "3d 80 00 00 00 0f 85 07 00 00 00"))
        self.assert_bytes_at_va(0x0049B810, bytes.fromhex(
            "83 7d f4 0f 0f 87 4d 00 00 00"))
        # Candidate scan ordering: participation byte below 8, then the first
        # skip-state comparison before the self and byte-0x18 exclusions.
        self.assert_bytes_at_va(0x0049B8F1, bytes.fromhex(
            "83 f8 08 0f 8c 05 00 00 00 e9 be ff ff ff"))
        self.assert_bytes_at_va(0x0049B919, bytes.fromhex(
            "83 f8 0f 0f 85 05 00 00 00 e9 96 ff ff ff"))
        # Radius five is the last pushed argument; the matching candidate is
        # written to the shared collision-index word before return one.
        self.assert_bytes_at_va(0x0049BA5D, bytes.fromhex("6a 05"))
        self.assert_bytes_at_va(0x0049BAAD, bytes.fromhex(
            "8b 4d f8 66 89 0d d8 5d 64 00 b0 01"))
        # Interaction-hit integration restores the pre-step position, gates the
        # sticky-car path on the global being at most three, counts repeats and
        # writes the spin-state tail.
        self.assert_bytes_at_va(0x0049060E, bytes.fromhex(
            "83 3d 7c 87 71 00 03 0f 8e 05 00 00 00 e9 0a 02 00 00"))
        self.assert_bytes_at_va(0x0049063B, bytes.fromhex("66 89 44 11 04"))
        self.assert_bytes_at_va(0x00490662, bytes.fromhex(
            "83 bd ec f7 ff ff 07 0f 8c 76 00 00 00"))
        self.assert_bytes_at_va(0x00490687, bytes.fromhex(
            "66 c7 44 08 06 83 00"))
        self.assert_bytes_at_va(0x004906A6, bytes.fromhex("c6 44 08 6a 00"))
        self.assert_bytes_at_va(0x004906E0, bytes.fromhex("66 89 44 11 62"))
        # A cleared interaction resets the sticky globals to 99/0.
        self.assert_bytes_at_va(0x00490816, bytes.fromhex(
            "c7 05 7c 87 71 00 63 00 00 00 c7 05 80 87 71 00 00 00 00 00"))

    def test_wave14_lap_completion_core_bytes(self):
        # Fast-lap guard: minute below one, nonzero lap byte and second below
        # 0x1e returns zero before any counters are mutated.
        self.assert_bytes_at_va(0x0049737F, bytes.fromhex(
            "83 f8 01 0f 8d 53 00 00 00"))
        self.assert_bytes_at_va(0x004973A6, bytes.fromhex(
            "85 c0 0f 8e 2d 00 00 00"))
        self.assert_bytes_at_va(0x004973CB, bytes.fromhex(
            "83 f8 1e 0f 8d 07 00 00 00 32 c0"))
        # Accepted laps increment the lap byte and pit phase, then decrement
        # remaining laps in that order.
        self.assert_bytes_at_va(0x004973F0, bytes.fromhex("fe 44 08 21"))
        self.assert_bytes_at_va(0x00497409, bytes.fromhex("66 ff 44 08 1a"))
        self.assert_bytes_at_va(0x00497423, bytes.fromhex("66 ff 4c 08 1c"))
        # Current-lap telemetry uses seven-word records: driver/team/lap then
        # hour/minute/second/fraction copies.
        self.assert_bytes_at_va(0x0049842C, bytes.fromhex("66 89 04 4d 16 88 63 00"))
        self.assert_bytes_at_va(0x004984E5, bytes.fromhex("66 89 04 4d 50 12 65 00"))
        # Accumulated race time first adds thousandths with a 1000 carry, then
        # seconds and minutes with 0x3c carries, and copies the totals into
        # car+0x4ea..0x4f0.
        self.assert_bytes_at_va(0x00498632, bytes.fromhex(
            "3d e8 03 00 00 0f 8c 40 00 00 00"))
        self.assert_bytes_at_va(0x004986D2, bytes.fromhex(
            "83 f8 3c 0f 8c 3e 00 00 00"))
        self.assert_bytes_at_va(0x004987DC, bytes.fromhex("66 89 84 11 ea 04 00 00"))
        self.assert_bytes_at_va(0x00498869, bytes.fromhex("66 89 84 11 f0 04 00 00"))
        # Per-lap total/current records use the entry lap slot. The validity
        # byte belongs to the current-lap table record, not the total table.
        self.assert_bytes_at_va(0x004988E7, bytes.fromhex("66 89 41 02"))
        self.assert_bytes_at_va(0x00498977, bytes.fromhex("66 89 41 04"))
        self.assert_bytes_at_va(0x00498A03, bytes.fromhex(
            "83 f8 01 0f 8f 0c 00 00 00"))
        self.assert_bytes_at_va(0x00498A0F, bytes.fromhex("c6 40 0b 00"))
        self.assert_bytes_at_va(0x00498A1B, bytes.fromhex("c6 40 0b 01"))

    def test_wave14_fastest_update_bytes(self):
        # Personal-best improvement copies minute/second/fraction from the
        # current lap into car+0x4f4..0x4f8 and stores lap-1 at +0x505.
        self.assert_bytes_at_va(0x00498D58, bytes.fromhex(
            "83 f8 01 0f 85 96 05 00 00"))
        self.assert_bytes_at_va(0x00498D7E, bytes.fromhex(
            "85 c0 0f 8e 71 05 00 00"))
        self.assert_bytes_at_va(0x00498DB8, bytes.fromhex("66 89 84 11 f4 04 00 00"))
        self.assert_bytes_at_va(0x00498E68, bytes.fromhex("88 84 11 05 05 00 00"))
        # Single-player time acceleration consumes one rand scaled x2 before
        # adding the lap-number jitter.
        self.assert_bytes_at_va(0x00498EAB, bytes.fromhex(
            "e8 08 0d 0a 00 03 c0 b9 ff 7f 00 00 99 f7 f9"))
        # The best-lap flag and bit-0x20 marker are written before the
        # commentary rand scaled x23.
        self.assert_bytes_at_va(0x004990A6, bytes.fromhex("c6 84 08 04 05 00 00 01"))
        self.assert_bytes_at_va(0x004990C8, bytes.fromhex("83 c8 20"))
        self.assert_bytes_at_va(0x004990F9, bytes.fromhex(
            "e8 ba 0a 0a 00 8d 0c 40 c1 e1 03 2b c8"))
        # Qualifying lap bytes at most three consume one further rand scaled
        # x3; lap four and above take the no-rand branch.
        self.assert_bytes_at_va(0x004991B2, bytes.fromhex(
            "83 f8 03 0f 8e 4a 00 00 00"))
        self.assert_bytes_at_va(0x00499205, bytes.fromhex(
            "e8 ae 09 0a 00 8d 04 40 b9 ff 7f 00 00 99 f7 f9"))
        # Fastest/session handling precedes the lap-timer reset, which in turn
        # precedes finish detection.
        self.assertLess(0x00498D58, 0x004992F7)
        self.assertLess(0x004992F7, 0x00499F36)
        self.assertLess(0x00499F36, 0x00499FE5)
        self.assert_bytes_at_va(0x00499F36, bytes.fromhex(
            "66 c7 84 08 e8 04 00 00 00 00"))

    def test_wave14_lap_finish_bytes(self):
        # Mode 2 finishes on lap >= target; every other mode finishes only on
        # lap > target, then non-mode-2 restores the overshot lap byte.
        self.assert_bytes_at_va(0x0049A02D, bytes.fromhex(
            "3b c1 0f 8d 50 00 00 00"))
        self.assert_bytes_at_va(0x0049A07D, bytes.fromhex(
            "3b c1 0f 8e 4d 03 00 00"))
        self.assert_bytes_at_va(0x0049A0AA, bytes.fromhex("fe 4c 08 21"))
        # In race mode the finisher enters state 0x87 and the finish counter
        # increments. Other finished sessions write focus-car damage value 2.
        self.assert_bytes_at_va(0x0049A0E7, bytes.fromhex(
            "66 c7 44 08 78 02 00"))
        self.assert_bytes_at_va(0x0049A118, bytes.fromhex(
            "66 c7 44 08 06 87 00"))
        self.assert_bytes_at_va(0x0049A11F, bytes.fromhex(
            "66 ff 05 4e d2 66 00"))
        # The first-finisher cascade scans all 0x27 cars, keeps state 0x85
        # eligible, saves the old state at +8, writes state 0x87 and clears the
        # per-car zero flag.
        self.assert_bytes_at_va(0x0049A247, bytes.fromhex(
            "83 7d 8c 27 0f 8d 5e 01 00 00"))
        self.assert_bytes_at_va(0x0049A340, bytes.fromhex(
            "3d 8e 00 00 00"))
        self.assert_bytes_at_va(0x0049A37F, bytes.fromhex("66 89 44 11 08"))
        self.assert_bytes_at_va(0x0049A399, bytes.fromhex(
            "66 c7 44 08 06 87 00"))
        self.assert_bytes_at_va(0x0049A3A3, bytes.fromhex(
            "c6 80 60 74 64 00 00"))
        # First finisher records a 0x10-byte queue entry: type 9, car index,
        # terminator -1, then increments the queue counter.
        self.assert_bytes_at_va(0x0049A1F4, bytes.fromhex(
            "c7 80 a0 de 66 00 09 00 00 00"))
        self.assert_bytes_at_va(0x0049A20A, bytes.fromhex("89 81 a4 de 66 00"))
        self.assert_bytes_at_va(0x0049A218, bytes.fromhex(
            "c7 80 a8 de 66 00 ff ff ff ff"))
        self.assert_bytes_at_va(0x0049A222, bytes.fromhex("ff 05 0c e5 66 00"))

    def test_wave15_base_tyre_wear_bytes(self):
        # FUN_0049d3a0 subtracts six and unsigned-dispatches tyre types 6..11.
        # The emitted case values are 20/3-or-1 for type 6 by wetness, then
        # 10, 5, mode-dependent 6/3, 2 and 1. Type 6 can write damage word 1
        # for AI cars after lap four or emit the player wrong-tyre message.
        self.assert_bytes_at_va(0x0049D51B, bytes.fromhex("83 6d f4 06"))
        self.assert_bytes_at_va(0x0049D51F, bytes.fromhex("83 7d f4 05"))
        self.assert_bytes_at_va(0x0049D52C, bytes.fromhex("ff 24 85 33 d5 49 00"))
        self.assert_bytes_at_va(0x0049D3CA, bytes.fromhex("c7 45 f8 14 00 00 00"))
        self.assert_bytes_at_va(0x0049D3E6, bytes.fromhex("c7 45 f8 03 00 00 00"))
        self.assert_bytes_at_va(0x0049D50A, bytes.fromhex("c7 45 f8 0a 00 00 00"))
        self.assert_bytes_at_va(0x0049D4BE, bytes.fromhex("c7 45 f8 05 00 00 00"))
        self.assert_bytes_at_va(0x0049D4DA, bytes.fromhex("c7 45 f8 06 00 00 00"))
        self.assert_bytes_at_va(0x0049D4E6, bytes.fromhex("c7 45 f8 03 00 00 00"))
        self.assert_bytes_at_va(0x0049D4F2, bytes.fromhex("c7 45 f8 02 00 00 00"))
        self.assert_bytes_at_va(0x0049D4FE, bytes.fromhex("c7 45 f8 01 00 00 00"))
        self.assert_bytes_at_va(0x0049D482, bytes.fromhex("66 c7 44 08 78 01 00"))
        # Wear rate is signed-clamped with the below-minus-90-to-180 quirk,
        # then one x3 roll decrements below 90 or increments above 90.
        self.assert_bytes_at_va(0x0049D5A7, bytes.fromhex("83 7d fc a6"))
        self.assert_bytes_at_va(0x0049D5B1, bytes.fromhex("c7 45 fc b4 00 00 00"))
        self.assert_bytes_at_va(0x0049D5C2, bytes.fromhex("c7 45 fc 00 00 00 00"))
        self.assert_bytes_at_va(0x0049D5EB, bytes.fromhex("ff 4d f8"))
        self.assert_bytes_at_va(0x0049D615, bytes.fromhex("ff 45 f8"))

    def test_wave15_raw_wear_projection_bytes(self):
        # FUN_0049bba0 derives the active tyre record pointer from byte +0x511
        # times three plus +0x517, reads stability input byte +0x72 and reads
        # or writes stability byte +0x5a1.
        self.assert_bytes_at_va(0x0049BC03, bytes.fromhex("8a 84 08 11 05 00 00"))
        self.assert_bytes_at_va(0x0049BC29, bytes.fromhex("05 17 05 00 00"))
        self.assert_bytes_at_va(0x0049BCA7, bytes.fromhex("0f be 44 08 72"))
        self.assert_bytes_at_va(0x0049BCF9, bytes.fromhex("8a 8c 08 a1 05 00 00"))
        self.assert_bytes_at_va(0x0049BD2A, bytes.fromhex("88 8c 10 a1 05 00 00"))

    def test_wave15_raw_wear_world_integration_bytes(self):
        # FUN_0049bba0 computes the per-lap stability wear score as
        # stability*5-500 plus signed word +0x5a4, then writes signed word
        # +0x5a2. The input and output words are distinct.
        self.assert_bytes_at_va(0x0049BF29, bytes.fromhex("8d 84 80 0c fe ff ff"))
        self.assert_bytes_at_va(0x0049BF45, bytes.fromhex("0f bf 8c 11 a4 05 00 00"))
        self.assert_bytes_at_va(0x0049BF64, bytes.fromhex("66 89 84 11 a2 05 00 00"))
        # Tyre-condition exhaustion zeroes the active tyre byte, consumes one
        # rand scaled by signed word 0x0066d3b4-4, writes schedule word +0x50e
        # and locks desire byte +0x50d to 100.
        self.assert_bytes_at_va(0x0049C09E, bytes.fromhex("c6 40 02 00"))
        self.assert_bytes_at_va(0x0049C0A7, bytes.fromhex("0f bf 0d b4 d3 66 00"))
        self.assert_bytes_at_va(0x0049C0AE, bytes.fromhex("83 e9 04"))
        self.assert_bytes_at_va(0x0049C0BC, bytes.fromhex("83 c0 02"))
        self.assert_bytes_at_va(0x0049C0D4, bytes.fromhex("66 89 84 11 0e 05 00 00"))
        self.assert_bytes_at_va(0x0049C0F1, bytes.fromhex("c6 84 08 0d 05 00 00 64"))
        # The component loop scans 19 components, resolves availability through
        # FUN_005115b0 and addresses condition words at component table +0x2e.
        self.assert_bytes_at_va(0x0049C4FF, bytes.fromhex("83 7d dc 13"))
        self.assert_bytes_at_va(0x0049C515, bytes.fromhex("e8 96 50 07 00"))
        self.assert_bytes_at_va(0x0049C542, bytes.fromhex("05 80 47 6b 00"))
        self.assert_bytes_at_va(0x0049C547, bytes.fromhex("83 c0 2e"))
        # Components 0..7 consume the x5 wear roll and, when it is zero, the
        # x230 quality roll against 100-quality*6 for one or two wear points.
        self.assert_bytes_at_va(0x0049C554, bytes.fromhex("83 7d dc 07"))
        self.assert_bytes_at_va(0x0049C57E, bytes.fromhex("8d 04 80"))
        self.assert_bytes_at_va(0x0049C591, bytes.fromhex("c7 45 e8 01 00 00 00"))
        self.assert_bytes_at_va(0x0049C5B0, bytes.fromhex("b9 64 00 00 00"))
        self.assert_bytes_at_va(0x0049C5B8, bytes.fromhex("8d 14 52"))
        self.assert_bytes_at_va(0x0049C5BB, bytes.fromhex("03 d2"))
        self.assert_bytes_at_va(0x0049C5BD, bytes.fromhex("2b ca"))
        self.assert_bytes_at_va(0x0049C5C7, bytes.fromhex("c7 45 e8 02 00 00 00"))
        # Components 11..18 consume the x13 roll. Failure/refill subtracts the
        # amount using signed condition arithmetic; AI refill is x50 plus 20,
        # player failure writes zero, and the player warning threshold is 25.
        self.assert_bytes_at_va(0x0049C5D3, bytes.fromhex("83 7d dc 0b"))
        self.assert_bytes_at_va(0x0049C5E2, bytes.fromhex("8d 0c 40"))
        self.assert_bytes_at_va(0x0049C5E5, bytes.fromhex("8d 04 88"))
        self.assert_bytes_at_va(0x0049C602, bytes.fromhex("0f bf 00"))
        self.assert_bytes_at_va(0x0049C605, bytes.fromhex("2b 45 e8"))
        self.assert_bytes_at_va(0x0049C608, bytes.fromhex("85 c0"))
        self.assert_bytes_at_va(0x0049C664, bytes.fromhex("83 c0 14"))
        self.assert_bytes_at_va(0x0049C675, bytes.fromhex("66 c7 00 00 00"))
        self.assert_bytes_at_va(0x0049C6E7, bytes.fromhex("83 f8 19"))
        # Component age bytes at table +0x56+component increment at the common
        # loop tail even when the availability test skipped wear processing.
        self.assert_bytes_at_va(0x0049C51F, bytes.fromhex("0f 84 59 02 00 00"))
        self.assert_bytes_at_va(0x0049C798, bytes.fromhex("fe 84 08 d6 47 6b 00"))

    def test_wave15_wear_service_tail_bytes(self):
        # After the component loop the oracle calls the empty helper at
        # FUN_0049d630 before the service tail. The player/AI split reads the
        # team-control byte through team stride 3704 at 0x0069eb3b.
        self.assert_bytes_at_va(0x0049C7A8, bytes.fromhex("e8 83 0e 00 00"))
        self.assert_bytes_at_va(0x0049D630, bytes.fromhex("55 8b ec 53 56 57 5f 5e 5b c9 c3"))
        self.assert_bytes_at_va(0x0049C87D, bytes.fromhex("8a 04 85 3b eb 69 00"))
        self.assert_bytes_at_va(0x0049C889, bytes.fromhex("83 f8 01"))
        # AI wrong-tyre correction uses weather byte 0x00645fca, consumes one
        # x3 roll, corrects before lap five or writes damage word +0x78 to 1.
        self.assert_bytes_at_va(0x0049C8A4, bytes.fromhex("0f be 05 ca 5f 64 00"))
        self.assert_bytes_at_va(0x0049C8B9, bytes.fromhex("8d 04 40"))
        self.assert_bytes_at_va(0x0049C8EA, bytes.fromhex("83 f8 05"))
        self.assert_bytes_at_va(0x0049C934, bytes.fromhex("88 84 11 17 05 00 00"))
        self.assert_bytes_at_va(0x0049C955, bytes.fromhex("66 c7 44 08 78 01 00"))
        # The non-wet branch repeats the x3 correction roll in wet weather and
        # consumes a second x3 roll at exactly weather value 2; roll 1 clears
        # damage to zero.
        self.assert_bytes_at_va(0x0049C968, bytes.fromhex("83 f8 01"))
        self.assert_bytes_at_va(0x0049C976, bytes.fromhex("8d 04 40"))
        self.assert_bytes_at_va(0x0049CA20, bytes.fromhex("83 f8 02"))
        self.assert_bytes_at_va(0x0049CA2E, bytes.fromhex("8d 04 40"))
        self.assert_bytes_at_va(0x0049CA39, bytes.fromhex("83 f8 01"))
        self.assert_bytes_at_va(0x0049CA57, bytes.fromhex("66 c7 44 08 78 00 00"))
        # AI service urgency writes damage 1 when signed active tyre condition
        # is at most 10, or when fuel is at most 2 and one x2 roll returns 0.
        self.assert_bytes_at_va(0x0049CA7E, bytes.fromhex("83 f8 0a"))
        self.assert_bytes_at_va(0x0049CA9C, bytes.fromhex("66 c7 44 08 78 01 00"))
        self.assert_bytes_at_va(0x0049CAB8, bytes.fromhex("0f be 44 08 7e"))
        self.assert_bytes_at_va(0x0049CACB, bytes.fromhex("03 c0"))
        self.assert_bytes_at_va(0x0049CAF2, bytes.fromhex("66 c7 44 08 78 01 00"))
        # The player branch uses message 0x65/0x66 boundaries, the external
        # spin predicate, then one x5 wrong-tyre spin roll in weather above 2.
        self.assert_bytes_at_va(0x0049CB10, bytes.fromhex("6a 65"))
        self.assert_bytes_at_va(0x0049CB53, bytes.fromhex("03 c0"))
        self.assert_bytes_at_va(0x0049CB67, bytes.fromhex("6a 66"))
        self.assert_bytes_at_va(0x0049CB86, bytes.fromhex("e8 15 2d 08 00"))
        self.assert_bytes_at_va(0x0049CBF9, bytes.fromhex("83 f8 02"))
        self.assert_bytes_at_va(0x0049CC07, bytes.fromhex("8d 04 80"))
        self.assert_bytes_at_va(0x0049CC8E, bytes.fromhex("83 7d cc 06"))

    def test_wave15_incident_apply_bytes(self):
        # FUN_0051f7e0 skips session kind 4 and pit-lane state 0x84. Otherwise
        # it consumes one track-length-minus-four roll, writes schedule +2 and
        # desire 100, stores the incident byte by car index at 0x00647460 and
        # emits message boundary 0x68.
        self.assert_bytes_at_va(0x0051F7E8, bytes.fromhex("a0 37 dc 66 00"))
        self.assert_bytes_at_va(0x0051F810, bytes.fromhex("3d 84 00 00 00"))
        self.assert_bytes_at_va(0x0051F825, bytes.fromhex("0f bf 0d b4 d3 66 00"))
        self.assert_bytes_at_va(0x0051F82C, bytes.fromhex("83 e9 04"))
        self.assert_bytes_at_va(0x0051F83A, bytes.fromhex("83 c0 02"))
        self.assert_bytes_at_va(0x0051F852, bytes.fromhex("66 89 84 11 0e 05 00 00"))
        self.assert_bytes_at_va(0x0051F86F, bytes.fromhex("c6 84 08 0d 05 00 00 64"))
        self.assert_bytes_at_va(0x0051F87D, bytes.fromhex("88 81 60 74 64 00"))
        self.assert_bytes_at_va(0x0051F885, bytes.fromhex("6a 68"))

    def test_wave15_pre_service_event_queue_bytes(self):
        # After empty FUN_0049d630, non-pit-lane states call the large display
        # boundary FUN_00482840(0x18,1). Player-controlled cars in pit phase
        # at least one then queue event 0x1c through FUN_00528070.
        self.assert_bytes_at_va(0x0049C7C5, bytes.fromhex("0f bf 44 08 06"))
        self.assert_bytes_at_va(0x0049C7CA, bytes.fromhex("3d 84 00 00 00"))
        self.assert_bytes_at_va(0x0049C7D5, bytes.fromhex("6a 01"))
        self.assert_bytes_at_va(0x0049C7D7, bytes.fromhex("6a 18"))
        self.assert_bytes_at_va(0x0049C7D9, bytes.fromhex("e8 62 60 fe ff"))
        self.assert_bytes_at_va(0x0049C835, bytes.fromhex("0f bf 44 08 1a"))
        self.assert_bytes_at_va(0x0049C83A, bytes.fromhex("83 f8 01"))
        self.assert_bytes_at_va(0x0049C845, bytes.fromhex("6a 1c"))
        self.assert_bytes_at_va(0x0049C84B, bytes.fromhex("e8 20 b8 08 00"))
        # FUN_00528070 accepts event 0x1c or 0x1b unconditionally, otherwise
        # only for team-control byte 1. Accepted events append car/code/value
        # triplets at 0x0066d270 and increment count dword 0x0066d3a8.
        self.assert_bytes_at_va(0x00528079, bytes.fromhex("a1 a8 d3 66 00"))
        self.assert_bytes_at_va(0x00528081, bytes.fromhex("83 7d 0c 1c"))
        self.assert_bytes_at_va(0x00528090, bytes.fromhex("83 7d 0c 1b"))
        self.assert_bytes_at_va(0x005280C9, bytes.fromhex("8a 04 85 3b eb 69 00"))
        self.assert_bytes_at_va(0x005280D5, bytes.fromhex("83 f8 01"))
        self.assert_bytes_at_va(0x005280EC, bytes.fromhex("89 04 8d 70 d2 66 00"))
        self.assert_bytes_at_va(0x005280FC, bytes.fromhex("89 04 8d 74 d2 66 00"))
        self.assert_bytes_at_va(0x0052810C, bytes.fromhex("89 04 8d 78 d2 66 00"))
        self.assert_bytes_at_va(0x00528113, bytes.fromhex("ff 05 a8 d3 66 00"))

    def test_wave15_late_failure_roll_bytes(self):
        # FUN_0049d1f0 computes table byte +2 * 25 + 0x294, adjusts it by
        # +10/+20 when table word +0x2a is 6/5, and reports whether that limit
        # reaches the caller-supplied threshold.
        self.assert_bytes_at_va(0x0049D21B, bytes.fromhex("8a 40 02"))
        self.assert_bytes_at_va(0x0049D223, bytes.fromhex("8d 04 80"))
        self.assert_bytes_at_va(0x0049D226, bytes.fromhex("8d 04 80"))
        self.assert_bytes_at_va(0x0049D229, bytes.fromhex("05 94 02 00 00"))
        self.assert_bytes_at_va(0x0049D234, bytes.fromhex("0f bf 40 2a"))
        self.assert_bytes_at_va(0x0049D238, bytes.fromhex("83 f8 06"))
        self.assert_bytes_at_va(0x0049D241, bytes.fromhex("83 45 fc 0a"))
        self.assert_bytes_at_va(0x0049D251, bytes.fromhex("83 f8 05"))
        self.assert_bytes_at_va(0x0049D25A, bytes.fromhex("83 45 fc 14"))
        self.assert_bytes_at_va(0x0049D261, bytes.fromhex("39 45 fc"))
        # FUN_0049d290 computes byte+1*14 + byte+0x11*10 + byte+0x0c*25 +
        # byte+0x0b*18 and compares it with threshold_word-600.
        self.assert_bytes_at_va(0x0049D2C2, bytes.fromhex("8a 40 01"))
        self.assert_bytes_at_va(0x0049D2CC, bytes.fromhex("c1 e0 03"))
        self.assert_bytes_at_va(0x0049D2D9, bytes.fromhex("8a 40 11"))
        self.assert_bytes_at_va(0x0049D2E1, bytes.fromhex("8d 04 80"))
        self.assert_bytes_at_va(0x0049D2EC, bytes.fromhex("8a 40 0c"))
        self.assert_bytes_at_va(0x0049D2F4, bytes.fromhex("8d 04 80"))
        self.assert_bytes_at_va(0x0049D300, bytes.fromhex("8a 40 0b"))
        self.assert_bytes_at_va(0x0049D308, bytes.fromhex("03 c0"))
        self.assert_bytes_at_va(0x0049D30A, bytes.fromhex("8d 04 c0"))
        self.assert_bytes_at_va(0x0049D323, bytes.fromhex("8a 04 85 35 eb 69 00"))
        self.assert_bytes_at_va(0x0049D32F, bytes.fromhex("c1 e0 05"))
        self.assert_bytes_at_va(0x0049D332, bytes.fromhex("0f bf 80 f2 de 69 00"))
        self.assert_bytes_at_va(0x0049D339, bytes.fromhex("2d 58 02 00 00"))
        self.assert_bytes_at_va(0x0049D33E, bytes.fromhex("3b 45 fc"))
        # Both late-race failure blocks are gated by signed word 0x0067d830
        # above 11 and unsigned lap byte above 47. Control byte 0 uses x120
        # rolls; control byte 1 uses x11 for the first failure and x9 for the
        # second. Successful rolls set flags 0x20/0x40.
        self.assert_bytes_at_va(0x0049CC9D, bytes.fromhex("0f bf 05 30 d8 67 00"))
        self.assert_bytes_at_va(0x0049CCA4, bytes.fromhex("83 f8 0b"))
        self.assert_bytes_at_va(0x0049CCCB, bytes.fromhex("83 f8 2f"))
        self.assert_bytes_at_va(0x0049CD06, bytes.fromhex("e8 e5 04 00 00"))
        self.assert_bytes_at_va(0x0049CD42, bytes.fromhex("c1 e0 03"))
        self.assert_bytes_at_va(0x0049CD45, bytes.fromhex("8d 04 40"))
        self.assert_bytes_at_va(0x0049CD48, bytes.fromhex("8d 04 80"))
        self.assert_bytes_at_va(0x0049CD89, bytes.fromhex("8d 0c 80"))
        self.assert_bytes_at_va(0x0049CD8C, bytes.fromhex("8d 04 48"))
        self.assert_bytes_at_va(0x0049CDA0, bytes.fromhex("6a 09"))
        self.assert_bytes_at_va(0x0049CDB1, bytes.fromhex("83 88 84 00 00 00 20"))
        self.assert_bytes_at_va(0x0049CE05, bytes.fromhex("e8 86 04 00 00"))
        self.assert_bytes_at_va(0x0049CE41, bytes.fromhex("c1 e0 03"))
        self.assert_bytes_at_va(0x0049CE88, bytes.fromhex("8d 04 c0"))
        self.assert_bytes_at_va(0x0049CE9C, bytes.fromhex("6a 47"))
        self.assert_bytes_at_va(0x0049CEAD, bytes.fromhex("83 88 84 00 00 00 40"))
        # The lap-triggered byte+0x535 decrement uses lap equality against
        # byte 0x0066d188-0x15, signed word 0x0067d830 above 14, one roll
        # scaled by table byte +2 * 2 + 0x1a, then equality with word +0x2a.
        self.assert_bytes_at_va(0x0049CF0E, bytes.fromhex("8a 44 08 21"))
        self.assert_bytes_at_va(0x0049CF19, bytes.fromhex("8a 0d 88 d1 66 00"))
        self.assert_bytes_at_va(0x0049CF1F, bytes.fromhex("83 e9 15"))
        self.assert_bytes_at_va(0x0049CF31, bytes.fromhex("83 f8 0e"))
        self.assert_bytes_at_va(0x0049CF3D, bytes.fromhex("8a 40 02"))
        self.assert_bytes_at_va(0x0049CF45, bytes.fromhex("03 c0"))
        self.assert_bytes_at_va(0x0049CF47, bytes.fromhex("83 c0 1a"))
        self.assert_bytes_at_va(0x0049CF52, bytes.fromhex("0f af 45 e0"))
        self.assert_bytes_at_va(0x0049CF7C, bytes.fromhex("8a 84 08 35 05 00 00"))
        self.assert_bytes_at_va(0x0049CF8B, bytes.fromhex("0f bf 49 2a"))
        self.assert_bytes_at_va(0x0049CFAC, bytes.fromhex("fe 8c 08 35 05 00 00"))

    def test_wave15_reliability_assessment_bytes(self):
        # The final reliability assessment is skipped only when byte
        # 0x0066dc37 equals 4. Missing words +0x16/+0x18 set flag 0x80 and
        # select incident code 0x11.
        self.assert_bytes_at_va(0x0049CFD2, bytes.fromhex("a0 37 dc 66 00"))
        self.assert_bytes_at_va(0x0049CFDA, bytes.fromhex("0f 84 3a 01 00 00"))
        self.assert_bytes_at_va(0x0049CFEA, bytes.fromhex("0f bf 40 16"))
        self.assert_bytes_at_va(0x0049CFF9, bytes.fromhex("0f bf 40 18"))
        self.assert_bytes_at_va(0x0049D005, bytes.fromhex("c7 45 e8 11 00 00 00"))
        self.assert_bytes_at_va(0x0049D00F, bytes.fromhex("81 88 84 00 00 00 80 00 00 00"))
        # Table word +0x1a has the below-minus-90-to-180 quirk, then negative
        # clamping to zero; below 10 sets flag 4 and above 170 sets flag 8.
        self.assert_bytes_at_va(0x0049D01C, bytes.fromhex("0f bf 40 1a"))
        self.assert_bytes_at_va(0x0049D023, bytes.fromhex("83 7d ec a6"))
        self.assert_bytes_at_va(0x0049D02D, bytes.fromhex("c7 45 ec b4 00 00 00"))
        self.assert_bytes_at_va(0x0049D03E, bytes.fromhex("c7 45 ec 00 00 00 00"))
        self.assert_bytes_at_va(0x0049D045, bytes.fromhex("83 7d ec 0a"))
        self.assert_bytes_at_va(0x0049D052, bytes.fromhex("83 88 84 00 00 00 04"))
        self.assert_bytes_at_va(0x0049D065, bytes.fromhex("81 7d ec aa 00 00 00"))
        self.assert_bytes_at_va(0x0049D075, bytes.fromhex("83 88 84 00 00 00 08"))
        # Table word +0x2c outside [30,80] sets flag 2. Zero fuel sets flag
        # 0x100 and overrides the incident code with 2 before the final call.
        self.assert_bytes_at_va(0x0049D086, bytes.fromhex("0f bf 40 2c"))
        self.assert_bytes_at_va(0x0049D08A, bytes.fromhex("83 f8 50"))
        self.assert_bytes_at_va(0x0049D09D, bytes.fromhex("83 88 84 00 00 00 02"))
        self.assert_bytes_at_va(0x0049D0B0, bytes.fromhex("83 f8 1e"))
        self.assert_bytes_at_va(0x0049D0DF, bytes.fromhex("0f be 44 08 7e"))
        self.assert_bytes_at_va(0x0049D0EF, bytes.fromhex("81 88 84 00 00 00 00 01 00 00"))
        self.assert_bytes_at_va(0x0049D0F9, bytes.fromhex("c7 45 e8 02 00 00 00"))
        self.assert_bytes_at_va(0x0049D112, bytes.fromhex("e8 c9 26 08 00"))

    def test_wave15_player_pit_branch_bytes(self):
        # The player-team branch is not the AI fuel/tyre service tail. Damage
        # 3 skips it. With network interaction available the original backs
        # the lane tick up, recomputes lane position, copies the biased lane
        # row into +0x508/+0x50a and x/y, clears team control, returns to
        # state 0x84 and clears +0x64. Without interaction it calls the
        # service helper and sets +0x64 to 150.
        self.assert_bytes_at_va(0x0049682B, bytes.fromhex("0f bf 44 08 78"))
        self.assert_bytes_at_va(0x00496830, bytes.fromhex("83 f8 03 0f 84 19 02 00 00"))
        self.assert_bytes_at_va(0x00496839, bytes.fromhex("83 3d ee b2 57 00 00"))
        self.assert_bytes_at_va(0x00496846, bytes.fromhex("83 3d e6 b2 57 00 00"))
        self.assert_bytes_at_va(0x00496875, bytes.fromhex("66 ff 8c 08 7a 05 00 00"))
        self.assert_bytes_at_va(0x0049689A, bytes.fromhex("0f af 05 62 ec 68 00"))
        self.assert_bytes_at_va(0x004968A1, bytes.fromhex("b9 be 00 00 00 2b d2 f7 f1"))
        self.assert_bytes_at_va(0x0049690B, bytes.fromhex("66 89 84 11 08 05 00 00"))
        self.assert_bytes_at_va(0x00496945, bytes.fromhex("66 89 04 11"))
        self.assert_bytes_at_va(0x0049698D, bytes.fromhex("66 89 84 11 0a 05 00 00"))
        self.assert_bytes_at_va(0x004969C7, bytes.fromhex("66 89 44 11 02"))
        self.assert_bytes_at_va(0x004969E6, bytes.fromhex("c6 80 a0 15 65 00 00"))
        self.assert_bytes_at_va(0x00496A02, bytes.fromhex("66 c7 44 08 06 84 00"))
        self.assert_bytes_at_va(0x00496A1E, bytes.fromhex("66 c7 44 08 64 00 00"))
        self.assert_bytes_at_va(0x00496A2E, bytes.fromhex("e8 8d ac fe ff"))
        self.assert_bytes_at_va(0x00496A4B, bytes.fromhex("66 c7 44 08 64 96 00"))

    def test_wave15_ai_service_setup_bytes(self):
        # AI service restores active tyre condition to 100 and initially uses
        # 150 ticks. In race mode the fuel delta drives stop-duration and
        # converted service-counter hooks; otherwise fuel is simply set to 30.
        # Weather tyre selection is written into the active three-byte record.
        self.assert_bytes_at_va(0x00496AA3, bytes.fromhex("c6 40 02 64"))
        self.assert_bytes_at_va(0x00496ABC, bytes.fromhex("66 c7 44 08 64 96 00"))
        self.assert_bytes_at_va(0x00496AE8, bytes.fromhex("0f be 44 08 7e"))
        self.assert_bytes_at_va(0x00496AF7, bytes.fromhex("e8 e4 9c 08 00"))
        self.assert_bytes_at_va(0x00496B03, bytes.fromhex("e8 78 9e 08 00"))
        self.assert_bytes_at_va(0x00496B25, bytes.fromhex("2b 85 5c ff ff ff"))
        self.assert_bytes_at_va(0x00496B73, bytes.fromhex("66 89 84 11 12 05 00 00"))
        self.assert_bytes_at_va(0x00496BA0, bytes.fromhex("66 89 44 11 64"))
        self.assert_bytes_at_va(0x00496BE0, bytes.fromhex("e8 eb 93 09 00"))
        self.assert_bytes_at_va(0x00496C02, bytes.fromhex("c6 44 08 7e 1e"))
        self.assert_bytes_at_va(0x00496C07, bytes.fromhex("e8 24 05 ff ff"))
        self.assert_bytes_at_va(0x00496C12, bytes.fromhex("88 01"))

    def test_wave15_pit_positioning_bytes(self):
        # The common post-arrival positioning path passes the lateral delta
        # byte to FUN_004a1b80, stores low/high packed words at +0x508/+0x50a
        # and copies those same words into x/y.
        self.assert_bytes_at_va(0x00496708, bytes.fromhex(
            "0f be 05 a0 d1 66 00 50"))
        self.assert_bytes_at_va(0x00496714, bytes.fromhex("e8 67 b4 00 00"))
        self.assert_bytes_at_va(0x0049673E, bytes.fromhex("66 89 84 11 08 05 00 00"))
        self.assert_bytes_at_va(0x00496778, bytes.fromhex("66 89 04 11"))
        self.assert_bytes_at_va(0x00496798, bytes.fromhex("66 89 84 11 0a 05 00 00"))
        self.assert_bytes_at_va(0x004967D2, bytes.fromhex("66 89 44 11 02"))

    def test_wave15_pit_exit_bytes(self):
        # Pit exit uses raw lane-end coordinates for the inverse row lookup
        # (the -4 lane-pixel bias is added back before the call), doubles the
        # row into car+4, restores normal state and writes fixed pace values.
        self.assert_bytes_at_va(0x00496C36, bytes.fromhex(
            "3b 05 62 ec 68 00 0f 8c 8e 06 00 00"))
        self.assert_bytes_at_va(0x00496CD2, bytes.fromhex("66 c7 44 08 06 08 00"))
        self.assert_bytes_at_va(0x00496CEE, bytes.fromhex("66 c7 44 08 0e 00 00"))
        self.assert_bytes_at_va(0x00496CFB, bytes.fromhex("83 c0 04"))
        self.assert_bytes_at_va(0x00496D05, bytes.fromhex("83 c0 04"))
        self.assert_bytes_at_va(0x00496D11, bytes.fromhex("03 c0"))
        self.assert_bytes_at_va(0x00496D28, bytes.fromhex("66 89 44 11 04"))
        self.assert_bytes_at_va(0x00496D42, bytes.fromhex("66 c7 44 08 1a ff ff"))
        self.assert_bytes_at_va(0x00496E11, bytes.fromhex("66 c7 84 08 30 05 00 00 58 1b"))
        self.assert_bytes_at_va(0x00496E30, bytes.fromhex("c7 84 08 36 05 00 00 80 3e 00 00"))
        self.assert_bytes_at_va(0x00496E81, bytes.fromhex("66 89 84 11 80 00 00 00"))
        # Empty fuel retires only inside the original mode/lap gate. Otherwise
        # incident state is cleared, desire may become 99, the damage roll is
        # scaled by driver byte times twenty plus eleven, and race mode
        # consumes the final x3 commentary roll.
        self.assert_bytes_at_va(0x00496F3A, bytes.fromhex("66 c7 44 08 06 82 00"))
        self.assert_bytes_at_va(0x00496F44, bytes.fromhex("c6 80 60 74 64 00 02"))
        self.assert_bytes_at_va(0x00496FC5, bytes.fromhex("c6 84 08 0d 05 00 00 63"))
        self.assert_bytes_at_va(0x00496FD0, bytes.fromhex("c6 80 60 74 64 00 00"))
        self.assert_bytes_at_va(0x00497007, bytes.fromhex(
            "c1 e0 02 8d 04 80 83 c0 0b"))
        self.assert_bytes_at_va(0x00497016, bytes.fromhex("e8 9d 2b 0a 00"))

    def test_wave15_pit_arrival_bytes(self):
        # State 0x84 arrival compares team pitbox position with lane +0x578,
        # invokes lap completion first, then either consumes the occupied-team
        # branch or performs race-mode service acceptance. Damage 2 retires;
        # damage 3 starts with 0x23 service ticks; otherwise service starts at
        # zero. The race commentary roll is scaled x3.
        self.assert_bytes_at_va(0x00496342, bytes.fromhex(
            "3b c1 0f 8f cf 08 00 00"))
        self.assert_bytes_at_va(0x0049634E, bytes.fromhex("e8 8d 0f 00 00"))
        self.assert_bytes_at_va(0x00496395, bytes.fromhex("66 c7 44 08 06 85 00"))
        self.assert_bytes_at_va(0x004963D5, bytes.fromhex("c6 80 a0 15 65 00 00"))
        self.assert_bytes_at_va(0x004963F1, bytes.fromhex("66 c7 44 08 1a ff ff"))
        self.assert_bytes_at_va(0x0049649A, bytes.fromhex("66 c7 44 08 06 82 00"))
        self.assert_bytes_at_va(0x004964A4, bytes.fromhex("c6 80 60 74 64 00 0d"))
        self.assert_bytes_at_va(0x00496537, bytes.fromhex("c6 80 a0 15 65 00 01"))
        self.assert_bytes_at_va(0x00496553, bytes.fromhex("66 c7 44 08 06 85 00"))
        self.assert_bytes_at_va(0x00496592, bytes.fromhex("66 c7 44 08 64 23 00"))
        self.assert_bytes_at_va(0x004965C3, bytes.fromhex("66 c7 44 08 64 00 00"))
        self.assert_bytes_at_va(0x004965DA, bytes.fromhex(
            "e8 d9 35 0a 00 8d 04 40 b9 ff 7f 00 00"))
        self.assert_bytes_at_va(0x004966AB, bytes.fromhex("66 c7 44 08 06 8d 00"))

    def test_wave15_pit_service_bytes(self):
        # State 0x85 decrements service counter +0x64. Reaching zero consumes
        # exactly one x100 roll; values below 4-driver byte extend service to
        # 0x32, otherwise service state is cleared in oracle order and lane
        # x/y are restored with the -4 pixel bias before the fuel-retirement
        # branch.
        self.assert_bytes_at_va(0x00495F2C, bytes.fromhex("66 ff 4c 08 64"))
        self.assert_bytes_at_va(0x00495F8A, bytes.fromhex(
            "e8 29 3c 0a 00 c1 e0 02 8d 04 80 8d 04 80"))
        self.assert_bytes_at_va(0x00495FA0, bytes.fromhex(
            "3b d8 0f 8e 21 00 00 00"))
        self.assert_bytes_at_va(0x00495FBD, bytes.fromhex("66 c7 44 08 64 32 00"))
        self.assert_bytes_at_va(0x00496021, bytes.fromhex("66 c7 44 08 64 00 00"))
        self.assert_bytes_at_va(0x00496042, bytes.fromhex("c6 80 a0 15 65 00 00"))
        self.assert_bytes_at_va(0x0049607D, bytes.fromhex("66 c7 44 08 78 00 00"))
        self.assert_bytes_at_va(0x004960B0, bytes.fromhex("83 e8 04"))
        self.assert_bytes_at_va(0x004960C8, bytes.fromhex("66 89 04 11"))
        self.assert_bytes_at_va(0x004960F8, bytes.fromhex("83 e8 04"))
        self.assert_bytes_at_va(0x00496110, bytes.fromhex("66 89 44 11 02"))
        self.assert_bytes_at_va(0x00496146, bytes.fromhex(
            "0f be 44 08 7e 85 c0 0f 8f 86 01 00 00"))
        self.assert_bytes_at_va(0x00496168, bytes.fromhex("c6 44 08 7e 00"))

    def test_wave15_pitlane_movement_bytes(self):
        # Pit-lane movement is skipped while service counter +0x64 is nonzero.
        # Otherwise +0x57a increments, the low 32-bit product with the lane
        # scalar is unsigned-divided by 0xbe and written to +0x578. Lane x/y
        # use the -4 pixel bias and heading comes from lane row word +4.
        self.assert_bytes_at_va(0x00495A41, bytes.fromhex(
            "0f bf 44 08 64 85 c0 0f 85 43 04 00 00"))
        self.assert_bytes_at_va(0x00495A63, bytes.fromhex("66 ff 84 08 7a 05 00 00"))
        self.assert_bytes_at_va(0x00495AAB, bytes.fromhex(
            "0f af 05 62 ec 68 00 b9 be 00 00 00 2b d2 f7 f1"))
        self.assert_bytes_at_va(0x00495AD0, bytes.fromhex("66 89 84 11 78 05 00 00"))
        self.assert_bytes_at_va(0x00495CF3, bytes.fromhex("83 e8 04"))
        self.assert_bytes_at_va(0x00495D0B, bytes.fromhex("66 89 04 11"))
        self.assert_bytes_at_va(0x00495D3B, bytes.fromhex("83 e8 04"))
        self.assert_bytes_at_va(0x00495D53, bytes.fromhex("66 89 44 11 02"))
        self.assert_bytes_at_va(0x00495D99, bytes.fromhex("66 89 44 11 0a"))
        # In multiplayer state 0x85, a collision ahead (or equal-position
        # lower-index blocker) rewinds both lane counters and skips movement.
        self.assert_bytes_at_va(0x00495B79, bytes.fromhex(
            "3d 85 00 00 00 0f 85 1a 01 00 00"))
        self.assert_bytes_at_va(0x00495BD9, bytes.fromhex("66 ff 8c 08 7a 05 00 00"))
        self.assert_bytes_at_va(0x00495BFC, bytes.fromhex("66 89 84 11 78 05 00 00"))

    def test_wave15_mode4_predispatch_bytes(self):
        # Session mode 4 skips state 0x85 outright. Its first notification
        # roll is scaled by 147 through the x9/plus-x8-times/plus-x2-times
        # chain and is consumed only after the car-byte, pit-phase and
        # message-byte gates pass.
        self.assert_bytes_at_va(0x0048CD24, bytes.fromhex("3d 85 00 00 00"))
        self.assert_bytes_at_va(0x0048CD2F, bytes.fromhex("e9 d8 f2 ff ff"))
        self.assert_bytes_at_va(0x0048CD61, bytes.fromhex("0f bf 44 08 1a"))
        self.assert_bytes_at_va(0x0048CD7D, bytes.fromhex("e8 36 ce 0a 00"))
        self.assert_bytes_at_va(0x0048CD82, bytes.fromhex("8d 0c c0 8d 0c c8 8d 04 48"))
        self.assert_bytes_at_va(0x0048CDF0, bytes.fromhex("c6 05 c8 d1 66 00 01"))
        # The lateral manoeuvre requires position >0x2bc and positive pit
        # phase, consumes an independent x11 roll and triggers on roll 1.
        self.assert_bytes_at_va(0x0048CE14, bytes.fromhex("3d bc 02 00 00"))
        self.assert_bytes_at_va(0x0048CE37, bytes.fromhex("0f bf 44 08 1a"))
        self.assert_bytes_at_va(0x0048CE49, bytes.fromhex("8d 0c 80 8d 04 48"))
        self.assert_bytes_at_va(0x0048CE57, bytes.fromhex("83 f8 01"))
        self.assert_bytes_at_va(0x0048CE60, bytes.fromhex("6a 04"))
        self.assert_bytes_at_va(0x0048CF2B, bytes.fromhex("6a fc"))
        self.assert_bytes_at_va(0x0048CFA1, bytes.fromhex("66 c7 44 08 6c 73 00"))
        # Commentary uses x47 for event 8 and x147 for event 10; the event-10
        # roll is skipped only when event 8 was actually emitted.
        self.assert_bytes_at_va(0x0048CFBE, bytes.fromhex("c1 e1 04 8d 0c 49 2b c8"))
        self.assert_bytes_at_va(0x0048CFFB, bytes.fromhex("c6 05 c6 d1 66 00 01"))
        self.assert_bytes_at_va(0x0048D01B, bytes.fromhex("8d 0c c0 8d 0c c8 8d 04 48"))
        self.assert_bytes_at_va(0x0048D057, bytes.fromhex("c6 05 c7 d1 66 00 01"))

    def test_wave15_state8c_timeout_core_bytes(self):
        # State 0x8c reads the old crash counter before incrementing it; the
        # timeout test uses that pre-increment value. At nine or above the
        # core writes state 0x82, initializes incident byte 0x0c when empty,
        # and writes byte 1 at team-record offset 0xdd.
        self.assert_bytes_at_va(0x0048D99D, bytes.fromhex("66 8b 44 08 62"))
        self.assert_bytes_at_va(0x0048D9C1, bytes.fromhex("66 ff 44 08 62"))
        self.assert_bytes_at_va(0x0048D9CD, bytes.fromhex("83 f8 09"))
        self.assert_bytes_at_va(0x0048DA12, bytes.fromhex("66 c7 44 08 06 82 00"))
        self.assert_bytes_at_va(0x0048DA34, bytes.fromhex("c6 80 60 74 64 00 0c"))
        self.assert_bytes_at_va(0x0048DA7B, bytes.fromhex("c6 04 85 12 ec 69 00 01"))
        # The severe-injury branch writes the two rolled durations at driver
        # record offsets 0x58/0x59, adds 0x14 to participation byte +0x514,
        # writes state 0x82, and uses state 0x8e instead outside race mode.
        self.assert_bytes_at_va(0x0048DCE5, bytes.fromhex("88 81 8a db 6a 00"))
        self.assert_bytes_at_va(0x0048DD1D, bytes.fromhex("88 81 8b db 6a 00"))
        self.assert_bytes_at_va(0x0048DD7E, bytes.fromhex("83 c0 14"))
        self.assert_bytes_at_va(0x0048DDB8, bytes.fromhex("66 c7 44 08 06 82 00"))
        self.assert_bytes_at_va(0x0048DDE7, bytes.fromhex("66 c7 44 08 06 8e 00"))
        # The non-severe continuation consumes one x6 roll. Roll 1, network
        # bit 8 clear and session mode not 4 lead to a -1 word write at
        # replacement-table byte offset (car+0x26)*144 + team*432.
        self.assert_bytes_at_va(0x0048DED4, bytes.fromhex("e8 df bc 0a 00"))
        self.assert_bytes_at_va(0x0048DED9, bytes.fromhex("8d 04 40 03 c0"))
        self.assert_bytes_at_va(0x0048DEE6, bytes.fromhex("83 f8 01"))
        self.assert_bytes_at_va(0x0048DEF7, bytes.fromhex("a8 08"))
        self.assert_bytes_at_va(0x0048DF06, bytes.fromhex("83 f8 04"))
        self.assert_bytes_at_va(0x0048DF30, bytes.fromhex("8d 04 c0 c1 e0 04"))
        self.assert_bytes_at_va(0x0048DF53, bytes.fromhex("8d 0c 49 8d 0c c9 c1 e1 04"))
        self.assert_bytes_at_va(0x0048DF5C, bytes.fromhex("66 c7 84 08 fa 47 6b 00 ff ff"))
        # When the team replacement counter word is exactly three, the scan
        # visits three seats in order. It requires participation byte >8,
        # ignores negative and >=0xff allocation words, and keeps the last
        # matching seat. A successful scan decrements the counter word.
        self.assert_bytes_at_va(0x0048DF90, bytes.fromhex("0f bf 80 b8 15 65 00"))
        self.assert_bytes_at_va(0x0048DF97, bytes.fromhex("83 f8 03"))
        self.assert_bytes_at_va(0x0048DFBF, bytes.fromhex("83 bd 7c f8 ff ff 03"))
        self.assert_bytes_at_va(0x0048E010, bytes.fromhex("83 f8 08"))
        self.assert_bytes_at_va(0x0048E013, bytes.fromhex("0f 8e 93 00 00 00"))
        self.assert_bytes_at_va(0x0048E095, bytes.fromhex("3d ff 00 00 00"))
        self.assert_bytes_at_va(0x0048E0A0, bytes.fromhex("8b 85 7c f8 ff ff"))
        self.assert_bytes_at_va(0x0048E210, bytes.fromhex("66 ff 88 b8 15 65 00"))
        # A successful substitution copies 0x90 bytes from the selected
        # 144-byte replacement entry into the current seat entry, marks the
        # selected entry used at +0x7a, calls the controlled car reset helper
        # and clears fuel byte +0x7e.
        self.assert_bytes_at_va(0x0048E217, bytes.fromhex("68 90 00 00 00"))
        self.assert_bytes_at_va(0x0048E2AB, bytes.fromhex("e8 32 b9 0a 00"))
        self.assert_bytes_at_va(0x0048E2E5, bytes.fromhex("66 c7 84 08 fa 47 6b 00 ff ff"))
        self.assert_bytes_at_va(0x0048E2F6, bytes.fromhex("e8 45 b6 ff ff"))
        self.assert_bytes_at_va(0x0048E316, bytes.fromhex("c6 44 08 7e 00"))
        # FUN_00489940 stores the nested helper result at +0x7f, compares
        # unsigned +0x510 plus signed +0x7e with signed +0x7f, then may copy
        # +0x7f into +0x7e and clear +0x510.
        self.assert_bytes_at_va(0x0048994A, bytes.fromhex("e8 d1 00 00 00"))
        self.assert_bytes_at_va(0x00489967, bytes.fromhex("88 44 11 7f"))
        self.assert_bytes_at_va(0x004899A1, bytes.fromhex("0f be 4c 11 7e"))
        self.assert_bytes_at_va(0x004899BD, bytes.fromhex("0f be 4c 11 7f"))
        self.assert_bytes_at_va(0x004899F8, bytes.fromhex("88 44 11 7e"))
        self.assert_bytes_at_va(0x00489A11, bytes.fromhex("c6 84 08 10 05 00 00 00"))
        # FUN_004568d0 resolves a signed outer selector word, a signed x148
        # adjustment-table index, increments the resulting byte, multiplies
        # by the input and signed-divides by 100.
        self.assert_bytes_at_va(0x004568D9, bytes.fromhex("0f bf 05 24 eb 69 00"))
        self.assert_bytes_at_va(0x004568E0, bytes.fromhex("0f bf 04 45 0e cf 69 00"))
        self.assert_bytes_at_va(0x004568EA, bytes.fromhex("8d 04 c0 8d 04 81"))
        self.assert_bytes_at_va(0x004568F0, bytes.fromhex("8a 04 85 68 66 6b 00"))
        self.assert_bytes_at_va(0x004568FF, bytes.fromhex("ff 45 fc"))
        self.assert_bytes_at_va(0x00456905, bytes.fromhex("0f af 45 08"))
        self.assert_bytes_at_va(0x0045690C, bytes.fromhex("b9 64 00 00 00"))
        # FUN_0051dff0 is a 20-slot four-word queue. Argument zero clears
        # 0x140 bytes; otherwise the slot is count*16, four words are written
        # and the byte count wraps at 20.
        self.assert_bytes_at_va(0x0051DFF6, bytes.fromhex("83 7d 08 00"))
        self.assert_bytes_at_va(0x0051E007, bytes.fromhex("68 40 01 00 00"))
        self.assert_bytes_at_va(0x0051E02B, bytes.fromhex("c1 e1 04"))
        self.assert_bytes_at_va(0x0051E070, bytes.fromhex("fe 05 20 e1 54 00"))
        self.assert_bytes_at_va(0x0051E07D, bytes.fromhex("83 f8 14"))
        self.assert_bytes_at_va(0x0051E086, bytes.fromhex("c6 05 20 e1 54 00 00"))
        # Successful substitution emits the ordering/message helper before a
        # gated event-0x18 queue push, then appends UI queue record type 2.
        self.assert_bytes_at_va(0x0048E37D, bytes.fromhex("6a 00 6a 67"))
        self.assert_bytes_at_va(0x0048E38F, bytes.fromhex("e8 5c 43 08 00"))
        self.assert_bytes_at_va(0x0048E3C4, bytes.fromhex("8a 04 85 3b eb 69 00"))
        self.assert_bytes_at_va(0x0048E3D0, bytes.fromhex("83 f8 01"))
        self.assert_bytes_at_va(0x0048E3E0, bytes.fromhex("83 f8 05"))
        self.assert_bytes_at_va(0x0048E3F1, bytes.fromhex("a8 08"))
        self.assert_bytes_at_va(0x0048E3FB, bytes.fromhex("6a 18"))
        self.assert_bytes_at_va(0x0048E42E, bytes.fromhex("6a 02"))
        self.assert_bytes_at_va(0x0048E430, bytes.fromhex("e8 bb fb 08 00"))
        # FUN_004087b0 resolves driver-name table entries. Negative bytes use
        # abs(value)-1 in the x20 special table, bytes above 0x4e use
        # 0xff-value in that table, and other bytes use x21 normal entries.
        self.assert_bytes_at_va(0x004087BE, bytes.fromhex("c1 e0 03 2b c1"))
        self.assert_bytes_at_va(0x004087C3, bytes.fromhex("8d 04 80 8d 04 80 2b c1"))
        self.assert_bytes_at_va(0x004087E4, bytes.fromhex("f7 d8"))
        self.assert_bytes_at_va(0x004087E9, bytes.fromhex("fe 4d fc"))
        self.assert_bytes_at_va(0x004087F0, bytes.fromhex("c1 e0 02"))
        self.assert_bytes_at_va(0x00408808, bytes.fromhex("83 f8 4e"))
        self.assert_bytes_at_va(0x00408816, bytes.fromhex("0f be 4d fc 2b c1"))
        self.assert_bytes_at_va(0x0040883D, bytes.fromhex("8d 04 80"))

    def test_wave15_frame_scan_bound_bytes(self):
        # The frame-loop scan bound is fixed at 26 grid slots in race mode 5;
        # other session modes use signed car-count word 0x0066d26a.
        self.assert_bytes_at_va(0x0048B39D, bytes.fromhex("83 f8 05"))
        self.assert_bytes_at_va(0x0048B3A6, bytes.fromhex("c7 85 50 ff ff ff 1a 00 00 00"))
        self.assert_bytes_at_va(0x0048B3B5, bytes.fromhex("0f bf 05 6a d2 66 00"))
        self.assert_bytes_at_va(0x0048C012, bytes.fromhex("8b 85 90 f8 ff ff"))
        self.assert_bytes_at_va(0x0048C018, bytes.fromhex("39 85 50 ff ff ff"))
        # In non-race sessions a pre-scan loop writes each loop index to
        # car+0x0c, but the target car comes from the pre-existing local in
        # ebp-0x780 rather than the loop index.
        self.assert_bytes_at_va(0x0048BFA5, bytes.fromhex("83 f8 05"))
        self.assert_bytes_at_va(0x0048BFA8, bytes.fromhex("0f 84 4f 00 00 00"))
        self.assert_bytes_at_va(0x0048BFDB, bytes.fromhex("8b 8d 80 f8 ff ff"))
        self.assert_bytes_at_va(0x0048BFF3, bytes.fromhex("66 89 44 11 0c"))

    def test_wave15_frame_car_selection_bytes(self):
        # The main frame scan iterates slot order through signed words at
        # 0x00651480, rejects signed car indexes outside 0..0x26, skips a
        # visited byte exactly equal to one, marks the byte before the
        # participation/state filters, and only then reaches the per-car body.
        self.assert_bytes_at_va(0x0048C024, bytes.fromhex("8b 85 90 f8 ff ff"))
        self.assert_bytes_at_va(0x0048C02A, bytes.fromhex("0f bf 04 45 80 14 65 00"))
        self.assert_bytes_at_va(0x0048C038, bytes.fromhex("83 bd 80 f8 ff ff 27"))
        self.assert_bytes_at_va(0x0048C045, bytes.fromhex("83 bd 80 f8 ff ff 00"))
        self.assert_bytes_at_va(0x0048C05D, bytes.fromhex("0f be 80 30 74 64 00"))
        self.assert_bytes_at_va(0x0048C064, bytes.fromhex("83 f8 01"))
        self.assert_bytes_at_va(0x0048C07D, bytes.fromhex("c6 80 30 74 64 00 01"))
        self.assert_bytes_at_va(0x0048C09C, bytes.fromhex("8a 84 08 14 05 00 00"))
        self.assert_bytes_at_va(0x0048C0CE, bytes.fromhex("0f bf 44 08 06"))
        self.assert_bytes_at_va(0x0048C0D3, bytes.fromhex("3d 87 00 00 00"))
        self.assert_bytes_at_va(0x0048C100, bytes.fromhex("3d 82 00 00 00"))
        self.assert_bytes_at_va(0x0048C12D, bytes.fromhex("3d 8d 00 00 00"))
        self.assert_bytes_at_va(0x0048C15A, bytes.fromhex("83 f8 13"))
        self.assert_bytes_at_va(0x0048C185, bytes.fromhex("3d 8e 00 00 00"))
        # For selected car zero only, the oracle consumes one random roll,
        # scales it by 20000 through four x5 steps plus shift-by-five, and
        # calls the zero-car helper only when the truncating quotient is zero.
        self.assert_bytes_at_va(0x0048C1A2, bytes.fromhex("e8 11 da 0a 00"))
        self.assert_bytes_at_va(0x0048C1A7, bytes.fromhex("8d 04 80"))
        self.assert_bytes_at_va(0x0048C1B3, bytes.fromhex("c1 e0 05"))
        self.assert_bytes_at_va(0x0048C1B6, bytes.fromhex("b9 ff 7f 00 00"))
        self.assert_bytes_at_va(0x0048C1BC, bytes.fromhex("f7 f9"))
        self.assert_bytes_at_va(0x0048C1C6, bytes.fromhex("e8 05 f9 01 00"))
        self.assert_bytes_at_va(0x0048C1D2, bytes.fromhex("e8 59 77 09 00"))
        # The composed scan uses 26 slots in race mode and the car-count word
        # otherwise, clears 39 visited bytes before slot zero, and loops while
        # the slot is below the selected scan count.
        self.assert_bytes_at_va(0x0048B398, bytes.fromhex("a0 37 dc 66 00"))
        self.assert_bytes_at_va(0x0048B39D, bytes.fromhex("83 f8 05"))
        self.assert_bytes_at_va(0x0048B3A6, bytes.fromhex("c7 85 50 ff ff ff 1a 00 00 00"))
        self.assert_bytes_at_va(0x0048B3B5, bytes.fromhex("0f bf 05 6a d2 66 00"))
        self.assert_bytes_at_va(0x0048BF88, bytes.fromhex("6a 27 6a 00 68 30 74 64 00"))
        self.assert_bytes_at_va(0x0048C012, bytes.fromhex("8b 85 90 f8 ff ff"))
        self.assert_bytes_at_va(0x0048C018, bytes.fromhex("39 85 50 ff ff ff"))
        self.assert_bytes_at_va(0x0048C01E, bytes.fromhex("0f 8e c5 6a 00 00"))

    def test_wave15_active_car_count_bytes(self):
        # The frame loop zeroes active-count word 0x0067d830 and marker byte
        # 0x00638a32, scans cars in index order, skips participation byte >=8
        # and states 0x87/0x82/0x8d/0x13/0x8e, counts marker word +0x6c ==1000,
        # increments the active count, then copies it to 0x0067d82c.
        self.assert_bytes_at_va(0x0048B8F7, bytes.fromhex("66 c7 05 30 d8 67 00 00 00"))
        self.assert_bytes_at_va(0x0048B900, bytes.fromhex("c6 05 32 8a 63 00 00"))
        self.assert_bytes_at_va(0x0048BAC9, bytes.fromhex("8a 84 08 14 05 00 00"))
        self.assert_bytes_at_va(0x0048BAD5, bytes.fromhex("83 f8 08"))
        self.assert_bytes_at_va(0x0048BB00, bytes.fromhex("3d 87 00 00 00"))
        self.assert_bytes_at_va(0x0048BB2D, bytes.fromhex("3d 82 00 00 00"))
        self.assert_bytes_at_va(0x0048BB5A, bytes.fromhex("3d 8d 00 00 00"))
        self.assert_bytes_at_va(0x0048BB87, bytes.fromhex("83 f8 13"))
        self.assert_bytes_at_va(0x0048BBB2, bytes.fromhex("3d 8e 00 00 00"))
        self.assert_bytes_at_va(0x0048BBDA, bytes.fromhex("0f bf 44 08 6c"))
        self.assert_bytes_at_va(0x0048BBDF, bytes.fromhex("3d e8 03 00 00"))
        self.assert_bytes_at_va(0x0048BBEA, bytes.fromhex("fe 05 32 8a 63 00"))
        self.assert_bytes_at_va(0x0048BBF0, bytes.fromhex("66 ff 05 30 d8 67 00"))
        self.assert_bytes_at_va(0x0048BBFC, bytes.fromhex("66 a1 30 d8 67 00"))
        self.assert_bytes_at_va(0x0048BC02, bytes.fromhex("66 a3 2c d8 67 00"))
        # Immediately before that scan, the frame-order word array is initialized
        # when network bit 3 is set or the session is not race mode; it is skipped
        # only for the non-network race-mode case.
        self.assert_bytes_at_va(0x0048BA28, bytes.fromhex("66 a1 08 e5 66 00"))
        self.assert_bytes_at_va(0x0048BA2E, bytes.fromhex("a8 08"))
        self.assert_bytes_at_va(0x0048BA38, bytes.fromhex("a0 37 dc 66 00"))
        self.assert_bytes_at_va(0x0048BA3D, bytes.fromhex("83 f8 05"))
        self.assert_bytes_at_va(0x0048BA6E, bytes.fromhex("66 0f be 85 80 f8 ff ff"))
        self.assert_bytes_at_va(0x0048BA7C, bytes.fromhex("66 89 04 4d 00 d2 66 00"))

    def test_wave15_best_lap_sample_bytes(self):
        # FUN_004c3230 is a signed lexicographic four-field greater-than
        # comparison. FUN_004a18f0 compares current time +0x4e4..+0x4e8
        # against stored time +0x4f4..+0x4f8, clamps the result in early pit
        # phases, copies two 0x118-byte sample blocks, clears the live blocks,
        # and keeps network/focus helper calls as outer boundaries.
        self.assert_bytes_at_va(0x004C3236, bytes.fromhex("8b 45 08"))
        self.assert_bytes_at_va(0x004C3239, bytes.fromhex("39 45 18"))
        self.assert_bytes_at_va(0x004C3264, bytes.fromhex("8b 45 0c"))
        self.assert_bytes_at_va(0x004C3267, bytes.fromhex("39 45 1c"))
        self.assert_bytes_at_va(0x004C3292, bytes.fromhex("8b 45 10"))
        self.assert_bytes_at_va(0x004C3295, bytes.fromhex("39 45 20"))
        self.assert_bytes_at_va(0x004C32C0, bytes.fromhex("8b 45 24"))
        self.assert_bytes_at_va(0x004C32C3, bytes.fromhex("39 45 14"))
        self.assert_bytes_at_va(0x004A19B1, bytes.fromhex("e8 7a 18 02 00"))
        self.assert_bytes_at_va(0x004A19BE, bytes.fromhex("a0 37 dc 66 00"))
        self.assert_bytes_at_va(0x004A19F4, bytes.fromhex("0f bf 44 08 1a"))
        self.assert_bytes_at_va(0x004A1A02, bytes.fromhex("c7 45 f8 00 00 00 00"))
        self.assert_bytes_at_va(0x004A1A13, bytes.fromhex("68 18 01 00 00"))
        self.assert_bytes_at_va(0x004A1A2D, bytes.fromhex("05 82 00 00 00"))
        self.assert_bytes_at_va(0x004A1A48, bytes.fromhex("05 9a 01 00 00"))
        self.assert_bytes_at_va(0x004A1A4E, bytes.fromhex("e8 8f 81 09 00"))
        self.assert_bytes_at_va(0x004A1A70, bytes.fromhex("05 b2 02 00 00"))
        self.assert_bytes_at_va(0x004A1A8B, bytes.fromhex("05 ca 03 00 00"))
        self.assert_bytes_at_va(0x004A1AA1, bytes.fromhex("a8 08"))
        self.assert_bytes_at_va(0x004A1AD4, bytes.fromhex("e8 b7 e9 07 00"))
        self.assert_bytes_at_va(0x004A1AF1, bytes.fromhex("66 c7 84 08 80 00 00 00 00 00"))
        self.assert_bytes_at_va(0x004A1AFB, bytes.fromhex("68 18 01 00 00"))
        self.assert_bytes_at_va(0x004A1B25, bytes.fromhex("6a 04"))
        self.assert_bytes_at_va(0x004A1B6D, bytes.fromhex("e8 de fc ff ff"))

    def test_wave15_post_wear_score_bytes(self):
        # FUN_004952d0 uses the active tyre record, exits for driver word +0x22
        # equal to -1, scores weather/tyre-table pressure, fuel/position margin,
        # early-race pressure and dry-weather tyre-condition bands before writing
        # signed word car+0x532.
        self.assert_bytes_at_va(0x004952F1, bytes.fromhex("8a 84 08 11 05 00 00"))
        self.assert_bytes_at_va(0x00495317, bytes.fromhex("8a 84 08 19 05 00 00"))
        self.assert_bytes_at_va(0x00495422, bytes.fromhex("0f bf 44 08 22"))
        self.assert_bytes_at_va(0x00495427, bytes.fromhex("83 f8 ff"))
        self.assert_bytes_at_va(0x0049545E, bytes.fromhex("0f be 80 2e db 6a 00"))
        self.assert_bytes_at_va(0x004954A3, bytes.fromhex("8a 84 08 17 05 00 00"))
        self.assert_bytes_at_va(0x004954B2, bytes.fromhex("0f be 05 ca 5f 64 00"))
        self.assert_bytes_at_va(0x0049553C, bytes.fromhex("8d 0c 8d e8 ff ff ff"))
        self.assert_bytes_at_va(0x00495549, bytes.fromhex("8b 84 05 74 ff ff ff"))
        self.assert_bytes_at_va(0x004955A9, bytes.fromhex("0f bf 84 08 76 05 00 00"))
        self.assert_bytes_at_va(0x004955B1, bytes.fromhex("0f bf 0d fa ce 69 00"))
        self.assert_bytes_at_va(0x004955D2, bytes.fromhex("0f be 44 08 7e"))
        self.assert_bytes_at_va(0x004955F6, bytes.fromhex("83 f8 07"))
        self.assert_bytes_at_va(0x0049563E, bytes.fromhex("0f bf 44 08 1a"))
        self.assert_bytes_at_va(0x004956A1, bytes.fromhex("bb 64 00 00 00"))
        self.assert_bytes_at_va(0x004956AA, bytes.fromhex("f7 fb"))
        self.assert_bytes_at_va(0x004956CF, bytes.fromhex("83 f8 0b"))
        self.assert_bytes_at_va(0x004956EB, bytes.fromhex("83 f8 1b"))
        self.assert_bytes_at_va(0x00495707, bytes.fromhex("83 f8 25"))
        self.assert_bytes_at_va(0x00495723, bytes.fromhex("83 f8 38"))
        self.assert_bytes_at_va(0x0049573F, bytes.fromhex("83 f8 62"))
        self.assert_bytes_at_va(0x0049576C, bytes.fromhex("66 89 84 11 32 05 00 00"))

    def test_wave15_lap_completion_outer_call_order_bytes(self):
        # FUN_004972e0 calls per-lap wear first, then the two following
        # per-car helpers before the session-kind/player-team branches.
        self.assert_bytes_at_va(0x00497491, bytes.fromhex("e8 0a 47 00 00"))
        self.assert_bytes_at_va(0x0049749D, bytes.fromhex("e8 2e de ff ff"))
        self.assert_bytes_at_va(0x004974AB, bytes.fromhex("e8 40 a4 00 00"))

    def test_wave15_state80_tick_bytes(self):
        # State 0x80 increments/wraps +0x0a, temporarily replaces it with
        # collision heading +0x62 for one FUN_004a1b80(car,1) movement step,
        # restores the saved heading, increments +0x6a and writes packed x/y
        # back. The terminal branch uses the asymmetric probe tests and exits
        # at tick count 0x14.
        self.assert_bytes_at_va(0x0048D700, bytes.fromhex("66 ff 44 08 0a"))
        self.assert_bytes_at_va(0x0048D722, bytes.fromhex(
            "83 f8 10 0f 8c 1f 00 00 00"))
        self.assert_bytes_at_va(0x0048D785, bytes.fromhex("66 8b 44 08 62"))
        self.assert_bytes_at_va(0x0048D7A2, bytes.fromhex("66 89 44 11 0a"))
        self.assert_bytes_at_va(0x0048D7A7, bytes.fromhex(
            "6a 01 8b 85 80 f8 ff ff 50 e8 cb 43 01 00"))
        self.assert_bytes_at_va(0x0048D7DC, bytes.fromhex("66 89 44 11 0a"))
        self.assert_bytes_at_va(0x0048D7F9, bytes.fromhex("fe 44 08 6a"))
        self.assert_bytes_at_va(0x0048D895, bytes.fromhex(
            "83 f8 60 0f 8c 5f 00 00 00"))
        self.assert_bytes_at_va(0x0048D8CA, bytes.fromhex(
            "83 f8 75 0f 8f 2a 00 00 00"))
        self.assert_bytes_at_va(0x0048D8F4, bytes.fromhex(
            "83 f8 14 0f 8c 5b 00 00 00"))
        self.assert_bytes_at_va(0x0048D915, bytes.fromhex("66 c7 44 08 06 8c 00"))
        self.assert_bytes_at_va(0x0048D934, bytes.fromhex("66 c7 44 08 62 00 00"))
        self.assert_bytes_at_va(0x0048D953, bytes.fromhex("c6 44 08 6a 00"))

    def test_wave15_pit_swerve_bytes(self):
        # The locked pit decision exits only for states other than 0x8c/0x80,
        # clears +0x6a, writes state 0x80 and copies heading +0x0a into +0x62
        # before the 0x67 ordering/message call. A zero incident byte becomes
        # 0x0c immediately after that call.
        self.assert_bytes_at_va(0x0048D120, bytes.fromhex(
            "3d 8c 00 00 00 0f 84 21 02 00 00"))
        self.assert_bytes_at_va(0x0048D148, bytes.fromhex(
            "3d 80 00 00 00 0f 84 f9 01 00 00"))
        self.assert_bytes_at_va(0x0048D16B, bytes.fromhex("c6 44 08 6a 00"))
        self.assert_bytes_at_va(0x0048D188, bytes.fromhex("66 c7 44 08 06 80 00"))
        self.assert_bytes_at_va(0x0048D1A7, bytes.fromhex("66 8b 44 08 0a"))
        self.assert_bytes_at_va(0x0048D1C4, bytes.fromhex("66 89 44 11 62"))
        self.assert_bytes_at_va(0x0048D1FE, bytes.fromhex("c6 80 60 74 64 00 0c"))

    def test_wave15_spin_recovery_bytes(self):
        # State 0x83 increments heading +0x0a, wraps it at 0x10, copies the
        # resulting word back, increments recovery byte +0x6a and exits to
        # normal state 8 once that byte is above eleven. The exit clears
        # collision heading +0x62 and the recovery byte.
        self.assert_bytes_at_va(0x0048D3F0, bytes.fromhex("66 ff 44 08 0a"))
        self.assert_bytes_at_va(0x0048D412, bytes.fromhex(
            "83 f8 10 0f 8c 1f 00 00 00"))
        self.assert_bytes_at_va(0x0048D433, bytes.fromhex("66 c7 44 08 0a 00 00"))
        self.assert_bytes_at_va(0x0048D47B, bytes.fromhex("66 89 44 11 0a"))
        self.assert_bytes_at_va(0x0048D498, bytes.fromhex("fe 44 08 6a"))
        self.assert_bytes_at_va(0x0048D4BD, bytes.fromhex(
            "83 f8 0b 0f 8e f5 01 00 00"))
        self.assert_bytes_at_va(0x0048D4DE, bytes.fromhex("66 c7 44 08 06 08 00"))
        self.assert_bytes_at_va(0x0048D4FD, bytes.fromhex("66 c7 44 08 62 00 00"))
        self.assert_bytes_at_va(0x0048D51C, bytes.fromhex("c6 44 08 6a 00"))
        # The normal-state exit reloads heading/x/y from the indexed geometry
        # row, probes for an immediate collision and can replace state 8 with
        # terminal state 0x8c.
        self.assert_bytes_at_va(0x0048D54B, bytes.fromhex("66 8b 80 a6 11 68 00"))
        self.assert_bytes_at_va(0x0048D599, bytes.fromhex("66 8b 80 a2 11 68 00"))
        self.assert_bytes_at_va(0x0048D5E6, bytes.fromhex("66 8b 80 a4 11 68 00"))
        self.assert_bytes_at_va(0x0048D64C, bytes.fromhex("e8 df e0 00 00"))
        self.assert_bytes_at_va(0x0048D678, bytes.fromhex("66 c7 44 08 06 8c 00"))

    def test_wave14_post_lap_tail_bytes(self):
        # Late-race pit desire is raised only after (race_laps/2)+0xf laps,
        # when the team flag bit 0x10 is clear and the driver-derived ceiling
        # exceeds the current desire byte.
        self.assert_bytes_at_va(0x0049A414, bytes.fromhex(
            "c1 f9 01 83 c1 0f 3b c1"))
        self.assert_bytes_at_va(0x0049A458, bytes.fromhex(
            "a8 10 0f 85 b4 00 00 00"))
        self.assert_bytes_at_va(0x0049A50D, bytes.fromhex("88 84 11 0d 05 00 00"))
        # The first pit roll is unconditional and scaled x100. If it falls
        # below desire and desire is below 100, a second x6 roll is compared
        # with driver byte +0x2d; success writes desire 100 and schedules a
        # random even-parity-range position plus two at +0x50e.
        self.assert_bytes_at_va(0x0049A532, bytes.fromhex(
            "e8 81 f6 09 00 c1 e0 02 8d 04 80 8d 04 80"))
        self.assert_bytes_at_va(0x0049A548, bytes.fromhex(
            "3b d8 0f 8e cb 00 00 00"))
        self.assert_bytes_at_va(0x0049A5BC, bytes.fromhex(
            "3b d8 0f 8f 57 00 00 00"))
        self.assert_bytes_at_va(0x0049A5D9, bytes.fromhex("c6 84 08 0d 05 00 00 64"))
        self.assert_bytes_at_va(0x0049A5FB, bytes.fromhex("83 c0 02"))
        self.assert_bytes_at_va(0x0049A613, bytes.fromhex("66 89 84 11 0e 05 00 00"))
        # Safety-car rolls are gated by race mode, lap byte above three,
        # desire below 100, order above seven, global above 0xe and team byte
        # above five; the first roll is scaled x61, the second x5 plus five.
        self.assert_bytes_at_va(0x0049A649, bytes.fromhex(
            "83 f8 03 0f 8e da 00 00 00"))
        self.assert_bytes_at_va(0x0049A6F3, bytes.fromhex(
            "8d 0c 80 8d 0c 49 8d 04 88"))
        self.assert_bytes_at_va(0x0049A711, bytes.fromhex(
            "8d 04 80 b9 ff 7f 00 00 99 f7 f9 83 c0 05"))
        # Pit-state cars with an empty active tyre or fuel byte clear desire;
        # the network end hook runs only when bit 8 is set and lap phase is
        # positive.
        self.assert_bytes_at_va(0x0049A88F, bytes.fromhex("c6 84 08 0d 05 00 00 00"))
        self.assert_bytes_at_va(0x0049A89F, bytes.fromhex("a8 08"))

    def test_wave14_surface_tile_tail_bytes(self):
        # Centreline tile lookup uses y*640+x through the raw position pixel
        # arrays, then the driving-surface counter increments for 0x61..0x75.
        self.assert_bytes_at_va(0x00490C61, bytes.fromhex(
            "0f bf 04 45 02 8a 67 00 8d 04 80 c1 e0 07"))
        self.assert_bytes_at_va(0x00490C8C, bytes.fromhex(
            "0f bf 0c 4d 00 8a 67 00 03 c1 8b 0d 20 d8 67 00 8a 04 08"))
        self.assert_bytes_at_va(0x00490CDC, bytes.fromhex(
            "66 ff 84 08 a6 05 00 00"))
        # Heading reload and speed-zone writes/branching.
        self.assert_bytes_at_va(0x00490D2D, bytes.fromhex("66 89 44 11 0a"))
        self.assert_bytes_at_va(0x00490D32, bytes.fromhex(
            "83 bd 84 f8 ff ff 69 0f 8c 40 01 00 00"
            "83 bd 84 f8 ff ff 6d 0f 8f 33 01 00 00"))
        self.assert_bytes_at_va(0x00490D75, bytes.fromhex("83 e8 69"))
        self.assert_bytes_at_va(0x00490D90, bytes.fromhex("66 89 44 11 28"))
        self.assert_bytes_at_va(0x00490DD6, bytes.fromhex(
            "66 c7 44 08 7a 01 00"))
        self.assert_bytes_at_va(0x00490DFA, bytes.fromhex(
            "66 c7 44 08 7a 00 00"))
        self.assert_bytes_at_va(0x00490E7B, bytes.fromhex("88 44 11 2a"))
        # Tile 0x70 zeroes both pit counters before the scheduled-stop scan;
        # matching entry writes state 0x84, accumulator zero, marker 0x73 and
        # centreline x/y minus four.
        self.assert_bytes_at_va(0x00490FB5, bytes.fromhex(
            "66 c7 84 08 78 05 00 00 00 00"))
        self.assert_bytes_at_va(0x00490FD7, bytes.fromhex(
            "66 c7 84 08 7a 05 00 00 00 00"))
        self.assert_bytes_at_va(0x004910D9, bytes.fromhex(
            "66 c7 44 08 06 84 00"))
        self.assert_bytes_at_va(0x0049114A, bytes.fromhex(
            "66 c7 44 08 0e 00 00"))
        self.assert_bytes_at_va(0x00491169, bytes.fromhex(
            "66 c7 44 08 6c 73 00"))
        self.assert_bytes_at_va(0x00491195, bytes.fromhex("83 e8 04"))
        # The damage/repair branch is independent of the scheduled-stop loop,
        # so a scheduled damage stop performs the entry writes twice.
        self.assert_bytes_at_va(0x00491366, bytes.fromhex(
            "0f bf 44 08 78 83 f8 01 0f 8c 34 01 00 00"))
        self.assert_bytes_at_va(0x0049138C, bytes.fromhex(
            "66 c7 44 08 06 84 00"))
        # Lane markers 0x71/0x72 write directly, while tile 0x73 is gated by
        # mode/lap phase and converts state 0x0f to state 8.
        self.assert_bytes_at_va(0x00490EAE, bytes.fromhex("66 89 44 11 6c"))
        self.assert_bytes_at_va(0x00490F4E, bytes.fromhex("66 89 44 11 6c"))
        self.assert_bytes_at_va(0x00490F91, bytes.fromhex(
            "66 c7 44 08 06 08 00"))

    def test_wave12_proximity_primitive_bytes(self):
        # FUN_00403710 whole function: signed absolute x/y deltas, maximum
        # written to DAT_006be6e4, then an inclusive signed Chebyshev radius
        # test. No square root or Euclidean distance is involved.
        self.assert_bytes_at_va(0x00403710, bytes.fromhex(
            "55 8b ec 53 56 57 8b 45 08 39 45 10 0f 8d 0f 00 00 00"
            "33 c0 2b 45 10 f7 d8 29 45 08 e9 09 00 00 00 8b 45 10"
            "2b 45 08 89 45 08 8b 45 14 39 45 0c 0f 8e 0f 00 00 00"
            "33 c0 2b 45 14 f7 d8 29 45 0c e9 09 00 00 00 8b 45 14"
            "2b 45 0c 89 45 0c 8b 45 08 a3 e4 e6 6b 00 8b 45 08"
            "39 45 0c 0f 8e 08 00 00 00 8b 45 0c a3 e4 e6 6b 00"
            "8b 45 18 39 45 08 0f 8e 07 00 00 00 33 c0 e9 1d 00 00 00"
            "8b 45 18 39 45 0c 0f 8e 07 00 00 00 33 c0 e9 0a 00 00 00"
            "b8 01 00 00 00 e9 00 00 00 00 5f 5e 5b c9 c3"))

    def test_wave12_lateral_mover_bytes(self):
        # FUN_004a1b80 heading dispatch: unsigned heading > 15 bypasses the
        # table; headings map in pairs through the byte table, then indirect
        # jump table. The table bytes are embedded in .text after the jump.
        self.assert_bytes_at_va(0x004A1C3D, bytes.fromhex(
            "83 7d f0 0f 0f 87 49 00 00 00 8b 45 f0 8a 80 80 1c 4a 00"
            "25 ff 00 00 00 ff 24 85 5c 1c 4a 00"))
        self.assert_bytes_at_va(0x004A1C5C, bytes.fromhex(
            "ee 1b 4a 00 e4 1b 4a 00 03 1c 4a 00 fd 1b 4a 00"
            "18 1c 4a 00 12 1c 4a 00 2d 1c 4a 00 23 1c 4a 00 90 1c 4a 00"))
        self.assert_bytes_at_va(0x004A1C80, bytes.fromhex(
            "00 00 01 01 02 02 03 03 04 04 05 05 06 06 07 07"))
        # Direction case bodies. Despite the verbose zero/sub/neg sequence,
        # each is simply +/- delta on x/y: class 0 x-=d, 1 x/y-=d,
        # 2 y-=d, 3 x+=d/y-=d, 4 x+=d, 5 x/y+=d, 6 y+=d, 7 x-=d/y+=d.
        self.assert_bytes_at_va(0x004A1BE4, bytes.fromhex(
            "33 c0 2b 45 0c f7 d8 29 45 f8 33 c0 2b 45 0c f7 d8"
            "29 45 fc e9 93 00 00 00 8b 45 0c 01 45 fc 33 c0"
            "2b 45 0c f7 d8 29 45 f8 e9 7e 00 00 00 8b 45 0c"
            "01 45 f8 8b 45 0c 01 45 fc e9 6d 00 00 00 33 c0"
            "2b 45 0c f7 d8 29 45 fc 8b 45 0c 01 45 f8 e9 58 00 00 00"))
        # Lower clamps first, then upper clamps; note the strict upper tests:
        # x >= 0x27d becomes 0x27c and y >= 0x1b8 becomes 0x1b7. Result packs
        # x into the low word and y into the high word of EAX.
        self.assert_bytes_at_va(0x004A1C90, bytes.fromhex(
            "83 7d fc 03 0f 8d 07 00 00 00 c7 45 fc 03 00 00 00"
            "83 7d f8 03 0f 8d 07 00 00 00 c7 45 f8 03 00 00 00"
            "81 7d fc 7d 02 00 00 0f 8c 07 00 00 00 c7 45 fc 7c 02 00 00"
            "81 7d f8 b8 01 00 00 0f 8c 07 00 00 00 c7 45 f8 b7 01 00 00"
            "8b 45 fc 66 89 45 f4 8b 45 f8 66 89 45 f6 8b 45 f4"))

    def test_wave12_inverse_pixel_mapping_bytes(self):
        # FUN_00524aa0 exact-match scan over rows, stride 14 bytes, signed
        # count read from the word immediately before the row array.
        self.assert_bytes_at_va(0x00524AA9, bytes.fromhex(
            "0f bf 05 a0 11 68 00 89 45 fc b8 a0 11 68 00 83 c0 02"
            "89 45 f8 c7 45 f0 00 00 00 00 e9 03 00 00 00 ff 45 f0"
            "8b 45 f0 39 45 fc 0f 8e 30 00 00 00 8b 45 f8 0f bf 00"
            "3b 45 08 0f 85 18 00 00 00 8b 45 f8 0f bf 40 02 3b 45 0c"
            "0f 85 08 00 00 00 8b 45 f0 e9 e7 01 00 00"))
        # Three fallback scans have independent row loops and nested dx/dy
        # loops: [-1,1], [-4,5], then [-14,15]. dx is the outer loop.
        self.assert_bytes_at_va(0x00524B2F, bytes.fromhex(
            "c7 45 ec ff ff ff ff e9 03 00 00 00 ff 45 ec 83 7d ec 02"
            "0f 8d 54 00 00 00 c7 45 f4 ff ff ff ff e9 03 00 00 00"
            "ff 45 f4 83 7d f4 02 0f 8d 36 00 00 00"))
        self.assert_bytes_at_va(0x00524BCB, bytes.fromhex(
            "c7 45 ec fc ff ff ff e9 03 00 00 00 ff 45 ec 83 7d ec 06"
            "0f 8d 54 00 00 00 c7 45 f4 fc ff ff ff e9 03 00 00 00"
            "ff 45 f4 83 7d f4 06 0f 8d 36 00 00 00"))
        self.assert_bytes_at_va(0x00524C67, bytes.fromhex(
            "c7 45 ec f2 ff ff ff e9 03 00 00 00 ff 45 ec 83 7d ec 10"
            "0f 8d 54 00 00 00 c7 45 f4 f2 ff ff ff e9 03 00 00 00"
            "ff 45 f4 83 7d f4 10 0f 8d 36 00 00 00"))
        self.assert_bytes_at_va(0x00524CDD, bytes.fromhex(
            "b8 ff ff ff ff e9 00 00 00 00"))

    def test_wave12_movement_collision_test_bytes(self):
        # FUN_0049aa90 passes radius 9 (not 5) to FUN_00403710 for the
        # movement-step collision scan.
        self.assert_bytes_at_va(0x0049AC48, bytes.fromhex(
            "6a 09 8b 45 10 50 8b 45 0c 50"))
        # Track-gap relevance: absolute gap <= 0x1f4 is always relevant;
        # otherwise the scan continues only when either car position is <= 0x32
        # (the start/finish wrap allowance).
        self.assert_bytes_at_va(0x0049AD4B, bytes.fromhex(
            "81 7d 88 f4 01 00 00 0f 8e 4b 00 00 00"
            "8b 45 08 8b c8 c1 e0 09 03 c1 03 c1 8d 04 40"
            "8b 0d a8 8b 63 00 0f bf 44 08 04 83 f8 32 0f 8e 28 00 00 00"))
        # Yield/avoidance roll: driver record stride arithmetic x0xae, signed
        # byte lane +0x34, then rand*57/0x7fff. The x57 chain is r*7 then
        # r + (r*7)*8.
        self.assert_bytes_at_va(0x0049AE7E, bytes.fromhex(
            "0f bf 44 08 22 8b c8 c1 e0 03 2b c1 8d 04 80 8d 04 80"
            "2b c1 0f be 98 34 db 6a 00 e8 1a ed 09 00"
            "8d 0c c5 00 00 00 00 2b c8 8d 04 c8 b9 ff 7f 00 00 99 f7 f9 3b d8"))
        # Special repositioning: other car+4 becomes self car+4 + 0x12; when
        # the result reaches twice DAT_00678a00 it subtracts that doubled
        # scalar and adds 2.
        self.assert_bytes_at_va(0x0049AF5A, bytes.fromhex(
            "0f bf 44 08 04 83 c0 12"))
        self.assert_bytes_at_va(0x0049AFC2, bytes.fromhex(
            "8b 45 84 8b c8 c1 e0 09 03 c1 03 c1 8d 04 40"
            "8b 0d a8 8b 63 00 0f bf 44 08 04 0f bf 0d 00 8a 67 00"
            "03 c9 3b c1 0f 8c 42 00 00 00"))
        self.assert_bytes_at_va(0x0049B007, bytes.fromhex(
            "0f bf 0d 00 8a 67 00 03 c9 2b c1 83 c0 02"))
        # Lateral evasion probes use deltas +7 then -7 and the two tile-map
        # offsets (y*5 + 0xf)*0x80 + x + 3 and (y*5 - 0xf)*0x80 + x - 3.
        self.assert_bytes_at_va(0x0049B13A, bytes.fromhex("6a 07"))
        self.assert_bytes_at_va(0x0049B14F, bytes.fromhex(
            "0f bf 45 92 8d 44 80 0f c1 e0 07 0f bf 4d 90 83 c1 03 03 c1"))
        self.assert_bytes_at_va(0x0049B18C, bytes.fromhex(
            "0f bf 45 92 8d 44 80 f1 c1 e0 07 0f bf 4d 90 83 e9 03 03 c1"))
        self.assert_bytes_at_va(0x0049B1D5, bytes.fromhex("6a f9"))
        # The scan itself is bounded by the signed active-car count at
        # 0x0066d26a and increments one candidate slot at a time.
        self.assert_bytes_at_va(0x0049AAAB, bytes.fromhex(
            "0f bf 05 6a d2 66 00 3b 45 84 0f 8e 5f 0c 00 00"))
        # Contact commentary consumes rand before the lap/zero-flag gates and
        # scales it by 51: r + (r*25)*2.
        self.assert_bytes_at_va(0x0049B625, bytes.fromhex(
            "8d 0c 80 8d 0c 89 8d 04 48 b9 ff 7f 00 00 99 f7 f9"))
        # The incident path consumes an independent rand*100/0x7fff roll
        # before conditionally writing damage word car+0x78 = 3.
        self.assert_bytes_at_va(0x0049B301, bytes.fromhex(
            "c1 e0 02 8d 04 80 8d 04 80 b9 ff 7f 00 00 99 f7 f9"))
        self.assert_bytes_at_va(0x0049B32F, bytes.fromhex(
            "66 c7 44 08 78 03 00"))
        # Successful evasion writes lateral marker 0x73 and decrements byte
        # car+0x534 only when it is nonzero.
        self.assert_bytes_at_va(0x0049B49E, bytes.fromhex(
            "66 c7 44 08 6c 73 00"))
        self.assert_bytes_at_va(0x0049B4E3, bytes.fromhex(
            "fe 8c 08 34 05 00 00"))
        # Post-evasion commentary consumes rand and scales it by 31 using
        # (r << 5) - r.
        self.assert_bytes_at_va(0x0049B52C, bytes.fromhex(
            "8b c8 c1 e1 05 2b c8 bb ff 7f 00 00 8b c1 99 f7 fb"))
        # Normal-driving integration: the radius-9 scan is called only while
        # car+0x68 is below 5; a hit restores the pre-step car+4 and then
        # increments that counter. No hit falls through to a counter reset.
        self.assert_bytes_at_va(0x0048F4BD, bytes.fromhex(
            "0f bf 44 08 68 83 f8 05 0f 8d 99 0f 00 00"))
        self.assert_bytes_at_va(0x0048F4E0, bytes.fromhex(
            "e8 ab b5 00 00 83 c4 0c 83 f8 01"))
        self.assert_bytes_at_va(0x0048F50C, bytes.fromhex("66 89 44 11 04"))
        self.assert_bytes_at_va(0x0048F529, bytes.fromhex("66 ff 44 08 68"))
        self.assert_bytes_at_va(0x0049047C, bytes.fromhex(
            "66 c7 44 08 68 00 00"))
        # Lap completion happens only after x/y writes and both tile probes.
        # The lap branch first zeroes the movement accumulator; mode 4 uses
        # the pit-phase cascade, while other modes call FUN_004972e0.
        self.assert_bytes_at_va(0x0049082A, bytes.fromhex(
            "8b 85 5c ff ff ff 03 85 88 f8 ff ff 8b 8d b0 f8 ff ff 66 89 01"))
        self.assert_bytes_at_va(0x00490A4D, bytes.fromhex(
            "66 c7 44 08 0e 00 00"))
        self.assert_bytes_at_va(0x00490B75, bytes.fromhex("e8 66 67 00 00"))

    def test_wave13_post_collision_ordering_bytes(self):
        # When the blocked counter reaches five it is reset before choosing
        # between the manoeuvre path and the ordering/position swap.
        self.assert_bytes_at_va(0x0048F56C, bytes.fromhex(
            "66 c7 44 08 68 00 00"))
        self.assert_bytes_at_va(0x0048F5A9, bytes.fromhex(
            "0f bf 4c 11 0c 3b c1 0f 8c bc 02 00 00"))
        # The swap includes byte car+0x18 and x/y words, then zeroes the other
        # car's blocked counter.
        self.assert_bytes_at_va(0x0048F727, bytes.fromhex("88 44 11 18"))
        self.assert_bytes_at_va(0x0048F7A5, bytes.fromhex("66 89 04 11"))
        self.assert_bytes_at_va(0x0048F866, bytes.fromhex(
            "66 c7 44 08 68 00 00"))
        # The byte-6 contact prefix consumes rand scaled by 0x83 through
        # r + ((r << 6) + r) * 2.
        self.assert_bytes_at_va(0x0048F8E4, bytes.fromhex(
            "8b c8 c1 e1 06 03 c8 8d 04 48 b9 ff 7f 00 00 99 f7 f9"))
        # Manoeuvres are closed by marker 0x73, an in-progress overtake byte or
        # session mode 4; otherwise the other-car pace is compared before the
        # marker 0x71/0x72 switch.
        self.assert_bytes_at_va(0x0048F95E, bytes.fromhex(
            "0f bf 44 08 6c 83 f8 73 0f 84 24 00 00 00"))
        self.assert_bytes_at_va(0x0048FA09, bytes.fromhex(
            "e8 82 4e 00 00 83 c4 08 3b 85 48 ff ff ff 0f 8d 84 09 00 00"))
        self.assert_bytes_at_va(0x0049037D, bytes.fromhex(
            "83 bd e8 f7 ff ff 71 0f 84 9f f7 ff ff"
            "83 bd e8 f7 ff ff 72 0f 84 ba fb ff ff"))
        # Every non-swap outcome restores the pre-step position after the
        # resolution tail.
        self.assert_bytes_at_va(0x00490455, bytes.fromhex("66 89 44 11 04"))

    def test_wave12_lap_clock_branch_bytes(self):
        # The actual path selector is the stripped lap fraction at car+0x4e8:
        # below 10 it remains a tenth and joins the jitter roll; at 10 it is
        # reset and the whole-second lap clock cascade runs. This is not a
        # session-mode or alternate-clock mode switch.
        self.assert_bytes_at_va(0x0048C2A0, bytes.fromhex(
            "0f bf 84 08 e8 04 00 00 83 f8 0a 0f 8c ee 05 00 00"
            "8b 85 80 f8 ff ff 8b c8 c1 e0 09 03 c1 03 c1 8d 04 40"
            "8b 0d a8 8b 63 00 66 c7 84 08 e8 04 00 00"))
        # State 0x8f has an additional retirement branch on a fraction roll.
        # Since the fraction has just been reset to zero, the CMP fraction,2
        # is dead arithmetic; the operative test is seconds == 0.
        self.assert_bytes_at_va(0x0048C2EB, bytes.fromhex(
            "0f bf 44 08 06 3d 8f 00 00 00 0f 85 45 01 00 00"))
        self.assert_bytes_at_va(0x0048C313, bytes.fromhex(
            "0f bf 84 08 e8 04 00 00 83 f8 02 0f 8d 28 00 00 00"))
        self.assert_bytes_at_va(0x0048C33C, bytes.fromhex(
            "0f bf 84 08 e6 04 00 00 85 c0 0f 84 f4 00 00 00"))
        # VA 0x0048c483 is only the no-minute-rollover join after incrementing
        # seconds; VA 0x0048c7a0 is only the no-slow-lap-retirement join.
        self.assert_bytes_at_va(0x0048C478, bytes.fromhex(
            "0f bf 84 08 e6 04 00 00 83 f8 3c 0f 8c 11 04 00 00"))
        self.assert_bytes_at_va(0x0048C4E3, bytes.fromhex(
            "0f bf 84 08 e4 04 00 00 83 f8 3c 0f 8c 42 00 00 00"))
        # The intervening disqualification path requires minute > 0, lap byte
        # zero and session mode byte 5 in that order.
        self.assert_bytes_at_va(0x0048C54E, bytes.fromhex(
            "0f bf 84 08 e4 04 00 00 85 c0 0f 8e 1f 02 00 00"
            "8b 85 80 f8 ff ff 8b c8 c1 e0 09 03 c1 03 c1 8d 04 40"
            "8b 0d a8 8b 63 00 8a 44 08 21 25 ff 00 00 00 85 c0"
            "0f 85 f6 01 00 00 33 c0 a0 37 dc 66 00 83 f8 05"))
        self.assert_bytes_at_va(0x0048C795, bytes.fromhex(
            "0f bf 84 08 e4 04 00 00 83 f8 04 0f 8e f4 00 00 00"))
        # All three lap-clock retirement branches write state 0x82, add 0x14
        # to participation/severity byte car+0x514 with byte-width arithmetic,
        # write their incident code to 0x00647460+car, emit the message call,
        # and jump back to the next-car continuation rather than entering the
        # state dispatcher. These pins cover the state-0x8f, first-lap and
        # slow-lap forms.
        self.assert_bytes_at_va(0x0048C364, bytes.fromhex("66 c7 44 08 06 82 00"))
        self.assert_bytes_at_va(0x0048C38F, bytes.fromhex("83 c0 14"))
        self.assert_bytes_at_va(0x0048C3B7, bytes.fromhex("c6 80 60 74 64 00 0e"))
        self.assert_bytes_at_va(0x0048C43B, bytes.fromhex("e9 cc fb ff ff"))
        self.assert_bytes_at_va(0x0048C6A1, bytes.fromhex("66 c7 44 08 06 82 00"))
        self.assert_bytes_at_va(0x0048C6CC, bytes.fromhex("83 c0 14"))
        self.assert_bytes_at_va(0x0048C6F4, bytes.fromhex("c6 80 60 74 64 00 47"))
        self.assert_bytes_at_va(0x0048C778, bytes.fromhex("e9 8f f8 ff ff"))
        self.assert_bytes_at_va(0x0048C7BE, bytes.fromhex("66 c7 44 08 06 82 00"))
        self.assert_bytes_at_va(0x0048C7E9, bytes.fromhex("83 c0 14"))
        self.assert_bytes_at_va(0x0048C811, bytes.fromhex("c6 80 60 74 64 00 01"))
        self.assert_bytes_at_va(0x0048C895, bytes.fromhex("e9 72 f7 ff ff"))


    def test_wave16_focus_marker_helper_bytes(self):
        # FUN_004f7070 first rejects inactive/terminal car states in this
        # order: 0x87, 0x82, 0x8d and 0x8e. Unlike the frame scan it does not
        # reject state 0x13. States 0x84/0x86/0x85 select the pit-lane
        # geometry row indexed by car+0x578.
        self.assert_bytes_at_va(0x004F7093, bytes.fromhex(
            "3d 87 00 00 00 0f 84 a6 03 00 00"))
        self.assert_bytes_at_va(0x004F70B8, bytes.fromhex(
            "3d 82 00 00 00 0f 84 81 03 00 00"))
        self.assert_bytes_at_va(0x004F70DD, bytes.fromhex(
            "3d 8d 00 00 00 0f 84 5c 03 00 00"))
        self.assert_bytes_at_va(0x004F7102, bytes.fromhex(
            "3d 8e 00 00 00 0f 84 37 03 00 00"))
        self.assert_bytes_at_va(0x004F7127, bytes.fromhex(
            "3d 84 00 00 00 0f 84 4a 00 00 00"))
        self.assert_bytes_at_va(0x004F714C, bytes.fromhex(
            "3d 86 00 00 00 0f 84 25 00 00 00"))
        self.assert_bytes_at_va(0x004F7171, bytes.fromhex(
            "3d 85 00 00 00 0f 85 92 00 00 00"))
        # Pit rows use the 14-byte row stride: lane * 7 words, emitted as
        # SHL 3 - SUB and a times-two memory scale. The x pixel is row+0 and
        # the y pixel row+2. Screen x is x*267/640+24 and y is y*147/460+35,
        # both signed truncating divisions. The x multiply chain is 5x,
        # 11x, 89x then 267x; the y chain is 9y, 73y then 147y.
        self.assert_bytes_at_va(0x004F7191, bytes.fromhex(
            "0f bf 84 08 78 05 00 00 8b c8 c1 e0 03 2b c1"
            "0f bf 04 45 6a ec 68 00"))
        self.assert_bytes_at_va(0x004F71A8, bytes.fromhex(
            "8b c8 8d 04 80 8d 04 41 8d 04 c1 8d 04 40"))
        self.assert_bytes_at_va(0x004F71B6, bytes.fromhex(
            "b9 80 02 00 00 99 f7 f9 83 c0 18 89 45 fc"))
        self.assert_bytes_at_va(0x004F71F0, bytes.fromhex(
            "8b c8 8d 04 c0 8d 04 c1 8d 04 41"))
        self.assert_bytes_at_va(0x004F71FB, bytes.fromhex(
            "b9 cc 01 00 00 99 f7 f9 83 c0 23 89 45 f8"))
        # Normal states use row zero when fewer than twelve rows remain or
        # the raw position is below 0x0c. Otherwise the even raw position is
        # converted directly to the 14-byte row offset, again as pos*7 bytes.
        self.assert_bytes_at_va(0x004F7223, bytes.fromhex(
            "0f bf 44 08 04 c1 f8 01 83 c0 0c"
            "0f bf 0d a0 11 68 00 3b c1"))
        self.assert_bytes_at_va(0x004F7257, bytes.fromhex(
            "83 f8 0c 0f 8d 48 00 00 00"))
        self.assert_bytes_at_va(0x004F72C2, bytes.fromhex(
            "83 e0 fe c1 f8 00 8b c8 c1 e0 03 2b c1"
            "0f bf 80 a2 11 68 00"))
        self.assert_bytes_at_va(0x004F72D6, bytes.fromhex(
            "8b c8 8d 04 80 8d 04 41 8d 04 c1 8d 04 40"))
        # A previously valid marker is erased before the draw gate: the helper
        # passes old x/y-14 and 0x1c by 0x1c to the controlled erase boundary.
        self.assert_bytes_at_va(0x004F7339, bytes.fromhex(
            "83 3d f8 01 5b 00 00 0f 84 1e 00 00 00"
            "6a 1c 6a 1c a1 38 01 5b 00 83 e8 0e 50"
            "a1 00 02 5b 00 83 e8 0e 50 e8 ef 64 fa ff"))
        # A nonzero second argument is erase-only. Zero draws four colour-220
        # line-boundary calls, decrements x once after the first pair, stores
        # that decremented x with y and marks the marker valid.
        self.assert_bytes_at_va(0x004F7364, bytes.fromhex(
            "83 7d 0c 00 0f 85 d6 00 00 00"))
        self.assert_bytes_at_va(0x004F736E, bytes.fromhex(
            "66 c7 05 dc 5d 64 00 dc 00"))
        self.assert_bytes_at_va(0x004F7377, bytes.fromhex(
            "0f bf 05 dc 5d 64 00 50 8b 45 f8 83 c0 04 50"
            "8b 45 fc 83 c0 04 50 8b 45 f8 83 e8 04 50"
            "8b 45 fc 83 e8 04 50 e8 90 e1 f0 ff"))
        self.assert_bytes_at_va(0x004F73A3, bytes.fromhex(
            "0f bf 05 dc 5d 64 00 50 8b 45 f8 83 c0 04 50"
            "8b 45 fc 83 e8 04 50 8b 45 f8 83 e8 04 50"
            "8b 45 fc 83 c0 04 50 e8 64 e1 f0 ff"))
        self.assert_bytes_at_va(0x004F73CF, bytes.fromhex(
            "ff 4d fc 0f bf 05 dc 5d 64 00"))
        self.assert_bytes_at_va(0x004F73D2, bytes.fromhex(
            "0f bf 05 dc 5d 64 00 50 8b 45 f8 83 c0 04 50"
            "8b 45 fc 83 c0 04 50 8b 45 f8 83 e8 04 50"
            "8b 45 fc 83 e8 04 50 e8 35 e1 f0 ff"))
        self.assert_bytes_at_va(0x004F73FE, bytes.fromhex(
            "0f bf 05 dc 5d 64 00 50 8b 45 f8 83 c0 04 50"
            "8b 45 fc 83 e8 04 50 8b 45 f8 83 e8 04 50"
            "8b 45 fc 83 c0 04 50 e8 09 e1 f0 ff"))
        self.assert_bytes_at_va(0x004F742A, bytes.fromhex(
            "8b 45 fc a3 00 02 5b 00 8b 45 f8 a3 38 01 5b 00"
            "c7 05 f8 01 5b 00 01 00 00 00"))


    def test_wave16_focus_marker_window_wrapper_bytes(self):
        # FUN_004f6bb0 looks up window record 7, activates it, requires both
        # stride-21850 record dwords to be nonzero, then forwards
        # (car, draw_gate, 1) to FUN_004f7070. The two post-draw helpers run
        # only when the draw-gate argument is zero.
        self.assert_bytes_at_va(0x004F6BB9, bytes.fromhex(
            "6a 07 e8 00 ed ff ff 83 c4 04 89 45 f8"))
        self.assert_bytes_at_va(0x004F6BC6, bytes.fromhex(
            "c7 45 fc 04 00 00 00"))
        self.assert_bytes_at_va(0x004F6BCD, bytes.fromhex(
            "83 7d f8 ff 0f 84 83 00 00 00"))
        self.assert_bytes_at_va(0x004F6BE3, bytes.fromhex(
            "a1 3c b3 71 00 8b c8 c1 e0 03 8d 04 40"
            "8d 04 81 8d 04 c0 03 c1 8d 04 80"))
        self.assert_bytes_at_va(0x004F6BFB, bytes.fromhex(
            "83 bc 80 c8 ab 58 00 00"))
        self.assert_bytes_at_va(0x004F6C21, bytes.fromhex(
            "83 bc 80 cc ab 58 00 00"))
        self.assert_bytes_at_va(0x004F6C2F, bytes.fromhex(
            "6a 01 8b 45 0c 50 8b 45 08 50 e8 32 04 00 00"))
        self.assert_bytes_at_va(0x004F6C41, bytes.fromhex(
            "83 7d 0c 00 0f 85 0a 00 00 00"
            "e8 00 a8 fa ff e8 7b f3 ff ff"))
        self.assert_bytes_at_va(0x004F6C55, bytes.fromhex(
            "e8 d6 1b 00 00"))
        # The network/message tail is gated by network mode 2, clear secondary
        # state, and either the signed freeze word or race mode. Its counter is
        # nevertheless a stack local reset to 4 at the start of every call, so
        # the post-decrement old value is never zero and the five-argument
        # message boundary is unreachable from this wrapper.
        self.assert_bytes_at_va(0x004F6C5A, bytes.fromhex(
            "83 3d ee b2 57 00 00 0f 84 67 00 00 00"))
        self.assert_bytes_at_va(0x004F6C67, bytes.fromhex(
            "83 3d ee b2 57 00 02 0f 85 5a 00 00 00"))
        self.assert_bytes_at_va(0x004F6C74, bytes.fromhex(
            "83 3d e6 b2 57 00 00 0f 85 4d 00 00 00"))
        self.assert_bytes_at_va(0x004F6C81, bytes.fromhex(
            "0f bf 05 0a d4 66 00 85 c0 0f 85 10 00 00 00"
            "33 c0 a0 37 dc 66 00 83 f8 05"))
        self.assert_bytes_at_va(0x004F6CA0, bytes.fromhex(
            "8b 45 fc 89 45 f4 ff 4d fc 83 7d f4 00"
            "0f 85 1b 00 00 00 c7 45 fc 04 00 00 00"))
        self.assert_bytes_at_va(0x004F6CBA, bytes.fromhex(
            "6a 00 6a 00 6a 6a 8b 45 08 50 6a 00 e8 95 bc 03 00"))

    def test_wave17_action_forward_gate_bytes(self):
        # FUN_00532960 forwards only when network mode is nonzero and either
        # the signed freeze word is nonzero or the session kind is race mode.
        # Network flag bit 3 then suppresses forwarding.
        self.assert_bytes_at_va(0x00532966, bytes.fromhex(
            "83 3d ee b2 57 00 00 0f 84 1f 00 00 00"))
        self.assert_bytes_at_va(0x00532973, bytes.fromhex(
            "0f bf 05 0a d4 66 00 85 c0 0f 85 15 00 00 00"
            "33 c0 a0 37 dc 66 00 83 f8 05 0f 84 05 00 00 00"))
        self.assert_bytes_at_va(0x00532997, bytes.fromhex(
            "33 c0 66 a1 08 e5 66 00 a8 08"
            "0f 84 05 00 00 00"))
        # All five caller arguments are forwarded unchanged and in order to
        # the controlled FUN_005329d0 boundary.
        self.assert_bytes_at_va(0x005329AC, bytes.fromhex(
            "8b 45 18 50 8b 45 14 50 8b 45 10 50"
            "8b 45 0c 50 8b 45 08 50 e8 0b 00 00 00"))

    def test_wave17_lap_clock_action_forward_call_bytes(self):
        # All three lap-clock retirement tails apply the same outer network
        # gate, read the widened participation byte after its +0x14 update,
        # sign-extend the current car state, then pass
        # (1, car_index, 0x70, state, participation) to FUN_00532960.
        for gate_va in (0x0048C3D8, 0x0048C715, 0x0048C832):
            self.assert_bytes_at_va(gate_va, bytes.fromhex(
                "83 3d ee b2 57 00 00 0f 84 56 00 00 00"))
        for va, call_bytes in (
            (0x0048C3F7, "e8 28 65 0a 00"),
            (0x0048C734, "e8 eb 61 0a 00"),
            (0x0048C851, "e8 ce 60 0a 00"),
        ):
            self.assert_bytes_at_va(va, bytes.fromhex(
                "8b 0d a8 8b 63 00 8a 84 08 14 05 00 00"
                "25 ff 00 00 00 50"))
            tail_va = va + 0x2b
            self.assert_bytes_at_va(tail_va, bytes.fromhex(
                "0f bf 44 08 06 50 6a 70"
                "8b 85 80 f8 ff ff 50 6a 01" + call_bytes))

    def test_wave18_key_one_icon_cycle_bytes(self):
        # FUN_004810e0 sets the control dword before querying boundary
        # FUN_004f5890(1). A zero result selects icon codes 0x27..0x2a;
        # nonzero selects 0x2b..0x2e. Values 0/1/2 are explicit and every
        # other cycle byte uses the fourth code.
        self.assert_bytes_at_va(0x004810E9, bytes.fromhex(
            "c7 05 58 b2 61 00 01 00 00 00"
            "6a 01 e8 96 47 07 00 83 c4 04 85 c0"))
        self.assert_bytes_at_va(0x00481105, bytes.fromhex(
            "33 c0 a0 84 87 71 00 89 45 fc"))
        self.assert_bytes_at_va(0x00481114, bytes.fromhex(
            "6a 00 6a 27 e8 13 24 03 00"))
        self.assert_bytes_at_va(0x00481147, bytes.fromhex(
            "6a 00 6a 2a e8 e0 23 03 00"))
        self.assert_bytes_at_va(0x00481194, bytes.fromhex(
            "6a 00 6a 2b e8 93 23 03 00"))
        self.assert_bytes_at_va(0x004811C7, bytes.fromhex(
            "6a 00 6a 2e e8 60 23 03 00"))
        self.assert_bytes_at_va(0x0048115D, bytes.fromhex(
            "83 7d fc 00 0f 84 ad ff ff ff"
            "83 7d fc 01 0f 84 b4 ff ff ff"
            "83 7d fc 02 0f 84 bb ff ff ff"))
        # The cycle byte is incremented after the icon boundary call, read
        # back as an unsigned byte and cleared when the widened value reaches 4.
        self.assert_bytes_at_va(0x00481200, bytes.fromhex(
            "fe 05 84 87 71 00"
            "33 c0 a0 84 87 71 00 83 f8 04 0f 8c 07 00 00 00"
            "c6 05 84 87 71 00 00"))

    def test_wave18_control_strip_redraw_bytes(self):
        # FUN_004823f0 is active only when the signed freeze word is nonzero.
        # A nonzero busy dword does not redraw; it writes deferred-update
        # dword 0x0066d1a8 = 1 and returns.
        self.assert_bytes_at_va(0x004823F9, bytes.fromhex(
            "0f bf 05 0a d4 66 00 85 c0 0f 85 0a 00 00 00"))
        self.assert_bytes_at_va(0x00482412, bytes.fromhex(
            "83 3d 08 11 65 00 00 0f 84 0f 00 00 00"))
        self.assert_bytes_at_va(0x0048241F, bytes.fromhex(
            "c7 05 a8 d1 66 00 01 00 00 00"))
        # Control lookup identifiers are 0x0b, 0x0a, 0x0c, 0x1b, 0x10 and
        # 0x1d in this exact order.
        for va, control in ((0x0048242E, 0x0b), (0x004824D3, 0x0a),
                            (0x00482578, 0x0c), (0x0048261D, 0x1b),
                            (0x004826C2, 0x10), (0x00482765, 0x1d)):
            self.assert_bytes_at_va(va, bytes([0x6A, control]))
        # The first five controls use 64-byte records: index << 6, x/y at
        # record +0/+4, and skip when bit 0 of record byte +0x38 is set.
        self.assert_bytes_at_va(0x00482445, bytes.fromhex(
            "8b 45 fc c1 e0 06 f6 80 ac 2f 69 00 01"))
        # The first four cell indexes start at 0x0d/0x0b/0x0f/0x2f and are
        # decremented when the corresponding window-state query is nonzero.
        self.assert_bytes_at_va(0x00482458, bytes.fromhex(
            "c7 45 f8 0d 00 00 00 6a 03 e8 2a 34 07 00"
            "83 c4 04 85 c0 0f 84 03 00 00 00 ff 4d f8"))
        self.assert_bytes_at_va(0x004824FD, bytes.fromhex(
            "c7 45 f8 0b 00 00 00 6a 05"))
        self.assert_bytes_at_va(0x004825A2, bytes.fromhex(
            "c7 45 f8 0f 00 00 00 6a 06"))
        self.assert_bytes_at_va(0x00482647, bytes.fromhex(
            "c7 45 f8 2f 00 00 00 6a 01"))
        self.assert_bytes_at_va(0x004826EC, bytes.fromhex(
            "c7 45 f8 11 00 00 00"))
        # The sprite compositor receives cell, x, y, 30, 28 and sprite base
        # 0x00651b80; repaint is separately gated by the second argument.
        self.assert_bytes_at_va(0x00482474, bytes.fromhex(
            "68 80 1b 65 00 6a 1c 6a 1e"))
        self.assert_bytes_at_va(0x00482497, bytes.fromhex(
            "8b 45 f8 50 e8 50 73 f8 ff 83 c4 18"))
        self.assert_bytes_at_va(0x004824A3, bytes.fromhex(
            "83 7d 0c 00 0f 84 26 00 00 00 6a 1c 6a 1e"))
        # Control 0x10 uses network flag 0x10 rather than a window-state
        # query for its cell decrement.
        self.assert_bytes_at_va(0x004826F3, bytes.fromhex(
            "33 c0 66 a1 08 e5 66 00 a8 10"
            "0f 84 03 00 00 00 ff 4d f8"))
        # The final 0x1d control is looked up before the network pair gate.
        # Network mode and secondary state both nonzero suppress only that
        # final icon. Otherwise network flag bit 8 selects cell 0x25 instead
        # of 0x24.
        self.assert_bytes_at_va(0x00482772, bytes.fromhex(
            "83 3d ee b2 57 00 00 0f 84 12 00 00 00"
            "83 3d e6 b2 57 00 00 0f 84 05 00 00 00"))
        self.assert_bytes_at_va(0x0048279B, bytes.fromhex(
            "33 c0 66 a1 08 e5 66 00 f6 c4 01"))
        self.assert_bytes_at_va(0x004827CF, bytes.fromhex(
            "6a 25 e8 1a 70 f8 ff"))
        self.assert_bytes_at_va(0x00482801, bytes.fromhex(
            "6a 24 e8 e8 6f f8 ff"))

    def test_wave19_ui_record_restore_bytes(self):
        # FUN_004f81f0 writes the selected window index before restoring the
        # record. The repeated multiply chain is 8x, 24x, 97x, 873x, 874x,
        # 4370x and finally x5 in the memory addressing mode: 21,850 bytes.
        self.assert_bytes_at_va(0x004F81F6, bytes.fromhex(
            "8b 45 08 a3 3c b3 71 00"))
        self.assert_bytes_at_va(0x004F81FE, bytes.fromhex(
            "8b 45 08 8b c8 c1 e0 03 8d 04 40 8d 04 81"
            "8d 04 c0 03 c1 8d 04 80"))
        scalar_restores = (
            (0x004F8214, 0x0058ABCC, 0x00713D40),
            (0x004F8236, 0x00590102, 0x006DD4F4),
            (0x004F8258, 0x00590106, 0x006F7380),
            (0x004F827A, 0x0059010A, 0x006B75F0),
            (0x004F829C, 0x0058ABD8, 0x006909FC),
            (0x004F82BE, 0x0058ABDC, 0x006B741C),
            (0x004F82E0, 0x0058ABE0, 0x00695F00),
            (0x004F8302, 0x0058ABE4, 0x00695F04),
            (0x004F8324, 0x0058ABE8, 0x00695F08),
            (0x004F8346, 0x0058ABEC, 0x006BE6F0),
            (0x004F8368, 0x0058ABF0, 0x006BE6F4),
            (0x004F838A, 0x0058ABF4, 0x006BE6F8),
            (0x004F83AC, 0x0058ABF8, 0x0071760C),
            (0x004F83CE, 0x0058ABFC, 0x00695F14),
            (0x004F83F0, 0x0058AC04, 0x00690A00),
            (0x004F8412, 0x0058AC08, 0x006973C0),
            (0x004F8434, 0x0058AC0C, 0x00695F10),
            (0x004F8456, 0x0058AC10, 0x00695F18),
            (0x004F8478, 0x0058AC14, 0x00690A08),
            (0x004F849A, 0x0058AC18, 0x00695EF0),
            (0x004F8559, 0x005900EA, 0x00692F6C),
        )
        for va, load_base, global_va in scalar_restores:
            expected = (bytes.fromhex("8b 84 80") +
                        load_base.to_bytes(4, "little") +
                        bytes.fromhex("a3") +
                        global_va.to_bytes(4, "little"))
            self.assert_bytes_at_va(va, expected)
        # Three contiguous record payloads are then copied in order: the
        # 12,160-byte control table at +0x5c, the 50-byte table at +0x2fdc,
        # and the 9,500-byte text table at +0x300e.
        self.assert_bytes_at_va(0x004F84A6, bytes.fromhex("68 80 2f 00 00"))
        self.assert_bytes_at_va(0x004F84C1, bytes.fromhex(
            "8d 04 80 05 c0 ab 58 00 83 c0 5c 50"
            "68 70 2f 69 00 e8 0b 17 04 00"))
        self.assert_bytes_at_va(0x004F84DA, bytes.fromhex("6a 32"))
        self.assert_bytes_at_va(0x004F84F2, bytes.fromhex(
            "8d 04 80 05 c0 ab 58 00 05 dc 2f 00 00 50"
            "68 30 2f 69 00 e8 d8 16 04 00"))
        self.assert_bytes_at_va(0x004F850D, bytes.fromhex("68 1c 25 00 00"))
        self.assert_bytes_at_va(0x004F852B, bytes.fromhex(
            "05 c0 ab 58 00 05 0e 30 00 00 50"
            "68 10 0a 69 00 e8 a2 16 04 00"))
        # The shared copy target is the import-thunk jump for MSVCRT20 memcpy.
        self.assert_bytes_at_va(0x00539BE2, bytes.fromhex("ff 25 2c 07 72 00"))
        imported = {entry["va"]: entry.get("name")
                    for module in PEImage(EXE).imports()
                    for entry in module["entries"]}
        self.assertEqual(imported.get(0x0072072C), "memcpy")

    def test_wave20_ui_record_capture_bytes(self):
        # FUN_004f7d80 captures current UI state back into the selected
        # 21,850-byte record. Index zero uses a different set of backing
        # fields for the first four values and ignores the caller-supplied
        # record value; nonzero indices use argument 2 and the WinG fields.
        self.assert_bytes_at_va(0x004F7D86, bytes.fromhex(
            "83 7d 08 00 0f 85 8d 00 00 00"))
        chain = bytes.fromhex(
            "8b 4d 08 8b d1 c1 e1 03 8d 0c 49"
            "8d 0c 8a 8d 0c c9 03 ca 8d 0c 89"
            "89 84 89")

        def save_pattern(prefix, destination):
            return prefix + chain + destination.to_bytes(4, "little")

        def global_save(va, source, destination):
            prefix = bytes.fromhex("a1") + source.to_bytes(4, "little")
            self.assert_bytes_at_va(va, save_pattern(prefix, destination))

        zero_branch = (
            (0x004F7D90, 0x006E932C, 0x0058ABCC),
            (0x004F7DB2, 0x0058AA10, 0x00590102),
            (0x004F7DD4, 0x006B75EC, 0x0059010A),
            (0x004F7DF6, 0x006DFA20, 0x00590106),
        )
        for va, source, destination in zero_branch:
            global_save(va, source, destination)

        self.assert_bytes_at_va(0x004F7E1D, save_pattern(
            bytes.fromhex("8b 45 0c"), 0x0058ABCC))
        nonzero_branch = (
            (0x004F7E3D, 0x006F7380, 0x00590106),
            (0x004F7E5F, 0x006DD4F4, 0x00590102),
            (0x004F7E81, 0x006B75F0, 0x0059010A),
        )
        for va, source, destination in nonzero_branch:
            global_save(va, source, destination)

        # Record offset +8 is an enable/active flag, not captured state: the
        # oracle always writes 1 after the same 21,850 multiply chain.
        self.assert_bytes_at_va(0x004F7EA3, bytes.fromhex(
            "8b 45 08 8b c8 c1 e0 03 8d 04 40"
            "8d 04 81 8d 04 c0 03 c1 8d 04 80"
            "c7 84 80 c8 ab 58 00 01 00 00 00"))

        scalar_captures = (
            (0x004F7EC4, 0x006909FC, 0x0058ABD8),
            (0x004F7EE6, 0x006B741C, 0x0058ABDC),
            (0x004F7F08, 0x00695F00, 0x0058ABE0),
            (0x004F7F2A, 0x00695F04, 0x0058ABE4),
            (0x004F7F4C, 0x00695F08, 0x0058ABE8),
            (0x004F7F6E, 0x006BE6F0, 0x0058ABEC),
            (0x004F7F90, 0x006BE6F4, 0x0058ABF0),
            (0x004F7FB2, 0x006BE6F8, 0x0058ABF4),
            (0x004F7FD4, 0x0071760C, 0x0058ABF8),
            (0x004F7FF6, 0x00695F14, 0x0058ABFC),
            (0x004F8018, 0x00717610, 0x0058AC00),
            (0x004F803A, 0x00690A00, 0x0058AC04),
            (0x004F805C, 0x006973C0, 0x0058AC08),
            (0x004F807E, 0x00695F10, 0x0058AC0C),
            (0x004F80A0, 0x00695F18, 0x0058AC10),
            (0x004F80C2, 0x00690A08, 0x0058AC14),
            (0x004F80E4, 0x00695EF0, 0x0058AC18),
            (0x004F81C7, 0x00692F6C, 0x005900EA),
        )
        for va, source, destination in scalar_captures:
            global_save(va, source, destination)

        # The value stored at record +0x553e is a sign-extended byte. The
        # +0x40 and +0x553e captures have no counterpart in FUN_004f81f0's
        # restore list.
        self.assert_bytes_at_va(0x004F8106,
            bytes.fromhex("0f be 05") +
            0x006E8EF0.to_bytes(4, "little") + chain +
            0x005900FE.to_bytes(4, "little"))

        # Copies go in the opposite direction from restore: live tables are
        # the memcpy sources and the indexed record payloads are destinations.
        self.assert_bytes_at_va(0x004F812A, bytes.fromhex("68 80 2f 00 00"))
        self.assert_bytes_at_va(0x004F812F, bytes.fromhex("68 70 2f 69 00"))
        self.assert_bytes_at_va(0x004F8134, bytes.fromhex(
            "8b 45 08 8b c8 c1 e0 03 8d 04 40"
            "8d 04 81 8d 04 c0 03 c1 8d 04 80"
            "8d 04 80"))
        self.assert_bytes_at_va(0x004F814D, bytes.fromhex(
            "05 c0 ab 58 00 83 c0 5c 50"
            "e8 87 1a 04 00 83 c4 0c"))
        self.assert_bytes_at_va(0x004F815E, bytes.fromhex("6a 32"))
        self.assert_bytes_at_va(0x004F8160, bytes.fromhex("68 30 2f 69 00"))
        self.assert_bytes_at_va(0x004F817E, bytes.fromhex(
            "05 c0 ab 58 00 05 dc 2f 00 00 50"
            "e8 54 1a 04 00 83 c4 0c"))
        self.assert_bytes_at_va(0x004F8191, bytes.fromhex("68 1c 25 00 00"))
        self.assert_bytes_at_va(0x004F8196, bytes.fromhex("68 10 0a 69 00"))
        self.assert_bytes_at_va(0x004F81B4, bytes.fromhex(
            "05 c0 ab 58 00 05 0e 30 00 00 50"
            "e8 1e 1a 04 00 83 c4 0c"))

    def test_wave21_root_record_capture_bytes(self):
        # FUN_004f8990 initializes four root-record header dwords in order,
        # then calls FUN_004f7d80(0, dword 0x006e932c).
        self.assert_bytes_at_va(0x004F8996, bytes.fromhex(
            "c7 05 c0 ab 58 00 ff ff ff ff"))
        self.assert_bytes_at_va(0x004F89A0, bytes.fromhex(
            "c7 05 c4 ab 58 00 00 00 00 00"))
        self.assert_bytes_at_va(0x004F89AA, bytes.fromhex(
            "c7 05 d4 ab 58 00 00 00 00 00"))
        self.assert_bytes_at_va(0x004F89B4, bytes.fromhex(
            "c7 05 d0 ab 58 00 00 00 00 00"))
        self.assert_bytes_at_va(0x004F89BE, bytes.fromhex(
            "a1 2c 93 6e 00 50 6a 00 e8 b5 f3 ff ff 83 c4 08"))

    def test_wave22_record_group_update_bytes(self):
        # FUN_004f5540 copies selected window dword 0x0071b33c to
        # 0x0071b324, calls FUN_004f56e0 for indexes 1..6, then recaptures
        # root record zero only when 0x00713d40 equals dword 0x006e932c.
        self.assert_bytes_at_va(0x004F5549, bytes.fromhex(
            "c7 45 fc 01 00 00 00 a1 3c b3 71 00 a3 24 b3 71 00"))
        self.assert_bytes_at_va(0x004F555F, bytes.fromhex(
            "ff 45 fc 83 7d fc 07 0f 8d 11 00 00 00"
            "8b 45 fc 50 e8 6b 01 00 00 83 c4 04"))
        self.assert_bytes_at_va(0x004F557D, bytes.fromhex(
            "a1 2c 93 6e 00 39 05 40 3d 71 00 0f 85 10 00 00 00"
            "a1 2c 93 6e 00 50 6a 00 e8 e5 27 00 00 83 c4 08"))

    def test_wave23_record_hide_window_bytes(self):
        # FUN_004f56e0 hides a record window only for nonnegative indexes
        # whose record value (+0x0c) and active flag (+8) are both nonzero.
        self.assert_bytes_at_va(0x004F56E6, bytes.fromhex(
            "83 7d 08 00 0f 8c 6e 00 00 00"))
        self.assert_bytes_at_va(0x004F56F0, bytes.fromhex(
            "8b 45 08 8b c8 c1 e0 03 8d 04 40"
            "8d 04 81 8d 04 c0 03 c1 8d 04 80"))
        self.assert_bytes_at_va(0x004F5706, bytes.fromhex(
            "83 bc 80 cc ab 58 00 00 0f 84 4a 00 00 00"))
        self.assert_bytes_at_va(0x004F572A, bytes.fromhex(
            "83 bc 80 c8 ab 58 00 00 0f 84 26 00 00 00"))
        self.assert_bytes_at_va(0x004F5738, bytes.fromhex(
            "6a 00 8b 45 08 8b c8 c1 e0 03 8d 04 40"
            "8d 04 81 8d 04 c0 03 c1 8d 04 80"
            "8b 84 80 cc ab 58 00 50 ff 15 f4 08 72 00"))
        imported = {entry["va"]: entry.get("name")
                    for module in PEImage(EXE).imports()
                    for entry in module["entries"]}
        self.assertEqual(imported.get(0x007208F4), "ShowWindow")

    def test_wave25_window_activate_bytes(self):
        # FUN_004f86d0 uses byte depth 0x0071b344. At depth 10, or for
        # argument -1, it returns -1; depth 10 also emits MessageBeep(0x10).
        self.assert_bytes_at_va(0x004F86D8, bytes.fromhex(
            "a0 44 b3 71 00 83 f8 0a 0f 84 0a 00 00 00"
            "83 7d 08 ff 0f 85 22 00 00 00"))
        self.assert_bytes_at_va(0x004F8700, bytes.fromhex(
            "6a 10 ff 15 9c 08 72 00"))
        # Otherwise five current values are pushed into parallel dword stacks
        # indexed by the byte depth, in this exact order.
        pushes = (
            (0x004F8712, 0x00713D40, 0x005B01D0),
            (0x004F8726, 0x006F7380, 0x005B0140),
            (0x004F873A, 0x006DD4F4, 0x005B0170),
            (0x004F874E, 0x006B75F0, 0x005B01A0),
            (0x004F8762, 0x0071B33C, 0x0058AAE0),
        )
        for va, source, stack in pushes:
            self.assert_bytes_at_va(va,
                bytes.fromhex("a1") + source.to_bytes(4,"little") +
                bytes.fromhex("33 c9 8a 0d 44 b3 71 00 89 04 8d") +
                stack.to_bytes(4,"little"))
        # The new record's handle and three buffer fields are preloaded before
        # the full restore call, then the byte depth increments.
        self.assert_bytes_at_va(0x004F8794, bytes.fromhex(
            "8b 84 80 cc ab 58 00 a3 40 3d 71 00"))
        self.assert_bytes_at_va(0x004F87B6, bytes.fromhex(
            "8b 84 80 06 01 59 00 a3 80 73 6f 00"))
        self.assert_bytes_at_va(0x004F87D8, bytes.fromhex(
            "8b 84 80 02 01 59 00 a3 f4 d4 6d 00"))
        self.assert_bytes_at_va(0x004F87FA, bytes.fromhex(
            "8b 84 80 0a 01 59 00 a3 f0 75 6b 00"))
        self.assert_bytes_at_va(0x004F8806, bytes.fromhex(
            "8b 45 08 50 e8 e1 f9 ff ff 83 c4 04 fe 05 44 b3 71 00"))
        imported = {entry["va"]: entry.get("name")
                    for module in PEImage(EXE).imports()
                    for entry in module["entries"]}
        self.assertEqual(imported.get(0x0072089C), "MessageBeep")

    def test_wave26_window_close_bytes(self):
        # FUN_004f8830 pops byte depth 0x0071b344. Empty depth beeps 0x30;
        # a zero stacked background beeps 0 after decrementing depth.
        self.assert_bytes_at_va(0x004F883B, bytes.fromhex(
            "a0 44 b3 71 00 85 c0 0f 84 ea 00 00 00"))
        self.assert_bytes_at_va(0x004F8848, bytes.fromhex(
            "fe 0d 44 b3 71 00 33 c0 a0 44 b3 71 00"
            "83 3c 85 a0 01 5b 00 00 0f 85 12 00 00 00"))
        # Otherwise the stacked record's handle is queried through
        # IsWindowVisible. Restore is skipped only for an invisible nonzero
        # record index, which instead calls FUN_004f50e0(0).
        self.assert_bytes_at_va(0x004F889C, bytes.fromhex(
            "8b 84 80 cc ab 58 00 50 ff 15 d8 07 72 00"))
        self.assert_bytes_at_va(0x004F88AA, bytes.fromhex(
            "85 c0 0f 85 0a 00 00 00 83 7d fc 00 0f 85 67 00 00 00"))
        self.assert_bytes_at_va(0x004F88BC, bytes.fromhex(
            "8b 45 fc a3 3c b3 71 00"))
        self.assert_bytes_at_va(0x004F88C4, bytes.fromhex(
            "33 c0 a0 44 b3 71 00 8b 04 85 d0 01 5b 00"
            "a3 40 3d 71 00"))
        self.assert_bytes_at_va(0x004F8910, bytes.fromhex(
            "a1 3c b3 71 00 50 e8 d5 f8 ff ff 83 c4 04"))
        self.assert_bytes_at_va(0x004F8923, bytes.fromhex(
            "6a 00 e8 b6 c7 ff ff 83 c4 04"))
        self.assert_bytes_at_va(0x004F8932, bytes.fromhex(
            "6a 30 ff 15 9c 08 72 00"))
        imported = {entry["va"]: entry.get("name")
                    for module in PEImage(EXE).imports()
                    for entry in module["entries"]}
        self.assertEqual(imported.get(0x007207D8), "IsWindowVisible")
        self.assertEqual(imported.get(0x0072089C), "MessageBeep")

    def test_wave27_record_focus_window_bytes(self):
        # FUN_004f50e0 requires both record +0x0c and active flag +8. It first
        # closes the modal/hook window lane when both globals are nonzero,
        # then brings the record window to top, activates it and restores UI state.
        self.assert_bytes_at_va(0x004F50FC, bytes.fromhex(
            "83 bc 80 cc ab 58 00 00 0f 84 c8 00 00 00"))
        self.assert_bytes_at_va(0x004F5120, bytes.fromhex(
            "83 bc 80 c8 ab 58 00 00 0f 84 a4 00 00 00"))
        self.assert_bytes_at_va(0x004F512E, bytes.fromhex(
            "83 3d 00 50 71 00 00 0f 84 43 00 00 00"
            "83 3d 10 57 6e 00 00 0f 84 36 00 00 00"))
        self.assert_bytes_at_va(0x004F5148, bytes.fromhex(
            "a1 d4 73 69 00 50 6a fc a1 00 50 71 00 50 ff 15 90 07 72 00"))
        self.assert_bytes_at_va(0x004F515C, bytes.fromhex(
            "6a 00 68 60 f0 00 00 68 12 01 00 00"
            "a1 00 50 71 00 50 ff 15 84 07 72 00"))
        self.assert_bytes_at_va(0x004F5174, bytes.fromhex(
            "c7 05 00 50 71 00 00 00 00 00"))
        self.assert_bytes_at_va(0x004F5194, bytes.fromhex(
            "8b 84 80 cc ab 58 00 50 ff 15 a4 08 72 00"))
        self.assert_bytes_at_va(0x004F51B8, bytes.fromhex(
            "8b 84 80 cc ab 58 00 50 ff 15 cc 07 72 00"))
        self.assert_bytes_at_va(0x004F51C6, bytes.fromhex(
            "8b 45 08 50 e8 21 30 00 00 83 c4 04"))
        imported = {entry["va"]: entry.get("name")
                    for module in PEImage(EXE).imports()
                    for entry in module["entries"]}
        self.assertEqual(imported.get(0x00720790), "SetWindowLongA")
        self.assertEqual(imported.get(0x00720784), "SendMessageA")
        self.assertEqual(imported.get(0x007208A4), "BringWindowToTop")
        self.assertEqual(imported.get(0x007207CC), "SetActiveWindow")

    def test_wave43_car_index_queue_count_bytes(self):
        # FUN_004816f0 returns the zero-extended byte at 0x0067dbcc. Nearby
        # frame-start and per-car helpers clear that byte and use it as the
        # append index for the byte queue at 0x006510e0, establishing it as
        # the queue count even though the exact player-message meaning remains
        # a higher-level inference.
        self.assert_bytes_at_va(0x004816F0, bytes.fromhex(
            "55 8b ec 53 56 57 33 c0"
            "a0 cc db 67 00"
            "e9 00 00 00 00"
            "5f 5e 5b c9 c3"))
        self.assert_bytes_at_va(0x004816A0, bytes.fromhex(
            "55 8b ec 53 56 57"
            "c6 05 cc db 67 00 00"
            "5f 5e 5b c9 c3"))
        self.assert_bytes_at_va(0x004816C0, bytes.fromhex(
            "55 8b ec 53 56 57 8a 45 08 33 c9"
            "8a 0d cc db 67 00"
            "88 81 e0 10 65 00"
            "fe 05 cc db 67 00"
            "5f 5e 5b c9 c3"))

    def test_wave44_screen_update_gate_bytes(self):
        # FUN_00494020 reads word 0x0066e508 but tests only low-byte bit 3.
        # When clear it calls FUN_004877e0 first and FUN_0044ead0(0) second;
        # when set it jumps directly to the epilogue.
        self.assert_bytes_at_va(0x00494020, bytes.fromhex(
            "55 8b ec 53 56 57 33 c0"
            "66 a1 08 e5 66 00 a8 08"
            "0f 84 05 00 00 00"
            "e9 0f 00 00 00"
            "e8 a0 37 ff ff"
            "6a 00 e8 89 aa fb ff 83 c4 04"
            "5f 5e 5b c9 c3"))

    def test_wave45_car_index_queue_remove_bytes(self):
        # FUN_00481710 compacts the byte queue at 0x006510e0 while skipping
        # the dword index argument, then decrements count byte 0x0067dbcc.
        # Equality is the only skip test, so an out-of-range removal index
        # drops the final queued byte after copying every entry.
        self.assert_bytes_at_va(0x00481710, bytes.fromhex(
            "55 8b ec 83 ec 08 53 56 57"
            "c7 45 fc 00 00 00 00"
            "33 c0 a0 cc db 67 00 85 c0"
            "0f 85 05 00 00 00 e9 4b 00 00 00"
            "c7 45 f8 00 00 00 00 e9 03 00 00 00 ff 45 f8"
            "33 c0 a0 cc db 67 00 3b 45 f8"
            "0f 8e 26 00 00 00"
            "8b 45 08 39 45 f8 0f 84 15 00 00 00"
            "8b 45 f8 8a 80 e0 10 65 00"
            "8b 4d fc 88 81 e0 10 65 00 ff 45 fc"
            "e9 c7 ff ff ff"
            "fe 0d cc db 67 00"
            "5f 5e 5b c9 c3"))

    def test_wave46_queue_first_process_bytes(self):
        # FUN_00481790 rereads the queue count, and only the nonzero path
        # reads queue byte zero, scales it by the 1,542-byte car-record
        # stride, passes (+0x24 word, +0x26 byte, 1) to FUN_005131c0 and then
        # removes queue index zero. The empty path instead calls FUN_005166c0.
        self.assert_bytes_at_va(0x00481790, bytes.fromhex(
            "55 8b ec 53 56 57"
            "e8 55 ff ff ff 85 c0"
            "0f 84 5b 00 00 00"
            "6a 01 33 c0 a0 e0 10 65 00"
            "8b c8 c1 e0 09 03 c1 03 c1 8d 04 40"
            "8b 0d a8 8b 63 00"
            "8a 44 08 26 25 ff 00 00 00 50"
            "33 c0 a0 e0 10 65 00"
            "8b c8 c1 e0 09 03 c1 03 c1 8d 04 40"
            "8b 0d a8 8b 63 00"
            "0f bf 44 08 24 50"
            "e8 d4 19 09 00 83 c4 0c"
            "6a 00 e8 1a ff ff ff 83 c4 04"
            "e9 05 00 00 00"
            "e8 bd 4e 09 00"
            "5f 5e 5b c9 c3"))

    def test_wave47_frame_timer_stop_bytes(self):
        # FUN_00487760 first clears dword 0x0066d3b8, latches whether word
        # 0x0066e508 bit 0x100 was set when dword 0x00638cf4 is zero, then
        # clears bit 0x100 and calls FUN_00407920. If redraw callback dword
        # 0x00695f00 is the race-screen callback 0x00481250, the tail calls
        # FUN_004823f0(0,1).
        self.assert_bytes_at_va(0x00487760, bytes.fromhex(
            "55 8b ec 53 56 57"
            "c7 05 b8 d3 66 00 00 00 00 00"
            "83 3d f4 8c 63 00 00"
            "0f 85 2a 00 00 00"
            "33 c0 66 a1 08 e5 66 00 f6 c4 01"
            "0f 84 0f 00 00 00"
            "c7 05 f4 8c 63 00 01 00 00 00"
            "e9 0a 00 00 00"
            "c7 05 f4 8c 63 00 00 00 00 00"
            "66 a1 08 e5 66 00 25 ff fe 00 00"
            "66 a3 08 e5 66 00"
            "e8 63 01 f8 ff"
            "81 3d 00 5f 69 00 50 12 48 00"
            "0f 85 0c 00 00 00"
            "6a 01 6a 00 e8 1a ac ff ff 83 c4 08"
            "5f 5e 5b c9 c3"))

    def test_wave48_player_message_notice_bytes(self):
        # FUN_00533bf0 is network-gated. When active it builds an eight-byte
        # local payload [5,arg] and emits it through FUN_00506c40 with the
        # exact six-argument order (0x1d,0,0xfb,0,payload,8).
        self.assert_bytes_at_va(0x00533BF0, bytes.fromhex(
            "55 8b ec 83 ec 08 53 56 57"
            "83 3d ee b2 57 00 00"
            "0f 84 26 00 00 00"
            "c7 45 f8 05 00 00 00"
            "8b 45 08 89 45 fc"
            "6a 08 8d 45 f8 50 6a 00 68 fb 00 00 00 6a 00 6a 1d"
            "e8 17 30 fd ff 83 c4 18"
            "5f 5e 5b c9 c3"))

    def test_wave49_player_slot_flag_bytes(self):
        # FUN_005134f0 computes a dead local index, queries FUN_0050bb50,
        # and then uses mutually exclusive network/session/car-state lanes.
        # The epilogue starts at 0x005135c6; Ghidra's reported size omits it.
        self.assert_bytes_at_va(0x005134F0, bytes.fromhex(
            "55 8b ec 83 ec 08 53 56 57"
            "8b 45 08 8d 04 40 03 45 0c 89 45 f8"
            "8b 45 0c 50 8b 45 08 50 e8 3e 86 ff ff 83 c4 08"
            "89 45 fc"))
        self.assert_bytes_at_va(0x00513518, bytes.fromhex(
            "83 3d ee b2 57 00 00 0f 84 25 00 00 00"
            "83 3d e6 b2 57 00 00 0f 84 18 00 00 00"
            "8b 45 0c 8a 80 24 e1 54 00 25 ff 00 00 00"
            "e9 81 00 00 00"))
        self.assert_bytes_at_va(0x0051354A, bytes.fromhex(
            "0f be 05 2b db 67 00 85 c0 0f 85 10 00 00 00"
            "33 c0 a0 37 dc 66 00 83 f8 05"
            "0f 84 53 00 00 00"
            "33 c0 a0 37 dc 66 00 83 f8 05"
            "0f 8d 3c 00 00 00"
            "8b 45 0c 39 45 fc 0f 84 30 00 00 00"))
        self.assert_bytes_at_va(0x00513585, bytes.fromhex(
            "8b 45 08 8d 04 40 03 45 fc"
            "8b c8 c1 e0 09 03 c1 03 c1 8d 04 40"
            "8b 0d a8 8b 63 00"
            "0f bf 44 08 06 3d 8d 00 00 00"
            "0f 85 05 00 00 00 e9 07 00 00 00"
            "33 c0 e9 0a 00 00 00"
            "b8 01 00 00 00 e9 00 00 00 00"
            "5f 5e 5b c9 c3"))

    def test_wave50_player_message_bytes(self):
        # FUN_00513300 builds a 16-dword/64-byte player-message payload. The
        # final FUN_005131c0 block at 0x005134d8 is byte-present but dead: both
        # the send and no-send paths jump directly to the epilogue at
        # 0x005134ea. The pin is the complete real function through ret.
        self.assert_bytes_at_va(0x00513300, bytes.fromhex(
            "55 8b ec 83 ec 40 53 56 57 c7 45 c0 02 00 00 00"
            "0f be 05 2b db 67 00 89 45 c4 33 c0 a0 37 dc 66"
            "00 89 45 c8 c7 45 cc 00 00 00 00 c7 45 d0 00 00"
            "00 00 c7 45 d4 00 00 00 00 8b 45 0c 89 45 d8 8b"
            "45 10 89 45 dc 33 c0 66 a1 08 e5 66 00 89 45 e0"
            "a1 58 87 71 00 89 45 e4 c7 45 e8 00 00 00 00 c7"
            "45 ec 00 00 00 00 c7 45 f0 00 00 00 00 c7 45 f4"
            "00 00 00 00 c7 45 f8 00 00 00 00 c7 45 fc 00 00"
            "00 00 83 3d ee b2 57 00 00 0f 84 5b 01 00 00 8b"
            "45 08 50 e8 88 e1 01 00 83 c4 04 6a 00 8b 45 08"
            "50 e8 4a 01 00 00 83 c4 08 89 45 cc 6a 01 8b 45"
            "08 50 e8 39 01 00 00 83 c4 08 89 45 d0 6a 02 8b"
            "45 08 50 e8 28 01 00 00 83 c4 08 89 45 d4 8b 45"
            "08 8b c8 c1 e0 09 03 c1 03 c1 8d 04 c0 8b 0d a8"
            "8b 63 00 0f bf 44 08 06 89 45 e8 8b 45 08 8d 04"
            "40 40 8b c8 c1 e0 09 03 c1 03 c1 8d 04 40 8b 0d"
            "a8 8b 63 00 0f bf 44 08 06 89 45 ec 8b 45 08 8d"
            "04 40 83 c0 02 8b c8 c1 e0 09 03 c1 03 c1 8d 04"
            "40 8b 0d a8 8b 63 00 0f bf 44 08 06 89 45 f0 8b"
            "45 08 8b c8 c1 e0 09 03 c1 03 c1 8d 04 c0 8b 0d"
            "a8 8b 63 00 8a 44 08 21 25 ff 00 00 00 89 45 f4"
            "8b 45 08 8d 04 40 40 8b c8 c1 e0 09 03 c1 03 c1"
            "8d 04 40 8b 0d a8 8b 63 00 8a 44 08 21 25 ff 00"
            "00 00 89 45 f8 8b 45 08 8d 04 40 83 c0 02 8b c8"
            "c1 e0 09 03 c1 03 c1 8d 04 40 8b 0d a8 8b 63 00"
            "8a 44 08 21 25 ff 00 00 00 89 45 fc 83 3d 58 87"
            "71 00 00 0f 85 12 00 00 00 83 3d 78 be 71 00 00"
            "0f 84 05 00 00 00 e9 18 00 00 00 6a 40 8d 45 c0"
            "50 6a 00 8b 45 08 50 6a 00 6a 1d e8 70 37 ff ff"
            "83 c4 18 e9 12 00 00 00 6a 01 8b 45 0c 50 8b 45"
            "08 50 e8 d9 fc ff ff 83 c4 0c 5f 5e 5b c9 c3"))

    def test_wave51_positive_queue_branch_bytes(self):
        # Tail of FUN_0048b350: positive queue count enters this branch only
        # when freeze or field 0x0067d9d6 is nonzero. The network loop is
        # structurally present but both body exits jump to the frame end after
        # queue index zero, so no increment edge is reachable.
        self.assert_bytes_at_va(0x00493E00, bytes.fromhex(
            "e8 eb d8 fe ff 85 c0 0f 8e 96 01 00 00 0f bf 05"
            "0a d4 66 00 85 c0 0f 85 0f 00 00 00 0f bf 05 d6"
            "d9 67 00 85 c0 0f 84 6e 01 00 00 e8 30 39 ff ff"
            "83 3d ee b2 57 00 00 0f 84 57 01 00 00 c7 85 80"
            "f8 ff ff 00 00 00 00 e9 06 00 00 00 ff 85 80 f8"
            "ff ff 83 bd 80 f8 ff ff 04 0f 8d 13 00 00 00 8b"
            "85 80 f8 ff ff c6 84 05 24 f8 ff ff 00 e9 da ff"
            "ff ff e8 79 d8 fe ff 89 85 ac f8 ff ff c7 85 80"
            "f8 ff ff 00 00 00 00 e9 06 00 00 00 ff 85 80 f8"
            "ff ff 8b 85 80 f8 ff ff 39 85 ac f8 ff ff 0f 8e"
            "f0 00 00 00 8b 85 80 f8 ff ff 8a 80 e0 10 65 00"
            "25 ff 00 00 00 8b c8 c1 e0 09 03 c1 03 c1 8d 04"
            "40 8b 0d a8 8b 63 00 0f bf 44 08 24 8a 84 05 24"
            "f8 ff ff 25 ff 00 00 00 85 c0 0f 85 aa 00 00 00"
            "8b 85 80 f8 ff ff 8a 80 e0 10 65 00 25 ff 00 00"
            "00 8b c8 c1 e0 09 03 c1 03 c1 8d 04 40 8b 0d a8"
            "8b 63 00 0f bf 44 08 24 50 e8 e2 fc 09 00 83 c4"
            "04 6a 01 8b 85 80 f8 ff ff 8a 80 e0 10 65 00 25"
            "ff 00 00 00 8b c8 c1 e0 09 03 c1 03 c1 8d 04 40"
            "8b 0d a8 8b 63 00 8a 44 08 26 25 ff 00 00 00 50"
            "8b 85 80 f8 ff ff 8a 80 e0 10 65 00 25 ff 00 00"
            "00 8b c8 c1 e0 09 03 c1 03 c1 8d 04 40 8b 0d a8"
            "8b 63 00 0f bf 44 08 24 50 e8 92 f3 07 00 83 c4"
            "0c 8b 85 80 f8 ff ff 8a 80 e0 10 65 00 25 ff 00"
            "00 00 c6 84 05 24 f8 ff ff 01 e9 82 00 00 00 e9"
            "f8 fe ff ff e8 f7 d7 fe ff"))
        # Queue byte zero supplies the car index. The duplicate-test index is
        # signed car word +0x24, while the final seen-write index is the raw
        # queue byte; the local seen array is only four bytes.
        self.assert_bytes_at_va(0x00493EA4, bytes.fromhex(
            "8b 85 80 f8 ff ff 8a 80 e0 10 65 00 25 ff 00 00 00"
            "8b c8 c1 e0 09 03 c1 03 c1 8d 04 40"
            "8b 0d a8 8b 63 00 0f bf 44 08 24"))
        self.assert_bytes_at_va(0x00493F71, bytes.fromhex(
            "8b 85 80 f8 ff ff 8a 80 e0 10 65 00 25 ff 00 00 00"
            "c6 84 05 24 f8 ff ff 01 e9 82 00 00 00"
            "e9 f8 fe ff ff e8 f7 d7 fe ff"))

    def test_wave54_event_queue_count_bytes(self):
        # FUN_00528050 is the exact dword count read for the event queue whose
        # triplets are appended by FUN_00528070 at 0x0066d270. The zero-time
        # jump only reaches the epilogue.
        self.assert_bytes_at_va(0x00528050, bytes.fromhex(
            "55 8b ec 53 56 57 a1 a8 d3 66 00 e9 00 00 00 00"
            "5f 5e 5b c9 c3"))

    def test_wave55_event_queue_sync_bytes(self):
        # Complete real bytes of FUN_005272f0, excluding the padding byte at
        # 0x005274af. The helper reads the event-queue count through
        # FUN_00528050, requires nonzero count and freeze word, exits when
        # either screen-callback copy is 0x00513da0, filters 12-byte event
        # triplets by signed car player word +0x24, sends nonempty per-player
        # payloads as (0x3c,0,0xfd,0,payload,size), then restores UI record 0,
        # clears dword 0x0066d3ac and calls FUN_005274b0.
        self.assert_bytes_at_va(0x005272F0, bytes.fromhex(
            "558bec81ec24020000535657e84f0d00008945fc837dfc000f840f0000000fbf"
            "050ad4660085c00f8505000000e988010000813d005f6900a03d51000f841000"
            "0000813de0ab5800a03d51000f8505000000e963010000833deeb25700000f84"
            "3d010000833de6b25700000f8530010000c745f801000000e903000000ff45f8"
            "8b45f83905eab257000f8e12010000c785e0fdffff00000000c745f00c000000"
            "8d85e5fdffff8945f4c785dcfdffff000000008a45fc8885e4fdffffc785e0fd"
            "ffff00000000e906000000ff85e0fdffff33c08a85e4fdffff3b85e0fdffff0f"
            "8e620000008b85e0fdffff8d04408b048570d266008bc8c1e00903c103c18d04"
            "408b0da88b63000fbf4408243b45f80f852d0000008b45f0508b85e0fdffff8d"
            "04408d048570d26600508b45f450e8bf27010083c40c8b45f00145f4ff85dcfd"
            "ffffe984ffffff68401166008b45f450e84927010083c4086840116600e84e27"
            "010083c404400145f483bddcfdffff000f84260000008b45f48d8de4fdffff2b"
            "c1508d85e4fdffff506a0068fd0000006a006a3ce8b7f7fdff83c418e9dcfeff"
            "ff6a00e8580dfdff83c404c705acd3660000000000e8060000005f5e5bc9c3"))
        # The count copied into each payload is only the low byte of the dword
        # count; the scan comparison zero-extends that byte before comparing
        # with the ascending event index.
        self.assert_bytes_at_va(0x005273A3, bytes.fromhex(
            "8a 45 fc 88 85 e4 fd ff ff"))
        self.assert_bytes_at_va(0x005273C1, bytes.fromhex(
            "33 c0 8a 85 e4 fd ff ff 3b 85 e0 fd ff ff"))

    def test_wave57_zero_count_prerequisite_bytes(self):
        # FUN_00520e50 returns dword 0x0066e50c, the count for the 16-byte
        # command triplets at 0x0066dea0. Its zero-displacement jump only
        # reaches the epilogue.
        self.assert_bytes_at_va(0x00520E50, bytes.fromhex(
            "55 8b ec 53 56 57 a1 0c e5 66 00 e9 00 00 00 00"
            "5f 5e 5b c9 c3"))
        # FUN_00518580 marks the race control strip busy and clears the
        # deferred redraw dword used by FUN_004823f0/FUN_005185a0.
        self.assert_bytes_at_va(0x00518580, bytes.fromhex(
            "55 8b ec 53 56 57 c7 05 08 11 65 00 01 00 00 00"
            "c7 05 a8 d1 66 00 00 00 00 00 5f 5e 5b c9 c3"))

    def test_wave124_commentary_dispatcher_bytes(self):
        # Complete 3066-byte body of FUN_004b4010. The dispatcher covers
        # commentary types 0x33 through 0x4e, mutating cyclic selector state
        # 0x00719388..0x007193a8, composing speech fragments, then applying
        # the network-forward and speech-restart tail.
        self.assert_bytes_at_va(0x004B4010, bytes.fromhex(
            "558bec81ec98000000535657f6450c010f8512000000833dec917100000f8405000000e909240000c60560b26100008b"
            "45088945dce935220000837d14000f8d05000000e9e82300008b45108945d8e9f5000000e84f5b080003c0b9ff7f0000"
            "99f7f985c00f8503000000ff4510e934010000e8305b0800c1e002b9ff7f000099f7f98945fc837dfc030f8d0b000000"
            "8b45fc014510e907000000c745100f000000e900010000e8fc5a08008d04c0b9ff7f000099f7f98945fc837dfc040f8d"
            "0b0000008b45fc014510e91f000000837dfc080f8d0e0000008b45fc83c017894510e907000000c7451017000000e9b4"
            "000000e8b05a08008d0440b9ff7f000099f7f9014510e99c000000e8985a08008d0480b9ff7f000099f7f98945fc837d"
            "fc040f8d0b0000008b45fc014510e907000000c7451027000000e968000000e963000000e95e000000ff4dd8837dd81f"
            "0f87510000008b45d88a8097414b0025ff000000ff24857b414b0064404b0064404b0083404b00b7404b0003414b001b"
            "414b004f414b0000060106020606060606030606060604060606060606060606060606060606058b45108945d4e99703"
            "00006a008b451450e88322000083c4086a016a018b451050e8a324000083c40c6a018b451850e8053d000083c4086a02"
            "6a018b451050e88524000083c40ce9110400006a008b451450e84222000083c4086a006a018b451050e86224000083c4"
            "0ce9ee0300006a008b451450e81f22000083c4086a006a018b451050e83f24000083c40c6a018b451850e8613b000083"
            "c408e9bd0300006a008b451450e8ee21000083c4086a018b451850e8403b000083c408e99c030000e9c42100006a008b"
            "451450e8e822000083c4086a006a018b451050e8e823000083c40ce9740300006a008b451450e8c522000083c4086a00"
            "6a018b45104850e8c423000083c40c6a018b451850e8a622000083c4086a006a018b451050e8a623000083c40ce93203"
            "00006a008b452050e81323000083c4086a006a018b451050e88323000083c40ce90f030000e9372100006a008b451450"
            "e83b21000083c4086a018b451850e88d3a000083c4086a006a018b451050e84d23000083c40ce9d90200006a008b4514"
            "50e80a21000083c4086a018b451850e8fc20000083c4086a018b451c50e87e21000083c4086a006a018b451050e80e23"
            "000083c40ce99a0200006a008b451450e8cb20000083c4086a018b452050e86d22000083c4086a006a018b451050e8dd"
            "22000083c40ce9690200006a008b451450e89a20000083c4086a018b451850e88c20000083c4086a018b451c50e87e20"
            "000083c4086a006a018b451050e89e22000083c40ce92a0200006a008b451450e87b21000083c4086a018b451850e86d"
            "21000083c4086a018b451c50e85f21000083c4086a006a016a0ee86122000083c40ce9ed0100006a016a008b451050e8"
            "4c22000083c40c6a018b451c50e8be21000083c4086a018b451450e80020000083c4086a026a018b451050e820220000"
            "83c40c6a018b451850e8823a000083c4086a036a018b451050e80222000083c40ce98e0100006a008b451450e8bf1f00"
            "0083c4086a018b451850e84120000083c4086a006a018b451050e8d121000083c40ce95d0100006a006a008b451050e8"
            "bc21000083c40c6a018b45204050e82d21000083c408e9390100006a006a008b451050e89821000083c40ce924010000"
            "6a016a008b451050e88321000083c40c6a018b452050e8f520000083c4086a026a018b451050e86521000083c40c6a01"
            "8b451850e8273c000083c408e9e30000006a008b451450e8141f000083c4086a006a018b451050e83421000083c40ce9"
            "c0000000e9bb000000ff4dd4837dd4280f87ae0000008b45d4ff248570454b00c2414b0003424b0026424b0057424b00"
            "7d424b00a0424b00e2424b0014464b000a434b000a434b003b434b003b434b007a434b00ab434b00ea434b0027444b00"
            "03424b0003424b0078424b0014464b0014464b007a434b0086444b0014464b0014464b0014464b00b7444b00db444b00"
            "05434b000a434b0014464b00f0444b00e2424b00e2424b007d424b0003424b00e2424b0014464b00e2424b0031454b00"
            "03424b00e9ee1c0000837d14000f8d05000000e9191e0000a188937100894510ff0588937100833d88937100050f8e0a"
            "000000c70588937100010000008b45108945d0e94b0000006a008b451850e80d1f000083c4086a006a018b451050e82d"
            "21000083c40ce9370000006a008b451450e8ca1d000083c4086a006a018b451050e80a21000083c40ce914000000e90f"
            "000000837dd0030f84abffffffe9c9ffffffe9501c0000837d14000f8d05000000e97b1d0000a18c937100894510ff05"
            "8c937100833d8c937100050f8e0a000000c7058c937100020000008b45108945cce9760000006a008b451850e86f1e00"
            "0083c4086a018b451450e8d11d000083c4086a018b451050e8b326000083c408e9600000006a008b451850e8401e0000"
            "83c4086a018b451050e89226000083c408e93f0000006a008b451450e8ff1c000083c4086a018b451050e87126000083"
            "c408e91e000000e919000000837dcc040f8480ffffff837dcc050f84a5ffffffe9c1ffffffe97d1b0000837d14000f8d"
            "05000000e9a81c0000a190937100894510ff0590937100833d90937100050f8e0a000000c70590937100010000006a00"
            "8b451050e89726000083c408e9361b0000837d14000f8d05000000e9611c0000a194937100894510ff0594937100833d"
            "94937100060f8e0a000000c70594937100010000008b45108945c8e93d0000006a008b451450e8351c000083c4086a00"
            "6a018b451050e8b521000083c40ce93d0000006a006a008b451050e8a021000083c40ce928000000e923000000837dc8"
            "010f84b9ffffff837dc8040f8cd2ffffff837dc8050f8ea5ffffffe9c3ffffffe9921a0000837d14000f8d05000000e9"
            "bd1b0000a198937100894510ff0598937100833d989371000c0f8e0a000000c70598937100070000006a008b451450e8"
            "9c1b000083c4086a006a018b451050e81c21000083c40ce93b1a0000837d14000f8d05000000e9661b0000a19c937100"
            "894510ff059c937100833d9c937100090f8e0a000000c7059c937100010000008b45108945c4e9800000006a008b4510"
            "50e8ea21000083c4086a018b451450e82c1b000083c4086a016a01e8d021000083c408e97f0000006a008b451050e8bd"
            "21000083c4086a018b451450e8ff1a000083c4086a016a03e8a321000083c408e9520000006a008b451450e8e01a0000"
            "83c4086a018b451050e88221000083c408e931000000e92c000000836dc404837dc4040f87ccffffff8b45c4ff2485a3"
            "494b000b494b000b494b0038494b0065494b0038494b00e94b190000837d14000f8d05000000e9761a0000a1a0937100"
            "894510ff05a0937100833da0937100070f8e0a000000c705a0937100010000008b45108945c0e9930000006a008b4510"
            "50e88a21000083c4086a018b451450e83c1a000083c4086a016a01e8e020000083c408e9910000006a008b451450e81d"
            "1a000083c4086a016a01e8c120000083c4086a018b451050e84321000083c408e9640000006a008b451050e830210000"
            "83c408e9510000006a008b451450e8dd19000083c4086a018b451050e80f21000083c408e930000000e92b000000ff4d"
            "c0837dc0040f87cdffffff8b45c0ff2485a54a4b00fb494b00fb494b00284a4b00554a4b00554a4b00e949180000837d"
            "14000f8d05000000e974190000a1a4937100894510ff05a4937100833da4937100050f8e0a000000c705a49371000100"
            "00008b45108945bce9860000006a006a008b451050e81621000083c40c6a018b451450e83819000083c4086a016a01e8"
            "dc1f000083c408e97a0000006a008b451450e81919000083c4086a016a01e8bd1f000083c4086a006a018b451050e8cd"
            "20000083c40ce94b0000006a008b451450e8ea18000083c4086a006a018b451050e8aa20000083c40ce928000000e923"
            "000000837dbc010f8470ffffff837dbc020f8495ffffff837dbc040f845cffffffe9b5ffffffe95c170000837d14000f"
            "8d05000000e987180000837d18000f8d05000000e978180000a1a8937100894510ff05a8937100833da8937100090f8e"
            "0a000000c705a8937100010000008b45108945b8e9a30000006a008b451450e84c18000083c4086a018b"))

    def test_wave126_speech_path_build_bytes(self):
        # Complete 132-byte body of FUN_004b3f80. The normal lane deliberately
        # truncates the configured base path at byte three before appending
        # gpm2\spchexc\; alternate byte 0x007191f0 selects spchexc\ directly.
        self.assert_bytes_at_va(0x004B3F80, bytes.fromhex(
            "558bec83ec645356570fbe05f091710083f8010f851a00000068d89471008d459c50e8e75b080083c408c645a400e926"
            "00000068085071008d459c50e8cd5b080083c408c6459f0068e49471008d459c50e8d65b080083c4088b4508508d459c"
            "50e8c65b080083c4088d459c5068e0af5c00e8975b080083c408e9000000005f5e5bc9c3"))

    def test_wave127_speech_wave_append_bytes(self):
        # Complete 353-byte body of FUN_004b3280. Only the path argument is
        # consumed; the first and third call arguments are dead lanes. The
        # helper appends one wave chunk at the accumulated offset and patches
        # primary-header size fields according to byte 0x005cafd4.
        self.assert_bytes_at_va(0x004B3280, bytes.fromhex(
            "558bec83ec04535657813d34b26100007102000f8f0d000000833d34b26100010f8d0700000032c0e92f0100006a008b"
            "450c50ff151c0672008945fc837dfcff0f850700000032c0e90f0100006a38a134b2610005e0b05c00508b45fc50ff15"
            "18067200a134b2610005e0b05c00a380315f00a180315f008b402ca34cb26100813d4cb26100007102000f8f0d000000"
            "833d4cb26100010f8d0d000000a180315f008b4028a34cb26100813d4cb26100007102000f8f0d000000833d4cb26100"
            "010f8d110000008b45fc50ff15e005720032c0e9840000000fbe05d4af5c0085c00f852f000000a14cb261008b0ddcb0"
            "5c00014104a14cb261008b0ddcb05c0001412ca14cb261008b0ddcb05c00014134e90e000000a14cb261008b0ddcb05c"
            "00014128a14cb2610050a134b2610005e0b05c00508b45fc50ff15180672008b45fc50ff15e00572008b0d4cb2610001"
            "0d34b26100b001e9000000005f5e5bc9c3"))

    def test_wave128_speech_wave_build_bytes(self):
        # Complete 761-byte body of FUN_004b2f80. It parses bang-delimited
        # wave fragment names, builds spchexc paths for speech tokens, reads
        # the first wave header/data, appends later fragments through
        # FUN_004b3280, averages the accumulated wave with the 0x005f3190
        # mixing bytes, appends literal fade.wav, and stores the unsigned
        # duration quotient at 0x0061b248.
        self.assert_bytes_at_va(0x004B2F80, bytes.fromhex(
            "558bec81ec000200005356578b450c508d85f0feffff50e8f26b080083c4088b450c508d8508feffff50e8df6b080083"
            "c4086a218d8508feffff50e8da6b080083c4088945f0837df0000f840d0000008b45f0c600008b45f0408945f48d8508"
            "feffff50e8970f000083c4046a0068e0af5c00ff151c067200898504feffff83bd04feffffff0f850700000032c0e961"
            "0200006a3868e0b05c008b8504feffff50ff1518067200c705dcb05c00e0b05c00a1dcb05c008b402ca34cb26100c605"
            "d4af5c0000813d4cb26100007102000f8f0d000000833d4cb26100010f8d14000000c605d4af5c0001a1dcb05c008b40"
            "28a34cb26100a1dcb05c008b4004a334b26100813d4cb26100007102000f8f0d000000833d4cb26100010f8d14000000"
            "8b8504feffff50ff15e005720032c0e9c0010000a14cb2610050b8e0b05c0083c038508b8504feffff50ff1518067200"
            "8b8504feffff50ff15e0057200837df4000f84c8000000c785ecfeffff0000000083bdecfeffff000f85b10000006a21"
            "8b45f450e8916a080083c40889450c837d0c000f84870000008b450c0fbe0085c00f84790000008b45f4508d8508feff"
            "ff50e8576a080083c4086a218d8508feffff50e8526a080083c4088945f0837df0000f84060000008b45f0c600008b45"
            "f0408945f48d8508feffff50e80f0e000083c4048b45105068e0af5c008b450850e8fa00000083c40c0fbec085c00f85"
            "0700000032c0e9d9000000e90a000000c785ecfeffff01000000e942ffffff813d34b26100007102000f8f0d00000083"
            "3d34b26100010f8d0700000032c0e9a1000000c745f8e0b05c008345f838c745fc90315f00c78500feffff00000000e9"
            "06000000ff8500feffffa134b26100398500feffff0f8d310000008b45fc8a0025ff0000008b4df88a0981e1ff000000"
            "03c18945ecc16dec018a45ec8b4df88801ff45f8ff45fce9b8ffffff8b45105068d89371008b450850e83200000083c4"
            "0ca134b261008d8480e8feffff03c0b9112b00002bd2f7f1a348b26100b001e9000000005f5e5bc9c3"))

    def test_wave168_network_reset_cleanup_bytes(self):
        self.assert_bytes_at_va(0x00509f70, bytes.fromhex("558bec535657833decb97100000f8405000000e808dfffff68007f0000e8befeffff83c4045f5e5bc9c3"))

    def test_wave170_network_message_worker_refresh_bytes(self):
        self.assert_bytes_at_va(0x0050abc0, bytes.fromhex("558bec535657833deeb25700000f8441000000833de6b25700000f8505000000e92f000000813d005f690000c452000f8410000000813d005f6900501248000f850a000000e816000000e905000000e85c0000005f5e5bc9c3"))

    def test_wave171_network_message_worker_callback_bytes(self):
        self.assert_bytes_at_va(0x0050ad10, bytes.fromhex("558bec535657e855ffffffc705f8b97100010000000fbe05f08e6e0083f80a0f8515000000813df0e66b0090e651000f8505000000e91c0000006a01e83f8f020083c40468027f0000e8f2f0ffff83c404e8aafdffff5f5e5bc9c21000"))

    def test_wave172_network_noop_a_bytes(self):
        self.assert_bytes_at_va(0x005072c0, bytes.fromhex("558bec5356575f5e5bc9c3"))

    def test_wave172_network_constant_byte_one_bytes(self):
        self.assert_bytes_at_va(0x00509940, bytes.fromhex("558bec535657b001e9000000005f5e5bc9c3"))

    def test_wave172_network_noop_b_bytes(self):
        self.assert_bytes_at_va(0x00509960, bytes.fromhex("558bec5356575f5e5bc9c3"))

    def test_wave172_network_noop_c_bytes(self):
        self.assert_bytes_at_va(0x00509d40, bytes.fromhex("558bec5356575f5e5bc9c3"))

    def test_wave172_network_queue_byte_append_bytes(self):
        self.assert_bytes_at_va(0x00509370, bytes.fromhex("558bec5356578a45088b0da8db55008801ff05a8db5500fe05feb257005f5e5bc9c3"))

    def test_wave172_network_tenths_state_bytes(self):
        self.assert_bytes_at_va(0x005094c0, bytes.fromhex("558bec535657b90a0000008b450899f7f9a3c8b35700b90a0000008b450c99f7f9a3ccdb55005f5e5bc9c3"))

    def test_wave172_network_busy_gate_zero_bytes(self):
        self.assert_bytes_at_va(0x00507bf0, bytes.fromhex("558bec83ec04535657894dfc833d00dc5500000f840f000000b8a3fdffffe90c000000e90700000033c0e9000000005f5e5bc9c3"))

    def test_wave173_network_triple_dword_send_bytes(self):
        self.assert_bytes_at_va(0x0050a340, bytes.fromhex("558bec83ec0c535657833deeb25700000f842a0000008b450c8945f48b45108945f88b45148945fc6a0c8d45f4506a008b4508506a006a60e8c3c8ffff83c4185f5e5bc9c3"))

    def test_wave174_network_session_worker_callback_bytes(self):
        self.assert_bytes_at_va(0x0050a690, bytes.fromhex("558bec83ec18535657833deeb25700000f843d00000033c0a037dc660085c00f8424000000c745f87500000068702650008d45e8506a0068fe000000e8bfc4ffff83c410e90a000000e8b2d7ffffe8cd7effff5f5e5bc9c21000"))

    def test_wave175_network_session_connect_gate_bytes(self):
        self.assert_bytes_at_va(0x00509ed0, bytes.fromhex("558bec535657833deeb25700630f840d000000833deeb25700010f8505000000e80b0000005f5e5bc9c3"))

    def test_wave175_network_session_connect_start_bytes(self):
        self.assert_bytes_at_va(0x00509f00, bytes.fromhex("558bec83ec145356578d45f050ff15a808720050ff15d007720068ff00000068e0ac6d0068583b0000a148736f0050ff15a0087200c745ece0ac6d006a006a018b45ec50e877ddffff83c40ca3ecb9710068027f0000e8f5feffff83c404a310dc55005f5e5bc9c3"))

    def test_wave176_network_shutdown_message_bytes(self):
        self.assert_bytes_at_va(0x0050a530, bytes.fromhex("558bec83ec14535657e882c1ffffc70594b2570000000000e8a3a7ffffe83ed9ffff0fbe45088945ece90501000068ff00000068e0ac6d0068643b0000a148736f0050ff15a0087200c745fce0ac6d006a0068305071008b45fc50a12c936e0050e8ca31f4ff83c410e9e800000068ff00000068e0ac6d0068653b0000a148736f0050ff15a0087200c745f8e0ac6d006a0068305071008b45f850a12c936e0050e88a31f4ff83c410e9a800000068ff00000068e0ac6d0068663b0000a148736f0050ff15a0087200c745f4e0ac6d006a0068305071008b45f450a12c936e0050e84a31f4ff83c410e96800000068ff00000068e0ac6d0068603b0000a148736f0050ff15a0087200c745f0e0ac6d006a0068305071008b45f050a12c936e0050e80a31f4ff83c410e928000000e923000000837dec010f8431ffffff837dec020f84e7feffff837dec030f845dffffffe998ffffffe81512f3ff5f5e5bc9c3"))

    def test_wave177_network_flood_queue_prune_bytes(self):
        self.assert_bytes_at_va(0x0050a3d0, bytes.fromhex("558bec81ecb0000000535657833deeb25700000f8417000000833deeb25700020f8505000000e805b60200e905000000e921010000a194b25700506838be71008d458450e8abf7020083c40c8d458450e86bf6ffff83c404a194b257008bc8c1e0072bc18945f4c745fcd0ec5300c745ec00000000e903000000ff45eca194b257003945ec0f8da20000008b45fc8a400425ff0000008945f88b45fc83c0058945f08b45fc83c0178945e8837df8020f853f0000008b45f08b400250e8dfb3020083c40485c00f851f0000008b45f0837802330f850d0000008b45e8837802660f8405000000e9090000008345fc7fe9300000008b45f483e87f508b45fc83c07f508b45fc50e819f7020083c40cff0d94b257000f890a000000c70594b2570000000000836df47fe94dffffffa194b25700506848be71008d8550ffffff50e8b0f6020083c40c8d8550ffffff50e86df5ffff83c4045f5e5bc9c3"))

    def test_wave178_network_flood_queue_refresh_bytes(self):
        self.assert_bytes_at_va(0x0050a390, bytes.fromhex("558bec535657833deeb25700000f841c000000833deeb25700020f850a000000e84bb60200e905000000e8110000005f5e5bc9c3"))

    def test_wave179_network_diagnostic_message_bytes(self):
        self.assert_bytes_at_va(0x00509a90, bytes.fromhex("558bec83ec045356578b4508506a006880010000a1d6b2570050ff15840772008945fc6a008b45fc506886010000a1d6b2570050ff15840772005f5e5bc9c3"))

    def test_wave179_network_diagnostic_message_mirror_bytes(self):
        self.assert_bytes_at_va(0x00509ad0, bytes.fromhex("558bec83ec045356578b4508506a006880010000a1d6b2570050ff15840772008945fc6a008b45fc506886010000a1d6b2570050ff15840772005f5e5bc9c3"))

    def test_wave180_network_queue_bytes_append_bytes(self):
        self.assert_bytes_at_va(0x005093a0, bytes.fromhex("558bec83ec04535657c745fc00000000e903000000ff45fc8b45083945fc0f83160000008b450c8a0050e8a1ffffff83c404ff450ce9dbffffff5f5e5bc9c3"))

    def test_wave181_network_baton_result_bytes(self):
        self.assert_bytes_at_va(0x005092d0, bytes.fromhex("558bec83ec08535657c645fc008a450850e8aaf1ffff83c4048845fc0fbe45088945f8e94e0000000fbe45fc83f8010f852a00000068f8bc7100e88107000083c404c605fae7540000c60554d2660000c705ccb3570000000000e90d0000006804bd7100e85707000083c404e91e000000e919000000837df8010f84a8ffffff837df8070f849effffffe9000000008a45fce900000000"))

    def test_wave182_network_timeout_monitor_bytes(self):
        self.assert_bytes_at_va(0x005093e0, bytes.fromhex("558bec83ec04535657a1ccdb55008945fc833d98b97100000f8e6b000000ff0598b97100813d98b97100d30000000f8e2b000000833de6b25700000f850f0000006a03e80811000083c404e90a0000006a01e8f910000083c404e974000000833d9cb97100000f8e1d000000ff059cb97100833d9cb97100330f8e0a0000006a02e8ca10000083c4040fbe05fae7540085c00f8505000000e936000000833de6b25700000f8508000000a1c8b357008945fcff05ccb357008b45fc3905ccb357000f8e0c0000006a006a01e8b0fbffff83c4085f5e5bc9c3"))

    def test_wave183_network_zero_shutdown_bytes(self):
        self.assert_bytes_at_va(0x00508000, bytes.fromhex("558bec535657837d08000f850f000000e87bfeffffe886ccffffe88138f3ff5f5e5bc9c3"))

    def test_wave183_network_cleanup_pair_bytes(self):
        self.assert_bytes_at_va(0x005080b0, bytes.fromhex("558bec535657e885080300e8700603005f5e5bc9c3"))

    def test_wave184_network_message_route_bytes(self):
        self.assert_bytes_at_va(0x00508fc0, bytes.fromhex("558bec535657833deeb25700630f840d000000833deeb25700010f85510000008a4508a2a0b457008b4510508b450c50b8a0b457004050e8e60b030083c40c837d14000f84140000008b451040506a06e84b00000083c408e90f0000008b451040506a05e83700000083c408e91d0000008b4510508b450c506a0068fe0000006a008b450850e8f5dbffff83c4185f5e5bc9c3"))

    def test_wave185_network_type_range_check_bytes(self):
        self.assert_bytes_at_va(0x00507600, bytes.fromhex("558bec83ec045356578b45088945fce91600000033c0e928000000b801000000e91e000000e919000000837dfc080f8ce7ffffff837dfc0a0f8ed6ffffffe9d8ffffff"))

    def test_wave186_network_join_reset_bytes(self):
        self.assert_bytes_at_va(0x00509c50, bytes.fromhex("558bec83ec24535657a1c0b257008945f8c6058cb9710001c70578b9710001000000e859e4ffffc705ccd5550001000000c7059cd6550000000000a1cab257008945fc8b0da4b97100e842080300c745dc507650006a008b45dc508b45f8506a6d6a00ff1508087200a3a8b971006a00a1a0b97100506a008b45fc8b806608000050e81908030083c4108945f4a1a8b9710050ff157c087200c6058cb9710000c60514d4550000c70578b9710000000000a138dc55008945e26a008d45e050ff15f6b2570083c408e8536df4ffc705000a690010000000c705c0736900030000005f5e5bc9c3"))

    def test_wave187_network_packet_forward_bytes(self):
        self.assert_bytes_at_va(0x00509d50, bytes.fromhex("558bec83ec6c535657833deeb25700630f840d000000833deeb25700010f856a00000068f0d36d006828be71008d459c50e83efe020083c40c6a008d459c50ff150c0672008945946a048d4510508b459450ff15100672008b4518508b4514508b459450ff15100672008b459450ff15e00572008b450c508d459c508b450850e8cbcaffff83c40ce9670000008b451883c00450e817fe020083c404894598837d98000f844b0000008b45108b4d9889018b4518508b4514508b459883c00450e8cdfd020083c40c834518048b4518508b4598506a008b4508506a008b450c50e80bceffff83c4188b459850e853fd020083c4045f5e5bc9c3"))

    def test_wave188_network_timeout_text_callback_bytes(self):
        self.assert_bytes_at_va(0x00507950, bytes.fromhex("558bec83ec08535657894df8c745fc000000006808bb71008b45f850e8fd24030083c40885c00f8522000000fe05d0db550033c0a0d0db550083f8030f8c0c0000006a006a04e8c516000083c4085f5e5bc9c3"))

    def test_wave189_network_inbound_gate_bytes(self):
        self.assert_bytes_at_va(0x00508490, bytes.fromhex("558bec83ec04535657c645fc000fbe0588b9710083f8010f85190000006820bb7100e8d915000083c404e83110000032c0e9bd000000c60588b97100010fbe450883f8040f852e00000033c0a014d4550085c00f851a000000e802100000c60514d4550001c60588b971000032c0e980000000e95d0000000fbe450883f8010f840d0000000fbe450883f8070f8505000000e93e0000000fbe05fae7540085c00f841c000000833d94b25700000f850f00000033c0a014d4550085c00f8413000000e8990f0000c60588b971000032c0e91e0000008a450850e82200000083c4048845fcc60588b97100008a45fce9000000005f5e5bc9c3"))

    def test_wave190_network_dialog_open_once_bytes(self):
        self.assert_bytes_at_va(0x0050a140, bytes.fromhex("558bec83ec08535657a1c0b257008945f8a1c4b257008945fc833d44c75600000f8405000000e9530000008b45085068d0e85400e815fa020083c4088b450c506800b35700e804fa020083c408c70540c75600d0a150006a00a140c7560050a12c936e005068880000008b45fc50ff1578087200c70544c75600000000005f5e5bc9c3"))

    def test_wave191_network_helper44c2b0_forward_bytes(self):
        self.assert_bytes_at_va(0x005081b0, bytes.fromhex("558bec535657e8f540f4ffe94a000000a1e6b25700"))

    def test_wave192_network_queue_command_send_bytes(self):
        self.assert_bytes_at_va(0x00509060, bytes.fromhex("558bec83ec14535657a1cab257008b80660800008945f8833deeb25700630f840d000000833deeb25700010f850c000000c745f001000000e907000000c745f000000000837df0000f840a000000837df8000f8505000000e908020000c605feb2570000c705a8db5500a81e54000fbe45088945ece91c0100008b45f88b4df8ff5054c645fc05a184b97100a310d45500e93f01000068e8bc7100e89009000083c4048b45f88b4df8ff5054c645fc20c70510d4550020dc5500c60590b9710001e8aa0d0000e90a0100008b45f88b4df8ff50546a1268a0b2570068a0b45700e89d0a030083c40ca1a6b2570050a1c8e8540050b8a0b4570083c01250e8800a030083c40ca1a6b2570083c0128845fcc70510d45500a0b45700e9b60000008b45f88b4df8ff5054837d0c630f8511000000c645fc018d45fca310d45500e91a000000c645fc788b450cc1e0038d04408d048005b0e95400a310d45500e9730000008b45f88b4df8ff50548a450c8845fcc70510d45500a0b45700e955000000c645fc018d45fca310d45500e944000000e93f000000ff4dec837dec090f87ddffffff8b45ecff24850d925000da9050002b9150007f915000f6905000c2915000c2915000da905000e0915000e0915000da9050006a00e83401000083c4046a00e82a01000083c4046a00e82001000083c4048b450c50e81401000083c4048a450850e80801000083c404a110d455005033c08a45fc50e82401000083c408a0feb25700a2a81e540068a81e540033d233c98a0dfeb25700e8330f0300"))
        self.assert_bytes_at_va(0x0050920d, bytes.fromhex("da9050002b9150007f915000f6905000c2915000c2915000da905000e0915000e0915000da905000"))

    def test_wave193_network_progress_bar_update_bytes(self):
        self.assert_bytes_at_va(0x005079b0, bytes.fromhex("558bec81ec2c010000535657898dd4feffffa1a8b9710050ff15f0087200898524ffffff8d85dcfeffff50a1a8b9710050ff15d00772008d85ecfeffff508b8524ffffff50ff15280572008b85dcfeffff83c00f8945f08b85e4feffff2b85dcfeffff8b4df003c92bc18945f88b85ecfeffff8d044083c0058945f48b85ecfeffff992bc2c1f8018b4df403c8038decfeffff894dfc8b85d4feffff8b0decdb550039480c0f84160100006a04ff157c057200508d45f0508b8524ffffff50ff15b00772008b85d4feffff8b8dd4feffff8b491039480c0f8f600000008b85d4feffff837810000f8e500000008b85d4feffff83780c000f8e400000008b85d4feffff8b400c0faf45f88b8dd4feffff99f779108945f88b45f03945f80f8c1a0000006a02ff157c057200508d45f0508b8524ffffff50ff15b007720068ff00000068e0ac6d0068833e0000a148736f0050ff15a0087200c785d8feffffe0ac6d008b85d4feffff8b4010508b85d4feffff8b400c508b85d8feffff508d8528ffffff50e88b20030083c4108d8528ffffff50e85820030083c404508d8528ffffff508b45f42b85ecfeffff83e814508b45f0508b8524ffffff50ff151c0572008b8524ffffff50a1a8b9710050ff15d40872008b85d4feffff8b4030a3e4db55008b85d4feffff8b4040a3e8db55008b85d4feffff8b400ca3ecdb55008b85d4feffff8b4038a3f0db55008b85d4feffff8b404ca3f4db55008b85d4feffff8b4010a3f8db55008b85d4feffff0fbe405aa3fcdb55005f5e5bc9c3"))

    def test_wave194_network_player_status_broadcast_bytes(self):
        self.assert_bytes_at_va(0x00506540, bytes.fromhex("558bec81ec98010000535657a1e6b257008bc8c1e00503c103c105009f580083c004506868ba71008d8538ffffff50e85036030083c40c8d8538ffffff50e81d36030083c40489856cfeffff66c78570feffffc7008d8570feffff506a0068c4000000a1dab2570050ff158407720001856cfeffff8d8570feffff508d8538ffffff50e8e435030083c4088b856cfeffffc6840538ffffff00c78568feffff00000000e906000000ff8568feffff8b8568feffff3905eab257000f8e4f0000008b8568feffff3905e6b257000f841c00000033c0a070b97100ba010000008a8d68feffffd3e285c20f841c0000008d8538ffffff506a008b8568feffff506a016a00e8f905000083c414e999ffffff833d68b97100000f84080000006a00ff159c087200833d64b97100000f840a0000006a00e868eafeff83c4045f5e5bc9c3"))

    def test_wave195_network_receive_poll_bytes(self):
        self.assert_bytes_at_va(0x00509970, bytes.fromhex("558bec83ec0c535657a1cab257008b80660800008945f80fbe0588b9710085c00f850a000000837df8000f8505000000e9e500000033c0a0e8b9710085c00f8405000000e9d10000000fbe0590b9710085c00f8e1f000000833d94b25700000f840d000000833d74b97100000f8405000000e900000000833deeb25700630f840d000000833deeb25700010f850c000000c745f401000000e907000000c745f400000000837df4000f84100000000fbe058cb9710083f8010f8505000000e957000000c605e8b97100016a7fba102354008b45f88b4df8ff505c8945fc8b45f8837818000f86240000008b45f88b4018c680102354000033c0a0102354003dab0000000f8505000000e8d2eeffffe85df9ffffc605e8b97100005f5e5bc9c3"))

    def test_wave196_network_file_copy_bytes(self):
        self.assert_bytes_at_va(0x00509fa0, bytes.fromhex("558bec83ec10535657c745fc00ff000068008000008b450850e83efd020083c4088945f0837df0ff0f850c000000e80bfd02008b00e95b010000688001000068028500008b450c50e80ffd020083c40c8945f8e8e6fc02008338110f8519000000688001000068028300008b450c50e8e8fc020083c40c8945f8837df8ff0f850c000000e8b5fc02008b00e9050100008b45f050e8bdfc020083c4043b45fc0f830f0000008b45f050e8a8fc020083c4048945fc8b45fc50e8a3fb020083c4048945f4837df4000f852a000000c745fce02e00008b45fc50e883fb020083c4048945f4837df4000f850a000000b80c000000e99e0000008b45f050e850fc020083c40485c00f855f0000008b45fc508b45f4508b45f050e82efc020083c40c8945fc837dfcff0f850c000000e80dfc02008b00e95d0000008b45fc508b45f4508b45f850e8fbfb020083c40c8945fc837dfcff0f850c000000e8e0fb02008b00e930000000e98dffffff8b45f050e8c5fb020083c4048b45f850e8b9fb020083c4048b45f450e869fa020083c40433c0e9000000005f5e5bc9c3"))

    def test_wave197_network_text_dialog_proc_bytes(self):
        self.assert_bytes_at_va(0x0050a1d0, bytes.fromhex("558bec83ec4c5356578b450c8945b8e90a010000a12c936e00508b450850e83d97ffff83c4086800b357008b450850ff156c0872006a058b450850ff15f4087200b801000000e9180100008b451025ffff00008945b4e91b0000006a008b450850ff1574087200b801000000e9f2000000e912000000817db4030400000f84d8ffffffe900000000e9cf000000e80ef7ffffe9c50000008d45c0508b450850ff15b80872008945bc68701e54008b450850ff15d00772008305701e54000a832d781e5400148305741e540014832d7c1e5400286a008b45bc50ff1594057200681001000068701e540068d0e85400e8ddf8020083c4045068d0e854008b45bc50ff15000872008d45c0508b450850ff15bc087200e943000000e93e000000837db8440f87150000000f845fffffff837db80f0f845fffffffe91f000000817db8100100000f84cafeffff817db8110100000f84f4feffffe90000000033c0e900"))

    def test_wave198_network_flood_queue_resend_bytes(self):
        self.assert_bytes_at_va(0x00509780, bytes.fromhex("558bec81ecdc000000535657833d94b25700010f8d05000000e99901000068b0bd7100e8e802000083c404c745fc00000000c745f4a81e54008b45fc8bc8c1e0072bc105d0ec53008945f88b45f88a00a2feb257008b45f88a40048845f0c745ec00000000e903000000ff45ec33c0a0feb257003b45ec0f8e150000008b45f88a008b4df48801ff45f8ff45f4e9d8ffffff8b45f4c600008a45f050e86fedffff83c4040fbec085c00f85c4000000c745ec00000000e903000000ff45eca194b257002b45fc3b45ec0f8e320000006a7f8b45fc0345ec8bc8c1e0072bc105d0ec5300508b45ec8bc8c1e0072bc105d0ec530050e87b03030083c40ce9baffffff33c02b45fcf7d8290594b257000f890a000000c70594b25700000000000fbe05fae7540083f8010f85190000006a006a01e8a9f7ffff83c40868c4bd7100e8cc01000083c4048b45fc50a194b257005068fcbd71008d458850e8e502030083c4108d458850e8a501000083c404e944000000ff45fca194b257003945fc0f8caefeffffc70594b2570000000000a194b25700506818be71008d8524ffffff50e89f02030083c40c8d8524ffffff50e85c01000083c4045f5e5bc9c3"))

    def test_wave199_network_flood_queue_store_bytes(self):
        self.assert_bytes_at_va(0x005094f0, bytes.fromhex("558bec83ec0c53565733c0a0ac1e540083f8010f841000000033c0a0ac1e540083f8070f8505000000e957020000833d94b25700000f8e59010000c745f8a81e5400c745f400000000e903000000ff45f4a194b257003945f40f8d350100008b45f48bc8c1e0072bc105d0ec53008945fc33c0a0ac1e540083f8030f8505000000e9d700000033c0a0ac1e540083f8060f85710000008b45f48bc8c1e0072bc10fbe80d4ec530083f8060f85520000008b45f48bc8c1e0072bc10fbe80d5ec530033c98a0dad1e54003bc10f85310000006a7f68a81e54008b45f48bc8c1e0072bc105d0ec530050e81706030083c40c6818bd7100e8a604000083c404e983010000e95600000033c0a0ac1e540083f8020f85460000008b45f48bc8c1e0072bc10fbe80d7ec530083f8520f852c0000006a7f68a81e54008b45f48bc8c1e0072bc105d0ec530050e8b705030083c40c6838bd7100e84604000083c40433c0a0feb25700508b45f8508b45fc50e87006030083c40c85c00f8512000000685cbd7100e81904000083c404e9f6000000e9bafeffff6880bd7100e80204000083c404c745f8a81e5400a194b257008bc8c1e0072bc105d0ec53008945fcc745f400000000e903000000ff45f433c0a0feb257003b45f40f8e150000008b45f88a008b4dfc8801ff45f8ff45fce9d8ffffff8b45f8c60000ff0594b25700833d94b25700140f8e580000006890bd7100e88d03000083c404833d94b25700140f8e05000000e8b80c0000833d94b25700630f8e0a000000c70594b257006300000033c0a037dc660085c00f8413000000c60500116600086a016a20e8f290f7ff83c408833d94b257001e0f8e1700000068a0bd7100e82803000083c404c70594b25700000000005f5e5bc9c3"))

    def test_wave200_network_link_transmit_retry_bytes(self):
        self.assert_bytes_at_va(0x00508590, bytes.fromhex("558bec83ec28535657a1cab257008b80660800008945f4c745f00000000033c0a0e4b9710085c00f840700000032c0e9fc020000b8a81e540083c0178945fc33c0a0ac1e540083f8020f853100000033c0a0af1e540083f8030f8521000000e83cf6ffff85c00f85140000008b4dfc837910750f8507000000b001e9b0020000c605e4b9710001c645f8ab8b45f433d28a55f88b4df4ff502468c80000006a01ba102354008b4df4e8231a03008b45f4837818000f860d0000008b45f48b4018c680102354000033c0a0102354003d830000000f847e00000033c0a0102354003dab0000000f850d0000006848bb7100e80b14000083c404ff45f0837df0030f8e40000000685cbb7100e8f113000083c404e82902000085c00f840e000000c605e4b971000032c0e903020000e82e0e0000c605e4b971000032c0e9f0010000e9120000006874bb7100e8b113000083c404e930ffffff33c0a0feb2570050baa81e54008b45f48b4df4ff505868c80000006a02ba102354008b4df4e84f1903008b45f4837818000f860d0000008b45f48b4018c680102354000033c0a0102354003d970000000f845a000000ff45f0837df0030f8e3b0000006888bb7100e83c13000083c404e87401000085c00f840e000000c605e4b971000032c0e94e010000e8790d0000c605e4b971000032c0e93b01000068a0bb7100e80113000083c404e980feffff33c0a0112354000fbe4d083bc10f841200000068b0bb7100e8dc12000083c404e981ffffffc605e4b971000033c0a0ac1e54008945d8e9b8000000e9e200000033c0a0ac1e540083f8040f851c00000068d0070000e89ff7ffff83c404c70574b9710001000000e81d130000833df6b25700000f8470000000b8a81e540083c0058d4ddc8b1089118b50048951048b50088951088b500c89510c668b4010668941108b45de8945eac745de0c000000c645dc01833de6b25700000f850c000000c745e601000000e907000000c745e600000000b8a81e540083c005508d45dc50ff15f6b2570083c408e934000000e92f000000ff4dd8837dd8050f87220000008b45d8ff2485a1885000d287"))

    def test_wave201_network_wait_dialog_proc_bytes(self):
        self.assert_bytes_at_va(0x00507650, bytes.fromhex("558bec83ec785356578b450c894590e9a0020000a12c936e00508b450850e8bdc2ffff83c4088b4514a3a01e54008b451489458ce91601000068ff00000068e0ac6d0068863e0000a148736f0050ff15a0087200c745a4e0ac6d008b45a4508b450850ff156c08720068ff00000068e0ac6d0068f9120000a148736f0050ff15a0087200c745a0e0ac6d008b45a0506a028b450850ff158807720050ff156c087200e9cb00000068ff00000068e0ac6d0068873e0000a148736f0050ff15a0087200c7459ce0ac6d008b459c508b450850ff156c08720068ff00000068e0ac6d0068f9120000a148736f0050ff15a0087200c74598e0ac6d008b4598506a028b450850ff158807720050ff156c087200e95d00000068ff00000068e0ac6d00689f3a0000a148736f0050ff15a0087200c74594e0ac6d008b4594508b450850ff156c087200e928000000e923000000837d8c000f844effffff837d8c010f84d6feffff837d8c020f84a8ffffffe9000000006a0068f0ba7100ff151c0672008945bc837dbcff0f8522000000833dccd55500010f85150000006a006a028b450850ff158807720050ff15f40872008b45bc50ff15e00572006a058b450850ff15f4087200b801000000e92b0100008b451025ffff0000894588e92d000000c70500dc550001000000c705c8d5550001000000e849060000b801000000e9f8000000e914000000e90f000000837d88020f84c9ffffffe900000000e9d3000000e8fc200000e9c90000008d45c0508b450850ff15b80872008945b88d45a8508b450850ff15d00772008b45083905c4d555000f853e0000008345a80a836db0148345ac14836db42868100100008d45a850b8c0d5550083c01450e8d222030083c40450b8c0d5550083c014508b45b850ff15000872008d45c0508b450850ff15bc08720033c0e94f000000e943000000e93e000000837d90440f87150000000f845bffffff837d900f0f845bffffffe91f000000817d90100100000f8434fdffff817d9011010000"))

    def test_wave202_network_game_state_reset_bytes(self):
        self.assert_bytes_at_va(0x0050add0, bytes.fromhex("558bec83ec04535657e892feffff66c705481b650000006a00e85202000083c40466c70508e56600000033c066a108e56600a8080f851000000033c0a037dc660083f8050f840e00000066c70552d266000300e910000000a088d1660025ff00ffff66a352d26600837d08000f841700000033c0a037dc660083f8040f8c07000000c6053711660001833deeb25700000f8405000000e90c0000008b450850e88c74010083c404c605401265000033c0a037dc660083f8040f850900000066c70552d26600010033c0a037dc660083f8050f8405000000e8f448010033c0a037dc66004883f8020f85280000000fbf05481b650085c00f8519000000e90f000000e80ac9f7ff6a00e853e0f9ff83c404e93300000033c0a037dc660083f8050f841000000033c0a037dc660083f8040f850a000000e806d0f7ffe90900000066c7056ad26600000033c0a037dc660083f8010f8517000000c605c6d9670000c60568d266000066c7055c746400ffff33c0a037dc660083f8040f8d3e000000c745fc00000000e903000000ff45fc0fbf056ad266003b45fc0f8e1f0000008b45fc8bc8c1e00903c103c18d04408b0da88b6300c644081600e9ceffffff33c0a056476b00c1e802a8010f848f00000033c0a037dc660083f8040f857f00000033c0a0c6d9670085c00f857000000033c0a056476b00c1e804a8010f851200000033c0a056476b00c1e803a8010f844c000000c60568d2660001fe0d37dc6600e82cb2f7fffe0537dc6600c605c6d967000166c705025d64000000c70594c969000c000000c605401265000166c70562b261000400e8a7e10000e90a000000"))

    def test_wave203_small_state_forwarders_bytes(self):
        self.assert_bytes_at_va(0x00412a40, bytes.fromhex("558bec535657e85586ffff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x004707d0, bytes.fromhex("558bec535657e8c5a8f9ff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x00402aa0, bytes.fromhex("558bec535657c60584507100005f5e5bc9c3"))

    def test_wave204_compiled_out_noop_helpers_bytes(self):
        self.assert_bytes_at_va(0x00407550, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x00409c40, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x00410f40, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x004127a0, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x004148b0, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x00430ce0, bytes.fromhex("558bec5356575f5e5bc9c3"))

    def test_wave205_compiled_out_noop_helpers_bytes(self):
        self.assert_bytes_at_va(0x00431870, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x0043bc70, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x004a1430, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x004a1440, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x004a1840, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x004b3600, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x004b3610, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x004b3640, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x004b3650, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x004b3660, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x004b3ba0, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x004ccce0, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x004ee6c0, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x004f8620, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x004fbcb0, bytes.fromhex("558bec5356575f5e5bc9c3"))

    def test_wave206_compiled_out_noop_helpers_bytes(self):
        self.assert_bytes_at_va(0x00536cd0, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x00537950, bytes.fromhex("558bec5356575f5e5bc9c3"))

    def test_wave207_small_forwarders_bytes(self):
        self.assert_bytes_at_va(0x004757b0, bytes.fromhex("558bec535657e8e558f9ff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x004d71a0, bytes.fromhex("558bec535657e8f53ef3ff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x004e8400, bytes.fromhex("558bec535657e8952cf2ff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x004eea60, bytes.fromhex("558bec535657e8050000005f5e5bc9c3"))

    def test_wave208_small_forwarders_bytes(self):
        self.assert_bytes_at_va(0x004ef280, bytes.fromhex("558bec535657e8050000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004ef350, bytes.fromhex("558bec535657e845bdf1ff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x0050c5f0, bytes.fromhex("558bec535657e8050000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00514a40, bytes.fromhex("558bec535657e9000000005f5e5bc9c3"))

    def test_wave209_ui_small_wrappers_bytes(self):
        self.assert_bytes_at_va(0x004030f0, bytes.fromhex("558bec5356576a0a6860bc6d008b450850e8a06a130083c40c5f5e5bc9c3"))
        self.assert_bytes_at_va(0x004076a0, bytes.fromhex("558bec5356576a03a12c936e0050ff15840872005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004076c0, bytes.fromhex("558bec5356576a018b450c508b450850e82b00000083c40c5f5e5bc9c3"))
        self.assert_bytes_at_va(0x004076e0, bytes.fromhex("558bec5356576a008b450c508b450850e80b00000083c40c5f5e5bc9c3"))
        self.assert_bytes_at_va(0x00407790, bytes.fromhex("558bec5356576a008b450c508b450850e82b00000083c40c5f5e5bc9c3"))
        self.assert_bytes_at_va(0x004077b0, bytes.fromhex("558bec5356576a018b450c508b450850e80b00000083c40c5f5e5bc9c3"))

    def test_wave210_lookup_and_helper_wrappers_bytes(self):
        self.assert_bytes_at_va(0x0040fac0, bytes.fromhex("558bec5356578b45085068385a7100e80c00000083c4085f5e5bc9c3"))
        self.assert_bytes_at_va(0x00411240, bytes.fromhex("558bec5356578b45080fbf04455a617100e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00411290, bytes.fromhex("558bec5356578b45080fbf0445fa617100e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x0042a200, bytes.fromhex("558bec535657e885feffffff05a45c71005f5e5bc9c3"))
        self.assert_bytes_at_va(0x0043cc80, bytes.fromhex("558bec5356576a01e8c372000083c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x00443f30, bytes.fromhex("558bec5356576a00e81300000083c4045f5e5bc9c3"))

    def test_wave211_more_small_wrappers_bytes(self):
        self.assert_bytes_at_va(0x004488d0, bytes.fromhex("558bec5356576a06a12c936e0050ff15840872005f5e5bc9c3"))
        self.assert_bytes_at_va(0x0044b5d0, bytes.fromhex("558bec83ec04535657c745fc050000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x0044d650, bytes.fromhex("558bec81ecbc0b00005356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x0044ead0, bytes.fromhex("558bec5356578b450850e81100000083c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x00450890, bytes.fromhex("558bec5356576a016a15e85100000083c4085f5e5bc9c3"))
        self.assert_bytes_at_va(0x004508b0, bytes.fromhex("558bec5356576a006a15e83100000083c4085f5e5bc9c3"))
        self.assert_bytes_at_va(0x004508d0, bytes.fromhex("558bec535657830dac2f6900016a006a00e80a00000083c4085f5e5bc9c3"))
        self.assert_bytes_at_va(0x00453480, bytes.fromhex("558bec5356576a00e89339fbff83c4045f5e5bc9c3"))

    def test_wave212_stateful_small_wrappers_bytes(self):
        self.assert_bytes_at_va(0x00453950, bytes.fromhex("558bec53565766c705025d64000000e83c77fbff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x00462e60, bytes.fromhex("558bec5356578a4508a2da096900e80d0000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00475710, bytes.fromhex("558bec535657e88559f9ffe90a000000e80b000000"))
        self.assert_bytes_at_va(0x00477e50, bytes.fromhex("558bec53565766c705025d64000000e8ccd8ffffe8e7ecffff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x00481250, bytes.fromhex("558bec5356576a01e81300000083c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x004875a0, bytes.fromhex("558bec535657833df48c6300000f8405000000e8080000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004a3d60, bytes.fromhex("558bec535657c70594c9690001000000e80b0100005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004a3e10, bytes.fromhex("558bec535657e875400600e8100000005f5e5bc9c21000"))

    def test_wave213_media_and_compare_wrappers_bytes(self):
        self.assert_bytes_at_va(0x004ac130, bytes.fromhex("558bec53565768f0d36d00e896da080083c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x004b2dc0, bytes.fromhex("558bec5356576a038b450850e8b56c08005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004b3620, bytes.fromhex("558bec5356576a036a00e857640800e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004b3670, bytes.fromhex("558bec535657a138b2610050e811640800e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004c9de0, bytes.fromhex("558bec5356578b45088b40048b4d0c2b4104e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004d7160, bytes.fromhex("558bec535657e8353ff3ffe92b000000e83bcafdff"))

    def test_wave214_network_packet_receive_bytes(self):
        self.assert_bytes_at_va(0x00508950, bytes.fromhex("558bec83ec4c535657a1cab257008b80660800008945c4c745c800000000c745f400000000c745fc00000000c745c000000000c745ec000000008b45c4ba830000008b4dc4ff502468c80000006a05baa0d655008b4dc4e8b41603008945cc33c0a0a0d655003dab0000000f850d000000ff45ec837dec0a0f8cbcffffff837dcc000f84a400000068d8bb7100e8ae10000083c404c745d400000000c745ec000000008b45c48b40185068a0d655008b45d4051023540050e8d511030083c40c8b45c48b40180345d48945d4837dd4050f8d1e00000068c8000000b8050000002b45d450baa0d655008b4dc4e81f1603008945cc837dd4050f8d0d000000ff45ec837dec0a0f8c98ffffff837dd4050f841200000068f8bb7100e82110000083c404e943050000e9140000006a0568a0d655006810235400e85511030083c40c8b45c4837818000f861d0500000fbe05102354008945c033c0a0112354008945f433c0a0122354008945fc0fbe05132354008945f80fbe05142354008945f0837dc0050f8e04000000836dc005817dc0000500000f8605000000e9cb04000068c80000008b45c050baa0d655008b4dc4e85b1503008945cc837dcc000f84a80000006828bc7100e8740f000083c404c745d400000000c745ec000000008b45c48b40185068a0d655008b45d4051023540050e89b10030083c40c8b45c48b40180345d48945d48b45d43945c00f8e1c00000068c80000008b45c02b45d450baa0d655008b4dc4e8e51403008945cc8b45d43945c00f8e0d000000ff45ec837dec0a0f8c96ffffff8b45d43945c00f84120000006848bc7100e8e30e000083c404e905040000e9160000008b45c05068a0d655006810235400e81510030083c40c8b45c4837818000f860d0000008b45c48b4018c6801023540000c165f4088165fcff0000008b45fc0145f48b45c083c005a290e85300c60591e8530000c60592e85300008a45f8a293e853008a45f0a294e85300837dc0010f8d2d000000c60520c85600a168c80000006a02ba20c856008b4dc4e8c71403006880bc7100e83d0e000083c404e95f030000c745d000000000e903000000ff45d08b45c03945d00f8d170000008b45d08a80102354008b4dd0888195e85300e9daffffff6890e853008b4dc033d283c105e83115030025ffff00008945c88b45c83945f40f842d000000c60520c85600a168c80000006a02ba20c856008b4dc4e8421403006890bc7100e8b80d000083c404e9da020000c60520c85600978a45f0a221c8560068c80000006a02ba20c856008b4dc4e80d1403008b45f08945b4e96d020000833de6b25700000f8422000000c705ccb3570000000000c605fae75400016a006a01e82b03000083c408e97d02000068a0bc7100e8490d000083c404c705ccb3570000000000c605fae7540001833d94b97100000f8ef5000000ff0594b97100833d94b97100050f8ebc000000833d9cb97100000f85af000000c70594b9710000000000c70598b9710000000000c7059cb9710000000000e8e5f0ffff68ff00000068e0ac6d0068633b0000a148736f0050ff15a0087200c745b8e0ac6d006a0068305071008b45b850a12c936e0050e87d49f4ff83c410c70544b97100010000006a646a64e8c706000083c408833de6b25700000f8429000000a0e6b257008845bca04cc969008845bd6a028d45bc506a0068fc0000006a006a72e811deffff83c418e926000000833d94b97100020f8519000000833de6b25700000f850c0000006a006a0ae80602000083c408e81e090000e953010000833de6b25700000f850f000000c7059cb9710001000000e937010000e93201000068acbc7100e8fe0b000083c404bf20dc55008d3595e85300b908000000f3a5e8a40d0000e909010000b890e8530083c01750b890e8530083c00550e808e4ffff83c408e9ea000000837df8630f852800000068bcbc7100e8ac0b000083c404b840dc550083c012506840dc5500e8d6e3ffff83c408e93200000068d4bc7100e8840b000083c4046a78b890e8530083c005508b45f8c1e0038d04408d04800540dc550050e8b10c030083c40ce981000000837dc0780f8e07000000c745c07800000033c0a095e853008945da8b45c0488945deb890e8530083c006508d45d850ff15f6b2570083c408e944000000e93f000000ff4db4837db4090f87320000008b45b4ff2485928f50003d8d5000b18e5000d08e5000888e5000398f5000398f50000e8d5000ba8f5000ba8f5000678e50005f5e5bc9c3"))

    def test_wave215_network_data_send_wrapper_bytes(self):
        self.assert_bytes_at_va(0x00508fc0, bytes.fromhex("558bec535657833deeb25700630f840d000000833deeb25700010f85510000008a4508a2a0b457008b4510508b450c50b8a0b457004050e8e60b030083c40c837d14000f84140000008b451040506a06e84b00000083c408e90f0000008b451040506a05e83700000083c408e91d0000008b4510508b450c506a0068fe0000006a008b450850e8f5dbffff83c4185f5e5bc9c3"))

    def test_wave216_network_join_helpers_bytes(self):
        self.assert_bytes_at_va(0x005094c0, bytes.fromhex("558bec535657b90a0000008b450899f7f9a3c8b35700b90a0000008b450c99f7f9a3ccdb55005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00509c50, bytes.fromhex("558bec83ec24535657a1c0b257008945f8c6058cb9710001c70578b9710001000000e859e4ffffc705ccd5550001000000c7059cd6550000000000a1cab257008945fc8b0da4b97100e842080300c745dc507650006a008b45dc508b45f8506a6d6a00ff1508087200a3a8b971006a00a1a0b97100506a008b45fc8b806608000050e81908030083c4108945f4a1a8b9710050ff157c087200c6058cb9710000c60514d4550000c70578b9710000000000a138dc55008945e26a008d45e050ff15f6b2570083c408e8536df4ffc705000a690010000000c705c0736900030000005f5e5bc9c3"))

    def test_wave217_network_file_send_bytes(self):
        self.assert_bytes_at_va(0x005068a0, bytes.fromhex("558bec81ece4000000535657e9860000008b450c506800e85400e8cf32030083c4086a5c8b450c50e86333030083c4088945fc837dfc000f84170000008b45fc40506820dc5500e8a232030083c408e9110000008b450c506820dc5500e88c32030083c4088b4510a338dc55008b4508a33cdc5500c70574b9710000000000c60514d45500006a006a04e83127000083c408e91b020000e9ab0000006a5c8b450c50e8e932030083c4088945fc837dfc000f8408000000ff45fce9060000008b450c8945fca1e6b2570050b8c0e6540083c034506870ba71008d852cffffff50e83f32030083c4108d852cffffff508b450c50e80836000083c408c60510235400028a4510a211235400a1e6b25700506880ba7100b81023540083c00250e80132030083c40c688000000068102354006a008b4508506a006a17e86102000083c418e96b0100006a108b450c50ff151c067200898524ffffff6a026a008b8524ffffff50ff15140672008945f4a1f6e754008945f8a1f6e7540083c00350e8dd31030083c404898520ffffff83bd20ffffff000f84fd0000006a018d8528ffffff506a008b4508506a006a63e8ef01000083c41868d0070000e83215000083c404c78528ffffff000000008b8520ffffffc600038a45108b8d20ffffff8841016a006a008b8524ffffff50ff15140672008a8528ffffff8b8d20ffffff8841028b45f8508b8520ffffff83c003508b8524ffffff50ff151806720089851cffffff8b851cffffff3945f80f84190000008b8520ffffff8a400225ff0000000c808b8d20ffffff8841028b851cffffff83c003508b8520ffffff506a008b4508506a006a17e83701000083c418ff8528ffffff833df2e75400020f85080000006a14ff15f00572008b851cffffff3945f80f845bffffff8b8520ffffff50e85230030083c4048b8524ffffff50ff15e00572005f5e5bc9c3"))

    def test_wave218_network_table_send_bytes(self):
        self.assert_bytes_at_va(0x00506b60, bytes.fromhex("558bec5356576a008b4510508b450c508b450850e81700000083c4105f5e5bc9c3"))
        self.assert_bytes_at_va(0x00506b90, bytes.fromhex("558bec83ec085356578b4514a3b0d55500c70548d5550000000000c7054cd5550000000000c745f800000000e903000000ff45f8837df8040f8d160000008b45f88d0440c704c564d5550000000000e9ddffffffbf30d555008b7510b906000000f3a5837d14000f850c000000c745fc07000000e90b000000c745fc03000000834d0c0268840000006830d555008b450c508b4508506a018b45fc50e80f00000083c4185f5e5bc9c3"))

    def test_wave219_network_wait_and_shutdown_bytes(self):
        self.assert_bytes_at_va(0x00507f90, bytes.fromhex("558bec83ec04535657833deeb25700630f840d000000833deeb25700010f854100000068027f0000e8931e000083c4048945fcc705b4985400010000008b450850e8baf7020083c404c705b4985400000000008b45fc25ffff000050e85f1e000083c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x00508000, bytes.fromhex("558bec535657837d08000f850f000000e87bfeffffe886ccffffe88138f3ff5f5e5bc9c3"))

    def test_wave220_network_session_small_helpers_bytes(self):
        self.assert_bytes_at_va(0x005040a0, bytes.fromhex("558bec83ec18535657c705d09f5800010000008b4508a3c09f5800c745f8190000008d45e8506a0068fe000000e88e2a000083c40c5f5e5bc9c3"))
        self.assert_bytes_at_va(0x005040e0, bytes.fromhex("558bec83ec14535657833deeb25700000f8434000000833de6b25700000f8522000000c745ee4f000000c745f6000000006a008d45ec50ff15f6b2570083c408e905000000e8060000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00504130, bytes.fromhex("558bec5356576a4f0fbf05e0c76d005068fc000000e81600000083c40c5f5e5bc9c3"))
        self.assert_bytes_at_va(0x00504870, bytes.fromhex("558bec83ec08535657a1e6b257008945f8c645fc035f5e5bc9c3"))
        self.assert_bytes_at_va(0x00504890, bytes.fromhex("558bec83ec04535657c605283d6b0001833deeb25700000f84310000008a45088845fc8a450c8845fd8a45108845fe8a45148845ff6a048d45fc506a0068fe0000006a006a50e86523000083c4185f5e5bc9c3"))
        self.assert_bytes_at_va(0x00504c20, bytes.fromhex("558bec83ec04535657c745fc000000008b45fc8d04808d0480833c4530d45500010f8512000000837dfc050f8d08000000ff45fce9d7ffffff837dfc050f8c0f000000b8ffffffffe90d000000e9080000008b45fce900000000"))
        self.assert_bytes_at_va(0x00504c80, bytes.fromhex("558bec83ec04535657e892ffffff8945fc8b45fce9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00504ca0, bytes.fromhex("558bec535657e8151a0000833deeb25700000f841a0000006a016800c76d006a0068fe0000006a006a12e8711f000083c418c70544b9710000000000b801000000e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00504cf0, bytes.fromhex("558bec535657e8c5190000e8f0ccf0ffe8eb5900006a11a1c0b2570050ff15840872006a01a1c0b2570050ff1584087200833deeb25700020f851b000000833de6b25700000f840e0000006a1ea12c936e0050ff1584087200e862330000c705eeb2570000000000b801000000e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00504d70, bytes.fromhex("558bec53565768c0e65400e810f2ffff83c404e818ffffffe873020000a1cab2570050e8fc4d030083c404b801000000e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00505000, bytes.fromhex("558bec535657a1c4b257005068b0b97100ff15c8077200e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x005051e0, bytes.fromhex("558bec535657833dd2b25700000f840f000000b801000000e90c000000e90700000033c0e900000000"))

    def test_wave221_network_window_helpers_bytes(self):
        self.assert_bytes_at_va(0x00504420, bytes.fromhex("558bec83ec105356578b45088b400a8945f48b45088b40068945fc8b450c8b008945f88b450c8b40108945f0e90a000000e90a000000e905000000e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00505030, bytes.fromhex("558bec5356578b450850b8d0b3570083c00450e8464b030083c408833dd0b35700000f84250000006a016a00a1d0b3570050ff15b40872008b450c50a1d0b3570050ff156c087200e9320000006a00a1c4b25700506a006a006a6468900100006a006a00680000c4008b450c5068d0b971006a00ff15ec087200a3d0b357006a05a1d0b3570050ff15f4087200a1d0b3570050ff15a40872006a036a006a006a006a006affa1d0b3570050ff15f4077200a1d0b35700e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x005050f0, bytes.fromhex("558bec83ec1c535657c745ec0a000000c745f00a000000c745f42c010000c745f8c80000006a00a1c4b25700506a006a008b45f8508b45f4508b45f0508b45ec506800000f00a1ceb257005068b0b971006a00ff15ec087200a3d2b257006a00a1d2b2570050ff15980872008945e86820ba71006a0068000c00006a068b45e850ff15f80772008945fc68ff00000068e0ac6d0068893b0000a148736f0050ff15a0087200c745e4e0ac6d008b45e4506a0168000400006a068b45e850ff15f80772008945fc6a05a1d2b2570050ff15f40872006a01a1dab2570050e8ab490300a1d2b25700e9000000005f5e5bc9c3"))

    def test_wave222_network_mode_small_helpers_bytes(self):
        self.assert_bytes_at_va(0x00505a40, bytes.fromhex("558bec83ec485356578b450c8945b8e92e0000008d45c0508b450850ff15b80872008945bc8d45c0508b450850ff15bc087200e923000000e91e000000e919000000837db8010f840f000000837db80f0f84beffffffe9000000008b4514508b4510508b450c508b450850ff15c0087200e9000000005f5e5bc9c21000"))
        self.assert_bytes_at_va(0x0050b040, bytes.fromhex("558bec83ec04535657833deeb25700000f844f000000833de6b25700000f85420000000fbe052bdb67003b45080f843200000033c066a108e56600a8080f85220000008b45088945fc6a048d45fc506a0068fe0000006a006888000000e89ebbffff83c4188a4508a22bdb67005f5e5bc9c3"))
        self.assert_bytes_at_va(0x0050b0c0, bytes.fromhex("558bec53565766c705025d64000000c70594c969000c00000066c7050ad46600010066c70562b261000400e8e0e000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x0050bca0, bytes.fromhex("558bec535657e87547f7ffe8f0b8f7ff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x0050be40, bytes.fromhex("558bec5356576a028b450850e8fffcffff83c408a398c96900a198c9690066a32cdb67008b4508a394c96900a194c9690066a3f08c63008b45088d044066a3005d6400a194c9690050a198c9690050e88c60f9ff83c40866a3005d64005f5e5bc9c3"))
        self.assert_bytes_at_va(0x0050beb0, bytes.fromhex("558bec83ec04535657e8728cfeffa037dc66008845fcfe0537dc660033c08a45fc83f8050f8c0a000000e821000000e90a0000006a00e8e5eeffff83c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x0050bf00, bytes.fromhex("558bec5356576a006820bf5000e83e61f9ff83c4085f5e5bc9c3"))

    def test_wave223_network_mode_rotation_bytes(self):
        self.assert_bytes_at_va(0x0050bb50, bytes.fromhex("558bec83ec0c535657c745f4000000008b450c8945f8e903000000ff45f4837df4030f8d48000000837d0c020f850c000000c7450c00000000e903000000ff450c8b450c508b450850e83200000083c4088945fc8b45fc89450c8b45fc3945f80f8405000000e905000000e9abffffff8b450ce9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x0050bbd0, bytes.fromhex("558bec83ec10535657c745f4000000000fbf05005d64008945f066c705005d6400ffffe903000000ff45f4837df4030f8d7a0000008b45f403450c8945fc837dfc020f8e04000000836dfc038b4508508b45fc50e8f762f9ff83c4088945f80fbf05005d64003b45f80f843b0000008b45f88bc8c1e00903c103c18d04408b0da88b63008a84081405000025ff00000083f8080f8d110000008b45f066a3005d64008b45fce916000000e979ffffff8b45f066a3005d64008b450ce9000000005f5e5bc9c3"))

    def test_wave224_network_mode_orchestrators_bytes(self):
        self.assert_bytes_at_va(0x0050bab0, bytes.fromhex("558bec535657833d10767100000f8505000000e97a00000033c0a037dc660083f8050f85390000006a006a30e84f7afaff83c4086a00e82545f4ff83c4046a01e81b45f4ff83c404e823beefff6a086820b95000e887bcefff83c408e931000000e88a01000068dc050000e870c4ffff83c404833deeb25700000f8412000000833deeb25700020f8505000000e80e7601005f5e5bc9c3"))
        self.assert_bytes_at_va(0x0050bd90, bytes.fromhex("558bec83ec04535657833deeb25700000f846a000000833de6b25700000f855d000000c745fc00000000e903000000ff45fc8b45fc3905eab257000f8e1f0000008b45fc50e86600000083c404a0005d64008b4dfc888157606400e9cfffffffa1e6b2570066a3f08c63000fbf05f08c630050e83800000083c404e91c00000066a1e0c76d0066a3f08c63000fbf05e0c76d0050e81700000083c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x0050bf20, bytes.fromhex("558bec535657680401000068d0be7100e84b5ef0ff83c408e80300f2ff33c066a108e56600a8080f840a000000e84e000000e905000000e8240e0000c60580507100ff33c066a108e56600a8080f850a000000e868b8f9ffe9130000006a01a12c936e0050ff1598087200e8703c01005f5e5bc9c3"))

    def test_wave225_network_mode_animation_bytes(self):
        self.assert_bytes_at_va(0x0050b920, bytes.fromhex("558bec83ec1c535657c745e800000000c745ecb4010000c745f070010000c745f430010000c745f8f0000000c745fcb0000000ff05fc106600833dfc106600050f8f4c000000a144736f0005204e0000506a1c6a186a7ca1fc1066008b4485e850b8050000002b05fc10660050e82ed8efff83c4186a1c6a186a7ca1fc1066008b4485e850e8f61cf4ff83c410e9ed000000833dfc106600050f8ee00000006a01e89a46f4ff83c40485c00f84c9000000833dfc106600050f8eb7000000833deeb25700000f8412000000833de6b25700000f8405000000e967000000e81ebfefffc745e400000000e903000000ff45e4837de4050f8d32000000a144736f0005204e0000506a1c6a186a7cb8050000002b45e48b4485e8508b45e483c00550e87bd7efff83c418e9c1ffffff6a1c8b45ec83c018506a7c8b45fc50e83f1cf4ff83c410833deeb25700000f8412000000833de6b25700000f8405000000e91200000068bc02000068c0bc5000e84ebcefff83c408e905000000e881beefff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x0050bfa0, bytes.fromhex("558bec83ec08535657e80adc020003c0b9ff7f000099f7f985c00f85c00100000fbf05e0c76d0050e88356f3ff83c4048945f88b45f88bc88d04c08d04410fbf0485423d6b0083f8040f8d130000008b45f88bc88d04c08d044166ff0485423d6b000fbf05e0c76d0050e80157f3ff83c4048945fc8b45fc8bc88d04c08d04410fbf048562d16a0083f8040f8d130000008b45fc8bc88d04c08d044166ff048562d16a000fbf05e0c76d0050e85f56f3ff83c4048945fc8b45fc8bc88d04c08d04410fbf0485f2c46a0083f8040f8d130000008b45fc8bc88d04c08d044166ff0485f2c46a006a000fbf05e0c76d0050e83b57f3ff83c408488945fc8b45fc8bc8c1e0032bc18d04808d04802bc10fbe8036db6a0083f8040f8d180000008b45fc8bc8c1e0032bc18d04808d04802bc1fe8036db6a006a010fbf05e0c76d0050e8eb56f3ff83c408488945fc8b45fc8bc8c1e0032bc18d04808d04802bc10fbe8036db6a0083f8040f8d180000008b45fc8bc8c1e0032bc18d04808d04802bc1fe8036db6a006a020fbf05e0c76d0050e89b56f3ff83c408488945fc837dfc000f8c3a0000008b45fc8bc8c1e0032bc18d04808d04802bc10fbe8036db6a0083f8040f8d180000008b45fc8bc8c1e0032bc18d04808d04802bc1fe8036db6a005f5e5bc9c3"))

    def test_wave226_race_small_helpers_bytes(self):
        self.assert_bytes_at_va(0x0050cbb0, bytes.fromhex("558bec83ec045356578b45088bc8c1e00903c103c18d04408b0da88b63008a84081105000025ff0000008d04408b4d088bd1c1e10903ca03ca8d0c4903c10305a88b630005170500008945fc8b45fcc6400103e8b0cf02008d048003c0b9ff7f000099f7f983c0238b4dfc8841025f5e5bc9c3"))
        self.assert_bytes_at_va(0x005115b0, bytes.fromhex("558bec535657837d10090f841e000000837d10080f8414000000837d100a0f840a000000837d10100f850c00000033c0e91e000000e9190000008b4510508b450c508b450850e805cefbff83c40ce9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00511610, bytes.fromhex("558bec83ec085356578b45088b008945fc8b450c8b008945f88b45fc3945f80f830f000000b801000000e927000000e9220000008b45fc3945f80f860f000000b8ffffffffe90c000000e90700000033c0e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x005120e0, bytes.fromhex("558bec5356576a00e8334defff83c404e8ab4f0100e8a654f7ffe891120100e8bc8affff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x00512230, bytes.fromhex("558bec5356576a00e8e34befff83c404e85b4e0100e85653f7ffe8411101005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00512500, bytes.fromhex("558bec5356576a00e81349efff83c404e88b4b0100e88650f7ffe8710e01005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00513120, bytes.fromhex("558bec83ec045356578b450803c0408945fc837d0c000f8503000000ff45fc33c066a108e56600f6c4010f840c0000008b45fc50e8a7e9ffff83c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x00513170, bytes.fromhex("558bec83ec04535657c745fc00000000e903000000ff45fc8b45fc39050c7671000f8e220000008b45fcc1e0068b4d0839889c2f69000f85080000008b45fce905000000e9ccffffff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x005135d0, bytes.fromhex("558bec5356578b4510508b450c508b450850e81900000083c40ce8a10000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00514450, bytes.fromhex("558bec535657833d78507100200f852b0000006a02e8f6bbf3ff83c40485c00f8519000000c7051076710002000000e84c0b0000c70578507100000000005f5e5bc9c3"))

    def test_wave227_race_screen_helpers_bytes(self):
        self.assert_bytes_at_va(0x005121a0, bytes.fromhex("558bec83ec105356570fbf05005d64008a80808b630025ff0000008945f80fbf05005d64008a8010e5660025ff0000008945fcc745f410000000c745f000000000e903000000ff45f0837df00a0f8d310000008345f4106a0b6a008b45f4506a148b45f08bc88d04c08d0441c1e0032bc1058060640050e8c44befff83c414e9c2ffffff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x00512650, bytes.fromhex("558bec83ec04535657c745fcb6010000813d005f6900501248000f856d0000000fbe05f08e6e0083f80b0f855d0000006a1068870000008b45fc506a23e8beb1f8ff83c41033c0a037dc660083f8020f850f0000006a006800020000e88f01f7ff83c4086a008b45fc506a238b450850e8db12efff83c4106a1268870000008b45fc506a23e8c6aff3ff83c4105f5e5bc9c3"))
        self.assert_bytes_at_va(0x00512f50, bytes.fromhex("558bec83ec04535657c745fc00000000e903000000ff45fc837dfc090f8d3a0000008b45fc408bc88d04c08d0441c1e0032bc10580606400508b45fc8bc88d04c08d0441c1e0032bc1058060640050e8ea6b020083c408e9b9ffffff8b450850b880606400054f05000050e8ce6b020083c40866c705d4db670009000fbf05d4db6700506a00e855f5ffff83c4085f5e5bc9c3"))
        self.assert_bytes_at_va(0x005130a0, bytes.fromhex("558bec5356570fbf05005d64008a80808b630025ff0000000fbf0d005d64008a8910e5660081e1ff0000003bc10f8505000000e9380000000fbf05005d64008a80b05d640025ff0000000fbf0d005d64008d0c898a8448405e640025ff00000005e8030000506a01e823f4ffff83c4085f5e5bc9c3"))

    def test_wave228_race_control_helpers_bytes(self):
        self.assert_bytes_at_va(0x005117d0, bytes.fromhex("558bec83ec14535657c645ec008d45f0506a06e888feffff83c408e903000000fe45ec33c08a45ec83f80d0f8d2f00000033c08a45ec8d048033c98a4dec8a4c0df081e1ff0000008bd18d0c898d0c4a8d0cc92bca88810e166500e9c0ffffff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x00513600, bytes.fromhex("558bec5356578b4508a394c969008b450c508b450850e8b585ffff83c408a398c969008b4508508b450c50e8f0e8f8ff83c408a39cc96900a19cc9690050e8fd62f7ff83c4048b4508a3ccdf54008b450ca3c4df54008b4510a3c0df5400a19cc969008bc8c1e00903c103c18d04408b0da88b63008a84081105000025ff000000a3a4df54005f5e5bc9c3"))
        self.assert_bytes_at_va(0x005144a0, bytes.fromhex("558bec83ec68535657837d08000f84130000006a106a166a7268fb000000e88d93f8ff83c410c605f8d46d000ba19cc9690050e85800000083c4048945988b4598506890bf71008d459c50e8d456020083c40c6a006a7268fb0000008d459c50e89bf4eeff83c410837d08000f84130000006a106a166a7268fb000000e87e91f3ff83c4105f5e5bc9c3"))
        self.assert_bytes_at_va(0x00514f50, bytes.fromhex("558bec83ec30535657c745d005000000c745d400000000c745d801000000c745dc02000000c745e003000000c745e404000000c745e805000000c745ec00000000c745f001000000c745f402000000c745f803000000c745fc040000008b45088b4485d005c41d0000e9000000005f5e5bc9c3"))

    def test_wave229_race_screen_orchestration_bytes(self):
        self.assert_bytes_at_va(0x00512110, bytes.fromhex("558bec83ec04535657e84256f7ffe8cd110100e8184f010068ff00000068e0ac6d0068a7230000a148736f0050ff15a0087200c745fce0ac6d00683022510068a02151006a00680001000068400100008b45fc50e8c739efff83c4186a01e81d3befff83c4046a00e8f345efff83c404a12c936e00506a00e8f35bfeff83c4085f5e5bc9c3"))
        self.assert_bytes_at_va(0x00512260, bytes.fromhex("558bec83ec04535657e8f254f7ffe87d100100e8c84d010068ff00000068e0ac6d006825240000a148736f0050ff15a0087200c745fce0ac6d00680025510068f02251006a00687001000068e20100008b45fc50e87738efff83c4186a01e8cd39efff83c4046a00e8a344efff83c404a12c936e00506a00e8a35afeff83c4085f5e5bc9c3"))
        self.assert_bytes_at_va(0x00512ff0, bytes.fromhex("558bec83ec0453565768ff00000068e0ac6d008b4508054c04000050a148736f0050ff15a0087200c745fce0ac6d00c605f8d46d000b33c0a037dc660083f8020f85290000006a006800020000e8fef7f6ff83c4086a0068b60100006a238b45fc50e84909efff83c410e91a0000006a00688700000068b60100006a238b45fc50e83a03f3ff83c4146a10688700000068b60100006a23e814a6f3ff83c4105f5e5bc9c3"))
        self.assert_bytes_at_va(0x005131c0, bytes.fromhex("558bec5356570fbf050ad4660085c00f85140000000fbf05d6d9670085c00f8505000000e97e000000c70528d8670000000000c7052ce1540000000000c6052adb6700008b45088bc88d04808d04418d04c02bc10fbf80d4156500a8010f840a000000e838320000e93a0000008b4510508b450c508b450850e8c203000083c40ce89ae0efff85c00f84140000006a006890365100e866eef8ff83c408e905000000e8290400005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00513270, bytes.fromhex("558bec83ec04535657833deeb25700000f8464000000833de6b25700000f8552000000c7055887710001000000c745fc00000000e903000000ff45fc8b45fc3905eab257000f8e200000006a018b45fc50e83a8a000083c404508b45fc50e82d00000083c40ce9ceffffffc7055887710000000000e90e0000006a016a006a00e8cbfeffff83c40c5f5e5bc9c3"))

    def test_wave230_race_table_helpers_bytes(self):
        self.assert_bytes_at_va(0x00511a30, bytes.fromhex("558bec83ec08535657c745fc00000000e903000000ff45fc837dfc270f8d410000008b45fcc680d0896700008b45fcc680b05d6400008b45fcc680105e6400008b45fcc680808b6300008b45fcc680201b6500008b45fcc68010e5660000e9b2ffffffc745fc00000000e903000000ff45fc837dfc0a0f8d41000000c745f800000000e903000000ff45f8817df8970000000f8d200000008b45fc8bc88d04c08d0441c1e0032bc18b4df8c684088060640000e9d0ffffffe9b2ffffff66c705d4db670009005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00511c50, bytes.fromhex("558bec83ec0c5356570fbf05005d64008a80808b630025ff0000008945f80fbf05005d64008a8010e5660025ff0000008945fc0fbf05005d640005b05d64008945f40fbf05d4db670085c00f8e1900000066ff0dd4db67000fbf05d4db6700506a00e87908000083c4088b45f83945fc0f8505000000e96f0000008b45f48b00403b45fc0f84160000008b45f48338090f850f000000837dfc000f8505000000e9450000008b45f4ff008b45f483380a0f85090000008b45f4c700000000000fbf05005d64008d04808b4df48b098a8441405e640025ff00000005e8030000506a01e8f907000083c4085f5e5bc9c3"))
        self.assert_bytes_at_va(0x00511d40, bytes.fromhex("558bec83ec105356570fbf05005d64008a80808b630025ff0000008945f80fbf05005d64008a8010e5660025ff0000008945fc0fbf05005d640005b05d64008945f40fbf05d4db670083f8090f8d1900000066ff05d4db67000fbf05d4db6700506a00e88807000083c4088b45f83945fc0f8505000000e95e0000008b45f48b4df839080f8505000000e94b0000008b45f48b008945f08b45f4ff08837df0000f85090000008b45f4c700090000000fbf05005d64008d04808b4df48b098a8441405e640025ff00000005e8030000506a01e81907000083c4085f5e5bc9c3"))
        self.assert_bytes_at_va(0x00511e20, bytes.fromhex("558bec83ec04535657e8428effffe82d59f7ffe8b8140100e80352010068ff00000068e0ac6d0068a7230000a148736f0050ff15a0087200c745fce0ac6d0068e020510068c01e51006a00680001000068400100008b45fc50e8b23cefff83c418830d8c5071002068cc01000068800200006a006a006a00e85348efff83c4146a00e8c948efff83c404a12c936e00506a00e8c95efeff83c4085f5e5bc9c3"))

    def test_wave231_race_small_state_helpers_bytes(self):
        self.assert_bytes_at_va(0x005185a0, bytes.fromhex("558bec535657833da8d16600000f840c0000006a016a00e8349ef6ff83c408c7050811650000000000c705a8d16600000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00518af0, bytes.fromhex("558bec5356576a00e8d3fbfdff83c4046a00e819e3eeff83c404e821fdfdffe88ce50000e877a80000e832b00100e87dfaffffe888f400005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00518b30, bytes.fromhex("558bec5356576800d0000068008d630068d8c07100e8f6a7eeff83c40c68b0360000b8008d630005b03600005068e8c07100e8d9a7eeff83c40c6878f5000068801b650068f8c07100e8c2a7eeff83c40c5f5e5bc9c3"))
        self.assert_bytes_at_va(0x00518c50, bytes.fromhex("558bec53565768ae000000a1f03c710005a8610000506860c17100e8d0a6eeff83c40c5f5e5bc9c3"))
        self.assert_bytes_at_va(0x00519640, bytes.fromhex("558bec5356576810d466006a206a406a376a066a00e866fbeeff83c4185f5e5bc9c3"))
        self.assert_bytes_at_va(0x00519760, bytes.fromhex("558bec535657833deeb25700000f8407000000c60580507100ffe8a16cf6ff33c0a037dc660083f8050f85140000000fbe052bdb670085c00f8505000000e905000000e8f8ddf6ff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x0051bbc0, bytes.fromhex("558bec5356576a55e86301efff83c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x0051bd00, bytes.fromhex("558bec83ec08535657c745fc00000000c745fc00000000e903000000ff45fc837dfc030f8d430000008b45088d04400345fc8945f88b45f88bc8c1e00903c103c18d04408b0da88b63008a84081405000025ff00000083f8080f8d080000008b45fce90c000000e9b0ffffff33c0e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x0051dfa0, bytes.fromhex("558bec83ec04535657c745fc00000000a1d08e6e00a304c76d00c6052adb6700006800a00000a144736f005068c8c27100e86a53eeff83c40ce8e27a00005f5e5bc9c3"))
        self.assert_bytes_at_va(0x0051f7a0, bytes.fromhex("558bec83ec04535657c745fc00000000e903000000ff45fc837dfc270f8d0f0000008b45fcc680e05d640000e9e4ffffffc705b0df5400000000005f5e5bc9c3"))

    def test_wave232_race_utility_helpers_bytes(self):
        self.assert_bytes_at_va(0x00520420, bytes.fromhex("558bec535657833d10767100000f840f000000e8b838f8ffe8e338f8ffe85eaceeff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x00520450, bytes.fromhex("558bec83ec045356576a208b450850e8cc97010083c408408945fc837dfc010f85060000008b45088945fc8b45fce9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00520e30, bytes.fromhex("558bec535657c7050ce56600000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00521710, bytes.fromhex("558bec535657833d10767100000f8405000000e8286ffcff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x00522c70, bytes.fromhex("558bec5356578b450866c7800c0300000000b801000000e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00523130, bytes.fromhex("558bec5356576a01a12c936e0050ff15980872005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00524a80, bytes.fromhex("558bec5356576a00e86302000083c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x00524f90, bytes.fromhex("558bec5356576a01e863ffffff83c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x005250c0, bytes.fromhex("558bec5356576a01e80336fdff83c4048b450850e81700000083c404e84f37fdff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x00525ac0, bytes.fromhex("558bec535657c70594c969000a000000e84bcd00005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00527040, bytes.fromhex("558bec53565733c0a037dc660085c00f843a000000e8961bfdffe8e1e4fcffe82c0efeff833deeb25700000f841e0000000fbf05025d640083f8050f840e000000a1e6b2570050e814cb000083c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x005270a0, bytes.fromhex("558bec53565733c0a037dc660085c00f842c000000e8661bfdffe8f1e4fcff833deeb25700000f84150000000fbf05025d640083f8050f8405000000e86fca00005f5e5bc9c3"))

    def test_wave233_race_forwarding_helpers_bytes(self):
        self.assert_bytes_at_va(0x00528030, bytes.fromhex("558bec535657c705a8d36600000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x0052c4f0, bytes.fromhex("558bec5356570fbe05b6d366008d044533000000e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00530520, bytes.fromhex("558bec535657833d10767100010f8523000000e8183600000fbf05d6d9670085c00f840a000000e864b7ffffe905000000e80a92feff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x00530560, bytes.fromhex("558bec535657b92c0100008b450899f7f90596000000e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00530970, bytes.fromhex("558bec83ec0453565768ff00000068e0ac6d0068213b0000a148736f0050ff15a0087200c745fce0ac6d006a006a018b45fc50e8b873fdff83c40ce83037fdffe8db81feff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x00531840, bytes.fromhex("558bec83ec185356578a450c8845e88d45e9508b450c8bc8c1e00903c103c18d04400305a88b630050e8b2feffff83c4086a178d45e8506a008b4508506a006a1ee8ba53fdff83c4185f5e5bc9c3"))
        self.assert_bytes_at_va(0x00531b00, bytes.fromhex("558bec5356578b4514508b4510508b450c508b45085068fe000000e82000000083c4148b4514508b4510508b450c508b450850e898bbf1ff83c4105f5e5bc9c3"))
        self.assert_bytes_at_va(0x00531b40, bytes.fromhex("558bec5356578b4518508b4514508b4510508b450c508b4508506a00e80f00000083c4185f5e5bc9c3"))
        self.assert_bytes_at_va(0x005328d0, bytes.fromhex("558bec5356578b4508a3a8df5400e82d000000c705d0df540030295300a1d0df54005068102700006a006a00ff1580087200a328e154005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00532910, bytes.fromhex("558bec535657a128e15400506a00ff15840872005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00532930, bytes.fromhex("558bec535657e8d5ffffffa1e6b25700a3a49f5800c7051076710001000000e81c6dfeff5f5e5bc9c21000"))
        self.assert_bytes_at_va(0x00533b50, bytes.fromhex("558bec83ec08535657833deeb25700000f8427000000c745f806000000c745fc000000006a088d45f8506a0068fe0000006a006a1de8b630fdff83c4185f5e5bc9c3"))

    def test_wave234_media_utility_helpers_bytes(self):
        self.assert_bytes_at_va(0x00533ba0, bytes.fromhex("558bec83ec08535657833deeb25700000f8426000000c745f80a0000008b45088945fc6a088d45f8506a0068fb0000006a006a1de86730fdff83c4185f5e5bc9c3"))
        self.assert_bytes_at_va(0x00533c40, bytes.fromhex("558bec83ec08535657833deeb25700000f8427000000c745f809000000c745fc000000006a088d45f8506a0068fe0000006a006a1de8c62ffdff83c4185f5e5bc9c3"))
        self.assert_bytes_at_va(0x00533fb0, bytes.fromhex("558bec5356576a006a006865040000a1ec24540050e80613000083c410833d7cb95400000f840c000000a17cb9540050ff15d40572005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00533ff0, bytes.fromhex("558bec535657c7052ccc5400a06153006a00a12ccc540050a1ec245400506a66a1f888540050ff157808720033c0a030cc5400e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00534c60, bytes.fromhex("558bec83ec045356578b450c50e88e4f000083c4048945fc837dfc000f850a000000b808000000e9150000008b45fc8b4d088901ff05fcc7710033c0e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00534e40, bytes.fromhex("558bec5356578b45088b0050e8434d000083c4048b4508c70000000000ff0dfcc771005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00535380, bytes.fromhex("558bec535657837d0c000f840a000000837d10000f8505000000e93b000000833da4cc5400000f842e0000006a006aff68904000006a01a1a4cc540050a1e4c87100508b4510508b450c50e880460000c705f8c77100010000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x005353e0, bytes.fromhex("558bec83ec64535657a158cb54005068d0ca71008d459c50e8c747000083c40c8d459c50e88746fdff83c404c60500c87100015f5e5bc9c21000"))
        self.assert_bytes_at_va(0x00535420, bytes.fromhex("558bec535657833d04c87100000f8400000000c70504c8710000000000833d08c87100000f8420000000a108c87100506a00ff158408720085c00f840a000000c70508c87100000000005f5e5bc9c3"))

    def test_wave235_stream_scan_helpers_bytes(self):
        self.assert_bytes_at_va(0x005354c0, bytes.fromhex("558bec5356578b4510508b450c508b450850e83900000083c40c33c0a000c8710085c00f841a000000a1a4cc540050a1e498540050a1dcc8710050e870ffffff83c40c5f5e5bc9c3"))
        self.assert_bytes_at_va(0x00535bb0, bytes.fromhex("558bec83ec04535657c745fc00000000e903000000ff45fc837dfc040f8d310000008b45fc8bc8c1e0032bc18d04800fbe0445b0cc540085c00f840a000000e9d1ffffffe905000000e905000000e9c2ffffff8b45fc"))
        self.assert_bytes_at_va(0x00535ee0, bytes.fromhex("558bec83ec04535657c745fc00000000e903000000ff45fc837dfc030f8d270000008b45fc8bc8c1e0032bc18d04808b4d08390c45c4cc54000f8505000000e905000000e9ccffffff8b45fce9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00535f40, bytes.fromhex("558bec83ec04535657c745fc00000000e903000000ff45fc837dfc040f8d330000008b45fc8bc8c1e0032bc18d04808d0445b0cc5400508b450850e8f23c000083c40885c00f8505000000e905000000e9c0ffffff8b45fce9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00537770, bytes.fromhex("558bec83ec045356578b450850e85ee7ffff83c4048945fc5f5e5bc9c3"))
        self.assert_bytes_at_va(0x00537870, bytes.fromhex("558bec535657c705b898540001000000e9000000005f5e5bc9c21000"))

    def test_wave236_directplay_wrappers_bytes(self):
        self.assert_bytes_at_va(0x00537f10, bytes.fromhex("558bec83ec04535657c745fc05400080833da4ea7100000f8413000000a1a4ea710050a1a4ea71008b00ff50108945fc8b45fce9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x005380d0, bytes.fromhex("558bec83ec04535657c745fc05400080833da4ea7100000f84170000008b450850a1a4ea710050a1a4ea71008b00ff50248945fc8b45fce9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00538120, bytes.fromhex("558bec83ec04535657c745fc05400080833da4ea7100000f84230000008b4514508b4510508b450c508b450850a1a4ea710050a1a4ea71008b00ff50308945fc8b45fce9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00538210, bytes.fromhex("558bec83ec04535657c745fc05400080833da4ea7100000f84230000008b4514508b4510508b450c508b450850a1a4ea710050a1a4ea71008b00ff50508945fc8b45fce9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00538320, bytes.fromhex("558bec83ec30535657c745d0280000006a018d45d050a1a4ea710050a1a4ea71008b00ff50388945fc8b45d8e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00538360, bytes.fromhex("558bec535657833da4ea7100000f840a000000b801000000e90200000033c0e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00538440, bytes.fromhex("558bec83ec04535657c745fc05400080833da4ea7100000f84270000008b4518508b4514508b4510508b450c508b450850a1a4ea710050a1a4ea71008b00ff50648945fc8b45fce9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x005385d0, bytes.fromhex("558bec83ec04535657c745fc05400080833da4ea7100000f84230000008b4514508b4510508b450c508b450850a1a4ea710050a1a4ea71008b00ff50748945fc8b45fce9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00538940, bytes.fromhex("558bec83ec04535657a1dc87540050e87cf7ffff83c4048945fce8a1000000837dfc000f8d0700000033c0e90a000000b801000000e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00538980, bytes.fromhex("558bec83ec04535657e872000000837d08010f85170000006a006a3c6a11a1c0b2570050ff1580087200e9150000006a0068e80300006a11a1c0b2570050ff158008720068d8ea7100e84211fdff83c4045f5e5bc9c3"))

    def test_wave237_network_small_helpers_bytes(self):
        self.assert_bytes_at_va(0x005389e0, bytes.fromhex("558bec535657e875040000e9f6ffffff5f5e5bc9c20400cccccccccccccccccc"))
        self.assert_bytes_at_va(0x00538a00, bytes.fromhex("558bec5356576a11a1c0b2570050ff158408720068e8ea7100e8f210fdff83c404833da8ea7100000f841b0000006a00a1a8ea710050ff15c405720068f4ea7100e8ca10fdff83c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x00538a50, bytes.fromhex("558bec83ec08535657c745f8908a53006a008b45f850a1c0b2570050688c000000a1fce66b0050ff15780872008945fc8b45fce9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00539830, bytes.fromhex("558bec535657a0eab25700e9000000005f5e5bc9c3"))

    def test_wave238_import_thunks_bytes(self):
        self.assert_bytes_at_va(0x00539888, bytes.fromhex("ff25cc087200"))
        self.assert_bytes_at_va(0x0053988e, bytes.fromhex("ff25c8087200"))
        self.assert_bytes_at_va(0x00539894, bytes.fromhex("ff25c4087200"))
        self.assert_bytes_at_va(0x005398e8, bytes.fromhex("ff258c087200"))
        self.assert_bytes_at_va(0x00539a14, bytes.fromhex("ff2554087200"))
        self.assert_bytes_at_va(0x00539a1a, bytes.fromhex("ff2550087200"))
        self.assert_bytes_at_va(0x00539a20, bytes.fromhex("ff254c087200"))
        self.assert_bytes_at_va(0x00539a26, bytes.fromhex("ff2548087200"))
        self.assert_bytes_at_va(0x00539a2c, bytes.fromhex("ff2544087200"))
        self.assert_bytes_at_va(0x00539a32, bytes.fromhex("ff2540087200"))
        self.assert_bytes_at_va(0x00539a38, bytes.fromhex("ff253c087200"))
        self.assert_bytes_at_va(0x00539a3e, bytes.fromhex("ff2538087200"))
        self.assert_bytes_at_va(0x00539a44, bytes.fromhex("ff2534087200"))
        self.assert_bytes_at_va(0x00539a4a, bytes.fromhex("ff2530087200"))
        self.assert_bytes_at_va(0x00539a50, bytes.fromhex("ff252c087200"))
        self.assert_bytes_at_va(0x00539a5c, bytes.fromhex("ff2524087200"))
        self.assert_bytes_at_va(0x00539a62, bytes.fromhex("ff2520087200"))
        self.assert_bytes_at_va(0x00539a80, bytes.fromhex("ff2500097200"))
        self.assert_bytes_at_va(0x00539a86, bytes.fromhex("ff2504097200"))
        self.assert_bytes_at_va(0x00539a8c, bytes.fromhex("ff2508097200"))
        self.assert_bytes_at_va(0x00539a92, bytes.fromhex("ff250c097200"))
        self.assert_bytes_at_va(0x00539a98, bytes.fromhex("ff2510097200"))
        self.assert_bytes_at_va(0x00539b3a, bytes.fromhex("ff251c097200"))
        self.assert_bytes_at_va(0x00539b40, bytes.fromhex("ff2518097200"))
        self.assert_bytes_at_va(0x00539b46, bytes.fromhex("ff2524097200"))
        self.assert_bytes_at_va(0x00539b4c, bytes.fromhex("ff2528097200"))
        self.assert_bytes_at_va(0x00539b52, bytes.fromhex("ff253c097200"))
        self.assert_bytes_at_va(0x00539b58, bytes.fromhex("ff252c097200"))
        self.assert_bytes_at_va(0x00539b5e, bytes.fromhex("ff2530097200"))
        self.assert_bytes_at_va(0x00539b64, bytes.fromhex("ff2534097200"))
        self.assert_bytes_at_va(0x00539b6a, bytes.fromhex("ff2538097200"))
        self.assert_bytes_at_va(0x00539b70, bytes.fromhex("ff2570077200"))
        self.assert_bytes_at_va(0x00539b76, bytes.fromhex("ff2578077200"))
        self.assert_bytes_at_va(0x00539b7c, bytes.fromhex("ff2574077200"))
        self.assert_bytes_at_va(0x00539b82, bytes.fromhex("ff2528067200"))
        self.assert_bytes_at_va(0x00539b88, bytes.fromhex("ff2550077200"))
        self.assert_bytes_at_va(0x00539b8e, bytes.fromhex("ff2554077200"))
        self.assert_bytes_at_va(0x00539b94, bytes.fromhex("ff253c077200"))
        self.assert_bytes_at_va(0x00539b9a, bytes.fromhex("ff2540077200"))
        self.assert_bytes_at_va(0x00539ba0, bytes.fromhex("ff2560077200"))
        self.assert_bytes_at_va(0x00539ba6, bytes.fromhex("ff2564077200"))
        self.assert_bytes_at_va(0x00539bac, bytes.fromhex("ff2568077200"))
        self.assert_bytes_at_va(0x00539bb2, bytes.fromhex("ff2558077200"))
        self.assert_bytes_at_va(0x00539bb8, bytes.fromhex("ff2544077200"))
        self.assert_bytes_at_va(0x00539bbe, bytes.fromhex("ff255c077200"))
        self.assert_bytes_at_va(0x00539bc4, bytes.fromhex("ff25d0067200"))
        self.assert_bytes_at_va(0x00539bca, bytes.fromhex("ff254c077200"))
        self.assert_bytes_at_va(0x00539bd0, bytes.fromhex("ff2538077200"))
        self.assert_bytes_at_va(0x00539bd6, bytes.fromhex("ff2534077200"))
        self.assert_bytes_at_va(0x00539bdc, bytes.fromhex("ff2530077200"))
        self.assert_bytes_at_va(0x00539be2, bytes.fromhex("ff252c077200"))
        self.assert_bytes_at_va(0x00539be8, bytes.fromhex("ff252c067200"))
        self.assert_bytes_at_va(0x00539bee, bytes.fromhex("ff2528077200"))
        self.assert_bytes_at_va(0x00539bf4, bytes.fromhex("ff2520077200"))
        self.assert_bytes_at_va(0x00539bfa, bytes.fromhex("ff251c077200"))

    def test_wave239_import_thunks_bytes(self):
        self.assert_bytes_at_va(0x00539c00, bytes.fromhex("ff250c077200"))
        self.assert_bytes_at_va(0x00539c06, bytes.fromhex("ff2508077200"))
        self.assert_bytes_at_va(0x00539c0c, bytes.fromhex("ff2504077200"))
        self.assert_bytes_at_va(0x00539c12, bytes.fromhex("ff2500077200"))
        self.assert_bytes_at_va(0x00539c18, bytes.fromhex("ff25fc067200"))
        self.assert_bytes_at_va(0x00539c1e, bytes.fromhex("ff25f8067200"))
        self.assert_bytes_at_va(0x00539c24, bytes.fromhex("ff25f4067200"))
        self.assert_bytes_at_va(0x00539c2a, bytes.fromhex("ff25f0067200"))
        self.assert_bytes_at_va(0x00539c30, bytes.fromhex("ff25ec067200"))
        self.assert_bytes_at_va(0x00539c36, bytes.fromhex("ff25e8067200"))
        self.assert_bytes_at_va(0x00539c3c, bytes.fromhex("ff25e4067200"))
        self.assert_bytes_at_va(0x00539c42, bytes.fromhex("ff25e0067200"))
        self.assert_bytes_at_va(0x00539c48, bytes.fromhex("ff25dc067200"))
        self.assert_bytes_at_va(0x00539c4e, bytes.fromhex("ff25d8067200"))
        self.assert_bytes_at_va(0x00539c54, bytes.fromhex("ff25d4067200"))
        self.assert_bytes_at_va(0x00539c5a, bytes.fromhex("ff2530067200"))
        self.assert_bytes_at_va(0x00539c60, bytes.fromhex("ff25cc067200"))
        self.assert_bytes_at_va(0x00539c66, bytes.fromhex("ff25c8067200"))
        self.assert_bytes_at_va(0x00539c6c, bytes.fromhex("ff25c4067200"))
        self.assert_bytes_at_va(0x00539c72, bytes.fromhex("ff25c0067200"))
        self.assert_bytes_at_va(0x00539c78, bytes.fromhex("ff25bc067200"))
        self.assert_bytes_at_va(0x00539c7e, bytes.fromhex("ff25b8067200"))
        self.assert_bytes_at_va(0x00539c90, bytes.fromhex("ff25ac067200"))
        self.assert_bytes_at_va(0x00539cc6, bytes.fromhex("ff25a8067200"))
        self.assert_bytes_at_va(0x00539ccc, bytes.fromhex("ff25a4067200"))
        self.assert_bytes_at_va(0x00539cd2, bytes.fromhex("ff2588067200"))
        self.assert_bytes_at_va(0x00539cd8, bytes.fromhex("ff2584067200"))
        self.assert_bytes_at_va(0x00539cde, bytes.fromhex("ff2580067200"))
        self.assert_bytes_at_va(0x00539ce4, bytes.fromhex("ff257c067200"))
        self.assert_bytes_at_va(0x00539cea, bytes.fromhex("ff2578067200"))
        self.assert_bytes_at_va(0x00539cf0, bytes.fromhex("ff2574067200"))
        self.assert_bytes_at_va(0x00539cf6, bytes.fromhex("ff2570067200"))
        self.assert_bytes_at_va(0x00539cfc, bytes.fromhex("ff256c067200"))
        self.assert_bytes_at_va(0x00539d02, bytes.fromhex("ff2568067200"))
        self.assert_bytes_at_va(0x00539e6e, bytes.fromhex("ff2564067200"))
        self.assert_bytes_at_va(0x00539e74, bytes.fromhex("ff2560067200"))
        self.assert_bytes_at_va(0x00539e92, bytes.fromhex("ff254c067200"))
        self.assert_bytes_at_va(0x00539f70, bytes.fromhex("ff2538067200"))
        self.assert_bytes_at_va(0x0053a048, bytes.fromhex("ff2514057200"))
        self.assert_bytes_at_va(0x0053a04e, bytes.fromhex("ff2510057200"))
        self.assert_bytes_at_va(0x0053daf0, bytes.fromhex("ff25b0057200"))
        self.assert_bytes_at_va(0x0053daf6, bytes.fromhex("ff25b4057200"))
        self.assert_bytes_at_va(0x0053dafc, bytes.fromhex("ff25b8057200"))
        self.assert_bytes_at_va(0x0053db02, bytes.fromhex("ff25bc057200"))
        self.assert_bytes_at_va(0x0053db08, bytes.fromhex("ff25c0057200"))
        self.assert_bytes_at_va(0x0053db0e, bytes.fromhex("ff2518077200"))
        self.assert_bytes_at_va(0x0053db14, bytes.fromhex("ff2514077200"))
        self.assert_bytes_at_va(0x0053db1a, bytes.fromhex("ff2510077200"))
        self.assert_bytes_at_va(0x0053db20, bytes.fromhex("ff25a0067200"))
        self.assert_bytes_at_va(0x0053db26, bytes.fromhex("ff259c067200"))
        self.assert_bytes_at_va(0x0053db2c, bytes.fromhex("ff2598067200"))
        self.assert_bytes_at_va(0x0053db32, bytes.fromhex("ff2594067200"))
        self.assert_bytes_at_va(0x0053db38, bytes.fromhex("ff2590067200"))
        self.assert_bytes_at_va(0x0053db3e, bytes.fromhex("ff258c067200"))
        self.assert_bytes_at_va(0x0053db44, bytes.fromhex("ff2524077200"))

    def test_wave240_runtime_small_helpers_bytes(self):
        self.assert_bytes_at_va(0x00539e9e, bytes.fromhex("68000003006800000100e8c300000083c408c3"))
        self.assert_bytes_at_va(0x00539eb1, bytes.fromhex("c3"))
        self.assert_bytes_at_va(0x0053a4e0, bytes.fromhex("890d88ed7100c3"))
        self.assert_bytes_at_va(0x0053a690, bytes.fromhex("e95b340000"))
        self.assert_bytes_at_va(0x0053b700, bytes.fromhex("ff51680bc07e052580000000c3"))
        self.assert_bytes_at_va(0x0053d280, bytes.fromhex("516a01e8dec9ffff83c408c3"))
        self.assert_bytes_at_va(0x0053d290, bytes.fromhex("51e8fec8ffff83c404c3"))
        self.assert_bytes_at_va(0x0053d320, bytes.fromhex("516a01e83ec9ffff83c408c3"))
        self.assert_bytes_at_va(0x0053d330, bytes.fromhex("51e85ec8ffff83c404c3"))
        self.assert_bytes_at_va(0x0053d600, bytes.fromhex("ff51500bc07c0783f8011bc0f7d8c3"))

    def test_wave241_runtime_crc_bytes(self):
        self.assert_bytes_at_va(0x0053dac0, bytes.fromhex("568bf1c1ee0833c08ac233c125ff0000008b048550f6710033c65ec3"))

    def test_wave242_runtime_forward_bytes(self):
        self.assert_bytes_at_va(0x0053da50, bytes.fromhex("83ec048b4424085052e8c0c1ffff83c40cc20400"))

    def test_wave243_empty_jump_bytes(self):
        self.assert_bytes_at_va(0x0040f750, bytes.fromhex("558bec83ec04535657e9"))

    def test_wave244_empty_jump_bytes(self):
        self.assert_bytes_at_va(0x00428040, bytes.fromhex("558bec83ec04535657e9"))

    def test_wave245_empty_helpers_bytes(self):
        self.assert_bytes_at_va(0x00448530, bytes.fromhex("558bec535657e941000000"))
        self.assert_bytes_at_va(0x0049d630, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x004d5ef0, bytes.fromhex("558bec535657e929000000"))

    def test_wave246_empty_jump_entries_bytes(self):
        self.assert_bytes_at_va(0x004d6340, bytes.fromhex("558bec83ec0c535657e90c010000"))
        self.assert_bytes_at_va(0x00537b30, bytes.fromhex("558bec535657e92f000000"))
        self.assert_bytes_at_va(0x00537b70, bytes.fromhex("558bec83ec0c535657e95e010000"))

    def test_wave247_tiny_wrappers_bytes(self):
        self.assert_bytes_at_va(0x00447e90, bytes.fromhex("558bec83ec1853565733c0e97a010000e82b0a0000"))
        self.assert_bytes_at_va(0x004d71b0, bytes.fromhex("558bec5356576a1ee8734bf3ff83c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x004e0f80, bytes.fromhex("558bec5356576a00e8935ef2ff83c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x004e5ae0, bytes.fromhex("558bec5356570fbf0560795b00e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004eafb0, bytes.fromhex("558bec5356576a50e8730df2ff83c4045f5e5bc9c3"))

    def test_wave248_tiny_wrappers_bytes(self):
        self.assert_bytes_at_va(0x004ec3d0, bytes.fromhex("558bec5356576a47e853f9f1ff83c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x004ec9f0, bytes.fromhex("558bec5356576a4ee833f3f1ff83c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x004ed030, bytes.fromhex("558bec5356576a4fe8f3ecf1ff83c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x004ed4c0, bytes.fromhex("558bec5356576a1fa12c936e0050ff15840872005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004ef0b0, bytes.fromhex("558bec535657e8b5fbffffe917000000"))
        self.assert_bytes_at_va(0x004ef290, bytes.fromhex("558bec535657e8c54cfcffe890f8ffff5f5e5bc9c3"))

    def test_wave249_tiny_wrappers_bytes(self):
        self.assert_bytes_at_va(0x004f4b10, bytes.fromhex("558bec5356578b450850e8c106000083c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x004f8c90, bytes.fromhex("558bec535657c70508767100010000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004f8cb0, bytes.fromhex("558bec535657c70508767100010000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00537ac0, bytes.fromhex("558bec83ec0453565733c0e94f000000833de6b257"))

    def test_wave250_ui_small_helpers_bytes(self):
        self.assert_bytes_at_va(0x00401350, bytes.fromhex("558bec83ec04535657833d14c76d00000f8440000000c70514c76d0000000000b810c76d0083c008506a08e8d0ad0a0083c4088945fc837dfc000f850a000000b801000000e90200000033c0e90c000000e90700000033c0e900000000"))
        self.assert_bytes_at_va(0x004015f0, bytes.fromhex("558bec535657833d00e05300000f8e0f000000b801000000e90f000000e90a000000b801000000e900000000"))
        self.assert_bytes_at_va(0x00402cb0, bytes.fromhex("558bec81ec800000005356578d450c508b4508508d458050ff158c087200683020000068305071008d458050a12c936e0050e879aa040083c41033c0e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004032e0, bytes.fromhex("558bec81ec0401000053565768f0ad6d008d85fcfeffff50e89168130083c4088b4508508d85fcfeffff50e89c68130083c4088b4510508b450c508d85fcfeffff50e81900000083c40ce9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004037b0, bytes.fromhex("558bec5356576a0a6860bc6d008b450850e8e063130083c40c8b4514508b4510508b450c506860bc6d00e8c101000083c410e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004037f0, bytes.fromhex("558bec5356576a0a6860bc6d008b450850e8b863130083c40c8b4514508b4510508b450c506860bc6d00e88101000083c410e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00403950, bytes.fromhex("558bec83ec04535657c645fc00c645fd008b45088a008845fcff45080fbe45fc85c00f84210000008b4514508b4510508b450c508d45fc50e81300000083c4108345100ae9c8ffffff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x004057e0, bytes.fromhex("558bec83ec08535657a1f4d46d008945fcc745f800000000e903000000ff45f8817df8807b04000f8d100000008a45088b4dfc8801ff45fce9e0ffffff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x00405af0, bytes.fromhex("558bec83ec045356570fbe05f08e6e008945fcc605f08e6e000b8b450850e8bd8f040083c4048a45fca2f08e6e005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004066b0, bytes.fromhex("558bec5356578b4518508b4514508b4510508b450c508b450850e861ffffff83c4148b451c8b0d8850710049c1e106898138576e005f5e5bc9c3"))

    def test_wave251_ui_control_helpers_bytes(self):
        self.assert_bytes_at_va(0x00406da0, bytes.fromhex("558bec5356578b450c508b45088d04808d04808d044500d56d0050e8ce2d130083c4086a008b450850e862faffff83c4085f5e5bc9c3"))
        self.assert_bytes_at_va(0x00406de0, bytes.fromhex("558bec5356578a4518a2f8d46d008b451450a144e76b0003451050a1ec8e6e0003450c508b450850e893cbffff83c410e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004072a0, bytes.fromhex("558bec535657833d78507100000f8430000000813d905071000f2700000f84200000006a00a19050710050e860f5ffff83c408ff15f4e66b00c705905071000f270000c70578507100000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004073e0, bytes.fromhex("558bec5356578b4518508b4514508b4510508b450c508b450850e831f2ffff83c414a18850710048c1e006c78020576e00090000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00407420, bytes.fromhex("558bec5356578b4518508b4514508b4510508b450c508b450850e8f1f1ffff83c414a18850710048c1e006c78020576e000a000000830d8c507100105f5e5bc9c3"))
        self.assert_bytes_at_va(0x00407470, bytes.fromhex("558bec535657a144e76b00030530936e0050a1ec8e6e0003054c736f0050a144e76b0050a1ec8e6e0050e8d161040083c4105f5e5bc9c3"))
        self.assert_bytes_at_va(0x00407560, bytes.fromhex("558bec535657f64509400f842c0000008b450825ffbfffff3b450c0f850f000000b801000000e93d000000e90700000033c0e931000000e92c0000008b450850ff15880872000fbfc03b450c0f850f000000b801000000e90c000000e907"))
        self.assert_bytes_at_va(0x004075d0, bytes.fromhex("558bec53565766ff051cdb6a000fbf051cdb6a0083f8320f850900000066c7051cdb6a0000000fbf051cdb6a00e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00407700, bytes.fromhex("558bec5356576a008b450c506a03a12c936e0050ff15800872008b45088b4d1089048de08e6e005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00407730, bytes.fromhex("558bec5356576a03a12c936e0050ff15840872000fbe05f08e6e0083f8020f8505000000e8e73000000fbe05f08e6e0083f80a0f8510000000e812020000ff15e48e6e00e90b000000e8a2010000ff15e08e6e005f5e5bc9c3"))

    def test_wave252_ui_timer_helpers_bytes(self):
        self.assert_bytes_at_va(0x004077d0, bytes.fromhex("558bec5356578b45088b4d1089048d383d7100b8e803000099f77d0c8b4d1089048d685071008b451050e84100000083c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x00407810, bytes.fromhex("558bec5356578b4508a33c3d71008b450ca36c5071006a01e81300000083c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x00407840, bytes.fromhex("558bec5356576a008b45088b048568507100506a01a12c936e0050ff158008720085c00f840f000000c7056050710001000000e9180000008b4508c704856850710000000000c70560507100000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004078a0, bytes.fromhex("558bec535657c70560507100800000006a01a12c936e0050ff15840872005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004078d0, bytes.fromhex("558bec535657833d6c507100000f840f0000006a01e856ffffff83c404e926000000833d68507100000f840f0000006a00e83affffff83c404e90a000000c70560507100000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00407920, bytes.fromhex("558bec535657c70568507100000000006a01a12c936e0050ff1584087200833dccb17100000f840a0000006a01e8be630e0083c404833d6c507100000f840f0000006a01e8d7feffff83c404e90a000000c70560507100000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00407980, bytes.fromhex("558bec535657c7056c507100000000006a01a12c936e0050ff1584087200833d68507100000f840f0000006a00e88efeffff83c404e90a000000c70560507100000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00407c70, bytes.fromhex("558bec83ec04535657c745fcf40100006a076a048b45fc508b45088bc88d04c08d04818d04808d048003c18b0485ecf469005068d8527100e833e5090083c4145f5e5bc9c3"))
        self.assert_bytes_at_va(0x004081c0, bytes.fromhex("558bec83ec04535657c745fc00000000e903000000ff45fc837dfc0e0f8d270000008b45fc833c85a0866e00000f84110000008b45fc8b0485a0866e0050ff15f8057200e9ccffffff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x00408280, bytes.fromhex("558bec5356578b45085068cc01000068800200006a006a00e81300000083c4145f5e5bc9c3"))

    def test_wave253_ui_misc_helpers_bytes(self):
        self.assert_bytes_at_va(0x00408b00, bytes.fromhex("558bec5356578b4508a308fb6d008b450ca314576e008b4510a318576e008a451450a0f8d46d0050e81300000083c4085f5e5bc9c3"))
        self.assert_bytes_at_va(0x0040a750, bytes.fromhex("558bec5356576a006a036848507100a12c936e0050ff15900872005f5e5bc9c3"))
        self.assert_bytes_at_va(0x0040ada0, bytes.fromhex("558bec5356576a018b45142b450c508b45102b4508508b450c508b450850e8edd4ffff83c4148b450866a3e8a66b008b451066a3eca66b008b450c66a3eaa66b008b451466a3eea66b005f5e5bc9c3"))
        self.assert_bytes_at_va(0x0040adf0, bytes.fromhex("558bec5356570fbf05e8a66b0085c00f8c3c0000006a020fbf05eea66b000fbf0deaa66b002bc1500fbf05eca66b000fbf0de8a66b002bc1500fbf05eaa66b00500fbf05e8a66b0050e872d4ffff83c4145f5e5bc9c3"))
        self.assert_bytes_at_va(0x0040b2f0, bytes.fromhex("558bec83ec04535657c745fc010000006a01e8290a000083c4045f5e5bc9c3"))
        self.assert_bytes_at_va(0x0040bd00, bytes.fromhex("558bec535657a17850710050e82fdfffff83c404c70578507100000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x0040d630, bytes.fromhex("558bec53565733c0a0fc53710085c00f84490000006a14688b0000006a0068f4010000e8f801090083c410837d08000f84170000006a000fbf05e0c76d0050e83ca5ffff83c408e9120000006a040fbf05e0c76d0050e825a5ffff83c4085f5e5bc9c3"))
        self.assert_bytes_at_va(0x0040d760, bytes.fromhex("558bec5356570fbf05e0c76d008bc88d04c08d04818d04808d048003c18a048532eb69005068000400006800af6d006838597100e8c75cffff83c4105f5e5bc9c3"))
        self.assert_bytes_at_va(0x0040d7b0, bytes.fromhex("558bec83ec0453565766c705e0c76d000000e899ffffffc745fc00000000e903000000ff45fc837dfc0e0f8d200000008b45fc8bc88d04c08d04818d04808d048003c1c604858af9690000e9d3ffffff5f5e5bc9c3"))
        self.assert_bytes_at_va(0x0040ee70, bytes.fromhex("558bec83ec04535657c605f8d46d000bc745fc00000000e903000000ff45fc837dfc2a0f8d130000006a008b45fc50e81c00000083c408e9e0ffffffc605f8d46d000a5f5e5bc9c3"))

    def test_wave167_network_reset_bytes(self):
        self.assert_bytes_at_va(0x00509b20, bytes.fromhex("558bec83ec28535657a1c0b257008945f4c60590b9710000c6058cb9710001c70578b9710001000000c605d0db550000a1cab257008945f8c745fc20dc55008b45fca3e0db5500c705ccd5550001000000c7059cd65500000000008b0da4b97100e85a090300c745d8507650006a018b45d8508b45f4506a6d6a00ff1508087200a3a8b971006a0068b079500068507950006800e854008b45f88b806608000050e8ca06030083c4148945f0a1a8b9710050ff157c087200c6058cb9710000c70578b9710000000000e882030000c60514d4550000c70574b9710000000000813d3cdc5500fb0000000f8530000000a138dc55008945de6a008d45dc50ff15f6b2570083c408e8456ef4ffc705000a690010000000c705c0736900030000005f5e5bc9c3"))

    def test_wave166_network_timeout_tick_bytes(self):
        self.assert_bytes_at_va(0x005088d0, bytes.fromhex("558bec53565733c0a0ac1e540083f8040f840f00000033c0a040b9710085c00f844d000000fe0540b9710033c0a040b9710083f80a0f8c3700000068d0070000e87bf6ffff83c404c70574b9710001000000c60540b9710000c70594b2570000000000e8e8110000b801000000e90700000033c0e9000000005f5e5bc9c3"))

    def test_wave165_network_dialog_proc_bytes(self):
        # Complete 352-byte dialog procedure dispatcher body, including all
        # message lanes and the unusual message-as-result 0x44 exit.
        self.assert_bytes_at_va(0x005082f0, bytes.fromhex("558bec83ec585356578b450c8945a8e9fa0000008b4508a3a0c65600a12c936e00508b450850e815b6ffff83c408a1ceb25700508b450850ff156c0872006a058b450850ff15f40872006a0068d00700006a018b450850ff1580087200a3a4c65600b801000000e9f7000000a1a8c65600506a006a006a006a09e8d1e8ffff83c414b801000000e9d70000008d45c0508b450850ff15b80872008945bc8d45ac508b450850ff15d00772008d45c0508b450850ff15bc087200b801000000e9a0000000e99b0000006a008b450850ff1574087200b801000000e985000000c705a0c6560000000000a1a4c65600508b450850ff1584087200b801000000e96100000033c0e95a000000e955000000837da8440f871f0000000f8445000000837da80f0f8464ffffff837da8100f84acffffffe9cbffffff817da8100100000f84d0feffff817da8130100000f841bffffff817da8040200000f846affffffe99f"))

    def test_wave164_network_dialog_open_bytes(self):
        self.assert_bytes_at_va(0x005082b0, bytes.fromhex("558bec83ec045356578b4508a3a8c65600c745fcf08250006a008b45fc50a1c0b25700506a71a1c4b2570050ff15780872005f5e5bc9c3"))

    def test_wave163_network_timer_callback_bytes(self):
        self.assert_bytes_at_va(0x00508210, bytes.fromhex("558bec83ec18535657a124d45500506a00ff1584087200c745f80100000068708250008d45e8506a0068fe000000e8cdfcffff83c410a120d455005068d00700006a016a00ff1580087200a324d455005f5e5bc9c21000"))

    def test_wave163_network_timer_event_callback_bytes(self):
        self.assert_bytes_at_va(0x00508270, bytes.fromhex("558bec5356578b450c837810010f8505000000e8080000005f5e5bc9c3"))

    def test_wave163_network_timer_close_callback_bytes(self):
        self.assert_bytes_at_va(0x00508290, bytes.fromhex("558bec535657a124d45500506a00ff1584087200e8e7fbffff5f5e5bc9c3"))

    def test_wave162_network_mode99_wait_window_bytes(self):
        self.assert_bytes_at_va(0x00507f90, bytes.fromhex("558bec83ec04535657833deeb25700630f840d000000833deeb25700010f854100000068027f0000e8931e000083c4048945fcc705b4985400010000008b450850e8baf7020083c404c705b4985400000000008b45fc25ffff000050e85f1e000083c4045f5e5bc9c3"))

    def test_wave160_network_session_create_bytes(self):
        self.assert_bytes_at_va(0x00507d60, bytes.fromhex("558bec83ec04535657a1c0b257008945fc833d74b97100000f840700000033c0e900010000e8060100008b450850b8c0d5550083c01450e8f21d030083c408c705c0d55500507650006a02a1c0d55500508b45fc506a6d6afa8b45fc50ff159807720050ff1508087200a3c4d555008b450ca3ccd555008b4510a39cd65500c705c8d5550000000000c705d0d5550000000000e8882d000085c00f850f000000e80b2d0000c705d0d555000100000068027f0000e83720000083c404c70548b9710090a65000833de6b25700000f840f00000033c0a037dc660085c00f841f000000a148b971005068a86100006a016a00ff1580087200a34cb97100e91a000000a148b971005068983a00006a016a00ff1580087200a34cb97100a1c4d55500e9000000005f5e5bc9c3"))

    def test_wave159_network_session_open_gate_bytes(self):
        self.assert_bytes_at_va(0x00507cc0, bytes.fromhex("558bec535657e8c50100000fbe05f08e6e0083f80a0f850700000033c0e96f00000033c0a037dc660085c00f844c000000813d005f690000c452000f8430000000813de0ab580000c452000f8420000000813d005f6900501248000f8410000000813de0ab5800501248000f8505000000e90700000033c0e9140000008b4510508b450c508b450850e81200000083c40c5f5e5bc9c3"))

    def test_wave158_network_session_dialog_active_bytes(self):
        self.assert_bytes_at_va(0x00507c30, bytes.fromhex("558bec535657833dc4d55500000f840a000000b801000000e90200000033c0e9000000005f5e5bc9c3"))

    def test_wave158_network_session_ui_close_bytes(self):
        self.assert_bytes_at_va(0x00507c60, bytes.fromhex("558bec83ec085356570fbe05f08e6e008945fcc605f08e6e000b68ff00000068e0ac6d0068583b0000a148736f0050ff15a0087200c745f8e0ac6d006a006a018b45f850e81700000083c40ce83f2a00008a45fca2f08e6e005f5e5bc9c3"))

    def test_wave157_network_queue_message_send0_bytes(self):
        self.assert_bytes_at_va(0x00506b60, bytes.fromhex("558bec5356576a008b4510508b450c508b450850e81700000083c4105f5e5bc9c3"))

    def test_wave157_network_queue_message_send_bytes(self):
        self.assert_bytes_at_va(0x00506b90, bytes.fromhex("558bec83ec085356578b4514a3b0d55500c70548d5550000000000c7054cd5550000000000c745f800000000e903000000ff45f8837df8040f8d160000008b45f88d0440c704c564d5550000000000e9ddffffffbf30d555008b7510b906000000f3a5837d14000f850c000000c745fc07000000e90b000000c745fc03000000834d0c0268840000006830d555008b450c508b4508506a018b45fc50e80f00000083c4185f5e5bc9c3"))

    def test_wave156_network_player_add_bytes(self):
        self.assert_bytes_at_va(0x00506790, bytes.fromhex("558bec83ec04535657c745fc00000000833deab25700040f8c0a000000b8ffffffffe93f000000a1eab25700a3e6b257008b45080fbf4002a3e6b25700a1e6b257008bc8c1e00503c18dbc08009f58008b7508b908000000f3a566a5a1e6b25700e9000000005f5e5bc9c3"))

    def test_wave156_network_player_remove_bytes(self):
        self.assert_bytes_at_va(0x00506800, bytes.fromhex("558bec83ec045356578b45083905eab257000f8f0a000000b8ffffffffe9750000008b45088945fce903000000ff45fc8b45fc3905eab257000f8e470000008b45fc408bc8c1e00503c18b55fc8bdac1e20503d38dbc1a009f58008db408009f5800b908000000f3a566a58b45fc403905e6b257000f8506000000ff0de6b25700e9a7ffffff837d08000f8507000000c605009f5800015f5e5bc9c3"))

    def test_wave155_network_modal_enable_bytes(self):
        self.assert_bytes_at_va(0x00506680, bytes.fromhex("558bec535657c605c8b25700015f5e5bc9c3"))

    def test_wave155_network_modal_disable_bytes(self):
        self.assert_bytes_at_va(0x005066a0, bytes.fromhex("558bec535657c605c8b25700005f5e5bc9c3"))

    def test_wave155_network_modal_window_close_bytes(self):
        self.assert_bytes_at_va(0x005066c0, bytes.fromhex("558bec535657833dd2b25700000f841b000000a1d2b2570050ff157c087200b801000000e90c000000e90700000033c0e900000000"))

    def test_wave154_network_constant_one_bytes(self):
        self.assert_bytes_at_va(0x00507f70, bytes.fromhex("558bec535657b801000000e9000000005f5e5bc9c3"))

    def test_wave153_network_message_worker_start_bytes(self):
        # Complete 75-byte body of FUN_0050ac20.
        self.assert_bytes_at_va(0x0050ac20, bytes.fromhex("558bec535657833deeb25700000f8433000000e838000000c705f0b9710010ad5000a1f0b971005068a00f00006a006a00ff1580087200a3f4b97100c705f8b97100000000005f5e5bc9c3"))

    def test_wave152_network_message_worker_shutdown_bytes(self):
        # Complete 26-byte body of FUN_0050aba0: close the message worker,
        # then explicitly clear the pending dword again.
        self.assert_bytes_at_va(0x0050aba0, bytes.fromhex("558bec535657e8c5000000c705f8b97100000000005f5e5bc9c3"))

    def test_wave151_network_system_message_fa_bytes(self):
        # Complete 40-byte body of FUN_0050ad70, a fixed type-FA
        # two-byte network system message send.
        self.assert_bytes_at_va(0x0050ad70, bytes.fromhex("558bec5356576a0268e0c76d006a0068fd0000006a0068fa000000e8b0beffff83c4185f5e5bc9c3"))

    def test_wave151_network_system_message_fb_bytes(self):
        # Complete 40-byte body of FUN_0050ada0, a fixed type-FB
        # two-byte network system message send.
        self.assert_bytes_at_va(0x0050ada0, bytes.fromhex("558bec5356576a0268e0c76d006a0068fd0000006a0068fb000000e880beffff83c4185f5e5bc9c3"))

    def test_wave150_network_message_worker_close_bytes(self):
        # Complete 156-byte body of FUN_0050ac70, including worker/thread
        # clear ordering, network-mode helper lanes, and pending-state clear.
        self.assert_bytes_at_va(0x0050ac70, bytes.fromhex("558bec535657833df0b97100000f8400000000c705f0b9710000000000833df4b97100000f8420000000a1f4b97100506a00ff158408720085c00f840a000000c705f4b9710000000000833deeb25700000f8436000000833df8b97100000f840a0000006a00e8b58f020083c40468007f0000e868f1ffff83c404e840cfffff85c00f8505000000e833feffffc705f8b97100000000005f5e5bc9c3"))

    def test_wave149_network_table_counter_clear_bytes(self):
        # Complete 21-byte body of FUN_0050a830.
        self.assert_bytes_at_va(0x0050a830, bytes.fromhex("558bec535657c705b8e65400000000005f5e5bc9c3"))

    def test_wave149_network_state_flag_set_bytes(self):
        # Complete 21-byte body of FUN_0050ab10.
        self.assert_bytes_at_va(0x0050ab10, bytes.fromhex("558bec535657c7050cdc5500010000005f5e5bc9c3"))

    def test_wave149_network_state_flag_clear_bytes(self):
        # Complete 21-byte body of FUN_0050ab30.
        self.assert_bytes_at_va(0x0050ab30, bytes.fromhex("558bec535657c7050cdc5500000000005f5e5bc9c3"))

    def test_wave149_network_state_flag_is_clear_bytes(self):
        # Complete 41-byte body of FUN_0050ab50.
        self.assert_bytes_at_va(0x0050ab50, bytes.fromhex("558bec535657833d0cdc5500000f850a000000b801000000e90200000033c0e9000000005f5e5bc9c3"))

    def test_wave149_network_state_flag_get_bytes(self):
        # Complete 21-byte body of FUN_0050ab80.
        self.assert_bytes_at_va(0x0050ab80, bytes.fromhex("558bec535657a10cdc5500e9000000005f5e5bc9c3"))

    def test_wave148_network_table_reset_compiled_out_bytes(self):
        # Reachable 19-byte body of FUN_0050a850; the oracle jumps directly
        # to its epilogue, leaving the table machinery compiled out.
        self.assert_bytes_at_va(0x0050a850, bytes.fromhex("558bec83ec08535657e95c000000a1b8e65400"))

    def test_wave148_network_table_add_compiled_out_bytes(self):
        # Reachable 19-byte body of FUN_0050a8c0; the oracle jumps directly
        # to its epilogue, leaving the table machinery compiled out.
        self.assert_bytes_at_va(0x0050a8c0, bytes.fromhex("558bec83ec04535657e97f000000833db8e654"))

    def test_wave148_network_table_check_compiled_out_bytes(self):
        # Reachable 19-byte body of FUN_0050a960; the oracle jumps directly
        # to its epilogue, leaving the table machinery compiled out.
        self.assert_bytes_at_va(0x0050a960, bytes.fromhex("558bec83ec04535657e93c000000a1b8e65400"))

    def test_wave148_network_table_test_compiled_out_bytes(self):
        # Reachable 31-byte body of FUN_0050a9b0; the oracle jumps directly
        # to its epilogue, leaving the table machinery compiled out.
        self.assert_bytes_at_va(0x0050a9b0, bytes.fromhex("558bec83ec10535657c745f400000000b801000000e9e6000000833db8e654"))

    def test_wave148_network_table_pop_compiled_out_bytes(self):
        # Reachable 19-byte body of FUN_0050aac0; the oracle jumps directly
        # to its epilogue, leaving the table machinery compiled out.
        self.assert_bytes_at_va(0x0050aac0, bytes.fromhex("558bec83ec14535657e935000000833db8e654"))

    def test_wave147_network_hidden_window_create_bytes(self):
        # Complete 149-byte body of FUN_0050a790, including both version-
        # dependent CreateWindowExA argument lanes.
        self.assert_bytes_at_va(0x0050a790, bytes.fromhex("558bec83ec04535657e8a2ffffff8945fc837dfc000f84410000006a006afa8b450850ff1598077200506a008b450850680000008068000000806a006a0068840080506a006860be71006a00ff15ec087200e93e000000e9390000006a006afa8b450850ff1598077200506a008b4508506a056a056a006a0068800080506868be7100686cbe71006a00ff15ec087200e900000000"))

    def test_wave146_windows_version_supported_bytes(self):
        # Complete 71-byte body of FUN_0050a740, including exact low-byte
        # major-version and high-byte minor-version comparisons.
        self.assert_bytes_at_va(0x0050a740, bytes.fromhex("558bec83ec04535657ff15ec0572008945fc33c08a45fc83f8040f8d110000008b45fc25ffff000080fc5f0f850a000000b801000000e90700000033c0e9000000005f5e5bc9c3"))

    def test_wave145_ui_cursor_override_bytes(self):
        # Complete 117-byte body of FUN_00509e50, including exact operating-
        # system boundary ordering and low-16-bit cursor truncation.
        self.assert_bytes_at_va(0x00509e50, bytes.fromhex("558bec83ec085356576a00ff150c0872006af4a12c936e0050ff15e00772008945f88b45f850ff15940772008b4508506a00ff15dc087200668945fc8b45fc25ffff0000506af4a12c936e0050ff15680872008b45fc50ff15b40772008945f86a01ff150c0872008b45f8e9000000005f5e5bc9c3"))

    def test_wave144_network_worker_close_bytes(self):
        # Complete 79-byte body of FUN_0050a6f0, including the unconditional
        # worker-pointer clear and guarded two-argument thread-close lane.
        self.assert_bytes_at_va(0x0050a6f0, bytes.fromhex("558bec535657833d48b97100000f8400000000c70548b9710000000000833d4cb97100000f8420000000a14cb97100506a00ff158408720085c00f840a000000c7054cb97100000000005f5e5bc9c3"))

    def test_wave143_network_session_close_bytes(self):
        # Complete 116-byte body of FUN_00507e90, including guarded window
        # destruction, helper ordering, and the close-state callback lane.
        self.assert_bytes_at_va(0x00507e90, bytes.fromhex("558bec535657833dc4d55500000f845c000000a1c4d5550050ff157c087200c705c4d5550000000000e83228000068007f0000e8881f000083c404833d9cd65500000f8415000000833dc8d55500011bc0f7d850ff159cd6550083c404833dd0d55500000f8405000000e8312c00005f5e5bc9c3"))

    def test_wave142_network_session_reset_bytes(self):
        # Complete 117-byte body of FUN_00508030, including exact reset
        # writes and the stride-34 own-player flag probe.
        self.assert_bytes_at_va(0x00508030, bytes.fromhex("558bec535657c705c8b357000a000000c705ccdb55000a000000c705ccb3570000000000c70594b2570000000000c605d0db550000c60540b9710000a1e6b257008bc8c1e00503c18a8408009f580025ff00000083f8010f850c000000c605fae7540001e907000000c605fae75400005f5e5bc9c3"))

    def test_wave141_network_status_forward_bytes(self):
        # Complete 93-byte body of FUN_00507f10, including the six-dword
        # status-block copy, flag-bit transformation, and type-5 network send.
        self.assert_bytes_at_va(0x00507f10, bytes.fromhex("558bec83ec04535657c745fc000000008b4514a3b0db55008d3db4db55008b7510b906000000f3a5f6450c010f8408000000834dfc0183650cfe68b0db55008b450c83c804508b4508508b45fc506a05e8dbecffff83c4145f5e5bc9c3"))

    def test_wave140_network_interface_status_read_bytes(self):
        # Complete 123-byte body of FUN_00508130, including the custom
        # interface vtable +0x5c boundary and conditional result negation.
        self.assert_bytes_at_va(0x00508130, bytes.fromhex("558bec83ec08535657a1cab257008945fc837dfc000f850700000033c0e9540000008b4510508b45fc8b4dfc8b99660800008b550c8b8866080000ff535c8b45fc8b80660800008b40188945f88b45fc8b806608000083780c000f8d0e0000008b45f88bc803c02bc1f7d88945f88b45f8e9000000005f5e5bc9c3"))

    def test_wave138_network_send_bytes(self):
        # Complete 1,510-byte body of FUN_00506c40, including both embedded
        # jump tables. Controlled backing supplies the oracle's unspecified
        # header byte/tail lanes and type-9 payload lane explicitly.
        self.assert_bytes_at_va(0x00506C40, bytes.fromhex(
            "558bec83ec74535657a1c0b257008945dc833d44b97100000f8514000000833deeb25700010f850700000033c0e93d06"
            "0000833de0b97100000f850f000000c705e0b9710001000000e900000000833deeb25700630f840d000000833deeb257"
            "00010f8558000000a1cab257008945d8837dd8000f850c00000033c0e9ee050000e9170000008b45d883b86608000000"
            "0f850700000033c0e9d2050000837d0c020f8514000000833d94b257001e0f8e0700000033c0e9b4050000e90d000000"
            "833deeb25700020f85000000008d45188945b4e8b8130000833deeb25700630f840d000000833deeb25700010f851500"
            "00008b45d88b4dd88b91660800008b8866080000ff5254c70500dc5500000000008b4510894590e985000000c745ec00"
            "000000a1eab25700488945fce99f000000c745ec01000000a1eab25700488945fce98a000000c745fc000000008b45fc"
            "8945ece978000000a1e6b257008945fc8b45fc8945ece9650000008b45108945fc8b45fc8945ec837d10000f8c0f0000"
            "008b45103905eab257000f8f0700000033c0e9d8040000e934000000e92f000000816d90fb000000837d90040f87b9ff"
            "ffff8b4590ff2485fc6d50005c6d5000866d5000716d50005c6d5000986d5000c645c01f8b45088945c2a1e6b2570089"
            "45ca8b450889458ce9220100008345b4048b45b48b40fc8945f48b45f48945e88b45f450e8572d030083c404408945c6"
            "e93a010000834d1408e9310100008345b4048b45b48b40fc8945bc8d45bc8945e8c745c604000000e9120100008345b4"
            "048b45b48b40fc8945e8c745c600000000e9f90000008345b4048b45b48b40fc8945bc8d45bc8945e8c745c604000000"
            "e9da0000008345b4048b45b48b40fc8945d48b45d48945e8c745c684000000e9bb0000008345b4048b45b48b40fc8945"
            "b88b45b88945e8c745c618000000e99c0000008345b4048b45b48b40fc8945e8c745c61c000000e9830000008345b404"
            "8b45b48b40fc8945e88345b4048b45b48b40fc8945c6e9640000008345b4048b45b48b40fc8945e88345b4048b45b48b"
            "40fc8945c6e945000000e940000000837d8c0a0f87d2ffffff8b458cff2485636f50002d6e50007d6e50002b6f5000b5"
            "6e5000d46e5000f36e50000c6f5000b56e5000966e5000556e50005e6e50008d45c0b9a0b257008b1089118b50048951"
            "048b50088951088b500c89510c668b4010668941108b45e8a3c8e85400837d08030f85790000008b45ec8945f8e90300"
            "0000ff45f88b45f83945fc0f8c490000008b45f83905e6b257000f850d000000817d10fe0000000f850f0000008b45f8"
            "3905e6b257000f84190000008b45d4ff4018817dd430d555000f8406000000ff0548d55500e9a8ffffffbe30d55500bf"
            "b0c65600b921000000f3a5e914000000c705c8c6560000000000c705ccc65600000000006a106a0068a0e95400e88c2b"
            "030083c40c8b45ec8945f8e903000000ff45f88b45f83945fc0f8cec0100008b45f83905e6b257000f852f000000817d"
            "10fe0000000f841d0000006890ba7100e86b2a000083c4048b45e8508d45c050e81b02000083c408e9a90100008d45c0"
            "b9a0b257008b1089118b50048951048b50088951088b500c89510c668b4010668941108b45e8a3c8e854008b45c2508b"
            "45c65068a4ba710068b0e95400e8c22a030083c41068b0e95400e8012a000083c404c605b0e95400006a128d45c050b8"
            "b0e954004050e8b72a030083c40c8b45c650a1c8e8540050b8b0e9540083c01350e89c2a030083c40c837dc2170f850d"
            "00000068bcba7100e8b329000083c4048b45c683c0135068b0e954006a018b45f88bc8c1e00503c18b84081c9f580050"
            "a1e6b257008bc8c1e00503c18b84081c9f580050e87713030083c4148945a8e93f0000008b45c683c0135068b0e95400"
            "6a008b45f88bc8c1e00503c18b84081c9f580050a1e6b257008bc8c1e00503c18b84081c9f580050e83313030083c414"
            "8945a8837da8000f8c6c000000b8b0e95400408d4d948b1089118b50048951048b50088951088b500c89510c668b4010"
            "668941108b45968945a2c745960c000000c645940183"))

    def test_wave137_network_self_message_bytes(self):
        # Complete 754-byte body of FUN_005072d0 plus its adjacent 44-byte
        # eleven-entry jump table. The type dispatcher covers cases 0-10 and
        # uses case 2/default callback lanes exactly as exported by Ghidra.
        self.assert_bytes_at_va(0x005072D0, bytes.fromhex(
            "558bec83ec345356578b450c8945d48b450c8945fc8b450c8945f48b45fc8945f88b45fc8945f08b45088b40028945cc"
            "e9a90200008b450c506a006880010000a1d6b2570050ff15840772008945d06a008b45d0506886010000a1d6b2570050"
            "ff15840772008b45088b400a3905e6b257000f844f000000833d58b97100000f84080000006a00ff159c087200833d5c"
            "b97100000f840c000000a1d2b2570050ff15a4087200833d60b97100000f8414000000a12c936e0050a1d2b2570050e8"
            "9cc5ffff83c408e9520200008b45088b400a8b4d0c8b098d0c898d0c89c6844844d45500018b450c8b008d04808d0480"
            "ff0c453cd455008b450c8b008d04808d0480833c453cd45500000f85320000008b450c8b0050e8c5d7ffff83c4048b45"
            "0c8b008d04808d04808a044551d4550025ff000000a8010f8405000000e84e100000e9d70100008b450c8b00506a008b"
            "45088b400a506a006a09e811f8ffff83c414e9b7010000e9b2010000e9ad010000833df2b25700000f84110000008d45"
            "d8508b45fc50ff15f2b2570083c4088d45d8506a008b45088b400a506a006a04e8cbf7ffff83c414e9710100008b45f0"
            "c7401401000000a140d555008b4df08941108b45088b400a8d04408d3cc550d555008b75f0b906000000f3a5ff054cd5"
            "5500a14cd55500390548d555000f8f28000000833db0d55500000f841b000000833d48d55500000f840e0000006830d5"
            "5500ff15b0d5550083c404e9fe000000833dfab25700000f84180000008d45d8508b45f483c004508b450850ff15fab2"
            "570083c40c8b45d8508b45e4506a008b45088b400a506a006a06e811f7ffff83c418e9b7000000833db0db5500000f84"
            "1a0000008b450c50b8b0db550083c004508b450850ff15b0db550083c40ce98b000000833df2b25700000f8411000000"
            "8d45d8508b45fc50ff15f2b2570083c408e968000000833df6b25700000f84110000008b450c508b450850ff15f6b257"
            "0083c408e945000000e940000000837dcc0a0f87ceffffff8b45ccff2485c2755000"))
        self.assert_bytes_at_va(0x005075C2, bytes.fromhex("057350003c74500086755000417450007d745000f074500037755000637550009c7350003774500017745000"))

    def test_wave136_network_window_position_bytes(self):
        # Complete 142-byte body of FUN_00503930, including dead first
        # GetClientRect, metric adjustment, desktop rectangle and SetWindowPos.
        self.assert_bytes_at_va(0x00503930, bytes.fromhex("558bec83ec205356578d45f0508b450c50ff15d00772008d45e0508b450850ff15d00772006a08ff15e808720003c00145ec6a04ff15e80872000145ec6a07ff15e808720003c00145e88d45f050ff15a808720050ff15d00772006a016a006a008b45fc2b45ecb90300000099f7f9508b45f82b45e8992bc2c1f801506a008b450850ff15f40772005f5e5bc9c3"))

    def test_wave135_network_slot_global_free_bytes(self):
        # Complete 94-byte body of FUN_00504bb0, including the 50-byte slot
        # stride, GlobalFree boundary and active-dword clear.
        self.assert_bytes_at_va(0x00504BB0, bytes.fromhex("558bec5356578b45088d04808d0480833c4530d45500000f843a0000008b45088d04808d04808b04454cd4550050ff15040672008b45088d04808d0480c7044530d4550000000000b801000000e90c000000e90700000033c0e900000000"))

    def test_wave134_network_dialog_end_bytes(self):
        # Complete 38-byte body of FUN_00508460.
        self.assert_bytes_at_va(0x00508460, bytes.fromhex("558bec535657833da0c65600000f840e0000006a00a1a0c6560050ff15740872005f5e5bc9c3"))

    def test_wave133_directplay_send_retry_bytes(self):
        # Complete 185-byte body of FUN_00538510. It starts at HRESULT
        # 0x80004005, increments it for payload type 3, retries the
        # DirectPlay vtable +0x68 send at most ten times, and uses the
        # compiled-out diagnostic plus Sleep(200) lane after each failure.
        self.assert_bytes_at_va(0x00538510, bytes.fromhex(
            "558bec83ec08535657c745fc05400080c745f80a0000008b45148a0025ff00000083f8030f851000000068acea7100e8cc"
            "15fdff83c404ff45fc833da4ea7100000f8465000000837dfc000f8d5b000000837df8000f84510000008b4518508b45"
            "14508b4510508b450c508b450850a1a4ea710050a1a4ea71008b00ff50688945fcff4df8837dfc000f8d1800000068b8"
            "ea7100e86715fdff83c40468c8000000ff15f0057200e99bffffff8b45fce9000000005f5e5bc9c3"))

    def test_wave132_network_callbacks_and_diagnostic_bytes(self):
        # Complete oracle bodies for wave-132 network helpers. FUN_00509b10
        # is an empty compiled-out diagnostic boundary. FUN_00506700 writes
        # the callback slot, first slot, then third slot; FUN_00506730,
        # FUN_00506750 and FUN_00506770 write those slots individually.
        self.assert_bytes_at_va(0x00509B10, bytes.fromhex("558bec5356575f5e5bc9c3"))
        self.assert_bytes_at_va(0x00506700, bytes.fromhex(
            "558bec5356578b450ca3f6b257008b4508a3f2b257008b4510a3fab257005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00506730, bytes.fromhex("558bec5356578b4508a3f2b257005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00506750, bytes.fromhex("558bec5356578b4508a3f6b257005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00506770, bytes.fromhex("558bec5356578b4508a3fab257005f5e5bc9c3"))

    def test_wave131_network_player_slots_reset_bytes(self):
        # Complete 81-byte body of FUN_005080d0. It resets the seven network
        # player-slot dwords at 0x0055dbe4 through 0x0055dbfc to -1.
        self.assert_bytes_at_va(0x005080D0, bytes.fromhex(
            "558bec535657c705e4db5500ffffffffc705e8db5500ffffffffc705ecdb5500ffffffffc705f0db5500ffffffff"
            "c705f4db5500ffffffffc705f8db5500ffffffffc705fcdb5500ffffffff5f5e5bc9c3"))

    def test_wave129_restart_speech_sound_bytes(self):
        # Complete 265-byte body of FUN_004b2e70. It suppresses duplicate
        # restart requests, invokes FUN_004b2f80, copies the speech list on
        # success, starts timer 0x47, closes media, subtracts nine from the
        # sound level, plays the built wave, stores the restart sound id, and
        # reaches the end-of-play speech pause except on the duplicate lane.
        self.assert_bytes_at_va(0x004B2E70, bytes.fromhex(
            "558bec83ec6453565733c066a154476b00f6c4010f84d3000000a160af5c003945080f851c000000833d58b26100000f"
            "850f000000837d0cff0f8405000000e9c00000008b450c506870af5c008b450850e8ba00000083c40c0fbec083f8010f"
            "857b0000006870af5c008d459c50e8ab6c080083c4088d459c5068c0927100e89a6c080083c4088d459c5068f8917100"
            "e8896c080083c408c70554b2610000000000a148b26100a3ec9171006a006a646a47a12c936e0050ff1580087200c705"
            "58b2610000000000e873090000832d14b15c00096a0768e0b05c00e8366b08008b4508a360af5c00e90a000000c70558"
            "b261000000000068c0937100e86f52000083c4045f5e5bc9c3"))

    def test_wave123_speech_fragment_fover_bytes(self):
        self.assert_bytes_at_va(0x004B69E0, bytes.fromhex(
            "558bec83ec2453565768a09571008d45e050e89731080083c4086a0a8d45f4508b450850e89d31080083c40c8d45f4508d45e050e89331080083c4080fbe45108945dce96200000068a89571008d45e050e87631080083c408e97300000068ac9571008d45e050e86031080083c408e95d00000068b09571008d45e050e84a31080083c408e94700000068b49571008d45e050e83431080083c408e931000000e92c000000e927000000ff4ddc837ddc030f871a0000008b45dcff2485a16a4b00286a4b003e6a4b00546a4b006a6a4b0068b89571008d45e050e8ed30080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8b230080083c408e9110000008d45e0506870af5c00e8ba30080083c4085f5e5bc9c3"))

    def test_wave123_speech_fragment_time_bytes(self):
        self.assert_bytes_at_va(0x004B7C00, bytes.fromhex(
            "558bec83ec2453565768a09771008d45e050e8771f080083c4086a0a8d45f4508b450850e87d1f080083c40c8d45f4508d45e050e8731f080083c4080fbe45108945dce96200000068a89771008d45e050e8561f080083c408e97300000068ac9771008d45e050e8401f080083c408e95d00000068b09771008d45e050e82a1f080083c408e94700000068b49771008d45e050e8141f080083c408e931000000e92c000000e927000000ff4ddc837ddc030f871a0000008b45dcff2485c17c4b00487c4b005e7c4b00747c4b008a7c4b0068b89771008d45e050e8cd1e080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8921e080083c408e9110000008d45e0506870af5c00e89a1e080083c4085f5e5bc9c3"))

    def test_wave123_speech_fragment_fspin_bytes(self):
        self.assert_bytes_at_va(0x004B6B00, bytes.fromhex(
            "558bec83ec2053565768c09571008d45e050e87730080083c4086a0a8d45f4508b450850e87d30080083c40c8d45f4508d45e050e87330080083c40868c89571008d45e050e86230080083c4080fbe450c85c00f85160000008d45e0506870af5c00e82730080083c408e9110000008d45e0506870af5c00e82f30080083c4085f5e5bc9c3"))

    def test_wave123_speech_fragment_fblow_bytes(self):
        self.assert_bytes_at_va(0x004B6B90, bytes.fromhex(
            "558bec83ec2053565768d09571008d45e050e8e72f080083c4086a0a8d45f4508b450850e8ed2f080083c40c8d45f4508d45e050e8e32f080083c40868d89571008d45e050e8d22f080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8972f080083c408e9110000008d45e0506870af5c00e89f2f080083c4085f5e5bc9c3"))

    def test_wave122_speech_status_bytes(self):
        self.assert_bytes_at_va(0x004B8200, bytes.fromhex(
            "558bec81ecc8000000535657a160af5c0050a158b261005068589871008d8538ffffff50e89b19080083c4108d8538ffffff50a12c936e0050ff156c0872005f5e5bc9c3"))

    def test_wave121_speech_fragment_race_bytes(self):
        self.assert_bytes_at_va(0x004B79B0, bytes.fromhex(
            "558bec83ec2453565768609771008d45e050e8c721080083c408837d08000f8e220000006a0a8d45f4508b450850e8c321080083c40c8d45f4508d45e050e8b921080083c4080fbe45108945dce96200000068689771008d45e050e89c21080083c408e973000000686c9771008d45e050e88621080083c408e95d00000068709771008d45e050e87021080083c408e94700000068749771008d45e050e85a21080083c408e931000000e92c000000e927000000ff4ddc837ddc030f871a0000008b45dcff24857b7a4b00027a4b00187a4b002e7a4b00447a4b0068789771008d45e050e81321080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8d820080083c408e9110000008d45e0506870af5c00e8e020080083c4085f5e5bc9c3"))

    def test_wave120_speech_fragment_qual_bytes(self):
        self.assert_bytes_at_va(0x004B7640, bytes.fromhex(
            "558bec83ec2453565768009771008d45e050e83725080083c4086a0a8d45f4508b450850e83d25080083c40c8d45f4508d45e050e83325080083c4080fbe45108945dce93600000068089771008d45e050e81625080083c408e939000000680c9771008d45e050e80025080083c408e923000000e91e000000e919000000837ddc010f84c0ffffff837ddc020f84ccffffffe90000000068109771008d45e050e8c724080083c4080fbe450c85c00f85160000008d45e0506870af5c00e88c24080083c408e9110000008d45e0506870af5c00e89424080083c4085f5e5bc9c3"))

    def test_wave120_speech_fragment_seas_bytes(self):
        self.assert_bytes_at_va(0x004B77B0, bytes.fromhex(
            "558bec83ec2453565768289771008d45e050e8c723080083c4086a0a8d45f4508b450850e8cd23080083c40c8d45f4508d45e050e8c323080083c4080fbe45108945dce93600000068309771008d45e050e8a623080083c408e93900000068349771008d45e050e89023080083c408e923000000e91e000000e919000000837ddc010f84c0ffffff837ddc020f84ccffffffe90000000068389771008d45e050e85723080083c4080fbe450c85c00f85160000008d45e0506870af5c00e81c23080083c408e9110000008d45e0506870af5c00e82423080083c4085f5e5bc9c3"))

    def test_wave119_speech_fragment_pit_bytes(self):
        self.assert_bytes_at_va(0x004B68C0, bytes.fromhex(
            "558bec83ec2453565768809571008d45e050e8b732080083c4086a0a8d45f4508b450850e8bd32080083c40c8d45f4508d45e050e8b332080083c4080fbe45108945dce96200000068849571008d45e050e89632080083c408e97300000068889571008d45e050e88032080083c408e95d000000688c9571008d45e050e86a32080083c408e94700000068909571008d45e050e85432080083c408e931000000e92c000000e927000000ff4ddc837ddc030f871a0000008b45dcff248581694b0008694b001e694b0034694b004a694b0068949571008d45e050e80d32080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8d231080083c408e9110000008d45e0506870af5c00e8da31080083c4085f5e5bc9c3"))

    def test_wave119_speech_fragment_ftyre_bytes(self):
        self.assert_bytes_at_va(0x004B6C20, bytes.fromhex(
            "558bec83ec2453565768e09571008d45e050e8572f080083c4086a0a8d45f4508b450850e85d2f080083c40c8d45f4508d45e050e8532f080083c4080fbe45108945dce96200000068e89571008d45e050e8362f080083c408e97300000068ec9571008d45e050e8202f080083c408e95d00000068f09571008d45e050e80a2f080083c408e94700000068f49571008d45e050e8f42e080083c408e931000000e92c000000e927000000ff4ddc837ddc030f871a0000008b45dcff2485e16c4b00686c4b007e6c4b00946c4b00aa6c4b0068f89571008d45e050e8ad2e080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8722e080083c408e9110000008d45e0506870af5c00e87a2e080083c4085f5e5bc9c3"))

    def test_wave119_speech_fragment_reti_bytes(self):
        self.assert_bytes_at_va(0x004B7010, bytes.fromhex(
            "558bec83ec2453565768509671008d45e050e8672b080083c4086a0a8d45f4508b450850e86d2b080083c40c8d45f4508d45e050e8632b080083c4080fbe45108945dce96200000068589671008d45e050e8462b080083c408e973000000685c9671008d45e050e8302b080083c408e95d00000068609671008d45e050e81a2b080083c408e94700000068649671008d45e050e8042b080083c408e931000000e92c000000e927000000ff4ddc837ddc030f871a0000008b45dcff2485d1704b0058704b006e704b0084704b009a704b0068689671008d45e050e8bd2a080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8822a080083c408e9110000008d45e0506870af5c00e88a2a080083c4085f5e5bc9c3"))

    def test_wave119_speech_fragment_early_bytes(self):
        self.assert_bytes_at_va(0x004B71C0, bytes.fromhex(
            "558bec83ec2453565768809671008d45e050e8b729080083c4086a0a8d45f4508b450850e8bd29080083c40c8d45f4508d45e050e8b329080083c4080fbe45108945dce96200000068889671008d45e050e89629080083c408e973000000688c9671008d45e050e88029080083c408e95d00000068909671008d45e050e86a29080083c408e94700000068949671008d45e050e85429080083c408e931000000e92c000000e927000000ff4ddc837ddc030f871a0000008b45dcff248581724b0008724b001e724b0034724b004a724b0068989671008d45e050e80d29080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8d228080083c408e9110000008d45e0506870af5c00e8da28080083c4085f5e5bc9c3"))

    def test_wave119_speech_fragment_midd_bytes(self):
        self.assert_bytes_at_va(0x004B72E0, bytes.fromhex(
            "558bec83ec2453565768a09671008d45e050e89728080083c4086a0a8d45f4508b450850e89d28080083c40c8d45f4508d45e050e89328080083c4080fbe45108945dce96200000068a89671008d45e050e87628080083c408e97300000068ac9671008d45e050e86028080083c408e95d00000068b09671008d45e050e84a28080083c408e94700000068b49671008d45e050e83428080083c408e931000000e92c000000e927000000ff4ddc837ddc030f871a0000008b45dcff2485a1734b0028734b003e734b0054734b006a734b0068b89671008d45e050e8ed27080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8b227080083c408e9110000008d45e0506870af5c00e8ba27080083c4085f5e5bc9c3"))

    def test_wave119_speech_fragment_endd_bytes(self):
        self.assert_bytes_at_va(0x004B7400, bytes.fromhex(
            "558bec83ec2453565768c09671008d45e050e87727080083c4086a0a8d45f4508b450850e87d27080083c40c8d45f4508d45e050e87327080083c4080fbe45108945dce96200000068c89671008d45e050e85627080083c408e97300000068cc9671008d45e050e84027080083c408e95d00000068d09671008d45e050e82a27080083c408e94700000068d49671008d45e050e81427080083c408e931000000e92c000000e927000000ff4ddc837ddc030f871a0000008b45dcff2485c1744b0048744b005e744b0074744b008a744b0068d89671008d45e050e8cd26080083c4080fbe450c85c00f85160000008d45e0506870af5c00e89226080083c408e9110000008d45e0506870af5c00e89a26080083c4085f5e5bc9c3"))

    def test_wave119_speech_fragment_send_bytes(self):
        self.assert_bytes_at_va(0x004B7890, bytes.fromhex(
            "558bec83ec2453565768409771008d45e050e8e722080083c4086a0a8d45f4508b450850e8ed22080083c40c8d45f4508d45e050e8e322080083c4080fbe45108945dce96200000068489771008d45e050e8c622080083c408e973000000684c9771008d45e050e8b022080083c408e95d00000068509771008d45e050e89a22080083c408e94700000068549771008d45e050e88422080083c408e931000000e92c000000e927000000ff4ddc837ddc030f871a0000008b45dcff248551794b00d8784b00ee784b0004794b001a794b0068589771008d45e050e83d22080083c4080fbe450c85c00f85160000008d45e0506870af5c00e80222080083c408e9110000008d45e0506870af5c00e80a22080083c4085f5e5bc9c3"))

    def test_wave119_speech_fragment_rend_bytes(self):
        self.assert_bytes_at_va(0x004B7AE0, bytes.fromhex(
            "558bec83ec2453565768809771008d45e050e89720080083c4086a0a8d45f4508b450850e89d20080083c40c8d45f4508d45e050e89320080083c4080fbe45108945dce96200000068889771008d45e050e87620080083c408e973000000688c9771008d45e050e86020080083c408e95d00000068909771008d45e050e84a20080083c408e94700000068949771008d45e050e83420080083c408e931000000e92c000000e927000000ff4ddc837ddc030f871a0000008b45dcff2485a17b4b00287b4b003e7b4b00547b4b006a7b4b0068989771008d45e050e8ed1f080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8b21f080083c408e9110000008d45e0506870af5c00e8ba1f080083c4085f5e5bc9c3"))

    def test_wave118_speech_pause_bytes(self):
        self.assert_bytes_at_va(0x004B81E0, bytes.fromhex(
            "558bec81ecc80000005356576a03ff15f00572005f5e5bc9c3"))

    def test_wave117_speech_fragment_lap_bytes(self):
        self.assert_bytes_at_va(0x004B6680, bytes.fromhex(
            "558bec83ec2453565768409571008d45e050e8f734080083c4086a0a8d45f4508b450850e8fd34080083c40c8d45f4508d45e050e8f334080083c4088b45108945dce96200000068449571008d45e050e8d734080083c408e97300000068489571008d45e050e8c134080083c408e95d000000684c9571008d45e050e8ab34080083c408e94700000068509571008d45e050e89534080083c408e931000000e92c000000e927000000ff4ddc837ddc030f871a0000008b45dcff248540674b00c7664b00dd664b00f3664b0009674b0068549571008d45e050e84e34080083c4080fbe450c85c00f85160000008d45e0506870af5c00e81334080083c408e9110000008d45e0506870af5c00e81b34080083c4085f5e5bc9c3"))

    def test_wave117_speech_fragment_fpits_bytes(self):
        self.assert_bytes_at_va(0x004B67A0, bytes.fromhex(
            "558bec83ec2453565768609571008d45e050e8d733080083c4086a0a8d45f4508b450850e8dd33080083c40c8d45f4508d45e050e8d333080083c4080fbe45108945dce96200000068689571008d45e050e8b633080083c408e973000000686c9571008d45e050e8a033080083c408e95d00000068709571008d45e050e88a33080083c408e94700000068749571008d45e050e87433080083c408e931000000e92c000000e927000000ff4ddc837ddc030f871a0000008b45dcff248561684b00e8674b00fe674b0014684b002a684b0068789571008d45e050e82d33080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8f232080083c408e9110000008d45e0506870af5c00e8fa32080083c4085f5e5bc9c3"))

    def test_wave116_speech_fragment_ceuro_bytes(self):
        self.assert_bytes_at_va(0x004B7EF0, bytes.fromhex(
            "558bec83ec1853565768f09771008d45ec50e8871c080083c4088b45088945e8e97b01000068f49771008d45ec50e8891c080083c408e9cd01000068f89771008d45ec50e8731c080083c408e9b701000068fc9771008d45ec50e85d1c080083c408e9a101000068009871008d45ec50e8471c080083c408e98b01000068049871008d45ec50e8311c080083c408e97501000068089871008d45ec50e81b1c080083c408e95f010000680c9871008d45ec50e8051c080083c408e94901000068109871008d45ec50e8ef1b080083c408e93301000068149871008d45ec50e8d91b080083c408e91d01000068189871008d45ec50e8c31b080083c408e907010000681c9871008d45ec50e8ad1b080083c408e9f100000068209871008d45ec50e8971b080083c408e9db00000068249871008d45ec50e8811b080083c408e9c500000068289871008d45ec50e86b1b080083c408e9af000000682c9871008d45ec50e8551b080083c408e99900000068309871008d45ec50e83f1b080083c408e98300000068349871008d45ec50e8291b080083c408e96d000000e968000000837de8140f87dbffffff8b45e8ff2485a4804b00157f4b002b7f4b00417f4b00577f4b006d7f4b00837f4b00997f4b00af7f4b00c57f4b00db7f4b00f17f4b0007804b001d804b0033804b0049804b0075804b0075804b0075804b0075804b0075804b005f804b00683c9871008d45ec50e8a61a080083c4080fbe450c85c00f85160000008d45ec506870af5c00e86b1a080083c408e9110000008d45ec506870af5c00e8731a080083c4085f5e5bc9c3"))

    def test_wave115_speech_fragment_th_bytes(self):
        self.assert_bytes_at_va(0x004B7DB0, bytes.fromhex(
            "558bec83ec20535657ff4508837d08100f8e07000000c60560b261000168d09771008d45e050e8b31d080083c4086a0a8d45f4508b450850e8b91d080083c40c8d45f4508d45e050e8af1d080083c40868d49771008d45e050e89e1d080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8631d080083c408e9110000008d45e0506870af5c00e86b1d080083c4085f5e5bc9c3"))

    def test_wave115_speech_fragment_pos_bytes(self):
        self.assert_bytes_at_va(0x004B7E50, bytes.fromhex(
            "558bec83ec20535657ff4508837d08100f8e07000000c60560b261000168e09771008d45e050e8131d080083c4086a0a8d45f4508b450850e8191d080083c40c8d45f4508d45e050e80f1d080083c40868e49771008d45e050e8fe1c080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8c31c080083c408e9110000008d45e0506870af5c00e8cb1c080083c4085f5e5bc9c3"))

    def test_wave115_speech_fragment_g_bytes(self):
        self.assert_bytes_at_va(0x004B8150, bytes.fromhex(
            "558bec83ec2053565768489871008d45e050e8271a080083c408ff4d086a0a8d45f4508b450850e82a1a080083c40c8d45f4508d45e050e8201a080083c408684c9871008d45e050e80f1a080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8d419080083c408e9110000008d45e0506870af5c00e8dc19080083c4085f5e5bc9c3"))

    def test_wave114_speech_fragment_ftwoc_bytes(self):
        self.assert_bytes_at_va(0x004B6D40, bytes.fromhex(
            "558bec83ec2053565768009671008d45e050e8372e080083c4086a0a8d45f4508b450850e83d2e080083c40c8d45f4508d45e050e8332e080083c40868089671008d45e050e8222e080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8e72d080083c408e9110000008d45e0506870af5c00e8ef2d080083c4085f5e5bc9c3"))

    def test_wave114_speech_fragment_ftens_bytes(self):
        self.assert_bytes_at_va(0x004B6DD0, bytes.fromhex(
            "558bec83ec2053565768109671008d45e050e8a72d080083c4086a0a8d45f4508b450850e8ad2d080083c40c8d45f4508d45e050e8a32d080083c40868189671008d45e050e8922d080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8572d080083c408e9110000008d45e0506870af5c00e85f2d080083c4085f5e5bc9c3"))

    def test_wave114_speech_fragment_fcheq_bytes(self):
        self.assert_bytes_at_va(0x004B6E60, bytes.fromhex(
            "558bec83ec2053565768209671008d45e050e8172d080083c4086a0a8d45f4508b450850e81d2d080083c40c8d45f4508d45e050e8132d080083c40868289671008d45e050e8022d080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8c72c080083c408e9110000008d45e0506870af5c00e8cf2c080083c4085f5e5bc9c3"))

    def test_wave114_speech_fragment_false_bytes(self):
        self.assert_bytes_at_va(0x004B6EF0, bytes.fromhex(
            "558bec83ec2053565768309671008d45e050e8872c080083c4086a0a8d45f4508b450850e88d2c080083c40c8d45f4508d45e050e8832c080083c40868389671008d45e050e8722c080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8372c080083c408e9110000008d45e0506870af5c00e83f2c080083c4085f5e5bc9c3"))

    def test_wave114_speech_fragment_stall_bytes(self):
        self.assert_bytes_at_va(0x004B6F80, bytes.fromhex(
            "558bec83ec2053565768409671008d45e050e8f72b080083c4086a0a8d45f4508b450850e8fd2b080083c40c8d45f4508d45e050e8f32b080083c40868489671008d45e050e8e22b080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8a72b080083c408e9110000008d45e0506870af5c00e8af2b080083c4085f5e5bc9c3"))

    def test_wave114_speech_fragment_pass_bytes(self):
        self.assert_bytes_at_va(0x004B7130, bytes.fromhex(
            "558bec83ec2053565768709671008d45e050e8472a080083c4086a0a8d45f4508b450850e84d2a080083c40c8d45f4508d45e050e8432a080083c40868789671008d45e050e8322a080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8f729080083c408e9110000008d45e0506870af5c00e8ff29080083c4085f5e5bc9c3"))

    def test_wave114_speech_fragment_weat_bytes(self):
        self.assert_bytes_at_va(0x004B7520, bytes.fromhex(
            "558bec83ec2053565768e09671008d45e050e85726080083c4086a0a8d45f4508b450850e85d26080083c40c8d45f4508d45e050e85326080083c40868e89671008d45e050e84226080083c4080fbe450c85c00f85160000008d45e0506870af5c00e80726080083c408e9110000008d45e0506870af5c00e80f26080083c4085f5e5bc9c3"))

    def test_wave114_speech_fragment_form_bytes(self):
        self.assert_bytes_at_va(0x004B75B0, bytes.fromhex(
            "558bec83ec2053565768f09671008d45e050e8c725080083c4086a0a8d45f4508b450850e8cd25080083c40c8d45f4508d45e050e8c325080083c40868f89671008d45e050e8b225080083c4080fbe450c85c00f85160000008d45e0506870af5c00e87725080083c408e9110000008d45e0506870af5c00e87f25080083c4085f5e5bc9c3"))

    def test_wave114_speech_fragment_intro_bytes(self):
        self.assert_bytes_at_va(0x004B7720, bytes.fromhex(
            "558bec83ec2053565768189771008d45e050e85724080083c4086a0a8d45f4508b450850e85d24080083c40c8d45f4508d45e050e85324080083c40868209771008d45e050e84224080083c4080fbe450c85c00f85160000008d45e0506870af5c00e80724080083c408e9110000008d45e0506870af5c00e80f24080083c4085f5e5bc9c3"))

    def test_wave114_speech_fragment_ord_bytes(self):
        self.assert_bytes_at_va(0x004B7D20, bytes.fromhex(
            "558bec83ec2053565768c09771008d45e050e8571e080083c4086a0a8d45f4508b450850e85d1e080083c40c8d45f4508d45e050e8531e080083c40868c49771008d45e050e8421e080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8071e080083c408e9110000008d45e0506870af5c00e80f1e080083c4085f5e5bc9c3"))

    def test_wave113_speech_fragment_d_bytes(self):
        self.assert_bytes_at_va(0x004B6450, bytes.fromhex(
            "558bec83ec2053565768089571008d45e050e82737080083c4086a0a8d45f4508b450850e82d37080083c40c8d45f4508d45e050e82337080083c408680c9571008d45e050e81237080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8d736080083c408e9110000008d45e0506870af5c00e8df36080083c4085f5e5bc9c3"))

    def test_wave113_speech_fragment_and_bytes(self):
        self.assert_bytes_at_va(0x004B64E0, bytes.fromhex(
            "558bec83ec2053565768189571008d45e050e89736080083c4086a0a8d45f4508b450850e89d36080083c40c8d45f4508d45e050e89336080083c408681c9571008d45e050e88236080083c4080fbe450c85c00f85160000008d45e0506870af5c00e84736080083c408e9110000008d45e0506870af5c00e84f36080083c4085f5e5bc9c3"))

    def test_wave113_speech_fragment_t_bytes(self):
        self.assert_bytes_at_va(0x004B6570, bytes.fromhex(
            "558bec83ec2053565768289571008d45e050e80736080083c4086a0a8d45f4508b450850e80d36080083c40c8d45f4508d45e050e80336080083c408682c9571008d45e050e8f235080083c4080fbe450c85c00f85160000008d45e0506870af5c00e8b735080083c408e9110000008d45e0506870af5c00e8bf35080083c4085f5e5bc9c3"))

    def test_wave113_speech_fragment_plain_bytes(self):
        self.assert_bytes_at_va(0x004B6600, bytes.fromhex(
            "558bec83ec205356576a0a8d45f4508b450850e88e35080083c40c8d45f4508d45e050e86635080083c40868389571008d45e050e87335080083c4080fbe450c85c00f85160000008d45e0506870af5c00e83835080083c408e9110000008d45e0506870af5c00e84035080083c4085f5e5bc9c3"))

    def test_wave111_command_processor_bytes(self):
        # Complete 3,206-byte FUN_00517340 through the epilogue at VA
        # 0x00517fc5. The exported function-size field's 3,066-byte value
        # stops inside the commentary jump table and is not the complete body.
        self.assert_bytes_at_va(0x00517340, bytes.fromhex(
            "558bec81ec34020000535657c78524ffffffffffffffc78530ffffffffffffffc745fc00000000c745fc00000000a188746400c1e0048a80a0de6600a2d0106500a188746400c1e0048b80a4de6600898520ffffffa188746400c1e0048b80a8de6600898528ffffffc7852cffffff00000000e906000000ff852cffffff8b852cffffff3905887464000f8e5f0000008b852cffffffc1e00433c98a0dd01065003988a0de66000f853d0000008b852cffffffc1e0048b8d20ffffff3988a4de66000f85220000008b852cffffffc1e0048b8d28ffffff3988a8de66000f8507000000c745fc01000000e989ffffff837dfc000f841e000000ff0588746400e80c9a00003b05887464000f8f0700000033c0e96a0b0000837dfc010f8406ffffff83bd28ffffffff0f84230000008b8528ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf440824898530ffffff83bd20ffffffff0f84230000008b8520ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf440824898524ffffffe88a9900003b05887464000f8f0700000033c0e9e80a000033c0a0d010650083f8030f8507000000c605d01065000133c0a0d01065008985d4fdffffe9880200008b8530ffffff8bc88d04c08d04818d04808d048003c18a048533eb690025ff00000083c041508b8524ffffff8bc88d04c08d04818d04808d048003c18a048533eb690025ff00000083c0415068d8bf71008d8534ffffff50e86526020083c410e96b0200008b8530ffffff8bc88d04c08d04818d04808d048003c18a048533eb690025ff00000083c041508b8524ffffff8bc88d04c08d04818d04808d048003c18a048533eb690025ff00000083c0415068ecbf71008d8534ffffff50e80026020083c410e9060200008b8524ffffff8bc88d04c08d04818d04808d048003c18a048533eb690025ff00000083c041506800c071008d8534ffffff50e8c125020083c40ce9c70100008b8524ffffff8bc88d04c08d04818d04808d048003c18a048533eb690025ff00000083c041506814c071008d8534ffffff50e88225020083c40ce9880100008b8524ffffff8bc88d04c08d04818d04808d048003c18a048533eb690025ff00000083c041506828c071008d8534ffffff50e84325020083c40ce9490100008b8524ffffff8bc88d04c08d04818d04808d048003c18a048533eb690025ff00000083c04150683cc071008d8534ffffff50e80425020083c40ce90a0100008b8524ffffff8bc88d04c08d04818d04808d048003c18a048533eb690025ff00000083c041506850c071008d8534ffffff50e8c524020083c40ce9cb0000008b8524ffffff8bc88d04c08d04818d04808d048003c18a048533eb690025ff00000083c041506864c071008d8534ffffff50e88624020083c40ce98c0000008b8524ffffff8bc88d04c08d04818d04808d048003c18a048533eb690025ff00000083c041506878c071008d8534ffffff50e84724020083c40ce94d000000e948000000ff8dd4fdffff83bdd4fdffff090f87350000008b85d4fdffffff2485aa775100027551008976510002755100c87651004677510007775100cc7551000b7651004a765100677551006840df54008d8534ffffff50e88f24020083c40885c00f850700000033c0e9cc07000068a08151006a006a53689b0000006a0a688cc071008d8534ffffff50e8ea5afdff83c41c85c00f850c00000033c0e999070000e9840700008d8534ffffff506840df5400e85023020083c40833c0a0d01065008985d0fdffffe9fd02000068ff00000068e0ac6d006820240000a148736f0050ff15a0087200c785f0fdffffe0ac6d008b8528ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf44082250e8150fefff83c404508b8520ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf44082250e8ee0eefff83c404508b85f0fdffff508d85f4fdffff50e8eb22020083c410e9b702000068ff00000068e0ac6d00681e240000a148736f0050ff15a0087200c785ecfdffffe0ac6d008b8528ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf44082250e8870eefff83c404508b85ecfdffff508d85f4fdffff50e88422020083c40ce95002000068ff00000068e0ac6d006824240000a148736f0050ff15a0087200c785e8fdffffe0ac6d008b8520ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf44082250e8200eefff83c404508b85e8fdffff508d85f4fdffff50e81d22020083c40ce9e901000068ff00000068e0ac6d006821240000a148736f0050ff15a0087200c785e4fdffffe0ac6d008b8520ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf44082250e8b90defff83c404508b85e4fdffff508d85f4fdffff50e8b621020083c40ce98201000068ff00000068e0ac6d006822240000a148736f0050ff15a0087200c785e0fdffffe0ac6d008b8520ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf44082250e8520defff83c404508b85e0fdffff508d85f4fdffff50e84f21020083c40ce91b01000068ff00000068e0ac6d006823240000a148736f0050ff15a0087200c785dcfdffffe0ac6d008b8520ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf44082250e8eb0cefff83c404508b85dcfdffff508d85f4fdffff50e8e820020083c40ce9b400000068ff00000068e0ac6d00681f240000a148736f0050ff15a0087200c785d8fdffffe0ac6d008b8520ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf44082250e8840cefff83c404508b85d8fdffff508d85f4fdffff50e88120020083c40ce94d000000e948000000ff8dd0fdffff83bdd0fdffff090f8781ffffff8b85d0fdffffff2485707b5100e1785100e47a5100e47a5100e47a5100e47a510053785100af795100167a51007d7a510048795100c605f8d46d000b6a0e6a10683b010000685e010000689e000000e8b9fff0ff83c4146a00686001000068400100008d85f4fdffff50e82ec1eeff83c410685e0100006a7da180736f00506a14687f010000685e0100006a7da1d0ac6d0050e8571f020033c0a0d01065008985ccfdffffe95c0300006a006a008b8528ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf4408228bc8c1e0032bc18d04808d04802bc10fbe8020db6a00508b8520ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf4408228bc8c1e0032bc18d04808d04802bc10fbe8020db6a00506a016a016a3ce88cc3f9ff83c41ce9250300006a006a006a008b8528ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf4408228bc8c1e0032bc18d04808d04802bc10fbe8020db6a00506a016a016a37e83fc3f9ff83c41ce9d80200006a006a006a008b8520ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf4408228bc8c1e0032bc18d04808d04802bc10fbe8020db6a00506a016a016a38e8f2c2f9ff83c41ce98b0200006a006a008b8520ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf4408248bc88d04c08d04818d04808d048003c18a048530eb690025ff000000508b8520ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf4408228bc8c1e0032bc18d04808d04802bc10fbe8020db6a00506a016a016a34e86dc2f9ff83c41ce9060200006a006a008b8520ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf4408248bc88d04c08d04818d04808d048003c18a048530eb690025ff000000508b8520ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf4408228bc8c1e0032bc18d04808d04802bc10fbe8020db6a00506a016a016a35e8e8c1f9ff83c41ce9810100006a006a006a008b8520ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf4408228bc8c1e0032bc18d04808d04802bc10fbe8020db6a00506a016a016a36e89bc1f9ff83c41ce9340100006a006a006a008b8520ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf4408228bc8c1e0032bc18d04808d04802bc10fbe8020db6a00506a016a016a3ae84ec1f9ff83c41ce9e70000006a006a006a008b8520ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf4408228bc8c1e0032bc18d04808d04802bc10fbe8020db6a00506a016a016a3be801c1f9ff83c41ce99a0000006a006a006a008b8520ffffff8bc8c1e00903c103c18d04408b0da88b63000fbf4408228bc8c1e0032bc18d04808d04802bc10fbe8020db6a00506a016a016a39e8b4c0f9ff83c41ce94d000000e948000000ff8dccfdffff83bdccfdffff090f879bffffff8b85ccfdffffff2485897f51008c7c5100177f5100177f51007d7e5100ca7e51000d7c5100267d5100ab7d5100307e5100d97c5100ff0588746400b801000000e9000000005f5e5bc9c3"))

    def test_wave110_media_play_open_bytes(self):
        # Complete 439-byte FUN_004ed300. The flag test is byte arg6+1 bit 1
        # (bit 0x200 of the dword), the special flisb.fli comparison is
        # case-insensitive, and playback success requires the final helper to
        # return exactly one.
        self.assert_bytes_at_va(0x004ED300, bytes.fromhex(
            "558bec83ec045356576a00e8000a000083c4048b4520a37c045b00c705b4045b0000000000c705ec035b00000000008b451ca3bc045b008b45085068f0035b00e86b08000083c4088945fc837dfc000f8c560100008b450c50e8520f000083c40485c00f8e4201000068d0045b00e8fd15000083c40485c00f85110000006a01e88b09000083c40433c0e92301000068d0045b0068000100006a00a1d0ac6d0050e8a6c70400f6451d020f842b00000066c70578045b00000066c7057a045b000000c705b8045b00a0000000c705c4045b0082000000e9220000008b4514a3b8045b008b4518a3c4045b0066c70578045b00000066c7057a045b000000c705b0045b0000000000c705d4085b0000000000a180045b00a3d8035b0033c066a1f8035b00a3d0085b0033c066a1fa035b00a3840a5b00c705ccb17100f0035b00a1ccb17100668b400625ffff0000a3dc085b0068d0b171008b450850e80eca040083c40885c00f850a000000c705dc085b0027000000c705ac045b0001000000e84c0a0000b8e803000099f77d1066a3dc035b00e84800000083f8010f850a000000b801000000e90700000033c0e9000000005f5e5bc9c3"))

    def test_wave109_weather_status_draw_bytes(self):
        # Complete 461-byte FUN_00517fd0. The 25-dword local table is indexed
        # as target*5+current; transition values 0..3 select resource IDs
        # 0x26b6..0x26b9. The leading focus call executes before the command
        # byte gate, and the body draws weat<target+1>.pcx plus the bordered
        # weather-status panel.
        self.assert_bytes_at_va(0x00517FD0, bytes.fromhex(
            "558bec81ec84000000535657c7459c00000000c745a000000000c745a401000000c745a801000000c745ac01000000c745b000000000c745b400000000c745b801000000c745bc01000000c745c001000000c745c403000000c745c803000000c745cc02000000c745d002000000c745d402000000c745d803000000c745dc03000000c745e002000000c745e402000000c745e802000000c745ec03000000c745f003000000c745f402000000c745f802000000c745fc020000006a00e84ed0fdff83c40433c0a0d010650089857cffffffe9df000000c605f8d46d000b0fbe05b6d3660040506898c071008d458450e8ff1a020083c40c6a348d458450e8ad9cefff83c408c74598020100006a198b459883c01050683d0100008b459850689d000000e8a7fceeff83c4146a006a0b6a0b8b459883c01050683d0100008b459850689d000000e8c4fceeff83c41cc605f8d46d000b68ff00000068e0ac6d000fbe05ca5f64000fbe0db6d36600c1e1028d0c898d04818b44059c05b626000050a148736f0050ff15a0087200c74580e0ac6d006a008b4598405068a00000008b458050e827b8eeff83c410e917000000e91200000083bd7cffffff140f8414ffffffe9000000005f5e5bc9c3"))

    def test_wave108_command_media_callback_bytes(self):
        # Complete 83-byte FUN_005181a0. Network mode enters only when the
        # record-base callback dword is exactly VA 0x00481250 and the busy
        # dword is zero. A zero command-processor result writes command byte
        # 1 before calling FUN_00518200.
        self.assert_bytes_at_va(0x005181A0, bytes.fromhex(
            "558bec535657833deeb25700000f8422000000813de0ab5800501248000f850d000000833d78be7100000f8405000000e919000000e866f1ffff85c00f850c000000c605d010650001e8120000005f5e5bc9c3"))

    def test_wave107_record_show_window_bytes(self):
        # Complete 199-byte FUN_004f5610. The strength-reduced record stride
        # is 21,850 bytes. Record +0x0c is the window handle and record +8 is
        # the active gate. Record +0 value 1 additionally requires mode byte
        # 0x006e8ef0 == 11 and dword 0x00695f00 == VA 0x00481250 before the
        # indirect USER32 ShowWindow(handle,5) call.
        self.assert_bytes_at_va(0x004F5610, bytes.fromhex(
            "558bec535657837d08000f8cb20000008b45088bc8c1e0038d04408d04818d04"
            "c003c18d048083bc80ccab5800000f848e0000008b45088bc8c1e0038d04408d"
            "04818d04c003c18d048083bc80c8ab5800000f846a0000008b45088bc8c1e003"
            "8d04408d04818d04c003c18d048083bc80c0ab5800010f85200000000fbe05f0"
            "8e6e0083f80b0f8536000000813d005f6900501248000f85260000006a058b45"
            "088bc8c1e0038d04408d04818d04c003c18d04808b8480ccab580050ff15f408"
            "72005f5e5bc9c3"))

    def test_wave106_driver_name_lookup_bytes(self):
        # Complete 161-byte FUN_004087b0. The driver index multiplication is
        # exactly 174 after strength reduction. Both special-name branches
        # narrow their transformed index through the signed byte local before
        # multiplication; in particular positive encoded bytes above 0x4e use
        # (int8_t)(0xff - encoded), not the wider positive integer difference.
        self.assert_bytes_at_va(0x004087B0, bytes.fromhex(
            "558bec83ec045356578b45088bc8c1e0032bc18d04808d04802bc18a8020db6a"
            "008845fc0fbe45fc85c00f8d240000000fbe45fcf7d88845fcfe4dfc0fbe45fc"
            "c1e0028d848040396b00e94d000000e9480000000fbe45fc83f84e0f8e260000"
            "00b8ff0000000fbe4dfc2bc18845fc0fbe45fcc1e0028d848040396b00e91a00"
            "0000e9150000000fbe45fc8bc88d04808d848120166b00e9000000005f5e5bc9"
            "c3"))

    def test_wave105_border_draw_bytes(self):
        self.assert_bytes_at_va(0x00407DE0, bytes.fromhex(
            "558bec535657f64520010f84760000008b4518508b450c508b4510508b450c50"
            "8b450850e827d7ffff83c4148b451c508b451440508b4510508b450c508b4510"
            "50e80ad7ffff83c4148b451c508b4514508b4508508b4514508b451050e8eed6"
            "ffff83c4148b4518508b450c508b4508508b4514508b450850e8d2d6ffff83c4"
            "14e9710000008b451c508b450c508b4510508b450c508b450850e8b1d6ffff83"
            "c4148b4518508b451440508b4510508b450c508b451050e894d6ffff83c4148b"
            "4518508b4514508b4508508b4514508b451050e878d6ffff83c4148b451c508b"
            "450c508b4508508b4514508b450850e85cd6ffff83c4145f5e5bc9c3"))

    def test_wave104_mode_activate_bytes(self):
        self.assert_bytes_at_va(0x00406E20, bytes.fromhex(
            "558bec5356570fbe05f08e6e0083f80a0f8405000000e972000000f64508080f8517000000f6058c507100080f850a0000006a02e82714000083c404c605f08e6e000bc605f8d46d000ae8110b0000c705ec8e6e0000000000c70544e76b0000000000a0008b6e00a2fc537100f64508040f851600000068cb01000068800200006a006a00e8c667040083c4105f5e5bc9c3"))

    def test_wave103_mode_refresh_bytes(self):
        self.assert_bytes_at_va(0x004F55B0, bytes.fromhex(
            "558bec83ec04535657c745fc0100000033c0a020b3710085c00f8423000000e903000000ff45fc837dfc070f8d110000008b45fc50e82600000083c404e9e2ffffffa124b3710050e8e3faffff83c4045f5e5bc9c3"))

    def test_wave102_horizontal_line_strip_bytes(self):
        self.assert_bytes_at_va(0x00407DA0, bytes.fromhex(
            "558bec535657e903000000ff450c8b450c3945140f8c210000008b4518508b450c508b4510508b450c508b450850e85dd7ffff83c414e9d0ffffff5f5e5bc9c3"))

    def test_wave101_mode1_forward_bytes(self):
        self.assert_bytes_at_va(0x00481230, bytes.fromhex(
            "558bec5356578b4508506a01e8cfb20a"
            "0083c4085f5e5bc9c3"))

    def test_wave100_command_cleanup_bytes(self):
        # Complete FUN_00518200 post-command cleanup.
        self.assert_bytes_at_va(0x00518200, bytes.fromhex(
            "558bec53565733c0a094be710085c00f"
            "8405000000e9ef000000c60594be7100"
            "01833deeb25700000f840d0000006888"
            "130000e858fdfeff83c404c60594be71"
            "0000e849b10000e854030000e85fd3fd"
            "ffe8da8b00006a00e883cefdff83c404"
            "33c0a0d010650083f8140f8519000000"
            "6a00e8a9ebeeff83c4046a01e8af8ff6"
            "ff83c404e96900000033c0a0d0106500"
            "83f8010f8c5900000033c0a0d0106500"
            "83f80a0f8f49000000e8b2bcf9ff6a01"
            "e89b77efff83c404680401000068a8c0"
            "7100e8b99aefff83c4086a04e84febee"
            "ff83c404e887a4efffc70560af5c0000"
            "0000006a00e8e667f3ff83c404e8ee8d"
            "f6ffe8b9d2fdffe8a4f2f6ff68007f00"
            "00e84a1bffff83c4045f5e5bc9c3"))

    def test_wave99_fill_helper_bytes(self):
        # Complete FUN_00409ad0 remapped fill and FUN_0049d850 framebuffer copy.
        self.assert_bytes_at_va(0x00409AD0, bytes.fromhex(
            "558bec83ec14535657c745f800000000"
            "a1f0756b008945fca1f4d46d008945ec"
            "8b450c8d0480c1e0070345080145fc8b"
            "450c8d0480c1e0070345080145ecc745"
            "f000000000e903000000ff45f08b4514"
            "3945f00f8d66000000c745f400000000"
            "e903000000ff45f48b45103945f40f8d"
            "240000008b45fc8a0025ff0000008b4d"
            "188a8408e0d66b008b4dec8801ff45fc"
            "ff45ece9cdffffff8145fc8002000033"
            "c02b4510f7d82945fc8145ec80020000"
            "33c02b4510f7d82945ece98bffffff5f"
            "5e5bc9c3"))
        self.assert_bytes_at_va(0x0049D850, bytes.fromhex(
            "558bec83ec10535657a1f0756b008945"
            "fca1f4d46d008945f8c745f000000000"
            "8b450c8d0480c1e0070345088945f4e9"
            "03000000ff4d14837d14000f8c480000"
            "008b45108945f0e903000000ff4df083"
            "7df0000f8c1a0000008b45f48b4dfc8a"
            "04088b4df48b55f8880411ff45f4e9d9"
            "ffffff8145f47f02000033c02b4510f7"
            "d82945f4e9abffffff5f5e5bc9c3"))

    def test_wave98_type3_text_draw_bytes(self):
        # Complete FUN_00470430 type-3 text and border draw helper.
        self.assert_bytes_at_va(0x00470430, bytes.fromhex(
            "558bec83ec1c535657a1a40368008945"
            "f8f6450d020f840c000000c745fc1c00"
            "0000e907000000c745fc0e000000f645"
            "0d010f8430000000a1ac0368002b05a4"
            "03680050a1a80368002b05a003680050"
            "8b45f850a1a00368004050e8c0d30200"
            "83c410e93c000000f6450c200f853200"
            "00006800070000a1ac0368002b05a403"
            "680050a1a80368002b05a003680050a1"
            "a403680050a1a00368004050e8ff95f9"
            "ff83c414f6450c800f851f010000f645"
            "0c010f848d0000006a0ba1a403680050"
            "a1a803680050a1a403680050a1a00368"
            "0050e82950f9ff83c4146a0ba1ac0368"
            "0050a1a803680050a1a403680050a1a8"
            "03680050e80750f9ff83c4146a0aa1ac"
            "03680050a1a003680050a1ac03680050"
            "a1a803680050e8e54ff9ff83c4146a0a"
            "a1a403680050a1a003680050a1ac0368"
            "0050a1a003680050e8c34ff9ff83c414"
            "e9880000006a0aa1a403680050a1a803"
            "680050a1a403680050a1a003680050e8"
            "9c4ff9ff83c4146a0aa1ac03680050a1"
            "a803680050a1a403680050a1a8036800"
            "50e87a4ff9ff83c4146a0ba1ac036800"
            "50a1a003680050a1ac03680050a1a803"
            "680050e8584ff9ff83c4146a0ba1a403"
            "680050a1a003680050a1ac03680050a1"
            "a003680050e8364ff9ff83c414f6450d"
            "010f842a0000006a01a1a80368002b05"
            "a003680050a1b403680083c00c50a1b0"
            "03680050e827d2020083c410e9310000"
            "00f6450c200f85270000006800070000"
            "6a01a1a80368002b05b003680050a1b4"
            "03680050a1b003680050e87194f9ff83"
            "c414f6450c040f84af000000a1b00368"
            "008945eca19c0368008945f0c745f400"
            "0000008b45f08945e8ff4df0837de800"
            "0f8e230000008b45f48945e4ff45f48b"
            "45088b4de48a040850e8623bf9ff83c4"
            "040145ece9caffffff8b450850e8de94"
            "0c0083c4043b059c0368000f870c0000"
            "00c745f405000000e917000000a19c03"
            "68008b4d088a040850e8223bf9ff83c4"
            "048945f46a0ba1b403680083c00c508b"
            "45f40345ec50a1b403680083c00c508b"
            "45ec50e8184ef9ff83c414c605f8d46d"
            "000b6a00a1b403680050a1b003680050"
            "8b450850e86732f9ff83c410f6450c02"
            "0f8420000000a1ac03680050a1a80368"
            "0050a1a403680050a1a003680050e80d"
            "cffdff83c4105f5e5bc9c3"))

    def test_wave97_window_type3_draw_bytes(self):
        self.assert_bytes_at_va(0x0046F3A0, bytes.fromhex(
            "558bec5356578b4508c1e0068b80742f"
            "6900a3a00368008b4508c1e0068b8078"
            "2f6900a3a40368008b4508c1e0068b80"
            "7c2f6900a3a80368008b4508c1e0068b"
            "80802f6900a3ac036800a1a003680083"
            "c005a3b00368008b4508c1e0068b8094"
            "2f6900a3b40368008b450ca3bc036800"
            "c605c8036800008b4514508b451050e8"
            "0c10000083c4085f5e5bc9c3"))

    def test_wave96_type3_draw_bytes(self):
        self.assert_bytes_at_va(0x0046F310, bytes.fromhex(
            "558bec5356578b4508c1e0068b802457"
            "6e00a3a00368008b4508c1e0068b8028"
            "576e00a3a40368008b4508c1e0068b80"
            "2c576e00a3a80368008b4508c1e0068b"
            "8030576e00a3ac036800a1a003680083"
            "c005a3b00368008b4508c1e0068b8044"
            "576e00a3b40368008b450ca3bc036800"
            "c605c8036800008b4514508b451050e8"
            "9c10000083c4085f5e5bc9c3"))

    def test_wave95_palette_entry_probe_bytes(self):
        self.assert_bytes_at_va(0x004112E0, bytes.fromhex(
            "558bec83ec04535657833df43c710000"
            "0f84140000008d45fc506a016a68a1f4"
            "3c710050ff158805720033c08a45fc85"
            "c00f850f000000b801000000e90c0000"
            "00e90700000033c0e9000000005f5e5b"
            "c9c3"))

    def test_wave94_blit_bytes(self):
        # Complete FUN_004091c0 transparent framebuffer blit.
        self.assert_bytes_at_va(0x004091C0, bytes.fromhex(
            "558bec83ec105356578b451c8945f883"
            "7d08000f8d05000000e905010000a1f4"
            "d46d00a3f4a66b00a1f4d46d00a3e0e6"
            "6b00837d0c000f8d05000000e9e20000"
            "008b451403450c3d7f0200000f8e0500"
            "0000e9cc000000837d10000f8d050000"
            "00e9bd0000008b45180345103dcb0100"
            "000f8e05000000e9a70000008b45180f"
            "af45140faf450801451c8b45108d0480"
            "c1e00703450c0105f4a66b00a1f4a66b"
            "008945fcc745f000000000e903000000"
            "ff45f08b45f03945180f8e64000000c7"
            "45f400000000e903000000ff45f48b45"
            "f43945140f8e2d0000008b451c8a0025"
            "ff00000085c00f840d0000008b451c8a"
            "008b0df4a66b008801ff451cff05f4a6"
            "6b00e9c4ffffff33c02b4514f7d82905"
            "f4a66b008105f4a66b0080020000e98d"
            "ffffff5f5e5bc9c3"))

    def test_wave93_sprite_draw_bytes(self):
        # Complete FUN_004097f0 sprite draw helper.
        self.assert_bytes_at_va(0x004097F0, bytes.fromhex(
            "558bec83ec4c535657a1f0756b008945"
            "f88b451c8945fcc745f400a86b00c745"
            "b800000000c745bc00000000c745c000"
            "010000c745c400040000c745c8000500"
            "00c745cc00060000c745d000070000c7"
            "45d400080000c745d800090000c745dc"
            "000c0000c745e0000d0000c745e4000e"
            "0000c745e8000f00008d45b88945b48b"
            "45108d0480c1e00703450c0145f88b45"
            "180faf45140faf45080145fce84f7a00"
            "0085c00f84060000008d45d08945b4c7"
            "45ec00000000e903000000ff45ec8b45"
            "183945ec0f8d9a000000c745f0000000"
            "00e903000000ff45f08b45143945f00f"
            "8d690000008b45fc8a0025ff00000083"
            "f8060f8f3e0000008b45fc8a0025ff00"
            "000085c00f842c0000008b45fc8a0025"
            "ff0000008b4db48b04818b4df88a0981"
            "e1ff0000008a8408e0d66b008b4df488"
            "01e90a0000008b45fc8a008b4df48801"
            "ff45f8ff45fcff45f4e988ffffff8145"
            "f88002000033c02b4514f7d82945f8e9"
            "57ffffff6800a86b008b4518508b4514"
            "508b4510508b450c506a00e850f8ffff"
            "83c4185f5e5bc9c3"))

    def test_wave91_control_draw_bytes(self):
        # Complete FUN_00406830 per-control redraw helper.
        self.assert_bytes_at_va(0x00406830, bytes.fromhex(
            "558bec83ec205356578b4508c1e0068b"
            "8024576e008945ec8b4508c1e0068b80"
            "28576e008945e48b4508c1e0068b8048"
            "576e008945e88b45ec8945f4c745fc00"
            "000000c745f800000000837d08ff0f84"
            "130000008b4508c1e006f6805c576e00"
            "010f8405000000e9f50400008b4508c1"
            "e00683b820576e00040f84960400008b"
            "4508c1e00683b820576e00090f848304"
            "00008b4508c1e00683b820576e000a0f"
            "8470040000f6450c400f84220000008b"
            "4508c1e0068b8040576e008945f0c745"
            "fc01000000c745f801000000e90f0000"
            "008b4508c1e0068b8044576e008945f0"
            "8b4508c1e00683b820576e00080f8426"
            "0000008b4508c1e00683b820576e0010"
            "0f84130000008b4508c1e00683b82057"
            "6e00200f85730000006800b36d006a14"
            "6a148b45e4508b45ec508b45f050e88d"
            "2e000083c418f6450c040f8405000000"
            "e91c0400008b4508c1e0068b8030576e"
            "0040508b4508c1e0068b8058576e0050"
            "8b4508c1e0068b8028576e00508b4508"
            "c1e0068b8024576e0050e8c16c040083"
            "c410e9da030000e9310100008b4508c1"
            "e00683b820576e00020f85860000008b"
            "4508c1e00683b848576e00fe0f857300"
            "00006810fb6d006a206a208b45e4508b"
            "45ec508b45f050e8f42d000083c418f6"
            "450c040f8405000000e9830300008b45"
            "08c1e0068b8030576e0040508b4508c1"
            "e0068b8058576e00508b4508c1e0068b"
            "8028576e00508b4508c1e0068b802457"
            "6e0050e8286c040083c410e941030000"
            "e9980000008b4508c1e00683b820576e"
            "00030f8585000000f6450c040f843c00"
            "00008b4508c1e0068b8040576e00508b"
            "45088d04808d04808d044500d56d0050"
            "8b4508c1e0068b803c576e00508b4508"
            "50e86a88060083c410e93a0000008b45"
            "08c1e0068b8040576e0083c802508b45"
            "088d04808d04808d044500d56d00508b"
            "4508c1e0068b803c576e00508b450850"
            "e82b88060083c410e9a40200008b4508"
            "c1e00683b834576e00000f8594000000"
            "6810fb6d006a206a208b45e4508b45ec"
            "508b45f050e8d62c000083c418ff45f0"
            "837de8000f8e41000000c745e0000000"
            "00e903000000ff45e08b45e03945e80f"
            "8e260000008345ec206810fb6d006a20"
            "6a208b45e4508b45ec508b45f050e88d"
            "2c000083c418e9cbffffffff45f08345"
            "ec206810fb6d006a206a208b45e4508b"
            "45ec508b45f050e8642c000083c418e9"
            "570000008b4508c1e00681b820576e00"
            "0080ffff0f8523000000a150736f0050"
            "6a146a148b45e4508b45ec508b45f050"
            "e82b2c000083c418e91e000000a17473"
            "6f00506a2c6a3c8b45e4508b45ec508b"
            "45f050e8082c000083c418c605f8d46d"
            "000b8b4508c1e00683b820576e00020f"
            "852f0000008345f4286a0b8b45e483c0"
            "08508b45f4508b45088d04808d04808d"
            "044500d56d0050e874cdffff83c410e9"
            "440000008b4508c1e0068b803c576e00"
            "0345fc8945f46a0b8b4508c1e0068b80"
            "28576e000345f883c008508b45f4508b"
            "45088d04808d04808d044500d56d0050"
            "e82bcdffff83c4108b4508c1e00683b8"
            "50576e00000f84ba0000006a0a8b4508"
            "c1e0068b8028576e000345f883c01350"
            "8b4508c1e0068b8050576e008b4d08c1"
            "e106038154576e000345f448508b4508"
            "c1e0068b8028576e000345f883c01350"
            "8b4508c1e0068b8054576e000345f448"
            "50e84ae8ffff83c4146a0b8b4508c1e0"
            "068b8028576e000345f883c014508b45"
            "08c1e0068b8050576e008b4d08c1e106"
            "038154576e000345f4508b4508c1e006"
            "8b8028576e000345f883c014508b4508"
            "c1e0068b8054576e000345f450e8eee7"
            "ffff83c414f6450c040f8405000000e9"
            "3d0000008b4508c1e0068b8030576e00"
            "40508b4508c1e0068b8058576e00508b"
            "4508c1e0068b8028576e00508b4508c1"
            "e0068b8024576e0050e8e268040083c4"
            "105f5e5bc9c3"))

    def test_wave90_control_create_bytes(self):
        # Complete FUN_00405f00 control creator, including the embedded type
        # jump table and the post-table epilogue omitted by the function-size export.
        self.assert_bytes_at_va(0x00405F00, bytes.fromhex(
            "55 8b ec 83 ec 18 53 56 57 c7 45 f0 1a 00 00 00 c7 45 f4 00 00 00 00 8b 45 0c 89 45 fc 8b 45 18"
            "83 e8 02 8b 0d 88 50 71 00 c1 e1 06 89 81 48 57 6e 00 8b 45 08 8b 0d 88 50 71 00 c1 e1 06 89 81"
            "4c 57 6e 00 a1 88 50 71 00 c1 e0 06 c7 80 5c 57 6e 00 00 00 00 00 8b 45 18 83 e8 02 c1 e0 05 89"
            "45 f8 c1 65 18 05 a1 88 50 71 00 c1 e0 06 8b 80 24 57 6e 00 03 45 18 8b 0d 88 50 71 00 c1 e1 06"
            "89 81 58 57 6e 00 f6 45 28 80 0f 84 0c 00 00 00 c7 45 10 10 00 00 00 e9 cd 00 00 00 f6 45 29 01"
            "0f 84 13 00 00 00 a1 4c 73 6f 00 83 e8 50 2b 45 f8 89 45 10 e9 b0 00 00 00 f6 45 29 02 0f 84 16"
            "00 00 00 a1 4c 73 6f 00 83 e8 40 2b 45 f8 c1 e8 01 89 45 10 e9 90 00 00 00 f6 45 29 10 0f 84 16"
            "00 00 00 a1 4c 73 6f 00 83 e8 50 2b 45 f8 83 e8 4a 89 45 10 e9 70 00 00 00 f6 45 29 20 0f 84 18"
            "00 00 00 a1 4c 73 6f 00 83 e8 50 2b 45 f8 2d 94 00 00 00 89 45 10 e9 4e 00 00 00 f6 45 29 04 0f"
            "84 1d 00 00 00 a1 4c 73 6f 00 8b 4d 18 03 c9 2b c1 b9 03 00 00 00 2b d2 f7 f1 89 45 10 e9 27 00"
            "00 00 f6 45 29 08 0f 84 1d 00 00 00 a1 4c 73 6f 00 8b 4d 18 03 c9 2b c1 b9 03 00 00 00 2b d2 f7"
            "f1 03 c0 03 45 18 89 45 10 f6 45 29 40 0f 84 0b 00 00 00 a1 30 93 6e 00 83 e8 2d 89 45 14 f6 45"
            "28 04 0f 84 17 00 00 00 a1 88 50 71 00 c1 e0 06 c7 80 20 57 6e 00 04 00 00 00 e9 f9 00 00 00 f6"
            "45 28 02 0f 84 1e 00 00 00 a1 88 50 71 00 c1 e0 06 c7 80 20 57 6e 00 02 00 00 00 c7 45 18 20 00"
            "00 00 e9 d1 00 00 00 f6 45 28 08 0f 84 25 00 00 00 a1 88 50 71 00 c1 e0 06 c7 80 20 57 6e 00 08"
            "00 00 00 c7 45 18 14 00 00 00 c7 45 f0 14 00 00 00 e9 a2 00 00 00 f6 45 28 10 0f 84 25 00 00 00"
            "a1 88 50 71 00 c1 e0 06 c7 80 20 57 6e 00 10 00 00 00 c7 45 18 14 00 00 00 c7 45 f0 14 00 00 00"
            "e9 73 00 00 00 f6 45 28 20 0f 84 25 00 00 00 a1 88 50 71 00 c1 e0 06 c7 80 20 57 6e 00 20 00 00"
            "00 c7 45 18 14 00 00 00 c7 45 f0 14 00 00 00 e9 44 00 00 00 f7 45 28 00 80 ff ff 0f 84 25 00 00"
            "00 a1 88 50 71 00 c1 e0 06 c7 80 20 57 6e 00 00 80 ff ff c7 45 18 14 00 00 00 c7 45 f0 14 00 00"
            "00 e9 12 00 00 00 a1 88 50 71 00 c1 e0 06 c7 80 20 57 6e 00 01 00 00 00 8b 45 24 8b 0d 88 50 71"
            "00 c1 e1 06 89 81 34 57 6e 00 a1 88 50 71 00 c1 e0 06 83 b8 34 57 6e 00 00 0f 84 26 00 00 00 a1"
            "88 50 71 00 c1 e0 06 81 b8 20 57 6e 00 00 80 ff ff 0f 84 0e 00 00 00 c7 45 18 3c 00 00 00 c7 45"
            "f0 2c 00 00 00 f6 45 28 02 0f 85 20 00 00 00 a1 88 50 71 00 c1 e0 06 8b 80 24 57 6e 00 03 45 18"
            "8b 0d 88 50 71 00 c1 e1 06 89 81 58 57 6e 00 8b 45 10 03 05 ec 8e 6e 00 8b 0d 88 50 71 00 c1 e1"
            "06 89 81 24 57 6e 00 8b 45 14 03 05 44 e7 6b 00 8b 0d 88 50 71 00 c1 e1 06 89 81 28 57 6e 00 a1"
            "88 50 71 00 c1 e0 06 8b 80 24 57 6e 00 03 45 18 8b 0d 88 50 71 00 c1 e1 06 89 81 2c 57 6e 00 a1"
            "88 50 71 00 c1 e0 06 8b 80 28 57 6e 00 03 45 f0 8b 0d 88 50 71 00 c1 e1 06 89 81 30 57 6e 00 83"
            "7d 1c 00 0f 84 2b 00 00 00 83 7d 20 00 0f 84 21 00 00 00 f6 45 1d 40 0f 85 17 00 00 00 8b 45 20"
            "8b 4d 0c 0f be 44 08 ff 50 e8 2e 39 13 00 83 c4 04 89 45 1c 8b 45 1c 8b 0d 88 50 71 00 c1 e1 06"
            "89 81 38 57 6e 00 a1 88 50 71 00 c1 e0 06 c7 80 50 57 6e 00 00 00 00 00 a1 88 50 71 00 c1 e0 06"
            "c7 80 54 57 6e 00 00 00 00 00 c7 45 f4 00 00 00 00 83 7d fc 00 0f 84 66 00 00 00 8b 45 fc 0f be"
            "00 85 c0 0f 84 58 00 00 00 ff 4d 20 0f 85 30 00 00 00 8b 45 fc 8a 00 50 e8 f3 de ff ff 83 c4 04"
            "48 8b 0d 88 50 71 00 c1 e1 06 89 81 50 57 6e 00 8b 45 f4 8b 0d 88 50 71 00 c1 e1 06 89 81 54 57"
            "6e 00 8b 45 fc 89 45 ec ff 45 fc 8b 45 ec 8a 00 50 e8 ba de ff ff 83 c4 04 01 45 f4 e9 9a ff ff"
            "ff a1 88 50 71 00 c1 e0 06 8b 80 24 57 6e 00 8b 4d 18 2b 4d f4 c1 f9 01 03 c1 8b 0d 88 50 71 00"
            "c1 e1 06 89 81 3c 57 6e 00 a1 88 50 71 00 c1 e0 06 8b 80 20 57 6e 00 89 45 e8 e9 d2 00 00 00 a1"
            "88 50 71 00 c1 e0 06 c7 80 40 57 6e 00 0c 00 00 00 a1 88 50 71 00 c1 e0 06 c7 80 44 57 6e 00 09"
            "00 00 00 e9 03 01 00 00 a1 88 50 71 00 c1 e0 06 c7 80 40 57 6e 00 12 00 00 00 a1 88 50 71 00 c1"
            "e0 06 c7 80 44 57 6e 00 0f 00 00 00 e9 da 00 00 00 a1 88 50 71 00 c1 e0 06 c7 80 40 57 6e 00 03"
            "00 00 00 a1 88 50 71 00 c1 e0 06 c7 80 44 57 6e 00 02 00 00 00 e9 b1 00 00 00 a1 88 50 71 00 c1"
            "e0 06 c7 80 40 57 6e 00 05 00 00 00 a1 88 50 71 00 c1 e0 06 c7 80 44 57 6e 00 04 00 00 00 e9 88"
            "00 00 00 a1 88 50 71 00 c1 e0 06 c7 80 40 57 6e 00 01 00 00 00 a1 88 50 71 00 c1 e0 06 c7 80 44"
            "57 6e 00 00 00 00 00 e9 5f 00 00 00 e9 5a 00 00 00 ff 4d e8 83 7d e8 1f 0f 87 4d 00 00 00 8b 45"
            "e8 8a 80 ab 64 40 00 25 ff 00 00 00 ff 24 85 93 64 40 00 9f 63 40 00 c8 63 40 00 f1 63 40 00 1a"
            "64 40 00 43 64 40 00 cb 64 40 00 00 01 05 05 05 05 05 02 05 05 05 05 05 05 05 03 05 05 05 05 05"
            "05 05 05 05 05 05 05 05 05 05 04 8b 45 24 8b 0d 88 50 71 00 c1 e1 06 89 81 34 57 6e 00 a1 88 50"
            "71 00 c1 e0 06 83 b8 34 57 6e 00 00 0f 84 14 01 00 00 a1 88 50 71 00 c1 e0 06 81 b8 20 57 6e 00"
            "00 80 ff ff 0f 85 65 00 00 00 a1 88 50 71 00 c1 e0 06 8b 80 24 57 6e 00 83 c0 14 8b 0d 88 50 71"
            "00 c1 e1 06 89 81 2c 57 6e 00 a1 88 50 71 00 c1 e0 06 8b 80 28 57 6e 00 83 c0 14 8b 0d 88 50 71"
            "00 c1 e1 06 89 81 30 57 6e 00 a1 88 50 71 00 c1 e0 06 8b 80 24 57 6e 00 83 c0 14 8b 0d 88 50 71"
            "00 c1 e1 06 89 81 58 57 6e 00 e9 60 00 00 00 a1 88 50 71 00 c1 e0 06 8b 80 24 57 6e 00 83 c0 3c"
            "8b 0d 88 50 71 00 c1 e1 06 89 81 2c 57 6e 00 a1 88 50 71 00 c1 e0 06 8b 80 28 57 6e 00 83 c0 2c"
            "8b 0d 88 50 71 00 c1 e1 06 89 81 30 57 6e 00 a1 88 50 71 00 c1 e0 06 8b 80 24 57 6e 00 83 c0 3c"
            "8b 0d 88 50 71 00 c1 e1 06 89 81 58 57 6e 00 8b 45 24 48 8b 0d 88 50 71 00 c1 e1 06 89 81 40 57"
            "6e 00 8b 45 24 8b 0d 88 50 71 00 c1 e1 06 89 81 44 57 6e 00 a1 88 50 71 00 c1 e0 06 c7 80 34 57"
            "6e 00 01 00 00 00 8b 45 0c 50 a1 88 50 71 00 8d 04 80 8d 04 80 8d 04 45 00 d5 6d 00 50 e8 6c 35"
            "13 00 83 c4 08 ff 05 88 50 71 00 5f 5e 5b c9 c3"))

    def test_wave89_line_rasterizer_bytes(self):
        # FUN_004051f0 pixel plot.
        self.assert_bytes_at_va(0x004051F0, bytes.fromhex(
            "55 8b ec 83 ec 0c 53 56 57 a1 f4 d4 6d 00 89 45 f4 8b 45 08 89 45 f8 8b 45 0c 89 45 fc 8b 45 fc"
            "8d 04 80 c1 e0 07 03 45 f8 01 45 f4 a0 08 fb 6d 00 8b 4d f4 88 01 5f 5e 5b c9 c3"))

        # FUN_00405230 horizontal rasterizer.
        self.assert_bytes_at_va(0x00405230, bytes.fromhex(
            "55 8b ec 83 ec 0c 53 56 57 a1 f4 d4 6d 00 89 45 f4 8b 45 08 89 45 f8 8b 45 0c 89 45 fc 8b 45 fc"
            "8d 04 80 c1 e0 07 03 45 f8 01 45 f4 a0 08 fb 6d 00 8b 4d f4 88 01 ff 45 f4 ff 4d 10 83 7d 10 00"
            "0f 8f e6 ff ff ff 5f 5e 5b c9 c3"))

        # FUN_00405280 vertical rasterizer.
        self.assert_bytes_at_va(0x00405280, bytes.fromhex(
            "55 8b ec 83 ec 0c 53 56 57 a1 f4 d4 6d 00 89 45 f4 8b 45 08 89 45 f8 8b 45 0c 89 45 fc 8b 45 fc"
            "8d 04 80 c1 e0 07 03 45 f8 01 45 f4 a0 08 fb 6d 00 8b 4d f4 88 01 81 45 f4 80 02 00 00 ff 4d 10"
            "83 7d 10 00 0f 8f e2 ff ff ff 5f 5e 5b c9 c3"))

        # FUN_00405410 shallow Bresenham rasterizer.
        self.assert_bytes_at_va(0x00405410, bytes.fromhex(
            "55 8b ec 83 ec 10 53 56 57 8b 45 14 03 c0 89 45 f4 8b 45 f4 8b 4d 10 03 c9 2b c1 89 45 f8 8b 45"
            "f4 2b 45 10 89 45 fc 8b 45 0c 50 8b 45 08 50 e8 ac fd ff ff 83 c4 08 8b 45 10 89 45 f0 ff 4d 10"
            "83 7d f0 00 0f 84 39 00 00 00 83 7d fc 00 0f 8c 0e 00 00 00 ff 45 0c 8b 45 f8 01 45 fc e9 06 00"
            "00 00 8b 45 f4 01 45 fc 8b 45 18 01 45 08 8b 45 0c 50 8b 45 08 50 e8 65 fd ff ff 83 c4 08 e9 b4"
            "ff ff ff 5f 5e 5b c9 c3"))

        # FUN_004054a0 steep Bresenham rasterizer.
        self.assert_bytes_at_va(0x004054A0, bytes.fromhex(
            "55 8b ec 83 ec 10 53 56 57 8b 45 10 03 c0 89 45 f4 8b 45 f4 8b 4d 14 03 c9 2b c1 89 45 fc 8b 45"
            "f4 2b 45 14 89 45 f8 8b 45 0c 50 8b 45 08 50 e8 1c fd ff ff 83 c4 08 8b 45 14 89 45 f0 ff 4d 14"
            "83 7d f0 00 0f 84 39 00 00 00 83 7d f8 00 0f 8c 11 00 00 00 8b 45 18 01 45 08 8b 45 fc 01 45 f8"
            "e9 06 00 00 00 8b 45 f4 01 45 f8 ff 45 0c 8b 45 0c 50 8b 45 08 50 e8 d5 fc ff ff 83 c4 08 e9 b4"
            "ff ff ff 5f 5e 5b c9 c3"))

    def test_wave88_glyph_clip_blit_bytes(self):
        # FUN_00408ea0 right-edge glyph blit helper. The local x-coordinate
        # copy is never incremented, which is an intentional oracle quirk.
        self.assert_bytes_at_va(0x00408EA0, bytes.fromhex(
            "55 8b ec 83 ec 1c 53 56 57 a1 f4 d4 6d 00 89 45 f4 a1 14 57 6e 00 89 45 f8 8a 45 0c 88 45 f0 a1"
            "08 fb 6d 00 0f af 45 10 0f af 45 14 01 45 08 a1 18 57 6e 00 8d 04 80 c1 e0 07 03 05 14 57 6e 00"
            "01 45 f4 8b 45 f4 89 45 fc c7 45 e4 00 00 00 00 e9 03 00 00 00 ff 45 e4 8b 45 14 39 45 e4 0f 8d"
            "8d 00 00 00 a1 14 57 6e 00 89 45 ec c7 45 e8 00 00 00 00 e9 03 00 00 00 ff 45 e8 8b 45 10 39 45"
            "e8 0f 8d 54 00 00 00 81 7d ec 80 02 00 00 0f 8d 47 00 00 00 8b 45 08 8a 00 25 ff 00 00 00 83 f8"
            "0f 0f 85 0d 00 00 00 8a 45 f0 8b 4d f4 88 01 e9 1c 00 00 00 8b 45 08 8a 00 25 ff 00 00 00 85 c0"
            "0f 84 0a 00 00 00 8b 45 08 8a 00 8b 4d f4 88 01 ff 45 08 ff 45 f4 e9 9d ff ff ff 33 c0 2b 45 10"
            "f7 d8 29 45 f4 81 45 f4 80 02 00 00 e9 64 ff ff ff 5f 5e 5b c9 c3"))

    def test_wave86_glyph_blit_bytes(self):
        # FUN_00408c30 glyph blitter, including its embedded font-selection
        # jump table. The body ends at the RET before two padding bytes.
        self.assert_bytes_at_va(0x00408C30, bytes.fromhex(
            "55 8b ec 83 ec 18 53 56 57 a1 f4 d4 6d 00 89 45 f8 c7 45 f4 40 93 6e 00 0f be 45 0c 89 45 e8 e9 db 00 00 00 c7 45 f4 d0 cc 6c 00 e9 0b 01 00 00"
            "a1 f0 3c 71 00 89 45 f4 e9 fe 00 00 00 a1 40 e7 6b 00 89 45 f4 e9 f1 00 00 00 c7 45 f4 d0 ec 6b 00 e9 e5 00 00 00 c7 45 f4 f0 7c 6f 00 e9 d9 00"
            "00 00 c7 45 f4 f0 5c 70 00 e9 cd 00 00 00 81 3d 08 fb 6d 00 9f 00 00 00 0f 8c 17 00 00 00 81 2d 08 fb 6d 00 9f 00 00 00 a1 68 73 6f 00 89 45 f4"
            "e9 08 00 00 00 a1 60 73 6f 00 89 45 f4 83 3d 08 fb 6d 00 5a 0f 8e 05 00 00 00 e9 ba 01 00 00 e9 87 00 00 00 81 3d 08 fb 6d 00 9f 00 00 00 0f 8c"
            "17 00 00 00 81 2d 08 fb 6d 00 9f 00 00 00 a1 6c 73 6f 00 89 45 f4 e9 08 00 00 00 a1 64 73 6f 00 89 45 f4 83 3d 08 fb 6d 00 5a 0f 8e 05 00 00 00"
            "e9 74 01 00 00 e9 41 00 00 00 e9 3c 00 00 00 83 6d e8 02 83 7d e8 08 0f 87 2e 00 00 00 8b 45 e8 ff 24 85 47 8d 40 00 54 8c 40 00 60 8c 40 00 6d"
            "8c 40 00 7a 8c 40 00 6b 8d 40 00 86 8c 40 00 92 8c 40 00 9e 8c 40 00 e4 8c 40 00 83 3d 14 57 6e 00 00 0f 8d 05 00 00 00 e9 1c 01 00 00 83 3d 18"
            "57 6e 00 00 0f 8d 05 00 00 00 e9 0a 01 00 00 8b 45 14 03 05 18 57 6e 00 3d cb 01 00 00 0f 8e 05 00 00 00 e9 f1 00 00 00 8b 45 10 03 05 14 57 6e"
            "00 3d 7f 02 00 00 0f 8e 1f 00 00 00 8b 45 14 50 8b 45 10 50 33 c0 8a 45 08 50 8b 45 f4 50 e8 cd 00 00 00 83 c4 10 e9 be 00 00 00 8b 45 14 0f af"
            "45 10 0f af 05 08 fb 6d 00 01 45 f4 a1 18 57 6e 00 8d 04 80 c1 e0 07 03 05 14 57 6e 00 01 45 f8 8b 45 f8 89 45 fc c7 45 ec 00 00 00 00 e9 03 00"
            "00 00 ff 45 ec 8b 45 ec 39 45 14 0f 8e 78 00 00 00 c7 45 f0 00 00 00 00 e9 03 00 00 00 ff 45 f0 8b 45 f0 39 45 10 0f 8e 47 00 00 00 8b 45 f4 8a"
            "00 25 ff 00 00 00 83 f8 0f 0f 85 0d 00 00 00 8a 45 08 8b 4d f8 88 01 e9 1c 00 00 00 8b 45 f4 8a 00 25 ff 00 00 00 85 c0 0f 84 0a 00 00 00 8b 45"
            "f4 8a 00 8b 4d f8 88 01 ff 45 f4 ff 45 f8 e9 aa ff ff ff 33 c0 2b 45 10 f7 d8 29 45 f8 81 45 f8 80 02 00 00 e9 79 ff ff ff 5f 5e 5b c9 c3"))

    def test_wave84_line_draw_dispatch_bytes(self):
        # FUN_00405530 horizontal/vertical/diagonal line dispatcher.
        self.assert_bytes_at_va(0x00405530, bytes.fromhex(
            "55 8b ec 83 ec 0c 53 56 57 8b 45 18 a3 08 fb 6d 00 8b 45 0c 39 45 14 0f 85 3a 00 00 00 8b 45 08 39 45 10 0f 8d 12 00 00 00 8b 45 08 89 45 f8 8b"
            "45 10 89 45 08 8b 45 f8 89 45 10 8b 45 10 2b 45 08 50 8b 45 0c 50 8b 45 08 50 e8 b1 fc ff ff 83 c4 0c e9 29 01 00 00 8b 45 08 39 45 10 0f 85 3a"
            "00 00 00 8b 45 0c 39 45 14 0f 8d 12 00 00 00 8b 45 0c 89 45 f8 8b 45 14 89 45 0c 8b 45 f8 89 45 14 8b 45 14 2b 45 0c 50 8b 45 0c 50 8b 45 08 50"
            "e8 bb fc ff ff 83 c4 0c e9 e3 00 00 00 8b 45 0c 39 45 14 0f 8d 24 00 00 00 8b 45 0c 89 45 f8 8b 45 14 89 45 0c 8b 45 f8 89 45 14 8b 45 08 89 45"
            "f8 8b 45 10 89 45 08 8b 45 f8 89 45 10 8b 45 10 2b 45 08 89 45 fc 8b 45 14 2b 45 0c 89 45 f4 83 7d fc 00 0f 8e 4a 00 00 00 8b 45 fc 39 45 f4 0f"
            "8d 1f 00 00 00 6a 01 8b 45 f4 50 8b 45 fc 50 8b 45 0c 50 8b 45 08 50 e8 d4 fd ff ff 83 c4 14 e9 1a 00 00 00 6a 01 8b 45 f4 50 8b 45 fc 50 8b 45"
            "0c 50 8b 45 08 50 e8 45 fe ff ff 83 c4 14 e9 4d 00 00 00 8b 45 fc f7 d8 89 45 fc 8b 45 fc 39 45 f4 0f 8d 1f 00 00 00 6a ff 8b 45 f4 50 8b 45 fc"
            "50 8b 45 0c 50 8b 45 08 50 e8 82 fd ff ff 83 c4 14 e9 1a 00 00 00 6a ff 8b 45 f4 50 8b 45 fc 50 8b 45 0c 50 8b 45 08 50 e8 f3 fd ff ff 83 c4 14"
            "5f 5e 5b c9 c3"))

    def test_wave82_glyph_effect_dispatch_bytes(self):
        # FUN_00408b40 glyph-effect dimension dispatcher.
        self.assert_bytes_at_va(0x00408B40, bytes.fromhex(
            "55 8b ec 83 ec 08 53 56 57 a1 f4 d4 6d 00 89 45 fc c7 45 f8 40 93 6e 00 83 3d 08 fb 6d 00 00 0f 8c 10 00 00 00 81 3d 08 fb 6d 00 83 00 00 00 0f"
            "85 05 00 00 00 e9 b1 00 00 00 0f be 45 0c 83 f8 04 0f 85 19 00 00 00 6a 18 6a 10 8a 45 0c 50 8a 45 08 50 e8 98 00 00 00 83 c4 10 e9 86 00 00 00"
            "0f be 45 0c 83 f8 06 0f 85 19 00 00 00 6a 10 6a 14 8a 45 0c 50 8a 45 08 50 e8 72 00 00 00 83 c4 10 e9 60 00 00 00 0f be 45 0c 83 f8 09 0f 85 19"
            "00 00 00 6a 1a 6a 1a 8a 45 0c 50 8a 45 08 50 e8 4c 00 00 00 83 c4 10 e9 3a 00 00 00 0f be 45 0c 83 f8 0a 0f 85 19 00 00 00 6a 1a 6a 1a 8a 45 0c"
            "50 8a 45 08 50 e8 26 00 00 00 83 c4 10 e9 14 00 00 00 6a 10 6a 10 8a 45 0c 50 8a 45 08 50 e8 0d 00 00 00 83 c4 10 e9 00 00 00 00 5f 5e 5b c9 c3"))

    def test_wave80_text_renderer_bytes(self):
        # FUN_004039a0 text renderer, including its embedded font-style jump
        # table. The body ends at the RET immediately before padding.
        self.assert_bytes_at_va(0x004039A0, bytes.fromhex(
            "55 8b ec 83 ec 10 53 56 57 8b 45 0c 89 45 f4 8b 45 08 8a 00 25 ff 00 00 00 85 c0 0f 84 27 03 00 00 8b 45 0c 89 45 fc c7 45 f8 00 00 00 00 8b 45"
            "08 8a 00 25 ff 00 00 00 83 f8 7e 0f 85 29 00 00 00 83 45 10 0f ff 45 08 8b 45 f4 89 45 0c 8b 45 08 8a 00 25 ff 00 00 00 85 c0 0f 85 05 00 00 00"
            "e9 e3 02 00 00 e9 32 00 00 00 8b 45 08 8a 00 25 ff 00 00 00 83 f8 5c 0f 85 1f 00 00 00 8b 45 08 8a 40 01 25 ff 00 00 00 83 f8 26 0f 85 0b 00 00"
            "00 c7 45 f8 01 00 00 00 83 45 08 02 8b 45 0c a3 14 57 6e 00 8b 45 10 a3 18 57 6e 00 8b 45 08 8a 00 25 ff 00 00 00 83 e8 20 a3 08 fb 6d 00 8b 45"
            "14 89 45 f0 e9 ef 01 00 00 8b 45 14 50 a0 f8 d4 6d 00 50 e8 c8 50 00 00 83 c4 08 e9 1b 02 00 00 6a 00 a0 f8 d4 6d 00 50 e8 b3 50 00 00 83 c4 08"
            "ff 05 14 57 6e 00 6a 00 a0 f8 d4 6d 00 50 e8 9d 50 00 00 83 c4 08 e9 f0 01 00 00 ff 05 14 57 6e 00 ff 05 18 57 6e 00 6a 00 6a 0a e8 80 50 00 00"
            "83 c4 08 ff 05 14 57 6e 00 ff 05 18 57 6e 00 6a 00 a0 f8 d4 6d 00 50 e8 64 50 00 00 83 c4 08 e9 b7 01 00 00 ff 0d 14 57 6e 00 ff 0d 18 57 6e 00"
            "6a 00 6a 0a e8 47 50 00 00 83 c4 08 83 05 14 57 6e 00 02 6a 00 6a 0a e8 34 50 00 00 83 c4 08 83 05 18 57 6e 00 02 6a 00 6a 0a e8 21 50 00 00 83"
            "c4 08 ff 0d 14 57 6e 00 6a 00 6a 0a e8 0f 50 00 00 83 c4 08 6a 00 6a 0a e8 03 50 00 00 83 c4 08 ff 0d 18 57 6e 00 6a 00 6a 0a e8 f1 4f 00 00 83"
            "c4 08 ff 0d 18 57 6e 00 6a 00 6a 0a e8 df 4f 00 00 83 c4 08 83 05 18 57 6e 00 02 ff 0d 18 57 6e 00 6a 00 a0 f8 d4 6d 00 50 e8 c2 4f 00 00 83 c4"
            "08 e9 15 01 00 00 6a 05 a0 f8 d4 6d 00 50 e8 ad 4f 00 00 83 c4 08 e9 00 01 00 00 6a 05 a0 f8 d4 6d 00 50 e8 98 4f 00 00 83 c4 08 ff 05 14 57 6e"
            "00 6a 05 a0 f8 d4 6d 00 50 e8 82 4f 00 00 83 c4 08 e9 d5 00 00 00 ff 0d 14 57 6e 00 ff 0d 18 57 6e 00 6a 05 6a 0a e8 65 4f 00 00 83 c4 08 ff 05"
            "14 57 6e 00 ff 05 18 57 6e 00 6a 05 a0 f8 d4 6d 00 50 e8 49 4f 00 00 83 c4 08 e9 9c 00 00 00 6a 02 a0 f8 d4 6d 00 50 e8 34 4f 00 00 83 c4 08 e9"
            "87 00 00 00 6a 01 a0 f8 d4 6d 00 50 e8 1f 4f 00 00 83 c4 08 e9 72 00 00 00 6a 07 a0 f8 d4 6d 00 50 e8 0a 4f 00 00 83 c4 08 e9 5d 00 00 00 6a 00"
            "a0 f8 d4 6d 00 50 e8 f5 4e 00 00 83 c4 08 e9 48 00 00 00 e9 43 00 00 00 ff 4d f0 83 7d f0 0a 0f 87 d9 ff ff ff 8b 45 f0 ff 24 85 6f 3c 40 00 80"
            "3a 40 00 14 3c 40 00 ab 3a 40 00 9b 3b 40 00 c6 3b 40 00 86 3b 40 00 ff 3b 40 00 29 3c 40 00 69 3a 40 00 69 3a 40 00 e4 3a 40 00 8b 45 14 50 8b"
            "45 08 8a 00 50 e8 b6 00 00 00 83 c4 08 01 45 0c 83 7d f8 00 0f 84 26 00 00 00 0f be 05 f8 d4 6d 00 50 8b 45 10 83 c0 0c 50 8b 45 0c 50 8b 45 10"
            "83 c0 0c 50 8b 45 fc 50 e8 53 18 00 00 83 c4 14 ff 45 08 e9 c7 fc ff ff 8b 45 0c e9 00 00 00 00 5f 5e 5b c9 c3"))

    def test_wave78_font_width_leaf_bytes(self):
        self.assert_bytes_at_va(0x00403E30, bytes.fromhex(
"558bec83ec08535657c745fc0000000033c08a45088945f8e901010000c745fc"
            "05000000e9a3030000c745fc06000000e997030000c745fc07000000e98b0300"
            "00c745fc08000000e97f030000c745fc09000000e973030000c745fc0b000000"
            "e967030000c745fc0c000000e95b030000c745fc0d000000e94f030000c745fc"
            "0e000000e943030000c745fc0f000000e937030000c745fc11000000e92b0300"
            "00c745fc10000000e91f030000c745fc11000000e913030000c745fc12000000"
            "e907030000c745fc13000000e9fb020000c745fc14000000e9ef020000c745fc"
            "15000000e9e3020000c745fc17000000e9d7020000c745fc18000000e9cb0200"
            "00c745fc19000000e9bf020000c745fc0c000000e9b3020000e9ae020000836d"
            "f821817df8ff0000000f87deffffff8b45f88a80fc40400025ff000000ff2485"
            "743f40004d3e4000713e4000f53e4000ad3e4000193f4000c53e4000713e4000"
            "893e4000b93e40004d3e4000953e40004d3e40007d3e4000ad3e40007d3e4000"
            "ad3e4000b93e4000ad3e4000a13e4000ad3e40004d3e4000b93e4000ad3e4000"
            "253f4000f53e4000c53e4000dd3e4000b93e4000a13e4000e93e4000c53e4000"
            "4d3e4000a13e4000dd3e4000ad3e4000013f4000dd3e4000f53e4000b93e4000"
            "f53e4000c53e4000b93e4000c53e4000dd3e4000313f4000dd3e4000e93e4000"
            "b93e4000653e40007d3e4000653e4000b93e4000a13e4000593e4000ad3e4000"
            "7d3e4000ad3e4000a13e40004d3e4000653e4000ad3e40004d3e40000d3f4000"
            "a13e4000b93e4000ad3e40007d3e4000a13e40007d3e4000a13e4000b93e4000"
            "0d3f4000b93e4000a13e4000ad3e4000f53e4000313f4000dd3e4000b93e4000"
            "c53e4000f53e4000b93e4000f53e4000d13e4000c53e4000c53e40000d3f4000"
            "ad3e40004d3e4000a13e4000b93e4000b93e4000b93e4000a13e4000b93e4000"
            "c53e4000c53e40003d3f40000001020304056106060708090a0b0c0d0e0f0f10"
            "11111112131414151515161718191a1a1b1c1d1e1f2021222324252627282929"
            "2a2b2c2d2e2f30313233343536363636363738393a3b3c3d3e3f404141424344"
            "4546474848496161616161616161616161616161616161616161616161616161"
            "6161616161616161616161616161616161616161616161616161616161616161"
            "616161616161616161614a4b4b4b4b4b4b4c4d614e616161616161614f616161"
            "61505152616161536161615454616161555657575757575858585861595a5a5a"
            "615b615c5d5d5d5d61615e616161616161616161615f61616161616161616161"
            "6161616161616161616161608b45fc40e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00404210, bytes.fromhex(
"558bec83ec08535657c745fc0000000033c08a45088945f8e9a1000000c745fc"
            "0f000000e9e3020000c745fc08000000e9d7020000c745fc03000000e9cb0200"
            "00c745fc04000000e9bf020000c745fc05000000e9b3020000c745fc06000000"
            "e9a7020000c745fc08000000e99b020000c745fc09000000e98f020000c745fc"
            "0a000000e983020000c745fc0b000000e977020000c745fc0c000000e96b0200"
            "00c745fc0d000000e95f020000c745fc07000000e953020000e94e020000836d"
            "f820817df8d70000000f87deffffff8b45f88a804444400025ff000000ff2485"
            "f44240005d4240004542400081424000a5424000754240004542400051424000"
            "5142400069424000454240005d42400045424000514240005d4240005d424000"
            "8142400075424000814240007542400045424000754240008142400075424000"
            "8142400081424000754240007542400081424000b1424000754240005d424000"
            "5d424000454240005d4240004542400051424000694240004542400081424000"
            "5d4240005d424000994240002d424000394240002d4240003942400045424000"
            "81424000814240008d42400045424000694240005d424000a54240005d424000"
            "75424000694240005d42400099424000754240005d424000514240005d424000"
            "514240005d424000514240005d4240007542400099424000994240008d424000"
            "99424000754240005d424000694240008d424000754240008d42400081424000"
            "69424000a54240005d42400099424000bd424000000153025303040506065353"
            "07080953530a53535353535353530b0c0d530e53530f10101053531112135314"
            "5315161753181919531a1b1c1d1d1d1e531f5353205353535353215353222324"
            "25265353535327532853532953535353535353532a2b2c2d5353535353535353"
            "5353535353535353535353535353535353535353532e2f533031323334353637"
            "38393a3b3c3c3c3c3d533e3f4041424344444453454545454647474853535353"
            "49494a4a4b4c4d4d4d4d4d534e4e4e4e4e4e534f535353535353505353535353"
            "5151515153535353535353528b45fc48e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00404530, bytes.fromhex(
"558bec83ec08535657c745fc0000000033c08a45088945f8e9a1000000c745fc"
            "02000000e923030000c745fc03000000e917030000c745fc04000000e90b0300"
            "00c745fc05000000e9ff020000c745fc06000000e9f3020000c745fc08000000"
            "e9e7020000c745fc09000000e9db020000c745fc0a000000e9cf020000c745fc"
            "0b000000e9c3020000c745fc0c000000e9b7020000c745fc0d000000e9ab0200"
            "00c745fc10000000e99f020000c745fc07000000e993020000e98e020000836d"
            "f820817df8df0000000f87deffffff8b45f88a809c47400025ff000000ff2485"
            "1446400071454000594540009545400089454000b94540008945400059454000"
            "6545400065454000714540005945400071454000894540005945400065454000"
            "714540007d45400071454000a14540009545400089454000a14540004d454000"
            "a145400095454000ad454000a1454000ad45400095454000ad454000a1454000"
            "95454000a1454000d1454000a145400071454000714540005945400071454000"
            "594540006545400059454000b9454000714540007145400089454000b9454000"
            "95454000894540005945400089454000ad45400089454000c545400059454000"
            "b9454000714540008945400071454000b945400095454000714540007d454000"
            "65454000954540007d454000654540007d454000654540007145400089454000"
            "a1454000ad454000a145400089454000ad454000c5454000ad454000a1454000"
            "6545400071454000b9454000a1454000b9454000a1454000ad454000a1454000"
            "89454000c5454000894540007145400089454000b94540008945400095454000"
            "8945400095454000dd45400000016102030405060707616108090a61610b6161"
            "0c61616161610d0e0f10116161121212121314151516611718191a1b1c1d1e1f"
            "202020212222222361246161256161616161266161272861292a616161612b61"
            "2c612d2e2f306161616161616161616161616161616161616161616161616161"
            "616161616161616161616161613132333435366161373839613a3b3c3d613e3e"
            "3f404142434445464748494a4b4b4b4b4b4b4c4d4e4e4e4e4f4f505051525353"
            "5353536161545454545556575757575757575859595959595a5a5a5a5b5b5b5b"
            "5b5b5b5b5c5d5d5d5d5e5f608b45fce9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00404890, bytes.fromhex(
"558bec83ec08535657c745fc0000000033c08a45088945f8e995000000c745fc"
            "03000000e9d7020000c745fc04000000e9cb020000c745fc05000000e9bf0200"
            "00c745fc06000000e9b3020000c745fc08000000e9a7020000c745fc09000000"
            "e99b020000c745fc0a000000e98f020000c745fc0b000000e983020000c745fc"
            "0c000000e977020000c745fc0d000000e96b020000c745fc0f000000e95f0200"
            "00c745fc07000000e953020000e94e020000836df820817df8df0000000f87de"
            "ffffff8b45f88a80b04a400025ff000000ff248568494000c5484000ad484000"
            "e94840000d494000dd484000ad484000b9484000b9484000c5484000ad484000"
            "c5484000ad484000b9484000c5484000d1484000c5484000e9484000dd484000"
            "e9484000dd484000e9484000ad484000e9484000dd48400001494000e9484000"
            "f5484000dd484000e948400025494000f548400001494000f5484000c5484000"
            "c5484000ad484000c5484000ad484000b9484000ad48400001494000c5484000"
            "c5484000dd48400001494000e9484000dd484000b9484000e9484000b9484000"
            "d148400001494000b9484000dd484000c548400001494000e9484000b9484000"
            "c5484000dd484000d1484000ad484000c5484000b9484000dd4840000d494000"
            "e948400019494000dd484000b9484000c5484000f5484000e9484000e9484000"
            "01494000dd48400001494000c5484000c5484000e9484000e948400031494000"
            "00015102510304050606515107080951510a51515151515151510b0c0d0e0f51"
            "5110101112131314141551161718191919191a1b1c1c1c1d1e1f202151225151"
            "23515151515124515125265127285151515129512a512b2c2d2e515151515151"
            "5151515151515151515151515151515151515151515151515151515151515151"
            "512f515130303151323334355136373839513a3a3a3b3c3d3e3f3f4041414151"
            "42424242424243444444444445454646474848484848485149494949494a4b51"
            "5151515151514c51515151514d4d4d4d515151515151514e51515151514f5150"
            "8b45fce9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00404BA0, bytes.fromhex(
"558bec83ec08535657c745fc0000000033c08a45088945f8e989000000c745fc"
            "03000000e9b0030000c745fc04000000e9a4030000c745fc05000000e9980300"
            "00c745fc06000000e98c030000c745fc08000000e980030000c745fc09000000"
            "e974030000c745fc0a000000e968030000c745fc0b000000e95c030000c745fc"
            "0c000000e950030000c745fc0d000000e944030000c745fc07000000e9380300"
            "00e9330300008345f85d817df85c0100000f87deffffff8b45f88a801c4e4000"
            "25ff000000ff24856c4c4000f94b4000e14b4000ed4b4000d54b4000c94b4000"
            "f94b4000ed4b40001d4c4000f94b4000c94b4000c94b4000e14b4000c94b4000"
            "d54b4000ed4b4000e14b4000ed4b4000ed4b4000ed4b4000c94b4000ed4b4000"
            "e14b4000ed4b4000e14b40001d4c4000f94b4000054c4000f94b4000114c4000"
            "f94b4000e14b4000ed4b4000114c4000f94b4000294c4000054c4000114c4000"
            "f94b4000114c4000054c4000ed4b4000054c4000294c4000054c4000f94b4000"
            "d54b4000d54b4000ed4b4000e14b4000ed4b4000ed4b4000c94b4000d54b4000"
            "ed4b4000c94b4000054c4000ed4b4000ed4b4000e14b4000054c4000ed4b4000"
            "d54b4000bd4b4000d54b4000c94b4000054c4000c94b4000e14b40001d4c4000"
            "d54b4000f94b4000ed4b40001d4c4000054c4000d54b4000ed4b4000e14b4000"
            "d54b4000ed4b4000e14b4000c94b4000e14b4000d54b4000f94b40001d4c4000"
            "294c4000f94b4000114c4000054c4000f94b4000e14b4000054c4000f94b4000"
            "114c4000114c4000054c4000ed4b4000f94b4000e14b4000054c4000e14b4000"
            "ed4b4000ed4b4000e14b4000ed4b4000ed4b4000ed4b4000354c4000006b6b6b"
            "6b6b6b6b6b6b016b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b"
            "6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b026b6b6b6b6b6b6b6b6b6b6b6b6b6b6b"
            "6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b"
            "6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b03046b05060708"
            "6b09096b6b0a0b0c0d0e0f106b116b121212121313141516171819191a1a1b1b"
            "1c1d1e1f2021222324252627282929292a2b2b2c2d6b2e6b2f30316b6b6b6b6b"
            "326b33343536376b386b393a3a3a6b6b3b6b3c6b3d3e3f6b6b6b6b6b6b6b6b6b"
            "6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b6b406b6b6b4142"
            "436b444546476b48494a4b4c6b4d4e4f50515252535454556b56565656565657"
            "58595959595a5a5a5a5b5c5d5d5d5d5d6b5e5f5f5f5f5f606162626262626263"
            "6b6b6b6b6b64646464656b666666666667686b6b6b6b696b6a8b45fce9000000"
            "005f5e5bc9c3"))

    def test_wave77_text_width_helper_bytes(self):
        self.assert_bytes_at_va(0x00403D60, bytes.fromhex(
            "558bec83ec08535657c745fc000000008b450c8945f8e96c0000008a450850e8"
            "0c0b000083c4040145fce994000000ff45fc8a450850e89507000083c4040145"
            "fce97d0000008a450850e88100000083c4040145fce9690000008a450850e8dd"
            "0d000083c4040145fce9550000008a450850e83904000083c4040145fce94100"
            "0000e93c000000836df802837df8080f87d9ffffff8b45f8ff2485ff3d400092"
            "3d4000ce3d40008f3d4000923d4000923d40007b3d4000ba3d4000a63d4000a6"
            "3d40008b45fce9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00407D40, bytes.fromhex(
            "558bec83ec0c535657c745f400000000c745f8000000008b45f88b4d088a0408"
            "8845fcff45f80fbe45fc85c00f84180000008b450c508a45fc50e8e1bfffff83"
            "c4080145f4e9cdffffff8b45f4e9000000005f5e5bc9c3"))

    def test_wave76_command_processor_small_helper_bytes(self):
        self.assert_bytes_at_va(0x00403D00, bytes.fromhex(
            "558bec83ec085356578b45088945fcc745f8000000008b4514508b450850e81d40"
            "000083c4088945f833c08b4df8c1f9012bc1f7d829450c8b4514508b4510508b45"
            "0c508b450850e853fcffff83c410e9000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x00427B70, bytes.fromhex(
            "558bec81ec140400005356578d8500fcffff5068000100006a00a1f43c710050ff"
            "15880572008b45188a848501fcffff25ff000000c1e0088b4d188a8c8d00fcffff"
            "81e1ff0000000bc18b4d188a8c8d02fcffff81e1ff000000c1e1100bc150ff1564"
            "0572008985fcfbffff8b45088985ecfbffff8b450c8985f0fbffff8b4510034508"
            "8985f4fbffff8b451403450c8985f8fbffff8b85fcfbffff508d85ecfbffff50a1"
            "80736f0050ff15b00772008b85fcfbffff50ff15840572005f5e5bc9c3"))

    def test_wave74_palette_select_bytes(self):
        # Complete real bytes of FUN_00408740: gated SelectPalette,
        # conditional DeleteObject of the previous palette, RealizePalette and
        # the zero-return lane.
        self.assert_bytes_at_va(0x00408740, bytes.fromhex(
            "558bec83ec04535657837d0c000f8444000000837d08000f843a0000008b4510"
            "508b450c508b450850ff15800572008945fc8b450c3945fc0f840a0000008b45"
            "fc50ff15840572008b450850ff1568057200e90700000033c0e9000000005f5e"
            "5bc9c3"))

    def test_wave72_rectangle_blit_chain_bytes(self):
        # Complete real bytes of forwarder FUN_0044d6a0 and window blit helper
        # FUN_004f8630. The latter uses the 21,850-byte record stride through
        # compiler strength reduction and reads record offset +0x0c.
        self.assert_bytes_at_va(0x0044d6a0, bytes.fromhex(
            "558bec5356578b4514508b4510508b450c508b450850e875af0a0083c4105f5e"
            "5bc9c3"))
        self.assert_bytes_at_va(0x004f8630, bytes.fromhex(
            "558bec83ec0c5356578b450c8945f8833d3cb37100000f8c78000000a13cb371"
            "008bc8c1e0038d04408d04818d04c003c18d04808b8480ccab58008945f48b45"
            "f450ff15f00872008945fc6a00a1f43c7100508b45fc50e8b400f1ff83c40c8b"
            "45f8508b450850a180736f00508b4514508b4510508b450c508b4508508b45fc"
            "50e89c1404008b45fc508b45f450ff15d40872005f5e5bc9c3"))

    def test_wave70_redraw_small_helper_bytes(self):
        # Complete real bytes of rectangle forwarder FUN_0044d670 and callback
        # mode dispatcher FUN_004079d0.
        self.assert_bytes_at_va(0x0044d670, bytes.fromhex(
            "558bec5356578b4514508b4510508b450c508b450850e81500000083c4105f5e"
            "5bc9c3"))
        self.assert_bytes_at_va(0x004079d0, bytes.fromhex(
            "558bec83ec04535657f64508020f840c000000c745fc02000000e907000000c7"
            "45fc04000000836508fd0f851f000000833d68507100000f84120000008b45fc"
            "50ff15383d710083c404e924000000837d08010f851a000000833d6c50710000"
            "0f840d0000008b45fc50ff153c3d710083c4045f5e5bc9c3"))

    def test_wave68_control_create_wrapper_bytes(self):
        # Complete real bytes of FUN_00406630. After controlled control creation
        # it updates the newest 64-byte control record position using offsets
        # +0x24/+0x28 as sources and +0x2c/+0x30 as destinations.
        self.assert_bytes_at_va(0x00406630, bytes.fromhex(
            "558bec5356576a046a006a006a006a008b4510508b450c5068c85271008b4508"
            "50e8aaf8ffff83c424a18850710048c1e0068b8024576e000345148b0d885071"
            "0049c1e10689812c576e00a18850710048c1e0068b8028576e000345188b0d88"
            "50710049c1e106898130576e005f5e5bc9c3"))

    def test_wave66_control_redraw_update_bytes(self):
        # Complete real bytes of FUN_00406770, including mode-byte writes,
        # optional layout helper, indirect callback, ascending control redraws,
        # helper 0x4079d0(5) and the flags bit-4 rectangle boundary.
        self.assert_bytes_at_va(0x00406770, bytes.fromhex(
            "558bec83ec04535657c745fc00000000c605f08e6e000bf6058c507100200f85"
            "2b00000068003d7100a130936e00c1e80550a14c736f00c1e80550a144e76b00"
            "50a1ec8e6e0050e874f0ffff83c414c605f08e6e000aff15f0e66b00e9030000"
            "00ff45fca1885071003945fc0f8d130000006a048b45fc50e84300000083c408"
            "e9dcffffff6a05e8d411000083c404f64508040f851600000068cb0100006880"
            "0200006a006a00e8546e040083c4105f5e5bc9c3"))

    def test_wave64_command_body_wrapper_bytes(self):
        # Complete real bytes of thin wrapper FUN_0040faa0 and region helper
        # wrapper FUN_00411d80.
        self.assert_bytes_at_va(0x0040faa0, bytes.fromhex(
            "558bec5356578b45085068285a7100e82c00000083c4085f5e5bc9c3"))
        self.assert_bytes_at_va(0x00411d80, bytes.fromhex(
            "558bec5356570fbe0528936e0083f80b0f85220000006a0368445c71008b4508"
            "50e8547e120083c40c85c00f8407000000c605fc537100008b450c5068cc0100"
            "0068800200006a006a008b450850e80d00000083c418e9000000005f5e5bc9c3"))

    def test_wave62_media_stop_close_bytes(self):
        # Complete real bytes of FUN_004b38f0 and FUN_004b38b0. The helpers
        # issue MCI stop 0x808 and close 0x804 commands through mciSendCommandA.
        self.assert_bytes_at_va(0x004b38f0, bytes.fromhex(
            "558bec53565733c066a1f491710085c00f84170000006a006a02680808000033"
            "c066a1f491710050e86f610800c7053cb26100000000005f5e5bc9c3"))
        self.assert_bytes_at_va(0x004b38b0, bytes.fromhex(
            "558bec535657e83500000033c066a1f491710085c00f84200000006a006a0268"
            "0408000033c066a1f491710050e8aa61080066c705f491710000005f5e5bc9c3"))

    def test_wave60_command_queue_broadcast_bytes(self):
        # Complete real bytes of FUN_00520e70. In the primary network lane it
        # copies the command count and ascending 12-byte command triplets into
        # a stack payload, then emits message 0x42 through FUN_00506c40.
        self.assert_bytes_at_va(0x00520e70, bytes.fromhex(
            "558bec81ecf00300005356578d8514fcffff8945fc833deeb25700000f84bb00"
            "0000833de6b25700000f85ae000000a10ce566008b4dfc89018345fc04c78510"
            "fcffff00000000e906000000ff8510fcffff8b8510fcffff39050ce566000f8e"
            "4d0000008b8510fcffffc1e0048b80a0de66008b4dfc89018345fc048b8510fc"
            "ffffc1e0048b80a4de66008b4dfc89018345fc048b8510fcffffc1e0048b80a8"
            "de66008b4dfc89018345fc04e99bffffff8b45fc8d8d14fcffff2bc1c1f802c1"
            "e002508d8514fcffff506a0068fd0000006a006a42e8f65cfeff83c4185f5e5b"
            "c9c3"))

    def test_wave58_zero_event_handler_bytes(self):
        # Complete real bytes of FUN_00517190, including the epilogue omitted
        # by the Ghidra body-size export. The helper gates on flag bit 3,
        # FUN_00520e50 count, freeze and both screen-callback copies, then
        # performs the control-strip/menu transition and capture sequence.
        self.assert_bytes_at_va(0x00517190, bytes.fromhex(
            "558bec83ec0c535657c745f8ffffffffc745fcffffffff33c066a108e56600a8"
            "080f851c000000e8949c000085c00f840f0000000fbf050ad4660085c00f8505"
            "000000e959010000813d005f6900a03d51000f8410000000813de0ab5800a03d"
            "51000f8505000000e934010000e87e130000e8699c0000e85405f7ffc60540df"
            "540000e828e3fdffa0a0de6600a2d0106500c705887464000000000068008251"
            "0068d07f51006a016a006a0068c8bf7100e8eae8eeff83c418830d8c50710020"
            "68cc01000068800200006a006a006a00e8cbf3eeff83c414a18850710048c1e0"
            "06c78038576e000d40000068cc01000068800200006a006a006a00e8a0f3eeff"
            "83c414a18850710048c1e006c78038576e0020400000a12c936e00506a00e8cd"
            "0afeff83c4086a00e8b3f4eeff83c40433c0a0d01065008945f4e953000000e9"
            "5d000000e8d7c5f9ffc70550b2610000000000c70558b26100000000006a01e8"
            "ac87efff83c4046a2068ccbf7100e87daaefff83c408e83500000085c00f8505"
            "000000e8e80e0000e914000000e90f000000837df4140f8405000000e9a3ffff"
            "ff5f5e5bc9c3"))
        # The apparent loop has no reachable repeat edge: after the conditional
        # FUN_00518200 call both paths jump directly to the epilogue. The jump
        # at 0x0051732c is therefore byte-present but unreachable.
        self.assert_bytes_at_va(0x00517306, bytes.fromhex(
            "e8 35 00 00 00 85 c0 0f 85 05 00 00 00"
            "e8 e8 0e 00 00 e9 14 00 00 00"))
        self.assert_bytes_at_va(0x00517322, bytes.fromhex(
            "83 7d f4 14 0f 84 05 00 00 00 e9 a3 ff ff ff"
            "5f 5e 5b c9 c3"))

    def test_wave30_record_window_cycle_bytes(self):
        # FUN_004f5770 starts with success=1, rejects negative indexes and
        # requires both record handle/value +0x0c and active flag +8.
        self.assert_bytes_at_va(0x004F5779, bytes.fromhex(
            "c7 45 fc 01 00 00 00 83 7d 08 00"
            "0f 8c 78 00 00 00"))
        self.assert_bytes_at_va(0x004F578A, bytes.fromhex(
            "8b 45 08 8b c8 c1 e0 03 8d 04 40"
            "8d 04 81 8d 04 c0 03 c1 8d 04 80"
            "83 bc 80 cc ab 58 00 00"))
        self.assert_bytes_at_va(0x004F57C4, bytes.fromhex(
            "83 bc 80 c8 ab 58 00 00"))
        # The selected record is activated. Only result -1 changes the local
        # success flag to zero; the following helper is still invoked.
        self.assert_bytes_at_va(0x004F57D2, bytes.fromhex(
            "8b 45 08 50 e8 f5 2e 00 00 83 c4 04"
            "83 f8 ff 0f 85 07 00 00 00"
            "c7 45 fc 00 00 00 00"))
        self.assert_bytes_at_va(0x004F57EE, bytes.fromhex(
            "e8 cd 06 00 00"))
        # The close/pop helper is conditional on the local success flag.
        self.assert_bytes_at_va(0x004F57F3, bytes.fromhex(
            "83 7d fc 00 0f 84 05 00 00 00 e8 2e 30 00 00"))

    def test_wave42_record_window_cycle_forwarder_bytes(self):
        # FUN_004f54e0 is a thin one-argument forwarder into the already
        # reconstructed FUN_004f5770 record-window cycle. The oracle leaves
        # the callee's EAX result in place as its own effective result.
        self.assert_bytes_at_va(0x004F54E0, bytes.fromhex(
            "55 8b ec 53 56 57 8b 45 08 50"
            "e8 81 02 00 00 83 c4 04"
            "5f 5e 5b c9 c3"))

    def test_wave31_record_window_cycle_group_bytes(self):
        # FUN_004f5500 is an ascending 1..6 loop around FUN_004f5770. The
        # unusual jump-to-test shape and increment-before-retest order are
        # preserved by the byte pins.
        self.assert_bytes_at_va(0x004F5509, bytes.fromhex(
            "c7 45 fc 01 00 00 00 e9 03 00 00 00"
            "ff 45 fc 83 7d fc 07 0f 8d 11 00 00 00"))
        self.assert_bytes_at_va(0x004F5522, bytes.fromhex(
            "8b 45 fc 50 e8 45 02 00 00 83 c4 04"
            "e9 e2 ff ff ff"))

    def test_wave32_record_one_title_update_bytes(self):
        # FUN_004f6460 formats into a 200-byte stack buffer, looks up record
        # identity 1 and, only when found, passes the record window handle and
        # formatted title to SetWindowTextA in that order.
        self.assert_bytes_at_va(0x004F646C, bytes.fromhex(
            "8d 85 38 ff ff ff 50 e8 f8 fe ff ff 83 c4 04"))
        self.assert_bytes_at_va(0x004F647B, bytes.fromhex(
            "6a 01 e8 3e f4 ff ff 83 c4 04"))
        self.assert_bytes_at_va(0x004F6485, bytes.fromhex(
            "89 85 34 ff ff ff 83 bd 34 ff ff ff ff"
            "0f 84 2e 00 00 00"))
        self.assert_bytes_at_va(0x004F6498, bytes.fromhex(
            "8d 85 38 ff ff ff 50"))
        self.assert_bytes_at_va(0x004F64B8, bytes.fromhex(
            "8b 84 80 cc ab 58 00 50 ff 15 6c 08 72 00"))
        imported = {entry["va"]: entry.get("name")
                    for module in PEImage(EXE).imports()
                    for entry in module["entries"]}
        self.assertEqual(imported.get(0x0072086C), "SetWindowTextA")

    def test_wave33_window_batch_update_bytes(self):
        # FUN_004a1850 has one dead zeroed stack local, then performs three
        # operations in order: identity-one title update, ascending record
        # cycle group, and full restore of record zero.
        self.assert_bytes_at_va(0x004A1859, bytes.fromhex(
            "c7 45 fc 00 00 00 00"))
        self.assert_bytes_at_va(0x004A1860, bytes.fromhex(
            "e8 fb 4b 05 00"))
        self.assert_bytes_at_va(0x004A1865, bytes.fromhex(
            "e8 96 3c 05 00"))
        self.assert_bytes_at_va(0x004A186A, bytes.fromhex(
            "6a 00 e8 7f 69 05 00 83 c4 04"
            "e9 00 00 00 00 5f 5e 5b c9 c3"))

    def test_wave34_current_record_client_update_bytes(self):
        # FUN_004f5ec0 first queries GetClientRect for the current UI handle,
        # then tests record +0x14 bits in priority order: bit 4, bit 1, bit 8.
        self.assert_bytes_at_va(0x004F5EC9, bytes.fromhex(
            "8d 45 f0 50 a1 40 3d 71 00 50 ff 15 d0 07 72 00"))
        self.assert_bytes_at_va(0x004F5EF1, bytes.fromhex(
            "f6 84 80 d4 ab 58 00 04"))
        self.assert_bytes_at_va(0x004F5F26, bytes.fromhex(
            "f6 84 80 d4 ab 58 00 01"))
        self.assert_bytes_at_va(0x004F5F6B, bytes.fromhex(
            "f6 84 80 d4 ab 58 00 08"))
        # The bit-1 path conditionally invokes a function pointer from the
        # parallel callback array at 0x58ab10.
        self.assert_bytes_at_va(0x004F5F34, bytes.fromhex(
            "a1 3c b3 71 00 83 3c 85 10 ab 58 00 00"))
        self.assert_bytes_at_va(0x004F5F47, bytes.fromhex(
            "a1 3c b3 71 00 ff 14 85 10 ab 58 00"))
        # Width is right-left and height is bottom-top before the six-arg
        # helper call; the first argument is the selected window index.
        self.assert_bytes_at_va(0x004F5F79, bytes.fromhex(
            "6a 00 8b 45 fc 2b 45 f4 50"
            "8b 45 f8 2b 45 f0 50 6a 00 6a 00"
            "a1 3c b3 71 00 50 e8 18 01 00 00 83 c4 18"))
        imported = {entry["va"]: entry.get("name")
                    for module in PEImage(EXE).imports()
                    for entry in module["entries"]}
        self.assertEqual(imported.get(0x007207D0), "GetClientRect")

    def test_wave36_screen_refresh_bytes(self):
        # FUN_0044eaf0 begins by invoking the redraw callback at 0x695f00,
        # optionally invokes FUN_00451140 when byte 0x690a04 is nonzero, then
        # redraws controls 0..count-1 with mode 4 in ascending order.
        self.assert_bytes_at_va(0x0044EAF9, bytes.fromhex(
            "c7 45 fc 00 00 00 00 ff 15 00 5f 69 00"))
        self.assert_bytes_at_va(0x0044EB06, bytes.fromhex(
            "33 c0 a0 04 0a 69 00 85 c0 0f 84 05 00 00 00"
            "e8 26 26 00 00"))
        self.assert_bytes_at_va(0x0044EB1A, bytes.fromhex(
            "e9 03 00 00 00 ff 45 fc 8b 45 fc"
            "39 05 0c 76 71 00 0f 8e 13 00 00 00"
            "6a 04 8b 45 fc 50 e8 54 00 00 00"
            "83 c4 08 e9 db ff ff ff"))
        # It then calls FUN_004079d0(4), conditionally invokes the callback
        # at 0x6b741c, and skips the final rectangle helper only when bit 2
        # of the argument is set.
        self.assert_bytes_at_va(0x0044EB44, bytes.fromhex(
            "6a 04 e8 85 8e fb ff 83 c4 04"
            "83 3d 1c 74 6b 00 00"))
        self.assert_bytes_at_va(0x0044EB5B, bytes.fromhex(
            "ff 15 1c 74 6b 00"))
        self.assert_bytes_at_va(0x0044EB61, bytes.fromhex(
            "f6 45 08 04"))
        self.assert_bytes_at_va(0x0044EB6B, bytes.fromhex(
            "68 cb 01 00 00 68 80 02 00 00 6a 00 6a 00"
            "e8 f2 ea ff ff 83 c4 10"))
        self.assert_bytes_at_va(0x0044EB81, bytes.fromhex(
            "c7 05 08 76 71 00 00 00 00 00"))

    def test_wave37_screen_refresh_entry_bytes(self):
        # FUN_0044ead0 is only a forwarding layer: it passes its argument
        # unchanged to FUN_0044eaf0 and then reaches the epilogue.
        self.assert_bytes_at_va(0x0044EAD6, bytes.fromhex(
            "8b 45 08 50 e8 11 00 00 00 83 c4 04"))

    def test_wave38_action_message_bytes(self):
        # FUN_005329d0 initializes a six-dword payload lane with arguments
        # 2..5, payload size 16 and lead value 0x33 or 0x89 depending on arg1.
        self.assert_bytes_at_va(0x005329D9, bytes.fromhex(
            "c7 45 fc 33 00 00 00 c7 45 d8 10 00 00 00"
            "8b 45 0c 89 45 dc 8b 45 10 89 45 e0"
            "8b 45 14 89 45 e4 8b 45 18 89 45 e8"))
        # The action jump table subtracts 4, accepts unsigned values through
        # 0x67 and uses a byte-to-case map followed by a dword target table.
        self.assert_bytes_at_va(0x00532D08, bytes.fromhex(
            "83 6d d4 04 83 7d d4 67 0f 87 9d 00 00 00"
            "8b 45 d4 8a 80 4b 2d 53 00 25 ff 00 00 00"
            "ff 24 85 2b 2d 53 00"))
        self.assert_bytes_at_va(0x00532D2B, bytes.fromhex(
            "ea 2a 53 00 fe 2b 53 00 f6 2c 53 00 f6 2c 53 00"
            "6e 2b 53 00 1b 2a 53 00 8e 2c 53 00"))
        self.assert_bytes_at_va(0x00532D4B, bytes.fromhex(
            "00 07 07 07 07 07 07 01 02 07 03"))
        # Payload sizes are overwritten to 24 for actions 4, 11, 106 and
        # 107, and to 20 for action 105.
        self.assert_bytes_at_va(0x00532ADE, bytes.fromhex(
            "c7 45 d8 18 00 00 00"))
        self.assert_bytes_at_va(0x00532B62, bytes.fromhex(
            "c7 45 d8 18 00 00 00"))
        self.assert_bytes_at_va(0x00532BF2, bytes.fromhex(
            "c7 45 d8 14 00 00 00"))
        self.assert_bytes_at_va(0x00532C82, bytes.fromhex(
            "c7 45 d8 18 00 00 00"))
        # Message emission is cumulative: action >=200 first emits 0xfe,
        # action >=100 may emit 0xfd when dword 0x57b2e6 is zero, and only
        # action <100 emits 0xfc.
        self.assert_bytes_at_va(0x00532DB3, bytes.fromhex(
            "81 7d 10 c8 00 00 00 0f 8c 1d 00 00 00"
            "8b 45 d8 50 8d 45 dc 50 6a 00 68 fe 00 00 00"
            "6a 00 8b 45 fc 50 e8 66 3e fd ff 83 c4 18"))
        self.assert_bytes_at_va(0x00532DDD, bytes.fromhex(
            "83 7d 10 64 0f 8c 2f 00 00 00"
            "83 3d e6 b2 57 00 00 0f 85 22 00 00 00"))
        self.assert_bytes_at_va(0x00532E16, bytes.fromhex(
            "83 7d 10 64 0f 8d 1d 00 00 00"
            "8b 45 d8 50 8d 45 dc 50 6a 00 68 fc 00 00 00"))

    def test_wave29_record_lookup_validation_bytes(self):
        # FUN_004f58c0 scans records 0..6 in order: active flag +8 must be
        # nonzero and record identity dword +0 must equal the argument.
        self.assert_bytes_at_va(0x004F58C9, bytes.fromhex(
            "c7 45 fc 00 00 00 00 e9 03 00 00 00 ff 45 fc"
            "83 7d fc 07"))
        self.assert_bytes_at_va(0x004F58F8, bytes.fromhex(
            "83 bc 80 c8 ab 58 00 00"))
        self.assert_bytes_at_va(0x004F591C, bytes.fromhex(
            "8b 4d 08 39 8c 80 c0 ab 58 00"))
        self.assert_bytes_at_va(0x004F5939, bytes.fromhex(
            "b8 ff ff ff ff"))
        # FUN_004f5810 accepts signed indexes 0..6 only and requires both the
        # record handle/value at +0x0c and active flag +8 to be nonzero.
        self.assert_bytes_at_va(0x004F5816, bytes.fromhex(
            "83 7d 08 00 0f 8c 61 00 00 00"
            "83 7d 08 07 0f 8d 57 00 00 00"))
        self.assert_bytes_at_va(0x004F5840, bytes.fromhex(
            "83 bc 80 cc ab 58 00 00"))
        self.assert_bytes_at_va(0x004F5864, bytes.fromhex(
            "83 bc 80 c8 ab 58 00 00"))
        # FUN_004f5890 forwards the lookup result to the validator and leaves
        # that validator's EAX result intact as its own return value.
        self.assert_bytes_at_va(0x004F5896, bytes.fromhex(
            "8b 45 08 50 e8 21 00 00 00 83 c4 04"
            "50 e8 68 ff ff ff 83 c4 04"))

    def test_wave40_frame_focus_marker_order_bytes(self):
        # The global race loop erases the focus marker near frame entry using
        # the signed word at 0x00645d00 as its car index.
        self.assert_bytes_at_va(0x0048B484, bytes.fromhex(
            "6a 01 0f bf 05 00 5d 64 00 50 e8 1d b7 06 00"
            "83 c4 08"))
        # The tail helper chain tests FUN_004816f0 first; a nonpositive
        # result jumps to the screen-update branch at 0x00493fa3.
        self.assert_bytes_at_va(0x00493E00, bytes.fromhex(
            "e8 eb d8 fe ff 85 c0 0f 8e 96 01 00 00"))
        # That branch chooses between FUN_005272f0 and FUN_00517190 through
        # FUN_00528050.
        self.assert_bytes_at_va(0x00493FA3, bytes.fromhex(
            "e8 a8 40 09 00 85 c0 0f 8e 0a 00 00 00"
            "e8 3b 33 09 00 e9 05 00 00 00 e8 d1 31 08 00"))
        # The redraw path is gated by nonzero freeze word 0x0066d40a. A zero
        # freeze word instead consults 0x0067d9d6 before FUN_00494020.
        self.assert_bytes_at_va(0x00493FBF, bytes.fromhex(
            "0f bf 05 0a d4 66 00 85 c0 0f 85 1e 00 00 00"
            "0f bf 05 d6 d9 67 00 85 c0 0f 84 05 00 00 00"
            "e9 05 00 00 00 e8 39 00 00 00"))
        # Before the tail redraw, the oracle performs the record-one lookup and
        # group update, then calls the focus wrapper with erase_only zero.
        self.assert_bytes_at_va(0x00493FEC, bytes.fromhex(
            "6a 01 e8 cd 18 06 00 83 c4 04"
            "50 e8 e4 14 06 00 83 c4 04"
            "6a 00 0f bf 05 00 5d 64 00 50 e8 a2 2b 06 00"
            "83 c4 08"))

    def test_wave41_session_minute_weather_tail_bytes(self):
        # Every 50 ticks the oracle invokes the periodic helper before the
        # 600-tick minute rollover test.
        self.assert_bytes_at_va(0x00493A52, bytes.fromhex(
            "b9 32 00 00 00 33 c0 66 a1 bc d3 66 00"
            "99 f7 f9 85 d2 0f 85 05 00 00 00 e8 a1 ae 09 00"))
        # Minute rollover clears the tick counter and word 0x0066de62, then
        # increments minute counter 0x0067d82e and tests modulo five.
        self.assert_bytes_at_va(0x00493A6F, bytes.fromhex(
            "33 c0 66 a1 bc d3 66 00 3d 58 02 00 00"
            "0f 8c 7e 03 00 00"
            "66 c7 05 bc d3 66 00 00 00"
            "66 c7 05 62 de 66 00 00 00"
            "66 ff 05 2e d8 67 00 b9 05 00 00 00"))
        # The five-minute network backup is gated by nonzero primary network
        # mode and zero secondary mode before the race-session byte clear.
        self.assert_bytes_at_va(0x00493AB2, bytes.fromhex(
            "83 3d ee b2 57 00 00 0f 84 1f 00 00 00"
            "83 3d e6 b2 57 00 00 0f 85 12 00 00 00"
            "68 2c 89 71 00 68 80 00 00 00 e8 75 86 01 00"))
        backup_offset = data_file_offset(0x0071892C)
        self.assertEqual(self.data[backup_offset:backup_offset + 11], b"Backup.Gps" + bytes(1))
        # Weather drift toward the target is skipped only for the active
        # network pair; upward drift emits message type 5 after crossing 3.
        self.assert_bytes_at_va(0x00493B05, bytes.fromhex(
            "83 3d ee b2 57 00 00 0f 84 12 00 00 00"
            "83 3d e6 b2 57 00 00 0f 84 05 00 00 00"
            "e9 b5 00 00 00"))
        self.assert_bytes_at_va(0x00493B24, bytes.fromhex(
            "0f be 05 ca 5f 64 00 0f be 0d b6 d3 66 00"
            "3b c1 0f 8d 31 00 00 00 fe 05 ca 5f 64 00"
            "0f be 05 ca 5f 64 00 83 f8 03 0f 8e 16 00 00 00"))
        # The post-drift order is refresh helper, then the network-pair/flag
        # gate and direct five-argument action 0x66 message call.
        self.assert_bytes_at_va(0x00493B87, bytes.fromhex(
            "6a 01 e8 a2 d6 fe ff 83 c4 04"
            "83 3d ee b2 57 00 00 0f 84 3b 00 00 00"
            "83 3d e6 b2 57 00 00 0f 85 2e 00 00 00"
            "33 c0 66 a1 08 e5 66 00 a8 08 0f 85 1e 00 00 00"
            "0f be 05 ca 5f 64 00 50 0f be 05 b6 d3 66 00 50"
            "6a 66 6a 00 6a 01 e8 fa ed 09 00 83 c4 14"))
        # The volatility minute counter also runs for single-player or a zero
        # secondary network state, resets at the controlled threshold and then
        # rejects nonpositive signed target weather.
        self.assert_bytes_at_va(0x00493BD9, bytes.fromhex(
            "83 3d ee b2 57 00 00 0f 84 12 00 00 00"
            "83 3d e6 b2 57 00 00 0f 84 05 00 00 00"
            "e9 08 02 00 00 fe 05 60 d2 66 00"
            "33 c0 a0 60 d2 66 00 33 c9 8a 0d d0 d3 66 00"))
        self.assert_bytes_at_va(0x00493C15, bytes.fromhex(
            "c6 05 60 d2 66 00 00 0f be 05 b6 d3 66 00"
            "85 c0 0f 8e d5 01 00 00"))
        # A successful weather change sends action 0x66 before writing the
        # sign-extended target mirror and calling the region helper.
        self.assert_bytes_at_va(0x00493CBA, bytes.fromhex(
            "83 bd 80 f8 ff ff 01 0f 85 39 01 00 00"
            "83 3d ee b2 57 00 00 0f 84 3b 00 00 00"
            "83 3d e6 b2 57 00 00 0f 85 2e 00 00 00"))
        self.assert_bytes_at_va(0x00493D0F, bytes.fromhex(
            "0f be 05 b6 d3 66 00 a3 70 de 66 00"
            "6a 14 6a ff 6a ff e8 ca cc 08 00 83 c4 0c"))
        # Message selection: target 1 uses type 2; otherwise current weather
        # below 2 uses type 1, current above target uses type 4, otherwise 3.
        self.assert_bytes_at_va(0x00493DD7, bytes.fromhex(
            "83 bd c4 f7 ff ff 00 0f 84 12 00 00 00"
            "83 bd c4 f7 ff ff 01 0f 84 4f ff ff ff"
            "e9 65 ff ff ff"))
        self.assert_bytes_at_va(0x00493D5B, bytes.fromhex(
            "0f be 05 ca 5f 64 00 83 f8 02 0f 8d 1b 00 00 00"
            "6a 00 6a 00 6a 00 6a 00 6a 01 6a 00 6a 47"))
        # The signed minute modulo operation uses word 0x0067d82e, and the
        # race-session byte clear is exactly mode 5 plus byte value 2.
        self.assert_bytes_at_va(0x00493A9B, bytes.fromhex(
            "b9 05 00 00 00 0f bf 05 2e d8 67 00"
            "99 f7 f9 85 d2 0f 85 27 01 00 00"))
        self.assert_bytes_at_va(0x00493ADE, bytes.fromhex(
            "33 c0 a0 37 dc 66 00 83 f8 05 0f 85 17 00 00 00"
            "0f be 05 cc d1 66 00 83 f8 02 0f 85 07 00 00 00"
            "c6 05 cc d1 66 00 00"))
        # Downward weather drift is a byte decrement immediately before the
        # refresh helper; there is no message on that path.
        self.assert_bytes_at_va(0x00493B6B, bytes.fromhex(
            "0f be 05 ca 5f 64 00 0f be 0d b6 d3 66 00"
            "3b c1 0f 8e 06 00 00 00 fe 0d ca 5f 64 00"
            "6a 01 e8 a2 d6 fe ff"))
        # The post-change network message repeats the exact push order and
        # direct FUN_005329d0 call used by the drift path.
        self.assert_bytes_at_va(0x00493CE1, bytes.fromhex(
            "33 c0 66 a1 08 e5 66 00 a8 08 0f 85 1e 00 00 00"
            "0f be 05 ca 5f 64 00 50 0f be 05 b6 d3 66 00 50"
            "6a 66 6a 00 6a 01 e8 c4 ec 09 00 83 c4 14"))
        # Weather-change message types 4 and 3 share the same seven-argument
        # commentary boundary shape after the signed current/target compare.
        self.assert_bytes_at_va(0x00493D86, bytes.fromhex(
            "0f be 05 ca 5f 64 00 0f be 0d b6 d3 66 00"
            "3b c1 0f 8e 1b 00 00 00"
            "6a 00 6a 00 6a 00 6a 00 6a 04 6a 00 6a 47"))

    def test_component_quality_access_bytes(self):
        self.assert_bytes_at_va(0x00456DD7, bytes.fromhex("8d 04 40"))
        self.assert_bytes_at_va(0x00456DDA, bytes.fromhex("8d 04 c0"))
        self.assert_bytes_at_va(0x00456DDD, bytes.fromhex("c1 e0 04"))
        self.assert_bytes_at_va(0x00456DE3, bytes.fromhex("8d 0c c9"))
        self.assert_bytes_at_va(0x00456DE6, bytes.fromhex("c1 e1 04"))
        self.assert_bytes_at_va(0x00456DEB, bytes.fromhex("05 80 47 6b 00"))
        self.assert_bytes_at_va(0x004570B9, bytes.fromhex("83 7d f8 12"))
        self.assert_bytes_at_va(0x00457119, bytes.fromhex("83 7d 18 01"))
        self.assert_bytes_at_va(0x00457129, bytes.fromhex("88 01"))
        self.assert_bytes_at_va(0x0045712E, bytes.fromhex("8a 00"))

    def test_component_availability_bytes(self):
        self.assert_bytes_at_va(0x005115B6, bytes.fromhex("83 7d 10 09"))
        self.assert_bytes_at_va(0x005115C0, bytes.fromhex("83 7d 10 08"))
        self.assert_bytes_at_va(0x005115CA, bytes.fromhex("83 7d 10 0a"))
        self.assert_bytes_at_va(0x005115D4, bytes.fromhex("83 7d 10 10"))
        self.assert_bytes_at_va(0x004CE429, bytes.fromhex("83 7d 10 11"))
        self.assert_bytes_at_va(0x004CE463, bytes.fromhex("83 7d 10 0f"))
        self.assert_bytes_at_va(0x004CE48A, bytes.fromhex("8a 80 80 5f 71 00"))
        table_offset = data_file_offset(0x00715F80)
        self.assertEqual(self.data[table_offset + 15], 6)
        self.assertEqual(self.data[table_offset + 17], 6)

if __name__ == "__main__":
    unittest.main()
