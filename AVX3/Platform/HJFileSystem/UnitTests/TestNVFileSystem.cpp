/// Test for NVFileSystem
///

// Includes

#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJHAL/Dummies/MockNVDriver.h"
#include "HJHAL/Dummies/MockuPDriver.h"
#include "HJFileSystem/Extensions/NVFileSystem.h"
#include "HamRTime/ErrorNo.h"

using namespace HamJet::Drivers;


// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace NVFileSystemTester
{
    HamJet::Drivers::MockNVDriver mockDriver;
    HamJet::RTE::Diagnostics::IntervalDiagnostic fileSaveTimeDiagnostic( nullptr );
    static HamJet::DataAccess::NVFileSystem fileSystem(&mockDriver, fileSaveTimeDiagnostic );

    const uint8_t fileData1[] = { 'H', 'e', 'l', 'l', 'o', ' ', 'W', 'o', 'r', 'l', 'd', '\0' };
    const uint8_t fileData2[] = { 'G', 'o', 'o', 'd', 'B', 'y', 'e', ' ', 'W', 'o', 'r', 'l', 'd', '\0' };

    static uint8_t fileBuffer1[sizeof(fileData1)] = {};
    static uint8_t fileBuffer2[sizeof(fileData2)] = {};

    static uint32_t fileLength;

    // Max filedata a single block can hold = 512B - 18B (Block Header + CRC) - 10B (File Header)
    const uint16_t maxDataSize = 484;

    const uint8_t fileMaxData[maxDataSize] = {
        'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd',
        'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd',
        'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd',
        'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd',
        'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd',
        'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd',
        'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd',
        'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd',
        'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd',
        'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd',
        'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd',
        'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd',
        'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd',
        'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd',
        'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd',
        'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd',
        'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd',
        'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd',
        'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l', 'o', 'W', 'o', 'r', 'l', 'd', 'H', 'e', 'l', 'l' };

    // File Max Buffer required to hold the Max File Data upon a READ operation
    static uint8_t fileMaxBuffer[maxDataSize] = {};
}

class TestNVFileSystem : public testing::Test
{
};

// PENDING
// Currently, the ordering of the test-cases below is crucial
// By default google test runs the tests in the order they are defined,
// however dependencies between test cases is seen as bad practice, and google even provide
// a "--gtest_shuffle" flag to force the tests to run in a random order to catch dependencies.
// If we ever start using that, we will need to refactor these tests.

HJ_CONTAINS_DEATH( TestNVFileSystem );

// Create a New File and verify the ErrorNo
TEST_F( TestNVFileSystem, TestCreateFile )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorOK);
}

// If file exists, Read from file
TEST_F( TestNVFileSystem, TestReadFile )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;

    EXPECT_TRUE(fileSystem.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID1));

    testErrorNo = fileSystem.ReadFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileBuffer1, &fileLength);
    EXPECT_EQ(testErrorNo, ErrorOK);
    EXPECT_EQ(fileLength, sizeof(fileData1));

    // Compare the fileData
    for (uint8_t i = 0; i < sizeof(fileData1); i++)
    {
        EXPECT_EQ(fileData1[i], fileBuffer1[i]);
    }
}

// If file exists, Write to the file (and then Read it back)
TEST_F( TestNVFileSystem, TestWriteFile )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;

    EXPECT_TRUE(fileSystem.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID1));

    testErrorNo = fileSystem.WriteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData2), fileData2);
    EXPECT_EQ(testErrorNo, ErrorOK);

    testErrorNo = fileSystem.ReadFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData2), fileBuffer2, &fileLength);
    EXPECT_EQ(testErrorNo, ErrorOK);
    EXPECT_EQ(fileLength, sizeof(fileData2));

    for (uint8_t i = 0; i < sizeof(fileData2); i++)
    {
        EXPECT_EQ(fileData2[i], fileBuffer2[i]);
    }
}

// If file exists, Delete the existing file
TEST_F( TestNVFileSystem, TestDeleteFile )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;

    EXPECT_TRUE(fileSystem.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID1));

    testErrorNo = fileSystem.DeleteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1);
    EXPECT_EQ(testErrorNo, ErrorOK);
}

