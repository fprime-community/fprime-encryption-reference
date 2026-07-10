// ======================================================================
// \title  RotByteEncryptor.cpp
// \author lestarch-autobot
// \brief  cpp file for RotByteEncryptor component implementation class
//
// WARNING: SAMPLE ONLY — NOT SECURE. See RotByteEncryptor.fpp and docs/sdd.md.
// ======================================================================

#include "EncryptionReference/Components/RotByteEncryptor/RotByteEncryptor.hpp"
#include "Svc/Ccsds/Types/SdlsKeyBuffer.hpp"

namespace EncryptionReference {

// ----------------------------------------------------------------------
// Component construction and destruction
// ----------------------------------------------------------------------

RotByteEncryptor ::RotByteEncryptor(const char* const compName) : RotByteEncryptorComponentBase(compName) {}

RotByteEncryptor ::~RotByteEncryptor() {}

// ----------------------------------------------------------------------
// Handler implementations for typed input ports
// ----------------------------------------------------------------------

void RotByteEncryptor ::encryptIn_handler(FwIndexType portNum,
                                          U16 securityAssociationIndex,
                                          Fw::Buffer& data,
                                          const ComCfg::FrameContext& context) {
    Svc::Ccsds::SdlsKeyBuffer key;
    const Svc::Ccsds::SdlsStatus keyStatus = this->keyGet_out(0, key);
    if (keyStatus != Svc::Ccsds::SdlsStatus::SUCCESS) {
        this->log_WARNING_HI_KeyRetrievalFailed(keyStatus);
        this->encryptOut_out(0, Svc::Ccsds::SdlsStatus::KEY_ERROR, data, context);
        return;
    }
    if (key.getSize() != ROT_KEY_LENGTH) {
        this->log_WARNING_HI_KeyLengthMismatch(key.getSize());
        this->encryptOut_out(0, Svc::Ccsds::SdlsStatus::KEY_ERROR, data, context);
        return;
    }
    const U8 keyByte = key.getBuffAddr()[0];
    U8* const bytes = data.getData();
    for (Fw::Buffer::SizeType i = 0; i < data.getSize(); i++) {
        bytes[i] = static_cast<U8>(bytes[i] + keyByte);
    }
    this->encryptOut_out(0, Svc::Ccsds::SdlsStatus::SUCCESS, data, context);
}

void RotByteEncryptor ::encryptReturnIn_handler(FwIndexType portNum,
                                                Fw::Buffer& data,
                                                const ComCfg::FrameContext& context) {
    this->bufferReturnOut_out(0, data, context);
}

}  // namespace EncryptionReference
