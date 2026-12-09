/// Test PropulsionOutputController sources.
///

// Includes
#include <cstdlib>
#include <cstring>

#include "gtest/gtest.h"

#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionOutputController.h"
#include "AVX3SystemModel/Physical/Units/CombinedControlUnit.h"

using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;


// Local Functions
class TestPropulsionOutputController : public testing::Test
{
public:
    TestPropulsionOutputController() :
        _sourceHeap( _sourceMemory, sizeof( _sourceMemory ) )
    {
        _outputController.AddHybridModeLimitSources( _sourceHeap );
        _outputController.AddPowertrainLimitSources( _sourceHeap );
        _propulsionLine.LinkSourceOwner( _outputController );
        _ccu.BindSourceOwner( _propulsionLine );
    }

protected:
    static constexpr uint32_t _SourceMemorySize = 10000;
    uint8_t _sourceMemory[_SourceMemorySize];
    HamJet::RTE::Memory::Heap _sourceHeap;

    CombinedControlUnit _ccu;
    PropulsionLine _propulsionLine;
    PropulsionOutputController _outputController;
};


// Unit Tests

TEST( TestPropulsionOutputControllerDeathTest, TickWithoutOptionalSourcesInReusedMemory )
{
    EXPECT_EXIT(
        {
            alignas( PropulsionOutputController ) uint8_t memory[sizeof( PropulsionOutputController )];
            std::memset( memory, 0xA5, sizeof( memory ) );
            HamJet::RTE::Memory::Heap heap( memory, sizeof( memory ) );
            auto pcontroller = new( heap ) PropulsionOutputController();

            pcontroller->Tick();
            pcontroller->~PropulsionOutputController();
            std::exit( 0 );
        },
        testing::ExitedWithCode( 0 ), "" );
}


TEST_F( TestPropulsionOutputController, HybridModeLimitsAcceptCCUControlNode )
{
    HybridModeLimits message;
    message.MaximumElectricRPM = RPM::FromConstant( 1000 );
    message.MaximumDieselRPM = RPM::FromConstant( 2000 );
    message.MaximumGenerationRPM = RPM::FromConstant( 1500 );
    message.MaximumBoostRPM = RPM::FromConstant( 2200 );
    message.MaximumGenerationPowerRPM = RPMUnipolarCoarse::FromConstant( 1333 );

    PropulsionOutputController::UpdateHybridModeLimits( message, &_ccu.ControlNodeA(), 0, false );

    EXPECT_EQ( message.MaximumElectricRPM, _outputController.HybridMaximumElectricRPM().Value( RPM::Error ) );
    EXPECT_EQ( message.MaximumDieselRPM, _outputController.HybridMaximumDieselRPM().Value( RPM::Error ) );
    EXPECT_EQ( message.MaximumGenerationRPM, _outputController.HybridMaximumGenerationRPM().Value( RPM::Error ) );
    EXPECT_EQ( message.MaximumBoostRPM, _outputController.HybridMaximumBoostRPM().Value( RPM::Error ) );
    EXPECT_EQ( message.MaximumGenerationPowerRPM,
               _outputController.MaximumGenerationPowerRPM().Value( RPMUnipolarCoarse::Error ) );
}

TEST_F( TestPropulsionOutputController, PowertrainLimitsAcceptCCUControlNode )
{
    PowertrainLimits message;
    message.IdleRPM = RPM::FromConstant( 700 );
    message.MaximumRPM = RPM::FromConstant( 2400 );

    PropulsionOutputController::UpdatePowertrainLimits( message, &_ccu.ControlNodeA(), 0, false );

    EXPECT_EQ( message.IdleRPM, _outputController.IdleRPM().Value( RPM::Error ) );
    EXPECT_EQ( message.MaximumRPM, _outputController.MaximumRPM().Value( RPM::Error ) );
}
