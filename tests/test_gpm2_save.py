import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from tools.gpm2_save import SaveFormatError, decode_compressed_container, decode_rle_packet_stream


class SaveCompressionTests(unittest.TestCase):
    def test_literal_and_run_packets(self):
        payload = bytes([3]) + b"abc" + bytes([0x82]) + b"x"
        decoded, used = decode_rle_packet_stream(payload, expected_size=6)
        self.assertEqual(decoded, b"abcxxx")
        self.assertEqual(used, len(payload))

    def test_container_decodes_x_chunks_until_z(self):
        payload = bytes([3]) + b"abc" + bytes([0x82]) + b"x"
        container = b"X" + len(payload).to_bytes(2, "little") + payload + b"Z"
        plaintext, chunks = decode_compressed_container(container, chunk_output_size=6)
        self.assertEqual(plaintext, b"abcxxx")
        self.assertEqual(len(chunks), 1)
        self.assertEqual(chunks[0].compressed_size, len(payload))

    def test_container_rejects_bad_marker(self):
        with self.assertRaises(SaveFormatError):
            decode_compressed_container(b"Q\x00")

    def test_literal_overrun_is_rejected(self):
        with self.assertRaises(SaveFormatError):
            decode_rle_packet_stream(bytes([2]) + b"a", expected_size=2)


if __name__ == "__main__":
    unittest.main()
