/// Test the SoftwareUpdateProcedure
///

// Includes
#include "gtest/gtest.h"
#include "SoftwareUpdateProcedure.h"
#include "HJNetworkComms/NetworkStack.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJIdentity/NodeIdentity.h"

#include "SoftwareCompatibilityChecker.h"
#include "SupportOperationsController.h"

#include "Generated/NetworkMap.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Comms::Network;
using namespace HamJet::RTE::Timing;

class TestSoftwareUpdateProcedure : public testing::Test
{
public:
    void SetUp()
    {
        SoftwareCompatibilityChecker::_softwareUpdateFailureNodeCount = 0;
        ClearNodeTable();
        pProcedure = new SoftwareUpdateProcedure();
    }

    void TearDown()
    {
        ClearNodeTable();
        delete pProcedure;
    }

    // The software update procedure for all tests.
    static SoftwareUpdateProcedure* pProcedure;

protected:
    // This should be kept identical to the one lives in SoftwareUpdateProcedure.h
    static constexpr uint_fast8_t _MaximumRetryCount = 2;
    const GUID32 _LocalConsoleNodeOnNetwork0 = Convert::ToNodeGUID( HamJet::Characteristics::Identity::NodeIdentity::UnitGUID(), 1 );
    const GUID32 _LocalConsoleNodeOnNetwork1 = Convert::ToNodeGUID( HamJet::Characteristics::Identity::NodeIdentity::UnitGUID(), 0 );

    void AddNode( GUID32 nodeGUID, NetworkPortReference seenNetwork )
    {
        SoftwareCompatibilityChecker::_nodeTable.Add( SoftwareCompatibilityChecker::DiscoveredNode( nodeGUID, seenNetwork ) );
    }

    void ClearNodeTable()
    {
        SoftwareCompatibilityChecker::_nodeTable.Clear();
    }

    void RunToStopSystem()
    {
        // 1
        pProcedure->Start();
        EXPECT_EQ( pProcedure->Operation(), SupportOperation::ScanProgramImages );

        // 2
        SupportOperationsSync feedbackSync( pProcedure->Operation(), PercentageShort::OK, GUID28::None, GUID28::None, GUID32( 1 ), Discrete::NotFitted, 0 );
        pProcedure->Update( feedbackSync );
        EXPECT_EQ( pProcedure->Operation(), SupportOperation::OverrideSystem );

        // 3
        feedbackSync.Operation = pProcedure->Operation();
        pProcedure->Update( feedbackSync );
        EXPECT_EQ( pProcedure->Operation(), SupportOperation::StopSystem );
    }

    void RunToIdentifyAndProgramNodeOnNetwork0()
    {
        RunToStopSystem();

        SupportOperationsSync feedbackSync( pProcedure->Operation(), PercentageShort::OK, GUID28::None, GUID28::None, GUID32( 1 ), Discrete::NotFitted, 0 );
        // 4
        feedbackSync.Operation = pProcedure->Operation();
        pProcedure->Update( feedbackSync );
        EXPECT_EQ( pProcedure->Operation(), SupportOperation::DoResetOnNetwork0ExceptLocalConsoleNode );

        // 5
        feedbackSync.Operation = pProcedure->Operation();
        pProcedure->Update( feedbackSync );
        EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork0 );
    }
};
HJ_CONTAINS_DEATH( TestSoftwareUpdateProcedure );
SoftwareUpdateProcedure* TestSoftwareUpdateProcedure::pProcedure;

// Mock the node table so we can modify the nodes for our testing.
SoftwareCompatibilityChecker::NodeTable SoftwareCompatibilityChecker::_nodeTable;

// Mock the operation to always points to our operation.
SupportOperation SupportOperationsController::Operation()
{
    return TestSoftwareUpdateProcedure::pProcedure->Operation();
}

// Mock our node GUID
HamJet::Types::HJTypes::GUID28 HamJet::Characteristics::Identity::NodeIdentity::UnitGUID()
{
    return GUID28(666);
}

