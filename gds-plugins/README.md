# SDLS ROT-Byte GDS Framing Plugin

> [!WARNING]
> **SAMPLE ONLY — NOT SECURE.** This plugin implements a trivial ROT-byte cipher
> for demonstration of the SDLS plugin interfaces. It provides no
> confidentiality, integrity, nor authenticity. Do not use it to protect real
> systems.

An `fprime-gds` framing plugin implementing the ground side of this project's
SDLS ROT-byte reference encryption. It registers a framing selection named
`ccsds-sdls-rot` composed of (innermost first):

1. Space Packet framing
2. SDLS ROT-byte layer: the 1-byte key (read from a key file) is added to each
   byte of the space packet (modulo 256), and the big-endian 16-bit security
   association (SA) index is prepended
3. CCSDS Space Data Link (TC/TM) transfer framing

This mirrors the flight uplink path of the `ComCcsdsSdls` subtopology used by
`ReferenceDeployment`: TC deframer → `CcsdsSdlsDeframer` → `SdlsSaRouter` →
`RotByteDecryptor` → space packet deframer. On the downlink, the flight
`CcsdsSdlsFramer` prepends the SA index it encrypted with; the plugin strips
it and ROT-decrypts when the SA matches `--rot-sa-index` (other SAs, e.g. the
plaintext default SA 0, pass through unmodified).

## Installation

From the same virtual environment that `fprime-gds` is installed into:

```bash
cd gds-plugins
pip install -e .
```

Verify the plugin registered by checking `fprime-gds --help` for the
`ccsds-sdls-rot` framing selection and its options.

## Usage

From the project root (so the default `rot.key` path resolves):

```bash
fprime-gds --framing-selection ccsds-sdls-rot \
    -d build-artifacts/Linux/EncryptionReference_ReferenceDeployment
```

Options:

| Option | Default | Description |
|---|---|---|
| `--rot-key-file` | `rot.key` | Path to the key file; the first byte is the ROT key. Must match the file loaded by the deployment's `SdlsFileKeyManager`. |
| `--rot-sa-index` | `1` | SA index to uplink with. SA 1 maps to the `RotByteDecryptor` in the reference topology (SA 0 is plaintext). |

## Testing

```bash
pip install pytest
cd gds-plugins
python -m pytest test
```
