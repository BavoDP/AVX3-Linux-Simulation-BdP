/// Tests the protocol encoders and decoders implementation.
///
/// @file   TestProtocol.cpp
/// @date   19/10/2015
///

// Includes
#include "gtest/gtest.h"
#include "NMEA2000Protocol/Protocol.h"
#include "NMEA2000Protocol/ProtocolDefinitions.h"
#include "NMEA2000Protocol/PGN.h"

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

TEST_F( TestProtocol, TestEmptyEncodedSize )
{
    using namespace HamJet::Protocols::NMEA2000Protocol;
    using namespace HamJet::Types::NMEA2000Types;
    RequestGroupFunction empty1 = RequestGroupFunction();
    AcknowledgeGroupFunction empty2 = AcknowledgeGroupFunction();
    CommandGroupFunction empty3 = CommandGroupFunction();
    SystemTime empty4 = SystemTime();
    ASSERT_EQ( empty1.EncodedSize(), 11 );
    ASSERT_EQ( empty2.EncodedSize(), 6 );
    ASSERT_EQ( empty3.EncodedSize(), 6 );
    ASSERT_EQ( empty4.EncodedSize(), 8 );
}

TEST_F( TestProtocol, TestRequestPackIntoBytes )
{
    using namespace HamJet::Protocols::NMEA2000Protocol;
    using namespace HamJet::Types::NMEA2000Types;
    HamJet::RTE::Collections::Blob parameters;
    uint8_t paramBytes[20] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19 };
    parameters.Set( paramBytes, 20 );
    RequestGroupFunction request = RequestGroupFunction( 0x42424242, 0x12345678, 0x1234, 3, &parameters );
    const uint8_t size = 11 + 20;
    ASSERT_EQ( request.EncodedSize(), size);
    uint8_t packedBytes[size];
    uint32_t packed = request.PackIntoBytes( packedBytes, size );
    ASSERT_EQ( packed, size );
    uint8_t expectedBytes[size] = { 0x00,
        0x42, 0x42, 0x42,
        0x78, 0x56, 0x34, 0x12,
        0x34, 0x12,
        0x03,
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19
    };
    for ( uint8_t i = 0; i < size; i++ )
    {
        ASSERT_EQ( packedBytes[i], expectedBytes[i] );
    }

}

TEST_F( TestProtocol, TestCommandPackIntoBytes )
{
    using namespace HamJet::Protocols::NMEA2000Protocol;
    using namespace HamJet::Types::NMEA2000Types;
    HamJet::RTE::Collections::Blob parameters;
    uint8_t paramBytes[20] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19 };
    parameters.Set( paramBytes, 20 );
    CommandGroupFunction request = CommandGroupFunction(0x42424242, PrioritySet::DoNotChangePriority, 3, &parameters );
    const uint8_t size = 6 + 20;
    ASSERT_EQ( request.EncodedSize(), size );
    uint8_t packedBytes[size];
    uint32_t packed = request.PackIntoBytes( packedBytes, size );
    ASSERT_EQ( packed, size );
    uint8_t expectedBytes[size] = { 0x01,
        0x42, 0x42, 0x42,
        0xF8,
        0x03,
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19
    };
    for ( uint8_t i = 0; i < size; i++ )
    {
        ASSERT_EQ( packedBytes[i], expectedBytes[i] );
    }
}

TEST_F( TestProtocol, TestAckPackIntoBytes )
{
    using namespace HamJet::Protocols::NMEA2000Protocol;
    using namespace HamJet::Types::NMEA2000Types;
    HamJet::RTE::Collections::Blob parameters;
    uint8_t paramBytes[20] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19 };
    parameters.Set( paramBytes, 20 );
    AcknowledgeGroupFunction request = AcknowledgeGroupFunction( 0x42424242, ErrorCodesAcknowledgement::NoErrorAckOK, ErrorCodesTransmitIntervalAcknowledgement::NotSupported, 3, &parameters );
    const uint8_t size = 6 + 20;
    ASSERT_EQ( request.EncodedSize(), size );
    uint8_t packedBytes[31];
    uint32_t packed = request.PackIntoBytes( packedBytes, size );
    ASSERT_EQ( packed, size );
    uint8_t expectedBytes[size] = { 0x02,
        0x42, 0x42, 0x42,
        0x10,
        0x03,
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19
    };
    for ( uint8_t i = 0; i < size; i++ )
    {
        ASSERT_EQ( packedBytes[i], expectedBytes[i] );
    }
}

