// ======================================================================
// \title  RotByteDecryptorTestMain.cpp
// \author lestarch-autobot
// \brief  cpp file for RotByteDecryptor component test main function
// ======================================================================

#include "EncryptionReference/Components/RotByteDecryptor/test/ut/RotByteDecryptorTester.hpp"

//! Validates ENCREF-ROT-DEC-001, ENCREF-ROT-DEC-002: key retrieval and in-place ROT-byte decryption
TEST(Nominal, NominalDecrypt) {
    EncryptionReference::RotByteDecryptorTester tester;
    tester.testNominalDecrypt();
}

//! Validates ENCREF-ROT-DEC-003: KEY_ERROR status and event on key retrieval failure
TEST(OffNominal, KeyRetrievalFailure) {
    EncryptionReference::RotByteDecryptorTester tester;
    tester.testKeyRetrievalFailure();
}

//! Validates ENCREF-ROT-DEC-003: KEY_ERROR status and event on a key of unexpected length
TEST(OffNominal, KeyLengthMismatch) {
    EncryptionReference::RotByteDecryptorTester tester;
    tester.testKeyLengthMismatch();
}

//! Validates ENCREF-ROT-DEC-004: buffer ownership returns pass upstream
TEST(Nominal, ReturnPassThrough) {
    EncryptionReference::RotByteDecryptorTester tester;
    tester.testReturnPassThrough();
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