// If file exists, Delete the existing file
TEST_F( TestNVFileSystem, TestIterateDirectory )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint8_t testDirID2 = 0x2;
    const uint8_t testDirID3 = 0x3;

    const uint32_t testFileID1 = 0x1234;
    const uint32_t testFileID2 = 0x5678;
    const uint32_t testFileID3 = 0x9ABC;

    // Create some files in different directories
    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID2, sizeof(fileData2), fileData2);
    EXPECT_EQ(testErrorNo, ErrorOK);

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID2, (File::FileID)testFileID1, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    // Bung a big one in to test the case where a directory spans more than one block
    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID2, (File::FileID)testFileID2, sizeof(fileMaxData), fileMaxData);
    EXPECT_EQ(testErrorNo, ErrorOK);

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID2, (File::FileID)testFileID3, sizeof(fileData2), fileData2);
    EXPECT_EQ(testErrorNo, ErrorOK);

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID3, (File::FileID)testFileID3, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    // Check they all exist
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID1, (File::FileID) testFileID1), true );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID1, (File::FileID) testFileID2), true );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID2, (File::FileID) testFileID1), true );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID2, (File::FileID) testFileID2), true );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID2, (File::FileID) testFileID3), true );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID3, (File::FileID) testFileID3), true );

    ////////////////////////////////////////////////////
    // Actual testing starts here

    // Attempt to iterate over directory 1
    uint8_t data[maxDataSize];
    ErrorNo status;
    File::FileID nextFileID = File::FileID::None;
    status = fileSystem.ReadNextFile((File::DirectoryID) testDirID1, nextFileID, nextFileID, maxDataSize, &data);
    EXPECT_EQ(status, ErrorOK);
    EXPECT_EQ((uint32_t) nextFileID, testFileID1);
    for (uint32_t i = 0; i < sizeof(fileData1); i++)
    {
        EXPECT_EQ(fileData1[i], data[i]);
    }
    status = fileSystem.ReadNextFile((File::DirectoryID) testDirID1, nextFileID, nextFileID, maxDataSize, &data);
    EXPECT_EQ(status, ErrorOK);
    EXPECT_EQ((uint32_t) nextFileID, testFileID2);
    for (uint32_t i = 0; i < sizeof(fileData2); i++)
    {
        EXPECT_EQ(fileData2[i], data[i]);
    }
    status = fileSystem.ReadNextFile((File::DirectoryID) testDirID1, nextFileID, nextFileID, maxDataSize, &data);
    EXPECT_EQ(status, ErrorNoEntry);

    // Attempt to iterate over directory 2
    nextFileID = File::FileID::None;
    status = fileSystem.ReadNextFile((File::DirectoryID) testDirID2, nextFileID, nextFileID, maxDataSize, &data);
    EXPECT_EQ(status, ErrorOK);
    EXPECT_EQ((uint32_t) nextFileID, testFileID1);
    for (uint32_t i = 0; i < sizeof(fileData1); i++)
    {
        EXPECT_EQ(fileData1[i], data[i]);
    }
    status = fileSystem.ReadNextFile((File::DirectoryID) testDirID2, nextFileID, nextFileID, maxDataSize, &data);
    EXPECT_EQ(status, ErrorOK);
    EXPECT_EQ((uint32_t) nextFileID, testFileID2);
    uint32_t size = sizeof(fileMaxData);
    (void) size;
    for (uint32_t i = 0; i < sizeof(fileMaxData); i++)
    {
        EXPECT_EQ(fileMaxData[i], data[i]);
    }
    status = fileSystem.ReadNextFile((File::DirectoryID) testDirID2, nextFileID, nextFileID, maxDataSize, &data);
    EXPECT_EQ(status, ErrorOK);
    EXPECT_EQ((uint32_t) nextFileID, testFileID3);
    for (uint32_t i = 0; i < sizeof(fileData2); i++)
    {
        EXPECT_EQ(fileData2[i], data[i]);
    }
    status = fileSystem.ReadNextFile((File::DirectoryID) testDirID2, nextFileID, nextFileID, maxDataSize, &data);
    EXPECT_EQ(status, ErrorNoEntry);

    // Attempt to iterate over directory 3
    nextFileID = File::FileID::None;
    status = fileSystem.ReadNextFile((File::DirectoryID) testDirID3, nextFileID, nextFileID, maxDataSize, &data);
    EXPECT_EQ(status, ErrorOK);
    EXPECT_EQ((uint32_t) nextFileID, testFileID3);
    for (uint32_t i = 0; i < sizeof(fileData1); i++)
    {
        EXPECT_EQ(fileData1[i], data[i]);
    }
    status = fileSystem.ReadNextFile((File::DirectoryID) testDirID3, nextFileID, nextFileID, maxDataSize, &data);
    EXPECT_EQ(status, ErrorNoEntry);

    // Actual testing ends here
    ////////////////////////////////////////////////////

    // Tidy up
    status = fileSystem.EraseDirectory((File::DirectoryID)testDirID1);
    EXPECT_EQ( status, ErrorOK );
    status = fileSystem.EraseDirectory((File::DirectoryID)testDirID2);
    EXPECT_EQ( status, ErrorOK );
    status = fileSystem.EraseDirectory((File::DirectoryID)testDirID3);
    EXPECT_EQ( status, ErrorOK );
    // Check that all the files we added have been removed
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID1, (File::FileID) testFileID1), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID1, (File::FileID) testFileID2), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID2, (File::FileID) testFileID1), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID2, (File::FileID) testFileID2), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID2, (File::FileID) testFileID3), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID3, (File::FileID) testFileID3), false );
}

// If directory exists, Delete the existing directory
TEST_F( TestNVFileSystem, TestEraseDirectory )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint8_t testDirID2 = 0x2;
    const uint8_t testDirID3 = 0x3;

    const uint32_t testFileID1 = 0x1234;
    const uint32_t testFileID2 = 0x5678;
    const uint32_t testFileID3 = 0x9ABC;

    // Create some files in different directories
    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID2, sizeof(fileData2), fileData2);
    EXPECT_EQ(testErrorNo, ErrorOK);

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID2, (File::FileID)testFileID1, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    // Bung a big one in to test the case where a directory spans more than one block
    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID2, (File::FileID)testFileID2, sizeof(fileMaxData), fileMaxData);
    EXPECT_EQ(testErrorNo, ErrorOK);

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID2, (File::FileID)testFileID3, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID3, (File::FileID)testFileID3, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    // Check they all exist
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID1, (File::FileID) testFileID1), true );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID1, (File::FileID) testFileID2), true );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID2, (File::FileID) testFileID1), true );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID2, (File::FileID) testFileID2), true );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID2, (File::FileID) testFileID3), true );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID3, (File::FileID) testFileID3), true );

    // Remove directory 2
    testErrorNo = fileSystem.EraseDirectory((File::DirectoryID)testDirID2);
    EXPECT_EQ( testErrorNo, ErrorOK );
    // Check that the direectory 2 files have been removed, but not the others
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID1, (File::FileID) testFileID1), true );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID1, (File::FileID) testFileID2), true );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID2, (File::FileID) testFileID1), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID2, (File::FileID) testFileID2), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID2, (File::FileID) testFileID3), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID3, (File::FileID) testFileID3), true );

    // Remove directory 1
    testErrorNo = fileSystem.EraseDirectory((File::DirectoryID)testDirID1);
    EXPECT_EQ( testErrorNo, ErrorOK );
    // Check that the direectory 1 and 2 files have been removed, but not the others
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID1, (File::FileID) testFileID1), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID1, (File::FileID) testFileID2), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID2, (File::FileID) testFileID1), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID2, (File::FileID) testFileID2), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID2, (File::FileID) testFileID3), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID3, (File::FileID) testFileID3), true );

    // Remove directory 3
    testErrorNo = fileSystem.EraseDirectory((File::DirectoryID)testDirID3);
    EXPECT_EQ( testErrorNo, ErrorOK );
    // Check that all the files we added have been removed
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID1, (File::FileID) testFileID1), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID1, (File::FileID) testFileID2), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID2, (File::FileID) testFileID1), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID2, (File::FileID) testFileID2), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID2, (File::FileID) testFileID3), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID3, (File::FileID) testFileID3), false );

    // Remove directory 3 AGAIN - should still say 'ErrorOK'
    testErrorNo = fileSystem.EraseDirectory( (File::DirectoryID)testDirID3 );
    EXPECT_EQ( testErrorNo, ErrorOK );
}

