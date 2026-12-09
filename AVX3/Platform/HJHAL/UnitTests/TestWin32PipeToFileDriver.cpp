/// Test the Win32PipeToFileDriver class
///
/// @file TestWin32PipeToFileDriver.cpp
/// @date 11/11/2026
///

// Includes
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJHAL/Extensions/Win32PipeToFileDriver.h"

#include <algorithm>
#include <array>
#include <fstream>
#include <string>

using namespace HamJet::Drivers;

class TestWin32PipeToFileDriver : public testing::Test
{
protected:
    static constexpr uint32_t Capacity = 16384;
    using Contents = std::array<uint8_t, Capacity>;

    void SetUp() override
    {
        std::array<char, MAX_PATH> tempPath{};
        ASSERT_NE( 0u, GetTempPathA( MAX_PATH, tempPath.data() ) );
        ASSERT_NE( 0u, GetTempFileNameA( tempPath.data(), "hjp", 0, _directory.data() ) );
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

    // Check physical length and bytes, rather than just the reported write count.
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

// Regression: writing another record after filling the log exactly used to underflow the tail erase count
// to UINT32_MAX, causing the write to hang and the backing file to grow beyond capacity.
TEST_F( TestWin32PipeToFileDriver, ExactCapacityThenWriteWraps )
{
    Win32PipeToFileDriver driver( _filename.c_str() );
    Contents expected;
    expected.fill( 'A' );
    ASSERT_EQ( Capacity, driver.Write( expected.data(), Capacity ) );
    ExpectContents( expected );

    const std::array<uint8_t, 3> record{ 'n', 'e', 'w' };
    ASSERT_EQ( record.size(), driver.Write( record.data(), record.size() ) );
    std::copy( record.begin(), record.end(), expected.begin() );
    expected[record.size()] = 0;
    ExpectContents( expected );
}

TEST_F( TestWin32PipeToFileDriver, PartialTailIsClearedBeforeWrap )
{
    Win32PipeToFileDriver driver( _filename.c_str() );
    Contents expected;
    expected.fill( 'A' );
    ASSERT_EQ( Capacity, driver.Write( expected.data(), Capacity ) );

    const std::array<uint8_t, 3> record{ 'n', 'e', 'w' };
    ASSERT_EQ( record.size(), driver.Write( record.data(), record.size() ) );
    // Three record bytes plus this payload leave two bytes at the end of the file.
    std::array<uint8_t, Capacity - 5> middle;
    middle.fill( 'B' );
    ASSERT_EQ( middle.size(), driver.Write( middle.data(), middle.size() ) );

    // Abandon a two-byte tail whose final byte still contains old data.
    ASSERT_EQ( record.size(), driver.Write( record.data(), record.size() ) );
    std::copy( record.begin(), record.end(), expected.begin() );
    expected[record.size()] = 0;
    // The new null marker replaces the first B. The rest of the previous record remains.
    std::copy( middle.begin() + 1, middle.end(), expected.begin() + record.size() + 1 );
    expected[Capacity - 2] = 0;
    expected[Capacity - 1] = 0;
    ExpectContents( expected );
}

TEST_F( TestWin32PipeToFileDriver, OversizedWriteIsClampedAndCanWrapAgain )
{
    Win32PipeToFileDriver driver( _filename.c_str() );
    std::array<uint8_t, Capacity + 1> payload;
    payload.fill( 'B' );
    const std::array<uint8_t, 3> record{ 'n', 'e', 'w' };
    ASSERT_EQ( record.size(), driver.Write( record.data(), record.size() ) );
    // Accept a full-capacity prefix after wrapping, then check that the next record wraps again.
    ASSERT_EQ( Capacity, driver.Write( payload.data(), payload.size() ) );
    Contents expected;
    expected.fill( 'B' );
    ExpectContents( expected );

    ASSERT_EQ( record.size(), driver.Write( record.data(), record.size() ) );
    std::copy( record.begin(), record.end(), expected.begin() );
    expected[record.size()] = 0;
    ExpectContents( expected );
}

TEST_F( TestWin32PipeToFileDriver, NoOpWritesPreserveContents )
{
    Win32PipeToFileDriver driver( _filename.c_str() );
    Contents expected;
    expected.fill( 'A' );
    ASSERT_EQ( Capacity, driver.Write( expected.data(), Capacity ) );
    // At exact capacity even a no-op could accidentally trigger the rollover path.
    EXPECT_EQ( 0u, driver.Write( nullptr, 3 ) );
    EXPECT_EQ( 0u, driver.Write( expected.data(), 0 ) );
    ExpectContents( expected );

    const std::array<uint8_t, 3> record{ 'n', 'e', 'w' };
    ASSERT_EQ( record.size(), driver.Write( record.data(), record.size() ) );
    std::copy( record.begin(), record.end(), expected.begin() );
    expected[record.size()] = 0;
    ExpectContents( expected );
}
