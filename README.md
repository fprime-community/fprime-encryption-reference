# F´ Encryption Reference

A reference F´ project demonstrating the SDLS encryption interfaces: the `ReferenceDeployment` deployment uses the `ComCcsdsSdls.Subtopology` communications stack, which inserts an SDLS decryption layer (SDLS deframer, SA router, and a configurable decryptor defaulting to `Svc.Ccsds.ClearTextDecryptor`) between the CCSDS TM/TC transfer frame layer and the Space Packet layer.

F´ (F Prime) is a component-driven framework that enables rapid development and deployment of spaceflight and other embedded software applications.
**Please Visit the F´ Website:** https://fprime.jpl.nasa.gov.

## Building

```
git clone --recursive https://github.com/JPL-Devin/fprime-encryption-reference.git
cd fprime-encryption-reference
python3 -m venv fprime-venv
. fprime-venv/bin/activate
pip install -r requirements.txt
fprime-util generate
fprime-util build
```

The deployment binary is installed to `build-artifacts/Linux/EncryptionReference_ReferenceDeployment/bin/EncryptionReference_ReferenceDeployment`.

> Note: there is no GDS clear-text SDLS plugin yet, so uplink/downlink cannot be exercised end-to-end with the GDS at this time.

## Structure

| Directory | Description |
|---|---|
| `EncryptionReference/ReferenceDeployment/` | Deployment using the `ComCcsdsSdls` subtopology for communications |
| `lib/fprime` | F´ framework submodule (LeStarch/fprime `encryption-interfaces` branch) |
