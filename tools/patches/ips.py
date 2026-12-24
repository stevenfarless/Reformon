"""IPS patch creation and application.

Pure Python and dependency free. IPS record offsets are 24-bit, so IPS can
only describe targets of up to 16 MiB (0x1000000 bytes). Offset 0x454F46 is
reserved for the "EOF" marker and must never be the start of a record. IPS
cannot truncate a file, so a target shorter than its source is not compatible.

Reference: the IPS format as documented by the ZeroSoft "PATCH" format and
implemented by Lunar IPS and Floating IPS (Flips).
"""

IPS_EOF = 0x454F46
IPS_MAX_SIZE = 0x1000000
_MAX_RECORD = 0xFFFF


class IPSError(Exception):
    """Raised when an IPS patch is malformed or cannot be applied."""


class IPSIncompatible(IPSError):
    """Raised when a target cannot be represented as an IPS patch."""


def _diff_runs(source: bytes, target: bytes):
    """Return [start, end) runs where target differs from source."""
    common = min(len(source), len(target))
    runs = []
    start = None
    for i in range(common):
        if source[i] != target[i]:
            if start is None:
                start = i
        elif start is not None:
            runs.append((start, i))
            start = None
    if start is not None:
        runs.append((start, common))
    if len(target) > common:
        if runs and runs[-1][1] == common:
            runs[-1] = (runs[-1][0], len(target))
        else:
            runs.append((common, len(target)))
    return runs


def _emit_data_records(out: bytearray, offset: int, data: bytes) -> None:
    """Write data records for one run, never starting a record at 0x454F46."""
    i = 0
    n = len(data)
    while i < n:
        chunk = min(_MAX_RECORD, n - i)
        next_start = offset + i + chunk
        if i + chunk < n and next_start == IPS_EOF:
            # A record may not start at the reserved offset. Move the boundary
            # by one byte so the reserved byte is covered inside a record.
            chunk = chunk - 1 if chunk > 1 else chunk + 1
        pos = offset + i
        if pos == IPS_EOF:
            raise IPSIncompatible("record would start at reserved offset 0x454F46")
        out += pos.to_bytes(3, "big")
        out += chunk.to_bytes(2, "big")
        out += data[i:i + chunk]
        i += chunk


def create_ips(source: bytes, target: bytes) -> bytes:
    """Create an IPS patch that turns source into target."""
    if not source:
        raise IPSIncompatible("source is empty")
    if len(target) > IPS_MAX_SIZE:
        raise IPSIncompatible(
            f"target is {len(target)} bytes; IPS cannot address more than {IPS_MAX_SIZE} bytes"
        )
    if len(target) < len(source):
        raise IPSIncompatible(
            "target is shorter than source; IPS cannot truncate the output file"
        )

    runs = _diff_runs(source, target)
    if not runs:
        raise IPSIncompatible("source and target are identical; nothing to patch")

    merged = []
    for start, end in runs:
        if start == IPS_EOF:
            if not merged:
                raise IPSIncompatible(
                    "the first change starts at 0x454F46, the reserved IPS EOF offset"
                )
            prev_start, _prev_end = merged[-1]
            # Absorb the gap (unchanged bytes) so no record starts at the
            # reserved offset.
            merged[-1] = (prev_start, end)
        else:
            merged.append((start, end))

    out = bytearray(b"PATCH")
    for start, end in merged:
        if end > IPS_MAX_SIZE:
            raise IPSIncompatible("patch record would extend past 16 MiB")
        _emit_data_records(out, start, target[start:end])
    out += b"EOF"
    return bytes(out)


def apply_ips(patch: bytes, source: bytes) -> bytes:
    """Apply an IPS patch to source and return the patched bytes."""
    if not patch.startswith(b"PATCH"):
        raise IPSError("not an IPS patch (missing PATCH header)")
    buf = bytearray(source)
    pos = 5
    end_of_patch = len(patch)
    while True:
        if pos + 3 > end_of_patch:
            raise IPSError("truncated IPS patch (missing EOF marker)")
        offset = int.from_bytes(patch[pos:pos + 3], "big")
        pos += 3
        if offset == IPS_EOF:
            break
        if pos + 2 > end_of_patch:
            raise IPSError("truncated IPS record header")
        size = int.from_bytes(patch[pos:pos + 2], "big")
        pos += 2
        if size == 0:
            if pos + 3 > end_of_patch:
                raise IPSError("truncated IPS RLE record")
            count = int.from_bytes(patch[pos:pos + 2], "big")
            value = patch[pos + 2]
            pos += 3
            if count == 0:
                raise IPSError("invalid IPS RLE record with count 0")
            chunk = bytes([value]) * count
        else:
            if pos + size > end_of_patch:
                raise IPSError("truncated IPS data record")
            chunk = patch[pos:pos + size]
            pos += size
        chunk_end = offset + len(chunk)
        if chunk_end > IPS_MAX_SIZE:
            raise IPSError("IPS record extends past 16 MiB")
        if chunk_end > len(buf):
            buf.extend(b"\x00" * (chunk_end - len(buf)))
        buf[offset:chunk_end] = chunk
    if pos != end_of_patch:
        raise IPSError("unexpected bytes after IPS EOF marker")
    return bytes(buf)
