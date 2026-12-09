/// Test the AdvancedControlProcessor
///

// Includes
#include "gtest/gtest.h"

#include "AdvancedControlProcessor.h"
#include "VesselControlMeasurements.h"
#include "VesselControlParameters.h"

#include "Dummies/SystemModelMocks.h"
#include "Dummies/MockVesselControlParameters.mock.h"
#include "Dummies/MockVesselControlMeasurements.mock.h"
#include "Dummies/MockContext.mock.h"

#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"
#include "HJThrustModels/VesselModel.h"

using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Models::Control;
using namespace HamJet::Models;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace AVX3;

class TestAdvancedControlProcessor : public testing::Test
{
public:

    static const uint32_t JetCount = 2;

    RemotePropulsionVectorDemand PropulsionVectorDemandMsgs[2];
    GearboxState gearboxDemands[JetCount];
    VesselVectorControlCapability VesselVectorControlCapabilityMsg = { UnityScalar::NotFitted,
                                                                       UnityScalarShortish::NotFitted,
                                                                       UnityScalarShortish::NotFitted,
                                                                       UnityScalarShortish::NotFitted,
                                                                       UnityScalarShortish::NotFitted };
    VesselVectorFeedback VesselVectorFeedbackMsg = { SignalBipolar::NotFitted, SignalBipolar::NotFitted, SignalBipolar::NotFitted };

    void SetUp() override
    {
        MockContext::PropulsionLineCountContext = JetCount;
        MockParameters::AdvancedControlsOnlyUseOuterPropulsionLinesParam = false;
        MockMeasurements::AdvancedControlsIdleJackMeasurement = PercentageShort::NotFitted;
        for ( uint32_t i = 0; i < JetCount; i++ )
        {
            MockParameters::JetOffsetsParam[i].InX = Convert::FloatTo<LengthHigh>( 10.0f );
            MockParameters::JetOffsetsParam[i].InY = Convert::FloatTo<Length>( 1.0f );

            // These are the thrust envelopes for a HJ364
            MockMeasurements::JetThrustEnvelopeMeasurement[i][0] = Convert::FloatTo<ThrustLong>( 23321.4f );
            MockMeasurements::JetThrustEnvelopeMeasurement[i][1] = Convert::FloatTo<ThrustLong>( 14734.6f );
            MockMeasurements::JetThrustEnvelopeMeasurement[i][2] = Convert::FloatTo<ThrustLong>( 9422.5f );
        }

        Mocks().MockPropulsionLinesInit( SystemModelMocks::JetConfiguration::TwinJets, HamJet::Types::HJTypes::GearboxState::Drive );
        Mocks().MockAdvancedControllerInit();

        PropulsionVectorDemandMsgs[0] = RemotePropulsionVectorDemand( PropulsionLineLocation::PortOuter,
                                                                      GearboxState::Unknown,
                                                                      false, false,
                                                                      PercentageShortishisher::Error, PercentageShortishisher::Error,
                                                                      PercentageBipolar::Unknown, PercentageBipolar::Unknown );
        PropulsionVectorDemandMsgs[1] = RemotePropulsionVectorDemand( PropulsionLineLocation::StarboardOuter,
                                                                      GearboxState::Unknown,
                                                                      false, false,
                                                                      PercentageShortishisher::Error, PercentageShortishisher::Error,
                                                                      PercentageBipolar::Unknown, PercentageBipolar::Unknown );

        AdvancedControlProcessor::HandleNewParametersLoaded();
    }

    void TearDown() override
    {
        Mocks().TearDownAll();
    }

    void CheckInvalidPropulsionVectorDemandMsgs()
    {
        EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
        EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
        EXPECT_EQ( PropulsionVectorDemandMsgs[0].Gearbox, GearboxState::Unknown );
        EXPECT_EQ( PropulsionVectorDemandMsgs[0].X, PercentageBipolar::Unknown );
        EXPECT_EQ( PropulsionVectorDemandMsgs[0].Y, PercentageBipolar::Unknown );

        EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::StarboardOuter );
        EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
        EXPECT_EQ( PropulsionVectorDemandMsgs[1].Gearbox, GearboxState::Unknown );
        EXPECT_EQ( PropulsionVectorDemandMsgs[1].X, PercentageBipolar::Unknown );
        EXPECT_EQ( PropulsionVectorDemandMsgs[1].Y, PercentageBipolar::Unknown );
    }


protected:
    static const uint32_t _DemandTolerance = 1;

    // We need to cheat to be able to manually update the Sources, but that's OK 'cos Unit Tests are allowed to cheat...
    static void UpdateSource( SystemModels::AVX3::Source<PercentageBipolar>& source,
                              PercentageBipolar::BaseT value, uint8_t identifier,
                              SystemModels::AVX3::SourceEvents& eventFlags )
    {
        auto& autoSource = static_cast<SystemModels::AVX3::GroupedAutoSource<PercentageBipolar>&>(source);
        autoSource.Update( value, identifier, eventFlags );
    }

    static void UpdateSource( SystemModels::AVX3::Source<SignalBipolar>& source,
                              SignalBipolar::BaseT value, uint8_t identifier,
                              SystemModels::AVX3::SourceEvents& eventFlags )
    {
        auto& autoSource = static_cast<SystemModels::AVX3::GroupedAutoSource<SignalBipolar>&>(source);
        autoSource.Update( value, identifier, eventFlags );
    }

    static void UpdateSource( SystemModels::AVX3::Source<ControlAllocationMethod>& source,
                              ControlAllocationMethod value, uint8_t identifier,
                              SystemModels::AVX3::SourceEvents& eventFlags )
    {
        auto& autoSource = static_cast<SystemModels::AVX3::GroupedAutoSource<ControlAllocationMethod>&>( source );
        autoSource.Update( value, identifier, eventFlags );
    }

};