HJ_DEATH_TEST_F( TestSoftwareUpdateProcedure, TestStarting )
{
    // WHEN 1: Start software update with an empty node table
    // THEN 1: Debug Assert!
    // WHEN 2: Start software update with a non-empty node table
    // THEN 2: Operation becomes Scan Program Images

    // 1
    ClearNodeTable();
    ASSERT_HJ_DEBUG_ASSERTS( pProcedure->Start() );

    // 2
    AddNode( GUID32( 1 ), NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );
    pProcedure->Start();
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::ScanProgramImages );
    EXPECT_EQ( pProcedure->Progress(), 0 );
}

TEST_F( TestSoftwareUpdateProcedure, TestEnterProgramming )
{
    // WHEN 1: Start software update with a non-empty node table
    // THEN 1: Operation becomes Scan Program Images
    // WHEN 2: feedbackSync received with progress=OK
    // THEN 2: Operation becomes Override System
    // WHEN 3: feedbackSync received with progress=OK
    // THEN 3: Operation becomes Stop System
    // WHEN 4: feedbackSync received with progress=OK
    // THEN 4: Operation becomes Do Reset On Network0 Except Local Console Node
    // WHEN 5: feedbackSync received with progress=OK
    // THEN 5: Operation becomes Identify and Program Node On Network0

    AddNode( GUID32( 1 ), NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );

    RunToIdentifyAndProgramNodeOnNetwork0();
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + ( 4 * 2 ) + 2 );
}

TEST_F( TestSoftwareUpdateProcedure, TestProgrammingSingleNodeOnNetwork0 )
{
    // WHEN 1: Run To Identify And Program Node On Network0
    // THEN 1: Procedure is at IdentifyAndProgramNodeOnNetwork0
    // WHEN 2: Node programmed OK
    // THEN 2: Procedure is at WaitForNetworkExitBoot
    // WHEN 3: feedbackSync received with progress=OK
    // THEN 3: Procedure is at ReportSuccess

    // 1
    AddNode( GUID32( 1 ), NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );
    RunToIdentifyAndProgramNodeOnNetwork0();

    // 2 Programmed OK
    SupportOperationsSync feedbackSync( pProcedure->Operation(), PercentageShort::OK, GUID28::None, GUID28::None, GUID32( 1 ), Discrete::NotFitted, 0 );
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::WaitForNetworkExitBoot );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 4 + 2 + 4 + 66 );

    // 3
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::ReportSuccess );
}

TEST_F( TestSoftwareUpdateProcedure, TestProgrammingOneLocalSDUConsoleNodeOnNetwork0 )
{
    // WHEN 1: Run To Stop System and feedbackSync received with progress=OK
    // THEN 1: Procedure is at Do Reset On Network 0
    // WHEN 2: feedbackSync received with progress=OK
    // THEN 2: Procedure is at IdentifyAndProgramNodeOnNetwork0
    // WHEN 3: Node programmed OK
    // THEN 3: Procedure is at WaitForNetworkExitBoot
    // WHEN 4: feedbackSync received with progress=OK
    // THEN 4: Procedure is at ReportSuccess

    AddNode( _LocalConsoleNodeOnNetwork0,
             NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );

    RunToStopSystem();

    // 1
    SupportOperationsSync feedbackSync( pProcedure->Operation(), PercentageShort::OK, GUID28::None, GUID28::None, _LocalConsoleNodeOnNetwork0, Discrete::NotFitted, 0 );
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::DoResetOnNetwork0 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 );

    // 2
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork0 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 4 );

    // 3
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::WaitForNetworkExitBoot );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 4 + 66 + 2 + 4 );

    // 4
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::ReportSuccess );
}

