/// Test for HJFileSystem Blocks
///
/// @file   TestBlock.cpp
/// @date   26/08/2016
///

// Includes

#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJFileSystem/Block.h"
#include "HJFileSystem/File.h"
#include "Bitset.h"
#include "HamRTime/Utilities/CRC32STM.h"

#include <stdio.h>

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace BlockTester
{
    // For reference (keep up to date with BlockHeaderData and BlockData)
    // All sizes are in bits
    // ------ BlockHeader -----
    // |   8: Overflow;       |
    // |  16: Reserved;       |
    // |   8: FirstDirectory; |
    // |  32: FirstFileID;    |
    // |  32: HeaderCRC;      |
    // |  16: UsedSpace;      |
    // -------Block -----------
    // |  32: DataCRC         |
    // |   8: Data[493]       |
    // ------ End -------------

    // Mocking for HamJet::DataAccess::BlockHeader::BlockSize = 512 = 0x200
    static const uint8_t MockBlockMemory[HamJet::DataAccess::BlockHeader::BlockSize] =
    {
        //         0     1     2     3     4     5     6     7     8     9     A     B     C     D     E     F
        //     | OF | Reserved  | FD  | FirstFileID           | UsedSpace | HeaderCRC             | DataCRC
        /*  0*/ 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0B, 0x00, 0xC1, 0xBF, 0x62, 0x72, 0x80, 0x99,
        //       DataCRC
        /* 10*/ 0x00, 0x35, //Data-->
                            0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x42, 0x00, 0x00, 0x00,
                            /* 20*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /* 30*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /* 40*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /* 50*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /* 60*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /* 70*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /* 80*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /* 90*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /* A0*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /* B0*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /* C0*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /* D0*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /* E0*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /* F0*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /*100*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /*110*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /*120*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /*130*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /*140*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /*150*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /*160*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /*170*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /*180*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /*190*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /*1A0*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /*1B0*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /*1C0*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /*1D0*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /*1E0*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            /*1F0*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };

    static const uint8_t MockBlockUnformattedMemory[HamJet::DataAccess::BlockHeader::BlockSize] = { 0x00 };

    void CopyFrom( uint8_t* src, uint8_t* dest, uint16_t start, uint16_t count )
    {
        // subtract the Bitset as we don't have that in our mock data
        uint16_t blockStart = start - HamJet::DataAccess::Bitset::AddressEnd;
        for ( uint16_t i = 0; i < count; i++ )
        {
            dest[i] = src[blockStart + i];
        }
    }

    void CopyFromMockMemory( uint8_t* dest, uint16_t start, uint16_t count )
    {
        // subtract the Bitset as we don't have that in our mock data
        uint16_t blockStart = start - HamJet::DataAccess::Bitset::AddressEnd;
        for ( uint16_t i = 0; i < count; i++ )
        {
            dest[i] = MockBlockMemory[blockStart + i];
        }
    }

    void UpdateDataCRC( uint8_t* blockData )
    {
        HamJet::RTE::Utilities::CRC32STM crc( blockData, 498, 4 );
        uint32_t hash = crc.Hash();
        blockData[0] = ( hash & 0xFF );
        blockData[1] = ( hash & 0xFF00 ) >> 8;
        blockData[2] = ( hash & 0xFF0000 ) >> 16;
        blockData[3] = ( hash & 0xFF000000 ) >> 24;
    }

    void UpdateHeaderCRC( uint8_t* headerData )
    {
        HamJet::RTE::Utilities::CRC32STM crc( headerData, 10, 0 );
        uint32_t hash = crc.Hash();
        headerData[10] = ( hash & 0xFF );
        headerData[11] = ( hash & 0xFF00 ) >> 8;
        headerData[12] = ( hash & 0xFF0000 ) >> 16;
        headerData[13] = ( hash & 0xFF000000 ) >> 24;
    }

    static const HamJet::DataAccess::File::FileID File1ID = HamJet::DataAccess::File::FileID( 1 );
    static const HamJet::DataAccess::File::DirectoryID File1Dir = HamJet::DataAccess::File::DirectoryID::Root;
    static const uint16_t File1Size = 1;
    static const uint8_t MockFile1Data[File1Size] = { 0x42 };

    static const HamJet::DataAccess::File::FileID File2ID = HamJet::DataAccess::File::FileID( 2 );
    static const HamJet::DataAccess::File::DirectoryID File2Dir = HamJet::DataAccess::File::DirectoryID::Root;
    static const uint16_t File2Size = 2;
    static const uint8_t MockFile2Data[File2Size] = { 0x99, 0x13 };

    static const HamJet::DataAccess::File::FileID File3ID = HamJet::DataAccess::File::FileID( 3 );
    static const HamJet::DataAccess::File::DirectoryID File3Dir = HamJet::DataAccess::File::DirectoryID::Root;
    static const uint16_t FileHalfSize = ( HamJet::DataAccess::Block::Capacity / 2 ) - HamJet::DataAccess::File::HeaderSize;
    static const uint8_t MockFileHalfData[FileHalfSize] = { 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42 };

    static const HamJet::DataAccess::File::FileID FileA1ID = HamJet::DataAccess::File::FileID( 1 );
    static HamJet::DataAccess::File::DirectoryID FileA1Dir = HamJet::DataAccess::File::DirectoryID( 1 );
    static const uint16_t FileA1Size = 2;
    static const uint8_t MockFileA1Data[FileA1Size] = { 0x76, 0x77 };

    static const HamJet::DataAccess::File::FileID FileA2ID = HamJet::DataAccess::File::FileID( 2 );
    static HamJet::DataAccess::File::DirectoryID FileA2Dir = HamJet::DataAccess::File::DirectoryID( 1 );
    static const uint16_t FileA2Size = 3;
    static const uint8_t MockFileA2Data[FileA2Size] = { 0x41, 0x42, 0x43 };

    static const HamJet::DataAccess::File::FileID FileB1ID = HamJet::DataAccess::File::FileID( 1 );
    static const HamJet::DataAccess::File::DirectoryID FileB1Dir = HamJet::DataAccess::File::DirectoryID( 2 );
    static const uint16_t FileB1Size = 6;
    static const uint8_t MockFileB1Data[FileB1Size] = { 'B', 'A', 'N', 'A', 'N', 'A' };

    static const HamJet::DataAccess::File::FileID FileMassiveID = HamJet::DataAccess::File::FileID( 10 );
    static const HamJet::DataAccess::File::DirectoryID FileMassiveDir = HamJet::DataAccess::File::DirectoryID( 0 );
    static const uint16_t FileMassiveSize = HamJet::DataAccess::Block::Capacity - HamJet::DataAccess::File::HeaderSize;
    static const uint8_t MockFileMassiveData[FileMassiveSize] = { '9' };

    void ManuallyInsertFileIntoBlock( uint8_t* dest, uint8_t* fileheader, uint8_t* filedata, uint16_t start )
    {
        uint16_t fileStart = start + 0x12;
        // Read the data length from the file
        uint32_t datalen = fileheader[5];
        datalen += fileheader[6] << 8;
        datalen += fileheader[7] << 16;
        datalen += fileheader[8] << 24;
        if ( fileStart + HamJet::DataAccess::File::HeaderSize + datalen > HamJet::DataAccess::Block::Capacity )
        {
            // Can't copy the file...
            return;
        }
        for ( uint8_t i = 0; i < HamJet::DataAccess::File::HeaderSize; i++ )
        {
            dest[fileStart + i] = fileheader[i];
        }
        uint16_t dataStart = fileStart + HamJet::DataAccess::File::HeaderSize;
        for ( uint8_t i = 0; i < datalen; i++ )
        {
            dest[dataStart + i] = filedata[i];
        }
    }

    void SetHeaderDetails( uint8_t* block, HamJet::DataAccess::File::DirectoryID firstDirectory,
                           HamJet::DataAccess::File::FileID firstFile, uint16_t usedSpace )
    {
        // Directory
        block[3] = ( uint8_t )firstDirectory;
        // File ID
        block[4] = ( uint8_t )( ( ( uint32_t )firstFile ) & 0xFF );
        block[5] = ( uint8_t )( ( ( ( uint32_t )firstFile ) & 0xFF00 ) >> 8 );
        block[6] = ( uint8_t )( ( ( ( uint32_t )firstFile ) & 0xFF0000 ) >> 16 );
        block[7] = ( uint8_t )( ( ( ( uint32_t )firstFile ) & 0xFF000000 ) >> 24 );

        // Used space
        block[8] = ( uint8_t )( usedSpace & 0xFF );
        block[9] = ( uint8_t )( ( usedSpace & 0xFF00 ) >> 8 );

        UpdateHeaderCRC( block );
    }

}

class TestBlock : public testing::Test
{};

HJ_CONTAINS_DEATH( TestBlock );

TEST_F( TestBlock, TestBlockLoad )
{
    // Load a BlockHeader and a Block from MockMemory
    // Check that variables are set correctly
    using namespace BlockTester;
    using namespace HamJet::DataAccess;
    // Load the block header
    BlockHeaderData data;
    CopyFromMockMemory( reinterpret_cast< uint8_t* >( &data ), BlockHeader::HeaderAddress( 0 ), BlockHeader::HeaderSize );
    {
        auto header = BlockHeader::FromData( 0, data );
        ASSERT_TRUE( header.has_value() );
    }

    // Test our mock CRC update function
    UpdateHeaderCRC( reinterpret_cast< uint8_t* >( &data ) );
    auto header = BlockHeader::FromData( 0, data );
    ASSERT_TRUE( header.has_value() );
    EXPECT_EQ( header.value().FirstDirectory(), File1Dir );
    EXPECT_EQ( header.value().FirstFileID(), File1ID );
    Block block( header.value() );
    EXPECT_EQ( block.BlockIndex(), 0 );
    EXPECT_EQ( block.HeaderAddress(), Bitset::AddressEnd + 0 );
    EXPECT_EQ( block.DataAddress(), Bitset::AddressEnd + BlockHeader::HeaderSize );

    // Load the block
    CopyFromMockMemory( block.DataIn(), block.DataAddress(), block.DataSize() );
    bool valid = block.Validate();
    EXPECT_TRUE( valid );

    // Test our mock CRC update function
    UpdateDataCRC( block.DataIn() );
    valid = block.Validate();
    EXPECT_TRUE( valid );
}

HJ_DEATH_TEST_F( TestBlock, TestBadCRC )
{
    // Load some data with a bad CRC
    // Check that the variables return default values
    // Check that DataOut returns nullptr
    // Load a BlockHeader and a Block from MockMemory
    // Check that variables are set correctly
    using namespace BlockTester;
    using namespace HamJet::DataAccess;
    // Load the block header
    BlockHeaderData data;
    CopyFromMockMemory( reinterpret_cast< uint8_t* >( &data ), BlockHeader::HeaderAddress( 0 ), BlockHeader::HeaderSize );
    // Corrupt the header a little
    reinterpret_cast< uint8_t* >( &data )[5] = 0x42;
    ASSERT_HJ_DEBUG_ASSERTS(
    {
        {
            auto header = BlockHeader::FromData( 0, data );
            EXPECT_FALSE( header.has_value() );
        }

        // Now get the valid header, and test corruption of data
        // Load the block header
        CopyFromMockMemory( reinterpret_cast< uint8_t* >( &data ), BlockHeader::HeaderAddress( 0 ), BlockHeader::HeaderSize );
        auto header = BlockHeader::FromData( 0, data );
        EXPECT_TRUE( header.has_value() );

        Block block( header.value() );

        // Load the block
        CopyFromMockMemory( block.DataIn(), block.DataAddress(), block.DataSize() );
        block.DataIn()[170] = 0x42;
        bool valid = block.Validate();
        EXPECT_FALSE( valid );

        EXPECT_EQ( block.DataOut(), nullptr );
        uint8_t file1Data[File1Size];
        File file1( File1Dir, File1ID, File1Size, file1Data );
        bool file1Exists = block.FileExists( file1 );
        EXPECT_FALSE( file1Exists );
        ErrorNo file1Err = block.GetFile( file1 );
        EXPECT_EQ( file1Err, ErrorNo::ErrorInvalid );
    } );

}

TEST_F( TestBlock, TestFileExists )
{
    // Load a Block from mock memory
    // Check that the file that exists in the mock memory is found by FileExists()
    // Check that a file that doesn't exist is not found by FileExists()
    using namespace BlockTester;
    using namespace HamJet::DataAccess;
    // Construct our block with a few files in it
    uint8_t temp[BlockHeader::BlockSize];
    CopyFromMockMemory( temp, HamJet::DataAccess::Bitset::AddressEnd, BlockHeader::BlockSize );
    File file1( File1Dir, File1ID, File1Size, MockFile1Data );
    ManuallyInsertFileIntoBlock( temp, reinterpret_cast< uint8_t* >( &file1.Header() ), file1.Data(), 0 );
    UpdateDataCRC( temp + 0xE );
    SetHeaderDetails( temp, File1Dir, File1ID, ( File::HeaderSize + File1Size ) );

    // Load the block header
    BlockHeaderData data;
    CopyFrom( temp, reinterpret_cast< uint8_t* >( &data ), BlockHeader::HeaderAddress( 0 ), BlockHeader::HeaderSize );
    auto header = BlockHeader::FromData( 0, data );
    ASSERT_TRUE( header.has_value() );

    Block block( header.value() );

    CopyFrom( temp, block.DataIn(), block.DataAddress(), block.DataSize() );
    bool valid = block.Validate();
    EXPECT_TRUE( valid );

    bool file1Exists = block.FileExists( file1 );
    EXPECT_TRUE( file1Exists );

    File file2( File2Dir, File2ID, File2Size, MockFile2Data );
    bool file2Exists = block.FileExists( file2 );
    EXPECT_FALSE( file2Exists );

    // Reload with 2 files
    ManuallyInsertFileIntoBlock( temp, reinterpret_cast< uint8_t* >( &file2.Header() ), file2.Data(), File::HeaderSize + File1Size );
    UpdateDataCRC( temp + 0xE );
    SetHeaderDetails( temp, File1Dir, File1ID, ( 2 * File::HeaderSize + File1Size + File2Size ) );

    CopyFrom( temp, reinterpret_cast< uint8_t* >( &data ), block.Header().Address(), BlockHeader::HeaderSize );
    auto header2 = BlockHeader::FromData( 0, data );
    ASSERT_TRUE( header2.has_value() );

    Block block2( header2.value() );

    CopyFrom( temp, block2.DataIn(), block2.DataAddress(), block2.DataSize() );
    valid = block2.Validate();
    EXPECT_TRUE( valid );

    file1Exists = block2.FileExists( file1 );
    EXPECT_TRUE( file1Exists );
    file2Exists = block2.FileExists( file2 );
    EXPECT_TRUE( file2Exists );
}

TEST_F( TestBlock, TestGetFile )
{
    // Load a Block from mock memory
    // Check that the file that was in mock memory exists
    // Load the file using GetFile()
    // Check that the data matches that in memory
    // Check that getting a file that doesn't exist returns false
    using namespace BlockTester;
    using namespace HamJet::DataAccess;

    // Load the block header
    BlockHeaderData data;
    CopyFromMockMemory( reinterpret_cast< uint8_t* >( &data ), BlockHeader::HeaderAddress(0), BlockHeader::HeaderSize );
    auto header = BlockHeader::FromData( 0, data );
    ASSERT_TRUE( header.has_value() );

    Block block( header.value() );

    CopyFromMockMemory( block.DataIn(), block.DataAddress(), block.DataSize() );
    bool valid = block.Validate();
    EXPECT_TRUE( valid );

    uint8_t file1Data[File1Size];
    uint8_t file2Data[File2Size];
    File file1( File1Dir, File1ID, File1Size, file1Data );
    File file2( File2Dir, File2ID, File2Size, file2Data );

    bool file1Exists = block.FileExists( file1 );
    EXPECT_TRUE( file1Exists );

    ErrorNo getErr = block.GetFile( file1 );
    EXPECT_EQ( getErr, ErrorNo::ErrorOK );
    EXPECT_EQ( file1Data[0], 0x42 );

    getErr = block.GetFile( file2 );
    EXPECT_EQ( getErr, ErrorNo::ErrorNoEntry );

}

TEST_F( TestBlock, TestInsertBestCase )
{
    // Load a block from mock memory
    // Check that we can load file1 from it
    // Insert fileB1, this should go after file1
    // and not fill up the block or overflow
    using namespace BlockTester;
    using namespace HamJet::DataAccess;

    // Load the block header
    BlockHeaderData data;
    CopyFromMockMemory( reinterpret_cast< uint8_t* >( &data ), BlockHeader::HeaderAddress( 0 ), BlockHeader::HeaderSize );
    auto header = BlockHeader::FromData( 0, data );
    ASSERT_TRUE( header.has_value() );

    Block block( header.value() );

    CopyFromMockMemory( block.DataIn(), block.DataAddress(), block.DataSize() );
    bool valid = block.Validate();
    EXPECT_TRUE( valid );

    uint8_t file1Data[File1Size];
    File file1( File1Dir, File1ID, File1Size, file1Data );

    bool file1Exists = block.FileExists( file1 );
    EXPECT_TRUE( file1Exists );

    block.GetFile( file1 );
    EXPECT_EQ( file1Data[0], 0x42 );

    // Now insert fileB1, the block should now have both file1 and fileB1 in it
    // Should not overflow
    File fileB1( FileB1Dir, FileB1ID, FileB1Size, MockFileB1Data );
    Block newBlock;
    bool overflow;
    bool inserted;
    bool modified = newBlock.Insert( &block, fileB1, inserted, overflow, 1 );
    EXPECT_TRUE( modified );
    EXPECT_TRUE( inserted );
    EXPECT_FALSE( overflow );

    file1Exists = newBlock.FileExists( file1 );
    EXPECT_TRUE( file1Exists );
    bool fileB1Exists = newBlock.FileExists( fileB1 );
    EXPECT_TRUE( fileB1Exists );

    EXPECT_EQ( newBlock.Header().UsedSpace(), ( 2 * File::HeaderSize ) + File1Size + FileB1Size );
    EXPECT_EQ( newBlock.Header().FirstDirectory(), File1Dir );
    EXPECT_EQ( newBlock.Header().FirstFileID(), File1ID );
    EXPECT_EQ( newBlock.Header().BlockIndex(), 1 );
    EXPECT_EQ( newBlock.HeaderAddress(), Bitset::AddressEnd + ( 1 * BlockHeader::BlockSize ) );
    EXPECT_EQ( newBlock.DataAddress(), Bitset::AddressEnd + ( 1 * BlockHeader::BlockSize ) + BlockHeader::HeaderSize );

}

TEST_F( TestBlock, TestInsertFails )
{
    // Load a block from mock memory
    // Check that we can load file1 from it
    // Insert fileB1, this should go after file1
    // and not fill up the block or overflow
    // Then Insert fileMassive into this block
    // This will fail as it is too large to fit after file1 and fileB1
    // But will not overflow as there are no files after it
    using namespace BlockTester;
    using namespace HamJet::DataAccess;

    // Load the block header
    BlockHeaderData data;
    CopyFromMockMemory( reinterpret_cast< uint8_t* >( &data ), BlockHeader::HeaderAddress( 0 ), BlockHeader::HeaderSize );
    auto header = BlockHeader::FromData( 0, data );
    ASSERT_TRUE( header.has_value() );

    Block block( header.value() );

    CopyFromMockMemory( block.DataIn(), block.DataAddress(), block.DataSize() );
    bool valid = block.Validate();
    EXPECT_TRUE( valid );

    uint8_t file1Data[File1Size];
    File file1( File1Dir, File1ID, File1Size, file1Data );

    bool file1Exists = block.FileExists( file1 );
    EXPECT_TRUE( file1Exists );

    block.GetFile( file1 );
    EXPECT_EQ( file1Data[0], 0x42 );

    // Now insert fileB1, the block should now have both file1 and fileB1 in it
    // Should not overflow
    File fileB1( FileB1Dir, FileB1ID, FileB1Size, MockFileB1Data );
    Block newBlock;
    bool inserted;
    bool overflow;
    bool modified = newBlock.Insert( &block, fileB1, inserted, overflow, 2 );
    EXPECT_TRUE( modified );
    EXPECT_TRUE( inserted );
    EXPECT_FALSE( overflow );

    file1Exists = newBlock.FileExists( file1 );
    EXPECT_TRUE( file1Exists );
    bool fileB1Exists = newBlock.FileExists( fileB1 );
    EXPECT_TRUE( fileB1Exists );

    EXPECT_EQ( newBlock.Header().UsedSpace(), ( 2 * File::HeaderSize ) + File1Size + FileB1Size );
    EXPECT_EQ( newBlock.BlockIndex(), 2 );

    // Now insert fileMassive, the insert should fail as this file is too large to fit in the remaining space
    // and has a fileID such that it should go after fileB1. No overflow.
    File fileMassive( FileMassiveDir, FileMassiveID, FileMassiveSize, MockFileMassiveData );

    Block newerBlock;
    modified = newerBlock.Insert( &block, fileMassive, inserted, overflow, 3 );
    EXPECT_FALSE( modified );
    EXPECT_FALSE( inserted );
    EXPECT_FALSE( overflow );
}

TEST_F( TestBlock, TestInsertNew )
{
    // Create a block from scratch
    // Insert FileMassive
    // Check the insert succeeded with no overflow
    // Check the used space is updated
    using namespace BlockTester;
    using namespace HamJet::DataAccess;

    File fileMassive( FileMassiveDir, FileMassiveID, FileMassiveSize, MockFileMassiveData );

    Block block;
    bool inserted;
    bool overflow;
    bool modified = block.Insert( nullptr, fileMassive, inserted, overflow, 10 );
    EXPECT_TRUE( modified );
    EXPECT_TRUE( inserted );
    EXPECT_FALSE( overflow );

    EXPECT_EQ( block.Header().UsedSpace(), ( 1 * File::HeaderSize ) + FileMassiveSize );
    EXPECT_EQ( block.Header().FirstDirectory(), FileMassiveDir );
    EXPECT_EQ( block.Header().FirstFileID(), FileMassiveID );
    EXPECT_EQ( block.BlockIndex(), 10 );
    EXPECT_EQ( block.HeaderAddress(), Bitset::AddressEnd + ( 10 * BlockHeader::BlockSize ) );
    EXPECT_EQ( block.DataAddress(), Bitset::AddressEnd + ( 10 * BlockHeader::BlockSize ) + BlockHeader::HeaderSize );
}

HJ_DEATH_TEST_F( TestBlock, TestInsertBadArgs )
{
    // Try Insert using several different bad arguments and check that they fail
    //
    using namespace BlockTester;
    using namespace HamJet::DataAccess;

    File file( File1Dir, File1ID, File1Size, MockFile1Data );
    File file2( File2Dir, File2ID, File2Size, MockFile2Data );

    Block block;
    bool inserted;
    bool overflow;
    ASSERT_HJ_DEBUG_ASSERTS(
        {
            // First deliberately call the function with the new block as input to itself
            bool modified = block.Insert( &block, file, inserted, overflow, 1 );
            EXPECT_FALSE( modified );
            EXPECT_FALSE( inserted );
            EXPECT_FALSE( overflow );

            // Insert into existing block with the same blockIndex as the input (attempt to copy in place, should fail)
            Block newBlock;
            modified = newBlock.Insert( &block, file, inserted, overflow, 1 );
            EXPECT_FALSE( modified );
            EXPECT_FALSE( inserted );
            EXPECT_FALSE( overflow );
        } );
}

TEST_F( TestBlock, TestInsertOverwrite )
{
    // Create new block
    // Insert FileMassive
    // Create new new block
    // Insert FileSmaller (same FileKey as FileMassive, only smaller)
    // Check for new size of block
    using namespace BlockTester;
    using namespace HamJet::DataAccess;

    File fileMassive( FileMassiveDir, FileMassiveID, FileMassiveSize, MockFileMassiveData );
    File fileSmaller( FileMassiveDir, FileMassiveID, FileB1Size, MockFileB1Data );

    Block block;
    bool overflow;
    bool inserted;
    bool modified = block.Insert( nullptr, fileMassive, inserted, overflow, 1 );
    EXPECT_TRUE( modified );
    EXPECT_TRUE( inserted );
    EXPECT_FALSE( overflow );

    EXPECT_EQ( block.Header().UsedSpace(), ( 1 * File::HeaderSize ) + FileMassiveSize );

    Block newBlock;
    modified = newBlock.Insert( &block, fileSmaller, inserted, overflow, 2 );
    EXPECT_TRUE( modified );
    EXPECT_TRUE( inserted );
    EXPECT_FALSE( overflow );

    EXPECT_EQ( newBlock.Header().UsedSpace(), ( 1 * File::HeaderSize ) + FileB1Size );
    EXPECT_EQ( newBlock.Header().FirstDirectory(), FileMassiveDir );
    EXPECT_EQ( newBlock.Header().FirstFileID(), FileMassiveID );
}

TEST_F( TestBlock, TestOverflowHandling )
{
    // PENDING: Implement
    // Create block such that there are 2 files each half a block in size in it, one with a low filekey, the other with a high one
    // Try insert another file with a middle file key
    // Check that the block overflows
    // Handle the overflow, check that the last file is in it
    using namespace BlockTester;
    using namespace HamJet::DataAccess;

    File file1( File1Dir, File1ID, FileHalfSize, MockFileHalfData );
    File file2( File2Dir, File2ID, FileHalfSize, MockFileHalfData );
    File file3( File3Dir, File3ID, FileHalfSize, MockFileHalfData );

    Block block;
    bool inserted;
    bool overflow;
    bool modified = block.Insert( nullptr, file1, inserted, overflow, 0 );
    EXPECT_TRUE( modified );
    EXPECT_TRUE( inserted );
    EXPECT_FALSE( overflow );

    EXPECT_EQ( block.Header().UsedSpace(), ( 1 * File::HeaderSize ) + ( 1 * FileHalfSize ) );
    EXPECT_EQ( block.Header().FirstDirectory(), File1Dir );
    EXPECT_EQ( block.Header().FirstFileID(), File1ID );

    Block block2;
    modified = block2.Insert( &block, file3, inserted, overflow, 1 );
    EXPECT_TRUE( modified );
    EXPECT_TRUE( inserted );
    EXPECT_FALSE( overflow );

    EXPECT_EQ( block2.Header().UsedSpace(), ( 2 * File::HeaderSize ) + ( 2 * FileHalfSize ) );
    EXPECT_EQ( block2.Header().FirstDirectory(), File1Dir );
    EXPECT_EQ( block2.Header().FirstFileID(), File1ID );

    Block block3;
    modified = block3.Insert( &block2, file2, inserted, overflow, 2 );
    EXPECT_TRUE( modified );
    EXPECT_TRUE( inserted );
    EXPECT_TRUE( overflow );

    EXPECT_EQ( block3.Header().UsedSpace(), ( 2 * File::HeaderSize ) + ( 2 * FileHalfSize ) );
    EXPECT_EQ( block3.Header().FirstDirectory(), File1Dir );
    EXPECT_EQ( block3.Header().FirstFileID(), File1ID );

    // block3 would be committed to storage here
    block3.Wipe();
    block3.ProcessOverflow( block2, 3 );
    EXPECT_EQ( block3.Header().UsedSpace(), ( 1 * File::HeaderSize ) + ( 1 * FileHalfSize ) );
    EXPECT_EQ( block3.Header().FirstDirectory(), File3Dir );
    EXPECT_EQ( block3.Header().FirstFileID(), File3ID );

}

HJ_DEATH_TEST_F( TestBlock, TestOperateOnInvalidBlock )
{
    // Create new block
    // Insert fileB1
    // Corrupt the block
    // Create new new block
    // Try to insert file1
    // Check that it fails
    using namespace BlockTester;
    using namespace HamJet::DataAccess;
    File fileB1( FileB1Dir, FileB1ID, FileB1Size, MockFileB1Data );
    File file1( File1Dir, File1ID, File1Size, MockFile1Data );

    Block block;
    bool overflow;
    bool inserted;
    bool modified = block.Insert( nullptr, fileB1, inserted, overflow, 1 );
    EXPECT_TRUE( modified );
    EXPECT_TRUE( inserted );
    EXPECT_FALSE( overflow );

    EXPECT_EQ( block.Header().UsedSpace(), ( 1 * File::HeaderSize ) + FileB1Size );

    ASSERT_HJ_DEBUG_ASSERTS(
        {
            // Mess with the data
            // Call DataOut to force the block to fix its crc
            // Modify the data
            // Validate false
            block.DataOut();
            block.DataIn()[7] = 0x42;
            bool valid = block.Validate();
            EXPECT_FALSE( valid );

            Block newBlock;
            modified = newBlock.Insert( &block, file1, inserted, overflow, 2 );
            EXPECT_FALSE( modified );
            EXPECT_FALSE( inserted );
            EXPECT_FALSE( overflow );

            bool deleted = newBlock.Delete( block, fileB1, 3 );
            EXPECT_FALSE( deleted );
        } );

}

TEST_F( TestBlock, TestInsertInMiddle )
{
    // Create a new block
    // Insert file1
    // Create a new block
    // Insert fileA2
    // Create a new block
    // Insert file2
    // Check that they all succeeded
    using namespace BlockTester;
    using namespace HamJet::DataAccess;

    File file1( File1Dir, File1ID, File1Size, MockFile1Data );
    File fileA2( FileA2Dir, FileA2ID, FileA2Size, MockFileA2Data );
    File file2( File2Dir, File2ID, File2Size, MockFile2Data );

    Block block;
    bool overflow;
    bool inserted;
    bool modified = block.Insert( nullptr, file1, inserted, overflow, 1 );
    EXPECT_TRUE( modified );
    EXPECT_TRUE( inserted );
    EXPECT_FALSE( overflow );

    EXPECT_EQ( block.Header().UsedSpace(), ( 1 * File::HeaderSize ) + File1Size );

    Block block2;
    modified = block2.Insert( &block, fileA2, inserted, overflow, 2 );
    EXPECT_TRUE( modified );
    EXPECT_TRUE( inserted );
    EXPECT_FALSE( overflow );

    Block block3;
    modified = block3.Insert( &block2, file2, inserted, overflow, 3 );
    EXPECT_TRUE( modified );
    EXPECT_TRUE( inserted );
    EXPECT_FALSE( overflow );
}

TEST_F( TestBlock, TestInsertOverwriteTooLarge )
{
    // Create a new block
    // Insert file1
    // Create a new block
    // Insert file2
    // Create a new block
    // Insert fileA2
    // Create a new block
    // Modify file2 size to be a whole block.
    // Insert file2 (overwrite)
    // Test Insert fails (file2 in new block)
    // Wipe the block and insert again
    // Test that the overflow must go into another block
    // Test overflow properly processed in the new block
    using namespace BlockTester;
    using namespace HamJet::DataAccess;

    File file1( File1Dir, File1ID, File1Size, MockFile1Data );
    File file2( File2Dir, File2ID, File2Size, MockFile2Data );
    File fileA2( FileA2Dir, FileA2ID, FileA2Size, MockFileA2Data );

    Block block;
    bool overflow;
    bool inserted;
    bool modified = block.Insert( nullptr, file1, inserted, overflow, 1 );
    EXPECT_TRUE( modified );
    EXPECT_TRUE( inserted );
    EXPECT_FALSE( overflow );

    EXPECT_EQ( block.Header().UsedSpace(), ( 1 * File::HeaderSize ) + File1Size );

    Block block2;
    modified = block2.Insert( &block, file2, inserted, overflow, 2 );
    EXPECT_TRUE( modified );
    EXPECT_TRUE( inserted );
    EXPECT_FALSE( overflow );

    Block block3;
    modified = block3.Insert( &block2, fileA2, inserted, overflow, 3 );
    EXPECT_TRUE( modified );
    EXPECT_TRUE( inserted );
    EXPECT_FALSE( overflow );

    File file2Mod( File2Dir, File2ID, FileMassiveSize, MockFileMassiveData );

    Block block4;
    modified = block4.Insert( &block3, file2Mod, inserted, overflow, 4 );
    EXPECT_TRUE( modified );
    EXPECT_FALSE( inserted );
    EXPECT_TRUE( overflow );

    // block4 would be committed to storage here
    block4.Wipe();
    modified = block4.Insert( nullptr, file2Mod, inserted, overflow, 5 );
    EXPECT_TRUE( modified );
    EXPECT_TRUE( inserted );
    EXPECT_FALSE( overflow );

    // The file is so large that it needs a whole block to itself
    // The overflow will need to go into its own block!
    bool overflowHandled = block4.ProcessOverflow( block3, 5 );
    EXPECT_FALSE( overflowHandled );
    // block4 would be committed to storage here
    block4.Wipe();
    overflowHandled = block4.ProcessOverflow( block3, 6 );
    EXPECT_TRUE( overflowHandled );

}

TEST_F( TestBlock, TestDeleteFile )
{
    // Load a block from memory
    // Check that the files we expect to exist do exist
    // Delete file1
    // Check that file1 no longer exists and that the used space is updated
    using namespace BlockTester;
    using namespace HamJet::DataAccess;
    // Construct our block with a few files in it
    uint8_t temp[BlockHeader::BlockSize];
    CopyFromMockMemory( temp, HamJet::DataAccess::Bitset::AddressEnd, BlockHeader::BlockSize );
    File file1( File1Dir, File1ID, File1Size, MockFile1Data );
    ManuallyInsertFileIntoBlock( temp, reinterpret_cast< uint8_t* >( &file1.Header() ), file1.Data(), 0 );
    UpdateDataCRC( temp + 0xE );
    SetHeaderDetails( temp, File1Dir, File1ID, ( File::HeaderSize + File1Size ) );

    // Load the block header
    BlockHeaderData data;
    CopyFromMockMemory( reinterpret_cast< uint8_t* >( &data ), BlockHeader::HeaderAddress( 0 ), BlockHeader::HeaderSize );
    auto header = BlockHeader::FromData( 0, data );
    ASSERT_TRUE( header.has_value() );

    Block block( header.value() );

    CopyFrom( temp, block.DataIn(), block.DataAddress(), block.DataSize() );
    bool valid = block.Validate();
    EXPECT_TRUE( valid );

    bool file1Exists = block.FileExists( file1 );
    EXPECT_TRUE( file1Exists );

    File file2( File2Dir, File2ID, File2Size, MockFile2Data );
    bool file2Exists = block.FileExists( file2 );
    EXPECT_FALSE( file2Exists );

    // Reload with 2 files
    ManuallyInsertFileIntoBlock( temp, reinterpret_cast< uint8_t* >( &file2.Header() ), file2.Data(), File::HeaderSize + File1Size );
    UpdateDataCRC( temp + 0xE );
    SetHeaderDetails( temp, File1Dir, File1ID, ( 2 * File::HeaderSize + File1Size + File2Size ) );

    BlockHeaderData data2;
    CopyFrom( temp, reinterpret_cast< uint8_t* >( &data2 ), BlockHeader::HeaderAddress( 0 ), BlockHeader::HeaderSize );
    auto header2 = BlockHeader::FromData( 0, data2 );
    ASSERT_TRUE( header2.has_value() );

    Block block2( header2.value() );

    CopyFrom( temp, block2.DataIn(), block2.DataAddress(), block2.DataSize() );
    valid = block2.Validate();
    EXPECT_TRUE( valid );

    file1Exists = block2.FileExists( file1 );
    EXPECT_TRUE( file1Exists );
    file2Exists = block2.FileExists( file2 );
    EXPECT_TRUE( file2Exists );

    // Now delete file1, the block should now just have file2 in it
    Block newBlock;
    bool blockSurvived = newBlock.Delete( block2, file1, 1 );
    EXPECT_TRUE( blockSurvived );

    file1Exists = newBlock.FileExists( file1 );
    EXPECT_FALSE( file1Exists );
    file2Exists = newBlock.FileExists( file2 );
    EXPECT_TRUE( file2Exists );

    EXPECT_EQ( newBlock.Header().UsedSpace(), File::HeaderSize + File2Size );
}

TEST_F( TestBlock, TestDeleteDirectory )
{
    // Create a new block
    // Insert a bunch of files
    // Delete files from directory A (1)
    // Check all directory A files don't exist but the rest do
    using namespace BlockTester;
    using namespace HamJet::DataAccess;

    // Make files
    File file1( File1Dir, File1ID, File1Size, MockFile1Data );
    File file2( File1Dir, File2ID, File2Size, MockFile2Data );
    File fileA1( FileA1Dir, FileA1ID, FileA1Size, MockFileA1Data );
    File fileA2( FileA1Dir, FileA2ID, FileA2Size, MockFileA2Data );
    File fileB1( FileB1Dir, FileB1ID, FileB1Size, MockFileB1Data );

    // Construct our block with a few files in it
    uint8_t temp[BlockHeader::BlockSize];
    CopyFromMockMemory( temp, HamJet::DataAccess::Bitset::AddressEnd, BlockHeader::BlockSize );
    ManuallyInsertFileIntoBlock( temp, reinterpret_cast< uint8_t* >( &file1.Header() ), file1.Data(), 0 );
    ManuallyInsertFileIntoBlock( temp, reinterpret_cast< uint8_t* >( &file2.Header() ), file2.Data(), File::HeaderSize + File1Size );
    ManuallyInsertFileIntoBlock( temp, reinterpret_cast< uint8_t* >( &fileA1.Header() ), fileA1.Data(), 2 * File::HeaderSize + File1Size + File2Size );
    ManuallyInsertFileIntoBlock( temp, reinterpret_cast< uint8_t* >( &fileA2.Header() ), fileA2.Data(), 3 * File::HeaderSize + File1Size + File2Size + FileA1Size );
    ManuallyInsertFileIntoBlock( temp, reinterpret_cast< uint8_t* >( &fileB1.Header() ), fileB1.Data(), 4 * File::HeaderSize + File1Size + File2Size + FileA1Size + FileA2Size );

    UpdateDataCRC( temp + 0xE );
    SetHeaderDetails( temp, File1Dir, File1ID, ( 5 * File::HeaderSize + File1Size + File2Size + FileA1Size + FileA2Size + FileB1Size ) );

    // Make block header
    BlockHeaderData data;
    CopyFrom( temp, reinterpret_cast< uint8_t* >( &data ), BlockHeader::HeaderAddress(0), BlockHeader::HeaderSize );
    auto header = BlockHeader::FromData( 0, data );
    ASSERT_TRUE( header.has_value() );

    // Make block
    Block block( header.value() );

    CopyFrom( temp, block.DataIn(), block.DataAddress(), block.DataSize() );
    bool valid = block.Validate();
    EXPECT_TRUE( valid );

    // Check they all exist
    EXPECT_TRUE( block.FileExists( file1 ) );
    EXPECT_TRUE( block.FileExists( file2 ) );
    EXPECT_TRUE( block.FileExists( fileA1 ) );
    EXPECT_TRUE( block.FileExists( fileA2 ) );
    EXPECT_TRUE( block.FileExists( fileB1 ) );

    // Delete FileA1Dir
    Block newBlock;
    bool success = newBlock.Delete( block, FileA1Dir, 1 );

    // Check fileA1 and fileA2 have been removed, but not the rest
    EXPECT_TRUE( success );
    EXPECT_TRUE( newBlock.FileExists( file1 ) );
    EXPECT_TRUE( newBlock.FileExists( file2 ) );
    EXPECT_FALSE( newBlock.FileExists( fileA1 ) );
    EXPECT_FALSE( newBlock.FileExists( fileA2 ) );
    EXPECT_TRUE( newBlock.FileExists( fileB1 ) );
}

TEST_F( TestBlock, TestDeleteClearsWholeBlock )
{
    // Load a block from memory
    // Delete file1 (the only file in the block)
    // Check that Delete returns false
    // Check that file1 does not exist in the new block
    // Check that the used space of the new block is 0
    using namespace BlockTester;
    using namespace HamJet::DataAccess;

    // Load the block header
    BlockHeaderData data;
    CopyFromMockMemory( reinterpret_cast< uint8_t* >( &data ), BlockHeader::HeaderAddress( 0 ), BlockHeader::HeaderSize );
    auto header = BlockHeader::FromData( 0, data );
    ASSERT_TRUE( header.has_value() );

    Block block( header.value() );

    CopyFromMockMemory( block.DataIn(), block.DataAddress(), block.DataSize() );
    bool valid = block.Validate();
    EXPECT_TRUE( valid );

    uint8_t file1Data[File1Size];
    File file1( File1Dir, File1ID, File1Size, file1Data );

    bool file1Exists = block.FileExists( file1 );
    EXPECT_TRUE( file1Exists );

    Block newBlock;
    bool success = newBlock.Delete( block, file1, 1 );
    EXPECT_TRUE( success );

    file1Exists = newBlock.FileExists( file1 );
    EXPECT_FALSE( file1Exists );

    EXPECT_EQ( newBlock.Header().UsedSpace(), 0 );

}