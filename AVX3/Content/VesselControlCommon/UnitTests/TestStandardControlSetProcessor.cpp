/// Test the StandardControlSetProcessor
///

// Includes
#include "gtest/gtest.h"

#include "StandardControlSetProcessor.h"
#include "VesselControlAdjustments.h"
#include "VesselControlParameters.h"
#include "Dummies/SystemModelMocks.h"

#include "Utilities.h"
#include "HJTypes/Types.h"
#include "AVX3Protocol/Protocol.h"

#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"
#include "AVX3SystemModel/Layout/Source/AutoSource.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Models;
using namespace AVX3;


// Mock the Parameters for this test (so we can change them)
bool DEPRECATEDVesselControlParameters::CentreDemandAllocationIsCalculated() { return Mocks().MockCentreDemandAllocationIsCalculated; }
PercentageShort DEPRECATEDVesselControlParameters::CentreDemandAllocationBias() { return Mocks().MockCentreDemandAllocationBias; }

// Mocked Adjustments interface
namespace AVX3
{
    bool MockVesselControlAdjustments_SyncItem( AdjustmentsRecordID recordID, AdjustmentItemID itemID, uint8_t value );
}


class TestStandardControlSetProcessor : public testing::Test
{
public:
    void SetUp() override
    {
        // WARNING: Changing this value will almost certainly cause unit tests to fail.
        //          Expected values have been calculated based on the expectation this
        //          is set to 50% (which gives 5% Throttle).
        //          50% was chosen for unit tests as its not either zero or max (10%), either
        //          of which can hide details in calculations.
        SetIdleThrottleAdjustment( Convert::ConstantTo<PercentageShort>( 50 ) );
        SetZeroSpeedAdjustment( 0 );
        SetDeadAheadAdjustment( 0 );
    }

    void TearDown() override
    {
        Mocks().TearDownAll();

        SetIdleThrottleAdjustment( Convert::ConstantTo<PercentageShort>( 50 ) );
        SetZeroSpeedAdjustment( 0 );
        SetDeadAheadAdjustment( 0 );
    }


    static PercentageUnipolar CalculateThrottle( PercentageUnipolar demand )
    {
        PercentageUnipolar idleAdjustment = Convert::TypeTo<PercentageUnipolar>( VesselControlAdjustments::IdleThrottleAdjustment() );

        return static_cast<PercentageUnipolar>( idleAdjustment + ( ( PercentageUnipolar::FromConstant( 100 ) - idleAdjustment ) *
                                                demand / PercentageUnipolar::FromConstant( 100 ) ) );
    }

protected:

    void ExpectDemandsEqual( SystemModelMocks::JetConfiguration jetConfiguration,
                             PropulsionLineLocation location,
                             PercentageBipolar reverse,
                             PercentageUnipolar throttle,
                             PercentageBipolar steering )
    {
        int index = Mocks().GetPropulsionLineIndex( jetConfiguration, location );

        ControlSetProcessorData::StandardControlSet controlSet( Mocks().pStandardControlSet );
        ControlSetProcessorData::PropulsionLineSummary propulsionLineSummary( Mocks().SystemModel().PropulsionLines() );

        bool updateSuccess = StandardControlSetProcessor::UpdateDemandMessage( Mocks().PropulsionDemands[index], *Mocks().pPropulsionLines[index],
                                                                               controlSet, propulsionLineSummary );
        EXPECT_TRUE( updateSuccess );
        EXPECT_FALSE( Mocks().PropulsionDemands[index].RemoteBackupControllerIsActive );
        EXPECT_EQ( Mocks().PropulsionDemands[index].Reverse, reverse );
        EXPECT_EQ( Mocks().PropulsionDemands[index].Throttle, throttle );
        EXPECT_EQ( Mocks().PropulsionDemands[index].Steering, steering );
    }

    void SetIdleThrottleAdjustment( PercentageShort adjustment )
    {
        MockVesselControlAdjustments_SyncItem( AdjustmentsRecordID::VesselAdjustments, AdjustmentItemID::VesselIdleThrottle, adjustment );
    }

    void SetZeroSpeedAdjustment( PercentageShortBipolar adjustment )
    {
        MockVesselControlAdjustments_SyncItem( AdjustmentsRecordID::VesselAdjustments, AdjustmentItemID::VesselZeroSpeed, adjustment );
    }

    void SetDeadAheadAdjustment( PercentageShortBipolar adjustment )
    {
        MockVesselControlAdjustments_SyncItem( AdjustmentsRecordID::VesselAdjustments, AdjustmentItemID::VesselDeadAhead, adjustment );
    }


    // We need to cheat to be able to manually update the Sources, but that's OK 'cos Unit Tests are allowed to cheat...
    static void UpdateSource( SystemModels::AVX3::InputTargetedSignalBipolarSource& source,
                              SignalBipolar::BaseT value, uint8_t identifier,
                              SystemModels::AVX3::SourceEvents& eventFlags )
    {
        auto& autoSource = static_cast<SystemModels::AVX3::InputTargetedSignalBipolarAutoSource&>( source );
        autoSource.Update( value, identifier, eventFlags );
    }

    template<typename T>
    static void UpdateSource( SystemModels::AVX3::Source<T>& source,
                              typename T::BaseT value, uint8_t identifier,
                              SystemModels::AVX3::SourceEvents& eventFlags )
    {
        auto& autoSource = static_cast<SystemModels::AVX3::AutoSource<T>&>(source);
        autoSource.Update( value, identifier, eventFlags );
    }