TEST_F( TestProtocol, TestSystemTimePackIntoBytes )
{
    using namespace HamJet::Protocols::NMEA2000Protocol;
    using namespace HamJet::Types::NMEA2000Types;
    SystemTime time = SystemTime((SequenceID)0, TimeSource::LocalCesiumClock, (GenericDate)0x4242, (GenericTimeOfDay)0x2424);
    const uint8_t size = 8;
    ASSERT_EQ( time.EncodedSize(), size );
    uint8_t packedBytes[size];
    uint32_t packed = time.PackIntoBytes( packedBytes, size );
    ASSERT_EQ( packed, size );
    uint8_t expectedBytes[size] = { 0x00,
        0xF3,
        0x42, 0x42,
        0x24, 0x24, 0x00, 0x00
    };
    for ( uint8_t i = 0; i < size; i++ )
    {
        ASSERT_EQ( packedBytes[i], expectedBytes[i] );
    }
}

TEST_F( TestProtocol, TestUnpackRequestFromBytes )
{
    using namespace HamJet::Protocols::NMEA2000Protocol;
    using namespace HamJet::Types::NMEA2000Types;
    uint8_t testBytes[31] =
    {
        0x00,
        0x42, 0x42, 0x42,
        0x78, 0x56, 0x34, 0x12,
        0x34, 0x12,
        0x03,
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19
    };

    RequestGroupFunction testPGN = RequestGroupFunction();
    HamJet::RTE::Collections::Blob params;
    // demo of how you can allocate a block of memory but only allow the blob to use a subset of it:
    uint8_t paramsBytes[50];
    params.Set( paramsBytes, 20 );
    testPGN.Parameters.Set( params.WritableData(), params.Count() );

    ASSERT_TRUE( testPGN.UnpackFromBytes( testBytes, 32 ) );

    ASSERT_EQ( testPGN.ComplexRequestGroupFunctionCode, GroupFunction::RequestMessage );
    ASSERT_EQ( testPGN.RequestedPGN, 0x424242 );
    ASSERT_EQ( testPGN.TransmissionInterval, 0x12345678 );
    ASSERT_EQ( testPGN.TransmissionIntervalOffset, 0x1234 );
    ASSERT_EQ( testPGN.NumberOfPairsOfRequestParameters, 3 );
    uint8_t* recoveredBytes = testPGN.Parameters.Clear();
    // The pointers should be the same as the one we put in
    ASSERT_EQ( recoveredBytes, paramsBytes );
    // And the data should now be 0..19
    ASSERT_EQ( recoveredBytes[10], 10 );
}

TEST_F( TestProtocol, TestUnpackCommandFromBytes )
{
    using namespace HamJet::Protocols::NMEA2000Protocol;
    using namespace HamJet::Types::NMEA2000Types;
    uint8_t testBytes[26] =
    {
        0x01,
        0x42, 0x42, 0x42,
        0x08,
        0x03,
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19
    };

    CommandGroupFunction testPGN = CommandGroupFunction();
    HamJet::RTE::Collections::Blob params;
    // demo of how you can allocate a block of memory but only allow the blob to use a subset of it:
    uint8_t paramsBytes[50];
    params.Set( paramsBytes, 20 );
    testPGN.Parameters.Set( params.WritableData(), params.Count() );

    ASSERT_TRUE( testPGN.UnpackFromBytes( testBytes, 26 ) );
    ASSERT_EQ( testPGN.CommandGroupFunctionCode, GroupFunction::CommandMessage );
    ASSERT_EQ( testPGN.CommandedPGN, 0x424242 );
    ASSERT_EQ( testPGN.PrioritySetting, PrioritySet::DoNotChangePriority );
    ASSERT_EQ( testPGN.NumberOfPairsOfCommandedParameters, 3 );
    uint8_t* recoveredBytes = testPGN.Parameters.Clear();
    // The pointers should be the same as the one we put in
    ASSERT_EQ( recoveredBytes, paramsBytes );
    // And the data should now be 0..19
    ASSERT_EQ( recoveredBytes[10], 10 );
}

TEST_F( TestProtocol, TestUnpackAckFromBytes )
{
    using namespace HamJet::Protocols::NMEA2000Protocol;
    using namespace HamJet::Types::NMEA2000Types;
    uint8_t testBytes[26] =
    {
        0x02,
        0x42, 0x42, 0x42,
        0x10,
        0x03,
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19
    };

    AcknowledgeGroupFunction testPGN = AcknowledgeGroupFunction();
    HamJet::RTE::Collections::Blob params;
    // demo of how you can allocate a block of memory but only allow the blob to use a subset of it:
    uint8_t paramsBytes[50];
    params.Set( paramsBytes, 20 );
    testPGN.Parameters.Set( params.WritableData(), params.Count() );
    ASSERT_TRUE( testPGN.UnpackFromBytes( testBytes, 26 ) );

    ASSERT_EQ( testPGN.AcknowledgmentGroupFunctionCode, GroupFunction::AcknowledgeMessage );
    ASSERT_EQ( testPGN.CommandedPGN, 0x424242 );
    ASSERT_EQ( testPGN.PGNErrorCode, ErrorCodesAcknowledgement::NoErrorAckOK );
    ASSERT_EQ( testPGN.TransmissionInterval_PriorityErrorCode, ErrorCodesTransmitIntervalAcknowledgement::NotSupported );
    ASSERT_EQ( testPGN.NumberOfRequestedOrCommandedParameters, 3 );
    uint8_t* recoveredBytes = testPGN.Parameters.Clear();
    // The pointers should be the same as the one we put in
    ASSERT_EQ( recoveredBytes, paramsBytes );
    // And the data should now be 0..19
    ASSERT_EQ( recoveredBytes[10], 10 );
}