// Try deleting the root directory
TEST_F( TestNVFileSystem, TestEraseRootDirectory )
{

    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;

    const uint32_t testFileID1 = 0x1234;
    const uint32_t testFileID2 = 0x5678;

    // Create some files in different directories
    testErrorNo = fileSystem.CreateFile(File::DirectoryID::Root, (File::FileID)testFileID1, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorOK);
    testErrorNo = fileSystem.CreateFile(File::DirectoryID::Root, (File::FileID)testFileID2, sizeof(fileData2), fileData2);
    EXPECT_EQ(testErrorNo, ErrorOK);
    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    // Check they all exist as expected
    EXPECT_EQ( fileSystem.FileExists(File::DirectoryID::Root, (File::FileID) testFileID1), true );
    EXPECT_EQ( fileSystem.FileExists(File::DirectoryID::Root, (File::FileID) testFileID2), true );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID1, (File::FileID) testFileID1), true );

    fileSystem.EraseDirectory(File::DirectoryID::Root);

    EXPECT_EQ( fileSystem.FileExists(File::DirectoryID::Root, (File::FileID) testFileID1), false );
    EXPECT_EQ( fileSystem.FileExists(File::DirectoryID::Root, (File::FileID) testFileID2), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID1, (File::FileID) testFileID1), true );

    fileSystem.EraseDirectory((File::DirectoryID)testDirID1);
    EXPECT_EQ( fileSystem.FileExists(File::DirectoryID::Root, (File::FileID) testFileID1), false );
    EXPECT_EQ( fileSystem.FileExists(File::DirectoryID::Root, (File::FileID) testFileID2), false );
    EXPECT_EQ( fileSystem.FileExists((File::DirectoryID) testDirID1, (File::FileID) testFileID1), false );
}

TEST_F( TestNVFileSystem, TestOverflow_Middle )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID = 0x1;
    const uint32_t testFileID1 = 0x1;
    const uint32_t testFileID2 = 0x2;
    const uint32_t testFileID3 = 0x3;

    // Block capacity is 484 file 1 & 3 will fit in a single block, but not file 1 & 2
    const uint32_t fileLength1 = 400;
    const uint32_t fileLength2 = 100;
    const uint32_t fileLength3 = 50;

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID, (File::FileID)testFileID1, fileLength1, fileMaxData);
    EXPECT_EQ(testErrorNo, ErrorOK);
    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID, (File::FileID)testFileID3, fileLength3, fileMaxData);
    EXPECT_EQ(testErrorNo, ErrorOK);
    // Inserting file 2 will cause overflow. File 2 will be put in a new block, along with file 3
    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID, (File::FileID)testFileID2, fileLength2, fileMaxData);
    EXPECT_EQ(testErrorNo, ErrorOK);

    EXPECT_EQ( fileSystem.FileExists( (File::DirectoryID)testDirID, (File::FileID)testFileID1 ), true );
    EXPECT_EQ( fileSystem.FileExists( (File::DirectoryID)testDirID, (File::FileID)testFileID2 ), true );
    EXPECT_EQ( fileSystem.FileExists( (File::DirectoryID)testDirID, (File::FileID)testFileID3 ), true );

    // Tidy up
    testErrorNo = fileSystem.EraseDirectory( (File::DirectoryID)testDirID );
    EXPECT_EQ(testErrorNo, ErrorOK);
}

TEST_F( TestNVFileSystem, TestOverflow_End )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID = 0x1;
    const uint32_t testFileID1 = 0x1;
    const uint32_t testFileID2 = 0x2;
    const uint32_t testFileID3 = 0x3;

    // Block capacity is 484 file 1 & 3 will fit in a single block, but not file 1 & 2
    const uint32_t fileLength1 = 400;
    const uint32_t fileLength2 = 50;
    const uint32_t fileLength3 = 50;

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID, (File::FileID)testFileID1, fileLength1, fileMaxData);
    EXPECT_EQ(testErrorNo, ErrorOK);
    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID, (File::FileID)testFileID3, fileLength3, fileMaxData);
    EXPECT_EQ(testErrorNo, ErrorOK);
    // Inserting file 2 will cause overflow. File 2 will be put in the existing block, and file 3 in a new block
    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID, (File::FileID)testFileID2, fileLength2, fileMaxData);
    EXPECT_EQ(testErrorNo, ErrorOK);

    EXPECT_EQ( fileSystem.FileExists( (File::DirectoryID)testDirID, (File::FileID)testFileID1 ), true );
    EXPECT_EQ( fileSystem.FileExists( (File::DirectoryID)testDirID, (File::FileID)testFileID2 ), true );
    EXPECT_EQ( fileSystem.FileExists( (File::DirectoryID)testDirID, (File::FileID)testFileID3 ), true );

    // Tidy up
    testErrorNo = fileSystem.EraseDirectory( (File::DirectoryID)testDirID );
    EXPECT_EQ(testErrorNo, ErrorOK);
}

// Create a New File, whose size is larger than a block(512Bytes)
TEST_F( TestNVFileSystem, TestCreate_MaxFileSize )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;

    // Max filedata a single block can hold = 512B - 18B (Block Header + CRC) - 10B (File Header)
    // 514 > Block Size (512) > Max Data Supported (484)
    uint16_t fileSize = 514;

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, fileSize, fileData1);
    EXPECT_EQ(testErrorNo, ErrorNotSupported);

    // Boundary Condition
    fileSize = 486;
    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, fileSize, fileData1);
    EXPECT_EQ(testErrorNo, ErrorNotSupported);

    // Since, file was NOT created here, NO need of the delete function.
}

// Create a New File, whose size is 0 and dataptr is nullptr
TEST_F( TestNVFileSystem, TestCreate_FileSizeZeroDataPtrNull )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;
    const uint16_t fileSize = 0;

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, fileSize, nullptr);
    EXPECT_EQ(testErrorNo, ErrorOK);

    // Clean-up Code
    // File created successfully, hence we need to delete before moving on to the next test case
    testErrorNo = fileSystem.DeleteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    EXPECT_FALSE( fileSystem.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID1) );
}

// Create a New File, whose size is Non-Zero and dataptr is nullptr
TEST_F( TestNVFileSystem, TestCreate_FileSizeNonZeroDataPtrNull )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;
    const uint16_t fileSize = 300;

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, fileSize, nullptr);
    EXPECT_EQ(testErrorNo, ErrorOK);

    // Clean-up Code
    // File created successfully, hence we need to delete before moving on to the next test case
    testErrorNo = fileSystem.DeleteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    EXPECT_FALSE( fileSystem.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID1) );
}

// Create a New File and try recreating the same file
TEST_F( TestNVFileSystem, TestCreate_RecreateSameFile )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData2), fileData2);
    EXPECT_EQ(testErrorNo, ErrorExists);

    // Clean-up Code
    // File created successfully, hence we need to delete before moving on to the next test case
    testErrorNo = fileSystem.DeleteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    EXPECT_FALSE( fileSystem.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID1) );
}

