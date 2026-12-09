/// Test the ThreeAxisControlSetProcessor
///

// Includes
#include "gtest/gtest.h"

#include "ThreeAxisControlSetProcessor.h"
#include "VesselControlAdjustments.h"
#include "VesselControlParameters.h"
#include "VesselControlMeasurements.h"
#include "ControlModeManager.h"
#include "Transfer.h"
#include "VesselPowerManager.h"

#include "Dummies/SystemModelMocks.h"

#include "HamRTime/Utilities/CheckedFixed.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"
#include "AVX3SystemModel/Layout/Source/AutoSource.h"

using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using HamJet::RTE::Utilities::CheckedFixed32;


// Mock the Measurements for this test
PercentageShort VesselControlMeasurements::MaximumSwayThrottle() { return Convert::IntegerTo< PercentageShort>(100); }
PercentageShort VesselControlMeasurements::MaximumAheadThrottle() { return Mocks().MockMaxAheadThrottle; }
PercentageShort VesselControlMeasurements::MaximumAsternThrottle() { return Mocks().MockMaxAsternThrottle; }
PercentageShort VesselControlMeasurements::MaximumYawThrottle() { return Convert::IntegerTo< PercentageShort>( 100 ); }
PercentageShort VesselControlMeasurements::ThreeAxisMaximumThrottle() { return Convert::IntegerTo< PercentageShort>( 90 ); }
AngleDegrees VesselControlMeasurements::SwayHeadingCompensation() { return Convert::IntegerTo< AngleDegrees>( 26 ); }
PercentageShort VesselControlMeasurements::SwaySurgeCompensation() { return Convert::IntegerTo< PercentageShort>( 100 ); }

// Mocked Adjustments interface
namespace AVX3
{
    bool MockVesselControlAdjustments_SyncItem( AdjustmentsRecordID recordID, AdjustmentItemID itemID, uint8_t value );
}


class TestThreeAxisControlSetProcessor : public testing::Test
{
protected:

    void SetUp() override
    {
        SetGain( PercentageShort::Maximum );
        SetControlMode( ControlMode::Thrust );
        SetControlAction( ControlAction::Manoeuvring );
        SetControlSetInControl( nullptr );
    }

    void TearDown() override
    {
        Mocks().TearDownAll();
    }


    void SetGain( PercentageShort gain)
    {
        MockVesselControlAdjustments_SyncItem( AdjustmentsRecordID::VesselAdjustments, AdjustmentItemID::ThreeAxisGain, gain );
    }

    void SetControlMode( ControlMode controlMode ) { ControlModeManager::_controlMode = controlMode; }
    void SetControlAction( ControlAction controlAction ) { ControlModeManager::_controlAction = controlAction; }
    void SetControlSetInControl( ThreeAxisControlSet* pcontrolSet ) { Transfer::_pcontrolSetInControl = pcontrolSet; }

    PercentageUnipolar _idleAtMinGainApplied = Convert::TypeTo<PercentageUnipolar>( VesselControlAdjustments::IdleThrottleAdjustment() );
    PercentageUnipolar _maxDemandWithMaxGainApplied = Convert::TypeTo<PercentageUnipolar>( VesselControlMeasurements::ThreeAxisMaximumThrottle() );
    PercentageUnipolar _idleAtMaxGainApplied = PercentageUnipolar
    {
        (PercentageUnipolar::BaseT)( _idleAtMinGainApplied + ( ( _maxDemandWithMaxGainApplied - _idleAtMinGainApplied ) *
                                         DEPRECATEDVesselControlParameters::ThreeAxisIdleThrottleMaximum() / PercentageShort::Span ) )
    };


    void ExpectDemandsEqual( SystemModelMocks::JetConfiguration configuration,
        PropulsionLineLocation location,
        SignalBipolar netReverseMoment,
        PercentageBipolar reverse,
        PercentageUnipolar throttle,
        PercentageBipolar steering )
    {
        int index = Mocks().GetPropulsionLineIndex( configuration, location );
        ControlSetProcessorData::ThreeAxisControlSet controlSet( Mocks().pThreeAxisControlSet );

        // Because the Test Class is a Friend of ThreeAxisControlSetProcessor, be very sure to call UpdateDemandMessage
        // and not its private "child" functions
        bool isSingleJetSystem = ( configuration == SystemModelMocks::JetConfiguration::SingleJet );

        bool updateSuccess = ThreeAxisControlSetProcessor::UpdateDemandMessage( Mocks().PropulsionDemands[index], *Mocks().pPropulsionLines[index],
                                                                                controlSet, netReverseMoment, isSingleJetSystem );
        EXPECT_TRUE( updateSuccess );
        EXPECT_FALSE( Mocks().PropulsionDemands[index].RemoteBackupControllerIsActive );
        EXPECT_EQ( Mocks().PropulsionDemands[index].Reverse, reverse );
        EXPECT_EQ( Mocks().PropulsionDemands[index].Throttle, throttle );
        EXPECT_EQ( Mocks().PropulsionDemands[index].Steering, steering );
    }

