import pytest

from tools import match, match_reach

FRAME = ["push ebp", "mov ebp, esp", "sub esp, 0x20"]


def reach(*texts):
    lines = [(0x1000 + index, b"", text) for index, text in enumerate(FRAME + list(texts))]
    return match_reach.Reach(lines, lambda target: int(target, 16), {})


@pytest.fixture(scope="module")
def program():
    return match_reach.Program()


def test_a_member_read_through_a_parameter_counts_up_to_its_end():
    found = reach("mov eax, dword ptr [ebp + 8]", "movsx ecx, word ptr [eax + 6]", "mov dword ptr [eax], ecx")
    assert dict(found.touched) == {("parameter", 0): 8}


def test_a_parameter_kept_in_a_local_is_still_the_parameter():
    found = reach("mov eax, dword ptr [ebp + 0xc]", "mov dword ptr [ebp - 4], eax", "mov ecx, dword ptr [ebp - 4]", "mov edx, dword ptr [ecx + 0x10]")
    assert dict(found.touched) == {("parameter", 1): 0x14}


def test_a_structure_copy_counts_its_odd_bytes():
    """join_link_players copies 34 bytes: eight words of four bytes and one of two."""
    found = reach("mov esi, dword ptr [ebp + 8]", "mov ecx, 8", "rep movsd dword ptr es:[edi], dword ptr [esi]", "movsw word ptr es:[edi], word ptr [esi]")
    assert dict(found.touched) == {("parameter", 0): 34}


def test_a_register_means_nothing_after_a_jump_target():
    lines = [(0x1000, b"", "mov eax, dword ptr [ebp + 8]"), (0x1003, b"", "mov ecx, dword ptr [eax + 4]"), (0x1006, b"", "jne 0x1003")]
    assert dict(match_reach.Reach(lines, int, {}).touched) == {}


def test_an_index_steps_through_a_parameter_and_gives_no_size():
    found = reach("mov eax, dword ptr [ebp + 8]", "mov ecx, dword ptr [ebp - 4]", "mov dl, byte ptr [eax + ecx*2]")
    assert not found.touched and found.stepped == {("parameter", 0)}


def test_the_arguments_of_a_call_are_the_words_it_cleans_up():
    found = reach("push 5", "lea eax, [ebp - 0x10]", "push eax", "call 0x2000", "add esp, 8")
    assert [(target, arguments) for target, arguments, _ in found.calls] == [(0x2000, [("local", -0x10, 0), ("number", 5, 0)])]


def test_what_a_callee_reads_reaches_its_callers(program):
    names = match.ledger_names()
    assert program.reads[names["join_link_players"]][0] == 34
    assert program.reads[names["start_network_transfer"]][2] == 24
    assert program.reads[names["open_window"]][1] == 16     # it only hands the address on to create_window


def test_no_call_reaches_past_the_local_it_is_given(program):
    """The bytes agree either way, but the values behind the local would look like dead code."""
    found = {}
    for path in match.source_files():
        past = match_reach.past(program, int(path.stem[3:], 16), path.read_text(encoding="utf-8"))
        if past:
            found[path.name] = [(name, size) for name, _, size, _, _ in past]
    assert found == {}
