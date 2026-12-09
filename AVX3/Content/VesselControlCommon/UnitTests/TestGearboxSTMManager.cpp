/// Test the GearboxSTMManager
///

// Includes
#include "gtest/gtest.h"

#include "GearboxSTMManager.h"
#include "HJTypes/Types.h"
#include "VesselControlParameters.h"
#include "HamRTime/Dummies/Timing/MockSystemTick.h"
#include "AVX3Protocol/Protocol.h"
#include "Dummies/SystemModelMocks.h"
#include "Transfer.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::NMEA2000Types;
using namespace HamJet::Protocols;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Timing;

using ManualSTMState = BaseGearboxDemandSTM::State;
using AutoSTMState = BaseAutomaticGearboxDemandSTM::State;
using JetConfig = SystemModelMocks::JetConfiguration;

namespace GearboxSTMManagerMocks
{
    const int AutoDriveReverseDuctThreshold = 50;
    const int AutoDriveThrottleThreshold = 15;
    bool autoDriveThrottleThresholdDisabled = false;
    const int AutomaticShaftEngagementTimeout = 2;
    const int GearChangeWaitTime = 6;
    const int AutomaticShaftDisengagementDelay = 5;
}

// Mock the Parameters for this test
PercentageBipolarShortish DEPRECATEDVesselControlParameters::AutoDriveReverseDuctThreshold()
{ return PercentageBipolarShortish::FromConstant( GearboxSTMManagerMocks::AutoDriveReverseDuctThreshold ); }

PercentageShortFine DEPRECATEDVesselControlParameters::AutoDriveThrottleThreshold()
{
    if ( !GearboxSTMManagerMocks::autoDriveThrottleThresholdDisabled )
    {
        return PercentageShortFine::FromConstant( GearboxSTMManagerMocks::AutoDriveThrottleThreshold );
    }
    return PercentageShortFine::NotFitted;
}


TimeInterval DEPRECATEDVesselControlParameters::AutomaticShaftEngagementTimeout()
{ return TimeInterval::FromConstant( GearboxSTMManagerMocks::AutomaticShaftEngagementTimeout ); }

TimeInterval DEPRECATEDVesselControlParameters::GearChangeWaitTime()
{ return TimeInterval::FromConstant( GearboxSTMManagerMocks::GearChangeWaitTime ); }

TimeInterval DEPRECATEDVesselControlParameters::AutomaticShaftDisengagementDelay()
{ return TimeInterval::FromConstant( GearboxSTMManagerMocks::AutomaticShaftDisengagementDelay ); }

class TestGearboxSTMManager : public testing::Test
{
protected:

    void SetUp() override
    {
        SetControlSetInControl( nullptr );
        GearboxSTMManagerMocks::autoDriveThrottleThresholdDisabled = false;
    }

    void TearDown() override
    {
        Mocks().TearDownAll();
        SetControlSetInControl( nullptr );
    }

    void SetControlSetInControl( RemoteControlSet* pcontrolSet ) { Transfer::_pcontrolSetInControl = pcontrolSet; }

    void TestCommandSTM( GenericGearboxDemandSTM& stm, NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    void TestUpdateSTMDemand( GenericGearboxDemandSTM& stm, PropulsionLineLocation location, bool isAutomatic );

    void TestUpdateAutoSTMFeedback( PropulsionLineLocation location,
                                    AutomaticGearboxDemandSTM& stm,
                                    GearboxState stateToDemand,
                                    AutoSTMState expectedPostDemandState,
                                    GearboxState feedbackToUpdate,
                                    AutoSTMState expectedPostFeedbackState );

    void TestUpdateManualSTMFeedback( PropulsionLineLocation location,
                                      GearboxDemandSTM& stm,
                                      GearboxState stateToDemand,
                                      ManualSTMState expectedPostDemandState,
                                      GearboxState feedbackToUpdate,
                                      ManualSTMState expectedPostFeedbackState );

    void SetControlShaftEngagementFeedbackSource( JetConfig configuration, GearboxState state, PropulsionLineLocation location );
    void SetShaftEngagementOutputSource( JetConfig configuration, GearboxState state, PropulsionLineLocation location );
    void SetPropulsionLineModeSource( JetConfig configuration, AVX3Types::PropulsionLineMode mode, PropulsionLineLocation location );
    void SetControlResponseLinearThrottleOutputSource( JetConfig configuration, PercentageShortFine throttle, PropulsionLineLocation location );
    void SetControlResponseReverseOutputSource( JetConfig configuration, PercentageBipolarShortish reverse, PropulsionLineLocation location );
    void SetHydraulicPowerIsPresentSource( JetConfig configuration, bool hydraulicPowerIsPresent, PropulsionLineLocation location );
    void SetEngineInLocalSource( JetConfig configuration, bool engineInLocal, PropulsionLineLocation location );
    void SetJETfighterStateSource( JetConfig configuration, JETfighterState state, PropulsionLineLocation location );

    // Setup a triple jet system with auto engage centre.
    // Configure the propulsions to a state that the outer jets are in Drive and centre jet is in Neutral Auto.
    void SetupTripleJetCentreAutoEngage( GearboxDemandSTM* pPO,
                                         AutomaticGearboxDemandSTM* pC,
                                         GearboxDemandSTM* pSO );

private:
};

void TestGearboxSTMManager::SetControlShaftEngagementFeedbackSource( JetConfig configuration,
                                                                     GearboxState state,
                                                                     PropulsionLineLocation location )
{
    const auto index = Mocks().GetPropulsionLineIndex( configuration, location );

    Mocks().UpdateSource<GearboxState>( Mocks().pPropulsionLines[index]->ControlShaftEngagementFeedback(), state );
}

void TestGearboxSTMManager::SetShaftEngagementOutputSource( JetConfig configuration,
                                                            GearboxState state,
                                                            PropulsionLineLocation location )
{
    const auto index = Mocks().GetPropulsionLineIndex( configuration, location );

    Mocks().UpdateSource<GearboxState>( Mocks().pPropulsionOutputControllers[index]->ShaftEngagementOutput(), state );
}

void TestGearboxSTMManager::SetPropulsionLineModeSource( JetConfig configuration,
                                                         AVX3Types::PropulsionLineMode mode,
                                                         PropulsionLineLocation location )
{
    const auto index = Mocks().GetPropulsionLineIndex( configuration, location );
    // Need to cast away the const-ness of the Propulsion-Line Mode source before we can modify it...
    // this is OK; unit tests are allowed to cheat
    auto& modeSource = const_cast<HamJet::Models::SystemModels::AVX3::Source<HamJet::Types::AVX3Types::PropulsionLineMode>&>
        ( Mocks().pPropulsionLines[index]->Mode() );

    Mocks().UpdateSource<AVX3Types::PropulsionLineMode>( modeSource, mode );
}

void TestGearboxSTMManager::SetControlResponseLinearThrottleOutputSource( JetConfig configuration,
                                                                          PercentageShortFine throttle,
                                                                          PropulsionLineLocation location )
{
    const auto index = Mocks().GetPropulsionLineIndex( configuration, location );

    Mocks().UpdateSource<PercentageShortFine>( Mocks().pPropulsionOutputControllers[index]->ControlResponseLinearThrottleOutput(), throttle );
}

void TestGearboxSTMManager::SetControlResponseReverseOutputSource( JetConfig configuration,
                                                                   PercentageBipolarShortish reverse,
                                                                   PropulsionLineLocation location )
{
    const auto index = Mocks().GetPropulsionLineIndex( configuration, location );

    Mocks().UpdateSource<PercentageBipolarShortish>( Mocks().pPropulsionOutputControllers[index]->ControlResponseReverseOutput(), reverse );
}

void TestGearboxSTMManager::SetHydraulicPowerIsPresentSource( JetConfig configuration,
                                                              bool hydraulicPowerIsPresent,
                                                              PropulsionLineLocation location )
{
    const auto index = Mocks().GetPropulsionLineIndex( configuration, location );

    Mocks().UpdateSource<bool>( Mocks().pPropulsionOutputControllers[index]->HydraulicPowerIsPresent(), hydraulicPowerIsPresent );
}

void TestGearboxSTMManager::SetEngineInLocalSource( JetConfig configuration,
                                                    bool engineInLocal,
                                                    PropulsionLineLocation location )
{
    const auto index = Mocks().GetPropulsionLineIndex( configuration, location );

    Mocks().UpdateSource<bool>( Mocks().pEngines[index]->InLocal(), engineInLocal );
}

void TestGearboxSTMManager::SetJETfighterStateSource( JetConfig configuration,
                                                      JETfighterState state,
                                                      PropulsionLineLocation location )
{
    const auto index = Mocks().GetPropulsionLineIndex( configuration, location );

    Mocks().UpdateSource<JETfighterState>( Mocks().pffsControllers[index]->State(), state );
}


TEST_F( TestGearboxSTMManager, TestClearSTMs )
{
    // wipe any existing STMs
    GearboxSTMManager::ClearSTMs();

    // Create some STMs
    auto* ptestPO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortOuter, false );
    auto* ptestPI = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortInner, true );
    auto* ptestCP = GearboxSTMManager::CreateSTM( PropulsionLineLocation::CentrePort, true );
    auto* ptestCS = GearboxSTMManager::CreateSTM( PropulsionLineLocation::CentreStarboard, true );
    auto* ptestSI = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardInner, true );
    auto* ptestSO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardOuter, false );

    ASSERT_TRUE( ptestPO != nullptr );
    ASSERT_TRUE( ptestPI != nullptr );
    ASSERT_TRUE( ptestCP != nullptr );
    ASSERT_TRUE( ptestCS != nullptr );
    ASSERT_TRUE( ptestSI != nullptr );
    ASSERT_TRUE( ptestSO != nullptr );

    // Clear the STMs
    GearboxSTMManager::ClearSTMs();

    // No STMs should exist, therefore the GearboxSTMManager should be returning nullptr
    // for all locations
    ASSERT_TRUE( GearboxSTMManager::STMAt( PropulsionLineLocation::PortOuter ) == nullptr );
    ASSERT_TRUE( GearboxSTMManager::STMAt( PropulsionLineLocation::PortInner ) == nullptr );
    // Note Centre and CentrePort will return the same STM as per PropulsionLineMap::Index
    ASSERT_TRUE( GearboxSTMManager::STMAt( PropulsionLineLocation::Centre ) == nullptr );
    ASSERT_TRUE( GearboxSTMManager::STMAt( PropulsionLineLocation::CentrePort ) == nullptr );
    ASSERT_TRUE( GearboxSTMManager::STMAt( PropulsionLineLocation::CentreStarboard ) == nullptr );
    ASSERT_TRUE( GearboxSTMManager::STMAt( PropulsionLineLocation::StarboardInner ) == nullptr );
    ASSERT_TRUE( GearboxSTMManager::STMAt( PropulsionLineLocation::StarboardInner ) == nullptr );
}

