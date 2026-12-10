/// Test the Gearbox Manager
///

// Includes
#include "gtest/gtest.h"

#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/PropulsionLine/JetSteering.h"
#include "AVX3SystemModel/Layout/PropulsionLine/ElectricMachineInterface.h"
#include "AVX3SystemModel/Layout/Source/Source.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"
#include "Dummies/MockShaftBrakeManager.h"
#include "Dummies/GearboxManagerTestHelper.h"
#include "Dummies/MockPropulsionControlParameters.h"
#include "Dummies/MockHybridOutputController.h"

#include "GearboxManager.h"
#include "PropulsionControlParameters.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Math;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace AVX3;


class TestGearboxManager : public testing::Test
{
public:
    TestGearboxManager()
    {
        _psourceHeap = new HamJet::RTE::Memory::Heap( _sourceMemory, _RequiredSizeOfSourceHeap );
        JetSteering.AddLinearJetFeedbackSources( *_psourceHeap );
        ElectricMachineInterface.AddElectricMachineSources( *_psourceHeap );
        MockShaftBrakeManager::ShiftInhibit = false;
    }

    ~TestGearboxManager()
    {
        MockShaftBrakeManager::ShiftInhibit = false;
    }

    GearboxManagerTestHelper GearboxManagerHelper;

    JetSteering JetSteering;
    ElectricMachineInterface ElectricMachineInterface;

    static const uint32_t _RequiredSizeOfSourceHeap = JetSteering::SizeOfAllOptionalSources +
                                                      ElectricMachineInterface::SizeOfElectricMachineSources;
    uint8_t _sourceMemory[_RequiredSizeOfSourceHeap];
    HamJet::RTE::Memory::Heap* _psourceHeap;

};


TEST_F( TestGearboxManager, TestInitialise )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::OneSolenoid, GearboxFeedbackType::Simulated );

    // Startup - There is a delay before Neutral is properly established
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Unknown );
    GearboxManagerHelper.Wait( 1500 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );

    // Trigger a N->D
    GearboxManagerHelper.SetState( GearboxState::Drive );

    // We should still be in N for 1000ms
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    GearboxManagerHelper.Wait( 990 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    // You may think this should be Wait( 20 ) but the GearboxManagerTestHelper only
    // calls GearboxManager::UpdateHardware() every 100 ms and we can't guarantee
    // that we started on a mod 100 tick. And this is the same as the real system behaves.
    GearboxManagerHelper.Wait( 100 );
    // And finally, N-D should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
}


TEST_F( TestGearboxManager, TestNotFitted )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::NotFitted, GearboxFeedbackType::NotFitted );

    EXPECT_EQ( GearboxManager::Gear(), GearboxState::NotFitted );
    GearboxManagerHelper.Wait( 1500 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::NotFitted );

    // Trigger a N->D (should never happen ... but we don't want to fault)
    GearboxManagerHelper.SetState( GearboxState::Drive );

    EXPECT_EQ( GearboxManager::MaximumSafeThrottle(), LinearThrottle{ Convert::IntegerTo<HamJet::Types::HJTypes::PercentageUnipolar>( 100 ) } );
    EXPECT_EQ( GearboxManager::ShiftInhibited( GearboxState::Drive ), true );
}

/// Tests the Basic N->D, D->N, N->B and B->N transitions for a 1 Solenoid GB with Simulated Feedback
TEST_F( TestGearboxManager, Test1SimN_D_N_B_N )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::OneSolenoid, GearboxFeedbackType::Simulated );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // Startup - There is a delay before Neutral is properly established
    GearboxManagerHelper.Wait( 1500 );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());


    // *** Trigger a N->D ***
    GearboxManagerHelper.SetState( GearboxState::Drive );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());

    // We should still be reporting 'N' for 1000ms
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());
    GearboxManagerHelper.Wait( 990 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());
    GearboxManagerHelper.Wait( 120 );

    // And finally, N-D should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());


    // *** Trigger a D->N ***
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // We should still be in D for 1000ms
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
    GearboxManagerHelper.Wait( 990 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
    GearboxManagerHelper.Wait( 120 );

    // And finally, D-N should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());


    // *** Trigger a N->B ***
    GearboxManagerHelper.SetState( GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // We remain in N - there is no Backflush!
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
    GearboxManagerHelper.Wait( 990 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
    GearboxManagerHelper.Wait( 120 );

    GearboxManagerHelper.Wait( 990 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
}

/// Tests the Basic N->D, D->N, N->B and B->N transitions for a 2 Solenoid GB with Simulated Feedback
TEST_F( TestGearboxManager, Test2SimN_D_N_B_N )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::Simulated );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // Startup - There is a delay before Neutral is properly established
    GearboxManagerHelper.Wait( 1500 );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());


    // *** Trigger a N->D ***
    GearboxManagerHelper.SetState( GearboxState::Drive );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());

    // We should still be in N for 1000ms
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());
    GearboxManagerHelper.Wait( 990 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());
    GearboxManagerHelper.Wait( 120 );

    // And finally, N-D should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());


    // *** Trigger a D->N ***
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // We should still be in D for 1000ms
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
    GearboxManagerHelper.Wait( 990 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
    GearboxManagerHelper.Wait( 120 );

    // And finally, D-N should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());


    // *** Trigger a N->B ***
    GearboxManagerHelper.SetState( GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());

    // We should still be in N for 1000ms
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());
    GearboxManagerHelper.Wait( 990 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());
    GearboxManagerHelper.Wait( 120 );

    // And finally, N-B should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());


    // *** Trigger a B->N ***
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // We should still be in B for 1000ms
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
    GearboxManagerHelper.Wait( 990 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
    GearboxManagerHelper.Wait( 120 );

    // And finally, B-N should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
}

/// Tests the Basic N->D, D->N, N->B and B->N transitions for a 3 Solenoid GB with Simulated Feedback
TEST_F( TestGearboxManager, Test3SimN_D_N_B_N )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::ThreeSolenoid, GearboxFeedbackType::Simulated );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // Startup - There is a delay before Neutral is properly established
    GearboxManagerHelper.Wait( 1500 );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());


    // *** Trigger a N->D ***
    GearboxManagerHelper.SetState( GearboxState::Drive );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());

    // We should still be in N for 1000ms
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());
    GearboxManagerHelper.Wait( 990 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());
    GearboxManagerHelper.Wait( 120 );

    // And finally, N-D should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());


    // *** Trigger a D->N ***
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());

    // We should still be in D for 1000ms
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
    GearboxManagerHelper.Wait( 990 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
    GearboxManagerHelper.Wait( 120 );

    // And finally, D-N should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());


    // *** Trigger a N->B ***
    GearboxManagerHelper.SetState( GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());

    // We should still be in N for 1000ms
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());
    GearboxManagerHelper.Wait( 990 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());
    GearboxManagerHelper.Wait( 120 );

    // And finally, N-B should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());


    // *** Trigger a B->N ***
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());

    // We should still be in B for 1000ms
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
    GearboxManagerHelper.Wait( 990 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
    GearboxManagerHelper.Wait( 120 );

    // And finally, B-N should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
}

