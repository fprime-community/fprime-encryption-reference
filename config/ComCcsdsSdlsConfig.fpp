# ======================================================================
# ComCcsdsSdlsConfig.fpp
# Project override of the ComCcsdsSdls subtopology configuration for the
# encryption reference: the downlink encryptor is the sample ROT-byte
# encryptor instead of the default Svc.Ccsds.ClearTextEncryptor.
# ======================================================================

module ComCcsdsSdlsConfig {
    # Base ID for the ComCcsdsSdls Subtopology; the SDLS decryption instances are offsets
    # from this base ID. The packet and transfer frame layers are reused from the ComCcsds
    # subtopology and are configured through ComCcsdsConfig.
    constant BASE_ID = 0x06000000
}

module ComCcsdsSdls {
    @ Default decryptor handling the base security association (SdlsSaRouter port 0).
    @ Defined in the configuration module so projects may override the configuration
    @ to select a different decryptor implementation.
    @
    @ WARNING: the default Svc.Ccsds.ClearTextDecryptor provides NO security: no
    @ confidentiality, no integrity, and no authentication.
    instance decryptor: Svc.Ccsds.ClearTextDecryptor base id ComCcsdsSdlsConfig.BASE_ID + 0x02000

    @ Encryptor used by the SDLS framer on the downlink path: the sample
    @ (NOT SECURE) ROT-byte encryptor. Downlink frames are labeled with the
    @ sdlsFramer SA_INDEX parameter, which must be set to the ROT SA (1) so the
    @ ground side routes them to the matching ROT decryption.
    instance encryptor: EncryptionReference.RotByteEncryptor base id ComCcsdsSdlsConfig.BASE_ID + 0x04000
}