    // We need to cheat to be able to manually update the Sources, but that's OK 'cos Unit Tests are allowed to cheat...
    static void UpdateSource( Source<ButtonState>& source,
                              ButtonState value, uint8_t identifier,
                              SourceEvents& eventFlags )
    {
        auto& autoSource = static_cast<GroupedAutoSource<ButtonState>&>( source );
        autoSource.Update( value, identifier, eventFlags );
    }

    static void UpdateSource( Source<SignalBipolar>& source,
                              SignalBipolar::BaseT value, uint8_t identifier,
                              SourceEvents& eventFlags )
    {
        auto& autoSource = static_cast<GroupedAutoSource<SignalBipolar>&>( source );
        autoSource.Update( value, identifier, eventFlags );
    }

    static void UpdateSources( SignalBipolar::BaseT surge, SignalBipolar::BaseT sway, SignalBipolar::BaseT yaw, uint8_t identifier =0 )
    {
        // We need to cheat to be able to manually update the Sources, but that's OK 'cos Unit Tests are allowed to cheat...
        auto* psource = static_cast<GroupedAutoSource<SignalBipolar>*>( &(Mocks().pThreeAxisControlSet->SurgeInput()) );
        psource->Update( surge, identifier, Mocks().Flags );
        psource = static_cast<GroupedAutoSource<SignalBipolar>*>( &(Mocks().pThreeAxisControlSet->SwayInput()) );
        psource->Update( sway, identifier, Mocks().Flags );
        psource = static_cast<GroupedAutoSource<SignalBipolar>*>( &(Mocks().pThreeAxisControlSet->YawInput()) );
        psource->Update( yaw, identifier, Mocks().Flags );
    }

};

TEST_F( TestThreeAxisControlSetProcessor, TestCenter )
{
    // Set the Inputs to zero, with no net reverse moment from reverse feedback.
    // The Demands should all be zero.
    auto configuration = SystemModelMocks::JetConfiguration::QuadJets;
    Mocks().MockThreeAxisControlSetInit( configuration );

    UpdateSources( 0, 0, 0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 0,
                        0,
                        _idleAtMaxGainApplied,
                        0 );
    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortInner, 0,
                        0,
                        _idleAtMaxGainApplied,
                        0 );
    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardInner, 0,
                        0,
                        _idleAtMaxGainApplied,
                        0 );
    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, 0,
                        0,
                        _idleAtMaxGainApplied,
                        0 );
}

TEST_F( TestThreeAxisControlSetProcessor, TestAhead )
{
    // Set the Inputs to zero except Surge, which is set to full ahead, with no net reverse moment from reverse feedback.
    // The Demands should reflect full speed ahead (Throttles and Reverse ducts up)
    // Retest with a low speed.
    // For QuadJets: PortOuter = PortInner, StatboardOuter = StarboardInner

    auto configuration = SystemModelMocks::JetConfiguration::QuadJets;
    Mocks().MockThreeAxisControlSetInit( configuration );

    UpdateSources( 100 * SignalBipolar::Scale, 0, 0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 0,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortInner, 0,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardInner, 0,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, 0,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        0 );

    /// Now change MaxAheadThrottle to 50% and see the change
    Mocks().MockMaxAheadThrottle = 50;

    PercentageUnipolar expectedThrottle( _idleAtMaxGainApplied + ( _maxDemandWithMaxGainApplied - _idleAtMaxGainApplied ) / 2 );
    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 0,
                        PercentageBipolar::Maximum,
                        expectedThrottle,
                        0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortInner, 0,
                        PercentageBipolar::Maximum,
                        expectedThrottle,
                        0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, 0,
                        PercentageBipolar::Maximum,
                        expectedThrottle,
                        0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardInner, 0,
                        PercentageBipolar::Maximum,
                        expectedThrottle,
                        0 );

    // Retest with a low speed, we should see less reverse (around 10%), zero throttle (as we're within the boundary), and still no steering
    // PENDING: Magic number here, will only detect regression. Consider calculating
    SignalBipolar expectedReverse = 1684;
    Mocks().MockMaxAheadThrottle = 100;
    UpdateSource( Mocks().pThreeAxisControlSet->SurgeInput(), 15 * SignalBipolar::Scale, 0, Mocks().Flags );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 0,
                        Convert::TypeTo<PercentageBipolar>( expectedReverse ),
                        _idleAtMaxGainApplied,
                        0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortInner, 0,
                        Convert::TypeTo<PercentageBipolar>( expectedReverse ),
                        _idleAtMaxGainApplied,
                        0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardInner, 0,
                        Convert::TypeTo<PercentageBipolar>( expectedReverse ),
                        _idleAtMaxGainApplied,
                        0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, 0,
                        Convert::TypeTo<PercentageBipolar>( expectedReverse ),
                        _idleAtMaxGainApplied,
                        0 );
}

