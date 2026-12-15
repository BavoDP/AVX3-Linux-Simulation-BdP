/// Unit tests for up Internal Flash Layout
///
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJHAL/uPInternalFlashLayout.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

class TestuPInternalFlashLayout : public testing::Test
{
protected:
    uPType _type;
    uint32_t _offset = 0;
    uint32_t _page = 0;
};

TEST_F( TestuPInternalFlashLayout, TestSTM32F3xxInternalFlashMap )
{
    _type = uPType::STM32F3xx;

    {
        uint32_t outOfRangAddress = uPInternalFlashLayout::STM32F3xxFlashStartAddress + uPInternalFlashLayout::STM32F3xxFlashCapacity + 1;
        EXPECT_FALSE( uPInternalFlashLayout::CalculateOffset( _type, outOfRangAddress, _offset ) );
        EXPECT_FALSE( uPInternalFlashLayout::CalculatePage( _type, outOfRangAddress, _page ) );
    }

    {
        uint32_t addressZero = uPInternalFlashLayout::STM32F3xxFlashStartAddress + 0x00000000;
        EXPECT_TRUE( uPInternalFlashLayout::CalculateOffset( _type, addressZero, _offset ) );
        EXPECT_TRUE( uPInternalFlashLayout::CalculatePage( _type, addressZero, _page ) );
        EXPECT_EQ( _offset, 0x00000000 );
        EXPECT_EQ( _page, 0 );
    }

    {
        uint32_t addressOne = uPInternalFlashLayout::STM32F3xxFlashStartAddress + 0x00000001;
        EXPECT_TRUE( uPInternalFlashLayout::CalculateOffset( _type, addressOne, _offset ) );
        EXPECT_TRUE( uPInternalFlashLayout::CalculatePage( _type, addressOne, _page ) );
        EXPECT_EQ( _offset, 0x00000001 );
        EXPECT_EQ( _page, 0 );
    }

    {
        uint32_t addressOneDifferentPage = uPInternalFlashLayout::STM32F3xxFlashStartAddress + 0x00000001 + uPInternalFlashLayout::STM32F3xxPageSize;
        EXPECT_TRUE( uPInternalFlashLayout::CalculateOffset( _type, addressOneDifferentPage, _offset ) );
        EXPECT_TRUE( uPInternalFlashLayout::CalculatePage( _type, addressOneDifferentPage, _page ) );
        EXPECT_EQ( _offset, 0x00000001 );
        EXPECT_EQ( _page, 1 );
    }
}

