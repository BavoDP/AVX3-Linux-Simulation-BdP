/// Test the NodeDataStorage
///
/// PENDING - These tests could be enhanced by mocking HJFileSystem, rather than
/// using the real HJFileSystem with a mock NVDriver. This would give better isolation
/// of the testing to the UUT, and also remove the need to build and link HJFileSystem.
///
/// @file   TestNodeDataStorage.cpp
/// @date   30/09/2016
///

// Includes
#include "gtest/gtest.h"

#include "AVX3NodeDataStore/NodeDataStorage.h"
#include "HJFileSystem/Extensions/NVFileSystem.h"
#include "HJHAL/Dummies/MockNVDriver.h"
#include "HJHAL/Dummies/MockuPDriver.h"
#include "HamRTime/ErrorNo.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Drivers;
using namespace HamJet::Repositories::System::AVX3Node;

class TestNodeDataStorage : public testing::Test
{
protected:

    ErrorNo LoadActiveAndClearPending() { return NodeDataStorage::LoadActiveAndClearPending(); }
    void ResetNodeDataStore();
    void ResetPersistification();

    void SetUp() override;

    static HamJet::Drivers::MockNVDriver _mockDriver;
    static HamJet::RTE::Diagnostics::IntervalDiagnostic _mockDiagnostic;
    static HamJet::DataAccess::NVFileSystem _nvFileSystem;

    GUID28 guid1 = (GUID28) 1110001;
    GUID28 guid2 = (GUID28) 1110002;

    NodeNumber node0 = (NodeNumber)0;
    NodeNumber node1 = (NodeNumber)1;
    NodeNumber node2 = (NodeNumber)2;

    static const uint32_t _nodeRecord1_0Size = 10;
    static const uint32_t _nodeRecord1_1Size = 2;
    static const uint32_t _nodeRecord2_0Size = 8;

    static const uint32_t _memberMap1_0Size = 80;
    static const uint32_t _memberMap1_1Size = 4;
    static const uint32_t _memberMap2_0Size = 4;

    static const PackageVersion _MockPackageVersion;

    uint8_t _nodeRecord1_0_a[_nodeRecord1_0Size] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    uint8_t _nodeRecord1_1_a[_nodeRecord1_1Size] = { 11, 12 };
    uint8_t _nodeRecord2_0_a[_nodeRecord2_0Size] = { 21, 22, 23, 24, 25, 26, 27, 28 };

    uint8_t _nodeRecord1_0_b[_nodeRecord1_0Size] = { 31, 32, 33, 34, 35, 36, 37, 38, 39, 40 };
    uint8_t _nodeRecord1_1_b[_nodeRecord1_1Size] = { 41, 42 };
    uint8_t _nodeRecord2_0_b[_nodeRecord2_0Size] = { 51, 52, 53, 54, 55, 56, 57, 58 };

    uint8_t _memberMap1_0_a[_memberMap1_0Size] =
    {
        81, 199, 176, 62, 185, 115, 48, 183, 82, 229,
        73, 124, 180, 136, 35, 149, 180, 205, 126, 175, 127, 0, 101, 255, 169, 152, 29, 163, 203,
        53, 134, 227, 36, 104, 46, 190, 160, 191, 146, 138, 77, 230, 84, 94, 73, 212, 39, 111, 43,
        188, 62, 145, 240, 72, 67, 104, 100, 178, 5, 167, 254, 71, 189, 225, 68, 118, 238, 54, 80,
        172, 201, 106, 138, 78, 9, 103, 6, 138, 23, 171
    };
    uint8_t _memberMap1_1_a[_memberMap1_1Size] = { 253, 34, 124, 87};
    uint8_t _memberMap2_0_a[_memberMap2_0Size] = { 1, 5, 2, 6 };

    uint8_t _memberMap1_0_b[_memberMap1_0Size] =
    {
        47, 23, 41, 253, 194, 208, 178, 205, 226, 253, 233,
        149, 68, 4, 229, 227, 70, 205, 161, 47, 62, 110, 54, 148, 86, 7, 166, 136, 211, 93, 202, 111, 64,
        48, 79, 161, 237, 144, 147, 230, 132, 239, 43, 9, 233, 153, 91, 71, 48, 45, 168, 18, 52, 67, 161,
        154, 12, 155, 155, 89, 133, 240, 96, 165, 84, 52, 38, 16, 138, 78, 120,
        82, 181, 43, 219, 197, 184, 249, 86, 64
    };
    //NOT USED!!! uint8_t _memberMap1_1_b[_memberMap1_1Size] = { 65, 21, 62, 74 };
    //NOT USED!!! uint8_t _memberMap2_0_b[_memberMap2_0Size] = { 21, 53, 67, 32 };
};

HamJet::Drivers::MockNVDriver TestNodeDataStorage::_mockDriver;
HamJet::RTE::Diagnostics::IntervalDiagnostic TestNodeDataStorage::_mockDiagnostic( nullptr );
HamJet::DataAccess::NVFileSystem TestNodeDataStorage::_nvFileSystem( &_mockDriver, _mockDiagnostic );
const PackageVersion TestNodeDataStorage::_MockPackageVersion = { 13, 1337, PatchNumber( 0 ), VersionStage::Release };

void TestNodeDataStorage::SetUp()
{
    static bool inited = false;
    if (!inited)
    {
        NodeDataStorage::Init( &_nvFileSystem, _MockPackageVersion, false );
        inited = true;
    }
    ResetPersistification();
    ResetNodeDataStore();
}