TEST_F( TestThreeAxisControlSetProcessor, TestReverse )
{
    // Set the Inputs to zero except Surge, which is set to full reverse, with no net reverse moment from reverse feedback.
    // The Demands should reflect full speed astern (Throttles up, Reverse ducts down)
    auto configuration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockThreeAxisControlSetInit( configuration );

    UpdateSources( -100 * SignalBipolar::Scale, 0, 0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 0,
                        PercentageBipolar::Minimum,
                        _maxDemandWithMaxGainApplied,
                        0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, 0,
                        PercentageBipolar::Minimum,
                        _maxDemandWithMaxGainApplied,
                        0 );

    /// Now change MaxAsternThrottle to 50% and see the change
    Mocks().MockMaxAsternThrottle = 50;

    PercentageUnipolar expectedThrottle( _idleAtMaxGainApplied + ( _maxDemandWithMaxGainApplied - _idleAtMaxGainApplied ) / 2 );
    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 0,
                        PercentageBipolar::Minimum,
                        expectedThrottle,
                        0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, 0,
                        PercentageBipolar::Minimum,
                        expectedThrottle,
                        0 );

    // Retest with a low speed, we should see less reverse (around -10%), zero throttle (as we're within the boundary), and still no steering
    // PENDING: Magic number here, will only detect regression. Consider calculating
    SignalBipolar expectedReverse = -1684;
    Mocks().MockMaxAheadThrottle = 100;
    UpdateSource( Mocks().pThreeAxisControlSet->SurgeInput(), -15 * SignalBipolar::Scale, 0, Mocks().Flags );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 0,
                        Convert::TypeTo<PercentageBipolar>( expectedReverse ),
                        _idleAtMaxGainApplied,
                        0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, 0,
                        Convert::TypeTo<PercentageBipolar>( expectedReverse ),
                        _idleAtMaxGainApplied,
                        0 );
}

TEST_F( TestThreeAxisControlSetProcessor, TestHelmCompensation )
{
    // Set the Inputs to zero except Surge, which is set to full ahead, with different net reverse moments from reverse feedback.
    // The Demands should reflect full speed ahead (Throttles and Reverse ducts up), with some steering compensation
    auto configuration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockThreeAxisControlSetInit( configuration );

    UpdateSources( 100 * SignalBipolar::Scale, 0, 0 );

    // No net reverse moment
    SignalBipolar netReverseMoment = SignalBipolar( 0 );
    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, netReverseMoment,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, netReverseMoment,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        0 );

    // Set net reverse moment to hard to port. Steering should be to stbd.
    netReverseMoment = SignalBipolar::Maximum;
    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, netReverseMoment,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar::Maximum );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, netReverseMoment,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar::Maximum );

    // Set net reverse moment to hard to stbd. Steering should be to port.
    netReverseMoment = SignalBipolar::Minimum;
    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, netReverseMoment,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar::Minimum );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, netReverseMoment,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar::Minimum );
}

TEST_F( TestThreeAxisControlSetProcessor, TestCrab )
{
    // Set the Inputs to zero except Sway, which is set to 100% port or starboard, with no net reverse moment from reverse feedback.
    // The Demands should reflect the start of a crab (Throttles up, one reverse duct up, one down)
    // Once this demand is seen, add in the net reverse moment that would result, and check that the sway heading compensation would result in sideways movement.

    auto configuration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockThreeAxisControlSetInit( configuration );

    // To Port
    UpdateSources( 0, -100 * SignalBipolar::Scale, 0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 0,
                        PercentageBipolar::Minimum,
                        _maxDemandWithMaxGainApplied,
                        0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, 0,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        0 );

    /// Now change the net steering moment (net counter clockwise from the above) and see the change in steering to compensate
    SignalBipolar netReverseMoment = SignalBipolar( 0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 100 * SignalBipolar::Scale,
                        PercentageBipolar::Minimum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar::Maximum );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, 100 * SignalBipolar::Scale,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar::Maximum );

    // Now, do the other way
    // To Starboard
    UpdateSources( 0, 100 * SignalBipolar::Scale, 0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 0,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, 0,
                        PercentageBipolar::Minimum,
                        _maxDemandWithMaxGainApplied,
                        0 );

    /// Now change the net steering moment (net clockwise from the above) and see the change in steering to compensate
    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, -100 * SignalBipolar::Scale,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar::Minimum );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, -100 * SignalBipolar::Scale,
                        PercentageBipolar::Minimum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar::Minimum );
}

