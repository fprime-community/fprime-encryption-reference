module EncryptionReference {
    @ WARNING: SAMPLE ONLY — NOT SECURE. This component demonstrates the SDLS
    @ decryption and key-management interfaces using a trivial ROT-byte cipher:
    @ a 1-byte key is retrieved via the keyGet port and subtracted from each byte
    @ of the data in place. It provides NO confidentiality, integrity, or
    @ authenticity. Do not use outside of examples and testing.
    passive component RotByteDecryptor {

        @ Event raised when key retrieval returns a non-SUCCESS status
        event KeyRetrievalFailed(status: Svc.Ccsds.SdlsStatus) \
            severity warning high \
            format "Key retrieval failed with status {}"

        @ Event raised when the retrieved key is not exactly 1 byte long
        event KeyLengthMismatch(length: FwSizeType) \
            severity warning high \
            format "Expected a 1-byte key, received {} bytes"

        ##############################################################################
        #### Interfaces used by the component                                     ####
        ##############################################################################

        # This component performs SDLS decryption (in place; no allocation)
        import Svc.Ccsds.CcsdsSdlsDecrypt

        # This component requests keys from an SDLS key manager
        import Svc.Ccsds.SdlsKeyInterfaceClient

        ###############################################################################
        # Standard AC Ports: Required for Channels, Events, Commands, and Parameters  #
        ###############################################################################

        import Fw.Event

        @ Port for requesting the current time
        time get port timeCaller

    }
}