void TestNodeDataStorage::ResetNodeDataStore()
{
    NodeDataStorage::_activeDirectories = NodeDataStorage::_Instance0Directories;
    NodeDataStorage::_pendingDirectories = NodeDataStorage::_Instance1Directories;
}


void TestNodeDataStorage::ResetPersistification()
{
    // Committing twice ensures both directories are wiped
    NodeDataStorage::CommitPending();
    NodeDataStorage::CommitPending();
    _nvFileSystem.DeleteFile(NodeDataStorage::_ActiveSetFlagDirectory, NodeDataStorage::_ActiveSetFlagFileID);
}

TEST_F( TestNodeDataStorage, TestStoreAndRetrieve )
{
    EXPECT_EQ(NodeDataStorage::StoreNodeRecord(guid1, node0, _nodeRecord1_0Size, _nodeRecord1_0_a), ErrorOK);
    EXPECT_EQ(NodeDataStorage::StoreNodeRecord(guid1, node1, _nodeRecord1_1Size, _nodeRecord1_1_a), ErrorOK);
    EXPECT_EQ(NodeDataStorage::StoreNodeRecord(guid2, node0, _nodeRecord2_0Size, _nodeRecord2_0_a), ErrorOK);

    EXPECT_EQ(NodeDataStorage::StoreMemberMap(guid1, node0, _memberMap1_0Size, _memberMap1_0_a), ErrorOK);
    EXPECT_EQ(NodeDataStorage::StoreMemberMap(guid2, node0, _memberMap2_0Size, _memberMap2_0_a), ErrorOK);

    EXPECT_EQ(NodeDataStorage::CommitPending(), ErrorOK);

    uint32_t dataLength = 0;

    uint8_t out1_0[_nodeRecord1_0Size];
    EXPECT_EQ(NodeDataStorage::RetrieveNodeRecord(guid1, node0, _nodeRecord1_0Size, out1_0, &dataLength), ErrorOK);
    EXPECT_EQ(dataLength, _nodeRecord1_0Size);
    for (uint32_t i = 0; i < _nodeRecord1_0Size; i++)
    {
        EXPECT_EQ(out1_0[i], _nodeRecord1_0_a[i]);
    }

    uint8_t out1_1[_nodeRecord1_1Size];
    EXPECT_EQ(NodeDataStorage::RetrieveNodeRecord(guid1, node1, _nodeRecord1_1Size, out1_1, &dataLength), ErrorOK);
    EXPECT_EQ(dataLength, _nodeRecord1_1Size);
    for (uint32_t i = 0; i < _nodeRecord1_1Size; i++)
    {
        EXPECT_EQ(out1_1[i], _nodeRecord1_1_a[i]);
    }

    uint8_t out2_0[_nodeRecord2_0Size];
    EXPECT_EQ(NodeDataStorage::RetrieveNodeRecord(guid2, node0, _nodeRecord2_0Size, out2_0, &dataLength), ErrorOK);
    EXPECT_EQ(dataLength, _nodeRecord2_0Size);
    for (uint32_t i = 0; i < _nodeRecord2_0Size; i++)
    {
        EXPECT_EQ(out2_0[i], _nodeRecord2_0_a[i]);
    }

    uint8_t outMemberMap2_0[_memberMap2_0Size];
    EXPECT_EQ(NodeDataStorage::RetrieveMemberMap(guid2, node0, _memberMap2_0Size, outMemberMap2_0, &dataLength), ErrorOK);
    EXPECT_EQ(dataLength, _memberMap2_0Size);
    for (uint32_t i = 0; i < _memberMap2_0Size; i++)
    {
        EXPECT_EQ(outMemberMap2_0[i], _memberMap2_0_a[i]);
    }

    uint8_t outMemberMap1_0[_memberMap1_0Size];
    EXPECT_EQ(NodeDataStorage::RetrieveMemberMap(guid1, node0, _memberMap1_0Size, outMemberMap1_0, &dataLength), ErrorOK);
    EXPECT_EQ(dataLength, _memberMap1_0Size);
    for (uint32_t i = 0; i < _memberMap1_0Size; i++)
    {
        EXPECT_EQ(outMemberMap1_0[i], _memberMap1_0_a[i]);
    }
}