TEST_F( TestThreeAxisControlSetProcessor, TestYaw )
{
    // Set the Inputs to zero except Yaw, which is set to 100% port or starboard, with no net reverse moment from reverse feedback.
    // The Demands should reflect zero speed on both reverse buckets, with 100% throttle and steering
    // Then add 100% Surge.
    // The Demands should reflect 100% throttle, reverse and slightly diminished steering to port.
    // NOTE: Gain does not apply to yaw throttle.

    auto configuration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockThreeAxisControlSetInit( configuration );

    // 100% to Starboard
    UpdateSources( 0, 0, 100 * SignalBipolar::Scale );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 0,
                        0,
                        PercentageUnipolar::Maximum,
                        PercentageBipolar::Maximum );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, 0,
                        0,
                        PercentageUnipolar::Maximum,
                        PercentageBipolar::Maximum );

    /// 100% to Port
    UpdateSource( Mocks().pThreeAxisControlSet->YawInput(), -100 * SignalBipolar::Scale, 0, Mocks().Flags );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 0,
                        0,
                        PercentageUnipolar::Maximum,
                        PercentageBipolar::Minimum );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, 0,
                        0,
                        PercentageUnipolar::Maximum,
                        PercentageBipolar::Minimum );

    // Add 100% Surge
    // PENDING: Magic number here, will only detect regression. Consider calculating
    SignalBipolar expectedSteering = -18182;
    UpdateSource( Mocks().pThreeAxisControlSet->SurgeInput(), 100 * SignalBipolar::Scale, 0, Mocks().Flags );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 0,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        Convert::TypeTo<PercentageBipolar>( expectedSteering ) );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, 0,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        Convert::TypeTo<PercentageBipolar>( expectedSteering ) );
}

TEST_F( TestThreeAxisControlSetProcessor, TestDiagonal )
{
    // Set Surge and Sway to 100%, leaving Yaw at 0. Observe the start of a circular movement.
    // Once this demand is seen, add in the net reverse moment that would result, and check that the sway heading compensation would result in a diagonal movement.

    auto configuration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockThreeAxisControlSetInit( configuration );

    // 100% Diagonal to Starboard
    UpdateSources( 100 * SignalBipolar::Scale, 100 * SignalBipolar::Scale, 0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 0,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, 0,
                        0,
                        _maxDemandWithMaxGainApplied,
                        0 );

    /// Add in the net reverse moment ( Halfway Clockwise, i.e. -50%), and observe ~60% Steering Compensation
    // PENDING: Magic number here, will only detect regression. Consider calculating
    SignalBipolar expectedSteering = -12422;

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, -50 * SignalBipolar::Scale,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        Convert::TypeTo<PercentageBipolar>( expectedSteering ) );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, -50 * SignalBipolar::Scale,
                        0,
                        _maxDemandWithMaxGainApplied,
                        Convert::TypeTo<PercentageBipolar>( expectedSteering ) );
}

TEST_F( TestThreeAxisControlSetProcessor, TestSpin )
{
    // Set Surge, Sway and Yaw to 100%, with no net reverse moment. Observe the start of a steering assisted spin.
    // Once this demand is seen, add in the net reverse moment that would result from the buckets, and check that the sway heading compensation is less now that the buckets are providing the spin

    auto configuration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockThreeAxisControlSetInit( configuration );

    // 100% Spin to Starboard
    UpdateSources( 100 * SignalBipolar::Scale, 100 * SignalBipolar::Scale, 100 * SignalBipolar::Scale );

    // PENDING: Magic number here, will only detect regression. Consider calculating
    SignalBipolar expectedSteering = 18182;

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 0,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        Convert::TypeTo<PercentageBipolar>( expectedSteering ) );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, 0,
                        0,
                        _maxDemandWithMaxGainApplied,
                        Convert::TypeTo<PercentageBipolar>( expectedSteering ) );

    /// Add in the net reverse moment Halfway Clockwise, i.e. -50%, and observe Steering Compensation changing
    // PENDING: Magic number here, will only detect regression. Consider calculating
    expectedSteering = 5759;
    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, -50 * SignalBipolar::Scale,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        Convert::TypeTo<PercentageBipolar>( expectedSteering ) );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, -50 * SignalBipolar::Scale,
                        0,
                        _maxDemandWithMaxGainApplied,
                        Convert::TypeTo<PercentageBipolar>( expectedSteering ) );
}