TEST_F( TestSoftwareUpdateProcedure, TestProgrammingMultipleNodesOnNetwork0 )
{
    // WHEN 1: Run To Identify And Program Node On Network0
    // THEN 1: Procedure is at IdentifyAndProgramNodeOnNetwork0
    // WHEN 2: One node programmed OK
    // THEN 2: Procedure is at IdentifyAndProgramNodeOnNetwork0
    // WHEN 3: Second node programmed OK
    // THEN 3: Procedure is at WaitForNetworkExitBoot
    // WHEN 4: feedbackSync received with progress=OK
    // THEN 4: Procedure is at ReportSuccess

    // 1
    AddNode( GUID32( 1 ), NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );
    AddNode( GUID32( 2 ), NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );
    RunToIdentifyAndProgramNodeOnNetwork0();

    // 2
    SupportOperationsSync feedbackSync( pProcedure->Operation(), PercentageShort::OK, GUID28::None, GUID28::None, GUID32( 1 ), Discrete::NotFitted, 0 );
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork0 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + ( 4 * 2 ) + 2 + 66/2 );

    // 3
    feedbackSync.ProgrammingNodeGUID = GUID32( 2 );
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::WaitForNetworkExitBoot );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + ( 4 * 2 ) + 2 + 66 );

    // 4
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::ReportSuccess );
}

TEST_F( TestSoftwareUpdateProcedure, TestProgrammingMultipleNodesOnNetwork0IncludingLocalConsoleNode )
{
    // WHEN 1: Run To Stop System and feedbackSync received with progress=OK
    // THEN 1: Procedure is at DoResetOnNetwork0
    // WHEN 2: feedbackSync received with progress=OK
    // THEN 2: Procedure is at IdentifyAndProgramNodeOnNetwork0
    // WHEN 3: Local Console Node programmed OK
    // THEN 3: Procedure is at WaitForNetworkExitBoot
    // WHEN 4: feedbackSync received with progress=OK
    // THEN 4: Procedure is at DoResetOnNetwork0ExceptLocalConsoleNode
    // WHEN 5: feedbackSync received with progress=OK
    // THEN 5: Procedure is at IdentifyAndProgramNodeOnNetwork0
    // WHEN 6: Node 2 programmed OK
    // THEN 6: Procedure is at WaitForNetworkExitBoot
    // WHEN 7: feedbackSync received with progress=OK
    // THEN 7: Procedure is at ReportSucces

    AddNode( _LocalConsoleNodeOnNetwork0, NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );
    AddNode( GUID32( 2 ), NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );
    RunToStopSystem();

    // 1
    SupportOperationsSync feedbackSync( pProcedure->Operation(), PercentageShort::OK, GUID28::None, GUID28::None, _LocalConsoleNodeOnNetwork0, Discrete::NotFitted, 0 );
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::DoResetOnNetwork0 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 );

    // 2
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork0 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 4 );

    // 3
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::WaitForNetworkExitBoot );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 4 + 66/2 );

    // 4
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::DoResetOnNetwork0ExceptLocalConsoleNode );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 4 + 66/2 + 2 );

    // 5
    feedbackSync.ProgrammingNodeGUID = GUID32( 2 );
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork0 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 4 + 66 / 2 + 2 + 4 );

    // 6
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::WaitForNetworkExitBoot );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 4 + 66 + 2 + 4 );

    // 7
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::ReportSuccess );
}

TEST_F( TestSoftwareUpdateProcedure, TestProgrammingSingleNodeOnNetwork1 )
{
    // WHEN 1: Run To Stop System and feedbackSync received with progress=OK
    // THEN 1: Procedure is at DoResetOnNetwork1ExceptLocalConsoleNode
    // WHEN 2: feedbackSync received with progress=OK
    // THEN 2: Procedure is at IdentifyAndProgramNodeOnNetwork1
    // WHEN 3: Node 1 programmed OK
    // THEN 3: Procedure is at WaitForNetworkExitBoot
    // WHEN 4: feedbackSync received with progress=OK
    // THEN 4: Operation becomes ReportSuccess

    AddNode( GUID32( 1 ), NetworkStack::NetworkReference( NetworkPortID::SystemNetwork1 ) );
    RunToStopSystem();

    // 1
    SupportOperationsSync feedbackSync( pProcedure->Operation(), PercentageShort::OK, GUID28::None, GUID28::None, GUID32( 1 ), Discrete::NotFitted, 0 );
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::DoResetOnNetwork1ExceptLocalConsoleNode );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 4 + 2 );

    // 2
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork1 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 4 + 2 + 4 );

    // 3
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::WaitForNetworkExitBoot );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 4 + 2 + 4 + 66 );

    // 4
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::ReportSuccess );
}