// Create Files upto the System Limit (252 Blocks Full)
TEST_F( TestNVFileSystem, TestCreate_252BlocksFull )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;

    // 1st 128Bytes of Storage contains Bitsets, Total Block Count = 255.
    // 3 Blocks always required for Copy-On-Write for File Creation/Writing. Hence maxBlockSupported = 255 - 3
    const uint8_t maxBlockSupported = 252;

    // Create 252 Blocks (0 to 251)
    for (uint16_t i = 0; i < maxBlockSupported; i++)
    {
        testErrorNo = fileSystem.CreateFile((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i), maxDataSize, fileMaxData);
        EXPECT_EQ(testErrorNo, ErrorOK);
    }

    uint16_t i = maxBlockSupported;
    testErrorNo = fileSystem.CreateFile((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i), maxDataSize, fileMaxData);
    EXPECT_EQ(testErrorNo, ErrorNoSpace);

    // Cleanup Code : Delete all the files
    for (uint16_t i = 0; i < maxBlockSupported; i++)
    {
        testErrorNo = fileSystem.DeleteFile((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i));
        EXPECT_EQ(testErrorNo, ErrorOK);
    }

    for (uint16_t i = 0; i < maxBlockSupported; i++)
    {
        EXPECT_FALSE( fileSystem.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID1) );
    }
}

// Create a file with the same file id in different directories
TEST_F( TestNVFileSystem, TestCreate_SameFileIdsDiffDirIds )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;
    const uint8_t testDirID2 = 0x2;

    // Create File 1 (with testDirID1 and testFileID1)
    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    // Create File 2 (with testDirID2 and testFileID1)
    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID2, (File::FileID)testFileID1, sizeof(fileData2), fileData2);
    EXPECT_EQ(testErrorNo, ErrorOK);

    // Read File 1
    testErrorNo = fileSystem.ReadFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileBuffer1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    // Compare the fileData
    for (uint8_t i = 0; i < sizeof(fileData1); i++)
    {
        EXPECT_EQ(fileData1[i], fileBuffer1[i]);
    }

    // Read File 2
    testErrorNo = fileSystem.ReadFile((File::DirectoryID)testDirID2, (File::FileID)testFileID1, sizeof(fileData2), fileBuffer2);
    EXPECT_EQ(testErrorNo, ErrorOK);

    // Compare the fileData
    for (uint8_t i = 0; i < sizeof(fileData2); i++)
    {
        EXPECT_EQ(fileData2[i], fileBuffer2[i]);
    }

    // Clean-up Code
    // File created successfully, hence we need to delete before moving on to the next test case
    testErrorNo = fileSystem.DeleteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    EXPECT_FALSE( fileSystem.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID1) );

    testErrorNo = fileSystem.DeleteFile((File::DirectoryID)testDirID2, (File::FileID)testFileID1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    EXPECT_FALSE( fileSystem.FileExists((File::DirectoryID)testDirID2, (File::FileID)testFileID1) );
}

// Read a non-existing file
TEST_F( TestNVFileSystem, TestRead_NonExistingFile )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;

    testErrorNo = fileSystem.ReadFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData2), fileBuffer2);
    EXPECT_EQ(testErrorNo, ErrorNoEntry);

    EXPECT_FALSE( fileSystem.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID1) );
}

// Read file into a non-existing buffer
TEST_F( TestNVFileSystem, TestRead_ValidFileInvalidBuffer )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    testErrorNo = fileSystem.ReadFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), nullptr);
    EXPECT_EQ(testErrorNo, ErrorIllegal);

    testErrorNo = fileSystem.DeleteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    EXPECT_FALSE( fileSystem.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID1) );
}

// Create a new file and Write to a different file(non-existing file)
TEST_F( TestNVFileSystem, TestWrite_NonExistingFile )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;
    const uint8_t testDirID2 = 0xF;
    const uint32_t testFileID2 = UINT32_MAX;

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    testErrorNo = fileSystem.WriteFile((File::DirectoryID)testDirID2, (File::FileID)testFileID1, sizeof(fileData2), fileData2);
    EXPECT_EQ(testErrorNo, ErrorNoEntry);

    testErrorNo = fileSystem.WriteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID2, sizeof(fileData2), fileData2);
    EXPECT_EQ(testErrorNo, ErrorNoEntry);

    // Clean-up Code
    // File created successfully, hence we need to delete before moving on to the next test case
    testErrorNo = fileSystem.DeleteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    EXPECT_FALSE( fileSystem.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID1) );
    EXPECT_FALSE( fileSystem.FileExists((File::DirectoryID)testDirID2, (File::FileID)testFileID1) );
    EXPECT_FALSE( fileSystem.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID2) );
}

// Create a new file and Write to it with size larger than a block(1Block = 512Bytes)
TEST_F( TestNVFileSystem, TestWrite_MaxFileSize )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;

    // Max filedata a single block can hold = 512B - 18B (Block Header + CRC) - 10B (File Header)
    // 514 > Block Size (512) > Max Data Supported (484)
    uint16_t fileSize = 514;

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    testErrorNo = fileSystem.WriteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, fileSize, fileData2);
    EXPECT_EQ(testErrorNo, ErrorNotSupported);

    // Boundary Condition
    fileSize = 486;
    testErrorNo = fileSystem.WriteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, fileSize, fileData2);
    EXPECT_EQ(testErrorNo, ErrorNotSupported);

    // Clean-up Code
    // File created successfully, hence we need to delete before moving on to the next test case
    testErrorNo = fileSystem.DeleteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    EXPECT_FALSE( fileSystem.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID1) );
}

// Create a new file who size is 0 and dataptr is nullptr, write to the file with a valid data and dataptr
TEST_F( TestNVFileSystem, TestWrite_FileSizeZeroDataPtrNull )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;
    const uint16_t fileSize = 0;

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, fileSize, nullptr);
    EXPECT_EQ(testErrorNo, ErrorOK);

    // Write Test - with valid data and dataptr
    testErrorNo = fileSystem.WriteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData2), fileData2);
    EXPECT_EQ(testErrorNo, ErrorOK);

    // Write Test - with 0 filesize and dataptr as nullptr
    testErrorNo = fileSystem.WriteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, fileSize, nullptr);
    EXPECT_EQ(testErrorNo, ErrorOK);

    // Clean-up Code
    // File created successfully, hence we need to delete before moving on to the next test case
    testErrorNo = fileSystem.DeleteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    EXPECT_FALSE( fileSystem.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID1)) ;
}

