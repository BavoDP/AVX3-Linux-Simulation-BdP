/// Test the Win32NVDriver class
///
/// @file TestWin32NVDriver.cpp
/// @date 11/11/2026
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJHAL/Extensions/Win32NVDriver.h"

#include <algorithm>
#include <array>
#include <fstream>
#include <string>

using namespace HamJet::Drivers;

class TestWin32NVDriver : public testing::Test
{
protected:
    static constexpr uint32_t Capacity = 32;
    using Contents = std::array<uint8_t, Capacity>;

    void SetUp() override
    {
        std::array<char, MAX_PATH> tempPath{};
        ASSERT_NE( 0u, GetTempPathA( MAX_PATH, tempPath.data() ) );
        ASSERT_NE( 0u, GetTempFileNameA( tempPath.data(), "hjn", 0, _directory.data() ) );
        ASSERT_TRUE( DeleteFileA( _directory.data() ) );
        ASSERT_TRUE( CreateDirectoryA( _directory.data(), nullptr ) );
        _filename = std::string( _directory.data() ) + "\\storage.bin";
    }

    void TearDown() override
    {
        if ( !_filename.empty() )
        {
            EXPECT_TRUE( DeleteFileA( _filename.c_str() ) );
            EXPECT_TRUE( RemoveDirectoryA( _directory.data() ) );
        }
    }

    // Inspect independently so a matching bug in driver Read cannot hide a bad write.
    void ExpectContents( const Contents& expected )
    {
        std::ifstream file( _filename, std::ios::binary | std::ios::ate );
        ASSERT_TRUE( file.is_open() );
        ASSERT_EQ( Capacity, file.tellg() );
        file.seekg( 0 );
        Contents actual{};
        file.read( reinterpret_cast<char*>( actual.data() ), actual.size() );
        ASSERT_EQ( Capacity, file.gcount() );
        EXPECT_EQ( expected, actual );
    }

    std::array<char, MAX_PATH> _directory{};
    std::string _filename;
};

TEST_F( TestWin32NVDriver, InRangeOperationsPreserveNeighbors )
{
    Win32NVDriver driver( Capacity, _filename.c_str() );
    Contents expected{};
    const std::array<uint8_t, 3> payload{ 1, 2, 3 };
    ASSERT_EQ( payload.size(), driver.Write( 5, payload.data(), payload.size() ) );
    std::copy( payload.begin(), payload.end(), expected.begin() + 5 );
    ExpectContents( expected );
    EXPECT_TRUE( driver.Verify( 5, payload.data(), payload.size() ) );
    EXPECT_FALSE( driver.Verify( 4, payload.data(), payload.size() ) );

    // Sentinels around the destination reveal reads beyond the accepted range.
    std::array<uint8_t, 5> readback;
    readback.fill( 0xCC );
    ASSERT_EQ( payload.size(), driver.Read( 5, readback.data() + 1, payload.size() ) );
    EXPECT_EQ( ( std::array<uint8_t, 5>{ 0xCC, 1, 2, 3, 0xCC } ), readback );
    ASSERT_EQ( 1u, driver.Erase( 6, 1 ) );
    expected[6] = 0;
    ExpectContents( expected );
}

TEST_F( TestWin32NVDriver, RequestsCrossingEndAreClamped )
{
    Win32NVDriver driver( Capacity, _filename.c_str() );
    const std::array<uint8_t, 3> payload{ 1, 2, 3 };
    ASSERT_EQ( 1u, driver.Write( Capacity - 1, payload.data(), payload.size() ) );
    Contents expected{};
    expected.back() = 1;
    ExpectContents( expected );
    EXPECT_FALSE( driver.Verify( Capacity - 1, payload.data(), payload.size() ) );

    // Sentinels around the destination reveal reads beyond the accepted range.
    std::array<uint8_t, 5> readback;
    readback.fill( 0xCC );
    ASSERT_EQ( 1u, driver.Read( Capacity - 1, readback.data() + 1, payload.size() ) );
    EXPECT_EQ( ( std::array<uint8_t, 5>{ 0xCC, 1, 0xCC, 0xCC, 0xCC } ), readback );
    ASSERT_EQ( 1u, driver.Erase( Capacity - 1, payload.size() ) );
    expected.back() = 0;
    ExpectContents( expected );
}