/// Tests the Basic N->D, D->N, N->B and B->N transitions for a 1 Solenoid GB with 1 Feedback
TEST_F( TestGearboxManager, Test11N_D_N_B_N )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::OneSolenoid, GearboxFeedbackType::OneSignal );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // Startup - There is a delay before Neutral is properly established
    GearboxManagerHelper.Wait( 1500 );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());


    // *** Trigger a N->D ***
    GearboxManagerHelper.SetState( GearboxState::Drive );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());

    // We should still be reporting 'N'
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());

    GearboxManagerHelper.SetFeedback( GearboxState::Drive );
    GearboxManagerHelper.Wait( 200 );
    // And finally, N-D should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());


    // *** Trigger a D->N ***
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // We should still be in D
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
    GearboxManagerHelper.Wait( 200 );
    // And finally, D-N should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());


    // *** Trigger a N->B ***
    GearboxManagerHelper.SetState( GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // We remain in N - there is no Backflush!
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
    GearboxManagerHelper.Wait( 3000 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
}

/// Tests the Basic N->D, D->N, N->B and B->N transitions for a 2 Solenoid GB with 1 Feedback
TEST_F( TestGearboxManager, Test21N_D_N_B_N )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::OneSignal );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // Startup - There is a delay before Neutral is properly established
    GearboxManagerHelper.Wait( 1500 );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());


    // *** Trigger a N->D ***
    GearboxManagerHelper.SetState( GearboxState::Drive );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());

    // We should still be in N
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());

    GearboxManagerHelper.SetFeedback( GearboxState::Drive );
    GearboxManagerHelper.Wait( 200 );
    // And finally, N-D should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());


    // *** Trigger a D->N ***
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // We should still be reporting 'D'
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
    GearboxManagerHelper.Wait( 200 );
    // And finally, D-N should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());


    // *** Trigger a N->B ***
    GearboxManagerHelper.SetState( GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());

    // We should still be reporting 'N'
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());

    GearboxManagerHelper.SetFeedback( GearboxState::Backflush );
    GearboxManagerHelper.Wait( 200 );
    // And finally, N-B should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());


    // *** Trigger a B->N ***
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // We should still be reporting 'B'
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
    GearboxManagerHelper.Wait( 200 );
    // And finally, B-N should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
}

/// Tests the Basic N->D, D->N, N->B and B->N transitions for a 3 Solenoid GB with Simulated Feedback
TEST_F( TestGearboxManager, Test31N_D_N_B_N )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::ThreeSolenoid, GearboxFeedbackType::OneSignal );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // Startup - There is a delay before Neutral is properly established
    GearboxManagerHelper.Wait( 1500 );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());


    // *** Trigger a N->D ***
    GearboxManagerHelper.SetState( GearboxState::Drive );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());

    // We should still be reporting 'N'
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());

    GearboxManagerHelper.SetFeedback( GearboxState::Drive );
    GearboxManagerHelper.Wait( 200 );
    // And finally, N-D should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());


    // *** Trigger a D->N ***
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());

    // We should still be reporting 'D'
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());

    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
    GearboxManagerHelper.Wait( 200 );
    // And finally, D-N should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());


    // *** Trigger a N->B ***
    GearboxManagerHelper.SetState( GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());

    // We should still be reporting 'N'
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());

    GearboxManagerHelper.SetFeedback( GearboxState::Backflush );
    GearboxManagerHelper.Wait( 200 );
    // And finally, N-B should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());


    // *** Trigger a B->N ***
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());

    // We should still be reporting 'B'
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());

    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
    GearboxManagerHelper.Wait( 200 );
    // And finally, B-N should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
}

/// Tests the Basic N->D, D->N, N->B and B->N transitions for a 1 Solenoid GB with 2 Feedback
TEST_F( TestGearboxManager, Test12N_D_N_B_N )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::OneSolenoid, GearboxFeedbackType::TwoSignal );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // Startup - There is a delay before Neutral is properly established
    GearboxManagerHelper.Wait( 1500 );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());


    // *** Trigger a N->D ***
    GearboxManagerHelper.SetState( GearboxState::Drive );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());

    // We should still be reporting 'N'
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());

    GearboxManagerHelper.SetFeedback( GearboxState::Drive );
    GearboxManagerHelper.Wait( 200 );
    // And finally, N-D should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());


    // *** Trigger a D->N ***
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // We should still be in D
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
    GearboxManagerHelper.Wait( 200 );
    // And finally, D-N should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());


    // *** Trigger a N->B ***
    GearboxManagerHelper.SetState( GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // We remain in N - there is no Backflush!
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
    GearboxManagerHelper.Wait( 3000 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
}

/// Tests the Basic N->D, D->N, N->B and B->N transitions for a 2 Solenoid GB with 2 Feedback
TEST_F( TestGearboxManager, Test22N_D_N_B_N )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::TwoSignal );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // Startup - There is a delay before Neutral is properly established
    GearboxManagerHelper.Wait( 1500 );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());


    // *** Trigger a N->D ***
    GearboxManagerHelper.SetState( GearboxState::Drive );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());

    // We should still be reporting 'N'
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());

    GearboxManagerHelper.SetFeedback( GearboxState::Drive );
    GearboxManagerHelper.Wait( 200 );
    // And finally, N-D should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());


    // *** Trigger a D->N ***
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // We should still be in D
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
    GearboxManagerHelper.Wait( 200 );
    // And finally, D-N should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());


    // *** Trigger a N->B ***
    GearboxManagerHelper.SetState( GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());

    // We should still be reporting 'N'
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());

    GearboxManagerHelper.SetFeedback( GearboxState::Backflush );
    GearboxManagerHelper.Wait( 200 );
    // And finally, N-B should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());


    // *** Trigger a B->N ***
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // We should still be in B
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
    GearboxManagerHelper.Wait( 200 );
    // And finally, B-N should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
}

/// Tests the Basic N->D, D->N, N->B and B->N transitions for a 3 Solenoid GB with 2 Feedback
TEST_F( TestGearboxManager, Test32N_D_N_B_N )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::ThreeSolenoid, GearboxFeedbackType::TwoSignal );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // Startup - There is a delay before Neutral is properly established
    GearboxManagerHelper.Wait( 1500 );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());


    // *** Trigger a N->D ***
    GearboxManagerHelper.SetState( GearboxState::Drive );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());

    // We should still be reporting 'N'
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());

    GearboxManagerHelper.SetFeedback( GearboxState::Drive );
    GearboxManagerHelper.Wait( 200 );
    // And finally, N-D should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());


    // *** Trigger a D->N ***
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());

    // We should still be in D
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());

    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
    GearboxManagerHelper.Wait( 200 );
    // And finally, D-N should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());


    // *** Trigger a N->B ***
    GearboxManagerHelper.SetState( GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());

    // We should still be in N
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());

    GearboxManagerHelper.SetFeedback( GearboxState::Backflush );
    GearboxManagerHelper.Wait( 200 );
    // And finally, N-B should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());


    // *** Trigger a B->N ***
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());

    // We should still be in B
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());

    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
    GearboxManagerHelper.Wait( 200 );
    // And finally, B-N should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
}

/// Tests the Backflush time exceeded and Backflush Kick-out behaviour
TEST_F( TestGearboxManager, TestBackflushKickout )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::Simulated );

    // Startup - There is a delay before Neutral is properly established
    GearboxManagerHelper.Wait( 1500 );


    // *** Trigger a N->B ***
    GearboxManagerHelper.SetState( GearboxState::Backflush );

    // We should still be in N for 1000ms
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    GearboxManagerHelper.Wait( 990 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    GearboxManagerHelper.Wait( 120 );

    // And finally, N-B should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );

    // Should be allowed 30s in Backflush, before InBackflushAndTimeExceeded() goes true
    EXPECT_EQ( GearboxManager::InBackflushAndTimeExceeded(), false );
    GearboxManagerHelper.Wait(29800);
    EXPECT_EQ( GearboxManager::InBackflushAndTimeExceeded(), false );
    GearboxManagerHelper.Wait(200);
    EXPECT_EQ( GearboxManager::InBackflushAndTimeExceeded(), true );

    // Should stay in Backflush for a further 10s before automatically dropping out
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    GearboxManagerHelper.Wait(9500);
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    // This will cause DisengagingBackflush state
    GearboxManagerHelper.Wait(1000);
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    GearboxManagerHelper.Wait(1000);
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );

}