    template<typename T>
    static void UpdateSource( SystemModels::AVX3::Source<T>& source,
                              T value, uint8_t identifier,
                              SystemModels::AVX3::SourceEvents& eventFlags )
    {
        auto& autoSource = static_cast<SystemModels::AVX3::AutoSource<T>&>(source);
        autoSource.Update( value, identifier, eventFlags );
    }

};


//Test with combined levers
TEST_F( TestStandardControlSetProcessor, TestTwinJetsZeroSpeedIdleCombined )
{
    // Set the Inputs to zero speed, idle, no steering
    // The Demands should all be zero.
    auto controlSetConfiguration = SystemModelMocks::StandardControlSetConfiguration::Combined;
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );
}

TEST_F( TestStandardControlSetProcessor, TestTwinJetsCombined )
{
    // Set the Inputs to zero speed, idle, no steering
    // Then try some Reverse lever positions and check for correctness
    auto controlSetConfiguration = SystemModelMocks::StandardControlSetConfiguration::Combined;
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    // Try one up, one down
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Combined ), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Combined ), SignalBipolar::Minimum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        PercentageBipolar::Minimum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );
}

TEST_F( TestStandardControlSetProcessor, TestTripleJetsFullAheadCombined )
{
    // Set the Inputs to full ahead, no steering
    // The Demands should all be Maximum.
    auto controlSetConfiguration = SystemModelMocks::StandardControlSetConfiguration::Combined;
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TripleJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Combined ), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Combined ), SignalBipolar::Maximum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );

}

TEST_F( TestStandardControlSetProcessor, TestTripleJetsFullReverseCombined )
{
    // Set the Inputs to full reverse, no steering
    // The Reverse Demand should be Minimum, while Throttle should be Maximum.
    auto controlSetConfiguration = SystemModelMocks::StandardControlSetConfiguration::Combined;
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TripleJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Combined ), SignalBipolar::Minimum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Combined ), SignalBipolar::Minimum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar::Minimum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
        PercentageBipolar::Minimum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        PercentageBipolar::Minimum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );

}

TEST_F( TestStandardControlSetProcessor, TestTripleJetsZeroSpeedIdleCombined )
{
    // Set the Inputs to zero speed, idle, no steering
    // The Demands should all be zero.
    auto controlSetConfiguration = SystemModelMocks::StandardControlSetConfiguration::Combined;
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TripleJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );
}


class TestStandardControlSetProcessorTwoLevers :
    public TestStandardControlSetProcessor,
    public ::testing::WithParamInterface<SystemModelMocks::StandardControlSetConfiguration>
{
};

INSTANTIATE_TEST_CASE_P( DualLeversTest,
                         TestStandardControlSetProcessorTwoLevers,
                         ::testing::Values( SystemModelMocks::StandardControlSetConfiguration::DualThrottleLeft,
                                            SystemModelMocks::StandardControlSetConfiguration::DualThrottleRight,
                                            SystemModelMocks::StandardControlSetConfiguration::ThrottleOuter,
                                            SystemModelMocks::StandardControlSetConfiguration::ThrottleInner,
                                            SystemModelMocks::StandardControlSetConfiguration::Separate ) );

TEST_P( TestStandardControlSetProcessorTwoLevers, TestTwinJetsZeroSpeedIdle )
{
    // Set the Inputs to zero speed, idle, no steering
    // The Demands should all be zero.
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );
}

TEST_P( TestStandardControlSetProcessorTwoLevers, TestTwinJetsReverse )
{
    // Set the Inputs to zero speed, idle, no steering
    // Then try some Reverse lever positions and check for correctness
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    // Try one up, one down
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Minimum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar::Minimum, CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );
}

TEST_P( TestStandardControlSetProcessorTwoLevers, TestTwinJetsThrottle )
{
    // Set the Inputs to zero speed, idle, no steering
    // Then try some Throttle lever positions and check for correctness
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    // Try one up, one down
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Minimum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar::Minimum ), PercentageBipolar( 0 ) );

    // Try at -50%, one at 50%
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Throttle ), Convert::ConstantTo<SignalBipolar>(-50), 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Throttle ), Convert::ConstantTo<SignalBipolar>(50), 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ), CalculateThrottle( Convert::ConstantTo<PercentageUnipolar>( 25 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        PercentageBipolar( 0 ), CalculateThrottle( Convert::ConstantTo<PercentageUnipolar>( 75 ) ), PercentageBipolar( 0 ) );

    // Try both at 0%
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Throttle ), Convert::ConstantTo<SignalBipolar>(0), 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Throttle ), Convert::ConstantTo<SignalBipolar>(0), 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ), CalculateThrottle( Convert::ConstantTo<PercentageUnipolar>( 50 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        PercentageBipolar( 0 ), CalculateThrottle( Convert::ConstantTo<PercentageUnipolar>( 50 ) ), PercentageBipolar( 0 ) );
}

TEST_P( TestStandardControlSetProcessorTwoLevers, TestTwinJetsSteeringWheel )
{
    // Set the Inputs to zero speed, idle, no steering
    // Then try some Steering positions and check for correctness
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    // Try hard to starboard
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), SignalBipolar::Maximum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar::Maximum );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar::Maximum );

    // Try hard to port
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), SignalBipolar::Minimum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar::Minimum );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar::Minimum );

    // Try dead ahead
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), SignalBipolar(0), 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    // Test deadband (1.36% for Wheel)
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), Convert::ConstantTo<SignalBipolar>( 1.36 ), 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), Convert::ConstantTo<SignalBipolar>( 1.40 ), 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ),
                        Convert::ConstantTo<PercentageBipolar>( 0.04 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ),
                        Convert::ConstantTo<PercentageBipolar>( 0.04 ) );

}