TEST_F( TestThreeAxisControlSetProcessor, TestCentreJetWithMultiJets )
{
    // Set all of the Inputs to 100% with no net reverse moment from reverse feedback.
    // The Centre jet should just always be at zero speed, dead ahead and idle

    auto configuration = SystemModelMocks::JetConfiguration::TripleJets;
    Mocks().MockThreeAxisControlSetInit( configuration );

    // 100%  diagonal spin to Starboard
    UpdateSources( 100 * SignalBipolar::Scale, 100 * SignalBipolar::Scale, 100 * SignalBipolar::Scale );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::Centre, 0,
                        PercentageBipolar( 0 ),
                        _idleAtMinGainApplied,
                        PercentageBipolar( 0 ) );
}

TEST_F( TestThreeAxisControlSetProcessor, TestInvalidJet )
{
    // Set all of the Inputs to 100% with no net reverse moment from reverse feedback.
    // An Invalid jet should just return false, and leave all the values as initialised

    auto configuration = SystemModelMocks::JetConfiguration::TripleJets;
    Mocks().MockThreeAxisControlSetInit( configuration );

    // 100%  diagonal spin to Starboard
    UpdateSources( 100 * SignalBipolar::Scale, 100 * SignalBipolar::Scale, 100 * SignalBipolar::Scale );

    HamJet::Models::SystemModels::AVX3::PropulsionLine InvalidPropulsionLine;
    InvalidPropulsionLine.SetBoundLocation( PropulsionLineLocation::Unknown );
    HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand InvalidPropulsionDemand(
        InvalidPropulsionLine.BoundLocation(),    // Location
        false,                          // Requesting Remote
        true, true, true,               // Apply Steering/Reverse/Throttle Ramp
        PercentageLowShorter::Unknown,  // Minimum Throttle
        GearboxState::Unknown,          // Gearbox
        PercentageBipolar::Unknown,         // Steering
        PercentageBipolar::Unknown,         // Reverse
        PercentageUnipolar::Unknown,    // Throttle
        false );                        // Control Input At Zero Speed Position

    ControlSetProcessorData::ThreeAxisControlSet controlSet( Mocks().pThreeAxisControlSet );

    bool invalidSuccess = ThreeAxisControlSetProcessor::UpdateDemandMessage( InvalidPropulsionDemand, InvalidPropulsionLine,
                                                                             controlSet, SignalBipolar( 0 ),
                                                                             SystemModelMocks::JetConfiguration::SingleJet == configuration );
    EXPECT_EQ( invalidSuccess, false );
    EXPECT_EQ( InvalidPropulsionDemand.RemoteBackupControllerIsActive, false );
    EXPECT_EQ( InvalidPropulsionDemand.Reverse, PercentageBipolar::Unknown );
    EXPECT_EQ( InvalidPropulsionDemand.Throttle, PercentageUnipolar::Unknown );
    EXPECT_EQ( InvalidPropulsionDemand.Steering, PercentageBipolar::Unknown );
}

TEST_F( TestThreeAxisControlSetProcessor, TestInvalidDemand )
{
    // Set all of the Inputs to Error with no net reverse moment from reverse feedback.
    // this should return true, and set all of the Demands to Unknown

    auto configuration = SystemModelMocks::JetConfiguration::TripleJets;
    Mocks().MockThreeAxisControlSetInit( configuration );

    UpdateSources( SignalBipolar::Error, SignalBipolar::Error, SignalBipolar::Error );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::Centre, 0,
                        PercentageBipolar::Unknown,
                        PercentageUnipolar::Unknown,
                        PercentageBipolar::Unknown );
}