TEST_F( TestSoftwareUpdateProcedure, TestProgrammingOneLocalSDUConsoleNodeOnNetwork1 )
{
    // WHEN 1: Run To Stop System and feedbackSync received with progress=OK
    // THEN 1: Procedure is at DoResetOnNetwork1
    // WHEN 2: feedbackSync received with progress=OK
    // THEN 2: Procedure is at IdentifyAndProgramNodeOnNetwork1
    // WHEN 3: Local Console Node programmed OK
    // THEN 3: Procedure is at WaitForNetworkExitBoot
    // WHEN 4: feedbackSync received with progress=OK
    // THEN 4: Operation becomes ReportSuccess

    AddNode( _LocalConsoleNodeOnNetwork1, NetworkStack::NetworkReference( NetworkPortID::SystemNetwork1 ) );
    RunToStopSystem();

    // 1
    SupportOperationsSync feedbackSync( pProcedure->Operation(), PercentageShort::OK, GUID28::None, GUID28::None, _LocalConsoleNodeOnNetwork1, Discrete::NotFitted, 0 );
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::DoResetOnNetwork1 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 );

    // 2
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork1 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 4 );

    // 3
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::WaitForNetworkExitBoot );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 4 + 66 + 2 + 4 );

    // 4
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::ReportSuccess );
}

TEST_F( TestSoftwareUpdateProcedure, TestProgrammingMultipleNodesOnNetwork0WithFailure )
{
    // WHEN 1: 3 network1 nodes in the talbe. Run To Identify And Program Node On Network0
    // THEN 1: Procedure is at IdentifyAndProgramNodeOnNetwork0
    // WHEN 2: One node programmed OK
    // THEN 2: Procedure is at IdentifyAndProgramNodeOnNetwork0
    // WHEN 3: Second node programmed Failed
    // THEN 3: Retry 1 and 2. Procedure goes back to DoResetOnNetwork0ExceptLocalConsoleNode
    // WHEN 4: Retry 3 and programming failed
    // THEN 4: Move on to the next node
    // WHEN 5: Node 3 programmed OK
    // THEN 5: Procedure is at WaitForNetworkExitBoot
    // WHEN 6: feedbackSync received with progress=OK
    // THEN 6: Procedure is at ReportFailure

    AddNode( GUID32( 1 ), NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );
    AddNode( GUID32( 2 ), NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );
    AddNode( GUID32( 3 ), NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );
    // 1
    RunToIdentifyAndProgramNodeOnNetwork0();

    // 2
    SupportOperationsSync feedbackSync( pProcedure->Operation(), PercentageShort::OK, GUID28::None, GUID28::None, GUID32( 1 ), Discrete::NotFitted, 0 );
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork0 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + ( 4 * 2 ) + 2 + 66 / 3 );

    feedbackSync.ProgrammingNodeGUID = GUID32( 2 );
    // 3 Allows two retries.
    for ( uint32_t retryCount = 0; retryCount < _MaximumRetryCount; retryCount++ )
    {
        feedbackSync.Progress = PercentageShort::Error;
        feedbackSync.Operation = pProcedure->Operation();
        pProcedure->Update( feedbackSync );
        EXPECT_EQ( pProcedure->Operation(), SupportOperation::DoResetOnNetwork0ExceptLocalConsoleNode );
        EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 4 + 2 + 66 / 3 );

        feedbackSync.Progress = PercentageShort::OK;
        feedbackSync.Operation = pProcedure->Operation();
        pProcedure->Update( feedbackSync );
        EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork0 );
        EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + ( 4 * 2 ) + 2 + 66 / 3 );
    }

    // 4 Move on to the next node on the third failure
    feedbackSync.Progress = PercentageShort::Error;
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork0 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + ( 4 * 2 ) + 2 + 66 * 2 / 3 );

    // 5
    feedbackSync.ProgrammingNodeGUID = GUID32( 3 );
    feedbackSync.Progress = PercentageShort::OK;
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::WaitForNetworkExitBoot );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + ( 4 * 2 ) + 2 + 66 );

    // 6
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::ReportFailure );
}