TEST_P( TestStandardControlSetProcessorTwoLevers, TestTwinJetsJoystick )
{
    // Set the Inputs to zero speed, idle, no steering
    // Then try some Steering positions and check for correctness
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Joystick;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    // Try hard to starboard
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), SignalBipolar::Maximum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar::Maximum );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar::Maximum );

    // Try hard to port
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), SignalBipolar::Minimum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar::Minimum );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar::Minimum );

    // Try dead ahead
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), SignalBipolar( 0 ), 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    // Test deadband (10.2% for Joystick)
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), Convert::ConstantTo<SignalBipolar>( 10.2 ), 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), Convert::ConstantTo<SignalBipolar>( 10.3 ), 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ),
                        Convert::ConstantTo<PercentageBipolar>( 0.115 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ),
                        Convert::ConstantTo<PercentageBipolar>( 0.115 ) );
}

TEST_P( TestStandardControlSetProcessorTwoLevers, TestTwinJetsTiller)
{
    // Set the Inputs to zero speed, idle, no steering
    // Then try some Steering positions and check for correctness
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Tiller;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    // Try hard to starboard
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), SignalBipolar::Maximum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar::Maximum );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar::Maximum );

    // Try hard to port
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), SignalBipolar::Minimum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar::Minimum );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar::Minimum );

    // Try dead ahead
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), SignalBipolar( 0 ), 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    // Test deadband (4.08% for Tiller)
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), Convert::ConstantTo<SignalBipolar>( 4.08 ), 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), Convert::ConstantTo<SignalBipolar>( 4.10 ), 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ),
                        Convert::ConstantTo<PercentageBipolar>( 0.015 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ),
                        Convert::ConstantTo<PercentageBipolar>( 0.015 ) );
}

TEST_P( TestStandardControlSetProcessorTwoLevers, TestTripleJetsInvalidControlSet )
{
    // Unbind the Wheel from the Mock Control Set
    // Set the Inputs to zero speed, idle, no steering
    // Then try some Steering positions and check that it comes back with Unknown Steering
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TripleJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );
    Mocks().pStandardControlSet->Bind( nullptr );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar::Unknown );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar::Unknown );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar::Unknown );
}

TEST_P( TestStandardControlSetProcessorTwoLevers, TestTripleJetsInvalidInput )
{
    // Set all of the Inputs to Error.
    // this should return true, and set all of the Demands to Unknown
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TripleJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Error, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Error, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Error, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Error, 0, Mocks().Flags );
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), SignalBipolar::Error, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar::Unknown, PercentageUnipolar::Unknown, PercentageBipolar::Unknown );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
                        PercentageBipolar::Unknown, PercentageUnipolar::Unknown, PercentageBipolar::Unknown );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar::Unknown, PercentageUnipolar::Unknown, PercentageBipolar::Unknown );
}

TEST_P( TestStandardControlSetProcessorTwoLevers, TestInvalidJet )
{
    // Set the Inputs to zero speed, idle, no steering
    // An Invalid jet should just return false, and leave all the values as initialised
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    HamJet::Models::SystemModels::AVX3::PropulsionLine InvalidPropulsionLine;
    InvalidPropulsionLine.SetBoundLocation( PropulsionLineLocation::Unknown );
    HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand InvalidPropulsionDemand( InvalidPropulsionLine.BoundLocation(),    // Location
                                                                                     false,                          // Requesting Remote
                                                                                     true, true, true,               // Apply Steering/Reverse/Throttle Ramp
                                                                                     PercentageLowShorter::Unknown,  // Minimum Throttle
                                                                                     GearboxState::Unknown,          // Gearbox
                                                                                     PercentageBipolar::Unknown,         // Steering
                                                                                     PercentageBipolar::Unknown,         // Reverse
                                                                                     PercentageUnipolar::Unknown,    // Throttle
                                                                                     false );                        // Control Input At Zero Position

    ControlSetProcessorData::StandardControlSet controlSet( Mocks().pStandardControlSet );
    ControlSetProcessorData::PropulsionLineSummary propulsionLineSummary( Mocks().SystemModel().PropulsionLines() );

    bool invalidSuccess = StandardControlSetProcessor::UpdateDemandMessage( InvalidPropulsionDemand, InvalidPropulsionLine,
                                                                            controlSet, propulsionLineSummary );
    EXPECT_EQ( invalidSuccess, false );
    EXPECT_EQ( InvalidPropulsionDemand.RemoteBackupControllerIsActive, false );
    EXPECT_EQ( InvalidPropulsionDemand.Reverse, PercentageBipolar::Unknown );
    EXPECT_EQ( InvalidPropulsionDemand.Throttle, PercentageUnipolar::Unknown );
    EXPECT_EQ( InvalidPropulsionDemand.Steering, PercentageBipolar::Unknown );
}

TEST_P( TestStandardControlSetProcessorTwoLevers, TestTripleJetsZeroSpeedIdle )
{
    // Set the Inputs to zero speed, idle, no steering
    // The Demands should all be zero.
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TripleJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );
}