// Write a file, but force the verification to fail - just once
// We expect that the FileSystem should attempt a retry which will succeed,
// so the file will be written and the return value set to ErrorOK,
// but the device failure count will be incremented and the fault set
//
TEST_F( TestNVFileSystem, TestWrite_VerifyFailOnce )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    HamJet::DataAccess::NVFileSystem newFileSystem( &mockDriver, fileSaveTimeDiagnostic );

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;

    mockDriver.SetVerifyFailCount( 1 );

    testErrorNo = newFileSystem.CreateFile( (File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileData1 );
    EXPECT_EQ( testErrorNo, ErrorOK );
    EXPECT_EQ( newFileSystem.DeviceFailureCount(), 1 );
    EXPECT_EQ( newFileSystem.HasDeviceFault(), true );
    EXPECT_EQ( newFileSystem.Status(), ErrorOK );
}


// Write a file, but force the verification to fail - twice in a row
// This should cause the write to fail, but the FileSystem's Status should remain ErrorOK
//
TEST_F( TestNVFileSystem, TestWrite_VerifyFailTwice )
{
    using HamJet::DataAccess::File;

    // This test uses fresh copies of the FileSystem and MockDriver to avoid
    // polluting the state of other tests.
    HamJet::Drivers::MockNVDriver mockDriver;
    HamJet::RTE::Diagnostics::IntervalDiagnostic fileSaveTimeDiagnostic( nullptr );
    HamJet::DataAccess::NVFileSystem fileSystem( &mockDriver, fileSaveTimeDiagnostic );

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    uint32_t testFileID = 0x1234;

    mockDriver.SetVerifyFailCount( 2 );

    testErrorNo = fileSystem.CreateFile( (File::DirectoryID)testDirID1, (File::FileID)testFileID++, sizeof(NVFileSystemTester::fileData1), NVFileSystemTester::fileData1 );
    EXPECT_EQ( testErrorNo, ErrorDevice );
    EXPECT_EQ( fileSystem.DeviceFailureCount(), 2 );
    EXPECT_EQ( fileSystem.HasDeviceFault(), true );
    EXPECT_EQ( fileSystem.Status(), ErrorOK );

    // Even if subsequent writes succeed, we still expect HasDeviceFault to latch to true
    testErrorNo = fileSystem.CreateFile( (File::DirectoryID)testDirID1, (File::FileID)testFileID++, sizeof(NVFileSystemTester::fileData1), NVFileSystemTester::fileData1 );
    EXPECT_EQ( testErrorNo, ErrorOK );
    testErrorNo = fileSystem.CreateFile( (File::DirectoryID)testDirID1, (File::FileID)testFileID++, sizeof(NVFileSystemTester::fileData1), NVFileSystemTester::fileData1 );
    EXPECT_EQ( testErrorNo, ErrorOK );
    testErrorNo = fileSystem.CreateFile( (File::DirectoryID)testDirID1, (File::FileID)testFileID++, sizeof(NVFileSystemTester::fileData1), NVFileSystemTester::fileData1 );
    EXPECT_EQ( testErrorNo, ErrorOK );
    testErrorNo = fileSystem.CreateFile( (File::DirectoryID)testDirID1, (File::FileID)testFileID++, sizeof(NVFileSystemTester::fileData1), NVFileSystemTester::fileData1 );
    EXPECT_EQ( testErrorNo, ErrorOK );
    EXPECT_EQ( fileSystem.DeviceFailureCount(), 2 );
    EXPECT_EQ( fileSystem.HasDeviceFault(), true );
    EXPECT_EQ( fileSystem.Status(), ErrorOK );
}


// Write a file, but force the verification to fail continuously
// This should cause writes to fail, and eventually the FileSystem's Status should become ErrorDevice
//
TEST_F( TestNVFileSystem, TestWrite_VerifyFailContinuously )
{
    using HamJet::DataAccess::File;

    // This test uses fresh copies of the FileSystem and MockDriver to avoid
    // polluting the state of other tests.
    HamJet::Drivers::MockNVDriver mockDriver;
    HamJet::RTE::Diagnostics::IntervalDiagnostic fileSaveTimeDiagnostic( nullptr );
    HamJet::DataAccess::NVFileSystem fileSystem( &mockDriver, fileSaveTimeDiagnostic );

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;

    mockDriver.SetVerifyFailCount( UINT32_MAX );

    // The FileSystem sets its status to ErrorDevice after 3 device errors in a row
    // In the case of a failure to verify, each call to CreateFile will cause 2 device errors
    // So we need to try and write a file twice to trigger the failure

    testErrorNo = fileSystem.CreateFile( (File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(NVFileSystemTester::fileData1), NVFileSystemTester::fileData1 );
    EXPECT_EQ( testErrorNo, ErrorDevice );
    EXPECT_EQ( fileSystem.DeviceFailureCount(), 2 );
    EXPECT_EQ( fileSystem.HasDeviceFault(), true );
    EXPECT_EQ( fileSystem.Status(), ErrorOK );

    testErrorNo = fileSystem.CreateFile( (File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(NVFileSystemTester::fileData1), NVFileSystemTester::fileData1 );
    EXPECT_EQ( testErrorNo, ErrorDevice );
    EXPECT_EQ( fileSystem.DeviceFailureCount(), 4 );
    EXPECT_EQ( fileSystem.HasDeviceFault(), true );
    EXPECT_EQ( fileSystem.Status(), ErrorDevice );
}


// Create a new file and Delete a different file(non-existing file)
TEST_F( TestNVFileSystem, TestDelete_NonExistingFile )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;
    const uint8_t testDirID2 = 0xF;
    const uint32_t testFileID2 = UINT32_MAX;

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    testErrorNo = fileSystem.DeleteFile((File::DirectoryID)testDirID2, (File::FileID)testFileID1);
    EXPECT_EQ(testErrorNo, ErrorNoEntry);

    testErrorNo = fileSystem.DeleteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID2);
    EXPECT_EQ(testErrorNo, ErrorNoEntry);

    // Clean-up Code
    // File created successfully, hence we need to delete before moving on to the next test case
    testErrorNo = fileSystem.DeleteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    EXPECT_FALSE( fileSystem.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID1) );
}