class TestAdvancedControlProcessorTripleJet : public testing::Test
{
public:

    static const uint32_t JetCount = 3;

    RemotePropulsionVectorDemand PropulsionVectorDemandMsgs[JetCount];
    GearboxState gearboxDemands[JetCount];
    VesselVectorControlCapability VesselVectorControlCapabilityMsg = { UnityScalar::NotFitted,
                                                                       UnityScalarShortish::NotFitted,
                                                                       UnityScalarShortish::NotFitted,
                                                                       UnityScalarShortish::NotFitted,
                                                                       UnityScalarShortish::NotFitted };
    VesselVectorFeedback VesselVectorFeedbackMsg = { SignalBipolar::NotFitted, SignalBipolar::NotFitted, SignalBipolar::NotFitted };

    void SetUp() override
    {
        MockContext::PropulsionLineCountContext = JetCount;
        MockParameters::AdvancedControlsOnlyUseOuterPropulsionLinesParam = true;
        for ( uint32_t i = 0; i < JetCount; i++ )
        {
            MockParameters::JetOffsetsParam[i].InX = Convert::FloatTo<LengthHigh>( 10.0f );
            MockParameters::JetOffsetsParam[i].InY = Convert::FloatTo<Length>( 1.0f );

            // These are the thrust envelopes for a HJ364
            MockMeasurements::JetThrustEnvelopeMeasurement[i][0] = Convert::FloatTo<ThrustLong>( 23321.4f );
            MockMeasurements::JetThrustEnvelopeMeasurement[i][1] = Convert::FloatTo<ThrustLong>( 14734.6f );
            MockMeasurements::JetThrustEnvelopeMeasurement[i][2] = Convert::FloatTo<ThrustLong>( 9422.5f );
        }

        Mocks().MockPropulsionLinesInit( SystemModelMocks::JetConfiguration::TripleJets, HamJet::Types::HJTypes::GearboxState::Drive );
        Mocks().MockAdvancedControllerInit();

        PropulsionVectorDemandMsgs[0] = RemotePropulsionVectorDemand( PropulsionLineLocation::PortOuter,
                                                                      GearboxState::Unknown,
                                                                      false, false,
                                                                      PercentageShortishisher::Error, PercentageShortishisher::Error,
                                                                      PercentageBipolar::Unknown, PercentageBipolar::Unknown );
        PropulsionVectorDemandMsgs[1] = RemotePropulsionVectorDemand( PropulsionLineLocation::Centre,
                                                                      GearboxState::Unknown,
                                                                      false, false,
                                                                      PercentageShortishisher::Error, PercentageShortishisher::Error,
                                                                      PercentageBipolar::Unknown, PercentageBipolar::Unknown );
        PropulsionVectorDemandMsgs[2] = RemotePropulsionVectorDemand( PropulsionLineLocation::StarboardOuter,
                                                                      GearboxState::Unknown,
                                                                      false, false,
                                                                      PercentageShortishisher::Error, PercentageShortishisher::Error,
                                                                      PercentageBipolar::Unknown, PercentageBipolar::Unknown );

        AdvancedControlProcessor::HandleNewParametersLoaded();
    }

    void CheckInvalidPropulsionVectorDemandMsgs()
    {
        EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
        EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
        EXPECT_EQ( PropulsionVectorDemandMsgs[0].Gearbox, GearboxState::Unknown );
        EXPECT_EQ( PropulsionVectorDemandMsgs[0].X, PercentageBipolar::Unknown );
        EXPECT_EQ( PropulsionVectorDemandMsgs[0].Y, PercentageBipolar::Unknown );

        EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::Centre );
        EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
        EXPECT_EQ( PropulsionVectorDemandMsgs[1].Gearbox, GearboxState::Unknown );
        EXPECT_EQ( PropulsionVectorDemandMsgs[1].X, PercentageBipolar::Unknown );
        EXPECT_EQ( PropulsionVectorDemandMsgs[1].Y, PercentageBipolar::Unknown );

        EXPECT_EQ( PropulsionVectorDemandMsgs[2].Location, PropulsionLineLocation::StarboardOuter );
        EXPECT_FALSE( PropulsionVectorDemandMsgs[2].RemoteBackupControllerIsActive );
        EXPECT_EQ( PropulsionVectorDemandMsgs[2].Gearbox, GearboxState::Unknown );
        EXPECT_EQ( PropulsionVectorDemandMsgs[2].X, PercentageBipolar::Unknown );
        EXPECT_EQ( PropulsionVectorDemandMsgs[2].Y, PercentageBipolar::Unknown );
    }

    void TearDown() override
    {
        Mocks().TearDownAll();
    }