TEST_F( TestThreeAxisControlSetProcessor, TestSteeringSaturation )
{
    // Set the Inputs to zero except Sway, which is set to 100% port or starboard, with no net reverse moment from reverse feedback.
    // The Demands should reflect the start of a crab (Throttles up, one reverse duct up, one down)
    // Once this demand is seen, add in the net reverse moment that would result, and check that the sway heading compensation would result in sideways movement.
    // Then add extra yaw. The counter steering should stay where it is.

    auto configuration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockThreeAxisControlSetInit( configuration );

    // To Port
    UpdateSources( 0, -100 * SignalBipolar::Scale, 0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 0,
                        PercentageBipolar::Minimum,
                        _maxDemandWithMaxGainApplied,
                        0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, 0,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        0 );

    /// Now change the net steering moment (net counter clockwise from the above) and see the change in steering to compensate
    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 100 * SignalBipolar::Scale,
                        PercentageBipolar::Minimum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar::Maximum );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, 100 * SignalBipolar::Scale,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar::Maximum );

    /// Now add some yaw and see no extra change in steering
    UpdateSource( Mocks().pThreeAxisControlSet->YawInput(), 100 * SignalBipolar::Scale, 0, Mocks().Flags );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 100 * SignalBipolar::Scale,
                        PercentageBipolar::Minimum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar::Maximum );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, 100 * SignalBipolar::Scale,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar::Maximum );

    // Once again, to Starboard
    UpdateSources( 0, 100 * SignalBipolar::Scale, 0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 0,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar( 0 ) );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, 0,
                        PercentageBipolar::Minimum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar( 0 ) );

    /// Now change the net steering moment (net clockwise from the above) and see the change in steering to compensate
    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, -100 * SignalBipolar::Scale,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar::Minimum );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, -100 * SignalBipolar::Scale,
                        PercentageBipolar::Minimum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar::Minimum );

    /// Now add some yaw and see no extra change in steering
    UpdateSource( Mocks().pThreeAxisControlSet->YawInput(), -100 * SignalBipolar::Scale, 0, Mocks().Flags );
    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, -100 * SignalBipolar::Scale,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar::Minimum );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::StarboardOuter, -100 * SignalBipolar::Scale,
                        PercentageBipolar::Minimum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar::Minimum );
}

TEST_F(TestThreeAxisControlSetProcessor, TestGain)
{
    // Set the Inputs to zero except Surge, which is set to full ahead, with no net reverse moment from reverse feedback.
    // Set Gain to maximum.
    // The Port Throttle Demand should be maximum Demand * maximum Gain
    // Decrement the Gain and retest.
    // Increment the Gain and retest.

    auto configuration = SystemModelMocks::JetConfiguration::TripleJets;
    Mocks().MockThreeAxisControlSetInit( configuration );
    TestThreeAxisControlSetProcessor::SetGain( PercentageShort::Maximum);

    // Exercise the buttons to set the initial button states correctly
    TestThreeAxisControlSetProcessor::SetControlSetInControl( Mocks().pThreeAxisControlSet );
    UpdateSource( Mocks().pThreeAxisControlSet->GainIncrementInput(), ButtonState::IsUp, 0, Mocks().Flags );
    UpdateSource( Mocks().pThreeAxisControlSet->GainDecrementInput(), ButtonState::IsUp, 0, Mocks().Flags );
    ThreeAxisControlSetProcessor::HandleThreeAxisButtonInputsUpdated( *Mocks().pThreeAxisControlSet, Mocks().Flags );

    UpdateSources( 100 * SignalBipolar::Scale, 0, 0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 0,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar( 0 ) );

    // Decrement Gain
    UpdateSource( Mocks().pThreeAxisControlSet->GainDecrementInput(), ButtonState::IsPressed, 0, Mocks().Flags );
    ThreeAxisControlSetProcessor::HandleThreeAxisButtonInputsUpdated( *Mocks().pThreeAxisControlSet, Mocks().Flags );
    UpdateSource( Mocks().pThreeAxisControlSet->GainDecrementInput(), ButtonState::IsUp, 0, Mocks().Flags );
    ThreeAxisControlSetProcessor::HandleThreeAxisButtonInputsUpdated( *Mocks().pThreeAxisControlSet, Mocks().Flags );
    EXPECT_EQ( 75, VesselControlAdjustments::Gain() );

    float idleAdjust = Convert::ToFloat( VesselControlAdjustments::IdleThrottleAdjustment() );
    float span = Convert::ToFloat( VesselControlMeasurements::ThreeAxisMaximumThrottle() ) - idleAdjust;
    float fullMin = Convert::ToFloat( DEPRECATEDVesselControlParameters::ThreeAxisFullThrottleMinimum() );
    float gain = 3.0f / 4.0f;
    PercentageUnipolar throttleAtGainThree = Convert::FloatTo<PercentageUnipolar>( idleAdjust + ( span * ( gain + ( ( fullMin / 100.0f ) * ( 1.0f - gain ) ) ) ) );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 0,
                        PercentageBipolar::Maximum,
                        throttleAtGainThree,
                        PercentageBipolar( 0 ) );

    // Increment Gain
    UpdateSource( Mocks().pThreeAxisControlSet->GainIncrementInput(), ButtonState::IsPressed, 0, Mocks().Flags );
    ThreeAxisControlSetProcessor::HandleThreeAxisButtonInputsUpdated( *Mocks().pThreeAxisControlSet, Mocks().Flags );
    UpdateSource( Mocks().pThreeAxisControlSet->GainIncrementInput(), ButtonState::IsUp, 0, Mocks().Flags );
    ThreeAxisControlSetProcessor::HandleThreeAxisButtonInputsUpdated( *Mocks().pThreeAxisControlSet, Mocks().Flags );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::PortOuter, 0,
                        PercentageBipolar::Maximum,
                        _maxDemandWithMaxGainApplied,
                        PercentageBipolar( 0 ) );
}