/// Tests MaximumSafeThrottle behaviour
TEST_F( TestGearboxManager, MaximumSafeThrottle )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::Simulated );

    // Startup in Unknown ... but we should have 1 second before Neutral is properly established
    // During this time, the MaximumSafeThrottle should be 100%
    EXPECT_EQ( GearboxManager::MaximumSafeThrottle().Value, Convert::IntegerTo<PercentageUnipolar>( 100 ) );
    GearboxManagerHelper.Wait(1100);
    // Should be in Neutral by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_EQ( GearboxManager::MaximumSafeThrottle().Value, Convert::IntegerTo<PercentageUnipolar>(100) );


    // *** Trigger a N->D ***
    GearboxManagerHelper.SetState( GearboxState::Drive );

    EXPECT_EQ( GearboxManager::MaximumSafeThrottle().Value, MockParameters::ThrottleOutputEngageLimitParam - 1 );
    GearboxManagerHelper.Wait(900);
    EXPECT_EQ( GearboxManager::MaximumSafeThrottle().Value, MockParameters::ThrottleOutputEngageLimitParam - 1 );
    GearboxManagerHelper.Wait(200);
    // Should be in Drive by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_EQ( GearboxManager::MaximumSafeThrottle().Value, Convert::IntegerTo<PercentageUnipolar>(100) );


    // *** Trigger a D->N ***
    GearboxManagerHelper.SetState( GearboxState::Neutral );

    EXPECT_EQ( GearboxManager::MaximumSafeThrottle().Value, MockParameters::ThrottleOutputDisengageLimitParam - 1 );
    GearboxManagerHelper.Wait(900);
    EXPECT_EQ( GearboxManager::MaximumSafeThrottle().Value, MockParameters::ThrottleOutputDisengageLimitParam - 1 );
    GearboxManagerHelper.Wait(200);
    // Should be in Neutral by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_EQ( GearboxManager::MaximumSafeThrottle().Value, Convert::IntegerTo<PercentageUnipolar>(100) );


    // *** Trigger a N->B ***
    GearboxManagerHelper.SetState( GearboxState::Backflush );

    EXPECT_EQ( GearboxManager::MaximumSafeThrottle().Value, MockParameters::ThrottleOutputEngageLimitParam - 1 );
    GearboxManagerHelper.Wait(900);
    EXPECT_EQ( GearboxManager::MaximumSafeThrottle().Value, MockParameters::ThrottleOutputEngageLimitParam - 1 );
    GearboxManagerHelper.Wait(200);
    // Should be in Backflush by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    EXPECT_EQ( GearboxManager::MaximumSafeThrottle().Value, Convert::IntegerTo<PercentageUnipolar>( 100 ) );


    // *** Trigger a B->N ***
    GearboxManagerHelper.SetState( GearboxState::Neutral );

    EXPECT_EQ( GearboxManager::MaximumSafeThrottle().Value, MockParameters::ThrottleOutputDisengageLimitParam - 1 );
    GearboxManagerHelper.Wait(900);
    EXPECT_EQ( GearboxManager::MaximumSafeThrottle().Value, MockParameters::ThrottleOutputDisengageLimitParam - 1 );
    GearboxManagerHelper.Wait(200);
    // Should be in Neutral by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_EQ( GearboxManager::MaximumSafeThrottle().Value, Convert::IntegerTo<PercentageUnipolar>(100) );
}

/// Tests ShiftInhibit behaviour
TEST_F( TestGearboxManager, ShiftInhibit )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::OneSolenoid, GearboxFeedbackType::Simulated );

    // Startup ... but we have 1 second delay before Neutral is properly established
    GearboxManagerHelper.Wait(1100);
    // Should be in Neutral by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );


    // *** Throttle high enough to inhibit engage ***
    GearboxManagerHelper.Throttle = Convert::IntegerTo<PercentageUnipolar>(25);

    EXPECT_FALSE (GearboxManager::CheckThrottleShiftInhibitOk() );
    EXPECT_TRUE( GearboxManager::ShiftInhibited( GearboxState::Drive ) );

    // Trigger a N->D
    GearboxManagerHelper.SetState( GearboxState::Drive );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    GearboxManagerHelper.Wait(1100);
    // Should still be in Neutral
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );


    // *** High throttle, but not inhibited ***
    GearboxManagerHelper.Throttle = PercentageUnipolar( MockParameters::ThrottleOutputEngageLimitParam - 1 );

    // Trigger a N->D
    GearboxManagerHelper.SetState( GearboxState::Drive );
    GearboxManagerHelper.Wait(1100);
    // Should be in drive by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );


    // *** Throttle high enough to inhibit disengage ***
    GearboxManagerHelper.Throttle = Convert::IntegerTo<PercentageUnipolar>(35);

    EXPECT_FALSE(GearboxManager::CheckThrottleShiftInhibitOk());
    EXPECT_TRUE(GearboxManager::ShiftInhibited( GearboxState::Neutral ));

    // Trigger a D->N
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    GearboxManagerHelper.Wait(1100);
    // Should still be in Drive
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );

    // ** High throttle, but not inhibited ***
    GearboxManagerHelper.Throttle = PercentageUnipolar( MockParameters::ThrottleOutputDisengageLimitParam - 1 );

    // Trigger a N->D
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    GearboxManagerHelper.Wait(1100);
    // Should be in drive by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );

    // Tests with Interlocks Overridden

    GearboxManagerHelper.ResetTest( GearboxOutputType::OneSolenoid, GearboxFeedbackType::Simulated );
    // Startup ... but we have 1 second delay before Neutral is properly established
    GearboxManagerHelper.Wait( 1100 );
    // Should be in Neutral by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    // Override Interlocks
    MockHAL::InputPins[GearboxManagerTestHelper::InputOVERRIDE] = true;

    // *** Throttle high enough to inhibit engage ***
    GearboxManagerHelper.Throttle = Convert::IntegerTo<PercentageUnipolar>( 25 );
    // Shouldn't be Inhibited due to Override
    EXPECT_FALSE( GearboxManager::ShiftInhibited( GearboxState::Drive ) );

    // Trigger a N->D
    GearboxManagerHelper.SetState( GearboxState::Drive );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    GearboxManagerHelper.Wait( 1100 );
    // Should be in Drive
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );

    // *** Throttle high enough to inhibit disengage ***
    GearboxManagerHelper.Throttle = Convert::IntegerTo<PercentageUnipolar>( 35 );
    // Shouldn't be Inhibited due to Override
    EXPECT_FALSE( GearboxManager::ShiftInhibited( GearboxState::Neutral ) );

    // Trigger a D->N
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    GearboxManagerHelper.Wait( 1100 );
    // Should be in Neutral
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
}