protected:
    static const uint32_t _DemandTolerance = 1;

    // We need to cheat to be able to manually update the Sources, but that's OK 'cos Unit Tests are allowed to cheat...
    static void UpdateSource( SystemModels::AVX3::Source<PercentageBipolar>& source,
                              PercentageBipolar::BaseT value, uint8_t identifier,
                              SystemModels::AVX3::SourceEvents& eventFlags )
    {
        auto& autoSource = static_cast<SystemModels::AVX3::GroupedAutoSource<PercentageBipolar>&>( source );
        autoSource.Update( value, identifier, eventFlags );
    }

    static void UpdateSource( SystemModels::AVX3::Source<SignalBipolar>& source,
                              SignalBipolar::BaseT value, uint8_t identifier,
                              SystemModels::AVX3::SourceEvents& eventFlags )
    {
        auto& autoSource = static_cast<SystemModels::AVX3::GroupedAutoSource<SignalBipolar>&>( source );
        autoSource.Update( value, identifier, eventFlags );
    }

    static void UpdateSource( SystemModels::AVX3::Source<ControlAllocationMethod>& source,
                              ControlAllocationMethod value, uint8_t identifier,
                              SystemModels::AVX3::SourceEvents& eventFlags )
    {
        auto& autoSource = static_cast<SystemModels::AVX3::GroupedAutoSource<ControlAllocationMethod>&>( source );
        autoSource.Update( value, identifier, eventFlags );
    }

};


TEST_F( TestAdvancedControlProcessor, TestUninitialised )
{
    // Reset the VesselModel to an uninitialised state
    VesselModel::Reset();

    bool success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                                   *Mocks().pAdvancedController,
                                                                                   Mocks().SystemModel().PropulsionLines() );
    EXPECT_FALSE( success );

    TestAdvancedControlProcessor::CheckInvalidPropulsionVectorDemandMsgs();

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, UnityScalar::NotFitted );

    success = AdvancedControlProcessor::UpdateVectorFeedbackMessage( VesselVectorFeedbackMsg, Mocks().SystemModel().PropulsionLines() );
    EXPECT_FALSE( success );
    EXPECT_EQ( VesselVectorFeedbackMsg.Surge, SignalBipolar::NotFitted );
    EXPECT_EQ( VesselVectorFeedbackMsg.Sway, SignalBipolar::NotFitted );
    EXPECT_EQ( VesselVectorFeedbackMsg.Yaw, SignalBipolar::NotFitted );
}

TEST_F( TestAdvancedControlProcessor, TestInvalidJetOffsetX )
{
    MockParameters::JetOffsetsParam[0].InX = LengthHigh::NotFitted;
    AdvancedControlProcessor::HandleNewParametersLoaded();

    bool success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                                   *Mocks().pAdvancedController,
                                                                                   Mocks().SystemModel().PropulsionLines() );
    EXPECT_FALSE( success );

    TestAdvancedControlProcessor::CheckInvalidPropulsionVectorDemandMsgs();

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, UnityScalar::NotFitted );

    success = AdvancedControlProcessor::UpdateVectorFeedbackMessage( VesselVectorFeedbackMsg, Mocks().SystemModel().PropulsionLines() );
    EXPECT_FALSE( success );
    EXPECT_EQ( VesselVectorFeedbackMsg.Surge, SignalBipolar::NotFitted );
    EXPECT_EQ( VesselVectorFeedbackMsg.Sway, SignalBipolar::NotFitted );
    EXPECT_EQ( VesselVectorFeedbackMsg.Yaw, SignalBipolar::NotFitted );
}

TEST_F( TestAdvancedControlProcessor, TestInvalidJetOffsetY )
{
    MockParameters::JetOffsetsParam[0].InY = Length::NotFitted;
    AdvancedControlProcessor::HandleNewParametersLoaded();

    bool success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                                   *Mocks().pAdvancedController,
                                                                                   Mocks().SystemModel().PropulsionLines() );
    EXPECT_FALSE( success );

    TestAdvancedControlProcessor::CheckInvalidPropulsionVectorDemandMsgs();

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, UnityScalar::NotFitted );

    success = AdvancedControlProcessor::UpdateVectorFeedbackMessage( VesselVectorFeedbackMsg, Mocks().SystemModel().PropulsionLines() );
    EXPECT_FALSE( success );
    EXPECT_EQ( VesselVectorFeedbackMsg.Surge, SignalBipolar::NotFitted );
    EXPECT_EQ( VesselVectorFeedbackMsg.Sway, SignalBipolar::NotFitted );
    EXPECT_EQ( VesselVectorFeedbackMsg.Yaw, SignalBipolar::NotFitted );
}