// System Test 01 - Create/Read/Write/Delete a large number of Files of size 12/14 bytes in ascending and descending orders of file ids and directory ids
TEST_F( TestNVFileSystem, TestSystem_FileDirRvrseCreation )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;
    // This is the largest possible number that works for this test at the time of writing.
    // If this test fails for ErrorNo::ErrorNoSpace there has been a regression in terms of file count or storage size
    const uint16_t numOfFiles = 5020;

    // Files are created in reverse order of their file ids and directory ids as well
    for (int16_t i = numOfFiles; i > 0; i--)
    {
        testErrorNo = fileSystem.CreateFile((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i), sizeof(fileData1), fileData1);
        EXPECT_EQ(testErrorNo, ErrorOK);
    }

    // Files are read in ascending order of their file ids
    for (int16_t i = 1; i <= numOfFiles; i++)
    {
        EXPECT_TRUE( fileSystem.FileExists((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i) ) );

        testErrorNo = fileSystem.ReadFile((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i), sizeof(fileData1), fileBuffer1);
        EXPECT_EQ(testErrorNo, ErrorOK);

        for (uint8_t j = 0; j < sizeof(fileData1); j++)
        {
            EXPECT_EQ(fileData1[j], fileBuffer1[j]);
        }
    }

    // Files are again re-written, but this time - in ascending order of their file ids
    for (int16_t i = 1; i <= numOfFiles; i++)
    {
        EXPECT_TRUE(fileSystem.FileExists((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i)));

        testErrorNo = fileSystem.WriteFile((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i), sizeof(fileData2), fileData2);
        EXPECT_EQ(testErrorNo, ErrorOK);
    }

    // Files are re-written with a different content in reverse order of their file ids
    for (int16_t i = numOfFiles; i > 0; i--)
    {
        EXPECT_TRUE(fileSystem.FileExists((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i)));

        testErrorNo = fileSystem.WriteFile((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i), sizeof(fileData1), fileData1);
        EXPECT_EQ(testErrorNo, ErrorOK);
    }

    // Files are read in reverse order of their file ids
    for (int16_t i = numOfFiles; i > 0; i--)
    {
        EXPECT_TRUE(fileSystem.FileExists((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i)));

        testErrorNo = fileSystem.ReadFile((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i), sizeof(fileData1), fileBuffer1);
        EXPECT_EQ(testErrorNo, ErrorOK);

        for (uint8_t j = 0; j < sizeof(fileData1); j++)
        {
            EXPECT_EQ(fileData1[j], fileBuffer1[j]);
        }
    }

    // Files are deleted in reverse order of their file ids
    for (int16_t i = numOfFiles; i > 0; i--)
    {
        testErrorNo = fileSystem.DeleteFile((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i));
        EXPECT_EQ(testErrorNo, ErrorOK);
    }

    // confirm if files are present or not, upon deletion
    for (int16_t i = numOfFiles; i > 0; i--)
    {
        EXPECT_FALSE( fileSystem.FileExists((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i)) );
    }
}

// System Test 02 - Fill the entire 128KB of FRAM/Flash. (File Data is equal to Max Block Capacity)
TEST_F( TestNVFileSystem, TestSystem_FillStorageMaxFileSize )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;

    // 1st 128Bytes of Storage contains Bitsets, Total Block Count = 255.
    // 3 Blocks always required for Copy-On-Write for File Creation/Writing. Hence maxBlockSupported = 255 - 3
    const uint8_t maxBlockSupported = 252;

    // Create 252 Blocks (0 to 251)
    for (uint16_t i = 0; i < maxBlockSupported; i++)
    {
        testErrorNo = fileSystem.CreateFile((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i), maxDataSize, fileMaxData);
        EXPECT_EQ(testErrorNo, ErrorOK);
    }

    // Try creating the 253rd Block.
    uint8_t i = maxBlockSupported;
    testErrorNo = fileSystem.CreateFile((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i), maxDataSize, fileMaxData);
    EXPECT_EQ(testErrorNo, ErrorNoSpace);

    // Read all the blocks
    for (uint16_t i = 0; i < maxBlockSupported; i++)
    {
        EXPECT_TRUE(fileSystem.FileExists((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i)));

        testErrorNo = fileSystem.ReadFile((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i), maxDataSize, fileMaxBuffer);
        EXPECT_EQ(testErrorNo, ErrorOK);

        for (uint16_t j = 0; j < maxDataSize; j++)
        {
            EXPECT_EQ(fileMaxData[j], fileMaxBuffer[j]);
        }
    }

    // Write to the 1st File - again.
    testErrorNo = fileSystem.WriteFile((File::DirectoryID)((testDirID1) % 0xF), (File::FileID)(testFileID1), maxDataSize, fileMaxBuffer);
    EXPECT_EQ(testErrorNo, ErrorNoSpace);

    // Write NOT possible after 252 Blocks. Even if it is a re-write. Hence, delete the 1st File.
    testErrorNo = fileSystem.DeleteFile((File::DirectoryID)((testDirID1) % 0xF), (File::FileID)(testFileID1));
    EXPECT_EQ(testErrorNo, ErrorOK);

    // Write new content to all the files in reverse order of the file id
    for (int16_t i = (maxBlockSupported - 1); i > 0; i--)
    {
        EXPECT_TRUE(fileSystem.FileExists((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i)));

        testErrorNo = fileSystem.WriteFile((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i), maxDataSize, fileMaxBuffer);
        EXPECT_EQ(testErrorNo, ErrorOK);
    }

    // Delete all the files
    for (int16_t i = (maxBlockSupported - 1); i > 0; i--)
    {
        testErrorNo = fileSystem.DeleteFile((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i));
        EXPECT_EQ(testErrorNo, ErrorOK);
    }

    // Confirm delete operation
    for (int16_t i = (maxBlockSupported - 1); i >= 0; i--)
    {
        EXPECT_FALSE( fileSystem.FileExists((File::DirectoryID)((testDirID1 + i) % 0xF), (File::FileID)(testFileID1 + i)) );
    }
}

// Power Fail Test 01 - Power Fail during file create operation
TEST_F( TestNVFileSystem, TestPowerFail_FileCreate )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;
    uint8_t fileMaxBuffer1[maxDataSize] = {};
    uint32_t byteCount = 0xA;

    HamJet::DataAccess::NVFileSystem fileSystemBeforePF(&mockDriver, fileSaveTimeDiagnostic );

    // Create File 1
    testErrorNo = fileSystemBeforePF.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    mockDriver.PowerFailAfterXBytes(byteCount);

    // Create File 2
    testErrorNo = fileSystemBeforePF.CreateFile((File::DirectoryID)(testDirID1 + 1), (File::FileID)(testFileID1 + 1), maxDataSize, fileMaxData);
    EXPECT_EQ(testErrorNo, ErrorDevice);

    EXPECT_FALSE( fileSystemBeforePF.FileExists((File::DirectoryID)(testDirID1 + 1), (File::FileID)(testFileID1 + 1)) );

    mockDriver.ReinitializePower();

    // Using the same filesystem to read the files. Test Recovery from Power Failure.
    EXPECT_TRUE(fileSystemBeforePF.FileExists((File::DirectoryID)(testDirID1), (File::FileID)(testFileID1)));

    testErrorNo = fileSystemBeforePF.ReadFile((File::DirectoryID)(testDirID1), (File::FileID)(testFileID1), sizeof(fileData1), fileBuffer1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    testErrorNo = fileSystemBeforePF.ReadFile((File::DirectoryID)(testDirID1 + 1), (File::FileID)(testFileID1 + 1), sizeof(fileData1), fileBuffer1);
    EXPECT_EQ(testErrorNo, ErrorNoEntry);

    // Reinitialize filesystem after power failure
    HamJet::DataAccess::NVFileSystem fileSystemAfterPF(&mockDriver, fileSaveTimeDiagnostic );

    // Read File 1 (that was created before power failure)
    EXPECT_TRUE(fileSystemAfterPF.FileExists((File::DirectoryID)(testDirID1), (File::FileID)(testFileID1)));

    testErrorNo = fileSystemAfterPF.ReadFile((File::DirectoryID)(testDirID1), (File::FileID)(testFileID1), sizeof(fileData1), fileBuffer1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    // Read File 2 (that was created after power failure)
    testErrorNo = fileSystemAfterPF.ReadFile((File::DirectoryID)(testDirID1 + 1), (File::FileID)(testFileID1 + 1), maxDataSize, fileMaxBuffer1);
    EXPECT_EQ(testErrorNo, ErrorNoEntry);

    // Clean-up Code
    // File created successfully, hence we need to delete before moving on to the next test case
    testErrorNo = fileSystemAfterPF.DeleteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    EXPECT_FALSE( fileSystemAfterPF.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID1) );
}

