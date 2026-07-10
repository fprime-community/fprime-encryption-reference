// ======================================================================
// \title  RotByteDecryptorTester.hpp
// \author lestarch-autobot
// \brief  hpp file for RotByteDecryptor component test harness implementation class
// ======================================================================

#ifndef EncryptionReference_RotByteDecryptorTester_HPP
#define EncryptionReference_RotByteDecryptorTester_HPP

#include "EncryptionReference/Components/RotByteDecryptor/RotByteDecryptor.hpp"
#include "EncryptionReference/Components/RotByteDecryptor/RotByteDecryptorGTestBase.hpp"

namespace EncryptionReference {

class RotByteDecryptorTester : public RotByteDecryptorGTestBase {
  public:
    // ----------------------------------------------------------------------
    // Constants
    // ----------------------------------------------------------------------

    //! Maximum size of histories storing events, telemetry, and port outputs
    static const FwSizeType MAX_HISTORY_SIZE = 10;

    //! Instance ID supplied to the component instance under test
    static const FwEnumStoreType TEST_INSTANCE_ID = 0;

    //! Size of each test buffer
    static const FwSizeType TEST_BUFFER_SIZE = 64;

  public:
    // ----------------------------------------------------------------------
    // Construction and destruction
    // ----------------------------------------------------------------------

    //! Construct object RotByteDecryptorTester
    RotByteDecryptorTester();

    //! Destroy object RotByteDecryptorTester
    ~RotByteDecryptorTester();

  public:
    // ----------------------------------------------------------------------
    // Tests
    // ----------------------------------------------------------------------

    //! Test nominal encryption: each byte rotated down by the key byte, SUCCESS status
    void testNominalDecrypt();

    //! Test a key retrieval failure yields KEY_ERROR and an event
    void testKeyRetrievalFailure();

    //! Test a key of length != 1 yields KEY_ERROR and an event
    void testKeyLengthMismatch();

    //! Test decryptReturnIn ownership returns pass through to bufferReturnOut
    void testReturnPassThrough();

  private:
    // ----------------------------------------------------------------------
    // Handler overrides for typed from ports
    // ----------------------------------------------------------------------

    //! Handler override for keyGet: fills the key per test-controlled state
    Svc::Ccsds::SdlsStatus from_keyGet_handler(FwIndexType portNum, Svc::Ccsds::SdlsKeyBuffer& key) override;

  private:
    // ----------------------------------------------------------------------
    // Helper functions
    // ----------------------------------------------------------------------

    //! Connect ports
    void connectPorts();

    //! Initialize components
    void initComponents();

  private:
    // ----------------------------------------------------------------------
    // Member variables
    // ----------------------------------------------------------------------

    //! The component under test
    RotByteDecryptor component;

    //! Status the mock key manager returns
    Svc::Ccsds::SdlsStatus m_keyStatus;

    //! Key byte the mock key manager supplies
    U8 m_keyByte;

    //! Key length the mock key manager supplies
    FwSizeType m_keyLength;

    //! Number of keyGet invocations observed
    FwSizeType m_keyGetCount;
};

}  // namespace EncryptionReference

#endif