TEST_F( TestAdvancedControlProcessor, TestInvalidPortJetEnvelope )
{
    MockMeasurements::JetThrustEnvelopeMeasurement[0][0] = ThrustLong::NotFitted;
    AdvancedControlProcessor::HandleNewParametersLoaded();

    bool success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                                   *Mocks().pAdvancedController,
                                                                                   Mocks().SystemModel().PropulsionLines() );
    EXPECT_FALSE( success );

    TestAdvancedControlProcessor::CheckInvalidPropulsionVectorDemandMsgs();

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, UnityScalar::NotFitted );

    success = AdvancedControlProcessor::UpdateVectorFeedbackMessage( VesselVectorFeedbackMsg, Mocks().SystemModel().PropulsionLines() );
    EXPECT_FALSE( success );
    EXPECT_EQ( VesselVectorFeedbackMsg.Surge, SignalBipolar::NotFitted );
    EXPECT_EQ( VesselVectorFeedbackMsg.Sway, SignalBipolar::NotFitted );
    EXPECT_EQ( VesselVectorFeedbackMsg.Yaw, SignalBipolar::NotFitted );
}

TEST_F( TestAdvancedControlProcessor, TestInvalidStbdJetEnvelope )
{
    MockMeasurements::JetThrustEnvelopeMeasurement[1][1] = ThrustLong::NotFitted;
    AdvancedControlProcessor::HandleNewParametersLoaded();

    bool success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                                   *Mocks().pAdvancedController,
                                                                                   Mocks().SystemModel().PropulsionLines() );
    EXPECT_FALSE( success );

    TestAdvancedControlProcessor::CheckInvalidPropulsionVectorDemandMsgs();

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, UnityScalar::NotFitted );

    success = AdvancedControlProcessor::UpdateVectorFeedbackMessage( VesselVectorFeedbackMsg, Mocks().SystemModel().PropulsionLines() );
    EXPECT_FALSE( success );
    EXPECT_EQ( VesselVectorFeedbackMsg.Surge, SignalBipolar::NotFitted );
    EXPECT_EQ( VesselVectorFeedbackMsg.Sway, SignalBipolar::NotFitted );
    EXPECT_EQ( VesselVectorFeedbackMsg.Yaw, SignalBipolar::NotFitted );
}

TEST_F( TestAdvancedControlProcessor, TestExpiredControlInputs )
{
    // First give a valid value...
    UpdateSource( Mocks().pAdvancedController->SurgeInput(), PercentageBipolar::NominalMaximum, 0, Mocks().Flags );
    // Now make it expire...
    while ( Mocks().pAdvancedController->SurgeInput().Status() != SystemModels::AVX3::SourceStatus::LostFunctionality )
    {
        Mocks().pAdvancedController->Tick();
    }

    bool success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                                   *Mocks().pAdvancedController,
                                                                                   Mocks().SystemModel().PropulsionLines() );
    EXPECT_FALSE( success );

    TestAdvancedControlProcessor::CheckInvalidPropulsionVectorDemandMsgs();

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, UnityScalar::NotFitted );
}

TEST_F( TestAdvancedControlProcessor, TestInvalidControlInputs )
{
    UpdateSource( Mocks().pAdvancedController->SurgeInput(), PercentageBipolar::Error, 0, Mocks().Flags );

    bool success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                                   *Mocks().pAdvancedController,
                                                                                   Mocks().SystemModel().PropulsionLines() );
    EXPECT_FALSE( success );

    TestAdvancedControlProcessor::CheckInvalidPropulsionVectorDemandMsgs();

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, UnityScalar::NotFitted );
}

TEST_F( TestAdvancedControlProcessor, TestExpiredFeedback )
{
    // Enable and disable to simulate an expired (NonFunctional) Source.
    Mocks().SystemModel().PropulsionLines().Item( 0 ).ControlXFeedback().SetEnabled( false );
    Mocks().SystemModel().PropulsionLines().Item( 0 ).ControlXFeedback().SetEnabled( true );
    EXPECT_EQ( Mocks().SystemModel().PropulsionLines().Item( 0 ).ControlXFeedback().Status(), SystemModels::AVX3::SourceStatus::NeverFunctional);

    bool success = AdvancedControlProcessor::UpdateVectorFeedbackMessage( VesselVectorFeedbackMsg, Mocks().SystemModel().PropulsionLines() );
    EXPECT_FALSE( success );
    EXPECT_EQ( VesselVectorFeedbackMsg.Surge, SignalBipolar::NotFitted );
    EXPECT_EQ( VesselVectorFeedbackMsg.Sway, SignalBipolar::NotFitted );
    EXPECT_EQ( VesselVectorFeedbackMsg.Yaw, SignalBipolar::NotFitted );
}

TEST_F( TestAdvancedControlProcessor, TestInvalidFeedback )
{
    UpdateSource( Mocks().SystemModel().PropulsionLines().Item( 1 ).ControlYFeedback(), SignalBipolar::NotFitted, 0, Mocks().Flags );

    bool success = AdvancedControlProcessor::UpdateVectorFeedbackMessage( VesselVectorFeedbackMsg, Mocks().SystemModel().PropulsionLines() );
    EXPECT_FALSE( success );
    EXPECT_EQ( VesselVectorFeedbackMsg.Surge, SignalBipolar::NotFitted );
    EXPECT_EQ( VesselVectorFeedbackMsg.Sway, SignalBipolar::NotFitted );
    EXPECT_EQ( VesselVectorFeedbackMsg.Yaw, SignalBipolar::NotFitted );
}