TEST_F( TestGearboxSTMManager, TestSTMRetrieval )
{
    // wipe any existing STMs
    GearboxSTMManager::ClearSTMs();

    // Create some STMs
    (void)GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortOuter, false );
    (void)GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortInner, true );
    (void)GearboxSTMManager::CreateSTM( PropulsionLineLocation::CentrePort, true );
    (void)GearboxSTMManager::CreateSTM( PropulsionLineLocation::CentreStarboard, true );
    (void)GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardInner, true );
    (void)GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardOuter, false );

    // The GearboxSTMManager should be returning an STM for all locations
    ASSERT_TRUE( GearboxSTMManager::STMAt( PropulsionLineLocation::PortOuter ) != nullptr );
    ASSERT_TRUE( GearboxSTMManager::STMAt( PropulsionLineLocation::PortInner ) != nullptr );
    // Note Centre and CentrePort will return the same STM as per PropulsionLineMap::Index
    ASSERT_TRUE( GearboxSTMManager::STMAt( PropulsionLineLocation::Centre ) != nullptr );
    ASSERT_TRUE( GearboxSTMManager::STMAt( PropulsionLineLocation::CentrePort ) != nullptr );
    ASSERT_TRUE( GearboxSTMManager::STMAt( PropulsionLineLocation::CentreStarboard ) != nullptr );
    ASSERT_TRUE( GearboxSTMManager::STMAt( PropulsionLineLocation::StarboardInner ) != nullptr );
    ASSERT_TRUE( GearboxSTMManager::STMAt( PropulsionLineLocation::StarboardInner ) != nullptr );
}

// Ensures GearboxDemandSTMs are created with usable Locations
TEST_F( TestGearboxSTMManager, TestSTMLocation )
{
    // Wipe any existing STMs
    GearboxSTMManager::ClearSTMs();

    // Create all GearboxSTMs
    auto* ptestPO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortOuter, false );
    auto* ptestPI = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortInner, false );
    auto* ptestC = GearboxSTMManager::CreateSTM( PropulsionLineLocation::Centre, false );
    auto* ptestSI = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardInner, false );
    auto* ptestSO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardOuter, false );

    // Confirm locations
    EXPECT_EQ( ptestPO->Location(), PropulsionLineLocation::PortOuter );
    EXPECT_EQ( ptestPI->Location(), PropulsionLineLocation::PortInner );
    EXPECT_EQ( ptestC->Location(), PropulsionLineLocation::Centre );
    EXPECT_EQ( ptestSI->Location(), PropulsionLineLocation::StarboardInner );
    EXPECT_EQ( ptestSO->Location(), PropulsionLineLocation::StarboardOuter );

    // Create all AutomaticGearboxSTMs
    GearboxSTMManager::ClearSTMs();
    auto* ptestPOAuto = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortOuter, true );
    auto* ptestPIAuto = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortInner, true );
    auto* ptestCAuto = GearboxSTMManager::CreateSTM( PropulsionLineLocation::Centre, true );
    auto* ptestSIAuto = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardInner, true );
    auto* ptestSOAuto = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardOuter, true );

    // Confirm locations
    EXPECT_EQ( ptestPOAuto->Location(), PropulsionLineLocation::PortOuter );
    EXPECT_EQ( ptestPIAuto->Location(), PropulsionLineLocation::PortInner );
    EXPECT_EQ( ptestCAuto->Location(), PropulsionLineLocation::Centre );
    EXPECT_EQ( ptestSIAuto->Location(), PropulsionLineLocation::StarboardInner );
    EXPECT_EQ( ptestSOAuto->Location(), PropulsionLineLocation::StarboardOuter );
}

// Test that the GearboxSTMManager can create the correct state machines for all
// supported BoostJet configurations
TEST_F( TestGearboxSTMManager, TestTripleBoostConfiguration )
{
    using namespace GearboxSTMManagerMocks;

    // Triple jet : PO | C/B | SO

    // wipe any existing STMs
    GearboxSTMManager::ClearSTMs();

    // Create all expected STMs
    auto* ptestPO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortOuter, false );
    auto* ptestC = GearboxSTMManager::CreateSTM( PropulsionLineLocation::Centre, true );
    auto* ptestSO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardOuter, false );

    ASSERT_TRUE( ptestPO != nullptr );
    ASSERT_TRUE( ptestC != nullptr );
    ASSERT_TRUE( ptestSO != nullptr );

    // Check the correct gearbox state machine has been instantiated
    GearboxDemandSTM* pPO = dynamic_cast<GearboxDemandSTM*> ( ptestPO );
    AutomaticGearboxDemandSTM* pC = dynamic_cast<AutomaticGearboxDemandSTM*> ( ptestC );
    GearboxDemandSTM* pSO = dynamic_cast<GearboxDemandSTM*> ( ptestSO );

    ASSERT_TRUE( pPO != nullptr );
    ASSERT_TRUE( pC != nullptr );
    ASSERT_TRUE( pSO != nullptr );

    // Check the other p-line STMs do not exists
    auto* pnonSTM = GearboxSTMManager::STMAt( PropulsionLineLocation::PortInner );
    ASSERT_TRUE( pnonSTM == nullptr );
    // Note checking for CentrePort returns the Centre jet as per PropulsionLineMap::Index
    pnonSTM = GearboxSTMManager::STMAt( PropulsionLineLocation::CentreStarboard );
    ASSERT_TRUE( pnonSTM == nullptr );
    pnonSTM = GearboxSTMManager::STMAt( PropulsionLineLocation::StarboardInner );
    ASSERT_TRUE( pnonSTM == nullptr );
}

TEST_F( TestGearboxSTMManager, TestQuadBoostConfiguration )
{
    // Quad jet : PO | PI/B | SI/B | SO

    // wipe any existing STMs
    GearboxSTMManager::ClearSTMs();

    // Create all expected STMs
    auto* ptestPO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortOuter, false );
    auto* ptestPI = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortInner, true );
    auto* ptestSI = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardInner, true );
    auto* ptestSO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardOuter, false );

    ASSERT_TRUE( ptestPO != nullptr );
    ASSERT_TRUE( ptestPI != nullptr );
    ASSERT_TRUE( ptestSI != nullptr );
    ASSERT_TRUE( ptestSO != nullptr );

    // Check the correct gearbox state machine has been instantiated
    GearboxDemandSTM* pPO = dynamic_cast<GearboxDemandSTM*> ( ptestPO );
    AutomaticGearboxDemandSTM* pPI = dynamic_cast<AutomaticGearboxDemandSTM*> ( ptestPI );
    AutomaticGearboxDemandSTM* pSI = dynamic_cast<AutomaticGearboxDemandSTM*> ( ptestSI );
    GearboxDemandSTM* pSO = dynamic_cast<GearboxDemandSTM*> ( ptestSO );

    ASSERT_TRUE( pPO != nullptr );
    ASSERT_TRUE( pPI != nullptr );
    ASSERT_TRUE( pSI != nullptr );
    ASSERT_TRUE( pSO != nullptr );

    // Check the other p-line STMs do not exists
    auto* pnonSTM = GearboxSTMManager::STMAt( PropulsionLineLocation::Centre );
    ASSERT_TRUE( pnonSTM == nullptr );
    pnonSTM = GearboxSTMManager::STMAt( PropulsionLineLocation::CentrePort );
    ASSERT_TRUE( pnonSTM == nullptr );
    pnonSTM = GearboxSTMManager::STMAt( PropulsionLineLocation::CentreStarboard );
    ASSERT_TRUE( pnonSTM == nullptr );
}

TEST_F( TestGearboxSTMManager, TestQuinJet1Configuration )
{
    // Quin jet 1: PO | PI | C/B | SI | SO

    // wipe any existing STMs
    GearboxSTMManager::ClearSTMs();

    // Create all expected STMs
    auto* ptestPO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortOuter, false );
    auto* ptestPI = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortInner, false );
    auto* ptestC = GearboxSTMManager::CreateSTM( PropulsionLineLocation::Centre, true );
    auto* ptestSI = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardInner, false );
    auto* ptestSO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardOuter, false );

    ASSERT_TRUE( ptestPO != nullptr );
    ASSERT_TRUE( ptestPI != nullptr );
    ASSERT_TRUE( ptestC != nullptr );
    ASSERT_TRUE( ptestSI != nullptr );
    ASSERT_TRUE( ptestSO != nullptr );

    // Check the correct gearbox state machine has been instantiated
    GearboxDemandSTM* pPO = dynamic_cast<GearboxDemandSTM*> ( ptestPO );
    GearboxDemandSTM* pPI = dynamic_cast<GearboxDemandSTM*> ( ptestPI );
    AutomaticGearboxDemandSTM* pC = dynamic_cast<AutomaticGearboxDemandSTM*> ( ptestC );
    GearboxDemandSTM* pSI = dynamic_cast<GearboxDemandSTM*> ( ptestSI );
    GearboxDemandSTM* pSO = dynamic_cast<GearboxDemandSTM*> ( ptestSO );

    ASSERT_TRUE( pPO != nullptr );
    ASSERT_TRUE( pPI != nullptr );
    ASSERT_TRUE( pC != nullptr );
    ASSERT_TRUE( pSI != nullptr );
    ASSERT_TRUE( pSO != nullptr );

    // Check the other p-line STMs do not exists
    // Note checking for CentrePort returns the Centre jet as per PropulsionLineMap::Index
    auto* pnonSTM = GearboxSTMManager::STMAt( PropulsionLineLocation::CentreStarboard );
    ASSERT_TRUE( pnonSTM == nullptr );
}