TEST_F( TestSoftwareUpdateProcedure, TestProgrammingMultipleNodesOnNetwork0WithFailureOnLocalConsoleNode )
{
    // WHEN 1: Run To Stop System and feedbackSync received with progress=OK
    // THEN 1: Procedure is at DoResetOnNetwork0
    // WHEN 2: feedbackSync received with progress=OK
    // THEN 2: Procedure is at IdentifyAndProgramNodeOnNetwork0
    // WHEN 3: Local Console Node programmed Failed
    // THEN 3: Retry 1 and 2. Procedure goes back to DoResetOnNetwork0
    // WHEN 4: Retry 3 and programming failed
    // THEN 4: Procedure is at WaitForNetworkExitBoot
    // WHEN 5: feedbackSync received with progress=OK
    // THEN 5: Procedure is at ResporFailure

    AddNode( _LocalConsoleNodeOnNetwork0, NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );
    AddNode( GUID32( 2 ), NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );
    AddNode( GUID32( 3 ), NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );
    RunToStopSystem();

    // 1
    SupportOperationsSync feedbackSync( pProcedure->Operation(), PercentageShort::OK, GUID28::None, GUID28::None, _LocalConsoleNodeOnNetwork0, Discrete::NotFitted, 0 );
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::DoResetOnNetwork0 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 );

    // 2
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork0 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 4 );

    feedbackSync.ProgrammingNodeGUID = GUID32( 2 );
    // 3 Allows two retries.
    for ( uint32_t retryCount = 0; retryCount < _MaximumRetryCount; retryCount++ )
    {
        feedbackSync.Progress = PercentageShort::Error;
        feedbackSync.Operation = pProcedure->Operation();
        pProcedure->Update( feedbackSync );
        EXPECT_EQ( pProcedure->Operation(), SupportOperation::DoResetOnNetwork0 );
        EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 );

        feedbackSync.Progress = PercentageShort::OK;
        feedbackSync.Operation = pProcedure->Operation();
        pProcedure->Update( feedbackSync );
        EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork0 );
        EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 4 );
    }

    // 4
    // Failed on the last chance!
    // Cannot program the local console node! Give up programming this network.
    // Before exiting, we wait for local console node exit boot.
    feedbackSync.Progress = PercentageShort::Error;
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::WaitForNetworkExitBoot );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 4 + 66 / 3 + 2 + 4 );

    // 5
    feedbackSync.Progress = PercentageShort::OK;
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::ReportFailure );
}

TEST_F( TestSoftwareUpdateProcedure, TestProgrammingNodesOnBothNetworks )
{
    // WHEN 1: 1 network0 and network1 nodes in the talbe. Run To Identify And Program Node On Network0
    // THEN 1: Procedure is at IdentifyAndProgramNodeOnNetwork0
    // WHEN 2: Programmed OK
    // THEN 2: Procedure is at DoResetOnNetwork1ExceptLocalConsoleNode
    // WHEN 3: feedbackSync received with progress=OK
    // THEN 3: Procedure is at WaitForNetworkExitBoot
    // WHEN 4: feedbackSync received with progress=OK
    // THEN 4: Procedure is at IdentifyAndProgramNodeOnNetwork1
    // WHEN 5: feedbackSync received with progress=OK
    // THEN 5: Procedure is at WaitForNetworkExitBoot
    // WHEN 6: feedbackSync received with progress=OK
    // THEN 6: Procedure is at ReportSuccess

    // 1
    AddNode( GUID32( 1 ), NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );
    AddNode( GUID32( 2 ), NetworkStack::NetworkReference( NetworkPortID::SystemNetwork1 ) );
    RunToIdentifyAndProgramNodeOnNetwork0();
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 1 + 2 );

    // 2
    SupportOperationsSync feedbackSync( pProcedure->Operation(), PercentageShort::OK, GUID28::None, GUID28::None, GUID32( 1 ), Discrete::NotFitted, 0 );
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::WaitForNetworkExitBoot );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 1 + 2 + 66 / 2 );

    // 3
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::DoResetOnNetwork1ExceptLocalConsoleNode );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 1 + 2 + 66 / 2 + 1 + 2 + 1 );

    // 4
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork1 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 1 + 2 + 66 / 2 + 1 + 2 + 1 + 2 );

    // 5
    feedbackSync.Operation = pProcedure->Operation();
    feedbackSync.ProgrammingNodeGUID = GUID32(2);
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::WaitForNetworkExitBoot );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 1 + 2 + 66 + 1 + 2 + 1 + 2 );

    // 6
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::ReportSuccess );
}