TEST_F( TestAdvancedControlProcessor, TestAllocationZero )
{
    UpdateSource( Mocks().pAdvancedController->SurgeInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->ControlInputAllocationMethod(), ControlAllocationMethod::Both, 0, Mocks().Flags );

    bool success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                                   *Mocks().pAdvancedController,
                                                                                   Mocks().SystemModel().PropulsionLines() );
    EXPECT_TRUE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].X, Convert::FloatTo<PercentageBipolar>( 0.0f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Y, Convert::FloatTo<PercentageBipolar>( 0.0f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].X, Convert::FloatTo<PercentageBipolar>( 0.0f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Y, Convert::FloatTo<PercentageBipolar>( 0.0f ) );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, Convert::FloatTo<UnityScalar>( 1.0f ) );
}

TEST_F( TestAdvancedControlProcessor, TestAllocation )
{
    bool success = false;

    UpdateSource( Mocks().pAdvancedController->SurgeInput(), Convert::FloatTo<PercentageBipolar>( 10.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->ControlInputAllocationMethod(), ControlAllocationMethod::Both, 0, Mocks().Flags );

    success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                              *Mocks().pAdvancedController,
                                                                              Mocks().SystemModel().PropulsionLines() );
    EXPECT_TRUE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].X, Convert::FloatTo<PercentageBipolar>( 10.0f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Y, Convert::FloatTo<PercentageBipolar>( 0.0f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].X, Convert::FloatTo<PercentageBipolar>( 10.0f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Y, Convert::FloatTo<PercentageBipolar>( 0.0f ) );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, Convert::FloatTo<UnityScalar>( 1.0f) );

    UpdateSource( Mocks().pAdvancedController->SurgeInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( 10.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );

    success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                              *Mocks().pAdvancedController,
                                                                              Mocks().SystemModel().PropulsionLines() );
    EXPECT_TRUE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].X, Convert::FloatTo<PercentageBipolar>( 6.318059807730239f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Y, Convert::FloatTo<PercentageBipolar>( 1.563767577606792f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].X, Convert::FloatTo<PercentageBipolar>( -10.0f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Y, Convert::FloatTo<PercentageBipolar>( 1.563767577606792f ) );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, Convert::FloatTo<UnityScalar>( 1.0f) );

    UpdateSource( Mocks().pAdvancedController->SurgeInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( 10.0f ), 0, Mocks().Flags );

    success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                              *Mocks().pAdvancedController,
                                                                              Mocks().SystemModel().PropulsionLines() );
    EXPECT_TRUE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].X, Convert::FloatTo<PercentageBipolar>( 6.318059807730239f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Y, Convert::FloatTo<PercentageBipolar>( -8.86f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].X, Convert::FloatTo<PercentageBipolar>( -10.0f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Y, Convert::FloatTo<PercentageBipolar>( -8.86f ) );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, Convert::FloatTo<UnityScalar>( 1.0f) );

    UpdateSource( Mocks().pAdvancedController->SurgeInput(), Convert::FloatTo<PercentageBipolar>( 10.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( 10.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );

    success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                              *Mocks().pAdvancedController,
                                                                              Mocks().SystemModel().PropulsionLines() );
    EXPECT_TRUE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].X, Convert::FloatTo<PercentageBipolar>( 16.32f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Y, Convert::FloatTo<PercentageBipolar>( 1.563767577606792f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].X, Convert::FloatTo<PercentageBipolar>( 3.68f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Y, Convert::FloatTo<PercentageBipolar>( 1.563767577606792f ) );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, Convert::FloatTo<UnityScalar>( 1.0f) );

    UpdateSource( Mocks().pAdvancedController->SurgeInput(), Convert::FloatTo<PercentageBipolar>( 10.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( 10.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( 10.0f ), 0, Mocks().Flags );

    success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                              *Mocks().pAdvancedController,
                                                                              Mocks().SystemModel().PropulsionLines() );
    EXPECT_TRUE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].X, Convert::FloatTo<PercentageBipolar>( 22.635f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Y, Convert::FloatTo<PercentageBipolar>( -7.30f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].X, Convert::FloatTo<PercentageBipolar>( -4.17f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Y, Convert::FloatTo<PercentageBipolar>( -7.30f ) );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, Convert::FloatTo<UnityScalar>( 1.0f ) );

    UpdateSource( Mocks().pAdvancedController->SurgeInput(), Convert::FloatTo<PercentageBipolar>( -10.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( -10.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( -10.0f ), 0, Mocks().Flags );

    success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                              *Mocks().pAdvancedController,
                                                                              Mocks().SystemModel().PropulsionLines() );
    EXPECT_TRUE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].X, Convert::FloatTo<PercentageBipolar>( -30.0f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Y, Convert::FloatTo<PercentageBipolar>( 7.30f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].X, Convert::FloatTo<PercentageBipolar>( 6.318059807730238f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Y, Convert::FloatTo<PercentageBipolar>( 7.30f ) );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, Convert::FloatTo<UnityScalar>( 1.0f) );
}