TEST_P( TestStandardControlSetProcessorTwoLevers, TestTripleJetsFunctions )
{
    // Port Reverse: 100%
    // Stbd Reverse: -100%
    // Port Throttle: 100%
    // Stbd Throttle: -100% (lever position -100% -> 0% throttle)
    // Idle Adjust: 5%
    // Expected demands are calculated base on "Levers.vsd -> Act Centre Jet Demands"
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TripleJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Minimum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Minimum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
                        Convert::FloatTo<PercentageBipolar>( -35.415f ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar::Minimum, CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    // Set Port Outer gearbox to neutral
    int index = Mocks().GetPropulsionLineIndex( jetConfiguration, PropulsionLineLocation::PortOuter );
    UpdateSource( Mocks().pPropulsionOutputControllers[index]->ShaftEngagementOutput(), GearboxState::Neutral, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
                        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar::Minimum, CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    // Set Port Outer gearbox to drive and Stbd Outer gearbox to neutral
    index = Mocks().GetPropulsionLineIndex( jetConfiguration, PropulsionLineLocation::PortOuter );
    UpdateSource( Mocks().pPropulsionOutputControllers[index]->ShaftEngagementOutput(), GearboxState::Drive, 0, Mocks().Flags );
    index = Mocks().GetPropulsionLineIndex( jetConfiguration, PropulsionLineLocation::StarboardOuter );
    UpdateSource( Mocks().pPropulsionOutputControllers[index]->ShaftEngagementOutput(), GearboxState::Neutral, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
                        PercentageBipolar::Minimum, CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar::Minimum, CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    // Set both Port Outer and Stbd Outer gearboxes to neutral
    index = Mocks().GetPropulsionLineIndex( jetConfiguration, PropulsionLineLocation::PortOuter );
    UpdateSource( Mocks().pPropulsionOutputControllers[index]->ShaftEngagementOutput(), GearboxState::Neutral, 0, Mocks().Flags );
    index = Mocks().GetPropulsionLineIndex( jetConfiguration, PropulsionLineLocation::StarboardOuter );
    UpdateSource( Mocks().pPropulsionOutputControllers[index]->ShaftEngagementOutput(), GearboxState::Neutral, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
                        PercentageBipolar::Maximum, Convert::FloatTo<PercentageUnipolar>( 22.5f ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar::Minimum, CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    // Port Reverse: -100%
    // Stbd Reverse: 0%
    // Port Throttle: 100%
    // Stbd Throttle: -100%
    // Expected demands are calculated base on "Levers.vsd -> Act Centre Jet Demands"
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Minimum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar(0), 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Minimum, 0, Mocks().Flags );

    // Set both Port Outer and Stbd Outer gearboxes to drive
    index = Mocks().GetPropulsionLineIndex( jetConfiguration, PropulsionLineLocation::PortOuter );
    UpdateSource( Mocks().pPropulsionOutputControllers[index]->ShaftEngagementOutput(), GearboxState::Drive, 0, Mocks().Flags );
    index = Mocks().GetPropulsionLineIndex( jetConfiguration, PropulsionLineLocation::StarboardOuter );
    UpdateSource( Mocks().pPropulsionOutputControllers[index]->ShaftEngagementOutput(), GearboxState::Drive, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar::Minimum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
                        PercentageBipolar::Minimum, Convert::FloatTo<PercentageUnipolar>( 84.375f ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar::Minimum ), PercentageBipolar( 0 ) );
}

TEST_P( TestStandardControlSetProcessorTwoLevers, TestCentreDemandAllocationBias )
{
    // Centre Demand Allocation Bias set to 0%
    // Port Reverse: 100%
    // Stbd Reverse: -100%
    // Port Throttle: 100%
    // Stbd Throttle: -100% (lever position -100% -> 0% throttle)
    // Idle Adjust: 5%
    // Expected demands are calculated base on "Levers.vsd -> Act Centre Jet Demands"

    // Centre Demand Allocation Bias set to 100% and repeat

    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TripleJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );
    Mocks().MockCentreDemandAllocationBias = PercentageShort( 0 );

    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Minimum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Minimum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
                        PercentageBipolar::Minimum, CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar::Minimum, CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    Mocks().MockCentreDemandAllocationBias = PercentageShort( 100 );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
                        PercentageBipolar::Maximum, Convert::FloatTo<PercentageUnipolar>( 22.5f ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar::Minimum, CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );
}

TEST_P( TestStandardControlSetProcessorTwoLevers, TestCentreJetAverage )
{
    // CentreDemandAllocationIsCalculated set to false
    // Port Reverse: 100%
    // Stbd Reverse: -100%
    // Port Throttle: 100%
    // Stbd Throttle: -100% (lever position -100% -> 0% throttle)
    // Expected demands are calculated base on "Levers.vsd -> Act Centre Jet Demands"
    // Centre Jet demand is the average of Port and Starboard. Zero speed and 50% throttle in this case.

    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TripleJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );
    Mocks().MockCentreDemandAllocationIsCalculated = false;

    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Minimum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Minimum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
                        Convert::FloatTo<PercentageBipolar>( 0.0f ), CalculateThrottle( Convert::FloatTo<PercentageUnipolar>( 50.0f ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar::Minimum, CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );
}

TEST_P( TestStandardControlSetProcessorTwoLevers, TestQuadJetsZeroSpeedIdle )
{
    // Set the Inputs to zero speed, idle, no steering
    // The Demands should all be zero.
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::QuadJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortInner,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardInner,
                        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar( 0 ) ), PercentageBipolar( 0 ) );
}

TEST_P( TestStandardControlSetProcessorTwoLevers, TestQuadJetsFunctions )
{
    // Port Reverse: 100%
    // Stbd Reverse: -100%
    // Port Throttle: 100%
    // Stbd Throttle: 0% (0% lever position = 50% throttle)
    // Steering hard to starboard
    // Expected: PortOuter = PortInner = 100% forward, full throttle and 100% starboard
    //           StarboardOuter = StarboardInner = 100% astern, half throttle and 100% starboard
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::QuadJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Minimum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar( 0 ), 0, Mocks().Flags );
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), SignalBipolar::Maximum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
                        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar::Maximum );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortInner,
                        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar::Maximum );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
                        PercentageBipolar::Minimum, CalculateThrottle( Convert::FloatTo<PercentageUnipolar>( 50.0f ) ), PercentageBipolar::Maximum );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardInner,
                        PercentageBipolar::Minimum, CalculateThrottle( Convert::FloatTo<PercentageUnipolar>( 50.0f ) ), PercentageBipolar::Maximum );
}

