/// Tests for the generic CRC, focussing on named configurations that are actually in-use rather than attempting to be exhaustive.
/// If you add a new configuration, consider doing the extra work to add unit tests for it here.
///

#include "gtest/gtest.h"
#include "HamRTime/Utilities/CRC.h"

class TestCRCInTechCCL : public testing::Test
{
public:
    // From InTech:
    // This E2E protection is according to AUTOSAR Profile 1 with the following parameter:
    // CRC-Width: 8, Polynomial: 0x1D, XOR IN: 0xFF, XOR OUT: 0xFF
    // XOR IN is the Seed (as far as I can tell)
    static constexpr uint8_t Seed = 0xFF;
    static constexpr uint8_t Polynomial = 0x1D;
    static constexpr uint8_t FinalXOR = 0xFF;

    using CRC = HamJet::RTE::Utilities::CRC<uint8_t, Polynomial, false, false, FinalXOR>;
};

TEST_F( TestCRCInTechCCL, TestBasic )
{
    CRC crc( Seed );
    uint8_t c = 1;

    ASSERT_EQ( Seed ^ FinalXOR, crc.Hash() );

    crc.Add( c );
    ASSERT_NE( Seed ^ FinalXOR, crc.Hash());

    uint32_t last = crc.Hash();

    crc.Add( c );
    ASSERT_NE( Seed ^ FinalXOR, crc.Hash() );
    ASSERT_NE( last, crc.Hash() );
}

TEST_F( TestCRCInTechCCL, TestGood )
{
    CRC crc( Seed );

    constexpr uint8_t data[] = {
        0x01, 0xC0, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x01, 0xFE, 0x60, 0xAC,
        0x00, 0x00, 0x00, 0x08,
        0x00, 0x00, 0x00, 0x04,
        0x00, 0x00, 0x00, 0x09,
        0x25, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00
    };

    crc.Add( data );

    // Value sanity checked with: http://www.sunshine2k.de/coding/javascript/crc/crc_js.html
    ASSERT_EQ( crc.Hash(), 0x9F );
}

TEST_F( TestCRCInTechCCL, TestStaticHash )
{
    constexpr uint8_t data[] = {
        0x01, 0xC0, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x01, 0xFE, 0x60, 0xAC,
        0x00, 0x00, 0x00, 0x08,
        0x00, 0x00, 0x00, 0x04,
        0x00, 0x00, 0x00, 0x09,
        0x25, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00
    };

    // Same value as above:
    ASSERT_EQ( CRC::Hash( Seed, data ), 0x9F );
}