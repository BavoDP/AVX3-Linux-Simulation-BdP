/// Tests the protocol encoders and decoders implementation.
///
/// @file   TestProtocol.cpp
/// @date   19/10/2015
///

// Includes
#include "gtest/gtest.h"
#include "ISO11783Protocol/Protocol.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "ISO11783Protocol/PGN.h"
#include "ISO11783Types/Types.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

class TestProtocol : public testing::Test
{
};

TEST_F( TestProtocol, TestEncodedSize )
{
    using namespace HamJet::Protocols::ISO11783Protocol;

    AddressClaimed addressClaimedPG;
    Request requestPG;
    AcknowledgementMessage ackPG;

    ASSERT_EQ( addressClaimedPG.EncodedSize(), 8 );
    ASSERT_EQ( requestPG.EncodedSize(), 3 );
    ASSERT_EQ( ackPG.EncodedSize(), 8 );
}

TEST_F( TestProtocol, TestAddressClaimedPackIntoBytes )
{
    using namespace HamJet::Protocols::ISO11783Protocol;
    using namespace HamJet::Types::ISO11783Types;
    // Initialise values
    AddressClaimed addressClaimedPG = AddressClaimed( ManufacturerCode::HamiltonJet,
        1, /* Identity Number */
        2, /* ECU Instance */
        3, /* Function Instance */
        Function::InternetworkBridge,
        0, /* Reserved */
        DeviceClass::Propulsion,
        4, /* Device Class Instance */
        IndustryGroup::Marine,
        0 /* Arbitrary Address Capable */
        );

    // Use PackIntoBytes() function to read values into a buffer
    uint8_t buf[8] = { 0 };
    uint32_t ret = addressClaimedPG.PackIntoBytes( buf, 8 );

    // 11 bits starting at buf[0] bit 0
    uint16_t manufacturerCode = buf[0] + ( ( buf[1] & 0x7 ) << 8 );
    // 21 bits starting at buf[1] bit 3
    uint32_t identityNumber = ( buf[1] >> 3 ) + ( buf[2] << 5 ) + ( buf[3] << 13 );
    // 3 bits starting at buf[4] bit 0
    uint8_t ecuInstance = ( buf[4] & 0x7 );
    // 5 bits starting at buf[4] bit 3
    uint8_t functionInstance = ( buf[4] >> 3 );
    // 8 bits starting at buf[5] bit 0
    uint8_t function = buf[5];
    // 1 bit starting at buf[6] bit 0
    bool reserved = buf[6] & 0x1;
    // 7 bits starting at buf[6] bit 1
    uint8_t deviceClass = buf[6] >> 1;
    // 4 bits starting at buf[7] bit 0
    uint8_t deviceClassInstance = buf[7] & 0xF;
    // 3 bits starting at buf[7] bit 4
    uint8_t industryGroup = ( buf[7] >> 4 ) & 0x7;
    // 1 bit starting at buf[7] bit 7
    bool arbitraryAddressCapable = buf[7] >> 7;

    // Test that we have the correct values
    ASSERT_EQ( ret, 8 );
    ASSERT_EQ( manufacturerCode, (uint16_t)addressClaimedPG.ManufacturerCode );
    ASSERT_EQ( identityNumber, (uint32_t)addressClaimedPG.IdentityNumber );
    ASSERT_EQ( ecuInstance, (uint8_t)addressClaimedPG.ECUInstance );
    ASSERT_EQ( functionInstance, (uint8_t)addressClaimedPG.FunctionInstance );
    ASSERT_EQ( function, (uint8_t)addressClaimedPG.Function );
    ASSERT_EQ( reserved, (bool)addressClaimedPG.Reserved );
    ASSERT_EQ( deviceClass, (uint8_t)addressClaimedPG.DeviceClass );
    ASSERT_EQ( deviceClassInstance, (uint8_t)addressClaimedPG.DeviceClassInstance );
    ASSERT_EQ( industryGroup, (uint8_t)addressClaimedPG.IndustryGroup );
    ASSERT_EQ( arbitraryAddressCapable, (bool)addressClaimedPG.ArbitraryAddressCapable );
}

TEST_F( TestProtocol, TestRequestPackIntoBytes )
{
    using namespace HamJet::Protocols::ISO11783Protocol;
    Request request = Request(0x424242);
    const uint8_t size = 3;
    uint8_t packedBytes[size];
    uint32_t packed = request.PackIntoBytes( packedBytes, size );
    ASSERT_EQ( packed, size );
    uint8_t expectedBytes[size] = {
        0x42, 0x42, 0x42
    };
    for ( uint8_t i = 0; i < size; i++ )
    {
        ASSERT_EQ( packedBytes[i], expectedBytes[i] );
    }
}

TEST_F( TestProtocol, TestAcknowledgementPackIntoBytes )
{
    using namespace HamJet::Protocols::ISO11783Protocol;
    using namespace HamJet::Types::ISO11783Types;
    AcknowledgementMessage ack = AcknowledgementMessage(AcknowledgementType::ACK, 0x00, 0x34, 0x424242 );
    const uint8_t size = 8;
    uint8_t packedBytes[size];
    uint32_t packed = ack.PackIntoBytes( packedBytes, size );
    ASSERT_EQ( packed, size );
    uint8_t expectedBytes[size] = { 0x00, 
        0x00,
        0xFF, 0xFF,
        0x34,
        0x42, 0x42, 0x42
    };

    for ( uint8_t i = 0; i < size; i++ )
    {
        ASSERT_EQ( packedBytes[i], expectedBytes[i] );
    }
}

