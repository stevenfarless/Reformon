"""BPS patch creation and application.

Pure Python and dependency free. Implements the BPS1 format as specified by
byuu (public domain): https://github.com/Alcaro/Flips/blob/master/bps_spec.md

The creator only emits SourceRead (0) and TargetRead (1) actions. It compares
source and target at the same offsets, which is a good fit for a GBA ROM that
keeps its sections at fixed addresses. The applier supports all four actions
(SourceRead, TargetRead, SourceCopy, TargetCopy), so it can also apply BPS
patches made by other tools such as Floating IPS.
"""

import zlib

BPS_MAGIC = b"BPS1"
_HEADER_AND_FOOTER = 4 + 12  # magic + three 32-bit CRC values

ACTION_SOURCE_READ = 0
ACTION_TARGET_READ = 1
ACTION_SOURCE_COPY = 2
ACTION_TARGET_COPY = 3


class BPSError(Exception):
    """Raised when a BPS patch is malformed or cannot be applied."""


def _encode_number(out: bytearray, value: int) -> None:
    if value < 0:
        raise ValueError("BPS numbers cannot be negative")
    while True:
        x = value & 0x7F
        value >>= 7
        if value == 0:
            out.append(0x80 | x)
            return
        out.append(x)
        value -= 1


def _decode_number(buf: bytes, pos: int, end: int):
    data = 0
    shift = 1
    while True:
        if pos >= end:
            raise BPSError("truncated BPS number")
        x = buf[pos]
        pos += 1
        data += (x & 0x7F) * shift
        if x & 0x80:
            return data, pos
        shift <<= 7
        data += shift
        if shift > (1 << 63):
            raise BPSError("BPS number is too large")


def _encode_action(out: bytearray, action: int, length: int) -> None:
    if length < 1:
        raise ValueError("BPS action length must be at least 1")
    _encode_number(out, ((length - 1) << 2) | action)


def create_bps(source: bytes, target: bytes, metadata: bytes = b"") -> bytes:
    """Create a BPS patch that turns source into target."""
    out = bytearray(BPS_MAGIC)
    _encode_number(out, len(source))
    _encode_number(out, len(target))
    _encode_number(out, len(metadata))
    out += metadata

    common = min(len(source), len(target))
    i = 0
    while i < common:
        if source[i] == target[i]:
            j = i + 1
            while j < common and source[j] == target[j]:
                j += 1
            _encode_action(out, ACTION_SOURCE_READ, j - i)
            i = j
        else:
            j = i + 1
            while j < common and source[j] != target[j]:
                j += 1
            _encode_action(out, ACTION_TARGET_READ, j - i)
            out += target[i:j]
            i = j

    if len(target) > common:
        _encode_action(out, ACTION_TARGET_READ, len(target) - common)
        out += target[common:]

    out += zlib.crc32(source).to_bytes(4, "little")
    out += zlib.crc32(target).to_bytes(4, "little")
    out += zlib.crc32(bytes(out)).to_bytes(4, "little")
    return bytes(out)


def read_bps_info(patch: bytes) -> dict:
    """Parse header and footer of a BPS patch without applying it."""
    if len(patch) < _HEADER_AND_FOOTER or not patch.startswith(BPS_MAGIC):
        raise BPSError("not a BPS patch (missing BPS1 header)")
    footer = len(patch) - 12
    pos = 4
    source_size, pos = _decode_number(patch, pos, footer)
    target_size, pos = _decode_number(patch, pos, footer)
    metadata_size, pos = _decode_number(patch, pos, footer)
    if pos + metadata_size > footer:
        raise BPSError("BPS metadata length exceeds patch size")
    return {
        "source_size": source_size,
        "target_size": target_size,
        "metadata": patch[pos:pos + metadata_size],
        "source_crc32": int.from_bytes(patch[footer:footer + 4], "little"),
        "target_crc32": int.from_bytes(patch[footer + 4:footer + 8], "little"),
        "patch_crc32": int.from_bytes(patch[footer + 8:footer + 12], "little"),
    }


def apply_bps(patch: bytes, source: bytes) -> bytes:
    """Apply a BPS patch to source and return the patched bytes."""
    info = read_bps_info(patch)
    footer = len(patch) - 12

    if zlib.crc32(patch[:footer + 8]) != info["patch_crc32"]:
        raise BPSError("BPS patch checksum mismatch (the patch file is damaged)")
    if zlib.crc32(source) != info["source_crc32"]:
        raise BPSError("BPS source checksum mismatch (wrong or modified base ROM)")

    pos = 4
    _source_size, pos = _decode_number(patch, pos, footer)
    target_size, pos = _decode_number(patch, pos, footer)
    metadata_size, pos = _decode_number(patch, pos, footer)
    pos += metadata_size

    out = bytearray()
    source_relative = 0
    target_relative = 0

    while pos < footer:
        data, pos = _decode_number(patch, pos, footer)
        action = data & 3
        length = (data >> 2) + 1
        if length > target_size - len(out):
            raise BPSError("BPS action would write past the declared target size")

        if action == ACTION_SOURCE_READ:
            # Linear read from source at the current output offset.
            if len(out) + length > len(source):
                raise BPSError("SourceRead goes past the end of the source")
            out += source[len(out):len(out) + length]
        elif action == ACTION_TARGET_READ:
            if pos + length > footer:
                raise BPSError("TargetRead data goes past the end of the patch")
            out += patch[pos:pos + length]
            pos += length
        elif action == ACTION_SOURCE_COPY:
            offset, pos = _decode_number(patch, pos, footer)
            source_relative += (-1 if offset & 1 else 1) * (offset >> 1)
            if source_relative < 0 or source_relative + length > len(source):
                raise BPSError("SourceCopy points outside the source file")
            out += source[source_relative:source_relative + length]
            source_relative += length
        else:  # ACTION_TARGET_COPY
            offset, pos = _decode_number(patch, pos, footer)
            target_relative += (-1 if offset & 1 else 1) * (offset >> 1)
            if target_relative < 0:
                raise BPSError("TargetCopy points before the start of the output")
            # Copy byte by byte so overlapping copies work (run-length trick).
            for _ in range(length):
                if target_relative >= len(out):
                    raise BPSError("TargetCopy points past the current output")
                out.append(out[target_relative])
                target_relative += 1

    if len(out) != target_size:
        raise BPSError(f"BPS output size mismatch: got {len(out)}, expected {target_size}")
    if zlib.crc32(bytes(out)) != info["target_crc32"]:
        raise BPSError("BPS target checksum mismatch (output is not the expected ROM)")
    return bytes(out)