TEST_F( TestWin32NVDriver, OverflowingCountsAreClamped )
{
    Win32NVDriver driver( Capacity, _filename.c_str() );
    Contents payload;
    payload.fill( 0x5A );
    // Starting at one makes address + count wrap to zero in the old bounds check.
    // The payload covers every byte that the corrected driver can accept.
    ASSERT_EQ( Capacity - 1, driver.Write( 1, payload.data(), UINT32_MAX ) );
    Contents expected = payload;
    expected.front() = 0;
    ExpectContents( expected );

    std::array<uint8_t, Capacity + 2> readback;
    readback.fill( 0xCC );
    ASSERT_EQ( Capacity - 1, driver.Read( 1, readback.data() + 1, UINT32_MAX ) );
    EXPECT_EQ( 0xCC, readback.front() );
    for ( uint32_t i = 1; i < Capacity; ++i )
    {
        EXPECT_EQ( 0x5A, readback[i] );
    }
    EXPECT_EQ( 0xCC, readback[Capacity] );
    EXPECT_EQ( 0xCC, readback.back() );
    ASSERT_EQ( Capacity - 1, driver.Erase( 1, UINT32_MAX ) );
    expected.fill( 0 );
    ExpectContents( expected );
}

TEST_F( TestWin32NVDriver, AddressesAtOrBeyondCapacityDoNothing )
{
    Win32NVDriver driver( Capacity, _filename.c_str() );
    Contents expected;
    expected.fill( 0x5A );
    ASSERT_EQ( Capacity, driver.Write( 0, expected.data(), Capacity ) );

    // Include the exact-full rollover request: Erase( Capacity, UINT32_MAX ) must do nothing.
    for ( const uint32_t address : { Capacity, Capacity + 1, UINT32_MAX } )
    {
        for ( const uint32_t count : { 0u, 1u, UINT32_MAX } )
        {
            SCOPED_TRACE( testing::Message() << "address=" << address << " count=" << count );
            uint8_t readback = 0xCC;
            EXPECT_EQ( 0u, driver.Write( address, expected.data(), count ) );
            EXPECT_EQ( 0u, driver.Read( address, &readback, count ) );
            EXPECT_EQ( 0xCC, readback );
            EXPECT_EQ( 0u, driver.Erase( address, count ) );
            ExpectContents( expected );
        }
    }
}

TEST_F( TestWin32NVDriver, NoOpRequestsPreserveContents )
{
    Win32NVDriver driver( Capacity, _filename.c_str() );
    Contents expected;
    expected.fill( 0x5A );
    ASSERT_EQ( Capacity, driver.Write( 0, expected.data(), Capacity ) );
    const auto status = driver.Status();

    // Exclusive access makes any attempted driver open fail and change its status.
    // Unchanged status and contents check that these requests never access the file.
    HANDLE lockedFile = CreateFileA( _filename.c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr );
    ASSERT_NE( INVALID_HANDLE_VALUE, lockedFile );
    EXPECT_EQ( 0u, driver.Write( 1, nullptr, UINT32_MAX ) );
    EXPECT_HJ_DEBUG_ASSERTS_OR_EQ( 0u, driver.Read( 1, nullptr, UINT32_MAX ) );
    EXPECT_EQ( 0u, driver.Write( 1, expected.data(), 0 ) );
    uint8_t readback = 0xCC;
    EXPECT_EQ( 0u, driver.Read( 1, &readback, 0 ) );
    EXPECT_EQ( 0xCC, readback );
    EXPECT_EQ( 0u, driver.Erase( 1, 0 ) );
    EXPECT_EQ( 0u, driver.Write( Capacity, expected.data(), UINT32_MAX ) );
    EXPECT_EQ( 0u, driver.Read( Capacity + 1, &readback, UINT32_MAX ) );
    EXPECT_EQ( 0u, driver.Erase( UINT32_MAX, UINT32_MAX ) );
    EXPECT_EQ( status, driver.Status() );
    EXPECT_TRUE( CloseHandle( lockedFile ) );
    ExpectContents( expected );
}