TEST_F( TestSoftwareUpdateProcedure, TestProgrammingNodesOnBothNetworksWithOneLocalConsoleNode )
{
    // WHEN 1: Run To Stop System and feedbackSync received with progress=OK
    // THEN 1: Procedure is at DoResetOnNetwork0
    // WHEN 2: feedbackSync received with progress=OK
    // THEN 2: Procedure is at IdentifyAndProgramNodeOnNetwork0
    // WHEN 3: Local Console Node programmed OK
    // THEN 3: Procedure is at WaitForNetworkExitBoot
    // WHEN 4: feedbackSync received with progress=OK
    // THEN 4: Procedure is at DoResetOnNetwork1ExceptLocalConsoleNode
    // WHEN 5: feedbackSync received with progress=OK
    // THEN 5: Procedure is at IdentifyAndProgramNodeOnNetwork1
    // WHEN 6: Node 2 programmed OK
    // THEN 6: Procedure is at WaitForNetworkExitBoot
    // WHEN 7: feedbackSync received with progress=OK
    // THEN 7: Operation becomes ReportSuccess

    AddNode( _LocalConsoleNodeOnNetwork0, NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );
    AddNode( GUID32( 2 ), NetworkStack::NetworkReference( NetworkPortID::SystemNetwork1 ) );
    RunToStopSystem();

    // 1
    SupportOperationsSync feedbackSync( pProcedure->Operation(), PercentageShort::OK, GUID28::None, GUID28::None, _LocalConsoleNodeOnNetwork0, Discrete::NotFitted, 0 );
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::DoResetOnNetwork0 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 );

    // 2
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork0 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 );

    // 3
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::WaitForNetworkExitBoot );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 66 / 2 + 1 + 2 );

    // 4
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::DoResetOnNetwork1ExceptLocalConsoleNode );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 66 / 2 + 1 + 2 + 1 + 2 + 1 );

    // 5
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork1 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 66 / 2 + 1 + 2 + 1 + 2 + 1 + 2 );

    // 6
    feedbackSync.Operation = pProcedure->Operation();
    feedbackSync.ProgrammingNodeGUID = GUID32( 2 );
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::WaitForNetworkExitBoot );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 66 + 1 + 2 + 1 + 2 + 1 + 2 );

    // 7
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::ReportSuccess );
}