TEST_F( TestAdvancedControlProcessor, TestAllocationOutsideEnvelope )
{
    bool success = false;

    UpdateSource( Mocks().pAdvancedController->SurgeInput(), PercentageBipolar::Maximum + 1, 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->ControlInputAllocationMethod(), ControlAllocationMethod::Both, 0, Mocks().Flags );

    success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                              *Mocks().pAdvancedController,
                                                                              Mocks().SystemModel().PropulsionLines() );
    EXPECT_FALSE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].X, PercentageBipolar::Unknown );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Y, PercentageBipolar::Unknown );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].X, PercentageBipolar::Unknown );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Y, PercentageBipolar::Unknown );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, UnityScalar::NotFitted );

    UpdateSource( Mocks().pAdvancedController->SurgeInput(), Convert::FloatTo<PercentageBipolar>( 100.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( 100.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( 100.0f ), 0, Mocks().Flags );

    success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                              *Mocks().pAdvancedController,
                                                                              Mocks().SystemModel().PropulsionLines() );
    EXPECT_TRUE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[0].X, Convert::FloatTo<PercentageBipolar>( 100.0f ), _DemandTolerance );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[0].Y, Convert::FloatTo<PercentageBipolar>( -32.24f ), _DemandTolerance );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[1].X, Convert::FloatTo<PercentageBipolar>( -18.43f ), _DemandTolerance );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[1].Y, Convert::FloatTo<PercentageBipolar>( -32.24f ), _DemandTolerance );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_NEAR( VesselVectorControlCapabilityMsg.ThrustScalingFactor, Convert::FloatTo<UnityScalar>( 0.44178f ), _DemandTolerance );

    UpdateSource( Mocks().pAdvancedController->SurgeInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( 100.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );

    success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                              *Mocks().pAdvancedController,
                                                                              Mocks().SystemModel().PropulsionLines() );
    EXPECT_TRUE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[0].X, Convert::FloatTo<PercentageBipolar>( 63.180598077302385f ), _DemandTolerance );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[0].Y, Convert::FloatTo<PercentageBipolar>( 15.637675776067923f ), _DemandTolerance );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[1].X, Convert::FloatTo<PercentageBipolar>( -100.0f ), _DemandTolerance );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[1].Y, Convert::FloatTo<PercentageBipolar>( 15.637675776067923f ), _DemandTolerance );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_NEAR( VesselVectorControlCapabilityMsg.ThrustScalingFactor, Convert::FloatTo<UnityScalar>( 1.0f ), _DemandTolerance );

    UpdateSource( Mocks().pAdvancedController->SurgeInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( 100.0f ), 0, Mocks().Flags );

    success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                              *Mocks().pAdvancedController,
                                                                              Mocks().SystemModel().PropulsionLines() );
    EXPECT_TRUE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[0].X, Convert::FloatTo<PercentageBipolar>( 63.180598077302385f ), _DemandTolerance );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[0].Y, Convert::FloatTo<PercentageBipolar>( -88.615f ), _DemandTolerance );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[1].X, Convert::FloatTo<PercentageBipolar>( -100.0f ), _DemandTolerance );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[1].Y, Convert::FloatTo<PercentageBipolar>( -88.615f ), _DemandTolerance );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_NEAR( VesselVectorControlCapabilityMsg.ThrustScalingFactor, Convert::FloatTo<UnityScalar>( 1.0f), _DemandTolerance );

    UpdateSource( Mocks().pAdvancedController->SurgeInput(), Convert::FloatTo<PercentageBipolar>( 100.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( 100.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );

    success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                              *Mocks().pAdvancedController,
                                                                              Mocks().SystemModel().PropulsionLines() );
    EXPECT_TRUE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[0].X, Convert::FloatTo<PercentageBipolar>( 100.0f ), _DemandTolerance );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[0].Y, Convert::FloatTo<PercentageBipolar>( 9.585f ), _DemandTolerance );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[1].X, Convert::FloatTo<PercentageBipolar>( 22.565f ), _DemandTolerance );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[1].Y, Convert::FloatTo<PercentageBipolar>( 9.585f ), _DemandTolerance );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_NEAR( VesselVectorControlCapabilityMsg.ThrustScalingFactor, Convert::FloatTo<UnityScalar>( 0.61282f ), _DemandTolerance );

    UpdateSource( Mocks().pAdvancedController->SurgeInput(), Convert::FloatTo<PercentageBipolar>( -100.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( -100.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( -100.0f ), 0, Mocks().Flags );

    success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands, 2,
                                                                              *Mocks().pAdvancedController,
                                                                              Mocks().SystemModel().PropulsionLines() );
    EXPECT_TRUE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[0].X, Convert::FloatTo<PercentageBipolar>( -100.0f ), _DemandTolerance );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[0].Y, Convert::FloatTo<PercentageBipolar>( 24.3285f ), _DemandTolerance );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[1].X, Convert::FloatTo<PercentageBipolar>( 21.060199359100796f ), _DemandTolerance );
    EXPECT_NEAR( PropulsionVectorDemandMsgs[1].Y, Convert::FloatTo<PercentageBipolar>( 24.3285f ), _DemandTolerance );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_NEAR( VesselVectorControlCapabilityMsg.ThrustScalingFactor, Convert::FloatTo<UnityScalar>( 0.3333333333333333f ), _DemandTolerance );
}