TEST_F( TestNodeDataStorage, TestStoreAndRetrieveWithReset )
{
    EXPECT_EQ(NodeDataStorage::StoreNodeRecord(guid1, node0, _nodeRecord1_0Size, _nodeRecord1_0_a), ErrorOK);
    EXPECT_EQ(NodeDataStorage::StoreNodeRecord(guid1, node1, _nodeRecord1_1Size, _nodeRecord1_1_a), ErrorOK);
    EXPECT_EQ(NodeDataStorage::StoreNodeRecord(guid2, node0, _nodeRecord2_0Size, _nodeRecord2_0_a), ErrorOK);

    EXPECT_EQ(NodeDataStorage::StoreMemberMap(guid1, node0, _memberMap1_0Size, _memberMap1_0_a), ErrorOK);
    EXPECT_EQ(NodeDataStorage::StoreMemberMap(guid2, node0, _memberMap2_0Size, _memberMap2_0_a), ErrorOK);

    EXPECT_EQ(NodeDataStorage::CommitPending(), ErrorOK);

    // Reset then reload the active directory flag from disk
    // The intention here is to simulate a powercycle
    ResetNodeDataStore();
    LoadActiveAndClearPending();

    uint32_t dataLength = 0;

    uint8_t out1_0[_nodeRecord1_0Size];
    EXPECT_EQ(NodeDataStorage::RetrieveNodeRecord(guid1, node0, _nodeRecord1_0Size, out1_0, &dataLength), ErrorOK);
    EXPECT_EQ(dataLength, _nodeRecord1_0Size);
    for (uint32_t i = 0; i < _nodeRecord1_0Size; i++)
    {
        EXPECT_EQ(out1_0[i], _nodeRecord1_0_a[i]);
    }

    uint8_t out1_1[_nodeRecord1_1Size];
    EXPECT_EQ(NodeDataStorage::RetrieveNodeRecord(guid1, node1, _nodeRecord1_1Size, out1_1, &dataLength), ErrorOK);
    EXPECT_EQ(dataLength, _nodeRecord1_1Size);
    for (uint32_t i = 0; i < _nodeRecord1_1Size; i++)
    {
        EXPECT_EQ(out1_1[i], _nodeRecord1_1_a[i]);
    }

    uint8_t out2_0[_nodeRecord2_0Size];
    EXPECT_EQ(NodeDataStorage::RetrieveNodeRecord(guid2, node0, _nodeRecord2_0Size, out2_0, &dataLength), ErrorOK);
    EXPECT_EQ(dataLength, _nodeRecord2_0Size);
    for (uint32_t i = 0; i < _nodeRecord2_0Size; i++)
    {
        EXPECT_EQ(out2_0[i], _nodeRecord2_0_a[i]);
    }

    uint8_t outMemberMap2_0[_memberMap2_0Size];
    EXPECT_EQ(NodeDataStorage::RetrieveMemberMap(guid2, node0, _memberMap2_0Size, outMemberMap2_0, &dataLength), ErrorOK);
    EXPECT_EQ(dataLength, _memberMap2_0Size);
    for (uint32_t i = 0; i < _memberMap2_0Size; i++)
    {
        EXPECT_EQ(outMemberMap2_0[i], _memberMap2_0_a[i]);
    }

    uint8_t outMemberMap1_0[_memberMap1_0Size];
    EXPECT_EQ(NodeDataStorage::RetrieveMemberMap(guid1, node0, _memberMap1_0Size, outMemberMap1_0, &dataLength), ErrorOK);
    EXPECT_EQ(dataLength, _memberMap1_0Size);
    for (uint32_t i = 0; i < _memberMap1_0Size; i++)
    {
        EXPECT_EQ(outMemberMap1_0[i], _memberMap1_0_a[i]);
    }
}

TEST_F( TestNodeDataStorage, TestExists )
{
    EXPECT_EQ(NodeDataStorage::StoreNodeRecord(guid1, node0, _nodeRecord1_0Size, _nodeRecord1_0_a), ErrorOK);
    EXPECT_EQ(NodeDataStorage::StoreNodeRecord(guid1, node1, _nodeRecord1_1Size, _nodeRecord1_1_a), ErrorOK);

    EXPECT_EQ(NodeDataStorage::StoreMemberMap(guid1, node0, _memberMap1_0Size, _memberMap1_0_a), ErrorOK);
    EXPECT_EQ(NodeDataStorage::StoreMemberMap(guid2, node0, _memberMap2_0Size, _memberMap2_0_a), ErrorOK);

    EXPECT_EQ(NodeDataStorage::CommitPending(), ErrorOK);

    // Do the records we added exist?
    EXPECT_EQ(NodeDataStorage::HasNodeRecord(guid1, node0), true);
    EXPECT_EQ(NodeDataStorage::HasNodeRecord(guid1, node1), true);
    EXPECT_EQ(NodeDataStorage::HasMemberMap(guid1, node0), true);
    EXPECT_EQ(NodeDataStorage::HasMemberMap(guid2, node0), true);

    // Do records we didn't add not exist?
    EXPECT_EQ(NodeDataStorage::HasNodeRecord(guid1, node2), false);
    EXPECT_EQ(NodeDataStorage::HasNodeRecord(guid2, node0), false);
    EXPECT_EQ(NodeDataStorage::HasNodeRecord(guid2, node1), false);
    EXPECT_EQ(NodeDataStorage::HasNodeRecord(guid2, node2), false);

    EXPECT_EQ(NodeDataStorage::HasMemberMap(guid1, node1), false);
    EXPECT_EQ(NodeDataStorage::HasMemberMap(guid1, node2), false);
    EXPECT_EQ(NodeDataStorage::HasMemberMap(guid2, node1), false);
    EXPECT_EQ(NodeDataStorage::HasMemberMap(guid2, node2), false);
}

