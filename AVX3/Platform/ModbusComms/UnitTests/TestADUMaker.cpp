///
/// Test the ADUMaker class.
///

// Includes
#include <gtest/gtest.h>

#include "ModbusComms/ADU.h"
#include "ModbusComms/ADUMaker.h"
#include "ModbusComms/Protocol.h"

using namespace HamJet::Comms::Modbus;

// Defines

// Types
#ifdef TESTDEBUG
#include <stdio.h>
#endif

class TestADUMaker : public testing::Test
{
public:
    TestADUMaker()
    {}

    static constexpr uint8_t TestADU[] = {
        // Transaction ID: 1
        0x00, 0x01,
        // Protocol ID: 0
        0x00, 0x00,
        // Length: 6
        0x00, 0x06,
        // Unit Identifier: 0
        0x0,
        // Function Code: 3
        (uint8_t) FunctionCode::ReadHoldingRegisters,
        // Starting Address 1234
        0x12, 0x34,
        // Number of Coils 5
        0x00, 0x05 };

    static constexpr uint32_t TestADUSize = sizeof(TestADU);
    static constexpr uint32_t TestADUPDUSize = 4;

    static constexpr uint8_t TestADU2[] = {
        // Transaction ID: 1
        0x00, 0x02,
        // Protocol ID: 0
        0x00, 0x00,
        // Length: 7
        0x00, 0x07,
        // Unit Identifier: 0
        0x0,
        // Function Code: 3
        (uint8_t) FunctionCode::ReadInputRegisters,
        // ByteCount: 8
        0x04,
        // Reg1
        0xAB, 0xCD,
        // Register 2
        0x12, 0x34 
    };

    static constexpr uint32_t TestADU2Size = sizeof(TestADU2);
    static constexpr uint32_t TestADU2PDUSize = 5;

protected:


};

TEST_F( TestADUMaker, TestMakeSingle )
{
    uint8_t buffer[ADU::MaxADULength];

    ADUMaker aduMaker( buffer, ADU::MaxADULength );
    ADU adu;
    uint32_t nextADUIndex;
    bool valid = aduMaker.TryMakeADU( (uint8_t*) &TestADUMaker::TestADU, TestADUMaker::TestADUSize, adu, nextADUIndex );
    EXPECT_EQ( valid, true );
    EXPECT_EQ( nextADUIndex, TestADUMaker::TestADUSize );
    EXPECT_EQ( adu.EncodedADULength(), TestADUMaker::TestADUSize );
    EXPECT_EQ( adu.EncodedPDULength(), TestADUMaker::TestADUPDUSize );
    EXPECT_EQ( adu.Function(), FunctionCode::ReadHoldingRegisters );
    EXPECT_EQ( adu.TransactionID(), 1 );
}

TEST_F( TestADUMaker, TestMakeSingle2 )
{
    uint8_t buffer[ADU::MaxADULength];

    ADUMaker aduMaker( buffer, ADU::MaxADULength );
    ADU adu;
    uint32_t nextADUIndex;
    bool valid = aduMaker.TryMakeADU( (uint8_t*) &TestADUMaker::TestADU2, TestADUMaker::TestADU2Size, adu, nextADUIndex );
    EXPECT_EQ( valid, true );
    EXPECT_EQ( nextADUIndex, TestADUMaker::TestADU2Size );
    EXPECT_EQ( adu.EncodedADULength(), TestADUMaker::TestADU2Size );
    EXPECT_EQ( adu.EncodedPDULength(), TestADUMaker::TestADU2PDUSize );
    EXPECT_EQ( adu.Function(), FunctionCode::ReadInputRegisters );
    EXPECT_EQ( adu.TransactionID(), 2 );
}

TEST_F( TestADUMaker, TestMakeSplit )
{
    uint8_t buffer[ADU::MaxADULength];
    uint32_t firstDataLength = TestADUMaker::TestADUSize - 6;
    uint32_t secondDataLength = 6;

    ADUMaker aduMaker( buffer, ADU::MaxADULength );
    ADU adu;
    uint32_t nextADUIndex;
    bool valid = aduMaker.TryMakeADU( (uint8_t*) &TestADUMaker::TestADU, firstDataLength, adu, nextADUIndex );
    EXPECT_EQ( valid, false );
    EXPECT_EQ( nextADUIndex, firstDataLength );
    EXPECT_EQ( adu.EncodedADULength(), 0 );
    EXPECT_EQ( adu.EncodedPDULength(), 0 );
    EXPECT_EQ( adu.Function(), FunctionCode::Invalid );
    EXPECT_EQ( adu.TransactionID(), 0 );

    valid = aduMaker.TryMakeADU( (uint8_t*) &TestADUMaker::TestADU + firstDataLength, secondDataLength, adu, nextADUIndex );
    EXPECT_EQ( valid, true );
    EXPECT_EQ( nextADUIndex, secondDataLength );
    EXPECT_EQ( adu.EncodedADULength(), TestADUMaker::TestADUSize );
    EXPECT_EQ( adu.EncodedPDULength(), TestADUMaker::TestADUPDUSize );
    EXPECT_EQ( adu.Function(), FunctionCode::ReadHoldingRegisters );
    EXPECT_EQ( adu.TransactionID(), 1 );
}

TEST_F( TestADUMaker, TestMakeCombined )
{

    uint8_t buffer[ADU::MaxADULength];

    const uint32_t inputSize = TestADUSize + TestADU2Size;
    uint8_t input[TestADUSize + TestADU2Size];
    memcpy( input, TestADU, TestADUSize );
    memcpy( input + TestADUSize, TestADU2, TestADU2Size );

    ADUMaker aduMaker( buffer, ADU::MaxADULength );
    ADU adu;
    uint32_t nextADUIndex;
    bool valid = aduMaker.TryMakeADU( input, inputSize, adu, nextADUIndex );
    EXPECT_EQ( valid, true );
    EXPECT_EQ( nextADUIndex, TestADUSize );
    EXPECT_EQ( adu.EncodedADULength(), TestADUSize );
    EXPECT_EQ( adu.EncodedPDULength(), TestADUPDUSize );
    EXPECT_EQ( adu.Function(), FunctionCode::ReadHoldingRegisters );
    EXPECT_EQ( adu.TransactionID(), 1 );

    ADU adu2;
    uint32_t remainingLength = inputSize - nextADUIndex;
    valid = aduMaker.TryMakeADU( input + nextADUIndex, remainingLength, adu2, nextADUIndex );
    EXPECT_EQ( valid, true );
    EXPECT_EQ( nextADUIndex, remainingLength  );
    EXPECT_EQ( adu2.EncodedADULength(), TestADUMaker::TestADU2Size );
    EXPECT_EQ( adu2.EncodedPDULength(), TestADUMaker::TestADU2PDUSize );
    EXPECT_EQ( adu2.Function(), FunctionCode::ReadInputRegisters );
    EXPECT_EQ( adu2.TransactionID(), 2 );
}