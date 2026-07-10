// ======================================================================
// \title  RotByteDecryptor.cpp
// \author lestarch-autobot
// \brief  cpp file for RotByteDecryptor component implementation class
//
// WARNING: SAMPLE ONLY — NOT SECURE. See RotByteDecryptor.fpp and docs/sdd.md.
// ======================================================================

#include "EncryptionReference/Components/RotByteDecryptor/RotByteDecryptor.hpp"
#include "Svc/Ccsds/Types/SdlsKeyBuffer.hpp"

namespace EncryptionReference {

// ----------------------------------------------------------------------
// Component construction and destruction
// ----------------------------------------------------------------------

RotByteDecryptor ::RotByteDecryptor(const char* const compName) : RotByteDecryptorComponentBase(compName) {}

RotByteDecryptor ::~RotByteDecryptor() {}

// ----------------------------------------------------------------------
// Handler implementations for typed input ports
// ----------------------------------------------------------------------

void RotByteDecryptor ::decryptIn_handler(FwIndexType portNum,
                                          U16 securityAssociationIndex,
                                          Fw::Buffer& data,
                                          const ComCfg::FrameContext& context) {
    Svc::Ccsds::SdlsKeyBuffer key;
    const Svc::Ccsds::SdlsStatus keyStatus = this->keyGet_out(0, key);
    if (keyStatus != Svc::Ccsds::SdlsStatus::SUCCESS) {
        this->log_WARNING_HI_KeyRetrievalFailed(keyStatus);
        this->decryptOut_out(0, Svc::Ccsds::SdlsStatus::KEY_ERROR, data, context);
        return;
    }
    if (key.getSize() != ROT_KEY_LENGTH) {
        this->log_WARNING_HI_KeyLengthMismatch(key.getSize());
        this->decryptOut_out(0, Svc::Ccsds::SdlsStatus::KEY_ERROR, data, context);
        return;
    }
    const U8 keyByte = key.getBuffAddr()[0];
    U8* const bytes = data.getData();
    for (Fw::Buffer::SizeType i = 0; i < data.getSize(); i++) {
        bytes[i] = static_cast<U8>(bytes[i] - keyByte);
    }
    this->decryptOut_out(0, Svc::Ccsds::SdlsStatus::SUCCESS, data, context);
}

void RotByteDecryptor ::decryptReturnIn_handler(FwIndexType portNum,
                                                Fw::Buffer& data,
                                                const ComCfg::FrameContext& context) {
    this->bufferReturnOut_out(0, data, context);
}

}  // namespace EncryptionReference
