// ======================================================================
// \title  RotByteEncryptorTestMain.cpp
// \author lestarch-autobot
// \brief  cpp file for RotByteEncryptor component test main function
// ======================================================================

#include "EncryptionReference/Components/RotByteEncryptor/test/ut/RotByteEncryptorTester.hpp"

//! Validates ENCREF-ROT-ENC-001, ENCREF-ROT-ENC-002: key retrieval and in-place ROT-byte encryption
TEST(Nominal, NominalEncrypt) {
    EncryptionReference::RotByteEncryptorTester tester;
    tester.testNominalEncrypt();
}

//! Validates ENCREF-ROT-ENC-003: KEY_ERROR status and event on key retrieval failure
TEST(OffNominal, KeyRetrievalFailure) {
    EncryptionReference::RotByteEncryptorTester tester;
    tester.testKeyRetrievalFailure();
}

//! Validates ENCREF-ROT-ENC-003: KEY_ERROR status and event on a key of unexpected length
TEST(OffNominal, KeyLengthMismatch) {
    EncryptionReference::RotByteEncryptorTester tester;
    tester.testKeyLengthMismatch();
}

//! Validates ENCREF-ROT-ENC-004: buffer ownership returns pass upstream
TEST(Nominal, ReturnPassThrough) {
    EncryptionReference::RotByteEncryptorTester tester;
    tester.testReturnPassThrough();
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