TEST_F( TestAdvancedControlProcessorTripleJet, TestUninitialised )
{
    // Reset the VesselModel to an uninitialised state
    VesselModel::Reset();

    bool success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands,
                                                                                   TestAdvancedControlProcessorTripleJet::JetCount,
                                                                                   *Mocks().pAdvancedController,
                                                                                   Mocks().SystemModel().PropulsionLines() );
    EXPECT_FALSE( success );

    TestAdvancedControlProcessorTripleJet::CheckInvalidPropulsionVectorDemandMsgs();

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, UnityScalar::NotFitted );

    success = AdvancedControlProcessor::UpdateVectorFeedbackMessage( VesselVectorFeedbackMsg, Mocks().SystemModel().PropulsionLines() );
    EXPECT_FALSE( success );
    EXPECT_EQ( VesselVectorFeedbackMsg.Surge, SignalBipolar::NotFitted );
    EXPECT_EQ( VesselVectorFeedbackMsg.Sway, SignalBipolar::NotFitted );
    EXPECT_EQ( VesselVectorFeedbackMsg.Yaw, SignalBipolar::NotFitted );
}

TEST_F( TestAdvancedControlProcessorTripleJet, TestInvalidCentreJetEnvelope )
{
    MockMeasurements::JetThrustEnvelopeMeasurement[2][0] = ThrustLong::NotFitted;
    AdvancedControlProcessor::HandleNewParametersLoaded();

    bool success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands,
                                                                                   TestAdvancedControlProcessorTripleJet::JetCount,
                                                                                   *Mocks().pAdvancedController,
                                                                                   Mocks().SystemModel().PropulsionLines() );
    EXPECT_FALSE( success );

    TestAdvancedControlProcessorTripleJet::CheckInvalidPropulsionVectorDemandMsgs();

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, UnityScalar::NotFitted );

    success = AdvancedControlProcessor::UpdateVectorFeedbackMessage( VesselVectorFeedbackMsg, Mocks().SystemModel().PropulsionLines() );
    EXPECT_FALSE( success );
    EXPECT_EQ( VesselVectorFeedbackMsg.Surge, SignalBipolar::NotFitted );
    EXPECT_EQ( VesselVectorFeedbackMsg.Sway, SignalBipolar::NotFitted );
    EXPECT_EQ( VesselVectorFeedbackMsg.Yaw, SignalBipolar::NotFitted );
}

TEST_F( TestAdvancedControlProcessorTripleJet, TestAllocationZero )
{
    UpdateSource( Mocks().pAdvancedController->SurgeInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->ControlInputAllocationMethod(), ControlAllocationMethod::Both, 0, Mocks().Flags );

    bool success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands,
                                                                                   TestAdvancedControlProcessorTripleJet::JetCount,
                                                                                   *Mocks().pAdvancedController,
                                                                                   Mocks().SystemModel().PropulsionLines() );
    EXPECT_TRUE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].X, Convert::FloatTo<PercentageBipolar>( 0.0f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Y, Convert::FloatTo<PercentageBipolar>( 0.0f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::Centre );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].X, Convert::FloatTo<PercentageBipolar>( 0.0f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Y, Convert::FloatTo<PercentageBipolar>( 0.0f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[2].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[2].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[2].X, Convert::FloatTo<PercentageBipolar>( 0.0f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[2].Y, Convert::FloatTo<PercentageBipolar>( 0.0f ) );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, Convert::FloatTo<UnityScalar>( 1.0f ) );
}