// Power Fail Test 02 - Power Fail during file write operation
TEST_F( TestNVFileSystem, TestPowerFail_FileWrite )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;
    uint32_t byteCount = 0x5;

    HamJet::DataAccess::NVFileSystem fileSystemBeforePF(&mockDriver, fileSaveTimeDiagnostic );

    // Create File
    testErrorNo = fileSystemBeforePF.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    // Trigger PF
    mockDriver.PowerFailAfterXBytes(byteCount);

    // Write File
    testErrorNo = fileSystemBeforePF.WriteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData2), fileData2);
    EXPECT_EQ(testErrorNo, ErrorDevice);

    // Reinitialize Power
    mockDriver.ReinitializePower();

    // Create new FS
    HamJet::DataAccess::NVFileSystem fileSystemAfterPF(&mockDriver, fileSaveTimeDiagnostic );

    EXPECT_TRUE((fileSystemAfterPF.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID1)));

    // Read File
    testErrorNo = fileSystemAfterPF.ReadFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileBuffer1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    for (uint8_t j = 0; j < sizeof(fileData1); j++)
    {
        EXPECT_EQ(fileData1[j], fileBuffer1[j]);
    }

    // Clean-up Code
    // File created successfully, hence we need to delete before moving on to the next test case
    testErrorNo = fileSystemAfterPF.DeleteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    EXPECT_FALSE( fileSystemAfterPF.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID1) );
}

// Power Fail Test 03 - Power Fail during file delete operation (this will create a power-failure while updating the bitsets)
TEST_F( TestNVFileSystem, TestPowerFail_FileDelete )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;
    uint32_t byteCount = 0x3D;

    HamJet::DataAccess::NVFileSystem fileSystemBeforePF(&mockDriver, fileSaveTimeDiagnostic );

    // Create File
    testErrorNo = fileSystemBeforePF.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    // Trigger PF
    mockDriver.PowerFailAfterXBytes(byteCount);

    // Delete File
    testErrorNo = fileSystemBeforePF.DeleteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1);
    EXPECT_EQ(testErrorNo, ErrorDevice);

    // Reinitialize Power
    mockDriver.ReinitializePower();

    // Create new FS
    HamJet::DataAccess::NVFileSystem fileSystemAfterPF(&mockDriver, fileSaveTimeDiagnostic );

    // Read File
    testErrorNo = fileSystemAfterPF.ReadFile((File::DirectoryID)(testDirID1), (File::FileID)(testFileID1), sizeof(fileData1), fileBuffer1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    for (uint8_t j = 0; j < sizeof(fileData1); j++)
    {
        EXPECT_EQ(fileData1[j], fileBuffer1[j]);
    }

    // Clean-up Code
    // File created successfully, hence we need to delete before moving on to the next test case
    testErrorNo = fileSystemAfterPF.DeleteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1);
    EXPECT_EQ(testErrorNo, ErrorOK);

    EXPECT_FALSE( fileSystemAfterPF.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID1) );
}

// Verify NoDevice Errors
HJ_DEATH_TEST_F( TestNVFileSystem, TestNoDeviceErrors )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;

    ASSERT_HJ_DEBUG_ASSERTS(
    {
        HamJet::DataAccess::NVFileSystem newFileSystem(nullptr, fileSaveTimeDiagnostic );

        EXPECT_FALSE( newFileSystem.FileExists((File::DirectoryID)testDirID1, (File::FileID)testFileID1) );

        // Create File
        testErrorNo = newFileSystem.CreateFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileData1);
        EXPECT_EQ(testErrorNo, ErrorNoDevice);

        // Write File
        testErrorNo = newFileSystem.WriteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileData1);
        EXPECT_EQ(testErrorNo, ErrorNoDevice);

        // Read File
        testErrorNo = newFileSystem.ReadFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1, sizeof(fileData1), fileBuffer1);
        EXPECT_EQ(testErrorNo, ErrorNoDevice);

        // Delete File
        testErrorNo = newFileSystem.DeleteFile((File::DirectoryID)testDirID1, (File::FileID)testFileID1);
        EXPECT_EQ(testErrorNo, ErrorNoDevice);
    } );
}

// Verify Illegal Errors
HJ_DEATH_TEST_F( TestNVFileSystem, TestInvalidFileID )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;

    // File ID 0 is Invalid
    const uint8_t testDirID = 0x1;
    const uint32_t testFileID = 0;

    testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID, (File::FileID)testFileID, sizeof(fileData1), fileData1);
    EXPECT_EQ(testErrorNo, ErrorIllegal);

    ASSERT_HJ_DEBUG_ASSERTS(
    {
        EXPECT_FALSE( fileSystem.FileExists((File::DirectoryID)testDirID, (File::FileID)testFileID) );

        testErrorNo = fileSystem.WriteFile((File::DirectoryID)testDirID, (File::FileID)testFileID, sizeof(fileData1), fileData1);
        EXPECT_EQ(testErrorNo, ErrorIllegal);

        testErrorNo = fileSystem.ReadFile((File::DirectoryID)testDirID, (File::FileID)testFileID, sizeof(fileData1), fileBuffer1);
        EXPECT_EQ(testErrorNo, ErrorIllegal);

        testErrorNo = fileSystem.DeleteFile((File::DirectoryID)testDirID, (File::FileID)testFileID);
        EXPECT_EQ(testErrorNo, ErrorIllegal);
        });
}

