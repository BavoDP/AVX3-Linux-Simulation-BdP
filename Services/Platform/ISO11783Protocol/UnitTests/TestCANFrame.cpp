/// Tests the protocol encoders and decoders implementation.
///
/// @file   TestProtocol.cpp
/// @date   19/10/2015
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "BaseProtocol/CANFrame.h"
#include "ISO11783Protocol/CANFrame.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "ISO11783Protocol/PGN.h"

using namespace HamJet::Protocols::ISO11783Protocol;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

class TestCANFrame : public testing::Test
{
};

HJ_CONTAINS_DEATH( TestCANFrame );

TEST_F( TestCANFrame, TestIdentifier )
{

    CANFrame frame;

    frame.SetIdentifier( 335544320 );

    ASSERT_EQ( frame.Identifier(), 335544320 );
}

TEST_F( TestCANFrame, TestDLC )
{
    CANFrame frame;

    frame.SetDLC( 4 );

    ASSERT_EQ( frame.DLC(), 4 );
}

TEST_F( TestCANFrame, TestDLCTooBig )
{
    CANFrame frame;

    frame.SetDLC( 234 );

    ASSERT_EQ( frame.DLC(), 0 );
}

TEST_F( TestCANFrame, TestData )
{
    const uint8_t DataLength = 5;

    uint8_t data[HamJet::Protocols::BaseProtocol::CANFrame::DataCapacity];

    for( uint32_t i = 0; i < DataLength; i++ )
    {
        data[i] = i;
    }

    CANFrame frame;

    frame.SetData( data, DataLength );

    bool dataIsCorrect = true;

    uint8_t* pdata = frame.Data();

    for( uint32_t j = 0; j < DataLength; j++ )
    {
        dataIsCorrect &=( *( pdata + j ) == j );

        EXPECT_TRUE( dataIsCorrect );
    }

    ASSERT_TRUE( dataIsCorrect );
}

HJ_DEATH_TEST_F( TestCANFrame, TestDataTooBig )
{
    const uint8_t DataLength = 10;

    uint8_t data[DataLength];

    for( uint32_t i = 0; i < DataLength; i++ )
    {
        data[i] = i;
    }

    CANFrame frame;

    ASSERT_HJ_DEBUG_ASSERTS(
    {
        frame.SetData( data, DataLength );

        bool dataIsCorrect = true;

        uint8_t* pdata = frame.Data();

        for( uint32_t j = 0; j < HamJet::Protocols::BaseProtocol::CANFrame::DataCapacity; j++ )
        {
            dataIsCorrect &=( *( pdata + j ) == j );

            EXPECT_TRUE( dataIsCorrect );
        }

        ASSERT_TRUE( dataIsCorrect );
    } );

}

TEST_F( TestCANFrame, TestDataCapacity )
{

    HamJet::Protocols::ISO11783Protocol::CANFrame frame;

    ASSERT_EQ( frame.DataCapacity, HamJet::Protocols::BaseProtocol::CANFrame::DataCapacity );
}

TEST_F( TestCANFrame, TestTimeStamp )
{
    CANFrame frame;

    frame.SetTimeStamp( 12345678 );

    ASSERT_EQ( frame.TimeStamp(), 12345678 );
}

TEST_F( TestCANFrame, TestPrioritySet )
{
    CANFrame frame;

    frame.SetPriority( Priority::Priority4 );

    ASSERT_EQ( frame.Identifier(), 268435456 );
}

TEST_F( TestCANFrame, TestPriorityGet )
{
    CANFrame frame;

    frame.SetIdentifier( 335544320 );

    ASSERT_EQ( frame.Priority(), Priority::Priority5 );
}

TEST_F( TestCANFrame, TestPGNSet )
{
    CANFrame frame;

    frame.SetPGN( PGNumber::PGNAddressClaimed );

    ASSERT_EQ( frame.Identifier(), 15597568 );
}

TEST_F( TestCANFrame, TestPGNGet )
{
    CANFrame frame;

    frame.SetIdentifier( 15597568 );

    ASSERT_EQ( frame.PGN(), PGNumber::PGNAddressClaimed );
}

TEST_F( TestCANFrame, TestPDU1DestinationAddressSet )
{
    CANFrame frame;

    frame.SetPGN( 62208 );
    frame.SetDestination( Address::AddressGlobal );

    ASSERT_EQ( frame.Destination(), Address::AddressGlobal );
}

TEST_F( TestCANFrame, TestPDU1DestinationAddressGet )
{
    CANFrame frame;

    frame.SetIdentifier( 15925248 );

    ASSERT_EQ( frame.Destination(), Address::AddressGlobal );
}

TEST_F( TestCANFrame, TestPDU2DestinationAddressSet )
{
    CANFrame frame;

    frame.SetPGN( 59904 );
    frame.SetDestination( static_cast<Address>( 78 ) );

    ASSERT_EQ( frame.Destination(), static_cast<Address>( 78 ) );
}

TEST_F( TestCANFrame, TestPDU2DestinationAddressGet )
{
    CANFrame frame;

    frame.SetIdentifier( 15355392 );

    ASSERT_EQ( frame.Destination(), static_cast<Address>( 78 ) );
}

TEST_F( TestCANFrame, TestSourceAddressSet )
{
    CANFrame frame;

    frame.SetSource( static_cast<Address>( 123 ) );

    ASSERT_EQ( frame.Identifier(), 123 );
}

TEST_F( TestCANFrame, TestSourceAddressGet )
{
    CANFrame frame;

    frame.SetIdentifier( 210 );

    ASSERT_EQ( frame.Source(), static_cast<Address>( 210 ) );
}

TEST_F( TestCANFrame, TestMakePDU1Identifier )
{
    CANFrame frame( Priority::Priority5,
                    static_cast<uint32_t>( PGNumber::PGNAddressClaimed ),
                    static_cast<Address>( 193 ),
                    static_cast<Address>( 47 ) );

    ASSERT_EQ( frame.Identifier(), 351191343 );
}

TEST_F( TestCANFrame, TestMakePDU2Identifier )
{
    CANFrame frame( Priority::Priority5,
                    62208,
                    Address::AddressGlobal,
                    static_cast<Address>( 47 ) );

    ASSERT_EQ( frame.Identifier(), 351469615 );
}