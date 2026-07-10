// ======================================================================
// \title  RotByteDecryptor.hpp
// \author lestarch-autobot
// \brief  hpp file for RotByteDecryptor component implementation class
//
// WARNING: SAMPLE ONLY — NOT SECURE. See RotByteDecryptor.fpp and docs/sdd.md.
// ======================================================================

#ifndef EncryptionReference_RotByteDecryptor_HPP
#define EncryptionReference_RotByteDecryptor_HPP

#include "EncryptionReference/Components/RotByteDecryptor/RotByteDecryptorComponentAc.hpp"

namespace EncryptionReference {

class RotByteDecryptor final : public RotByteDecryptorComponentBase {
  public:
    //! Length in bytes of the ROT-byte key
    static constexpr FwSizeType ROT_KEY_LENGTH = 1;

    // ----------------------------------------------------------------------
    // Component construction and destruction
    // ----------------------------------------------------------------------

    //! Construct RotByteDecryptor object
    RotByteDecryptor(const char* const compName  //!< The component name
    );

    //! Destroy RotByteDecryptor object
    ~RotByteDecryptor();

  private:
    // ----------------------------------------------------------------------
    // Handler implementations for typed input ports
    // ----------------------------------------------------------------------

    //! Handler implementation for decryptIn
    //!
    //! Port to receive the security association index and iv/data buffer to decrypt
    void decryptIn_handler(FwIndexType portNum,  //!< The port number
                           U16 securityAssociationIndex,
                           Fw::Buffer& data,
                           const ComCfg::FrameContext& context) override;

    //! Handler implementation for decryptReturnIn
    //!
    //! Port for receiving back ownership of buffers sent on decryptOut
    void decryptReturnIn_handler(FwIndexType portNum,  //!< The port number
                                 Fw::Buffer& data,
                                 const ComCfg::FrameContext& context) override;
};

}  // namespace EncryptionReference

#endif
