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