HJ_DEATH_TEST_F( TestNVFileSystem, TestInvalidDirectoryID )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;

    // Directory ID > 0xF is Invalid
    const uint8_t testDirID = 0x10;
    const uint32_t testFileID = 0x1234;

    ASSERT_HJ_DEBUG_ASSERTS(
    {
        testErrorNo = fileSystem.CreateFile((File::DirectoryID)testDirID, (File::FileID)testFileID, sizeof(fileData1), fileData1);
        EXPECT_EQ(testErrorNo, ErrorIllegal);

        EXPECT_FALSE(  fileSystem.FileExists((File::DirectoryID)testDirID, (File::FileID)testFileID) );

        testErrorNo = fileSystem.WriteFile((File::DirectoryID)testDirID, (File::FileID)testFileID, sizeof(fileData1), fileData1);
        EXPECT_EQ(testErrorNo, ErrorIllegal);

        testErrorNo = fileSystem.ReadFile((File::DirectoryID)testDirID, (File::FileID)testFileID, sizeof(fileData1), fileBuffer1);
        EXPECT_EQ(testErrorNo, ErrorIllegal);

        testErrorNo = fileSystem.DeleteFile((File::DirectoryID)testDirID, (File::FileID)testFileID);
        EXPECT_EQ(testErrorNo, ErrorIllegal);
    } );
}

// Create and Write New Files with given versions, then read them out and check the version
TEST_F( TestNVFileSystem, TestFileVersion )
{
    using HamJet::DataAccess::File;
    using namespace NVFileSystemTester;

    ErrorNo testErrorNo;
    const uint8_t testDirID1 = 0x1;
    const uint32_t testFileID1 = 0x1234;

    // Test all possible version numbers exhaustively (There are only 256 possibilities so might as well)
    for ( uint8_t setMajorVersion = 0; setMajorVersion < 0x10; setMajorVersion++ )
    {
        for ( uint8_t setMinorVersion = 0; setMinorVersion < 0x10; setMinorVersion++ )
        {
            testErrorNo = fileSystem.CreateFile( ( File::DirectoryID )testDirID1, ( File::FileID )testFileID1, sizeof( fileData1 ), fileData1, setMajorVersion, setMinorVersion );
            EXPECT_EQ( testErrorNo, ErrorOK );
            if ( testErrorNo != ErrorOK )
            {
                HamJet::RTE::Diagnostics::Trace::WriteLine( "Error creating file with version %d.%d", setMajorVersion, setMinorVersion );
            }

            EXPECT_TRUE( fileSystem.FileExists( ( File::DirectoryID )testDirID1, ( File::FileID )testFileID1 ) );

            uint8_t majorVersion = 0;
            uint8_t minorVersion = 0;
            testErrorNo = fileSystem.ReadFile( ( File::DirectoryID )testDirID1, ( File::FileID )testFileID1, sizeof( fileData1 ), fileBuffer1, &fileLength,
                &majorVersion, &minorVersion );
            EXPECT_EQ( testErrorNo, ErrorOK );
            EXPECT_EQ( fileLength, sizeof( fileData1 ) );
            EXPECT_EQ( majorVersion, setMajorVersion );
            EXPECT_EQ( minorVersion, setMinorVersion );

            testErrorNo = fileSystem.DeleteFile( ( File::DirectoryID )testDirID1, ( File::FileID )testFileID1 );
            EXPECT_EQ( testErrorNo, ErrorOK );
        }
    }

    // Now try some out of range version numbers: it should fail
    uint8_t setMajorVersion = 0x0;
    uint8_t setMinorVersion = 0x10;
    testErrorNo = fileSystem.CreateFile( ( File::DirectoryID )testDirID1, ( File::FileID )testFileID1, sizeof( fileData1 ), fileData1, setMajorVersion, setMinorVersion );
    EXPECT_EQ( testErrorNo, ErrorIllegal );

    EXPECT_EQ( false, fileSystem.FileExists( ( File::DirectoryID )testDirID1, ( File::FileID )testFileID1 ) );

    setMajorVersion = 0x10;
    setMinorVersion = 0x0;
    testErrorNo = fileSystem.CreateFile( ( File::DirectoryID )testDirID1, ( File::FileID )testFileID1, sizeof( fileData1 ), fileData1, setMajorVersion, setMinorVersion );
    EXPECT_EQ( testErrorNo, ErrorIllegal );

    EXPECT_EQ( false, fileSystem.FileExists( ( File::DirectoryID )testDirID1, ( File::FileID )testFileID1 ) );

    // Now try changing the version with WriteFile
    setMajorVersion = 0x1;
    setMinorVersion = 0x5;
    testErrorNo = fileSystem.CreateFile( ( File::DirectoryID )testDirID1, ( File::FileID )testFileID1, sizeof( fileData1 ), fileData1, setMajorVersion, setMinorVersion );
    EXPECT_EQ( testErrorNo, ErrorOK );

    EXPECT_TRUE( fileSystem.FileExists( ( File::DirectoryID )testDirID1, ( File::FileID )testFileID1 ) );

    uint8_t majorVersion = 0;
    uint8_t minorVersion = 0;
    testErrorNo = fileSystem.ReadFile( ( File::DirectoryID )testDirID1, ( File::FileID )testFileID1, sizeof( fileData1 ), fileBuffer1, &fileLength,
        &majorVersion, &minorVersion );
    EXPECT_EQ( testErrorNo, ErrorOK );
    EXPECT_EQ( fileLength, sizeof( fileData1 ) );
    EXPECT_EQ( majorVersion, setMajorVersion );
    EXPECT_EQ( minorVersion, setMinorVersion );

    setMajorVersion = 0x2;
    setMinorVersion = 0x6;
    testErrorNo = fileSystem.WriteFile( ( File::DirectoryID )testDirID1, ( File::FileID )testFileID1, sizeof( fileData1 ), fileData1, setMajorVersion, setMinorVersion );
    EXPECT_EQ( testErrorNo, ErrorOK );

    testErrorNo = fileSystem.ReadFile( ( File::DirectoryID )testDirID1, ( File::FileID )testFileID1, sizeof( fileData1 ), fileBuffer1, &fileLength,
        &majorVersion, &minorVersion );
    EXPECT_EQ( testErrorNo, ErrorOK );
    EXPECT_EQ( fileLength, sizeof( fileData1 ) );
    EXPECT_EQ( majorVersion, setMajorVersion );
    EXPECT_EQ( minorVersion, setMinorVersion );

    testErrorNo = fileSystem.DeleteFile( ( File::DirectoryID )testDirID1, ( File::FileID )testFileID1 );
    EXPECT_EQ( testErrorNo, ErrorOK );
}