TEST_F( TestNodeDataStorage, TestUpdateRecords )
{
    // Store records from set a
    EXPECT_EQ(NodeDataStorage::StoreNodeRecord(guid1, node0, _nodeRecord1_0Size, _nodeRecord1_0_a), ErrorOK);
    EXPECT_EQ(NodeDataStorage::StoreNodeRecord(guid1, node1, _nodeRecord1_1Size, _nodeRecord1_1_a), ErrorOK);
    EXPECT_EQ(NodeDataStorage::StoreNodeRecord(guid2, node0, _nodeRecord2_0Size, _nodeRecord2_0_a), ErrorOK);

    EXPECT_EQ(NodeDataStorage::StoreMemberMap(guid1, node0, _memberMap1_0Size, _memberMap1_0_a), ErrorOK);
    EXPECT_EQ(NodeDataStorage::StoreMemberMap(guid2, node0, _memberMap2_0Size, _memberMap2_0_a), ErrorOK);

    // Commit to active
    EXPECT_EQ(NodeDataStorage::CommitPending(), ErrorOK);

    // Store records from set b (to pending)
    EXPECT_EQ(NodeDataStorage::StoreNodeRecord(guid1, node0, _nodeRecord1_0Size, _nodeRecord1_0_b), ErrorOK);
    EXPECT_EQ(NodeDataStorage::StoreNodeRecord(guid1, node1, _nodeRecord1_1Size, _nodeRecord1_1_b), ErrorOK);

    EXPECT_EQ(NodeDataStorage::StoreMemberMap(guid1, node0, _memberMap1_0Size, _memberMap1_0_b), ErrorOK);

    uint32_t dataLength = 0;

    // Active records should still be the a set
    uint8_t out1_0[_nodeRecord1_0Size];
    EXPECT_EQ(NodeDataStorage::RetrieveNodeRecord(guid1, node0, _nodeRecord1_0Size, out1_0, &dataLength), ErrorOK);
    EXPECT_EQ(dataLength, _nodeRecord1_0Size);
    for (uint32_t i = 0; i < _nodeRecord1_0Size; i++)
    {
        EXPECT_EQ(out1_0[i], _nodeRecord1_0_a[i]);
    }

    uint8_t out1_1[_nodeRecord1_1Size];
    EXPECT_EQ(NodeDataStorage::RetrieveNodeRecord(guid1, node1, _nodeRecord1_1Size, out1_1, &dataLength), ErrorOK);
    EXPECT_EQ(dataLength, _nodeRecord1_1Size);
    for (uint32_t i = 0; i < _nodeRecord1_1Size; i++)
    {
        EXPECT_EQ(out1_1[i], _nodeRecord1_1_a[i]);
    }

    uint8_t out2_0[_nodeRecord2_0Size];
    EXPECT_EQ(NodeDataStorage::RetrieveNodeRecord(guid2, node0, _nodeRecord2_0Size, out2_0, &dataLength), ErrorOK);
    EXPECT_EQ(dataLength, _nodeRecord2_0Size);
    for (uint32_t i = 0; i < _nodeRecord2_0Size; i++)
    {
        EXPECT_EQ(out2_0[i], _nodeRecord2_0_a[i]);
    }

    uint8_t outMemberMap1_0[_memberMap1_0Size];
    EXPECT_EQ(NodeDataStorage::RetrieveMemberMap(guid1, node0, _memberMap1_0Size, outMemberMap1_0, &dataLength), ErrorOK);
    EXPECT_EQ(dataLength, _memberMap1_0Size);
    for (uint32_t i = 0; i < _memberMap1_0Size; i++)
    {
        EXPECT_EQ(outMemberMap1_0[i], _memberMap1_0_a[i]);
    }

    // Commit the b records to active
    EXPECT_EQ(NodeDataStorage::CommitPending(), ErrorOK);

    // Shouldn't have the guid2 node0 record anymore
    EXPECT_EQ(NodeDataStorage::HasNodeRecord(guid2, node0), false);
    EXPECT_EQ(NodeDataStorage::HasMemberMap(guid2, node0), false);

    // Active records should now be the set b ones
    uint8_t out1_0_b[_nodeRecord1_0Size];
    EXPECT_EQ(NodeDataStorage::RetrieveNodeRecord(guid1, node0, _nodeRecord1_0Size, out1_0_b, &dataLength), ErrorOK);
    EXPECT_EQ(dataLength, _nodeRecord1_0Size);
    for (uint32_t i = 0; i < _nodeRecord1_0Size; i++)
    {
        EXPECT_EQ(out1_0_b[i], _nodeRecord1_0_b[i]);
    }

    uint8_t out1_1_b[_nodeRecord1_1Size];
    EXPECT_EQ(NodeDataStorage::RetrieveNodeRecord(guid1, node1, _nodeRecord1_1Size, out1_1_b, &dataLength), ErrorOK);
    EXPECT_EQ(dataLength, _nodeRecord1_1Size);
    for (uint32_t i = 0; i < _nodeRecord1_1Size; i++)
    {
        EXPECT_EQ(out1_1_b[i], _nodeRecord1_1_b[i]);
    }

    uint8_t outMemberMap1_0_b[_memberMap1_0Size];
    EXPECT_EQ(NodeDataStorage::RetrieveMemberMap(guid1, node0, _memberMap1_0Size, outMemberMap1_0_b, &dataLength), ErrorOK);
    EXPECT_EQ(dataLength, _memberMap1_0Size);
    for (uint32_t i = 0; i < _memberMap1_0Size; i++)
    {
        EXPECT_EQ(outMemberMap1_0_b[i], _memberMap1_0_b[i]);
    }
}