TEST_F( TestGearboxManager, ShaftBrakeShiftInhibit )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::OneSolenoid, GearboxFeedbackType::Simulated );

    // Startup ... but we have 1 second delay before Neutral is properly established
    GearboxManagerHelper.Wait( 1100 );
    // Should be in Neutral by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );

    // Set Shaft Brake Shift Inhibit:
    MockShaftBrakeManager::ShiftInhibit = true;

    EXPECT_TRUE( GearboxManager::ShiftInhibited( GearboxState::Drive ) );

    // Trigger a N->D
    GearboxManagerHelper.SetState( GearboxState::Drive );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    GearboxManagerHelper.Wait( 1100 );
    // Should still be in Neutral
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );

    // Clear Shaft Brake Shift Inhibit:
    MockShaftBrakeManager::ShiftInhibit = false;

    // Trigger a N->D
    GearboxManagerHelper.SetState( GearboxState::Drive );
    GearboxManagerHelper.Wait( 1100 );
    // Should be in drive by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );

    // Retest with Interlocks Overridden

    GearboxManagerHelper.ResetTest( GearboxOutputType::OneSolenoid, GearboxFeedbackType::Simulated );
    // Startup ... but we have 1 second delay before Neutral is properly established
    GearboxManagerHelper.Wait( 1100 );
    // Should be in Neutral by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    // Override Interlocks
    MockHAL::InputPins[GearboxManagerTestHelper::InputOVERRIDE] = true;

    // Set Shaft Brake Shift Inhibit:
    MockShaftBrakeManager::ShiftInhibit = true;
    // Shouldn't be Inhibited due to Override
    EXPECT_FALSE( GearboxManager::ShiftInhibited( GearboxState::Drive ) );

    // Trigger a N->D
    GearboxManagerHelper.SetState( GearboxState::Drive );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    GearboxManagerHelper.Wait( 1100 );
    // Should be in Drive
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );

    // Trigger a D->N
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    GearboxManagerHelper.Wait( 1100 );
    // Should be in Neutral
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
}

/// Tests B->D and D->B behaviour
/// The gearbox must transition through Neutral
///
TEST_F( TestGearboxManager, DriveToBackflush )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::ThreeSolenoid, GearboxFeedbackType::Simulated );

    // Startup ... but we have 1 second delay before Neutral is properly established
    GearboxManagerHelper.Wait(1100);
    // Should be in Neutral by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());

    // Trigger a N->D
    GearboxManagerHelper.SetState( GearboxState::Drive );
    GearboxManagerHelper.Wait(1100);
    // Should in Drive by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());

    // *** Trigger a D->B ***
    GearboxManagerHelper.SetState( GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    GearboxManagerHelper.Wait(990);
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    GearboxManagerHelper.Wait( 120 );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );

    // We have to repeat the Backflush demand to finish the state transitions
    GearboxManagerHelper.SetState( GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    GearboxManagerHelper.Wait(990);
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    GearboxManagerHelper.Wait( 120 );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );


    // Phew - we're finally in backflush - let try the other way
    // *** Trigger a B->D ***
    GearboxManagerHelper.SetState( GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    GearboxManagerHelper.Wait(990);
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    GearboxManagerHelper.Wait( 120 );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );

    // We have to repeat the Drive demand to finish the state transitions
    GearboxManagerHelper.SetState( GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    GearboxManagerHelper.Wait(990);
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    GearboxManagerHelper.Wait( 120 );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
}

/// Tests State-Machine Startup when in gear
///
TEST_F( TestGearboxManager, StartupInGear )
{
    // Test Restart when In Drive
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::TwoSignal );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
    GearboxManagerHelper.SetFeedback( GearboxState::Drive );
    GearboxManagerHelper.Wait(200);

    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());


    // *** Test Restart when In Backflush ***
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::TwoSignal );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
    GearboxManagerHelper.SetFeedback( GearboxState::Backflush );
    GearboxManagerHelper.Wait(200);

    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());


    // *** Test Restart when In Neutral ***
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::TwoSignal );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
    GearboxManagerHelper.Wait(200);

    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());


    // *** Test Restart with high Throttle and simulated feedback ***
    GearboxManagerHelper.ResetTest( GearboxOutputType::ThreeSolenoid, GearboxFeedbackType::Simulated );
    GearboxManagerHelper.Throttle = Convert::IntegerTo<PercentageUnipolar>( 80 );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());
    GearboxManagerHelper.Wait(200);

    // Should stay in Unknown indefinitely, until throttle is dropped
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Unknown );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    GearboxManagerHelper.Wait(3000);

    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Unknown );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNothing());

    // drop the throttle, and expect we go to Neutral
    GearboxManagerHelper.Throttle = Convert::IntegerTo<PercentageUnipolar>( 5 );
    GearboxManagerHelper.Wait(200);

    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    // and now we should be driving the Neutral Solenoid
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
}