TEST_P( TestStandardControlSetProcessorTwoLevers, TestTwinJetsDeadAheadAdjustment )
{
    // Set the Inputs to zero speed, idle, dead ahead
    // Then apply an Adjustment, try some Helm Steering positions and check for correctness
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    // Set a -5% Adjustment
    SetDeadAheadAdjustment( Convert::ConstantTo<PercentageShortBipolar>( -100 ) );
    EXPECT_EQ( VesselControlAdjustments::DeadAheadAdjustment(), Convert::ConstantTo<PercentageBipolar>( -5.0 ) );

    // 0% Steering Input => -5.0% Steering Demand
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        Convert::ConstantTo<PercentageBipolar>( -5.0 ) );

    // 5% Steering Input => 0.25% Steering Demand
    // NOTE: Steering Input allows for Helm Deadband (1.36% according to ControlSetProcessorData::StandardControlSet::_HelmDeadband)
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), Convert::ConstantTo<SignalBipolar>( (0.05 * (100.0 - 1.360)) + 1.360 ) + 1, 0, Mocks().Flags );
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        Convert::ConstantTo<PercentageBipolar>( 0.25 ) );

    // 50% Steering Input => 47.5% Steering Demand
    // NOTE: Steering Input allows for Helm Deadband (1.36% according to ControlSetProcessorData::StandardControlSet::_HelmDeadband)
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), Convert::ConstantTo<SignalBipolar>( (0.50 * (100.0 - 1.360)) + 1.360 ), 0, Mocks().Flags );
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        Convert::ConstantTo<PercentageBipolar>( 47.5 ) );

    // 100% Steering Input => 100% Steering Demand
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), SignalBipolar::NominalMaximum, 0, Mocks().Flags );
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar::NominalMaximum );

    // -5% Steering Input => -9.75% Steering Demand
    // NOTE: Steering Input allows for Helm Deadband (1.36% according to ControlSetProcessorData::StandardControlSet::_HelmDeadband)
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), Convert::ConstantTo<SignalBipolar>( (-0.05 * (100.0 - 1.360)) - 1.360 ) - 1, 0, Mocks().Flags );
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        Convert::ConstantTo<PercentageBipolar>( -9.75 ) );

    // -50% Steering Input => -52.5% Steering Demand
    // NOTE: Steering Input allows for Helm Deadband (1.36% according to ControlSetProcessorData::StandardControlSet::_HelmDeadband)
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), Convert::ConstantTo<SignalBipolar>( (-0.50 * (100.0 - 1.360)) - 1.360 ), 0, Mocks().Flags );
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        Convert::ConstantTo<PercentageBipolar>( -52.5 ) );

    // -100% Steering Input => -100% Steering Demand
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), SignalBipolar::NominalMinimum, 0, Mocks().Flags );
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar::NominalMinimum );

    // Return Steering Input to ZERO
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), 0, 0, Mocks().Flags );

    // Set a +2% Adjustment
    SetDeadAheadAdjustment( Convert::ConstantTo<PercentageShortBipolar>( 40 ) );
    EXPECT_EQ( VesselControlAdjustments::DeadAheadAdjustment(), Convert::ConstantTo<PercentageBipolar>( 2.0 ) );

    // 0% Steering Input => 2% Steering Demand
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        Convert::ConstantTo<PercentageBipolar>( 2.0 ) );

    // 5% Steering Input => 6.9% Steering Demand
    // NOTE: Steering Input allows for Helm Deadband (1.36% according to ControlSetProcessorData::StandardControlSet::_HelmDeadband)
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), Convert::ConstantTo<SignalBipolar>( (0.05 * (100.0 - 1.360)) + 1.360 ) + 1, 0, Mocks().Flags );
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        Convert::ConstantTo<PercentageBipolar>( 6.9 ) );

    // 50% Steering Input => 51.0% Steering Demand
    // NOTE: Steering Input allows for Helm Deadband (1.36% according to ControlSetProcessorData::StandardControlSet::_HelmDeadband)
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), Convert::ConstantTo<SignalBipolar>( (0.50 * (100.0 - 1.360)) + 1.360 ), 0, Mocks().Flags );
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        Convert::ConstantTo<PercentageBipolar>( 51.0 ) );

    // 100% Steering Input => 100% Steering Demand
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), SignalBipolar::NominalMaximum, 0, Mocks().Flags );
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar::NominalMaximum );

    // -5% Steering Input => -3.1% Steering Demand
    // NOTE: Steering Input allows for Helm Deadband (1.36% according to ControlSetProcessorData::StandardControlSet::_HelmDeadband)
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), Convert::ConstantTo<SignalBipolar>( (-0.05 * (100.0 - 1.360)) - 1.360 ) - 1, 0, Mocks().Flags );
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        Convert::ConstantTo<PercentageBipolar>( -3.1 ) );

    // -50% Steering Input => -49.0% Steering Demand
    // NOTE: Steering Input allows for Helm Deadband (1.36% according to ControlSetProcessorData::StandardControlSet::_HelmDeadband)
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), Convert::ConstantTo<SignalBipolar>( (-0.50 * (100.0 - 1.360)) - 1.360 ), 0, Mocks().Flags );
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        Convert::ConstantTo<PercentageBipolar>( -49.0 ) );

    // -100% Steering Input => -100% Steering Demand
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), SignalBipolar::NominalMinimum, 0, Mocks().Flags );
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar::NominalMinimum );
}