TEST_F( TestThreeAxisControlSetProcessor, TestThrustHold )
{
    // Set all of the Inputs to 100% with no net reverse moment from reverse feedback.
    // Zero the inputs. Check the demand is still holding.
    //////////////////////////Same conditions as in TestCentreJet///////////////////////////////////
    // The Centre jet should just always be at zero speed, dead ahead and idle

    auto configuration = SystemModelMocks::JetConfiguration::TripleJets;
    Mocks().MockThreeAxisControlSetInit( configuration );

    SetControlMode( ControlMode::Thrust );
    SetControlAction( ControlAction::Manoeuvring );

    // 100%  diagonal spin to Starboard
    UpdateSources( 100 * SignalBipolar::Scale, 100 * SignalBipolar::Scale, 100 * SignalBipolar::Scale );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::Centre, 0,
                        PercentageBipolar( 0 ),
                        _idleAtMinGainApplied,
                        PercentageBipolar( 0 ) );

    //////////////////////////Same conditions as in TestCentreJet///////////////////////////////////

    // Enter Thrust Hold Mode.
    SetControlMode(ControlMode::Thrust);
    SetControlAction( ControlAction::Holding );

    // Zero inputs.
    UpdateSources( 0 * SignalBipolar::Scale, 0 * SignalBipolar::Scale, 0 * SignalBipolar::Scale );

    // Demand is the same.
    ExpectDemandsEqual( configuration, PropulsionLineLocation::Centre, 0,
                        PercentageBipolar( 0 ),
                        _idleAtMinGainApplied,
                        PercentageBipolar( 0 ) );
}

TEST_F( TestThreeAxisControlSetProcessor, TestSingleJetCentredInput )
{
    // Set the Inputs to zero.
    // The Demands should all be zero.
    auto configuration = SystemModelMocks::JetConfiguration::SingleJet;
    Mocks().MockThreeAxisControlSetInit( configuration );

    UpdateSources( 0, 0, 0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::Centre, 0,
        0,
        _idleAtMaxGainApplied,
        0 );
}

TEST_F( TestThreeAxisControlSetProcessor, TestSingleJetAhead )
{
    // Set the Inputs to zero except Surge, which is set to full ahead, with no net reverse moment from reverse feedback.
    // The Demands should reflect full speed ahead (Throttles and Reverse ducts up)
    // Retest with a low speed.

    auto configuration = SystemModelMocks::JetConfiguration::SingleJet;
    Mocks().MockThreeAxisControlSetInit( configuration );

    UpdateSources( ( 100 * SignalBipolar::Scale ), 0, 0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::Centre, 0, PercentageBipolar::Maximum, _maxDemandWithMaxGainApplied, 0 );

    /// Now change MaxAheadThrottle to 50% and see the change
    Mocks().MockMaxAheadThrottle = 50;

    PercentageUnipolar expectedThrottle( _idleAtMaxGainApplied + ( _maxDemandWithMaxGainApplied - _idleAtMaxGainApplied ) / 2 );
    ExpectDemandsEqual( configuration, PropulsionLineLocation::Centre, 0,
        PercentageBipolar::Maximum, expectedThrottle, 0 );

    // Retest with a low speed, we should see less reverse (around 10%), zero throttle (as we're within the boundary), and still no steering
    // PENDING: Magic number here, will only detect regression. Consider calculating
    SignalBipolar expectedReverse = 1684;
    Mocks().MockMaxAheadThrottle = 100;
    UpdateSource( Mocks().pThreeAxisControlSet->SurgeInput(), ( 15 * SignalBipolar::Scale ), 0, Mocks().Flags );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::Centre, 0, Convert::TypeTo<PercentageBipolar>( expectedReverse ),
        _idleAtMaxGainApplied, 0 );
}

