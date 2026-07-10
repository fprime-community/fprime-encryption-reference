"""Unit tests for the SDLS ROT-byte GDS framing plugin (SAMPLE ONLY -- NOT SECURE)"""

import struct

import pytest

from sdls_rot_plugin import SdlsRotFramerDeframer


@pytest.fixture
def key_file(tmp_path):
    path = tmp_path / "rot.key"
    path.write_bytes(b"K")
    return str(path)


def test_frame_prepends_sa_and_rotates(key_file):
    framer = SdlsRotFramerDeframer(key_file, 1)
    data = bytes(range(256))
    framed = framer.frame(data)
    assert framed[:2] == struct.pack(">H", 1)
    assert framed[2:] == bytes((byte + ord("K")) & 0xFF for byte in data)


def test_frame_empty_data(key_file):
    framer = SdlsRotFramerDeframer(key_file, 0x1234)
    assert framer.frame(b"") == struct.pack(">H", 0x1234)


def test_deframe_pass_through(key_file):
    framer = SdlsRotFramerDeframer(key_file, 1)
    packet, remaining, discarded = framer.deframe(b"\x01\x02\x03")
    assert (packet, remaining, discarded) == (b"\x01\x02\x03", b"", b"")
    assert framer.deframe(b"") == (None, b"", b"")


def test_deframe_all_terminates(key_file):
    framer = SdlsRotFramerDeframer(key_file, 1)
    packets, remaining, discarded = framer.deframe_all(b"\x01\x02\x03", no_copy=False)
    assert packets == [b"\x01\x02\x03"]
    assert remaining == b""
    assert discarded == b""


def test_check_arguments_missing_file():
    with pytest.raises(ValueError, match="does not exist"):
        SdlsRotFramerDeframer.check_arguments("/nonexistent/rot.key", 1)


def test_check_arguments_empty_file(tmp_path):
    path = tmp_path / "empty.key"
    path.write_bytes(b"")
    with pytest.raises(ValueError, match="empty"):
        SdlsRotFramerDeframer.check_arguments(str(path), 1)


def test_check_arguments_bad_sa(key_file):
    with pytest.raises(ValueError, match="16 bits"):
        SdlsRotFramerDeframer.check_arguments(key_file, 0x10000)