TEST_P( TestStandardControlSetProcessorTwoLevers, TestTwinJetsZeroSpeedAdjustment )
{
    // Set the Inputs to zero speed, idle, dead ahead
    // Then apply an Adjustment, try some Reverse Lever positions and check for correctness
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    // Set a -5% Adjustment
    SetZeroSpeedAdjustment( Convert::ConstantTo<PercentageShortBipolar>( -100 ) );
    EXPECT_EQ( VesselControlAdjustments::ZeroSpeedAdjustment(), Convert::ConstantTo<PercentageBipolar>( -5.0 ) );

    // 0% Reverse Input => -5.0% Reverse Demand
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        Convert::ConstantTo<PercentageBipolar>( -5.0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar( 0 ) );
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        Convert::ConstantTo<PercentageBipolar>( -5.0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar( 0 ) );

    // Try one up, one down
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Minimum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        Convert::ConstantTo<PercentageBipolar>( 100.0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar( 0 ) );
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        Convert::ConstantTo<PercentageBipolar>( -100.0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar( 0 ) );

    // Try one half-up, one half-down
    // NOTE: Reverse Input allows for Lever Deadband (7.846% according to ControlSetProcessorData::StandardControlSet::_ReverseLeverDeadband)
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Reverse ), Convert::ConstantTo<SignalBipolar>( ( 0.50 * (100.0 - 7.846)) + 7.846 ) + 1, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Starboard, HamJet::Types::HJTypes::ControlSurface::Reverse ), Convert::ConstantTo<SignalBipolar>( (-0.50 * (100.0 - 7.846)) - 7.846 ) - 1, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        Convert::ConstantTo<PercentageBipolar>( 47.5 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar( 0 ) );
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        Convert::ConstantTo<PercentageBipolar>( -52.5 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar( 0 ) );
}


class TestStandardControlSetProcessorSingleMixedLever :
    public TestStandardControlSetProcessor,
    public ::testing::WithParamInterface<SystemModelMocks::StandardControlSetConfiguration>
{
};

INSTANTIATE_TEST_CASE_P( SingleMixedLeversTest,
                         TestStandardControlSetProcessorSingleMixedLever,
                         ::testing::Values( SystemModelMocks::StandardControlSetConfiguration::ThrottleLeft,
                                            SystemModelMocks::StandardControlSetConfiguration::ThrottleRight ) );

TEST_P( TestStandardControlSetProcessorSingleMixedLever, TestSingleJetZeroSpeedAdjustment )
{
    // Set the Inputs to zero speed, idle, dead ahead
    // Then apply an Adjustment, try some Reverse Lever positions and check for correctness
    SystemModelMocks::StandardControlSetConfiguration controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::SingleJet;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    // Set a -5% Adjustment
    SetZeroSpeedAdjustment( Convert::ConstantTo<PercentageShortBipolar>( -100 ) );
    EXPECT_EQ( VesselControlAdjustments::ZeroSpeedAdjustment(), Convert::ConstantTo<PercentageBipolar>( -5.0 ) );

    // 0% Reverse Input => -5.0% Reverse Demand
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
        Convert::ConstantTo<PercentageBipolar>( -5.0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar( 0 ) );

    // Try up
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::All, HamJet::Types::HJTypes::ControlSurface::Reverse ),
                  SignalBipolar::Maximum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
        Convert::ConstantTo<PercentageBipolar>( 100.0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar( 0 ) );

    // Try down
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::All, HamJet::Types::HJTypes::ControlSurface::Reverse ),
                  SignalBipolar::Minimum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
        Convert::ConstantTo<PercentageBipolar>( -100.0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar( 0 ) );

    // Try half
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::All, HamJet::Types::HJTypes::ControlSurface::Reverse ),
                  Convert::ConstantTo<SignalBipolar>( ( 0.50 * ( 100.0 - 7.846 ) ) + 7.846 ) + 1, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
        Convert::ConstantTo<PercentageBipolar>( 47.5 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar( 0 ) );
}

