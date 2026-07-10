// ======================================================================
// \title  RotByteEncryptor.hpp
// \author lestarch-autobot
// \brief  hpp file for RotByteEncryptor component implementation class
//
// WARNING: SAMPLE ONLY — NOT SECURE. See RotByteEncryptor.fpp and docs/sdd.md.
// ======================================================================

#ifndef EncryptionReference_RotByteEncryptor_HPP
#define EncryptionReference_RotByteEncryptor_HPP

#include "EncryptionReference/Components/RotByteEncryptor/RotByteEncryptorComponentAc.hpp"

namespace EncryptionReference {

class RotByteEncryptor final : public RotByteEncryptorComponentBase {
  public:
    //! Length in bytes of the ROT-byte key
    static constexpr FwSizeType ROT_KEY_LENGTH = 1;

    // ----------------------------------------------------------------------
    // Component construction and destruction
    // ----------------------------------------------------------------------

    //! Construct RotByteEncryptor object
    RotByteEncryptor(const char* const compName  //!< The component name
    );

    //! Destroy RotByteEncryptor object
    ~RotByteEncryptor();

  private:
    // ----------------------------------------------------------------------
    // Handler implementations for typed input ports
    // ----------------------------------------------------------------------

    //! Handler implementation for encryptIn
    //!
    //! Port to receive the security association index and iv/data buffer to encrypt
    void encryptIn_handler(FwIndexType portNum,  //!< The port number
                           U16 securityAssociationIndex,
                           Fw::Buffer& data,
                           const ComCfg::FrameContext& context) override;

    //! Handler implementation for encryptReturnIn
    //!
    //! Port for receiving back ownership of buffers sent on encryptOut
    void encryptReturnIn_handler(FwIndexType portNum,  //!< The port number
                                 Fw::Buffer& data,
                                 const ComCfg::FrameContext& context) override;
};

}  // namespace EncryptionReference

#endif