TEST_F( TestSoftwareUpdateProcedure, TestProgrammingNodesOnBothNetworksWithBothLocalConsoleNodes )
{
    // WHEN 1: Run To Stop System and feedbackSync received with progress=OK
    // THEN 1: Procedure is at DoResetOnNetwork0
    // WHEN 2: feedbackSync received with progress=OK
    // THEN 2: Procedure is at IdentifyAndProgramNodeOnNetwork0
    // WHEN 3: Local Console Node programmed OK
    // THEN 3: Procedure is at WaitForNetworkExitBoot
    // WHEN 4: feedbackSync received with progress=OK
    // THEN 4: Procedure is at DoResetOnNetwork1
    // WHEN 5: feedbackSync received with progress=OK
    // THEN 5: Procedure is at IdentifyAndProgramNodeOnNetwork1
    // WHEN 6: Local Console Node programmed OK
    // THEN 6: Procedure is at WaitForNetworkExitBoot
    // WHEN 7: feedbackSync received with progress=OK
    // THEN 7: Procedure is at ReportSuccess

    AddNode( _LocalConsoleNodeOnNetwork0, NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );
    AddNode( _LocalConsoleNodeOnNetwork1, NetworkStack::NetworkReference( NetworkPortID::SystemNetwork1 ) );
    RunToStopSystem();

    // 1
    SupportOperationsSync feedbackSync( pProcedure->Operation(), PercentageShort::OK, GUID28::None, GUID28::None, _LocalConsoleNodeOnNetwork0, Discrete::NotFitted, 0 );
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::DoResetOnNetwork0 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 );

    // 2
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork0 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 );

    // 3
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::WaitForNetworkExitBoot );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 66 / 2 + 1 + 2 );

    // 4
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::DoResetOnNetwork1 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 66 / 2 + 1 + 2 + 1 );

    // 5
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork1 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 66 / 2 + 1 + 2 + 1 + 2 );

    // 6
    feedbackSync.Operation = pProcedure->Operation();
    feedbackSync.ProgrammingNodeGUID = _LocalConsoleNodeOnNetwork1;
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::WaitForNetworkExitBoot );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 2 * 66 / 2 + 1 + 2 + 1 + 2 + 1 + 2 );

    // 7
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::ReportSuccess );
}

TEST_F( TestSoftwareUpdateProcedure, TestProgrammingNodesOnBothNetworksWithFailure )
{
    // WHEN 1: 1 network0 and network1 nodes in the talbe. Run To Identify And Program Node On Network0
    // THEN 1: Procedure is at IdentifyAndProgramNodeOnNetwork0
    // WHEN 2: Programmed Failed
    // THEN 2: Retry 1 and 2. Procedure goes back to DoResetOnNetwork0ExceptLocalConsoleNode
    // WHEN 3: Retry 3 and programming failed
    // THEN 3: Procedure is at WaitForNetworkExitBoot
    // WHEN 4: feedbackSync received with progress=OK
    // THEN 4: Procedure is at DoResetOnNetwork1ExceptLocalConsoleNode
    // WHEN 4: feedbackSync received with progress=OK
    // THEN 4: Procedure is at IdentifyAndProgramNodeOnNetwork1
    // WHEN 6: Node 2 Programmed OK
    // THEN 6: Procedure is at WaitForNetworkExitBoot
    // WHEN 7: feedbackSync received with progress=OK
    // THEN 7: Procedure is at ReportFailure

    AddNode( GUID32( 1 ), NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );
    AddNode( GUID32( 2 ), NetworkStack::NetworkReference( NetworkPortID::SystemNetwork1 ) );
    // 1
    RunToIdentifyAndProgramNodeOnNetwork0();
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 1 + 2 );

    // Programmed failed
    SupportOperationsSync feedbackSync( pProcedure->Operation(), PercentageShort::Error, GUID28::None, GUID28::None, GUID32( 1 ), Discrete::NotFitted, 0 );
    // 2 Allows two retries.
    for ( uint32_t retryCount = 0; retryCount < _MaximumRetryCount; retryCount++ )
    {
        feedbackSync.Progress = PercentageShort::Error;
        feedbackSync.Operation = pProcedure->Operation();
        pProcedure->Update( feedbackSync );
        EXPECT_EQ( pProcedure->Operation(), SupportOperation::DoResetOnNetwork0ExceptLocalConsoleNode );
        EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 1 );

        feedbackSync.Progress = PercentageShort::OK;
        feedbackSync.Operation = pProcedure->Operation();
        pProcedure->Update( feedbackSync );
        EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork0 );
        EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 1 + 2 );
    }

    // 3
    // Move on
    feedbackSync.Progress = PercentageShort::Error;
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::WaitForNetworkExitBoot );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 1 + 2 + 66 / 2 );

    // 4
    feedbackSync.Progress = PercentageShort::OK;
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::DoResetOnNetwork1ExceptLocalConsoleNode );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 1 + 2 + 66 / 2 + 1 + 2 + 1 );

    // 5
    feedbackSync.Operation = pProcedure->Operation();
    feedbackSync.ProgrammingNodeGUID = GUID32( 2 );
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork1 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 1 + 2 + 66 / 2 + 1 + 2 + 1 + 2 );

    // 6
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::WaitForNetworkExitBoot );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 1 + 2 + 66 + 1 + 2 + 1 + 2 );

    // 7
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::ReportFailure );
}

