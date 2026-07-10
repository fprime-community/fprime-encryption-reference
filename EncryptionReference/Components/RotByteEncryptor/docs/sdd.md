# EncryptionReference::RotByteEncryptor

> [!WARNING]
> **SAMPLE ONLY — NOT SECURE.** This component is an educational example demonstrating
> the SDLS encryption and key-management interfaces. The ROT-byte cipher provides NO
> confidentiality, NO integrity, and NO authenticity — it is trivially reversible without
> the key. Do not use it where any security property of the data link is required.

The `EncryptionReference::RotByteEncryptor` component is a sample implementation of the `Svc.Ccsds.CcsdsSdlsEncrypt` interface. Upon each encryption request it retrieves a 1-byte key from an SDLS key manager via the `Svc.Ccsds.SdlsKeyInterfaceClient` `keyGet` port and adds that byte to every byte of the data in place (modulo 256). No memory is allocated: the incoming buffer is modified and forwarded.

## Functionality

- Receives an SA index, iv/data buffer, and frame context on the guarded `encryptIn` port; the SA index is ignored.
- Requests a key via `keyGet` using an on-stack `SdlsKeyBuffer`.
- On key retrieval success with a 1-byte key: adds the key byte to each data byte in place and forwards the buffer and context out `encryptOut` with `SdlsStatus.SUCCESS`.
- On a non-SUCCESS key status or a key of unexpected length: emits a WARNING_HI event and forwards the unmodified buffer out `encryptOut` with `SdlsStatus.KEY_ERROR`.
- Passes ownership returns received on `encryptReturnIn` upstream via `bufferReturnOut` (the forwarded buffer is the incoming buffer, as no allocation occurs).

## Port Descriptions

| Kind          | Name            | Port Type                     | Description |
|---------------|-----------------|-------------------------------|-------------|
| guarded input | encryptIn       | Svc.Ccsds.CcsdsSdlsEncryption | Receives the SA index and iv/data buffer (from `CcsdsSdlsEncrypt` interface). |
| output        | encryptOut      | Svc.Ccsds.CcsdsSdlsData       | Sends the operation status and (in-place encrypted) data downstream. |
| sync input    | encryptReturnIn | Svc.ComDataWithContext        | Receives back ownership of buffers sent on `encryptOut`. |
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
| ENCREF-ROT-ENC-001 | Upon receiving data on `encryptIn`, the RotByteEncryptor shall request a key via `keyGet`. | Unit Test |
| ENCREF-ROT-ENC-002 | On key retrieval SUCCESS with a 1-byte key, the RotByteEncryptor shall add the key byte to each byte of the data in place (modulo 256) and forward the buffer and context out `encryptOut` with `SdlsStatus.SUCCESS`. | Unit Test |
| ENCREF-ROT-ENC-003 | On a non-SUCCESS key status or a key of length other than 1 byte, the RotByteEncryptor shall forward the unmodified buffer out `encryptOut` with `SdlsStatus.KEY_ERROR` and emit a WARNING_HI event. | Unit Test |
| ENCREF-ROT-ENC-004 | Upon receiving ownership of a buffer back on `encryptReturnIn`, the RotByteEncryptor shall pass it upstream via `bufferReturnOut`. | Unit Test |
| ENCREF-ROT-ENC-005 | The RotByteEncryptor shall be prominently marked as a NOT SECURE sample in its component model and documentation. | Inspection |

## See Also

- [`EncryptionReference/Components/RotByteDecryptor`](../../RotByteDecryptor/docs/sdd.md) — the matching ROT-byte decryptor
- `Svc/Ccsds/Interfaces/CcsdsSdlsEncrypt.fpp`, `Svc/Ccsds/Interfaces/SdlsKey.fpp`
- `Svc/Ccsds/SdlsFileKeyManager` — file-backed key manager supplying the ROT key