/// Tests ShiftInhibit behaviour
TEST_F( TestGearboxManager, ShiftInhibitHybrid )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::OneSolenoid, GearboxFeedbackType::Simulated );
    HamJet::Models::SystemModels::AVX3::SourceEvents latchedSourceUpdatedEvent{ true, false, false, false, false, false };

    // Startup ... but we have 1 second delay before Neutral is properly established
    GearboxManagerHelper.Wait(1100);
    // Should be in Neutral by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );

    // Allow gear shifts at speed
    MockHybridOutputController::AllowGearShiftAtSpeed = true;
    MockParameters::HighSpeedThrottleEngageToleranceParam = Convert::IntegerTo<RPM>( 200 );
    MockParameters::GearboxDriveRatioParam = Convert::FloatTo<RatioHigh>( 0.5 );
    const auto transferShaftSpeed = Convert::ConstantTo<RPM>( 1000 );
    const auto transferShaftSpeedBipolar = Convert::ConstantTo<RPMBipolar>( 1000 );

    // *** Throttle high enough to enable the standard engage inhibit ***
    GearboxManagerHelper.Throttle = HamJet::RTE::Math::Max( MockParameters::ThrottleOutputEngageLimitParam,
                                                            MockParameters::ThrottleOutputDisengageLimitParam ) +
                                    PercentageUnipolar::FromConstant( 0.05 );
    static_cast<AutoSource<RPM>&>( JetSteering.ShaftSpeed() ).Update( transferShaftSpeed, 1, latchedSourceUpdatedEvent );
    static_cast<GroupedAutoSource<RPMBipolar>&>( ElectricMachineInterface.RPMFeedback() ).Update( transferShaftSpeedBipolar, 0, latchedSourceUpdatedEvent );
    GearboxManager::HandleJetControlSteeringFeedbackUpdated( JetSteering, latchedSourceUpdatedEvent );
    GearboxManager::HandleElectricMachineFeedbackUpdated( ElectricMachineInterface, latchedSourceUpdatedEvent );


    // *** Set Engine RPM to zero and shaft speed to 1000 ***
    GearboxManagerHelper.SetEngineRPM( Zero<RPM> );

    // Shifts to Drive should be inhibited
    auto toState = GearboxState::Drive;
    EXPECT_FALSE( GearboxManager::CheckThrottleShiftInhibitOk() );
    EXPECT_FALSE( GearboxManager::CheckShaftSpeedMatchShiftInhibitOk(toState) );
    EXPECT_TRUE( GearboxManager::ShiftInhibited(toState) );

    // Trigger a N->D
    GearboxManagerHelper.SetState( GearboxState::Drive );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    GearboxManagerHelper.Wait(1100);
    // Should still be in Neutral
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );



    // *** Set Engine RPM to 1000 + tolerance + 1 and shaft speed to 1000 ***
    GearboxManagerHelper.SetEngineRPM( transferShaftSpeed + MockParameters::HighSpeedThrottleEngageToleranceParam + 1, MockParameters::GearboxDriveRatioParam );

    // Shifts to Drive should again be inhibited
    toState = GearboxState::Drive;
    EXPECT_FALSE( GearboxManager::CheckThrottleShiftInhibitOk() );
    EXPECT_FALSE( GearboxManager::CheckShaftSpeedMatchShiftInhibitOk(toState) );
    EXPECT_TRUE( GearboxManager::ShiftInhibited(toState) );

    // Trigger a N->D
    GearboxManagerHelper.SetState( GearboxState::Drive );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    GearboxManagerHelper.Wait(1100);
    // Should still be in Neutral
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );



    // *** Set Engine RPM to the match RPM + tolerance - 1 ***
    GearboxManagerHelper.SetEngineRPM( transferShaftSpeed + MockParameters::HighSpeedThrottleEngageToleranceParam - 1, MockParameters::GearboxDriveRatioParam );

    // Shifts to Drive should now NOT be inhibited
    toState = GearboxState::Drive;
    EXPECT_FALSE( GearboxManager::CheckThrottleShiftInhibitOk() );
    EXPECT_TRUE( GearboxManager::CheckShaftSpeedMatchShiftInhibitOk(toState) );
    EXPECT_FALSE( GearboxManager::ShiftInhibited(toState) );

    // Trigger a N->D
    GearboxManagerHelper.SetState( GearboxState::Drive );
    GearboxManagerHelper.Wait(1100);
    // Should be in drive by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );



    // *** Set Engine RPM to shaft speed (taking GB into account) ***
    GearboxManagerHelper.SetEngineRPM( transferShaftSpeed, MockParameters::GearboxDriveRatioParam );

    // Shifts to Neutral should NOT be inhibited
    toState = GearboxState::Drive;
    EXPECT_FALSE( GearboxManager::CheckThrottleShiftInhibitOk() );
    EXPECT_TRUE( GearboxManager::CheckShaftSpeedMatchShiftInhibitOk(toState) );
    EXPECT_FALSE( GearboxManager::ShiftInhibited(toState) );

    // Trigger a D->N
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    GearboxManagerHelper.Wait(1100);
    // Should be in neutral by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );



    // *** Set Engine RPM to the match RPM + tolerance - 1, but set the EM to spin in the opposite direction ***
    GearboxManagerHelper.SetEngineRPM( transferShaftSpeed + MockParameters::HighSpeedThrottleEngageToleranceParam - 1, MockParameters::GearboxDriveRatioParam );
    static_cast<GroupedAutoSource<RPMBipolar>&>( ElectricMachineInterface.RPMFeedback() ).Update( -1*transferShaftSpeedBipolar, 0, latchedSourceUpdatedEvent );
    GearboxManager::HandleElectricMachineFeedbackUpdated( ElectricMachineInterface, latchedSourceUpdatedEvent );

    // Shifts to Drive should be inhibited
    toState = GearboxState::Drive;
    EXPECT_FALSE( GearboxManager::CheckThrottleShiftInhibitOk() );
    EXPECT_FALSE( GearboxManager::CheckShaftSpeedMatchShiftInhibitOk(toState) );
    EXPECT_TRUE( GearboxManager::ShiftInhibited(toState) );

    // Trigger a N->D
    GearboxManagerHelper.SetState( GearboxState::Drive );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    GearboxManagerHelper.Wait(1100);
    // Should still be in Neutral
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
}

/// Tests the Gearbox Feedback fault sets and clears as expected
TEST_F( TestGearboxManager, TestGearboxFeedbackFaultTwoFeedback )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::TwoSignal );

    EXPECT_TRUE( GearboxManagerHelper.OutputIsNothing() );

    // Startup - There is a delay before Neutral is properly established
    GearboxManagerHelper.Wait( 1500 );

    EXPECT_TRUE( GearboxManagerHelper.OutputIsNothing() );

    EXPECT_FALSE( GearboxManager::GearboxFeedbackHasFault() );

    // *** Now fail to read the Drive Feedback ***
    // We expect no fault for 31 ticks (3.1s), then a fault
    MockHAL::FailGPIORead[GearboxManagerTestHelper::InputGB_DRV_FB] = true;


    for ( uint32_t i = 0; i < 31; i++ )
    {
        GearboxManagerHelper.Wait( 100 );
        EXPECT_FALSE( GearboxManager::GearboxFeedbackHasFault() );
    }

    GearboxManagerHelper.Wait( 100 );
    EXPECT_TRUE( GearboxManager::GearboxFeedbackHasFault() );

    // *** Now stop failing to read the Drive Feedback ***
    // It will take 6.4 s to clear
    MockHAL::FailGPIORead[GearboxManagerTestHelper::InputGB_DRV_FB] = false;
    for ( uint32_t i = 0; i < 63; i++ )
    {
        GearboxManagerHelper.Wait( 100 );
        EXPECT_TRUE( GearboxManager::GearboxFeedbackHasFault() );
    }
    GearboxManagerHelper.Wait( 100 );
    EXPECT_FALSE( GearboxManager::GearboxFeedbackHasFault() );

    // *** Now fail to read the Backflush Feedback ***
    // We expect no fault for 31 ticks (3.1s), then a fault
    MockHAL::FailGPIORead[GearboxManagerTestHelper::InputGB_BACK_FB] = true;


    for ( uint32_t i = 0; i < 31; i++ )
    {
        GearboxManagerHelper.Wait( 100 );
        EXPECT_FALSE( GearboxManager::GearboxFeedbackHasFault() );
    }

    GearboxManagerHelper.Wait( 100 );
    EXPECT_TRUE( GearboxManager::GearboxFeedbackHasFault() );

    // *** Now stop failing to read the Drive Feedback ***
    // It will take 6.4 s to clear
    MockHAL::FailGPIORead[GearboxManagerTestHelper::InputGB_BACK_FB] = false;
    for ( uint32_t i = 0; i < 63; i++ )
    {
        GearboxManagerHelper.Wait( 100 );
        EXPECT_TRUE( GearboxManager::GearboxFeedbackHasFault() );
    }
    GearboxManagerHelper.Wait( 100 );
    EXPECT_FALSE( GearboxManager::GearboxFeedbackHasFault() );

    // Trigger a N->D
    GearboxManagerHelper.SetState( GearboxState::Drive );
    GearboxManagerHelper.SetFeedback( GearboxState::Drive );
    GearboxManagerHelper.Wait( 200 );
    // Should be in drive by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );

    // Now repeat the same tests while in Drive...

    EXPECT_FALSE( GearboxManager::GearboxFeedbackHasFault() );

    // *** Now fail to read the Drive Feedback ***
    // We expect no fault for 31 ticks (3.1s), then a fault
    MockHAL::FailGPIORead[GearboxManagerTestHelper::InputGB_DRV_FB] = true;


    for ( uint32_t i = 0; i < 31; i++ )
    {
        GearboxManagerHelper.Wait( 100 );
        EXPECT_FALSE( GearboxManager::GearboxFeedbackHasFault() );
    }

    GearboxManagerHelper.Wait( 100 );
    EXPECT_TRUE( GearboxManager::GearboxFeedbackHasFault() );

    // *** Now stop failing to read the Drive Feedback ***
    // It will take 6.4 s to clear
    MockHAL::FailGPIORead[GearboxManagerTestHelper::InputGB_DRV_FB] = false;
    for ( uint32_t i = 0; i < 63; i++ )
    {
        GearboxManagerHelper.Wait( 100 );
        EXPECT_TRUE( GearboxManager::GearboxFeedbackHasFault() );
    }
    GearboxManagerHelper.Wait( 100 );
    EXPECT_FALSE( GearboxManager::GearboxFeedbackHasFault() );

    // *** Now fail to read the Backflush Feedback ***
    // We expect no fault for 31 ticks (3.1s), then a fault
    MockHAL::FailGPIORead[GearboxManagerTestHelper::InputGB_BACK_FB] = true;


    for ( uint32_t i = 0; i < 31; i++ )
    {
        GearboxManagerHelper.Wait( 100 );
        EXPECT_FALSE( GearboxManager::GearboxFeedbackHasFault() );
    }

    GearboxManagerHelper.Wait( 100 );
    EXPECT_TRUE( GearboxManager::GearboxFeedbackHasFault() );

    // *** Now stop failing to read the Drive Feedback ***
    // It will take 6.4 s to clear
    MockHAL::FailGPIORead[GearboxManagerTestHelper::InputGB_BACK_FB] = false;
    for ( uint32_t i = 0; i < 63; i++ )
    {
        GearboxManagerHelper.Wait( 100 );
        EXPECT_TRUE( GearboxManager::GearboxFeedbackHasFault() );
    }
    GearboxManagerHelper.Wait( 100 );
    EXPECT_FALSE( GearboxManager::GearboxFeedbackHasFault() );
}