TEST_F( TestGearboxSTMManager, TestQuinJet2Configuration )
{
    // Quin jet 2: PO | PI/B | C | SI/B | SO
    //
    // wipe any existing STMs
    GearboxSTMManager::ClearSTMs();

    // Create all expected STMs
    auto* ptestPO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortOuter, false );
    auto* ptestPI = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortInner, true );
    auto* ptestC = GearboxSTMManager::CreateSTM( PropulsionLineLocation::Centre, false );
    auto* ptestSI = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardInner, true );
    auto* ptestSO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardOuter, false );

    ASSERT_TRUE( ptestPO != nullptr );
    ASSERT_TRUE( ptestPI != nullptr );
    ASSERT_TRUE( ptestC != nullptr );
    ASSERT_TRUE( ptestSI != nullptr );
    ASSERT_TRUE( ptestSO != nullptr );

    // Check the correct gearbox state machine has been instantiated
    GearboxDemandSTM* pPO = dynamic_cast<GearboxDemandSTM*> ( ptestPO );
    AutomaticGearboxDemandSTM* pPI = dynamic_cast<AutomaticGearboxDemandSTM*> ( ptestPI );
    GearboxDemandSTM* pC = dynamic_cast<GearboxDemandSTM*> ( ptestC );
    AutomaticGearboxDemandSTM* pSI = dynamic_cast<AutomaticGearboxDemandSTM*> ( ptestSI );
    GearboxDemandSTM* pSO = dynamic_cast<GearboxDemandSTM*> ( ptestSO );

    ASSERT_TRUE( pPO != nullptr );
    ASSERT_TRUE( pPI != nullptr );
    ASSERT_TRUE( pC != nullptr );
    ASSERT_TRUE( pSI != nullptr );
    ASSERT_TRUE( pSO != nullptr );

    // Check the other p-line STMs do not exists
    // Note checking for CentrePort returns the Centre jet as per PropulsionLineMap::Index
    auto* pnonSTM = GearboxSTMManager::STMAt( PropulsionLineLocation::CentreStarboard );
    ASSERT_TRUE( pnonSTM == nullptr );
}

TEST_F( TestGearboxSTMManager, TestQuinJet3Configuration )
{
    // Quin jet 3: PO | PI/B | C/B | SI/B | SO
    //
    // wipe any existing STMs
    GearboxSTMManager::ClearSTMs();

    // Create all expected STMs
    auto* ptestPO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortOuter, false );
    auto* ptestPI = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortInner, true );
    auto* ptestC = GearboxSTMManager::CreateSTM( PropulsionLineLocation::Centre, true );
    auto* ptestSI = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardInner, true );
    auto* ptestSO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardOuter, false );

    ASSERT_TRUE( ptestPO != nullptr );
    ASSERT_TRUE( ptestPI != nullptr );
    ASSERT_TRUE( ptestC != nullptr );
    ASSERT_TRUE( ptestSI != nullptr );
    ASSERT_TRUE( ptestSO != nullptr );

    // Check the correct gearbox state machine has been instantiated
    GearboxDemandSTM* pPO = dynamic_cast<GearboxDemandSTM*> ( ptestPO );
    AutomaticGearboxDemandSTM* pPI = dynamic_cast<AutomaticGearboxDemandSTM*> ( ptestPI );
    AutomaticGearboxDemandSTM* pC = dynamic_cast<AutomaticGearboxDemandSTM*> ( ptestC );
    AutomaticGearboxDemandSTM* pSI = dynamic_cast<AutomaticGearboxDemandSTM*> ( ptestSI );
    GearboxDemandSTM* pSO = dynamic_cast<GearboxDemandSTM*> ( ptestSO );

    ASSERT_TRUE( pPO != nullptr );
    ASSERT_TRUE( pPI != nullptr );
    ASSERT_TRUE( pC != nullptr );
    ASSERT_TRUE( pSI != nullptr );
    ASSERT_TRUE( pSO != nullptr );

    // Check the other p-line STMs do not exists
    // Note checking for CentrePort returns the Centre jet as per PropulsionLineMap::Index
    auto* pnonSTM = GearboxSTMManager::STMAt( PropulsionLineLocation::CentreStarboard );
    ASSERT_TRUE( pnonSTM == nullptr );
}

TEST_F( TestGearboxSTMManager, TestHexJet1Configuration )
{
    // Hex jet 1: PO | PI | CP/B | CS/B | SI | SO
    //
    // wipe any existing STMs
    GearboxSTMManager::ClearSTMs();

    // Create all expected STMs
    auto* ptestPO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortOuter, false );
    auto* ptestPI = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortInner, false );
    auto* ptestCP = GearboxSTMManager::CreateSTM( PropulsionLineLocation::CentrePort, true );
    auto* ptestCS = GearboxSTMManager::CreateSTM( PropulsionLineLocation::CentreStarboard, true );
    auto* ptestSI = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardInner, false );
    auto* ptestSO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardOuter, false );

    ASSERT_TRUE( ptestPO != nullptr );
    ASSERT_TRUE( ptestPI != nullptr );
    ASSERT_TRUE( ptestCP != nullptr );
    ASSERT_TRUE( ptestCS != nullptr );
    ASSERT_TRUE( ptestSI != nullptr );
    ASSERT_TRUE( ptestSO != nullptr );

    // Check the correct gearbox state machine has been instantiated
    GearboxDemandSTM* pPO = dynamic_cast<GearboxDemandSTM*> ( ptestPO );
    GearboxDemandSTM* pPI = dynamic_cast<GearboxDemandSTM*> ( ptestPI );
    AutomaticGearboxDemandSTM* pCP = dynamic_cast<AutomaticGearboxDemandSTM*> ( ptestCP );
    AutomaticGearboxDemandSTM* pCS = dynamic_cast<AutomaticGearboxDemandSTM*> ( ptestCS );
    GearboxDemandSTM* pSI = dynamic_cast<GearboxDemandSTM*> ( ptestSI );
    GearboxDemandSTM* pSO = dynamic_cast<GearboxDemandSTM*> ( ptestSO );

    ASSERT_TRUE( pPO != nullptr );
    ASSERT_TRUE( pPI != nullptr );
    ASSERT_TRUE( pCP != nullptr );
    ASSERT_TRUE( pCS != nullptr );
    ASSERT_TRUE( pSI != nullptr );
    ASSERT_TRUE( pSO != nullptr );

    // Check the other p-line STMs do not exists
    // Note checking for Centre returns the CentrePort jet as per PropulsionLineMap::Index
}

TEST_F( TestGearboxSTMManager, TestHexJet2Configuration )
{
    // Hex jet 2: PO | PI/B | CP | CS | SI/B | SO
    //
    // wipe any existing STMs
    GearboxSTMManager::ClearSTMs();

    // Create all expected STMs
    auto* ptestPO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortOuter, false );
    auto* ptestPI = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortInner, true );
    auto* ptestCP = GearboxSTMManager::CreateSTM( PropulsionLineLocation::CentrePort, false );
    auto* ptestCS = GearboxSTMManager::CreateSTM( PropulsionLineLocation::CentreStarboard, false );
    auto* ptestSI = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardInner, true );
    auto* ptestSO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardOuter, false );

    ASSERT_TRUE( ptestPO != nullptr );
    ASSERT_TRUE( ptestPI != nullptr );
    ASSERT_TRUE( ptestCP != nullptr );
    ASSERT_TRUE( ptestCS != nullptr );
    ASSERT_TRUE( ptestSI != nullptr );
    ASSERT_TRUE( ptestSO != nullptr );

    // Check the correct gearbox state machine has been instantiated
    GearboxDemandSTM* pPO = dynamic_cast<GearboxDemandSTM*> ( ptestPO );
    AutomaticGearboxDemandSTM* pPI = dynamic_cast<AutomaticGearboxDemandSTM*> ( ptestPI );
    GearboxDemandSTM* pCP = dynamic_cast<GearboxDemandSTM*> ( ptestCP );
    GearboxDemandSTM* pCS = dynamic_cast<GearboxDemandSTM*> ( ptestCS );
    AutomaticGearboxDemandSTM* pSI = dynamic_cast<AutomaticGearboxDemandSTM*> ( ptestSI );
    GearboxDemandSTM* pSO = dynamic_cast<GearboxDemandSTM*> ( ptestSO );

    ASSERT_TRUE( pPO != nullptr );
    ASSERT_TRUE( pPI != nullptr );
    ASSERT_TRUE( pCP != nullptr );
    ASSERT_TRUE( pCS != nullptr );
    ASSERT_TRUE( pSI != nullptr );
    ASSERT_TRUE( pSO != nullptr );

    // Check the other p-line STMs do not exists
    // Note checking for Centre returns the CentrePort jet as per PropulsionLineMap::Index
}