TEST_F( TestProtocol, TestEncodeBufferCapacity )
{
    using namespace HamJet::Protocols::ISO11783Protocol;
    using namespace HamJet::Types::ISO11783Types;
    // Initialise values
    AddressClaimed addressClaimedPG = AddressClaimed( ManufacturerCode::HamiltonJet,
        1, /* Identity Number */
        2, /* ECU Instance */
        3, /* Function Instance */
        Function::InternetworkBridge,
        0, /* Reserved */
        DeviceClass::Propulsion,
        4, /* Device Class Instance */
        IndustryGroup::Marine,
        0 /* Arbitrary Address Capable */
        );

    ASSERT_EQ( addressClaimedPG.EncodedSize(), 8 );

    uint8_t buf[9] = { 0 };
    uint32_t ret = addressClaimedPG.PackIntoBytes( buf, 9 );
    ASSERT_EQ( ret, 8 );

    uint8_t buf2[7] = { 0 };
    ret = addressClaimedPG.PackIntoBytes( buf2, 7 );
    ASSERT_EQ( ret, 0 );
}

TEST_F( TestProtocol, TestPriority )
{
    using namespace HamJet::Protocols::ISO11783Protocol;

    AddressClaimed addressClaimedPG;
    Request requestPG;
    AcknowledgementMessage ackPG;

    ASSERT_EQ( addressClaimedPG.Priority(), 6 );
    ASSERT_EQ( requestPG.Priority(), 6 );
    ASSERT_EQ( ackPG.Priority(), 6 );
}

TEST_F( TestProtocol, TestIsFastPacket )
{
    using namespace HamJet::Protocols::ISO11783Protocol;

    AddressClaimed addressClaimedPG;
    Request requestPG;
    AcknowledgementMessage ackPG;

    ASSERT_EQ( addressClaimedPG.IsFastPacket(), false );
    ASSERT_EQ( requestPG.IsFastPacket(), false );
    ASSERT_EQ( ackPG.IsFastPacket(), false );
}

TEST_F( TestProtocol, TestAddressClaimedUnpackFromBytes )
{
    using namespace HamJet::Protocols::ISO11783Protocol;

    AddressClaimed addressClaimedPG = AddressClaimed();

    uint8_t buf[8] = { 0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0 };

    addressClaimedPG.UnpackFromBytes( buf, 8 );
    // 11 bits (0:10)
    ASSERT_EQ( (uint32_t)addressClaimedPG.ManufacturerCode, ( buf[0] + ( ( buf[1] & 0x7 ) << 8 ) ) );
    // 21 bits (11:31)
    ASSERT_EQ( (uint32_t)addressClaimedPG.IdentityNumber, ( ( buf[1] >> 3 ) + ( buf[2] << 5 ) + ( buf[3] << 13 ) ) );
    // 3 bits (32:34)
    ASSERT_EQ( (uint32_t)addressClaimedPG.ECUInstance, ( buf[4] & 0x7 ) );
    // 5 bits (35:39)
    ASSERT_EQ( (uint32_t)addressClaimedPG.FunctionInstance, ( buf[4] >> 3 ) );
    // 8 bits (40:47)
    ASSERT_EQ( (uint32_t)addressClaimedPG.Function, buf[5] );
    // 1 bit (48)
    ASSERT_EQ( (uint32_t)addressClaimedPG.Reserved, ( buf[6] & 0x1 ) );
    // 7 bits (49:55)
    ASSERT_EQ( (uint32_t)addressClaimedPG.DeviceClass, ( buf[6] >> 1 ) );
    // 4 bits (56:59)
    ASSERT_EQ( (uint32_t)addressClaimedPG.DeviceClassInstance, ( buf[7] & 0xF ) );
    // 3 bits (60:62)
    ASSERT_EQ( (uint32_t)addressClaimedPG.IndustryGroup, ( ( buf[7] >> 4 ) & 0x7 ) );
    // 1 bit (63)
    ASSERT_EQ( (uint32_t)addressClaimedPG.ArbitraryAddressCapable, ( buf[7] >> 7 ) );
}

TEST_F( TestProtocol, TestRequestUnpackFromBytes )
{
    using namespace HamJet::Protocols::ISO11783Protocol;
    uint8_t testBytes[3] =
    {
        0x10, 0x15, 0x20
    };

    Request testPGN = Request();
    ASSERT_TRUE( testPGN.UnpackFromBytes( testBytes, 3) );
    ASSERT_EQ( testPGN.RequestedPGN, 0x201510 );
}

TEST_F( TestProtocol, TestAcknowledgementUnpackFromBytes )
{
    using namespace HamJet::Protocols::ISO11783Protocol;
    using namespace HamJet::Types::ISO11783Types;
    uint8_t testBytes[8] =
    {   
        0x00,
        0x00,
        0xFF, 0xFF,
        0x34,
        0x11, 0x12, 0x13
    };

    AcknowledgementMessage testPGN = AcknowledgementMessage();
    ASSERT_TRUE( testPGN.UnpackFromBytes( testBytes, 8 ) );

    ASSERT_EQ( testPGN.ControlByte, AcknowledgementType::ACK );
    ASSERT_EQ( testPGN.GroupFunctionValue, 0x00 );
    ASSERT_EQ( testPGN.AddressAcknowledged, 0x34 );
    ASSERT_EQ( testPGN.RequestedPGN, 0x131211 );
}

TEST_F( TestProtocol, TestIsFastPacketPGN )
{
    using namespace HamJet::Protocols::ISO11783Protocol;
    ASSERT_EQ( IsFastPacketPGN( PGNumber::PGNAddressClaimed ), false );
    ASSERT_EQ( IsFastPacketPGN( PGNumber::PGNRequest ), false );
    ASSERT_EQ( IsFastPacketPGN( PGNumber::PGNAcknowledgementMessage ), false );
}