TEST_F( TestAdvancedControlProcessorTripleJet, TestAllocation )
{
    bool success = false;

    UpdateSource( Mocks().pAdvancedController->SurgeInput(), Convert::FloatTo<PercentageBipolar>( 10.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->ControlInputAllocationMethod(), ControlAllocationMethod::Both, 0, Mocks().Flags );

    success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands,
                                                                              TestAdvancedControlProcessorTripleJet::JetCount,
                                                                              *Mocks().pAdvancedController,
                                                                              Mocks().SystemModel().PropulsionLines() );
    EXPECT_TRUE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].X, Convert::FloatTo<PercentageBipolar>( 10.0f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Y, Convert::FloatTo<PercentageBipolar>( 0.0f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::Centre );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].X, Convert::FloatTo<PercentageBipolar>( 0.0 ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Y, Convert::FloatTo<PercentageBipolar>( 0.0f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[2].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[2].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[2].X, Convert::FloatTo<PercentageBipolar>( 10.0f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[2].Y, Convert::FloatTo<PercentageBipolar>( 0.0f ) );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, Convert::FloatTo<UnityScalar>( 1.0f ) );

    UpdateSource( Mocks().pAdvancedController->SurgeInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( 10.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );

    success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands,
                                                                              TestAdvancedControlProcessorTripleJet::JetCount,
                                                                              *Mocks().pAdvancedController,
                                                                              Mocks().SystemModel().PropulsionLines() );
    EXPECT_TRUE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].X, Convert::FloatTo<PercentageBipolar>( 6.318059807730239f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Y, Convert::FloatTo<PercentageBipolar>( 1.563767577606792f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::Centre );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].X, Convert::FloatTo<PercentageBipolar>( 0.0 ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Y, Convert::FloatTo<PercentageBipolar>( 0.0f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[2].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[2].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[2].X, Convert::FloatTo<PercentageBipolar>( -10.0f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[2].Y, Convert::FloatTo<PercentageBipolar>( 1.563767577606792f ) );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, Convert::FloatTo<UnityScalar>( 1.0f ) );

    UpdateSource( Mocks().pAdvancedController->SurgeInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( 10.0f ), 0, Mocks().Flags );

    success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands,
                                                                              TestAdvancedControlProcessorTripleJet::JetCount,
                                                                              *Mocks().pAdvancedController,
                                                                              Mocks().SystemModel().PropulsionLines() );
    EXPECT_TRUE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].X, Convert::FloatTo<PercentageBipolar>( 6.318059807730239f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Y, Convert::FloatTo<PercentageBipolar>( -8.86f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::Centre );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].X, Convert::FloatTo<PercentageBipolar>( 0.0 ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Y, Convert::FloatTo<PercentageBipolar>( 0.0f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[2].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[2].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[2].X, Convert::FloatTo<PercentageBipolar>( -10.0f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[2].Y, Convert::FloatTo<PercentageBipolar>( -8.86f ) );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, Convert::FloatTo<UnityScalar>( 1.0f ) );

    UpdateSource( Mocks().pAdvancedController->SurgeInput(), Convert::FloatTo<PercentageBipolar>( 10.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( 10.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( 0.0f ), 0, Mocks().Flags );

    success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands,
                                                                              TestAdvancedControlProcessorTripleJet::JetCount,
                                                                              *Mocks().pAdvancedController,
                                                                              Mocks().SystemModel().PropulsionLines() );
    EXPECT_TRUE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].X, Convert::FloatTo<PercentageBipolar>( 16.32f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Y, Convert::FloatTo<PercentageBipolar>( 1.563767577606792f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::Centre );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].X, Convert::FloatTo<PercentageBipolar>( 0.0 ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Y, Convert::FloatTo<PercentageBipolar>( 0.0f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[2].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[2].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[2].X, Convert::FloatTo<PercentageBipolar>( 3.68f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[2].Y, Convert::FloatTo<PercentageBipolar>( 1.563767577606792f ) );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, Convert::FloatTo<UnityScalar>( 1.0f ) );

    UpdateSource( Mocks().pAdvancedController->SurgeInput(), Convert::FloatTo<PercentageBipolar>( 10.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( 10.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( 10.0f ), 0, Mocks().Flags );

    success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands,
                                                                              TestAdvancedControlProcessorTripleJet::JetCount,
                                                                              *Mocks().pAdvancedController,
                                                                              Mocks().SystemModel().PropulsionLines() );
    EXPECT_TRUE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].X, Convert::FloatTo<PercentageBipolar>( 22.635f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Y, Convert::FloatTo<PercentageBipolar>( -7.3f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::Centre );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].X, Convert::FloatTo<PercentageBipolar>( 0.0 ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Y, Convert::FloatTo<PercentageBipolar>( 0.0f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[2].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[2].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[2].X, Convert::FloatTo<PercentageBipolar>( -4.17f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[2].Y, Convert::FloatTo<PercentageBipolar>( -7.3f ) );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, Convert::FloatTo<UnityScalar>( 1.0f ) );

    UpdateSource( Mocks().pAdvancedController->SurgeInput(), Convert::FloatTo<PercentageBipolar>( -10.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->SwayInput(), Convert::FloatTo<PercentageBipolar>( -10.0f ), 0, Mocks().Flags );
    UpdateSource( Mocks().pAdvancedController->YawInput(), Convert::FloatTo<PercentageBipolar>( -10.0f ), 0, Mocks().Flags );

    success = AdvancedControlProcessor::UpdatePropulsionVectorDemandMessages( PropulsionVectorDemandMsgs, gearboxDemands,
                                                                              TestAdvancedControlProcessorTripleJet::JetCount,
                                                                              *Mocks().pAdvancedController,
                                                                              Mocks().SystemModel().PropulsionLines() );
    EXPECT_TRUE( success );

    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Location, PropulsionLineLocation::PortOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[0].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].X, Convert::FloatTo<PercentageBipolar>( -30.0f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[0].Y, Convert::FloatTo<PercentageBipolar>( 7.3f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Location, PropulsionLineLocation::Centre );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[1].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].X, Convert::FloatTo<PercentageBipolar>( 0.0 ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[1].Y, Convert::FloatTo<PercentageBipolar>( 0.0f ) );

    EXPECT_EQ( PropulsionVectorDemandMsgs[2].Location, PropulsionLineLocation::StarboardOuter );
    EXPECT_FALSE( PropulsionVectorDemandMsgs[2].RemoteBackupControllerIsActive );
    EXPECT_EQ( PropulsionVectorDemandMsgs[2].X, Convert::FloatTo<PercentageBipolar>( 6.318059807730238f ) );
    EXPECT_EQ( PropulsionVectorDemandMsgs[2].Y, Convert::FloatTo<PercentageBipolar>( 7.3f ) );

    AdvancedControlProcessor::UpdateVesselVectorCapabilityMessage( VesselVectorControlCapabilityMsg );
    EXPECT_EQ( VesselVectorControlCapabilityMsg.ThrustScalingFactor, Convert::FloatTo<UnityScalar>( 1.0f ) );
}
