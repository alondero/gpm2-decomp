"""Independent reader for Grand Prix Manager 2 compressed save containers.

This is reconstruction tooling, not part of the faithful game core. It mirrors the
container contract recovered from the pinned executable; malformed-input behaviour
is deliberately stricter here so extraction failures are visible.
"""

from __future__ import annotations

from dataclasses import dataclass


class SaveFormatError(ValueError):
    pass


@dataclass(frozen=True)
class CompressedChunk:
    compressed_size: int
    decompressed: bytes
    input_bytes_used: int


def decode_rle_packet_stream(payload: bytes, expected_size: int = 50000) -> tuple[bytes, int]:
    """Decode one original control-byte run-length stream.

    Controls below 0x7f introduce that many literal bytes. Controls greater than
    or equal to 0x7f repeat the following byte control - 0x7f times.
    """

    output = bytearray()
    pos = 0
    while len(output) < expected_size:
        if pos >= len(payload):
            raise SaveFormatError("compressed packet stream ended before the fixed output size")
        control = payload[pos]
        pos += 1
        if control < 0x7F:
            count = control
            if pos + count > len(payload):
                raise SaveFormatError("literal packet overruns compressed chunk")
            output += payload[pos : pos + count]
            pos += count
        else:
            count = control - 0x7F
            if pos >= len(payload):
                raise SaveFormatError("run packet is missing its repeated byte")
            output += bytes([payload[pos]]) * count
            pos += 1
        if len(output) > expected_size:
            raise SaveFormatError("packet stream overruns the fixed output size")
    return bytes(output), pos


def decode_compressed_container(data: bytes, chunk_output_size: int = 50000) -> tuple[bytes, list[CompressedChunk]]:
    """Decode the original X-length-prefixed chunks terminated by Z."""

    pos = 0
    plaintext = bytearray()
    chunks: list[CompressedChunk] = []
    while True:
        if pos >= len(data):
            raise SaveFormatError("compressed save ended before the Z terminator")
        marker = data[pos]
        pos += 1
        if marker == ord("Z"):
            return bytes(plaintext), chunks
        if marker != ord("X"):
            raise SaveFormatError(f"invalid compressed chunk marker 0x{marker:02x}")
        if pos + 2 > len(data):
            raise SaveFormatError("truncated compressed chunk size")
        size = int.from_bytes(data[pos : pos + 2], "little")
        pos += 2
        if pos + size > len(data):
            raise SaveFormatError("truncated compressed chunk payload")
        decoded, used = decode_rle_packet_stream(data[pos : pos + size], expected_size=chunk_output_size)
        plaintext += decoded
        chunks.append(CompressedChunk(size, decoded, used))
        pos += size
