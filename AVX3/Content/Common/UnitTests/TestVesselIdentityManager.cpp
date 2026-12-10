/// Test the AVX3 Vessel Identity Manager
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "VesselIdentityManager.h"

using namespace AVX3;


class TestVesselIdentityManager : public testing::Test
{
};


TEST_F( TestVesselIdentityManager, TestConvertGUIDToByteArray )
{
    // This is the Vessel Identifier for "Pacific Drifter - Jet Tuning" - "6fc637fc-993c-45d2-b222-7b1b79bf7f4e"
    //                                        "6fc637fc              - 993c      - 45d2      - b222      - 7b1b79bf7f4e"
    VesselIdentityManager::VesselGUID guid = { '6', 'f', 'c', '6', '3', '7', 'f', 'c', '-',
                                               '9', '9', '3', 'c', '-',
                                               '4', '5', 'd', '2', '-',
                                               'b', '2', '2', '2', '-',
                                               '7', 'b', '1', 'b', '7', '9', 'b', 'f', '7', 'f', '4', 'e' };
    VesselIdentityManager::VesselGUIDByteArray expectedResult = { 0xfc, 0x37, 0xc6, 0x6f,
                                                                  0x3c, 0x99,
                                                                  0xd2, 0x45,
                                                                  0xb2, 0x22, 0x7b, 0x1b, 0x79, 0xbf, 0x7f, 0x4e };
    VesselIdentityManager::VesselGUIDByteArray result;

    EXPECT_TRUE( VesselIdentityManager::ConvertGUIDToByteArray( guid, result ) );
    uint_fast8_t i = 0;
    for ( uint8_t byte : result )
    {
        EXPECT_EQ( byte, expectedResult[i++] );
    }
}