TEST_F( TestNodeDataStorage, TestIterate )
{
    // Store records from set a
    EXPECT_EQ(NodeDataStorage::StoreNodeRecord(guid1, node0, _nodeRecord1_0Size, _nodeRecord1_0_a), ErrorOK);
    EXPECT_EQ(NodeDataStorage::StoreNodeRecord(guid1, node1, _nodeRecord1_1Size, _nodeRecord1_1_a), ErrorOK);
    EXPECT_EQ(NodeDataStorage::StoreNodeRecord(guid2, node0, _nodeRecord2_0Size, _nodeRecord2_0_a), ErrorOK);

    EXPECT_EQ(NodeDataStorage::StoreMemberMap(guid1, node0, _memberMap1_0Size, _memberMap1_0_a), ErrorOK);
    EXPECT_EQ(NodeDataStorage::StoreMemberMap(guid2, node0, _memberMap2_0Size, _memberMap2_0_a), ErrorOK);

    // Commit to active
    EXPECT_EQ(NodeDataStorage::CommitPending(), ErrorOK);

    uint32_t dataLength = 0;

    // Try iterating node records
    GUID28 nextGuid = GUID28(0);
    NodeNumber nextNode = NodeNumber(0);
    const uint32_t outSize = 100;
    uint8_t out[outSize];
    EXPECT_EQ(NodeDataStorage::RetrieveNextNodeRecord(nextGuid, nextNode, nextGuid, nextNode, outSize, out, &dataLength), ErrorOK);
    EXPECT_EQ(nextGuid, guid1);
    EXPECT_EQ(nextNode, node0);
    EXPECT_EQ(dataLength, _nodeRecord1_0Size);
    for (uint32_t i = 0; i < _nodeRecord1_0Size; i++)
    {
        EXPECT_EQ(out[i], _nodeRecord1_0_a[i]);
    }
    EXPECT_EQ(NodeDataStorage::RetrieveNextNodeRecord(nextGuid, nextNode, nextGuid, nextNode, outSize, out, &dataLength), ErrorOK);
    EXPECT_EQ(nextGuid, guid1);
    EXPECT_EQ(nextNode, node1);
    EXPECT_EQ(dataLength, _nodeRecord1_1Size);
    for (uint32_t i = 0; i < _nodeRecord1_1Size; i++)
    {
        EXPECT_EQ(out[i], _nodeRecord1_1_a[i]);
    }
    EXPECT_EQ(NodeDataStorage::RetrieveNextNodeRecord(nextGuid, nextNode, nextGuid, nextNode, outSize, out, &dataLength), ErrorOK);
    EXPECT_EQ(nextGuid, guid2);
    EXPECT_EQ(nextNode, node0);
    EXPECT_EQ(dataLength, _nodeRecord2_0Size);
    for (uint32_t i = 0; i < _nodeRecord2_0Size; i++)
    {
        EXPECT_EQ(out[i], _nodeRecord2_0_a[i]);
    }
    EXPECT_EQ(NodeDataStorage::RetrieveNextNodeRecord(nextGuid, nextNode, nextGuid, nextNode, outSize, out, &dataLength), ErrorNoEntry);

    // Try iterating member lists
    nextGuid = static_cast<GUID28>(0);
    nextNode = static_cast<NodeNumber>(0);
    EXPECT_EQ(NodeDataStorage::RetrieveNextMemberMap(nextGuid, nextNode, nextGuid, nextNode, outSize, out, &dataLength), ErrorOK);
    EXPECT_EQ(nextGuid, guid1);
    EXPECT_EQ(nextNode, node0);
    EXPECT_EQ(dataLength, _memberMap1_0Size);
    for (uint32_t i = 0; i < _memberMap1_0Size; i++)
    {
        EXPECT_EQ(out[i], _memberMap1_0_a[i]);
    }
    EXPECT_EQ(NodeDataStorage::RetrieveNextMemberMap(nextGuid, nextNode, nextGuid, nextNode, outSize, out, &dataLength), ErrorOK);
    EXPECT_EQ(nextGuid, guid2);
    EXPECT_EQ(nextNode, node0);
    EXPECT_EQ(dataLength, _memberMap2_0Size);
    for (uint32_t i = 0; i < _memberMap2_0Size; i++)
    {
        EXPECT_EQ(out[i], _memberMap2_0_a[i]);
    }
    EXPECT_EQ(NodeDataStorage::RetrieveNextMemberMap(nextGuid, nextNode, nextGuid, nextNode, outSize, out, &dataLength), ErrorNoEntry );
}

TEST_F( TestNodeDataStorage, TestRegistration )
{
    // Re-init as a registration node
    NodeDataStorage::Init( &_nvFileSystem, _MockPackageVersion, true );
    // In decimal: 305419896
    constexpr Key32 UnitGUIDDigest = 0x12345678;
    // Registration Code generated by the test itself so only good for regression testing:
    constexpr FiveDigitPIN RegistrationCode = 76428;

    // Empty:
    EXPECT_EQ( false, NodeDataStorage::RegistrationIsRequired() );
    EXPECT_EQ( ErrorNoEntry, NodeDataStorage::ConfirmCurrentRegistrationData( RegistrationCode ) );

    // Store Current and Commit:
    EXPECT_EQ( ErrorOK, NodeDataStorage::StoreCurrentRegistrationData( UnitGUIDDigest ) );
    EXPECT_EQ( ErrorOK, NodeDataStorage::CommitPending() );
    EXPECT_EQ( true, NodeDataStorage::RegistrationIsRequired() );

    // Reset then reload the active directory flag from disk
    // The intention here is to simulate a powercycle
    ResetNodeDataStore();
    LoadActiveAndClearPending();
    EXPECT_EQ( true, NodeDataStorage::RegistrationIsRequired() );

    // Confirm (with the wrong code):
    EXPECT_EQ( ErrorAccess, NodeDataStorage::ConfirmCurrentRegistrationData( RegistrationCode + 1 ) );
    EXPECT_EQ( true, NodeDataStorage::RegistrationIsRequired() );

    // Confirm (with Out Of Range code):
    EXPECT_EQ( ErrorInvalid, NodeDataStorage::ConfirmCurrentRegistrationData( FiveDigitPIN::Maximum + 1 ) );
    EXPECT_EQ( true, NodeDataStorage::RegistrationIsRequired() );

    // Confirm (finally get it right):
    EXPECT_EQ( ErrorOK, NodeDataStorage::ConfirmCurrentRegistrationData( RegistrationCode ) );
    EXPECT_EQ( false, NodeDataStorage::RegistrationIsRequired() );

    // Simulate another powercycle
    ResetNodeDataStore();
    LoadActiveAndClearPending();
    EXPECT_EQ( false, NodeDataStorage::RegistrationIsRequired() );
}