TEST_F( TestuPInternalFlashLayout, TestSTM32F4xxInternalFlashMap )
{
    _type = uPType::STM32F4xx;

    {
        uint32_t outOfRangAddress = uPInternalFlashLayout::STM32F4xxFlashStartAddress + uPInternalFlashLayout::STM32F4xxFlashCapacity + 1;
        EXPECT_FALSE( uPInternalFlashLayout::CalculateOffset( _type, outOfRangAddress, _offset ) );
        EXPECT_FALSE( uPInternalFlashLayout::CalculatePage( _type, outOfRangAddress, _page ) );
    }

    {
        uint32_t addressZero = uPInternalFlashLayout::STM32F4xxFlashStartAddress + 0x00000000;
        EXPECT_TRUE( uPInternalFlashLayout::CalculateOffset( _type, addressZero, _offset ) );
        EXPECT_TRUE( uPInternalFlashLayout::CalculatePage( _type, addressZero, _page ) );
        EXPECT_EQ( _offset, 0x00000000 );
        EXPECT_EQ( _page, 0 );
    }

    {
        uint32_t addressOne = uPInternalFlashLayout::STM32F4xxFlashStartAddress + 0x00000001;
        EXPECT_TRUE( uPInternalFlashLayout::CalculateOffset( _type, addressOne, _offset ) );
        EXPECT_TRUE( uPInternalFlashLayout::CalculatePage( _type, addressOne, _page ) );
        EXPECT_EQ( _offset, 0x00000001 );
        EXPECT_EQ( _page, 0 );
    }

    {
        uint32_t addressOneSectorType1 = uPInternalFlashLayout::STM32F4xxFlashStartAddress + 0x00000001 + uPInternalFlashLayout::STM32F4xxSectorType1Size * 2;
        EXPECT_TRUE( uPInternalFlashLayout::CalculateOffset( _type, addressOneSectorType1, _offset ) );
        EXPECT_TRUE( uPInternalFlashLayout::CalculatePage( _type, addressOneSectorType1, _page ) );
        EXPECT_EQ( _offset, 0x00000001 );
        EXPECT_EQ( _page, 2 );
    }

    // Address at end of sectors type 1. Expect offset is one less than size of sector type 1.
    {
        uint32_t addressEndSectorType1 = uPInternalFlashLayout::STM32F4xxFlashStartAddress + uPInternalFlashLayout::STM32F4xxSectors2Start - 1;
        EXPECT_TRUE( uPInternalFlashLayout::CalculateOffset( _type, addressEndSectorType1, _offset ) );
        EXPECT_TRUE( uPInternalFlashLayout::CalculatePage( _type, addressEndSectorType1, _page ) );
        EXPECT_EQ( _offset, uPInternalFlashLayout::STM32F4xxSectorType1Size - 1 );
        EXPECT_EQ( _page, 3 );
    }

    {
        uint32_t addressOneSectorType2 = uPInternalFlashLayout::STM32F4xxFlashStartAddress + 0x00000001 + uPInternalFlashLayout::STM32F4xxSectors2Start;
        EXPECT_TRUE( uPInternalFlashLayout::CalculateOffset( _type, addressOneSectorType2, _offset ) );
        EXPECT_TRUE( uPInternalFlashLayout::CalculatePage( _type, addressOneSectorType2, _page ) );
        EXPECT_EQ( _offset, 0x00000001 );
        EXPECT_EQ( _page, 4 );
    }

    // Address at end of sectors type 2. Expect offset is one less than size of sector type 2.
    {
        uint32_t addressEndSectorType2 = uPInternalFlashLayout::STM32F4xxFlashStartAddress + uPInternalFlashLayout::STM32F4xxSectors3Start - 1;
        EXPECT_TRUE( uPInternalFlashLayout::CalculateOffset( _type, addressEndSectorType2, _offset ) );
        EXPECT_TRUE( uPInternalFlashLayout::CalculatePage( _type, addressEndSectorType2, _page ) );
        EXPECT_EQ( _offset, uPInternalFlashLayout::STM32F4xxSectorType2Size - 1 );
        EXPECT_EQ( _page, 4 );
    }

    {
        uint32_t addressOneSectorType3 = uPInternalFlashLayout::STM32F4xxFlashStartAddress + 0x00000001 + uPInternalFlashLayout::STM32F4xxSectors3Start + uPInternalFlashLayout::STM32F4xxSectorType3Size * 3;
        EXPECT_TRUE( uPInternalFlashLayout::CalculateOffset( _type, addressOneSectorType3, _offset ) );
        EXPECT_TRUE( uPInternalFlashLayout::CalculatePage( _type, addressOneSectorType3, _page ) );
        EXPECT_EQ( _offset, 0x00000001 );
        EXPECT_EQ( _page, 8 );
    }

    // Address at end of sectors type 3. Expect offset is one less than size of sector type 3.
    {
        uint32_t addressEndSectorType3 = uPInternalFlashLayout::STM32F4xxFlashStartAddress + uPInternalFlashLayout::STM32F4xxFlashCapacity - 1;
        EXPECT_TRUE( uPInternalFlashLayout::CalculateOffset( _type, addressEndSectorType3, _offset ) );
        EXPECT_TRUE( uPInternalFlashLayout::CalculatePage( _type, addressEndSectorType3, _page ) );
        EXPECT_EQ( _offset, uPInternalFlashLayout::STM32F4xxSectorType3Size - 1 );
        EXPECT_EQ( _page, 11 );
    }
}