TEST_F( TestGearboxSTMManager, TestHexJet3Configuration )
{
    // Hex jet 3: PO | PI/B | CP/B | CS/B | SI/B | SO
    //
    // wipe any existing STMs
    GearboxSTMManager::ClearSTMs();

    // Create all expected STMs
    auto* ptestPO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortOuter, false );
    auto* ptestPI = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortInner, true );
    auto* ptestCP = GearboxSTMManager::CreateSTM( PropulsionLineLocation::CentrePort, true );
    auto* ptestCS = GearboxSTMManager::CreateSTM( PropulsionLineLocation::CentreStarboard, true );
    auto* ptestSI = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardInner, true );
    auto* ptestSO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardOuter, false );

    ASSERT_TRUE( ptestPO != nullptr );
    ASSERT_TRUE( ptestPI != nullptr );
    ASSERT_TRUE( ptestCP != nullptr );
    ASSERT_TRUE( ptestCS != nullptr );
    ASSERT_TRUE( ptestSI != nullptr );
    ASSERT_TRUE( ptestSO != nullptr );

    // Check the correct gearbox state machine has been instantiated
    GearboxDemandSTM* pPO = dynamic_cast<GearboxDemandSTM*> ( ptestPO );
    AutomaticGearboxDemandSTM* pPI = dynamic_cast<AutomaticGearboxDemandSTM*> ( ptestPI );
    AutomaticGearboxDemandSTM* pCP = dynamic_cast<AutomaticGearboxDemandSTM*> ( ptestCP );
    AutomaticGearboxDemandSTM* pCS = dynamic_cast<AutomaticGearboxDemandSTM*> ( ptestCS );
    AutomaticGearboxDemandSTM* pSI = dynamic_cast<AutomaticGearboxDemandSTM*> ( ptestSI );
    GearboxDemandSTM* pSO = dynamic_cast<GearboxDemandSTM*> ( ptestSO );

    ASSERT_TRUE( pPO != nullptr );
    ASSERT_TRUE( pPI != nullptr );
    ASSERT_TRUE( pCP != nullptr );
    ASSERT_TRUE( pCS != nullptr );
    ASSERT_TRUE( pSI != nullptr );
    ASSERT_TRUE( pSO != nullptr );

    // Check the other p-line STMs do not exists
    // Note checking for Centre returns the CentrePort jet as per PropulsionLineMap::Index
}


void TestGearboxSTMManager::TestCommandSTM( GenericGearboxDemandSTM& stm, NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    ack.PGNErrorCode = ErrorCodesAcknowledgement::NotSupported;
    ack.TransmissionInterval_PriorityErrorCode = ErrorCodesTransmitIntervalAcknowledgement::NotSupported;

    // Testing forcing Drive
    stm.Command( GearboxState::Drive, ack );
    EXPECT_EQ( ack.PGNErrorCode, ErrorCodesAcknowledgement::NoErrorAckOK );

    ack.PGNErrorCode = ErrorCodesAcknowledgement::NotSupported;
    ack.TransmissionInterval_PriorityErrorCode = ErrorCodesTransmitIntervalAcknowledgement::NotSupported;

    // Testing forcing Neutral
    stm.Command( GearboxState::Neutral, ack );
    EXPECT_EQ( ack.PGNErrorCode, ErrorCodesAcknowledgement::NoErrorAckOK );

    ack.PGNErrorCode = ErrorCodesAcknowledgement::NotSupported;
    ack.TransmissionInterval_PriorityErrorCode = ErrorCodesTransmitIntervalAcknowledgement::NotSupported;

    // Commanding any other state should not work
    stm.Command( GearboxState::Backflush, ack );
    EXPECT_EQ( ack.PGNErrorCode, ErrorCodesAcknowledgement::AccessDenied );

    ack.PGNErrorCode = ErrorCodesAcknowledgement::NotSupported;
    ack.TransmissionInterval_PriorityErrorCode = ErrorCodesTransmitIntervalAcknowledgement::NotSupported;

    stm.Command( GearboxState::Unknown, ack );
    EXPECT_EQ( ack.PGNErrorCode, ErrorCodesAcknowledgement::AccessDenied );

    ack.PGNErrorCode = ErrorCodesAcknowledgement::NotSupported;
    ack.TransmissionInterval_PriorityErrorCode = ErrorCodesTransmitIntervalAcknowledgement::NotSupported;

    stm.Command( GearboxState::NotFitted, ack );
    EXPECT_EQ( ack.PGNErrorCode, ErrorCodesAcknowledgement::AccessDenied );

    ack.PGNErrorCode = ErrorCodesAcknowledgement::NotSupported;
    ack.TransmissionInterval_PriorityErrorCode = ErrorCodesTransmitIntervalAcknowledgement::NotSupported;

    stm.Command( GearboxState::AutoDrive, ack );
    EXPECT_EQ( ack.PGNErrorCode, ErrorCodesAcknowledgement::AccessDenied );

    ack.PGNErrorCode = ErrorCodesAcknowledgement::NotSupported;
    ack.TransmissionInterval_PriorityErrorCode = ErrorCodesTransmitIntervalAcknowledgement::NotSupported;

    stm.Command( GearboxState::AutoNeutral, ack );
    EXPECT_EQ( ack.PGNErrorCode, ErrorCodesAcknowledgement::AccessDenied );
}

// Test forcing both types of Gearbox to Drive and Neutral
TEST_F( TestGearboxSTMManager, TestCommand )
{
    GearboxSTMManager::ClearSTMs();

    auto* ptestPO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortOuter, false );
    auto* ptestC = GearboxSTMManager::CreateSTM( PropulsionLineLocation::Centre, true );

    ASSERT_TRUE( ptestPO != nullptr );
    ASSERT_TRUE( ptestC != nullptr );

    // Default to a "PGN Not Supported" Error Code Ack...
    NMEA2000Protocol::AcknowledgeGroupFunction ack =
        NMEA2000Protocol::AcknowledgeGroupFunction( AVX3Protocol::PGNumber::PGNRemotePropulsionDemand,
                                                    ErrorCodesAcknowledgement::NotSupported,
                                                    ErrorCodesTransmitIntervalAcknowledgement::NotSupported,
                                                    0, nullptr );

    TestCommandSTM( *ptestPO, ack );
    TestCommandSTM( *ptestC, ack );
}


void TestGearboxSTMManager::TestUpdateSTMDemand( GenericGearboxDemandSTM& stm,
                                                 PropulsionLineLocation location,
                                                 bool isAutomatic )
{
    // Test updating following the leader
    GearboxSTMManager::Update( location, GearboxState::AutoDrive );
    if ( isAutomatic )
    {
        EXPECT_EQ( stm.GearboxDemand(), GearboxState::AutoDrive );
    }
    else
    {
        EXPECT_EQ( stm.GearboxDemand(), GearboxState::Drive );
    }

    GearboxSTMManager::Update( location, GearboxState::AutoNeutral );
    if ( isAutomatic )
    {
        EXPECT_EQ( stm.GearboxDemand(), GearboxState::AutoNeutral );
    }
    else
    {
        EXPECT_EQ( stm.GearboxDemand(), GearboxState::Neutral );
    }

    GearboxSTMManager::Update( location, GearboxState::Drive );
    EXPECT_EQ( stm.GearboxDemand(), GearboxState::Drive );

    GearboxSTMManager::Update( location, GearboxState::Neutral );
    EXPECT_EQ( stm.GearboxDemand(), GearboxState::Neutral );

    GearboxSTMManager::Update( location, GearboxState::Backflush );
    EXPECT_EQ( stm.GearboxDemand(), GearboxState::Backflush );

    GearboxSTMManager::Update( location, GearboxState::Unknown );
    EXPECT_EQ( stm.GearboxDemand(), GearboxState::Unknown );

    GearboxSTMManager::Update( location, GearboxState::NotFitted );
    EXPECT_EQ( stm.GearboxDemand(), GearboxState::Unknown );

    GearboxSTMManager::Update( location, GearboxState::Neutral );
    EXPECT_EQ( stm.GearboxDemand(), GearboxState::Neutral );
}

// Testing that Gearbox Demand is updated correctly when not leading
TEST_F( TestGearboxSTMManager, TestUpdateDemand )
{
    GearboxSTMManager::ClearSTMs();

    auto* ptestPO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortOuter, false );
    auto* ptestC = GearboxSTMManager::CreateSTM( PropulsionLineLocation::Centre, true );

    ASSERT_TRUE( ptestPO != nullptr );
    ASSERT_TRUE( ptestC != nullptr );

    TestUpdateSTMDemand( *ptestPO, PropulsionLineLocation::PortOuter, false );
    TestUpdateSTMDemand( *ptestC, PropulsionLineLocation::Centre, true );
}



void TestGearboxSTMManager::TestUpdateManualSTMFeedback( PropulsionLineLocation location,
                                                         GearboxDemandSTM& stm,
                                                         GearboxState stateToDemand,
                                                         ManualSTMState expectedPostDemandState,
                                                         GearboxState feedbackToUpdate,
                                                         ManualSTMState expectedPostFeedbackState )
{
    GearboxSTMManager::Update( location, stateToDemand );
    EXPECT_EQ( stm.GetState(), expectedPostDemandState );
    GearboxSTMManager::Update( location, feedbackToUpdate, false, false );
    EXPECT_EQ( stm.GetState(),expectedPostFeedbackState );
}

void TestGearboxSTMManager::TestUpdateAutoSTMFeedback( PropulsionLineLocation location,
                                                       AutomaticGearboxDemandSTM& stm,
                                                       GearboxState stateToDemand,
                                                       AutoSTMState expectedPostDemandState,
                                                       GearboxState feedbackToUpdate,
                                                       AutoSTMState expectedPostFeedbackState )
{
    GearboxSTMManager::Update( location, stateToDemand );
    EXPECT_EQ( stm.GetState(), expectedPostDemandState );
    GearboxSTMManager::Update( location, feedbackToUpdate, false, false );
    EXPECT_EQ( stm.GetState(), expectedPostFeedbackState );
}