TEST_P( TestStandardControlSetProcessorSingleMixedLever, TestInvalidJet )
{
    // Set the Inputs to zero speed, idle, no steering
    // An Invalid jet should just return false, and leave all the values as initialised
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    HamJet::Models::SystemModels::AVX3::PropulsionLine InvalidPropulsionLine;
    InvalidPropulsionLine.SetBoundLocation( PropulsionLineLocation::Unknown );
    HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand InvalidPropulsionDemand( InvalidPropulsionLine.BoundLocation(),    // Location
                                                                            false,                          // Requesting Remote
                                                                            true, true, true,               // Apply Steering/Reverse/Throttle Ramp
                                                                            PercentageLowShorter::Unknown,  // Minimum Throttle
                                                                            GearboxState::Unknown,          // Gearbox
                                                                            PercentageBipolar::Unknown,     // Steering
                                                                            PercentageBipolar::Unknown,     // Reverse
                                                                            PercentageUnipolar::Unknown,    // Throttle
                                                                            false);                         // Control Input At Zero Speed Position

    ControlSetProcessorData::StandardControlSet controlSet( Mocks().pStandardControlSet );
    ControlSetProcessorData::PropulsionLineSummary propulsionLineSummary( Mocks().SystemModel().PropulsionLines() );

    bool invalidSuccess = StandardControlSetProcessor::UpdateDemandMessage( InvalidPropulsionDemand, InvalidPropulsionLine,
                                                                            controlSet, propulsionLineSummary );
    EXPECT_EQ( invalidSuccess, false );
    EXPECT_EQ( InvalidPropulsionDemand.RemoteBackupControllerIsActive, false );
    EXPECT_EQ( InvalidPropulsionDemand.Reverse, PercentageBipolar::Unknown );
    EXPECT_EQ( InvalidPropulsionDemand.Throttle, PercentageUnipolar::Unknown );
    EXPECT_EQ( InvalidPropulsionDemand.Steering, PercentageBipolar::Unknown );
}

// This is currently not supported. I added here just to show what are the expected demands from propulsion line with
//  single mixed lever on multiple jets
TEST_P( TestStandardControlSetProcessorSingleMixedLever, TestTwinJetsZeroSpeedAdjustment )
{
    // Set the Inputs to zero speed, idle, dead ahead
    // Then apply an Adjustment, try some Reverse Lever positions and check for correctness
    SystemModelMocks::StandardControlSetConfiguration controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    // Set a -5% Adjustment
    SetZeroSpeedAdjustment( Convert::ConstantTo<PercentageShortBipolar>( -100 ) );
    EXPECT_EQ( VesselControlAdjustments::ZeroSpeedAdjustment(), Convert::ConstantTo<PercentageBipolar>( -5.0 ) );

    // 0% Reverse Input => -5.0% Reverse Demand
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        Convert::ConstantTo<PercentageBipolar>( -5.0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar( 0 ) );
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        Convert::ConstantTo<PercentageBipolar>( -5.0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar( 0 ) );

    // Try all up ( single lever control all buckets )
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::All, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Maximum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        Convert::ConstantTo<PercentageBipolar>( 100.0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        Convert::ConstantTo<PercentageBipolar>( 100.0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar( 0 ) );

    // Try all down ( single lever control all buckets )
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::All, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Minimum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        Convert::ConstantTo<PercentageBipolar>( -100.0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        Convert::ConstantTo<PercentageBipolar>( -100.0 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar( 0 ) );


    // Try all half ( single lever control all buckets )
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Port, HamJet::Types::HJTypes::ControlSurface::Reverse ), Convert::ConstantTo<SignalBipolar>( ( 0.50 * ( 100.0 - 7.846 ) ) + 7.846 ) + 1, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        Convert::ConstantTo<PercentageBipolar>( 47.5 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar( 0 ) );
    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        Convert::ConstantTo<PercentageBipolar>( 47.5 ),
        CalculateThrottle( PercentageUnipolar( 0 ) ),
        PercentageBipolar( 0 ) );
}

// This is currently not supported. I added here just to show what are the expected demands from propulsion line with
//  single mixed lever on multiple jets
TEST_P( TestStandardControlSetProcessorSingleMixedLever, TestTwinJetsThrottle )
{
    // Set the Inputs to zero speed, idle, no steering
    // Then try some Throttle lever positions and check for correctness
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TwinJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    // Try all up
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::All, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Maximum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar( 0 ) );

    // Try all down
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::All, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Minimum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar::Minimum ), PercentageBipolar( 0 ) );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        PercentageBipolar( 0 ), CalculateThrottle( PercentageUnipolar::Minimum ), PercentageBipolar( 0 ) );
}

// This is currently not supported. I added here just to show what are the expected demands from propulsion line with
//  single mixed lever on multiple jets
TEST_P( TestStandardControlSetProcessorSingleMixedLever, TestQuadJetsFunctions )
{
    // cruise 4 jets
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::QuadJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    // Full speed!
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::All, ControlSurface::Reverse ), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::All, ControlSurface::Throttle ), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), SignalBipolar::Maximum, 0, Mocks().Flags );

    for ( auto propulsionLine : { PropulsionLineLocation::PortOuter, PropulsionLineLocation::PortInner,
                                  PropulsionLineLocation::StarboardOuter, PropulsionLineLocation::StarboardInner } )
    {
        ExpectDemandsEqual( jetConfiguration,
                            propulsionLine,
                            PercentageBipolar::Maximum,
                            CalculateThrottle( PercentageUnipolar::Maximum ),
                            PercentageBipolar::Maximum );
    }
}

