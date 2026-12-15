/// Tests the protocol encoders and decoders implementation.
///

// Includes
#include "gtest/gtest.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"
#include "HJDataUtilities/DataHelpers.h"

using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


// Types

class TestProtocol : public testing::Test
{
};


// Local Functions

TEST_F( TestProtocol, TestDefaultValues )
{
    uint8_t packedBytes[] = { 0xA4, 0xFE, 0xE6, 0xC4, 0xC1, 0x0F };
    PropulsionLineStatus message;

    // Clutha can accept 1 byte long payload
    ASSERT_TRUE( message.UnpackFromBytes( packedBytes, 1 ) );
    ASSERT_EQ( message.Mode, PropulsionLineMode::Remote );
    ASSERT_EQ( message.EmergencyDisengageActive, false );
    ASSERT_EQ( message.InterlocksOverridden, false );
    ASSERT_EQ( message.JetSetupInProgress, true );

    // Just long enough...
    ASSERT_TRUE( message.UnpackFromBytes( packedBytes, 2 ) );
    ASSERT_EQ( message.Mode, PropulsionLineMode::Remote );
    ASSERT_EQ( message.EmergencyDisengageActive, false );
    ASSERT_EQ( message.InterlocksOverridden, false );
    ASSERT_EQ( message.JetSetupInProgress, true );
    ASSERT_EQ( message.EngineInLocal, false );
    ASSERT_EQ( message.DEPRECATEDRemoteGearboxControlAvailable, true );
    ASSERT_EQ( message.BackupGearboxControlAvailable, false );
    ASSERT_EQ( message.LocalGearboxControlAvailable, true );
    // Defaulted...
    ASSERT_EQ( message.EngineStartIsAllowed, true );
    ASSERT_EQ( message.ShiftInhibitPinState, false );
    ASSERT_EQ( message.ShiftIsInhibited, false );
    ASSERT_EQ( message.Location, HJTypes::PropulsionLineLocation::Unknown );
    ASSERT_EQ( message.PowerMode, PropulsionLinePowerMode::Diesel );
    ASSERT_EQ( message.DieselPropulsionAvailable, true );
    ASSERT_EQ( message.ElectricPropulsionAvailable, false );

    // A bit longer... (Edison)
    ASSERT_TRUE( message.UnpackFromBytes( packedBytes, 6 ) );
    ASSERT_EQ( message.Mode, PropulsionLineMode::Remote );
    ASSERT_EQ( message.EmergencyDisengageActive, false );
    ASSERT_EQ( message.InterlocksOverridden, false );
    ASSERT_EQ( message.JetSetupInProgress, true );
    ASSERT_EQ( message.EngineInLocal, false );
    ASSERT_EQ( message.DEPRECATEDRemoteGearboxControlAvailable, true );
    ASSERT_EQ( message.BackupGearboxControlAvailable, false );
    ASSERT_EQ( message.LocalGearboxControlAvailable, true );
    ASSERT_EQ( message.EngineStartIsAllowed, false );
    ASSERT_EQ( message.ShiftInhibitPinState, true );
    ASSERT_EQ( message.ShiftIsInhibited, true );
    ASSERT_EQ( message.Location, HJTypes::PropulsionLineLocation::Centre );
    ASSERT_EQ( message.PowerMode, PropulsionLinePowerMode::Boost );
    ASSERT_EQ( message.DieselPropulsionAvailable, true );
    ASSERT_EQ( message.ElectricPropulsionAvailable, false );
    ASSERT_EQ( message.HybridGenerationAvailable, false );
    ASSERT_EQ( message.HybridBoostAvailable, false );
    ASSERT_EQ( message.PowerModeIsLocked, true );
    ASSERT_EQ( message.EngineState, HJTypes::Discrete::NotFitted );
    ASSERT_EQ( message.ZeroThrustElectricStopIsActive, false );
    ASSERT_EQ( message.UpcomingEvent, AVX3Types::PropulsionLineEvent::None );
    ASSERT_EQ( message.UpcomingEventCountdown, HJTypes::TimeIntervalShorter::NotFitted );
    ASSERT_EQ( message.ElectricMachineForcedNeutral, false );
    ASSERT_EQ( message.DEPRECATEDRemoteGearboxControlStatus, AVX3Types::DEPRECATEDGearboxControlStatus::Available );
}