TEST_F( TestThreeAxisControlSetProcessor, TestSingleJetReverse )
{
    // Set the Inputs to zero except Surge, which is set to full reverse.
    // The Demands should reflect full speed astern (Throttles up, Reverse ducts down)
    auto configuration = SystemModelMocks::JetConfiguration::SingleJet;
    Mocks().MockThreeAxisControlSetInit( configuration );

    UpdateSources( ( -100 * SignalBipolar::Scale ), 0, 0 );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::Centre, 0, PercentageBipolar::Minimum, _maxDemandWithMaxGainApplied, 0 );

    /// Now change MaxAsternThrottle to 50% and see the change
    Mocks().MockMaxAsternThrottle = 50;

    PercentageUnipolar expectedThrottle( _idleAtMaxGainApplied + ( _maxDemandWithMaxGainApplied - _idleAtMaxGainApplied ) / 2 );
    ExpectDemandsEqual( configuration, PropulsionLineLocation::Centre, 0, PercentageBipolar::Minimum,
                        expectedThrottle, 0 );

    // Retest with a low speed, we should see less reverse (around -10%), zero throttle (as we're within the boundary), and still no steering
    // PENDING: Magic number here, will only detect regression. Consider calculating
    SignalBipolar expectedReverse = -1684;
    Mocks().MockMaxAheadThrottle = 100;
    UpdateSource( Mocks().pThreeAxisControlSet->SurgeInput(), ( -15 * SignalBipolar::Scale ), 0, Mocks().Flags );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::Centre, 0, Convert::TypeTo<PercentageBipolar>( expectedReverse ),
        _idleAtMaxGainApplied, 0 );
}

TEST_F( TestThreeAxisControlSetProcessor, TestSingleJetYaw )
{
    // Set the Inputs to zero except Yaw, which is set to 100% port or starboard, with no net reverse moment from reverse feedback.
    // The Demands should reflect zero speed on the reverse bucket, with 100% throttle and steering
    // Then add 100% Surge.
    // The Demands should reflect 100% throttle, reverse and slightly diminished steering to port.
    // NOTE: Gain does not apply to yaw throttle.

    auto configuration = SystemModelMocks::JetConfiguration::SingleJet;
    Mocks().MockThreeAxisControlSetInit( configuration );

    // 100% to Starboard
    UpdateSources( 0, 0, 100 * SignalBipolar::Scale );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::Centre, 0, 0, PercentageUnipolar::Maximum, PercentageBipolar::Maximum );

    /// 100% to Port
    UpdateSource( Mocks().pThreeAxisControlSet->YawInput(), ( -100 * SignalBipolar::Scale ), 0, Mocks().Flags );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::Centre, 0, 0, PercentageUnipolar::Maximum, PercentageBipolar::Minimum );

    // Add 100% Surge
    // PENDING: Magic number here, will only detect regression. Consider calculating
    SignalBipolar expectedSteering = -18182;
    UpdateSource( Mocks().pThreeAxisControlSet->SurgeInput(), ( 100 * SignalBipolar::Scale ), 0, Mocks().Flags );

    ExpectDemandsEqual( configuration, PropulsionLineLocation::Centre, 0, PercentageBipolar::Maximum, _maxDemandWithMaxGainApplied,
        Convert::TypeTo<PercentageBipolar>( expectedSteering ) );
}

TEST_F( TestThreeAxisControlSetProcessor, TestSingleJetSwayInputIgnored )
{
    // Set the Inputs to zero except Sway, which is set to 100% port.
    auto configuration = SystemModelMocks::JetConfiguration::SingleJet;
    Mocks().MockThreeAxisControlSetInit( configuration );

    // Full input to Port
    UpdateSources( 0, ( -100 * SignalBipolar::Scale ), 0 );

    // Expect no affect on Propulsion demands.
    ExpectDemandsEqual( configuration, PropulsionLineLocation::Centre, 0, 0, _idleAtMaxGainApplied, 0 );

    // Full input to Starboard
    UpdateSources( 0, ( 100 * SignalBipolar::Scale ), 0 );

    // Expect no affect on Propulsion demands.
    ExpectDemandsEqual( configuration, PropulsionLineLocation::Centre, 0, 0, _idleAtMaxGainApplied, 0 );
}
