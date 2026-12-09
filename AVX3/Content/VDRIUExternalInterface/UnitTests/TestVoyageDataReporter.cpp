/// Test the VoyageDataReporter
///

// Includes
#include "gtest/gtest.h"
#include "VoyageDataReporter.h"

#include "AVX3Types/Types.h"
#include "NMEA0183Protocol/Protocol.h"
#include "HJHAL/Dummies/MockUSARTDriver.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols::NMEA0183Protocol;
using namespace HamJet::Protocols::BaseProtocol;
using namespace HamJet::Drivers;
using namespace HamJet::Models::SystemModels::AVX3;

// Mocked Parameters
VoyageDataReportMode MockedReportMode = VoyageDataReportMode::Both;
HamJet::Types::NMEA0183Types::TalkerID MockedVoyageDataTalkerID = HamJet::Types::NMEA0183Types::TalkerID::PropulsionMachineryIncludingRemoteControlSystem;

class TestVoyageDataReporter : public testing::Test
{
public:
    void SetUp()
    {
        _serial1.TxData.Reset();
        _serial2.TxData.Reset();

        // Default to Both
        MockedReportMode = VoyageDataReportMode::Both;
    }

    void TearDown()
    {
    }
protected:
    MockUSARTDriver _serial1;
    MockUSARTDriver _serial2;
};

VoyageDataReportMode VDRIUExternalInterfaceParameters::ReportMode() { return MockedReportMode; };
HamJet::Types::NMEA0183Types::TalkerID VDRIUExternalInterfaceParameters::VoyageDataTalkerID() { return MockedVoyageDataTalkerID; };

TEST_F( TestVoyageDataReporter, TestSingleReport )
{
    // WHEN 1: Create a single capacity reporter, ask it to report without assigning jobs.
    // THEN 1: Reporter has no pending jobs. Nothing is sent.
    // WHEN 2: Assign jobs to reporter then ask it to report.
    // THEN 2: Data is sent.
    // WHEN 3: Reporter is asked to report again.
    // THEN 3: Reporter has no pending jobs. Nothing is sent.
    // WHEN 4: Output buffers are full. Reporter is assigned jobs and asked to report.
    // THEN 4: Report() returns false, indicating tx buffer is full. Reporter still has pending jobs.

    // 1
    VoyageDataReporter<RudderOrderAngle, 1> rudderOrderAngleReporter;
    rudderOrderAngleReporter.Config( &_serial1, &_serial2, 1, VoyageDataSentenceRate::FourHertz );

    EXPECT_EQ( rudderOrderAngleReporter.HasPendingJobs(), false );
    EXPECT_EQ( rudderOrderAngleReporter.Report(), true);
    EXPECT_EQ( _serial1.TxData.Count(), 0 );
    EXPECT_EQ( _serial2.TxData.Count(), 0 );

    // 2
    rudderOrderAngleReporter.AssignJobs();
    EXPECT_EQ( rudderOrderAngleReporter.HasPendingJobs(), true );

    EXPECT_EQ( rudderOrderAngleReporter.Report(), true );
    EXPECT_EQ( rudderOrderAngleReporter.HasPendingJobs(), false );

    EXPECT_GT( _serial1.TxData.Count(), ( uint32_t )0 );
    EXPECT_GT( _serial2.TxData.Count(), ( uint32_t )0 );

    // Data is out on the wire!
    _serial1.Flush();
    _serial2.Flush();

    // 3
    EXPECT_EQ( rudderOrderAngleReporter.HasPendingJobs(), false );
    EXPECT_EQ( rudderOrderAngleReporter.Report(), true );
    EXPECT_EQ( _serial1.TxData.Count(), ( uint32_t )0 );
    EXPECT_EQ( _serial2.TxData.Count(), ( uint32_t )0 );

    // 4
    // Fill up the buffers
    uint8_t mockedData[MockUSARTDriver::TxBuffSize] = {0};
    _serial1.Write( mockedData, MockUSARTDriver::TxBuffSize );
    _serial2.Write( mockedData, MockUSARTDriver::TxBuffSize );

    rudderOrderAngleReporter.AssignJobs();
    EXPECT_EQ( rudderOrderAngleReporter.HasPendingJobs(), true );
    EXPECT_EQ( rudderOrderAngleReporter.Report(), false );
    EXPECT_EQ( rudderOrderAngleReporter.HasPendingJobs(), true );
}