/// Tests the Gearbox Feedback fault sets and clears as expected
TEST_F( TestGearboxManager, TestGearboxFeedbackFaultOneFeedback )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::OneSignal );

    EXPECT_TRUE( GearboxManagerHelper.OutputIsNothing() );

    // Startup - There is a delay before Neutral is properly established
    GearboxManagerHelper.Wait( 1500 );

    EXPECT_TRUE( GearboxManagerHelper.OutputIsNothing() );

    EXPECT_FALSE( GearboxManager::GearboxFeedbackHasFault() );

    // *** Now fail to read the Neutral Feedback ***
    // We expect no fault for 31 ticks (3.1s), then a fault
    MockHAL::FailGPIORead[GearboxManagerTestHelper::InputGB_NEUT_FB] = true;


    for ( uint32_t i = 0; i < 31; i++ )
    {
        GearboxManagerHelper.Wait( 100 );
        EXPECT_FALSE( GearboxManager::GearboxFeedbackHasFault() );
    }

    GearboxManagerHelper.Wait( 100 );
    EXPECT_TRUE( GearboxManager::GearboxFeedbackHasFault() );

    // *** Now stop failing to read the Drive Feedback ***
    // It will take 6.4 s to clear
    MockHAL::FailGPIORead[GearboxManagerTestHelper::InputGB_NEUT_FB] = false;
    for ( uint32_t i = 0; i < 63; i++ )
    {
        GearboxManagerHelper.Wait( 100 );
        EXPECT_TRUE( GearboxManager::GearboxFeedbackHasFault() );
    }
    GearboxManagerHelper.Wait( 100 );
    EXPECT_FALSE( GearboxManager::GearboxFeedbackHasFault() );


    // Trigger a N->D
    GearboxManagerHelper.SetState( GearboxState::Drive );
    GearboxManagerHelper.SetFeedback( GearboxState::Drive );
    GearboxManagerHelper.Wait( 200 );
    // Should be in drive by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );

    // Now repeat the same tests while in Drive...

    EXPECT_FALSE( GearboxManager::GearboxFeedbackHasFault() );

    // *** Now fail to read the Neutral Feedback ***
    // We expect no fault for 31 ticks (3.1s), then a fault
    MockHAL::FailGPIORead[GearboxManagerTestHelper::InputGB_NEUT_FB] = true;


    for ( uint32_t i = 0; i < 31; i++ )
    {
        GearboxManagerHelper.Wait( 100 );
        EXPECT_FALSE( GearboxManager::GearboxFeedbackHasFault() );
    }

    GearboxManagerHelper.Wait( 100 );
    EXPECT_TRUE( GearboxManager::GearboxFeedbackHasFault() );

    // *** Now stop failing to read the Drive Feedback ***
    // It will take 6.4 s to clear
    MockHAL::FailGPIORead[GearboxManagerTestHelper::InputGB_NEUT_FB] = false;
    for ( uint32_t i = 0; i < 63; i++ )
    {
        GearboxManagerHelper.Wait( 100 );
        EXPECT_TRUE( GearboxManager::GearboxFeedbackHasFault() );
    }
    GearboxManagerHelper.Wait( 100 );
    EXPECT_FALSE( GearboxManager::GearboxFeedbackHasFault() );
}

/// Tests the Gearbox Uncommanded Gear Change fault sets and clears as expected
TEST_F( TestGearboxManager, TestGearboxUncommandedGearChangeFaultTwoFeedback )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::TwoSignal );

    EXPECT_TRUE( GearboxManagerHelper.OutputIsNothing() );

    // Startup - There is a delay before Neutral is properly established
    GearboxManagerHelper.Wait( 1500 );

    EXPECT_TRUE( GearboxManagerHelper.OutputIsNothing() );

    EXPECT_FALSE( GearboxManager::UncommandedGearChangeFaultIsPresent() );

    // *** Now Set the Feedback to Drive! ***
    // Should see the Uncommanded Gear change fault
    GearboxManagerHelper.SetFeedback( GearboxState::Drive );
    GearboxManagerHelper.Wait( 100 );
    EXPECT_TRUE( GearboxManager::UncommandedGearChangeFaultIsPresent() );

    // *** Now return the Feedback to Neutral ***
    // The fault should clear
    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
    GearboxManagerHelper.Wait( 100 );
    EXPECT_FALSE( GearboxManager::UncommandedGearChangeFaultIsPresent() );

    // *** Now Set the Feedback to Backflush! ***
    // Should see the Uncommanded Gear change fault
    GearboxManagerHelper.SetFeedback( GearboxState::Backflush );
    GearboxManagerHelper.Wait( 100 );
    EXPECT_TRUE( GearboxManager::UncommandedGearChangeFaultIsPresent() );

    // *** Now return the Feedback to Neutral ***
    // The fault should clear
    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
    GearboxManagerHelper.Wait( 100 );
    EXPECT_FALSE( GearboxManager::UncommandedGearChangeFaultIsPresent() );


    // Trigger a N->D
    GearboxManagerHelper.SetState( GearboxState::Drive );
    GearboxManagerHelper.SetFeedback( GearboxState::Drive );
    GearboxManagerHelper.Wait( 200 );
    // Should be in drive by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );

    // Now repeat the same tests while in Drive...

    // *** Now Set the Feedback to Neutral! ***
    // Should see the Uncommanded Gear change fault
    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
    GearboxManagerHelper.Wait( 100 );
    EXPECT_TRUE( GearboxManager::UncommandedGearChangeFaultIsPresent() );

    // *** Now return the Feedback to Drive ***
    // The fault should clear
    GearboxManagerHelper.SetFeedback( GearboxState::Drive );
    GearboxManagerHelper.Wait( 100 );
    EXPECT_FALSE( GearboxManager::UncommandedGearChangeFaultIsPresent() );

    // *** Now Set the Feedback to Backflush! ***
    // Should see the Uncommanded Gear change fault
    GearboxManagerHelper.SetFeedback( GearboxState::Backflush );
    GearboxManagerHelper.Wait( 100 );
    EXPECT_TRUE( GearboxManager::UncommandedGearChangeFaultIsPresent() );

    // *** Now return the Feedback to Drive ***
    // The fault should clear
    GearboxManagerHelper.SetFeedback( GearboxState::Drive );
    GearboxManagerHelper.Wait( 100 );
    EXPECT_FALSE( GearboxManager::UncommandedGearChangeFaultIsPresent() );

}