TEST_F( TestNodeDataStorage, TestRegistrationUpdateDifferent )
{
    // Re-init as a registration node
    NodeDataStorage::Init( &_nvFileSystem, _MockPackageVersion, true );

    // In decimal: 305419896
    constexpr Key32 UnitGUIDDigest = 0x12345678;
    // Registration Code generated by the test itself so only good for regression testing:
    constexpr FiveDigitPIN RegistrationCode = 76428;

    constexpr Key32 SecondUnitGUIDDigest = 0x87654321;

    // Store Current and Commit:
    EXPECT_EQ( ErrorOK, NodeDataStorage::StoreCurrentRegistrationData( UnitGUIDDigest ) );
    EXPECT_EQ( ErrorOK, NodeDataStorage::CommitPending() );
    EXPECT_EQ( true, NodeDataStorage::RegistrationIsRequired() );

    // Confirm:
    EXPECT_EQ( ErrorOK, NodeDataStorage::ConfirmCurrentRegistrationData( RegistrationCode ) );
    EXPECT_EQ( false, NodeDataStorage::RegistrationIsRequired() );

    // Reset then reload the active directory flag from disk
    // The intention here is to simulate a powercycle
    ResetNodeDataStore();
    LoadActiveAndClearPending();
    EXPECT_EQ( false, NodeDataStorage::RegistrationIsRequired() );

    // Store the second code and Commit:
    EXPECT_EQ( ErrorOK, NodeDataStorage::StoreCurrentRegistrationData( SecondUnitGUIDDigest ) );
    EXPECT_EQ( ErrorOK, NodeDataStorage::CommitPending() );
    EXPECT_EQ( true, NodeDataStorage::RegistrationIsRequired() );
}

TEST_F( TestNodeDataStorage, TestRegistrationUpdateIdentical )
{
    // Re-init as a registration node
    NodeDataStorage::Init( &_nvFileSystem, _MockPackageVersion, true );

    // In decimal: 305419896
    constexpr Key32 UnitGUIDDigest = 0x12345678;
    // Registration Code generated by the test itself so only good for regression testing:
    constexpr FiveDigitPIN RegistrationCode = 76428;

    // Store Current and Commit:
    EXPECT_EQ( ErrorOK, NodeDataStorage::StoreCurrentRegistrationData( UnitGUIDDigest ) );
    EXPECT_EQ( ErrorOK, NodeDataStorage::CommitPending() );
    EXPECT_EQ( true, NodeDataStorage::RegistrationIsRequired() );

    // Confirm:
    EXPECT_EQ( ErrorOK, NodeDataStorage::ConfirmCurrentRegistrationData( RegistrationCode ) );
    EXPECT_EQ( false, NodeDataStorage::RegistrationIsRequired() );

    // Reset then reload the active directory flag from disk
    // The intention here is to simulate a powercycle
    ResetNodeDataStore();
    LoadActiveAndClearPending();
    EXPECT_EQ( false, NodeDataStorage::RegistrationIsRequired() );

    // Store the same code again and Commit:
    EXPECT_EQ( ErrorOK, NodeDataStorage::StoreCurrentRegistrationData( UnitGUIDDigest ) );
    EXPECT_EQ( ErrorOK, NodeDataStorage::CommitPending() );
    EXPECT_EQ( false, NodeDataStorage::RegistrationIsRequired() );
}

TEST_F( TestNodeDataStorage, TestPackageVersionChangeTriggersRegistration )
{
    // Re-init as a registration node
    NodeDataStorage::Init( &_nvFileSystem, _MockPackageVersion, true );

    // In decimal: 305419896
    constexpr Key32 UnitGUIDDigest = 0x12345678;
    // Registration Codes generated by the test itself so only good for regression testing:
    constexpr FiveDigitPIN RegistrationCode = 76428;
    constexpr FiveDigitPIN PatchedRegistrationCode = 49595;

    // Store Current and Commit:
    EXPECT_EQ( ErrorOK, NodeDataStorage::StoreCurrentRegistrationData( UnitGUIDDigest ) );
    EXPECT_EQ( ErrorOK, NodeDataStorage::CommitPending() );
    EXPECT_EQ( true, NodeDataStorage::RegistrationIsRequired() );

    // Confirm:
    EXPECT_EQ( ErrorOK, NodeDataStorage::ConfirmCurrentRegistrationData( RegistrationCode ) );
    EXPECT_EQ( false, NodeDataStorage::RegistrationIsRequired() );

    // Reset then reload the active directory flag from disk
    // The intention here is to simulate a powercycle and a Package Version Update
    ResetNodeDataStore();
    // 13.0 to 13.1:
    const PackageVersion mockPackageVersion{ 13, 1666, PatchNumber( 1 ), VersionStage::Release };
    NodeDataStorage::Init( &_nvFileSystem, mockPackageVersion, true );
    EXPECT_EQ( true, NodeDataStorage::RegistrationIsRequired() );

    // Confirm:
    EXPECT_EQ( ErrorOK, NodeDataStorage::ConfirmCurrentRegistrationData( PatchedRegistrationCode ) );
    EXPECT_EQ( false, NodeDataStorage::RegistrationIsRequired() );

    // 13.1 to 13.1 (different Build):
    ResetNodeDataStore();
    const PackageVersion mockPackageVersion2{ 13, 2666, PatchNumber( 1 ), VersionStage::Release };
    NodeDataStorage::Init( &_nvFileSystem, mockPackageVersion2, true );
    EXPECT_EQ( false, NodeDataStorage::RegistrationIsRequired() );
}

