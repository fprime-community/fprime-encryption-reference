// ======================================================================
// \title  RotByteDecryptorTester.cpp
// \author lestarch-autobot
// \brief  cpp file for RotByteDecryptor component test harness implementation class
// ======================================================================

#include "EncryptionReference/Components/RotByteDecryptor/test/ut/RotByteDecryptorTester.hpp"
#include "STest/Pick/Pick.hpp"

namespace EncryptionReference {

// ----------------------------------------------------------------------
// Construction and destruction
// ----------------------------------------------------------------------

RotByteDecryptorTester ::RotByteDecryptorTester()
    : RotByteDecryptorGTestBase("RotByteDecryptorTester", RotByteDecryptorTester::MAX_HISTORY_SIZE),
      component("RotByteDecryptor"),
      m_keyStatus(Svc::Ccsds::SdlsStatus::SUCCESS),
      m_keyByte(0),
      m_keyLength(RotByteDecryptor::ROT_KEY_LENGTH),
      m_keyGetCount(0) {
    this->initComponents();
    this->connectPorts();
}

RotByteDecryptorTester ::~RotByteDecryptorTester() {
    this->component.deinit();
}

// ----------------------------------------------------------------------
// Tests
// ----------------------------------------------------------------------

void RotByteDecryptorTester ::testNominalDecrypt() {
    this->clearHistory();
    this->m_keyStatus = Svc::Ccsds::SdlsStatus::SUCCESS;
    this->m_keyByte = static_cast<U8>(STest::Pick::lowerUpper(0, 0xFF));
    this->m_keyLength = RotByteDecryptor::ROT_KEY_LENGTH;

    const U16 sa = static_cast<U16>(STest::Pick::lowerUpper(0, 0xFFFF));
    U8 storage[TEST_BUFFER_SIZE];
    U8 original[TEST_BUFFER_SIZE];
    for (FwSizeType i = 0; i < TEST_BUFFER_SIZE; i++) {
        storage[i] = static_cast<U8>(STest::Pick::lowerUpper(0, 0xFF));
        original[i] = storage[i];
    }
    Fw::Buffer buffer(storage, sizeof storage);
    ComCfg::FrameContext context;
    context.set_vcId(static_cast<U8>(STest::Pick::lowerUpper(0, 0xFF)));

    this->invoke_to_decryptIn(0, sa, buffer, context);

    ASSERT_EQ(this->m_keyGetCount, 1);
    ASSERT_from_decryptOut_SIZE(1);
    ASSERT_from_decryptOut(0, Svc::Ccsds::SdlsStatus::SUCCESS, buffer, context);
    ASSERT_from_bufferReturnOut_SIZE(0);
    ASSERT_EVENTS_SIZE(0);
    for (FwSizeType i = 0; i < TEST_BUFFER_SIZE; i++) {
        ASSERT_EQ(storage[i], static_cast<U8>(original[i] - this->m_keyByte));
    }
}

void RotByteDecryptorTester ::testKeyRetrievalFailure() {
    this->clearHistory();
    this->m_keyStatus = Svc::Ccsds::SdlsStatus::KEY_ERROR;

    U8 storage[TEST_BUFFER_SIZE] = {};
    U8 original[TEST_BUFFER_SIZE] = {};
    Fw::Buffer buffer(storage, sizeof storage);
    ComCfg::FrameContext context;

    this->invoke_to_decryptIn(0, 0, buffer, context);

    ASSERT_from_decryptOut_SIZE(1);
    ASSERT_from_decryptOut(0, Svc::Ccsds::SdlsStatus::KEY_ERROR, buffer, context);
    ASSERT_EVENTS_SIZE(1);
    ASSERT_EVENTS_KeyRetrievalFailed_SIZE(1);
    ASSERT_EVENTS_KeyRetrievalFailed(0, Svc::Ccsds::SdlsStatus::KEY_ERROR);
    // Data must remain unmodified
    ASSERT_EQ(::memcmp(storage, original, TEST_BUFFER_SIZE), 0);
}

void RotByteDecryptorTester ::testKeyLengthMismatch() {
    this->clearHistory();
    this->m_keyStatus = Svc::Ccsds::SdlsStatus::SUCCESS;
    this->m_keyLength = RotByteDecryptor::ROT_KEY_LENGTH + STest::Pick::lowerUpper(1, 4);

    U8 storage[TEST_BUFFER_SIZE] = {};
    U8 original[TEST_BUFFER_SIZE] = {};
    Fw::Buffer buffer(storage, sizeof storage);
    ComCfg::FrameContext context;

    this->invoke_to_decryptIn(0, 0, buffer, context);

    ASSERT_from_decryptOut_SIZE(1);
    ASSERT_from_decryptOut(0, Svc::Ccsds::SdlsStatus::KEY_ERROR, buffer, context);
    ASSERT_EVENTS_SIZE(1);
    ASSERT_EVENTS_KeyLengthMismatch_SIZE(1);
    ASSERT_EVENTS_KeyLengthMismatch(0, this->m_keyLength);
    // Data must remain unmodified
    ASSERT_EQ(::memcmp(storage, original, TEST_BUFFER_SIZE), 0);
}

void RotByteDecryptorTester ::testReturnPassThrough() {
    this->clearHistory();

    U8 storage[TEST_BUFFER_SIZE];
    Fw::Buffer buffer(storage, sizeof storage);
    ComCfg::FrameContext context;

    this->invoke_to_decryptReturnIn(0, buffer, context);

    ASSERT_from_bufferReturnOut_SIZE(1);
    ASSERT_from_bufferReturnOut(0, buffer, context);
    ASSERT_from_decryptOut_SIZE(0);
}

// ----------------------------------------------------------------------
// Handler overrides for typed from ports
// ----------------------------------------------------------------------

Svc::Ccsds::SdlsStatus RotByteDecryptorTester ::from_keyGet_handler(FwIndexType portNum,
                                                                    Svc::Ccsds::SdlsKeyBuffer& key) {
    this->m_keyGetCount++;
    if (this->m_keyStatus != Svc::Ccsds::SdlsStatus::SUCCESS) {
        return this->m_keyStatus;
    }
    U8* const addr = key.getBuffAddr();
    for (FwSizeType i = 0; i < this->m_keyLength; i++) {
        addr[i] = this->m_keyByte;
    }
    const Fw::SerializeStatus status = key.setBuffLen(this->m_keyLength);
    EXPECT_EQ(status, Fw::FW_SERIALIZE_OK);
    return this->m_keyStatus;
}

}  // namespace EncryptionReference