/// Tests the Gearbox Uncommanded Gear Change fault sets and clears as expected
TEST_F( TestGearboxManager, TestGearboxUncommandedGearChangeFaultOneFeedback )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::TwoSolenoid, GearboxFeedbackType::OneSignal );

    EXPECT_TRUE( GearboxManagerHelper.OutputIsNothing() );

    // Startup - There is a delay before Neutral is properly established
    GearboxManagerHelper.Wait( 1500 );

    EXPECT_TRUE( GearboxManagerHelper.OutputIsNothing() );

    EXPECT_FALSE( GearboxManager::UncommandedGearChangeFaultIsPresent() );

    // *** Now Set the Feedback to Drive! ***
    // Should see the Uncommanded Gear change fault
    GearboxManagerHelper.SetFeedback( GearboxState::Drive );

    GearboxManagerHelper.Wait( 100 );
    EXPECT_TRUE( GearboxManager::UncommandedGearChangeFaultIsPresent() );

    // *** Now return the Feedback to Neutral ***
    // The fault should clear
    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
    GearboxManagerHelper.Wait( 100 );
    EXPECT_FALSE( GearboxManager::UncommandedGearChangeFaultIsPresent() );

    // *** Now Set the Feedback to Backflush! ***
    // Should see the Uncommanded Gear change fault
    GearboxManagerHelper.SetFeedback( GearboxState::Backflush );
    GearboxManagerHelper.Wait( 100 );
    EXPECT_TRUE( GearboxManager::UncommandedGearChangeFaultIsPresent() );

    // *** Now return the Feedback to Neutral ***
    // The fault should clear
    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
    GearboxManagerHelper.Wait( 100 );
    EXPECT_FALSE( GearboxManager::UncommandedGearChangeFaultIsPresent() );


    // Trigger a N->D
    GearboxManagerHelper.SetState( GearboxState::Drive );
    GearboxManagerHelper.SetFeedback( GearboxState::Drive );
    GearboxManagerHelper.Wait( 200 );
    // Should be in drive by now
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );

    // Now repeat the same tests while in Drive...

    // *** Now Set the Feedback to Neutral! ***
    // Should see the Uncommanded Gear change fault
    GearboxManagerHelper.SetFeedback( GearboxState::Neutral );
    GearboxManagerHelper.Wait( 100 );
    EXPECT_TRUE( GearboxManager::UncommandedGearChangeFaultIsPresent() );

    // *** Now return the Feedback to Drive ***
    // The fault should clear
    GearboxManagerHelper.SetFeedback( GearboxState::Drive );
    GearboxManagerHelper.Wait( 100 );
    EXPECT_FALSE( GearboxManager::UncommandedGearChangeFaultIsPresent() );

    // *** Now Set the Feedback to Backflush! ***
    // Won't see the Uncommanded Gear change fault - we only have Not In Neutral Feedback
    GearboxManagerHelper.SetFeedback( GearboxState::Backflush );
    GearboxManagerHelper.Wait( 100 );
    EXPECT_FALSE( GearboxManager::UncommandedGearChangeFaultIsPresent() );

    // *** Now return the Feedback to Drive ***
    // Still shouldn't see the fault
    GearboxManagerHelper.SetFeedback( GearboxState::Drive );
    GearboxManagerHelper.Wait( 100 );
    EXPECT_FALSE( GearboxManager::UncommandedGearChangeFaultIsPresent() );
}

/// Test that the output monitor gives the correct results during
/// N->D, D->N, N->B and B->N transitions for a 3 Solenoid GB with Simulated Feedback
TEST_F( TestGearboxManager, TestOutputMonitoringHappyPath )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::ThreeSolenoid, GearboxFeedbackType::Simulated );

    EXPECT_TRUE( GearboxManagerHelper.OutputIsNothing() );

    GearboxManagerHelper.SetOutputCurrents( GearboxManagerTestHelper::SolenoidDisengagedCurrent,
                                            GearboxManagerTestHelper::SolenoidEngagedCurrent,
                                            GearboxManagerTestHelper::SolenoidDisengagedCurrent );

    // Startup - There is a delay before Neutral is properly established
    GearboxManagerHelper.Wait( 1500 );

    EXPECT_TRUE( GearboxManagerHelper.OutputIsNeutral() );
    EXPECT_FALSE( GearboxManager::AnyOutputHasFault() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::DriveCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidEngagedCurrent, OutputMonitorManager::NeutralCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::BackflushCurrentDiagnostic().CurrentValue() );

    // *** Trigger a N->D ***
    GearboxManagerHelper.SetState( GearboxState::Drive );

    GearboxManagerHelper.SetOutputCurrents( GearboxManagerTestHelper::SolenoidEngagedCurrent,
                                            GearboxManagerTestHelper::SolenoidDisengagedCurrent,
                                            GearboxManagerTestHelper::SolenoidDisengagedCurrent );

    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());

    // We should still be in N for 1000ms
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());
    GearboxManagerHelper.Wait( 990 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());
    // .. and during this time output monitoring is paused so we should still report the last currents we saw
    EXPECT_FALSE( GearboxManager::AnyOutputHasFault() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::DriveCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidEngagedCurrent, OutputMonitorManager::NeutralCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::BackflushCurrentDiagnostic().CurrentValue() );

    GearboxManagerHelper.Wait( 120 );

    // And finally, N-D should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsDrive());
    EXPECT_FALSE( GearboxManager::AnyOutputHasFault() );

    // ..and after a bit more delay (to allow for the ISL reads to happen) now we report the Drive output current
    GearboxManagerHelper.Wait( 600 );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidEngagedCurrent, OutputMonitorManager::DriveCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::NeutralCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::BackflushCurrentDiagnostic().CurrentValue() );


    // *** Trigger a D->N ***
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    GearboxManagerHelper.SetOutputCurrents( GearboxManagerTestHelper::SolenoidDisengagedCurrent,
                                            GearboxManagerTestHelper::SolenoidEngagedCurrent,
                                            GearboxManagerTestHelper::SolenoidDisengagedCurrent );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());

    // We should still be in D for 1000ms
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
    GearboxManagerHelper.Wait( 990 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Drive );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
    // .. and during this time output monitoring is paused so we should still report the last currents we saw
    EXPECT_FALSE( GearboxManager::AnyOutputHasFault() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidEngagedCurrent, OutputMonitorManager::DriveCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::NeutralCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::BackflushCurrentDiagnostic().CurrentValue() );

    GearboxManagerHelper.Wait( 120 );

    // And finally, D-N should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
    // ..and after a bit more delay (to allow for the ISL reads to happen) now we report the Neutral output current
    GearboxManagerHelper.Wait( 600 );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::DriveCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidEngagedCurrent, OutputMonitorManager::NeutralCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::BackflushCurrentDiagnostic().CurrentValue() );


    // *** Trigger a N->B ***
    GearboxManagerHelper.SetState( GearboxState::Backflush );
    GearboxManagerHelper.SetOutputCurrents( GearboxManagerTestHelper::SolenoidDisengagedCurrent,
                                            GearboxManagerTestHelper::SolenoidDisengagedCurrent,
                                            GearboxManagerTestHelper::SolenoidEngagedCurrent );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());

    // We should still be in N for 1000ms
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());
    GearboxManagerHelper.Wait( 990 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());
    // .. and during this time output monitoring is paused so we should still report the last currents we saw
    EXPECT_FALSE( GearboxManager::AnyOutputHasFault() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::DriveCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidEngagedCurrent, OutputMonitorManager::NeutralCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::BackflushCurrentDiagnostic().CurrentValue() );
    GearboxManagerHelper.Wait( 120 );

    // And finally, N-B should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsBackflush());
    // ..and after a bit more delay (to allow for the ISL reads to happen) now we report the Backflush output current
    GearboxManagerHelper.Wait( 600 );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::DriveCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::NeutralCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidEngagedCurrent, OutputMonitorManager::BackflushCurrentDiagnostic().CurrentValue() );


    // *** Trigger a B->N ***
    GearboxManagerHelper.SetState( GearboxState::Neutral );
    GearboxManagerHelper.SetOutputCurrents( GearboxManagerTestHelper::SolenoidDisengagedCurrent,
                                            GearboxManagerTestHelper::SolenoidEngagedCurrent,
                                            GearboxManagerTestHelper::SolenoidDisengagedCurrent );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());

    // We should still be in B for 1000ms
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
    GearboxManagerHelper.Wait( 990 );
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Backflush );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
    // .. and during this time output monitoring is paused so we should still report the last currents we saw
    EXPECT_FALSE( GearboxManager::AnyOutputHasFault() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::DriveCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::NeutralCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidEngagedCurrent, OutputMonitorManager::BackflushCurrentDiagnostic().CurrentValue() );
    GearboxManagerHelper.Wait( 120 );

    // And finally, B-N should be completed
    EXPECT_EQ( GearboxManager::Gear(), GearboxState::Neutral );
    EXPECT_TRUE(GearboxManagerHelper.OutputIsNeutral());
    // ..and after a bit more delay (to allow for the ISL reads to happen) now we report the Neutral output current
    GearboxManagerHelper.Wait( 600 );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::DriveCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidEngagedCurrent, OutputMonitorManager::NeutralCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::BackflushCurrentDiagnostic().CurrentValue() );
}