// Testing that Updating Feedback correctly updates the state of the state machines
TEST_F( TestGearboxSTMManager, TestUpdateFeedback )
{
    GearboxSTMManager::ClearSTMs();

    auto* ptestPO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortOuter, false );
    auto* ptestC = GearboxSTMManager::CreateSTM( PropulsionLineLocation::Centre, true );

    ASSERT_TRUE( ptestPO != nullptr );
    ASSERT_TRUE( ptestC != nullptr );

    GearboxDemandSTM* pPO = dynamic_cast<GearboxDemandSTM*> ( ptestPO );
    AutomaticGearboxDemandSTM* pC = dynamic_cast<AutomaticGearboxDemandSTM*> ( ptestC );

    ASSERT_TRUE( pPO != nullptr );
    ASSERT_TRUE( pC != nullptr );

    // Note: to correct test Feedback we must Force the correct state before updating,
    //       otherwise the STM will simply do nothing

    // Manual Gearbox: Start -> D -> N -> B -> N
    TestUpdateManualSTMFeedback( PropulsionLineLocation::PortOuter, *pPO,
                                 GearboxState::Drive, ManualSTMState::RequestingDrive,
                                 GearboxState::Drive, ManualSTMState::AchievedDrive );

    TestUpdateManualSTMFeedback( PropulsionLineLocation::PortOuter, *pPO,
                                 GearboxState::Neutral, ManualSTMState::RequestingNeutralFromDrive,
                                 GearboxState::Neutral, ManualSTMState::AchievedNeutral );

    TestUpdateManualSTMFeedback( PropulsionLineLocation::PortOuter, *pPO,
                                 GearboxState::Backflush, ManualSTMState::RequestingBackflush,
                                 GearboxState::Backflush, ManualSTMState::AchievedBackflush );

    TestUpdateManualSTMFeedback( PropulsionLineLocation::PortOuter, *pPO,
                                 GearboxState::Neutral, ManualSTMState::RequestingNeutral,
                                 GearboxState::Neutral, ManualSTMState::AchievedNeutral );


    // Put in a predictable state then Force Unknown
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::Unknown, false, false );
    EXPECT_EQ( pPO->GetState(), ManualSTMState::AchievedNeutral );
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::Unknown, false, true );
    EXPECT_EQ( pPO->GetState(), ManualSTMState::Unknown );

    // Put in a predictable state then Force Neutral
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::Drive );
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::Drive, false, false );
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::Neutral );
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::Neutral, false, false );
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::Unknown, true, false );
    EXPECT_EQ( pPO->GetState(), ManualSTMState::AchievedNeutral );


    // Auto Gearbox: Start -> D -> N -> B -> N
    TestUpdateAutoSTMFeedback( PropulsionLineLocation::Centre, *pC,
                               GearboxState::Drive, AutoSTMState::RequestingDrive,
                               GearboxState::Drive, AutoSTMState::AchievedDrive );

    TestUpdateAutoSTMFeedback( PropulsionLineLocation::Centre, *pC,
                               GearboxState::Neutral, AutoSTMState::RequestingNeutral,
                               GearboxState::Neutral, AutoSTMState::AchievedNeutral );

    TestUpdateAutoSTMFeedback( PropulsionLineLocation::Centre, *pC,
                               GearboxState::Backflush, AutoSTMState::RequestingBackflush,
                               GearboxState::Backflush, AutoSTMState::AchievedBackflush );

    TestUpdateAutoSTMFeedback( PropulsionLineLocation::Centre, *pC,
                               GearboxState::Neutral, AutoSTMState::RequestingNeutral,
                               GearboxState::Neutral, AutoSTMState::AchievedNeutral );

    // Automatic-only states
    // Start -> aN -> N -> aN -> aD -> aN -> aD -> N
    TestUpdateAutoSTMFeedback( PropulsionLineLocation::Centre, *pC,
                               GearboxState::AutoNeutral, AutoSTMState::RequestingNeutralAuto,
                               GearboxState::AutoNeutral, AutoSTMState::AchievedNeutralAuto );

    TestUpdateAutoSTMFeedback( PropulsionLineLocation::Centre, *pC,
                               GearboxState::Neutral, AutoSTMState::RequestingNeutral,
                               GearboxState::Neutral, AutoSTMState::AchievedNeutral );

    TestUpdateAutoSTMFeedback( PropulsionLineLocation::Centre, *pC,
                               GearboxState::AutoNeutral, AutoSTMState::RequestingNeutralAuto,
                               GearboxState::AutoNeutral, AutoSTMState::AchievedNeutralAuto );

    TestUpdateAutoSTMFeedback( PropulsionLineLocation::Centre, *pC,
                               GearboxState::AutoDrive, AutoSTMState::RequestingDriveAuto,
                               GearboxState::AutoDrive, AutoSTMState::AchievedDriveAuto );

    TestUpdateAutoSTMFeedback( PropulsionLineLocation::Centre, *pC,
                               GearboxState::AutoNeutral, AutoSTMState::RequestingNeutralAuto,
                               GearboxState::AutoNeutral, AutoSTMState::AchievedNeutralAuto );

    TestUpdateAutoSTMFeedback( PropulsionLineLocation::Centre, *pC,
                               GearboxState::AutoDrive, AutoSTMState::RequestingDriveAuto,
                               GearboxState::AutoDrive, AutoSTMState::AchievedDriveAuto );

    TestUpdateAutoSTMFeedback( PropulsionLineLocation::Centre, *pC,
                               GearboxState::Neutral, AutoSTMState::RequestingNeutral,
                               GearboxState::Neutral, AutoSTMState::AchievedNeutral );

    // Put in a predictable state then Force Unknown
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::Unknown, false, false );
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedNeutral );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::Unknown, false, true );
    EXPECT_EQ( pC->GetState(), AutoSTMState::Unknown );

    // Put in a predictable state then Force Neutral
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::Drive );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::Drive, false, false );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::Neutral );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::Neutral, false, false );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::Unknown, true, false );
    // Will go from 'Achieved Neutral' back to 'Requesting'
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutral );
}

TEST_F( TestGearboxSTMManager, TestUpdateOutput )
{
    GearboxSTMManager::ClearSTMs();

    auto* ptestPO = GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortOuter, false );
    auto* ptestC = GearboxSTMManager::CreateSTM( PropulsionLineLocation::Centre, true );

    ASSERT_TRUE( ptestPO != nullptr );
    ASSERT_TRUE( ptestC != nullptr );

    GearboxDemandSTM* pPO = dynamic_cast<GearboxDemandSTM*> ( ptestPO );
    AutomaticGearboxDemandSTM* pC = dynamic_cast<AutomaticGearboxDemandSTM*> ( ptestC );

    ASSERT_TRUE( pPO != nullptr );
    ASSERT_TRUE( pC != nullptr );

    // Manual
    // Put in Neutral ( probably already is... )
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::Neutral );
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::Neutral, false, false );
    EXPECT_EQ( pPO->GetState(), ManualSTMState::AchievedNeutral );

    // In remote - shouldn't change
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::Drive, false );
    EXPECT_EQ( pPO->GetState(), ManualSTMState::AchievedNeutral );
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::Backflush, false );
    EXPECT_EQ( pPO->GetState(), ManualSTMState::AchievedNeutral );
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::AutoNeutral, false );
    EXPECT_EQ( pPO->GetState(), ManualSTMState::AchievedNeutral );

    // Not in remote
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::Drive, true );
    EXPECT_EQ( pPO->GetState(), ManualSTMState::RequestingDrive );
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::Neutral, true );
    EXPECT_EQ( pPO->GetState(), ManualSTMState::RequestingNeutralFromDrive );
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::Backflush, true );
    EXPECT_EQ( pPO->GetState(), ManualSTMState::RequestingBackflush );
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::Neutral, true );
    EXPECT_EQ( pPO->GetState(),  ManualSTMState::RequestingNeutral );
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::AutoNeutral, true );
    EXPECT_EQ( pPO->GetState(), ManualSTMState::RequestingNeutral );
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::AutoDrive, true );
    EXPECT_EQ( pPO->GetState(), ManualSTMState::RequestingDrive );

    // Unknown and NotFitted - no change
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::Unknown, true );
    EXPECT_EQ( pPO->GetState(), ManualSTMState::RequestingDrive );
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::NotFitted, true );
    EXPECT_EQ( pPO->GetState(), ManualSTMState::RequestingDrive );

    //Auto
    // Put in Neutral ( probably already is... )
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::Neutral );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::Neutral, false, false );
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedNeutral );

    // In remote - shouldn't change
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::Drive, false );
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedNeutral );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::Backflush, false );
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedNeutral );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::AutoNeutral, false );
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedNeutral );

    // Not in remote
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::Drive, true );
    // Updating Drive output is not allowed on auto gearboxes - should stay in Neutral (but will flick from 'Achieved' back to 'Requesting' as
    // this triggers a 'Force Neutral')
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutral );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::Neutral, true );
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutral );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::Backflush, true );
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingBackflush );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::AutoNeutral, true );
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutralAuto );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::AutoDrive, true );
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingDriveAuto );
    // Unknown and NotFitted - no change
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::Unknown, true );
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingDriveAuto );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::NotFitted, true );
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingDriveAuto );
}

