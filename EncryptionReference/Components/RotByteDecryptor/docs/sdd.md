# EncryptionReference::RotByteDecryptor

> [!WARNING]
> **SAMPLE ONLY — NOT SECURE.** This component is an educational example demonstrating
> the SDLS decryption and key-management interfaces. The ROT-byte cipher provides NO
> confidentiality, NO integrity, and NO authenticity — it is trivially reversible without
> the key. Do not use it where any security property of the data link is required.

The `EncryptionReference::RotByteDecryptor` component is a sample implementation of the `Svc.Ccsds.CcsdsSdlsDecrypt` interface. Upon each decryption request it retrieves a 1-byte key from an SDLS key manager via the `Svc.Ccsds.SdlsKeyInterfaceClient` `keyGet` port and subtracts that byte from every byte of the data in place (modulo 256) — the inverse of `EncryptionReference::RotByteEncryptor`. No memory is allocated: the incoming buffer is modified and forwarded.

## Functionality

- Receives an SA index, iv/data buffer, and frame context on the guarded `decryptIn` port; the SA index is ignored.
- Requests a key via `keyGet` using an on-stack `SdlsKeyBuffer`.
- On key retrieval success with a 1-byte key: subtracts the key byte from each data byte in place and forwards the buffer and context out `decryptOut` with `SdlsStatus.SUCCESS`.
- On a non-SUCCESS key status or a key of unexpected length: emits a WARNING_HI event and forwards the unmodified buffer out `decryptOut` with `SdlsStatus.KEY_ERROR`.
- Passes ownership returns received on `decryptReturnIn` upstream via `bufferReturnOut` (the forwarded buffer is the incoming buffer, as no allocation occurs).

## Port Descriptions

| Kind          | Name            | Port Type                     | Description |
|---------------|-----------------|-------------------------------|-------------|
| guarded input | decryptIn       | Svc.Ccsds.CcsdsSdlsEncryption | Receives the SA index and iv/data buffer (from `CcsdsSdlsDecrypt` interface). |
| output        | decryptOut      | Svc.Ccsds.CcsdsSdlsData       | Sends the operation status and (in-place decrypted) data downstream. |
| sync input    | decryptReturnIn | Svc.ComDataWithContext        | Receives back ownership of buffers sent on `decryptOut`. |
| output        | bufferReturnOut | Svc.ComDataWithContext        | Returns the incoming iv/data buffer for deallocation. |
| output        | keyGet          | Svc.Ccsds.SdlsKey             | Requests the ROT key from an SDLS key manager (from `SdlsKeyInterfaceClient` interface). |

## Events

| Name | Severity | Description |
|------|----------|-------------|
| KeyRetrievalFailed | WARNING_HI | Key retrieval returned a non-SUCCESS status. |
| KeyLengthMismatch  | WARNING_HI | The retrieved key was not exactly 1 byte long. |

## Requirements

| Name | Description | Validation |
|------|-------------|------------|
| ENCREF-ROT-DEC-001 | Upon receiving data on `decryptIn`, the RotByteDecryptor shall request a key via `keyGet`. | Unit Test |
| ENCREF-ROT-DEC-002 | On key retrieval SUCCESS with a 1-byte key, the RotByteDecryptor shall subtract the key byte from each byte of the data in place (modulo 256) and forward the buffer and context out `decryptOut` with `SdlsStatus.SUCCESS`. | Unit Test |
| ENCREF-ROT-DEC-003 | On a non-SUCCESS key status or a key of length other than 1 byte, the RotByteDecryptor shall forward the unmodified buffer out `decryptOut` with `SdlsStatus.KEY_ERROR` and emit a WARNING_HI event. | Unit Test |
| ENCREF-ROT-DEC-004 | Upon receiving ownership of a buffer back on `decryptReturnIn`, the RotByteDecryptor shall pass it upstream via `bufferReturnOut`. | Unit Test |
| ENCREF-ROT-DEC-005 | The RotByteDecryptor shall be prominently marked as a NOT SECURE sample in its component model and documentation. | Inspection |

## See Also

- [`EncryptionReference/Components/RotByteEncryptor`](../../RotByteEncryptor/docs/sdd.md) — the matching ROT-byte encryptor
- `Svc/Ccsds/Interfaces/CcsdsSdlsDecrypt.fpp`, `Svc/Ccsds/Interfaces/SdlsKey.fpp`
- `Svc/Ccsds/SdlsFileKeyManager` — file-backed key manager supplying the ROT key