TEST_F( TestNodeDataStorage, TestStoreLargeNodeRecord )
{
    constexpr uint32_t largeNodeRecordSize = NodeDataStorage::MaximumRecordSize;
    uint8_t largeNodeRecord[largeNodeRecordSize];
    uint8_t i = 0;
    for ( auto& byte : largeNodeRecord )
    {
        byte = i++;
    }

    // Store record
    EXPECT_EQ( NodeDataStorage::StoreNodeRecord( guid1, node0, largeNodeRecordSize, largeNodeRecord ), ErrorOK );
}

TEST_F( TestNodeDataStorage, TestRetrieveLargeNodeRecord )
{
    constexpr uint32_t largeNodeRecordSize = NodeDataStorage::MaximumRecordSize;
    {
        uint8_t largeNodeRecord[largeNodeRecordSize];
        uint8_t i = 0;
        for ( auto& byte : largeNodeRecord )
        {
            byte = i++;
        }

        // Store record
        EXPECT_EQ( NodeDataStorage::StoreNodeRecord( guid1, node0, largeNodeRecordSize, largeNodeRecord ), ErrorOK );
        EXPECT_EQ( NodeDataStorage::CommitPending(), ErrorOK );
    }

    // Retrieve record
    uint8_t out[largeNodeRecordSize];
    uint32_t dataLength = 0;
    EXPECT_EQ( NodeDataStorage::RetrieveNodeRecord( guid1, node0, largeNodeRecordSize, out, &dataLength ), ErrorOK );
    EXPECT_EQ( dataLength, largeNodeRecordSize );
    for ( uint32_t i = 0; i < largeNodeRecordSize; i++ )
    {
        EXPECT_EQ( out[i], static_cast<uint8_t>( i ) );
    }
}

TEST_F( TestNodeDataStorage, TestIterateWithLargeNodeRecords )
{
    constexpr uint32_t largeNodeRecordSize = NodeDataStorage::MaximumRecordSize;
    {
        uint8_t largeNodeRecord[largeNodeRecordSize];
        uint8_t i = 0;
        for ( auto& byte : largeNodeRecord )
        {
            byte = i++;
        }

        // Store record
        EXPECT_EQ( NodeDataStorage::StoreNodeRecord( guid1, node1, largeNodeRecordSize, largeNodeRecord ), ErrorOK );

        // Store records from set a (except the big one we just did)
        EXPECT_EQ( NodeDataStorage::StoreNodeRecord( guid1, node0, _nodeRecord1_0Size, _nodeRecord1_0_a ), ErrorOK );
        EXPECT_EQ( NodeDataStorage::StoreNodeRecord( guid2, node0, _nodeRecord2_0Size, _nodeRecord2_0_a ), ErrorOK );

        EXPECT_EQ( NodeDataStorage::CommitPending(), ErrorOK );
    }

    // Try iterating node records
    GUID28 nextGuid = GUID28( 0 );
    NodeNumber nextNode = NodeNumber( 0 );
    const uint32_t outSize = largeNodeRecordSize;
    uint8_t out[outSize];
    uint32_t dataLength = 0;
    EXPECT_EQ( NodeDataStorage::RetrieveNextNodeRecord( nextGuid, nextNode, nextGuid, nextNode, outSize, out, &dataLength ), ErrorOK );
    ASSERT_EQ( nextGuid, guid1 );
    ASSERT_EQ( nextNode, node0 );
    EXPECT_EQ( dataLength, _nodeRecord1_0Size );
    for ( uint32_t i = 0; i < _nodeRecord1_0Size; i++ )
    {
        EXPECT_EQ( out[i], _nodeRecord1_0_a[i] );
    }
    EXPECT_EQ( NodeDataStorage::RetrieveNextNodeRecord( nextGuid, nextNode, nextGuid, nextNode, outSize, out, &dataLength ), ErrorOK );
    ASSERT_EQ( nextGuid, guid1 );
    ASSERT_EQ( nextNode, node1 );
    EXPECT_EQ( dataLength, largeNodeRecordSize );
    for ( uint32_t i = 0; i < largeNodeRecordSize; i++ )
    {
        EXPECT_EQ( out[i], static_cast<uint8_t>( i ) );
    }
    EXPECT_EQ( NodeDataStorage::RetrieveNextNodeRecord( nextGuid, nextNode, nextGuid, nextNode, outSize, out, &dataLength ), ErrorOK );
    ASSERT_EQ( nextGuid, guid2 );
    ASSERT_EQ( nextNode, node0 );
    EXPECT_EQ( dataLength, _nodeRecord2_0Size );
    for ( uint32_t i = 0; i < _nodeRecord2_0Size; i++ )
    {
        EXPECT_EQ( out[i], _nodeRecord2_0_a[i] );
    }
    EXPECT_EQ( NodeDataStorage::RetrieveNextNodeRecord( nextGuid, nextNode, nextGuid, nextNode, outSize, out, &dataLength ), ErrorNoEntry );
}