TEST_F( TestVoyageDataReporter, TestMultiPropulsionLineReporting )
{
    // WHEN 1: A multi propulsion line reporter is created and system is bound to 4 propulsion lines.
    //         Output buffers are filled up with one message space left.
    //         Jobs are assgined and report is requested.
    // THEN 1: Report returns false, indicating tx buffer is full and reporter still has pending jobs to do.
    //         Each output buffer has less than one message space left.
    // WHEN 2: Output buffers are now empty. Keep asking the reporter to report until it has no pending jobs.
    // THEN 2: Reporter has pending jobs before WHEN2 and no pending jobs after WHEN2.

    // 1
    VoyageDataReporter<PropulsionRemoteControl, SystemConstraints::MaximumPropulsionLines> propulsionRemoteControlReporter;
    propulsionRemoteControlReporter.Config( &_serial1, &_serial2, 4, VoyageDataSentenceRate::FourHertz );

    // The default constructed sentence will be empty but this test needs the sentence to be big enough to not fit
    // So populate with the big data
    for ( auto& sentence : propulsionRemoteControlReporter.VoyageData )
    {
         sentence.ThrottleDemand = HamJet::Types::NMEA0183Types::PercentageUnipolar::Maximum;
         sentence.ThrottleDemandIsValid = HamJet::Types::NMEA0183Types::ValidState::True;
         sentence.RPMFeedback = HamJet::Types::NMEA0183Types::RPMBipolar::Maximum;
         sentence.RPMFeedbackIsValid = HamJet::Types::NMEA0183Types::RPMValidState::True;
         sentence.ReverseDemand = HamJet::Types::NMEA0183Types::PercentageBipolar::Maximum;
         sentence.ReverseDemandIsValid = HamJet::Types::NMEA0183Types::PercentageValidState::True;
         sentence.InControlStation = HamJet::Types::NMEA0183Types::ControlStationID::Maximum;
    }

    VoyageDataReporterHelper::InitNMEA0183JetIDs( propulsionRemoteControlReporter, 4 );

    uint8_t mockedData[MockUSARTDriver::TxBuffSize - PropulsionRemoteControl::MaxEncodedSize] = { 0 };
    _serial1.Write( mockedData, MockUSARTDriver::TxBuffSize - PropulsionRemoteControl::MaxEncodedSize );
    _serial2.Write( mockedData, MockUSARTDriver::TxBuffSize - PropulsionRemoteControl::MaxEncodedSize );

    propulsionRemoteControlReporter.AssignJobs();
    EXPECT_EQ( propulsionRemoteControlReporter.HasPendingJobs(), true );
    EXPECT_EQ( propulsionRemoteControlReporter.Report(), false );
    EXPECT_EQ( propulsionRemoteControlReporter.HasPendingJobs(), true );
    EXPECT_LT( _serial1.TxData.Available(), PropulsionRemoteControl::MaxEncodedSize );
    EXPECT_LT( _serial2.TxData.Available(), PropulsionRemoteControl::MaxEncodedSize );

    // Data is out on the wire!
    _serial1.Flush();
    _serial2.Flush();

    // 2
    EXPECT_EQ( propulsionRemoteControlReporter.HasPendingJobs(), true );
    while ( propulsionRemoteControlReporter.HasPendingJobs() )
    {
        propulsionRemoteControlReporter.Report();
        // Data is out on the wire!
        _serial1.Flush();
        _serial2.Flush();
    }
    EXPECT_EQ( propulsionRemoteControlReporter.HasPendingJobs(), false );
}