void TestGearboxSTMManager::SetupTripleJetCentreAutoEngage( GearboxDemandSTM* pPO,
                                                            AutomaticGearboxDemandSTM* pC,
                                                            GearboxDemandSTM* pSO )
{
    ASSERT_TRUE( pPO != nullptr );
    ASSERT_TRUE( pC != nullptr );
    ASSERT_TRUE( pSO != nullptr );

    pPO->GearboxFitted();
    pC->GearboxFitted();
    pSO->GearboxFitted();

    SetControlSetInControl( Mocks().pStandardControlSet );

    // Update once so the STMs get their in-control control set updated
    GearboxSTMManager::UpdateAutomaticEngagement();

    pPO->SetGearboxButtonAvailable( true );
    // No effect because auto engagement is disabled
    pC->SetGearboxButtonAvailable( true );
    pSO->SetGearboxButtonAvailable( true );

    SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::Neutral, PropulsionLineLocation::PortOuter );
    SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::Neutral, PropulsionLineLocation::Centre );
    SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::Neutral, PropulsionLineLocation::StarboardOuter );

    // In Remote
    SetPropulsionLineModeSource( JetConfig::TripleJets, AVX3Types::PropulsionLineMode::Remote, PropulsionLineLocation::PortOuter );
    SetPropulsionLineModeSource( JetConfig::TripleJets, AVX3Types::PropulsionLineMode::Remote, PropulsionLineLocation::Centre );
    SetPropulsionLineModeSource( JetConfig::TripleJets, AVX3Types::PropulsionLineMode::Remote, PropulsionLineLocation::StarboardOuter );

    // Idling
    SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
        PercentageShortFine::FromConstant( 0 ),
        PropulsionLineLocation::PortOuter );
    SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
        PercentageShortFine::FromConstant( 0 ),
        PropulsionLineLocation::Centre );
    SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
        PercentageShortFine::FromConstant( 0 ),
        PropulsionLineLocation::StarboardOuter );

    // Zero speed
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
        PercentageBipolarShortish::FromConstant( 0 ),
        PropulsionLineLocation::PortOuter );
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
        PercentageBipolarShortish::FromConstant( 0 ),
        PropulsionLineLocation::Centre );
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
        PercentageBipolarShortish::FromConstant( 0 ),
        PropulsionLineLocation::StarboardOuter );

    // Hydraulic Power Is Present
    SetHydraulicPowerIsPresentSource( JetConfig::TripleJets, true, PropulsionLineLocation::PortOuter );
    SetHydraulicPowerIsPresentSource( JetConfig::TripleJets, true, PropulsionLineLocation::Centre );
    SetHydraulicPowerIsPresentSource( JetConfig::TripleJets, true, PropulsionLineLocation::StarboardOuter );

    // Engine NOT In Local
    SetEngineInLocalSource( JetConfig::TripleJets, false, PropulsionLineLocation::PortOuter );
    SetEngineInLocalSource( JetConfig::TripleJets, false, PropulsionLineLocation::Centre );
    SetEngineInLocalSource( JetConfig::TripleJets, false, PropulsionLineLocation::StarboardOuter );

    // FiFi NOT Activated
    SetJETfighterStateSource( JetConfig::TripleJets, JETfighterState::Available, PropulsionLineLocation::PortOuter );
    SetJETfighterStateSource( JetConfig::TripleJets, JETfighterState::Available, PropulsionLineLocation::Centre );
    SetJETfighterStateSource( JetConfig::TripleJets, JETfighterState::Available, PropulsionLineLocation::StarboardOuter );

    GearboxSTMManager::UpdateAutomaticEngagement();

    EXPECT_EQ( pPO->GetState(), ManualSTMState::RequestingNeutral );
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutral );
    EXPECT_EQ( pSO->GetState(), ManualSTMState::RequestingNeutral );

    // Auto Engage disabled because no normal jet is in Drive
    EXPECT_EQ( pC->AutoEngageEnabled(), false );

    // Engage Gearbox buttons
    pPO->HandleGearboxButtonEvent( ButtonEvent::ShortPress, false );
    // No effect. Gearbox control is unavailable
    pC->HandleGearboxButtonEvent( ButtonEvent::ShortPress, false );
    pSO->HandleGearboxButtonEvent( ButtonEvent::ShortPress, false );

    EXPECT_EQ( pPO->GetState(), ManualSTMState::RequestingDrive );
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutral );
    EXPECT_EQ( pSO->GetState(), ManualSTMState::RequestingDrive );

    // Mock jet gears as requested
    SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::Drive, PropulsionLineLocation::PortOuter );
    SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::Neutral, PropulsionLineLocation::Centre );
    SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::Drive, PropulsionLineLocation::StarboardOuter );

    GearboxSTMManager::UpdateAutomaticEngagement();
    // No Drive feedback yet. Auto Engage is disabled.
    EXPECT_EQ( pC->AutoEngageEnabled(), false );

    // Mock jet gears feedback as requested
    SetControlShaftEngagementFeedbackSource( JetConfig::TripleJets, GearboxState::Drive, PropulsionLineLocation::PortOuter );
    SetControlShaftEngagementFeedbackSource( JetConfig::TripleJets, GearboxState::Neutral, PropulsionLineLocation::Centre );
    SetControlShaftEngagementFeedbackSource( JetConfig::TripleJets, GearboxState::Drive, PropulsionLineLocation::StarboardOuter );

    GearboxSTMManager::UpdateAutomaticEngagement();
    EXPECT_EQ( pC->AutoEngageEnabled(), true );

    // The update above should trigger the propulsion line to report gearbox available
    pC->SetGearboxButtonAvailable( true );
    pC->HandleGearboxButtonEvent( ButtonEvent::ShortPress, false );
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutralAuto );

    // Update STMs with matching feedback state
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::Drive, false, false );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::AutoNeutral, false, false );
    GearboxSTMManager::Update( PropulsionLineLocation::StarboardOuter, GearboxState::Drive, false, false );

    EXPECT_EQ( pPO->GetState(), ManualSTMState::AchievedDrive );
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedNeutralAuto );
    EXPECT_EQ( pSO->GetState(), ManualSTMState::AchievedDrive );
}