TEST_P( TestStandardControlSetProcessorSingleMixedLever, TestSingleJetFunctions )
{
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::SingleJet;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Centre, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Centre, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Maximum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre, PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ),
        PercentageBipolar::Maximum );


    // Set Centre gearbox to neutral
    int index = Mocks().GetPropulsionLineIndex( jetConfiguration, PropulsionLineLocation::Centre );
    UpdateSource( Mocks().pPropulsionOutputControllers[index]->ShaftEngagementOutput(), GearboxState::Neutral, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar::Maximum );

    // Return to normal.  Set Centre gearbox to drive
    index = Mocks().GetPropulsionLineIndex( jetConfiguration, PropulsionLineLocation::Centre );
    UpdateSource( Mocks().pPropulsionOutputControllers[index]->ShaftEngagementOutput(), GearboxState::Drive, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar::Maximum );


    // Reverse: -100%
    // Throttle: 100%
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Centre, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Minimum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Centre, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Maximum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
        PercentageBipolar::Minimum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar::Maximum );

    // Reverse: +100%
    // Throttle: 0%
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Centre, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::Centre, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Minimum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Minimum ), PercentageBipolar::Maximum );
}

// This is currently not supported. I added here just to show what are the expected demands from propulsion line with
//  single mixed lever on multiple jets
TEST_P( TestStandardControlSetProcessorSingleMixedLever, TestTripleJetsFunctions )
{
    //cruise 3 jets
    auto controlSetConfiguration = GetParam();
    auto helmConfiguration = SystemModelMocks::HelmConfiguration::Wheel;
    auto jetConfiguration = SystemModelMocks::JetConfiguration::TripleJets;
    Mocks().MockStandardControlSetInit( controlSetConfiguration, helmConfiguration, jetConfiguration );

    UpdateSource( Mocks().pStandardControlSet->SteeringInput(), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::All, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Maximum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::All, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Maximum, 0, Mocks().Flags );

    for ( auto propulsionLine : { PropulsionLineLocation::PortOuter,
                                  PropulsionLineLocation::Centre,
                                  PropulsionLineLocation::StarboardOuter } )
    {
        ExpectDemandsEqual( jetConfiguration, propulsionLine, PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ),
                            PercentageBipolar::Maximum );
    }

    // Set Port Outer gearbox to neutral
    int index = Mocks().GetPropulsionLineIndex( jetConfiguration, PropulsionLineLocation::PortOuter );
    UpdateSource( Mocks().pPropulsionOutputControllers[index]->ShaftEngagementOutput(), GearboxState::Neutral, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar::Maximum );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar::Maximum );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar::Maximum );

    // Set Port Outer gearbox to drive and Stbd Outer gearbox to neutral
    index = Mocks().GetPropulsionLineIndex( jetConfiguration, PropulsionLineLocation::PortOuter );
    UpdateSource( Mocks().pPropulsionOutputControllers[index]->ShaftEngagementOutput(), GearboxState::Drive, 0, Mocks().Flags );
    index = Mocks().GetPropulsionLineIndex( jetConfiguration, PropulsionLineLocation::StarboardOuter );
    UpdateSource( Mocks().pPropulsionOutputControllers[index]->ShaftEngagementOutput(), GearboxState::Neutral, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar::Maximum );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar::Maximum );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar::Maximum );

    // Set both Port Outer and Stbd Outer gearboxes to neutral
    index = Mocks().GetPropulsionLineIndex( jetConfiguration, PropulsionLineLocation::PortOuter );
    UpdateSource( Mocks().pPropulsionOutputControllers[index]->ShaftEngagementOutput(), GearboxState::Neutral, 0, Mocks().Flags );
    index = Mocks().GetPropulsionLineIndex( jetConfiguration, PropulsionLineLocation::StarboardOuter );
    UpdateSource( Mocks().pPropulsionOutputControllers[index]->ShaftEngagementOutput(), GearboxState::Neutral, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar::Maximum );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar::Maximum );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        PercentageBipolar::Maximum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar::Maximum );

    // Return to normal. Set both Port Outer and Stbd Outer gearboxes to drive
    index = Mocks().GetPropulsionLineIndex( jetConfiguration, PropulsionLineLocation::PortOuter );
    UpdateSource( Mocks().pPropulsionOutputControllers[index]->ShaftEngagementOutput(), GearboxState::Drive, 0, Mocks().Flags );
    index = Mocks().GetPropulsionLineIndex( jetConfiguration, PropulsionLineLocation::StarboardOuter );
    UpdateSource( Mocks().pPropulsionOutputControllers[index]->ShaftEngagementOutput(), GearboxState::Drive, 0, Mocks().Flags );

    // Reverse: -100%
    // Throttle: 100%
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::All, HamJet::Types::HJTypes::ControlSurface::Reverse ), SignalBipolar::Minimum, 0, Mocks().Flags );
    UpdateSource( *Mocks().pStandardControlSet->Input( InputTarget::All, HamJet::Types::HJTypes::ControlSurface::Throttle ), SignalBipolar::Maximum, 0, Mocks().Flags );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::PortOuter,
        PercentageBipolar::Minimum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar::Maximum );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::Centre,
        PercentageBipolar::Minimum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar::Maximum );

    ExpectDemandsEqual( jetConfiguration, PropulsionLineLocation::StarboardOuter,
        PercentageBipolar::Minimum, CalculateThrottle( PercentageUnipolar::Maximum ), PercentageBipolar::Maximum );
}
