# ======================================================================
# SdlsSaRouterCfg.fpp
# Project override of the SdlsSaRouter configuration for the encryption
# reference: the second router port hosts the sample ROT-byte decryptor.
# ======================================================================

module SdlsCfg {

    @ Number of downstream decryptor ports on the SdlsSaRouter
    constant SaRouterPortCount = 2

    @ Number of entries in the SA-to-port routing map
    constant SaRouterMapEntryCount = 2

    @ Maximum number of decrypted data buffers outstanding (sent downstream, not yet returned)
    constant SaRouterMaxOutstandingBuffers = 4

    @ Enumeration of the downstream decryptor ports on the SdlsSaRouter
    enum SaRouterPorts : FwIndexType {
        PLAINTEXT_DECRYPTION = 0
        ROT = 1
    }

    @ Compile-time map from security association index to downstream port index.
    @
    @ This reference configuration maps SA 0 to the plain-text decryption port and
    @ SA 1 to the sample (NOT SECURE) ROT-byte decryptor port.
    array SaMap = [SaRouterMapEntryCount] Svc.Ccsds.SaMapEntry default [
        { securityAssociationIndex = 0, portIndex = SaRouterPorts.PLAINTEXT_DECRYPTION },
        { securityAssociationIndex = 1, portIndex = SaRouterPorts.ROT }
    ]

}
