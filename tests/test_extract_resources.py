"""The resources that a build reads out of the player's own program."""
import pytest

from tools import extract_resources, match
from tools.pe_inventory import PEImage


def test_a_resource_file_can_be_read_back():
    found = [(3, 1, 2057, b"abcde"), (5, "RACE", 2057, b"1234"), ("OWN", 7, 0, b"")]
    data = extract_resources.res_file(found)
    assert len(data) % 4 == 0
    assert extract_resources.read_res(data) == found


@pytest.mark.skipif(not match.ORACLE.is_file(), reason="oracle missing")
def test_every_resource_and_picture_is_extracted(tmp_path):
    image = PEImage(match.ORACLE)
    target = extract_resources.extract(image, tmp_path)
    found = extract_resources.read_res(target.read_bytes())
    assert len(found) == len(image.resources()) == 336
    assert {kind for kind, *_ in found} == {3, 4, 5, 6, 14}
    assert (tmp_path / "tag_player_picture.bin").stat().st_size == 1280