TEST_F( TestGearboxSTMManager, TestUpdateAutomaticEngagement )
{
    // Simple triple jet, centre steering boost
    Mocks().SimpleSystemModelMocksInit( JetConfig::TripleJets, GearboxState::Neutral );

    GearboxSTMManager::ClearSTMs();
    GearboxSTMManager::HandleNewParametersLoaded();

    auto* pPO = dynamic_cast<GearboxDemandSTM*>( GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortOuter, false ) );
    auto* pC = dynamic_cast<AutomaticGearboxDemandSTM*>( GearboxSTMManager::CreateSTM( PropulsionLineLocation::Centre, true ) );
    auto* pSO = dynamic_cast<GearboxDemandSTM*>( GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardOuter, false ) );

    SetupTripleJetCentreAutoEngage( pPO, pC, pSO );

    //====== BOTH NORMAL JETS AVAILABLE =======

    // Throttle up Normal Jets to just below threshold
    SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
        PercentageShortFine::FromConstant( GearboxSTMManagerMocks::AutoDriveThrottleThreshold - 1 ),
        PropulsionLineLocation::PortOuter );
    SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
        PercentageShortFine::FromConstant( GearboxSTMManagerMocks::AutoDriveThrottleThreshold - 1 ),
        PropulsionLineLocation::StarboardOuter );

    // Lever up Normal Jets to just below threshold
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
        PercentageBipolarShortish::FromConstant( GearboxSTMManagerMocks::AutoDriveReverseDuctThreshold - 1 ),
        PropulsionLineLocation::PortOuter );
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
        PercentageBipolarShortish::FromConstant( GearboxSTMManagerMocks::AutoDriveReverseDuctThreshold - 1 ),
        PropulsionLineLocation::StarboardOuter );

    GearboxSTMManager::UpdateAutomaticEngagement();

    // Should not be engaging
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedNeutralAuto );

    // Throttle up Normal Jets to the threshold
    SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
        PercentageShortFine::FromConstant( GearboxSTMManagerMocks::AutoDriveThrottleThreshold ),
        PropulsionLineLocation::PortOuter );
    SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
        PercentageShortFine::FromConstant( GearboxSTMManagerMocks::AutoDriveThrottleThreshold ),
        PropulsionLineLocation::StarboardOuter );

    // Lever up Normal Jets to the threshold
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
        PercentageBipolarShortish::FromConstant( GearboxSTMManagerMocks::AutoDriveReverseDuctThreshold ),
        PropulsionLineLocation::PortOuter );
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
        PercentageBipolarShortish::FromConstant( GearboxSTMManagerMocks::AutoDriveReverseDuctThreshold ),
        PropulsionLineLocation::StarboardOuter );

    // Update to start the timer
    GearboxSTMManager::UpdateAutomaticEngagement();

    // Nearly at the engage timeout
    MockSystemTick::Spin( ( GearboxSTMManagerMocks::AutomaticShaftEngagementTimeout * 1000 ) - 1 );
    GearboxSTMManager::UpdateAutomaticEngagement();

    // Should not be engaging, yet
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedNeutralAuto );

    // At the engage timeout
    MockSystemTick::Spin( 1 );
    GearboxSTMManager::UpdateAutomaticEngagement();

    // Should be engaging
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingDriveAuto );

    // Engage
    SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::AutoDrive, PropulsionLineLocation::Centre );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::AutoDrive, false, false );

    // Should be engaged and stay that way until something changes
    GearboxSTMManager::UpdateAutomaticEngagement();
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedDriveAuto );
    MockSystemTick::Spin( 20000 );
    GearboxSTMManager::UpdateAutomaticEngagement();
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedDriveAuto );

    //====== ONE NORMAL JET UNDER THROTTLE THRESHOLD ( w/o Hysteresis ) =======

    // Throttle down one Normal Jet to just below threshold
    SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
        PercentageShortFine::FromConstant( GearboxSTMManagerMocks::AutoDriveThrottleThreshold - 1 ),
        PropulsionLineLocation::PortOuter );

    GearboxSTMManager::UpdateAutomaticEngagement();
    // Should not be disengaging
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedDriveAuto );


    //====== BOTH NORMAL JETS UNDER THROTTLE THRESHOLD ( w/o Hysteresis ) =======

    // Throttle down the other Normal Jet to just below threshold
    SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
        PercentageShortFine::FromConstant( GearboxSTMManagerMocks::AutoDriveThrottleThreshold - 1 ),
        PropulsionLineLocation::StarboardOuter );

    GearboxSTMManager::UpdateAutomaticEngagement();
    // Should not be disengaging
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedDriveAuto );


    //====== ONE NORMAL JET UNDER THROTTLE THRESHOLD ( w/ Hysteresis ) =======

    // Throttle down one Normal Jet to just below threshold
    SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
        PercentageShortFine::FromConstant( GearboxSTMManagerMocks::AutoDriveThrottleThreshold - 2.6 ),
        PropulsionLineLocation::PortOuter );

    GearboxSTMManager::UpdateAutomaticEngagement();

    // Should be disengaging
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutralAutoFromDriveAuto );

    // Make the system agreeable for further tests by going back to Auto-drive - but let's test the 'Not Fitted' Throttle Threshold while we do that...
    SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::AutoNeutral, PropulsionLineLocation::Centre );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::AutoNeutral, false, false );
    GearboxSTMManager::UpdateAutomaticEngagement();
    // Should be disengaged
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedNeutralAuto );

    // Throttle right down
    SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets, PercentageShortFine::NominalMinimum, PropulsionLineLocation::PortOuter );
    SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets, PercentageShortFine::NominalMinimum, PropulsionLineLocation::StarboardOuter );
    // Now disable the Throttle Threshold (remember that Reverse is still at the Threshold)
    GearboxSTMManagerMocks::autoDriveThrottleThresholdDisabled = true;

    // Engage
    GearboxSTMManager::UpdateAutomaticEngagement();
    MockSystemTick::Spin( GearboxSTMManagerMocks::AutomaticShaftEngagementTimeout * 1000 );
    GearboxSTMManager::UpdateAutomaticEngagement();
    // Match feedback
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingDriveAuto );
    SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::AutoDrive, PropulsionLineLocation::Centre );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::AutoDrive, false, false );
    GearboxSTMManager::UpdateAutomaticEngagement();

    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedDriveAuto );


    //====== ONE NORMAL JET UNDER REVERSE THRESHOLD ( w/o Hysteresis ) =======

    // Lever down one Normal Jet to just below threshold
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
        PercentageBipolarShortish::FromConstant( GearboxSTMManagerMocks::AutoDriveReverseDuctThreshold - 1 ),
        PropulsionLineLocation::PortOuter );

    GearboxSTMManager::UpdateAutomaticEngagement();
    // Should not be disengaging
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedDriveAuto );


    //====== BOTH NORMAL JETS UNDER REVERSE THRESHOLD ( w/o Hysteresis ) =======

    // Lever down the other Normal Jet to just below threshold
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
        PercentageBipolarShortish::FromConstant( GearboxSTMManagerMocks::AutoDriveReverseDuctThreshold - 1 ),
        PropulsionLineLocation::PortOuter );

    GearboxSTMManager::UpdateAutomaticEngagement();
    // Should not be disengaging
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedDriveAuto );


    //====== ONE NORMAL JET UNDER REVERSE THRESHOLD ( w/ Hysteresis ) =======

    // Lever down one Normal Jet to below threshold & hysteresis
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
        PercentageBipolarShortish::FromConstant( GearboxSTMManagerMocks::AutoDriveReverseDuctThreshold - 2.6 ),
        PropulsionLineLocation::PortOuter );

    GearboxSTMManager::UpdateAutomaticEngagement();

    // Should be disengaging
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutralAutoFromDriveAuto );

    // Make the system agreeable for further tests by going back to Auto-drive
    SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::AutoNeutral, PropulsionLineLocation::Centre );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::AutoNeutral, false, false );
    GearboxSTMManager::UpdateAutomaticEngagement();


    // Lever back up
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
        PercentageBipolarShortish::FromConstant( GearboxSTMManagerMocks::AutoDriveReverseDuctThreshold ),
        PropulsionLineLocation::PortOuter );
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
        PercentageBipolarShortish::FromConstant( GearboxSTMManagerMocks::AutoDriveReverseDuctThreshold ),
        PropulsionLineLocation::StarboardOuter );

    // Engage
    GearboxSTMManager::UpdateAutomaticEngagement();
    MockSystemTick::Spin( GearboxSTMManagerMocks::AutomaticShaftEngagementTimeout * 1000 );
    GearboxSTMManager::UpdateAutomaticEngagement();
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingDriveAuto );
    // Match feedback
    SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::AutoDrive, PropulsionLineLocation::Centre );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::AutoDrive, false, false );
    GearboxSTMManager::UpdateAutomaticEngagement();

    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedDriveAuto );


    //====== ONE NORMAL JET NOT IN REMOTE UNDER REVERSE THRESHOLD ( w/ Hysteresis ) =======

    SetPropulsionLineModeSource( JetConfig::TripleJets, AVX3Types::PropulsionLineMode::Backup, PropulsionLineLocation::PortOuter );

    // Should remain unchanged
    GearboxSTMManager::UpdateAutomaticEngagement();
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedDriveAuto );

    // Lever down one Normal Jet to below threshold & hysteresis
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
        PercentageBipolarShortish::FromConstant( GearboxSTMManagerMocks::AutoDriveReverseDuctThreshold - 2.6 ),
        PropulsionLineLocation::PortOuter );

    GearboxSTMManager::UpdateAutomaticEngagement();
    // Should not be disengaging
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedDriveAuto );

    //====== BOTH NORMAL JETS NOT IN REMOTE =======

    // Set other Normal p-line not in remote
    SetPropulsionLineModeSource( JetConfig::TripleJets,AVX3Types::PropulsionLineMode::Backup, PropulsionLineLocation::StarboardOuter );

    GearboxSTMManager::UpdateAutomaticEngagement();
    // Should force Neutral and auto engage disabled
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutral );
    EXPECT_EQ( pC->AutoEngageEnabled(), false );

    // Both Normal p-lines back in remote
    SetPropulsionLineModeSource( JetConfig::TripleJets, AVX3Types::PropulsionLineMode::Remote, PropulsionLineLocation::PortOuter );
    SetPropulsionLineModeSource( JetConfig::TripleJets, AVX3Types::PropulsionLineMode::Remote, PropulsionLineLocation::StarboardOuter );

    GearboxSTMManager::UpdateAutomaticEngagement();
    EXPECT_EQ( pC->AutoEngageEnabled(), true );

    // Engage the auto
    pC->HandleGearboxButtonEvent( ButtonEvent::ShortPress, false );

    // Match feedback
    SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::AutoNeutral, PropulsionLineLocation::Centre );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::AutoNeutral, false, false );

    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedNeutralAuto );

    // Lever back up
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
        PercentageBipolarShortish::FromConstant( GearboxSTMManagerMocks::AutoDriveReverseDuctThreshold ),
        PropulsionLineLocation::PortOuter );

    // Engage
    GearboxSTMManager::UpdateAutomaticEngagement();
    MockSystemTick::Spin( GearboxSTMManagerMocks::AutomaticShaftEngagementTimeout * 1000 );
    GearboxSTMManager::UpdateAutomaticEngagement();
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingDriveAuto );
    // Match feedback
    SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::AutoDrive, PropulsionLineLocation::Centre );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::AutoDrive, false, false );
    GearboxSTMManager::UpdateAutomaticEngagement();

    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedDriveAuto );

    //====== DISENGAGE AUTO FROM AUTODRIVE =======

    pC->HandleGearboxButtonEvent( ButtonEvent::ShortPress, false );

    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutral );

    // Match feedback
    SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::Neutral, PropulsionLineLocation::Centre );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::Neutral, false, false );
    GearboxSTMManager::UpdateAutomaticEngagement();

    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedNeutral );

    //====== ONE NORMAL JET IN ENGINE LOCAL. ONE NORMAL JET IN NEUTRAL =======

    // Set neutral in SO and match feedback
    pSO->HandleGearboxButtonEvent( ButtonEvent::ShortPress, false );
    SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::Neutral, PropulsionLineLocation::StarboardOuter );
    GearboxSTMManager::Update( PropulsionLineLocation::StarboardOuter, GearboxState::Neutral, false, false );

    // Auto engagement is still enabled
    GearboxSTMManager::UpdateAutomaticEngagement();
    EXPECT_EQ( pC->AutoEngageEnabled(), true );

    SetEngineInLocalSource( JetConfig::TripleJets, true, PropulsionLineLocation::PortOuter );

    // Auto engagement is disabled
    GearboxSTMManager::UpdateAutomaticEngagement();
    EXPECT_EQ( pC->AutoEngageEnabled(), false );

    // Put it back
    SetEngineInLocalSource( JetConfig::TripleJets, false, PropulsionLineLocation::PortOuter );

    // Auto engagement is enabled again
    GearboxSTMManager::UpdateAutomaticEngagement();
    EXPECT_EQ( pC->AutoEngageEnabled(), true );

    //====== ONE NORMAL JET HAS NO HYDRAULIC POWER. ONE NORMAL JET IN NEUTRAL =======

    SetHydraulicPowerIsPresentSource( JetConfig::TripleJets, false, PropulsionLineLocation::PortOuter );

    // Auto engagement is disabled
    GearboxSTMManager::UpdateAutomaticEngagement();
    EXPECT_EQ( pC->AutoEngageEnabled(), false );

    // Put it back
    SetHydraulicPowerIsPresentSource( JetConfig::TripleJets, true, PropulsionLineLocation::PortOuter );

    // Auto engagement is enabled again
    GearboxSTMManager::UpdateAutomaticEngagement();
    EXPECT_EQ( pC->AutoEngageEnabled(), true );

    //====== ONE NORMAL JET IN DRIVE. ONE NORMAL JET IN FIFI =======
    SetJETfighterStateSource( JetConfig::TripleJets, JETfighterState::Priming, PropulsionLineLocation::StarboardOuter );

    // Auto engagement is disabled
    GearboxSTMManager::UpdateAutomaticEngagement();
    EXPECT_EQ( pC->AutoEngageEnabled(), false );
}


