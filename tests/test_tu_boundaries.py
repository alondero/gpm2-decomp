"""Tests for the translation-unit evidence in tools/tu_boundaries.py."""
from tools import tu_boundaries


def test_private_literals_drop_strings_used_by_several_functions():
    rows = [(0x401000, [0x715000, 0x715100]), (0x401100, [0x715010, 0x715100]), (0x401200, [0x715100])]
    assert tu_boundaries.private_literals(rows) == [(0x401000, [0x715000]), (0x401100, [0x715010])]


def test_inversions_count_neighbours_whose_literals_go_backwards():
    rows = [(1, [0x10]), (2, [0x20, 0x08]), (3, [0x30])]
    assert tu_boundaries.inversions(rows) == [(1, 2)]


def test_boundary_candidates_report_data_between_neighbouring_literals():
    rows = [(0x401000, [0x715000]), (0x401100, [0x715008]), (0x401200, [0x715040])]
    referenced = {0x715010, 0x715020}
    candidates = tu_boundaries.boundary_candidates(rows, referenced, lambda address: address + 8)
    assert candidates == [(0x401100, 0x401200, 0x30, 2)]
