"""GDS framing plugin for the SDLS ROT-byte reference encryption.

WARNING: SAMPLE ONLY -- NOT SECURE. This plugin mirrors the ROT-byte cipher of
the EncryptionReference.RotByteEncryptor/RotByteDecryptor components: a 1-byte
key is added to each byte of the data (modulo 256). It provides NO
confidentiality, integrity, or authenticity. Do not use outside of examples
and testing.

The plugin registers a "framing" selection named `ccsds-sdls-rot` composed of
(innermost first):

1. Space Packet framing
2. SDLS ROT-byte layer: ROT-byte encryption of the space packet, prefixed with
   the big-endian 16-bit security association (SA) index
3. CCSDS Space Data Link (TC/TM) transfer framing

matching the uplink path of the ComCcsdsSdls subtopology (TC deframer ->
SDLS deframer -> SA router -> ROT decryptor -> space packet deframer). On
the downlink, the SDLS framer prepends the SA index it encrypted with; the
plugin strips it and ROT-decrypts when the SA matches the configured ROT SA
(other SAs, e.g. the plaintext default, pass through unmodified).
"""

import struct
from pathlib import Path
from typing import List, Type

from fprime_gds.common.communication.framing import FramerDeframer
from fprime_gds.common.communication.ccsds.chain import ChainedFramerDeframer
from fprime_gds.common.communication.ccsds.space_data_link import (
    SpaceDataLinkFramerDeframer,
)
from fprime_gds.common.communication.ccsds.space_packet import (
    SpacePacketFramerDeframer,
)
from fprime_gds.plugin.definitions import gds_plugin


class SdlsRotFramerDeframer(FramerDeframer):
    """SDLS ROT-byte layer: SA index prefix plus ROT-byte encryption.

    WARNING: SAMPLE ONLY -- NOT SECURE.

    Framing adds the 1-byte key (read from a key file) to each byte of the
    data, then prepends the big-endian U16 SA index consumed by the flight
    CcsdsSdlsDeframer. Deframing strips the SA index prepended by the flight
    CcsdsSdlsFramer and ROT-decrypts when it matches the configured ROT SA;
    other SAs are treated as plaintext.
    """

    SA_HEADER_SIZE = 2
    ROT_KEY_LENGTH = 1

    def __init__(self, rot_key_file, rot_sa_index):
        """Initialize with the key file path and SA index to uplink with"""
        self.key_byte = Path(rot_key_file).read_bytes()[0]
        self.sa_index = rot_sa_index

    def frame(self, data):
        """ROT-byte 'encrypt' the data and prepend the SA index"""
        rotated = bytes((byte + self.key_byte) & 0xFF for byte in data)
        return struct.pack(">H", self.sa_index) + rotated

    def deframe(self, data, no_copy=False):
        """Strip the SA index and decrypt when the SA matches the ROT SA"""
        if not data or len(data) < self.SA_HEADER_SIZE:
            return None, b"", b""
        (sa_index,) = struct.unpack_from(">H", data)
        payload = data[self.SA_HEADER_SIZE :]
        if sa_index == self.sa_index:
            payload = bytes((byte - self.key_byte) & 0xFF for byte in payload)
        return payload, b"", b""

    @classmethod
    def get_arguments(cls):
        """Arguments to request from the CLI"""
        return {
            ("--rot-key-file",): {
                "type": str,
                "help": "Path to the ROT key file (first byte is the key)",
                "default": "rot.key",
                "required": False,
            },
            ("--rot-sa-index",): {
                "type": lambda input_arg: int(input_arg, 0),
                "help": "Security association index to uplink with (SA mapped to the ROT decryptor)",
                "default": 1,
                "required": False,
            },
        }

    @classmethod
    def check_arguments(cls, rot_key_file, rot_sa_index):
        """Check arguments from the CLI"""
        key_path = Path(rot_key_file)
        if not key_path.is_file():
            raise ValueError(f"--rot-key-file '{rot_key_file}' does not exist")
        if len(key_path.read_bytes()) < cls.ROT_KEY_LENGTH:
            raise ValueError(f"--rot-key-file '{rot_key_file}' is empty")
        if not 0 <= rot_sa_index <= 0xFFFF:
            raise ValueError("--rot-sa-index must fit in 16 bits")


@gds_plugin(FramerDeframer)
class SdlsRotSpacePacketSpaceDataLinkFramerDeframer(ChainedFramerDeframer):
    """Space Data Link framing with an SDLS ROT-byte layer around Space Packets.

    WARNING: SAMPLE ONLY -- NOT SECURE.
    """

    @classmethod
    def get_composites(cls) -> List[Type[FramerDeframer]]:
        """Return the composite list of this chain (innermost first)"""
        return [
            SpacePacketFramerDeframer,
            SdlsRotFramerDeframer,
            SpaceDataLinkFramerDeframer,
        ]

    @classmethod
    def get_name(cls):
        """Name of this implementation provided to CLI"""
        return "ccsds-sdls-rot"