TEST_F( TestGearboxSTMManager, TestThrottleBounce )
{
    // Simple triple jet, centre steering boost
    Mocks().SimpleSystemModelMocksInit( JetConfig::TripleJets, GearboxState::Neutral );

    GearboxSTMManager::ClearSTMs();
    GearboxSTMManager::HandleNewParametersLoaded();

    auto* pPO = dynamic_cast<GearboxDemandSTM*>( GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortOuter, false ) );
    auto* pC = dynamic_cast<AutomaticGearboxDemandSTM*>( GearboxSTMManager::CreateSTM( PropulsionLineLocation::Centre, true ) );
    auto* pSO = dynamic_cast<GearboxDemandSTM*>( GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardOuter, false ) );

    SetupTripleJetCentreAutoEngage( pPO, pC, pSO );

    // Throttle up Normal Jets to the threshold
    SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
                                                  PercentageShortFine::FromConstant( GearboxSTMManagerMocks::AutoDriveThrottleThreshold ),
                                                  PropulsionLineLocation::PortOuter );
    SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
                                                  PercentageShortFine::FromConstant( GearboxSTMManagerMocks::AutoDriveThrottleThreshold ),
                                                  PropulsionLineLocation::StarboardOuter );
    // Lever up Normal Jets to the threshold
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
                                           PercentageBipolarShortish::FromConstant( GearboxSTMManagerMocks::AutoDriveReverseDuctThreshold ),
                                           PropulsionLineLocation::PortOuter );
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
                                           PercentageBipolarShortish::FromConstant( GearboxSTMManagerMocks::AutoDriveReverseDuctThreshold ),
                                           PropulsionLineLocation::StarboardOuter );

    GearboxSTMManager::UpdateAutomaticEngagement();

    // Expire the timeout
    MockSystemTick::Spin( ( GearboxSTMManagerMocks::AutomaticShaftEngagementTimeout * 1000 ) );
    GearboxSTMManager::UpdateAutomaticEngagement();
    // Should be engaging
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingDriveAuto );
    // Engage
    SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::AutoDrive, PropulsionLineLocation::Centre );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::AutoDrive, false, false );
    // Should be engaged and stay that way until something changes
    GearboxSTMManager::UpdateAutomaticEngagement();
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedDriveAuto );
    MockSystemTick::Spin( 1000 );
    GearboxSTMManager::UpdateAutomaticEngagement();
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedDriveAuto );

    // Do it twice...
    for ( int i = 0; i < 2; i++ )
    {
        // Throttle down one Normal Jet to just below threshold
        SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
                                                      PercentageShortFine::FromConstant( GearboxSTMManagerMocks::AutoDriveThrottleThreshold - 2.6 ),
                                                      PropulsionLineLocation::PortOuter );
        GearboxSTMManager::UpdateAutomaticEngagement();
        // Should be disengaging
        EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutralAutoFromDriveAuto );
        MockSystemTick::Spin( ( GearboxSTMManagerMocks::GearChangeWaitTime * 1000 ) / 2 );
        GearboxSTMManager::UpdateAutomaticEngagement();
        // Should still be disengaging
        EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutralAutoFromDriveAuto );

        // Throttle back up
        SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
                                                      PercentageShortFine::FromConstant( GearboxSTMManagerMocks::AutoDriveThrottleThreshold ),
                                                      PropulsionLineLocation::PortOuter );
        GearboxSTMManager::UpdateAutomaticEngagement();
        // Should now be back asking for Drive
        EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingDriveAuto );
        // Match feedback
        SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::AutoDrive, PropulsionLineLocation::Centre );
        GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::AutoDrive, false, false );
        GearboxSTMManager::UpdateAutomaticEngagement();

        EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedDriveAuto );

        // Throttle down one Normal Jet to just below threshold
        SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
                                                      PercentageShortFine::FromConstant( GearboxSTMManagerMocks::AutoDriveThrottleThreshold - 2.6 ),
                                                      PropulsionLineLocation::PortOuter );
        GearboxSTMManager::UpdateAutomaticEngagement();
        // Should be disengaging
        EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutralAutoFromDriveAuto );
        MockSystemTick::Spin( ( GearboxSTMManagerMocks::GearChangeWaitTime * 1000 ) / 2 );
        GearboxSTMManager::UpdateAutomaticEngagement();
        // Should still be disengaging
        EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutralAutoFromDriveAuto );

        // Throttle back up
        SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
                                                      PercentageShortFine::FromConstant( GearboxSTMManagerMocks::AutoDriveThrottleThreshold ),
                                                      PropulsionLineLocation::PortOuter );
        GearboxSTMManager::UpdateAutomaticEngagement();
        // Should now be back asking for Drive
        EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingDriveAuto );
        // Match feedback
        SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::AutoDrive, PropulsionLineLocation::Centre );
        GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::AutoDrive, false, false );
        GearboxSTMManager::UpdateAutomaticEngagement();

        EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedDriveAuto );
    }

    // Now go back to Nauto and check that the Timer resets...
    // Throttle down one Normal Jet to just below threshold
    SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
                                                    PercentageShortFine::FromConstant( GearboxSTMManagerMocks::AutoDriveThrottleThreshold - 2.6 ),
                                                    PropulsionLineLocation::PortOuter );
    GearboxSTMManager::UpdateAutomaticEngagement();
    SetShaftEngagementOutputSource(JetConfig::TripleJets, GearboxState::AutoNeutral, PropulsionLineLocation::Centre);
    GearboxSTMManager::Update(PropulsionLineLocation::Centre, GearboxState::AutoNeutral, false, false);
    GearboxSTMManager::UpdateAutomaticEngagement();

    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedNeutralAuto );

    // Throttle up Normal Jets to the threshold
    SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
                                                  PercentageShortFine::FromConstant( GearboxSTMManagerMocks::AutoDriveThrottleThreshold ),
                                                  PropulsionLineLocation::PortOuter );
    SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
                                                  PercentageShortFine::FromConstant( GearboxSTMManagerMocks::AutoDriveThrottleThreshold ),
                                                  PropulsionLineLocation::StarboardOuter );
    // Lever up Normal Jets to the threshold
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
                                           PercentageBipolarShortish::FromConstant( GearboxSTMManagerMocks::AutoDriveReverseDuctThreshold ),
                                           PropulsionLineLocation::PortOuter );
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
                                           PercentageBipolarShortish::FromConstant( GearboxSTMManagerMocks::AutoDriveReverseDuctThreshold ),
                                           PropulsionLineLocation::StarboardOuter );
    GearboxSTMManager::UpdateAutomaticEngagement();
    // Shouldn't be engaging yet...
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedNeutralAuto );
    // Go half-way to the timeout
    MockSystemTick::Spin( ( GearboxSTMManagerMocks::AutomaticShaftEngagementTimeout * 1000 ) / 2 );
    // Shouldn't be engaging yet...
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedNeutralAuto );
    // Expire the timeout
    MockSystemTick::Spin( ( GearboxSTMManagerMocks::AutomaticShaftEngagementTimeout * 1000 ) / 2 );
    GearboxSTMManager::UpdateAutomaticEngagement();
    // Should be engaging
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingDriveAuto );
    // Engage
    SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::AutoDrive, PropulsionLineLocation::Centre );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::AutoDrive, false, false );
    GearboxSTMManager::UpdateAutomaticEngagement();
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedDriveAuto );
}

TEST_F( TestGearboxSTMManager, TestControlSetTransfer )
{
    // Simple triple jet, centre steering boost
    Mocks().SimpleSystemModelMocksInit( JetConfig::TripleJets, GearboxState::Neutral );

    GearboxSTMManager::ClearSTMs();
    GearboxSTMManager::HandleNewParametersLoaded();

    auto* pPO = dynamic_cast<GearboxDemandSTM*>( GearboxSTMManager::CreateSTM( PropulsionLineLocation::PortOuter, false ) );
    auto* pC = dynamic_cast<AutomaticGearboxDemandSTM*>( GearboxSTMManager::CreateSTM( PropulsionLineLocation::Centre, true ) );
    auto* pSO = dynamic_cast<GearboxDemandSTM*>( GearboxSTMManager::CreateSTM( PropulsionLineLocation::StarboardOuter, false ) );

    SetupTripleJetCentreAutoEngage( pPO, pC, pSO );

    // Transfer to 3A
    SetControlSetInControl( Mocks().pThreeAxisControlSet );
    GearboxSTMManager::UpdateAutomaticEngagement();

    // Should be forcing Neutral on the automatic gearbox
    EXPECT_EQ( pC->AutoEngageEnabled(), false );
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutral );

    // Transfer back to Standard
    SetControlSetInControl( Mocks().pStandardControlSet );

    // Should remain requesting Neutral but auto engage is enabled
    GearboxSTMManager::UpdateAutomaticEngagement();
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutral );
    EXPECT_EQ( pC->AutoEngageEnabled(), true );

    // Engage the auto
    pC->HandleGearboxButtonEvent( ButtonEvent::ShortPress, false );

    // Update STMs with matching feedback state
    GearboxSTMManager::Update( PropulsionLineLocation::PortOuter, GearboxState::Drive, false, false );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::AutoNeutral, false, false );
    GearboxSTMManager::Update( PropulsionLineLocation::StarboardOuter, GearboxState::Drive, false, false );

    //====== Engage to auto drive =======

    // Throttle up Normal Jets to the threshold
    SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
        PercentageShortFine::FromConstant( GearboxSTMManagerMocks::AutoDriveThrottleThreshold ),
        PropulsionLineLocation::PortOuter );
    SetControlResponseLinearThrottleOutputSource( JetConfig::TripleJets,
        PercentageShortFine::FromConstant( GearboxSTMManagerMocks::AutoDriveThrottleThreshold ),
        PropulsionLineLocation::StarboardOuter );

    // Lever up Normal Jets to the threshold
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
        PercentageBipolarShortish::FromConstant( GearboxSTMManagerMocks::AutoDriveReverseDuctThreshold ),
        PropulsionLineLocation::PortOuter );
    SetControlResponseReverseOutputSource( JetConfig::TripleJets,
        PercentageBipolarShortish::FromConstant( GearboxSTMManagerMocks::AutoDriveReverseDuctThreshold ),
        PropulsionLineLocation::StarboardOuter );

    // Update to start the timer
    GearboxSTMManager::UpdateAutomaticEngagement();

    MockSystemTick::Spin( ( GearboxSTMManagerMocks::AutomaticShaftEngagementTimeout * 1000 ) );
    GearboxSTMManager::UpdateAutomaticEngagement();

    // Engage
    SetShaftEngagementOutputSource( JetConfig::TripleJets, GearboxState::AutoDrive, PropulsionLineLocation::Centre );
    GearboxSTMManager::Update( PropulsionLineLocation::Centre, GearboxState::AutoDrive, false, false );

    // Should be engaged
    GearboxSTMManager::UpdateAutomaticEngagement();
    EXPECT_EQ( pC->GetState(), AutoSTMState::AchievedDriveAuto );

    // Transfer to 3A
    SetControlSetInControl( Mocks().pThreeAxisControlSet );

    GearboxSTMManager::UpdateAutomaticEngagement();

    // Should be forcing Neutral and auto engage disabled
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutral );
    EXPECT_EQ( pC->AutoEngageEnabled(), false );

    // Transfer to back to Standard
    SetControlSetInControl( Mocks().pStandardControlSet );

    GearboxSTMManager::UpdateAutomaticEngagement();

    // Engage the auto
    pC->HandleGearboxButtonEvent( ButtonEvent::ShortPress, false );

    GearboxSTMManager::UpdateAutomaticEngagement();

    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutralAuto );

    // Now cheat our operating position to aft facing
    Mocks().pStandardControlSet->ParentOperatingPosition()->SetIsAftFacing( true );

    GearboxSTMManager::UpdateAutomaticEngagement();

    // Control Set should now be considered unavailable and therefore forcing Neutral
    EXPECT_EQ( pC->GetState(), AutoSTMState::RequestingNeutral );
    EXPECT_EQ( pC->AutoEngageEnabled(), false );
}