TEST_F( TestProtocol, TestUnpackSystemTimeFromBytes )
{
    using namespace HamJet::Protocols::NMEA2000Protocol;
    using namespace HamJet::Types::NMEA2000Types;
    uint8_t testBytes[8] =
    {
        0x00,
        0x03,
        0x42, 0x42,
        0x24, 0x24, 0x00, 0x00
    };

    SystemTime testPGN = SystemTime();
    ASSERT_TRUE( testPGN.UnpackFromBytes( testBytes, sizeof(testBytes) ) );
    ASSERT_EQ( testPGN.SID, 0 );
    ASSERT_EQ( testPGN.Source, TimeSource::LocalCesiumClock );
    ASSERT_EQ( testPGN.Date, 0x4242 );
    ASSERT_EQ( (uint32_t)testPGN.Time, 0x00002424 );
}

TEST_F( TestProtocol, TestEncodeBufferCapacity )
{
    using namespace HamJet::Protocols::NMEA2000Protocol;
    using namespace HamJet::Types::NMEA2000Types;
    HamJet::RTE::Collections::Blob parameters;
    uint8_t paramBytes[20] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19 };
    parameters.Set( paramBytes, 20 );
    AcknowledgeGroupFunction request = AcknowledgeGroupFunction( 0x424242, ErrorCodesAcknowledgement::NoErrorAckOK, ErrorCodesTransmitIntervalAcknowledgement::NoErrorAckOK, 3, &parameters );
    ASSERT_EQ( request.EncodedSize(), 6 + 20 );
    uint8_t packedBytes[26];
    uint32_t packed = request.PackIntoBytes( packedBytes, 17 );
    ASSERT_EQ( packed, 0 );
}

TEST_F( TestProtocol, TestPriority )
{
    using namespace HamJet::Protocols::NMEA2000Protocol;
    RequestGroupFunction empty1 = RequestGroupFunction();
    AcknowledgeGroupFunction empty2 = AcknowledgeGroupFunction();
    CommandGroupFunction empty3 = CommandGroupFunction();
    SystemTime empty4 = SystemTime();
    ASSERT_EQ( empty1.Priority(), 3 );
    ASSERT_EQ( empty2.Priority(), 3 );
    ASSERT_EQ( empty3.Priority(), 3 );
    ASSERT_EQ( empty4.Priority(), 3 );
}

TEST_F( TestProtocol, TestIsFastPacket )
{
    using namespace HamJet::Protocols::NMEA2000Protocol;
    RequestGroupFunction empty1 = RequestGroupFunction();
    AcknowledgeGroupFunction empty2 = AcknowledgeGroupFunction();
    CommandGroupFunction empty3 = CommandGroupFunction();
    SystemTime empty4 = SystemTime();
    ASSERT_EQ( empty1.IsFastPacket(), true );
    ASSERT_EQ( empty2.IsFastPacket(), true );
    ASSERT_EQ( empty3.IsFastPacket(), true );
    ASSERT_EQ( empty4.IsFastPacket(), false );
}

TEST_F( TestProtocol, TestIsFastPacketPGN )
{
    using namespace HamJet::Protocols::NMEA2000Protocol;
    ASSERT_EQ( IsFastPacketPGN( PGNumber::PGNAcknowledgeGroupFunction ), true );
    ASSERT_EQ( IsFastPacketPGN( PGNumber::PGNCommandGroupFunction ), true );
    ASSERT_EQ( IsFastPacketPGN( PGNumber::PGNRequestGroupFunction ), true );
    ASSERT_EQ( IsFastPacketPGN( PGNumber::PGNSystemTime ), false );

}

TEST_F( TestProtocol, TestPGNs )
{
    using namespace HamJet::Protocols::NMEA2000Protocol;
    RequestGroupFunction empty1 = RequestGroupFunction();
    AcknowledgeGroupFunction empty2 = AcknowledgeGroupFunction();
    CommandGroupFunction empty3 = CommandGroupFunction();
    SystemTime empty4 = SystemTime();
    ASSERT_EQ( empty1.PGN(), PGNumber::PGNRequestGroupFunction );
    ASSERT_EQ( empty2.PGN(), PGNumber::PGNAcknowledgeGroupFunction );
    ASSERT_EQ( empty3.PGN(), PGNumber::PGNCommandGroupFunction );
    ASSERT_EQ( empty4.PGN(), PGNumber::PGNSystemTime );
}