TEST_F( TestVoyageDataReporter, TestReportMode )
{
    // WHEN 1: Create a valid multi propulsion line reporter. Report mode is now NMEA0.
    //         Reporter is assigned jobs and asked to report.
    // THEN 1: Data is sent on serial 1 only.
    // WHEN 2: Report mode changed to NMEA1. Reporter is re-configured.
    //         Reporter is assigned jobs and asked to report.
    // THEN 2: Data is sent on serial 2 only.
    // WHEN 3: Report mode changed to Both. Reporter is re-configured.
    //         Reporter is assigned jobs and asked to report.
    // THEN 3: Data is sent on both serial ports.
    // WHEN 4: Report mode changed to Split. Reporter is re-configured (bound to 4 propulsion lines).
    //         Reporter is assigned jobs and asked to report.
    // THEN 4: Data is split into different ports based on: AVX3_R1_MISC_033_External Interfaces.xlsx

    // 1
    static const uint8_t boundPropulsionLineCount = 4;
    VoyageDataReporter<RevolutionsPerMinute, SystemConstraints::MaximumPropulsionLines> revolutionsPerMinuteReporter;
    revolutionsPerMinuteReporter.Config( &_serial1, &_serial2, boundPropulsionLineCount, VoyageDataSentenceRate::FourHertz );
    VoyageDataReporterHelper::InitNMEA0183JetIDs( revolutionsPerMinuteReporter, boundPropulsionLineCount );
    MockedReportMode = VoyageDataReportMode::NMEA0;

    revolutionsPerMinuteReporter.AssignJobs();
    revolutionsPerMinuteReporter.Report();

    EXPECT_GT( _serial1.TxData.Count(), ( uint32_t )0 );
    EXPECT_EQ( _serial2.TxData.Count(), ( uint32_t )0 );

    // Data is out on the wire!
    _serial1.Flush();
    _serial2.Flush();

    // 2
    MockedReportMode = VoyageDataReportMode::NMEA1;
    revolutionsPerMinuteReporter.Config( &_serial1, &_serial2, boundPropulsionLineCount, VoyageDataSentenceRate::FourHertz );
    VoyageDataReporterHelper::InitNMEA0183JetIDs( revolutionsPerMinuteReporter, boundPropulsionLineCount );

    revolutionsPerMinuteReporter.AssignJobs();
    revolutionsPerMinuteReporter.Report();

    EXPECT_EQ( _serial1.TxData.Count(), ( uint32_t )0 );
    EXPECT_GT( _serial2.TxData.Count(), ( uint32_t )0 );

    // Data is out on the wire!
    _serial1.Flush();
    _serial2.Flush();

    // 3
    MockedReportMode = VoyageDataReportMode::Both;
    revolutionsPerMinuteReporter.Config( &_serial1, &_serial2, boundPropulsionLineCount, VoyageDataSentenceRate::FourHertz );
    VoyageDataReporterHelper::InitNMEA0183JetIDs( revolutionsPerMinuteReporter, boundPropulsionLineCount );

    revolutionsPerMinuteReporter.AssignJobs();
    revolutionsPerMinuteReporter.Report();

    EXPECT_GT( _serial1.TxData.Count(), ( uint32_t )0 );
    EXPECT_GT( _serial2.TxData.Count(), ( uint32_t )0 );

    // Data is out on the wire!
    _serial1.Flush();
    _serial2.Flush();

    // 4
    MockedReportMode = VoyageDataReportMode::Split;
    revolutionsPerMinuteReporter.Config( &_serial1, &_serial2, boundPropulsionLineCount, VoyageDataSentenceRate::FourHertz );
    VoyageDataReporterHelper::InitNMEA0183JetIDs( revolutionsPerMinuteReporter, boundPropulsionLineCount );

    revolutionsPerMinuteReporter.AssignJobs();
    revolutionsPerMinuteReporter.Report();

    uint8_t expectedData[NMEA0183Frame::MaximumLength];
    uint8_t actualData[NMEA0183Frame::MaximumLength];
    for ( int_fast8_t i = 0; i < boundPropulsionLineCount; i++ )
    {
        uint8_t messageLength = revolutionsPerMinuteReporter.VoyageData[i].PackIntoBytes( VDRIUExternalInterfaceParameters::VoyageDataTalkerID(),
                                                                        expectedData,
                                                                        NMEA0183Frame::MaximumLength );

        switch ( i )
        {
        case 0:
        case 1:
            // Outer ones
            _serial1.TxData.Remove( actualData, messageLength );
            break;
        case 2:
        case 3:
            // Inner ones
            _serial2.TxData.Remove( actualData, messageLength );
            break;
        default:
            break;
        }

        EXPECT_TRUE( memcmp( actualData, expectedData, sizeof( uint8_t ) * messageLength ) == 0 );
    }
}