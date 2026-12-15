/// Tests the protocol Parameter Pairs implementation.
///

// Includes
#include "gtest/gtest.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


// Types

class TestParameterPairs : public testing::Test
{
};


// Local Functions

TEST_F( TestParameterPairs, TestPackAndUnpack )
{
    constexpr uint32_t GUIDCount = decltype( CumulativeRegistrationUpdateDataParameterPairs::RemovedUnitGUIDs )::Count;
    constexpr HJTypes::GUID28 GUIDsToPack[GUIDCount] = { 0x1234567, 0x89ABCDE, 0xF012345 };
    constexpr uint32_t NumberOfCommandedFields = 1;

    HamJet::RTE::Collections::Blob* pblob = nullptr;
    // The lifetime of the ParameterPairs must exceed the Blob, so we can't hide this in the below scope.
    CumulativeRegistrationUpdateDataParameterPairs fieldsToPack;
    // Create a ParameterPairs and pack into a Blob (how it will be recieved by another Node):
    {
        constexpr uint32_t packedWidth = GUIDCount * HamJet::Types::Width<HJTypes::GUID28>();
        static_assert( packedWidth % 8 == 0, "Buffer size assumes already byte aligned" );
        constexpr uint32_t bufferSize = packedWidth / 8;

        fieldsToPack.RemovedUnitGUIDs.SetValue( GUIDsToPack );

        pblob = fieldsToPack.Pack();
        ASSERT_EQ( NumberOfCommandedFields, fieldsToPack.Number() );
    }

    // Handle the "received" Blob. A handler will know (via NMEA2000 Command PG) how many Commanded Fields are contained.
    {
        CumulativeRegistrationUpdateDataParameterPairs fieldsToUnpack;
        fieldsToUnpack.Blob().Set( pblob->WritableData(), pblob->Count() );
        fieldsToUnpack.Unpack( NumberOfCommandedFields );
        ASSERT_EQ( NumberOfCommandedFields, fieldsToUnpack.Number() );

        HJTypes::GUID28 unpackedGUIDs[GUIDCount];
        fieldsToUnpack.RemovedUnitGUIDs.CopyTo( unpackedGUIDs );

        for ( int i = 0; i < GUIDCount; i++ )
        {
            ASSERT_EQ( GUIDsToPack[i], unpackedGUIDs[i] );
        }
    }
}