/// Test that unexpected output currents are detected correctly
TEST_F( TestGearboxManager, TestOutputMonitoringFailureDetection )
{
    GearboxManagerHelper.ResetTest( GearboxOutputType::ThreeSolenoid, GearboxFeedbackType::Simulated );

    EXPECT_TRUE( GearboxManagerHelper.OutputIsNothing() );

    GearboxManagerHelper.SetOutputCurrents( GearboxManagerTestHelper::SolenoidDisengagedCurrent,
                                            GearboxManagerTestHelper::SolenoidEngagedCurrent,
                                            GearboxManagerTestHelper::SolenoidDisengagedCurrent );

    // Startup - There is a delay before Neutral is properly established
    GearboxManagerHelper.Wait( 1500 );

    EXPECT_TRUE( GearboxManagerHelper.OutputIsNeutral() );
    EXPECT_FALSE( GearboxManager::AnyOutputHasFault() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::DriveCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidEngagedCurrent, OutputMonitorManager::NeutralCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::BackflushCurrentDiagnostic().CurrentValue() );

    // Set an unexpected current on the Drive output
    GearboxManagerHelper.SetOutputCurrents( GearboxManagerTestHelper::SolenoidEngagedCurrent,
                                            GearboxManagerTestHelper::SolenoidEngagedCurrent,
                                            GearboxManagerTestHelper::SolenoidDisengagedCurrent );

    // We have to wait for 3 reads before it faults, and it takes 600 ticks to read all the ISLs
    GearboxManagerHelper.Wait( 600 );
    EXPECT_FALSE( GearboxManager::AnyOutputHasFault() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidEngagedCurrent, OutputMonitorManager::DriveCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidEngagedCurrent, OutputMonitorManager::NeutralCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::BackflushCurrentDiagnostic().CurrentValue() );
    GearboxManagerHelper.Wait( 600 );
    EXPECT_FALSE( GearboxManager::AnyOutputHasFault() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidEngagedCurrent, OutputMonitorManager::DriveCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidEngagedCurrent, OutputMonitorManager::NeutralCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::BackflushCurrentDiagnostic().CurrentValue() );
    GearboxManagerHelper.Wait( 600 );
    EXPECT_TRUE( GearboxManager::AnyOutputHasFault() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidEngagedCurrent, OutputMonitorManager::DriveCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidEngagedCurrent, OutputMonitorManager::NeutralCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::BackflushCurrentDiagnostic().CurrentValue() );

    // Heal the fault - it should heal "straight away"
    GearboxManagerHelper.SetOutputCurrents( GearboxManagerTestHelper::SolenoidDisengagedCurrent,
                                            GearboxManagerTestHelper::SolenoidEngagedCurrent,
                                            GearboxManagerTestHelper::SolenoidDisengagedCurrent );
    GearboxManagerHelper.Wait( 600 );
    EXPECT_FALSE( GearboxManager::AnyOutputHasFault() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::DriveCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidEngagedCurrent, OutputMonitorManager::NeutralCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::BackflushCurrentDiagnostic().CurrentValue() );

    // Now Neutral drops just below the threshold
    GearboxManagerHelper.SetOutputCurrents( GearboxManagerTestHelper::SolenoidDisengagedCurrent,
                                            GearboxManagerTestHelper::SolenoidAlmostEngagedCurrent,
                                            GearboxManagerTestHelper::SolenoidDisengagedCurrent );

    // We have to wait for 3 reads before it faults, and it takes 600 ticks to read all the ISLs
    GearboxManagerHelper.Wait( 600 );
    EXPECT_FALSE( GearboxManager::AnyOutputHasFault() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::DriveCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidAlmostEngagedCurrent, OutputMonitorManager::NeutralCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::BackflushCurrentDiagnostic().CurrentValue() );
    GearboxManagerHelper.Wait( 600 );
    EXPECT_FALSE( GearboxManager::AnyOutputHasFault() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::DriveCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidAlmostEngagedCurrent, OutputMonitorManager::NeutralCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::BackflushCurrentDiagnostic().CurrentValue() );
    GearboxManagerHelper.Wait( 600 );
    EXPECT_TRUE( GearboxManager::AnyOutputHasFault() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::DriveCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidAlmostEngagedCurrent, OutputMonitorManager::NeutralCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::BackflushCurrentDiagnostic().CurrentValue() );

    // Heal the fault - it should heal "straight away"
    GearboxManagerHelper.SetOutputCurrents( GearboxManagerTestHelper::SolenoidDisengagedCurrent,
                                            GearboxManagerTestHelper::SolenoidEngagedCurrent,
                                            GearboxManagerTestHelper::SolenoidDisengagedCurrent );
    GearboxManagerHelper.Wait( 600 );
    EXPECT_FALSE( GearboxManager::AnyOutputHasFault() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::DriveCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidEngagedCurrent, OutputMonitorManager::NeutralCurrentDiagnostic().CurrentValue() );
    EXPECT_EQ( GearboxManagerTestHelper::SolenoidDisengagedCurrent, OutputMonitorManager::BackflushCurrentDiagnostic().CurrentValue() );

}