TEST_F( TestNodeDataStorage, TestStoreLargeMemberMap )
{
    constexpr uint32_t largeMemberMapSize = NodeDataStorage::MaximumRecordSize;
    uint8_t largeMemberMap[largeMemberMapSize];
    uint8_t i = 0;
    for ( auto& byte : largeMemberMap )
    {
        byte = i++;
    }

    // Store record
    EXPECT_EQ( NodeDataStorage::StoreMemberMap( guid1, node0, largeMemberMapSize, largeMemberMap ), ErrorOK );
}

TEST_F( TestNodeDataStorage, TestRetrieveLargeMemberMap )
{
    constexpr uint32_t largeMemberMapSize = NodeDataStorage::MaximumRecordSize;
    {
        uint8_t largeMemberMap[largeMemberMapSize];
        uint8_t i = 0;
        for ( auto& byte : largeMemberMap )
        {
            byte = i++;
        }

        // Store record
        EXPECT_EQ( NodeDataStorage::StoreMemberMap( guid1, node0, largeMemberMapSize, largeMemberMap ), ErrorOK );
        EXPECT_EQ( NodeDataStorage::CommitPending(), ErrorOK );
    }

    // Retrieve record
    uint8_t out[largeMemberMapSize];
    uint32_t dataLength = 0;
    EXPECT_EQ( NodeDataStorage::RetrieveMemberMap( guid1, node0, largeMemberMapSize, out, &dataLength ), ErrorOK );
    EXPECT_EQ( dataLength, largeMemberMapSize );
    for ( uint32_t i = 0; i < largeMemberMapSize; i++ )
    {
        EXPECT_EQ( out[i], static_cast<uint8_t>( i ) );
    }
}

TEST_F( TestNodeDataStorage, TestIterateWithLargeMemberMaps )
{
    constexpr uint32_t largeMemberMapSize = NodeDataStorage::MaximumRecordSize;
    {
        uint8_t largeMemberMap[largeMemberMapSize];
        uint8_t i = 0;
        for ( auto& byte : largeMemberMap )
        {
            byte = i++;
        }

        // Store record
        EXPECT_EQ( NodeDataStorage::StoreMemberMap( guid1, node1, largeMemberMapSize, largeMemberMap ), ErrorOK );

        // Store records from set a (except the big one we just did)
        EXPECT_EQ( NodeDataStorage::StoreMemberMap( guid1, node0, _memberMap1_0Size, _memberMap1_0_a ), ErrorOK );
        EXPECT_EQ( NodeDataStorage::StoreMemberMap( guid2, node0, _memberMap2_0Size, _memberMap2_0_a ), ErrorOK );

        EXPECT_EQ( NodeDataStorage::CommitPending(), ErrorOK );
    }

    // Try iterating node records
    GUID28 nextGuid = GUID28( 0 );
    NodeNumber nextNode = NodeNumber( 0 );
    nextGuid = static_cast<GUID28>( 0 );
    nextNode = static_cast<NodeNumber>( 0 );
    uint8_t out[largeMemberMapSize];
    uint32_t dataLength;

    EXPECT_EQ( NodeDataStorage::RetrieveNextMemberMap( nextGuid, nextNode, nextGuid, nextNode, largeMemberMapSize, out, &dataLength ), ErrorOK );
    ASSERT_EQ( nextGuid, guid1 );
    ASSERT_EQ( nextNode, node0 );
    EXPECT_EQ( dataLength, _memberMap1_0Size );
    for ( uint32_t i = 0; i < _memberMap1_0Size; i++ )
    {
        EXPECT_EQ( out[i], _memberMap1_0_a[i] );
    }
    EXPECT_EQ( NodeDataStorage::RetrieveNextMemberMap( nextGuid, nextNode, nextGuid, nextNode, largeMemberMapSize, out, &dataLength ), ErrorOK );
    ASSERT_EQ( nextGuid, guid1 );
    ASSERT_EQ( nextNode, node1 );
    EXPECT_EQ( dataLength, largeMemberMapSize );
    for ( uint32_t i = 0; i < largeMemberMapSize; i++ )
    {
        EXPECT_EQ( out[i], static_cast<uint8_t>( i ) );
    }
    EXPECT_EQ( NodeDataStorage::RetrieveNextMemberMap( nextGuid, nextNode, nextGuid, nextNode, largeMemberMapSize, out, &dataLength ), ErrorOK );
    EXPECT_EQ( nextGuid, guid2 );
    EXPECT_EQ( nextNode, node0 );
    EXPECT_EQ( dataLength, _memberMap2_0Size );
    for ( uint32_t i = 0; i < _memberMap2_0Size; i++ )
    {
        EXPECT_EQ( out[i], _memberMap2_0_a[i] );
    }
    EXPECT_EQ( NodeDataStorage::RetrieveNextMemberMap( nextGuid, nextNode, nextGuid, nextNode, largeMemberMapSize, out, &dataLength ), ErrorNoEntry );
}