TEST_F( TestSoftwareUpdateProcedure, TestProgrammingNodesOnBothNetworksWithFailureOnOneLocalConsoleNode )
{
    // WHEN 1: Run To Stop System and feedbackSync received with progress=OK
    // THEN 1: Procedure is at DoResetOnNetwork0
    // WHEN 2: feedbackSync received with progress=OK
    // THEN 2: Procedure is at IdentifyAndProgramNodeOnNetwork0
    // WHEN 3: Local Console Node programmed Failed
    // THEN 3: Retry 1 and 2. Procedure goes back to DoResetOnNetwork0
    // WHEN 4: Retry 3 and programming failed
    // THEN 4: Procedure is at WaitForNetworkExitBoot
    // WHEN 5: feedbackSync received with progress=OK
    // THEN 5: Procedure is at DoResetOnNetwork1ExceptLocalConsoleNode
    // WHEN 6: Node 2 programmed OK
    // THEN 6: Procedure is at WaitForNetworkExitBoot
    // WHEN 7: feedbackSync received with progress=OK
    // THEN 7: Procedure is at ReportFailure

    AddNode( _LocalConsoleNodeOnNetwork0, NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );
    AddNode( GUID32( 2 ), NetworkStack::NetworkReference( NetworkPortID::SystemNetwork1 ) );
    RunToStopSystem();

    // 1
    SupportOperationsSync feedbackSync( pProcedure->Operation(), PercentageShort::OK, GUID28::None, GUID28::None, _LocalConsoleNodeOnNetwork0, Discrete::NotFitted, 0 );
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::DoResetOnNetwork0 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 );

    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork0 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 );

    feedbackSync.ProgrammingNodeGUID = GUID32( 2 );
    // 2 Allows two retries.
    for ( uint32_t retryCount = 0; retryCount < _MaximumRetryCount; retryCount++ )
    {
        feedbackSync.Progress = PercentageShort::Error;
        feedbackSync.Operation = pProcedure->Operation();
        pProcedure->Update( feedbackSync );
        EXPECT_EQ( pProcedure->Operation(), SupportOperation::DoResetOnNetwork0 );
        EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 );

        feedbackSync.Progress = PercentageShort::OK;
        feedbackSync.Operation = pProcedure->Operation();
        pProcedure->Update( feedbackSync );
        EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork0 );
        EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 );
    }

    // 3
    // Failed on the last chance!
    // Cannot program the local console node0! Move on the network1.
    feedbackSync.Progress = PercentageShort::Error;
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::WaitForNetworkExitBoot );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 66/2 + 1 + 2 );

    // 4
    feedbackSync.Progress = PercentageShort::OK;
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::DoResetOnNetwork1ExceptLocalConsoleNode );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 66 / 2 + 1 + 2 + 1 + 2 + 1 );

    // 5
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::IdentifyAndProgramNodeOnNetwork1 );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 66 / 2 + 1 + 2 + 1 + 2 + 1 + 2 );

    // 6
    feedbackSync.Operation = pProcedure->Operation();
    feedbackSync.ProgrammingNodeGUID = GUID32( 2 );
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::WaitForNetworkExitBoot );
    EXPECT_EQ( pProcedure->Progress(), 2 + 10 + 10 + 2 + 66 + 1 + 2 + 1 + 2 + 1 + 2 );

    // 7
    feedbackSync.Operation = pProcedure->Operation();
    pProcedure->Update( feedbackSync );
    EXPECT_EQ( pProcedure->Operation(), SupportOperation::ReportFailure );
}