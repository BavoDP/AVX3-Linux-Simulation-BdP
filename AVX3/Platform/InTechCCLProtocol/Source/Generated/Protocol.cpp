/// Packing, unpacking and initialisation of structs for InTech CCL Protocol.
/// Protocol Version = 0.21
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.cpp.tmpl -o ./Source/Generated/Protocol.cpp -d ../../Platform/InTechCCLTypes/Definitions/Types.xml Definitions/Protocol.xml
///
/// $generated
///

// Includes

#include <stdint.h>
#include <cstring>

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Utilities/BitConverter.h"
#include "HJDataUtilities/Packer.h"
#include "HJDataUtilities/Unpacker.h"
#include "HJDataUtilities/BitArithmetic.h"

#include "InTechCCLProtocol/ProtocolDefinitions.h"
#include "InTechCCLProtocol/Protocol.h"


// Defines & Macros

// Types

// Local functions

using namespace HamJet::Protocols;
using namespace HamJet::Protocols::BaseProtocol;
using namespace HamJet::Data::Utilities;

bool HamJet::Protocols::InTechCCLProtocol::IsFastPacketPGN( PGNumber PGN )
{
    // We could use a switch here but we need multiple PGNs in the PGNumber enum with the same value:
    if (PGN == PGNCCL_Shutdown)
    {
        return false;
    }
    if (PGN == PGNCCL_ChargingState)
    {
        return false;
    }
    if (PGN == PGNCCL_EVSEChargingValues_1)
    {
        return false;
    }
    if (PGN == PGNCCL_EVSEMaxLimits)
    {
        return false;
    }
    if (PGN == PGNCCL_EVSEMinLimits)
    {
        return false;
    }
    if (PGN == PGNCCL_VersionInformation)
    {
        return false;
    }
    if (PGN == PGNCCL_SafePlugStates)
    {
        return false;
    }
    if (PGN == PGNCCL_EVSEChargingValues_2)
    {
        return false;
    }
    if (PGN == PGNCCL_EVSEID)
    {
        return false;
    }
    if (PGN == PGNCCL_EVSEID_1)
    {
        return false;
    }
    if (PGN == PGNCCL_EVSEID_2)
    {
        return false;
    }
    if (PGN == PGNCCL_EVSEID_3)
    {
        return false;
    }
    if (PGN == PGNCCL_EVSEID_4)
    {
        return false;
    }
    if (PGN == PGNCCL_EVSEID_5)
    {
        return false;
    }
    if (PGN == PGNCCL_EVSEID_6)
    {
        return false;
    }
    if (PGN == PGNCCL_Temperature)
    {
        return false;
    }
    if (PGN == PGNCCL_External_AC)
    {
        return false;
    }
    if (PGN == PGNCCL_EVSEAcDcPower)
    {
        return false;
    }
    if (PGN == PGNCCL_EVSEAcDcPower_DCMaxDischargeValues)
    {
        return false;
    }
    if (PGN == PGNCCL_EVSEAcDcPower_DCMinDischargeValues)
    {
        return false;
    }
    if (PGN == PGNCCL_EVSEAcDcPower_ACDCMinChargePower)
    {
        return false;
    }
    if (PGN == PGNCCL_EVSEAcDcPower_ACMaxChargePower)
    {
        return false;
    }
    if (PGN == PGNCCL_EVSEAcDcPower_ACPresentActivePower)
    {
        return false;
    }
    if (PGN == PGNCCL_EVSEAcDcPower_ACTargetActivePower)
    {
        return false;
    }
    if (PGN == PGNCCL_EVSEAcDcPower_ACTargetReactivePower)
    {
        return false;
    }
    if (PGN == PGNCCL_Vdv261)
    {
        return false;
    }
    if (PGN == PGNCCL_TemperatureResistors)
    {
        return false;
    }
    if (PGN == PGNVCU_ChargingValues)
    {
        return false;
    }
    if (PGN == PGNVCU_LimitsSettings)
    {
        return false;
    }
    if (PGN == PGNVCU_ChargingPermission)
    {
        return false;
    }
    if (PGN == PGNVCU_EVEnergyOfferSchedule)
    {
        return false;
    }
    if (PGN == PGNVCU_StateOfCharge)
    {
        return false;
    }
    if (PGN == PGNVCU_SafeSignals)
    {
        return false;
    }
    if (PGN == PGNVCU_LEDControl)
    {
        return false;
    }
    if (PGN == PGNVCU_EVCCID)
    {
        return false;
    }
    if (PGN == PGNVCU_Vdv261)
    {
        return false;
    }
    if (PGN == PGNVCU_Vdv261_0)
    {
        return false;
    }
    if (PGN == PGNVCU_Vdv261_1)
    {
        return false;
    }
    if (PGN == PGNVCU_Vdv261_2)
    {
        return false;
    }
    if (PGN == PGNVCU_Vdv261_3)
    {
        return false;
    }
    if (PGN == PGNVCU_Vdv261_4)
    {
        return false;
    }
    if (PGN == PGNVCU_LimitSettings_ISO20)
    {
        return false;
    }
    if (PGN == PGNVCU_LimitSettings_ISO20_0)
    {
        return false;
    }
    if (PGN == PGNVCU_LimitSettings_ISO20_1)
    {
        return false;
    }
    if (PGN == PGNVCU_LimitSettings_ISO20_2)
    {
        return false;
    }
    if (PGN == PGNVCU_LimitSettings_ISO20_3)
    {
        return false;
    }
    if (PGN == PGNVCU_LimitSettings_ISO20_4)
    {
        return false;
    }
    if (PGN == PGNVCU_SecuritySettings)
    {
        return false;
    }
    if (PGN == PGNCCL_ParameterChecksums)
    {
        return false;
    }
    // default:
    return false;
}

//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff00
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_Shutdown::CCL_Shutdown(HamJet::Types::InTechCCLTypes::CCLErrorNumber ccl_errornumber, HamJet::Types::InTechCCLTypes::EVSEStatus evse_statuscode, HamJet::Types::InTechCCLTypes::ButtonState ccl_buttonstate, bool ccl_shutdownrequest)
{
    CCL_ErrorNumber = ccl_errornumber;
    EVSE_StatusCode = evse_statuscode;
    CCL_ButtonState = ccl_buttonstate;
    CCL_ShutdownRequest = ccl_shutdownrequest;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_Shutdown::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( CCL_ErrorNumber, packer );
        HamJet::Types::PackInto( EVSE_StatusCode, packer );
        // 1 bit fill
        packer.Add( 0, 1 );
        HamJet::Types::PackInto( CCL_ButtonState, packer );
        HamJet::Types::PackInto<bool, 1>( CCL_ShutdownRequest, packer );
        //
        // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
        // 40 bit fill
        packer.AddULong( 0, 40 );
        static_assert( ( 64 % 8 ) == 0, "CCL_Shutdown: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_Shutdown::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 3 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    CCL_ErrorNumber = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::CCLErrorNumber>( unpacker );
    EVSE_StatusCode = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::EVSEStatus>( unpacker );
    // 1 bit fill
    unpacker.Skip(1);
    CCL_ButtonState = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::ButtonState>( unpacker );
    CCL_ShutdownRequest = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    if ( bufferLength < 8 )
    {
        // We're awl dun here...
        return true;
    }

    // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
    //
    // 40 bit fill
    unpacker.Skip(40);
    return true;
}
bool InTechCCLProtocol::CCL_Shutdown::operator==( const InTechCCLProtocol::CCL_Shutdown& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->CCL_ErrorNumber == other.CCL_ErrorNumber);
    isEqual = isEqual && (this->EVSE_StatusCode == other.EVSE_StatusCode);
    isEqual = isEqual && (this->CCL_ButtonState == other.CCL_ButtonState);
    isEqual = isEqual && (this->CCL_ShutdownRequest == other.CCL_ShutdownRequest);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff01
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_ChargingState::CCL_ChargingState(HamJet::Types::InTechCCLTypes::WakeupReason ccl_wakeupreason, HamJet::Types::InTechCCLTypes::LockState ccl_lockstate, HamJet::Types::InTechCCLTypes::HighVoltageSwitchState ccl_hvswstate, HamJet::Types::InTechCCLTypes::CCLState ccl_state, HamJet::Types::InTechCCLTypes::CurrentBipolar ccl_targetcurrent, HamJet::Types::InTechCCLTypes::ChargingMode ccl_chargingmode, HamJet::Types::InTechCCLTypes::ChargingProtocol ccl_actualchargingprotocol, HamJet::Types::InTechCCLTypes::ResistanceShort ccl_proximitypinresistor, HamJet::Types::InTechCCLTypes::AggregatedSwitchStateFeedback ccl_hvswallclosedfbk)
{
    CCL_WakeUpReason = ccl_wakeupreason;
    CCL_LockState = ccl_lockstate;
    CCL_HVSWState = ccl_hvswstate;
    CCL_State = ccl_state;
    CCL_TargetCurrent = ccl_targetcurrent;
    CCL_ChargingMode = ccl_chargingmode;
    CCL_ActualChargingProtocol = ccl_actualchargingprotocol;
    CCL_ProximityPinResistor = ccl_proximitypinresistor;
    CCL_HVSWAllClosedFbk = ccl_hvswallclosedfbk;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_ChargingState::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( CCL_WakeUpReason, packer );
        HamJet::Types::PackInto( CCL_LockState, packer );
        HamJet::Types::PackInto( CCL_HVSWState, packer );
        HamJet::Types::PackInto( CCL_State, packer );
        HamJet::Types::PackInto( CCL_TargetCurrent, packer );
        HamJet::Types::PackInto( CCL_ChargingMode, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        HamJet::Types::PackInto( CCL_ActualChargingProtocol, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        HamJet::Types::PackInto( CCL_ProximityPinResistor, packer );
        HamJet::Types::PackInto( CCL_HVSWAllClosedFbk, packer );
        //
        // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
        // 6 bit fill
        packer.Add( 0, 6 );
        static_assert( ( 64 % 8 ) == 0, "CCL_ChargingState: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_ChargingState::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    CCL_WakeUpReason = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::WakeupReason>( unpacker );
    CCL_LockState = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::LockState>( unpacker );
    CCL_HVSWState = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::HighVoltageSwitchState>( unpacker );
    CCL_State = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::CCLState>( unpacker );
    CCL_TargetCurrent = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::CurrentBipolar>( unpacker );
    CCL_ChargingMode = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::ChargingMode>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    CCL_ActualChargingProtocol = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::ChargingProtocol>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    CCL_ProximityPinResistor = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::ResistanceShort>( unpacker );
    CCL_HVSWAllClosedFbk = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::AggregatedSwitchStateFeedback>( unpacker );
    if ( bufferLength < 8 )
    {
        // We're awl dun here...
        return true;
    }

    // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
    //
    // 6 bit fill
    unpacker.Skip(6);
    return true;
}
bool InTechCCLProtocol::CCL_ChargingState::operator==( const InTechCCLProtocol::CCL_ChargingState& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->CCL_WakeUpReason == other.CCL_WakeUpReason);
    isEqual = isEqual && (this->CCL_LockState == other.CCL_LockState);
    isEqual = isEqual && (this->CCL_HVSWState == other.CCL_HVSWState);
    isEqual = isEqual && (this->CCL_State == other.CCL_State);
    isEqual = isEqual && (this->CCL_TargetCurrent == other.CCL_TargetCurrent);
    isEqual = isEqual && (this->CCL_ChargingMode == other.CCL_ChargingMode);
    isEqual = isEqual && (this->CCL_ActualChargingProtocol == other.CCL_ActualChargingProtocol);
    isEqual = isEqual && (this->CCL_ProximityPinResistor == other.CCL_ProximityPinResistor);
    isEqual = isEqual && (this->CCL_HVSWAllClosedFbk == other.CCL_HVSWAllClosedFbk);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff02
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_EVSEChargingValues_1::CCL_EVSEChargingValues_1(HamJet::Types::InTechCCLTypes::BatteryEnergy evse_energytobedelivered, HamJet::Types::InTechCCLTypes::CurrentVeryLowShort evse_peakcurrentripple, HamJet::Types::InTechCCLTypes::CurrentVeryLowShort evse_currentregtolerance, HamJet::Types::InTechCCLTypes::EVSEState evse_state, bool evse_powerlimitachieved, bool evse_currentlimitachieved, bool evse_voltagelimitachieved)
{
    EVSE_EnergyToBeDelivered = evse_energytobedelivered;
    EVSE_PeakCurrentRipple = evse_peakcurrentripple;
    EVSE_CurrentRegTolerance = evse_currentregtolerance;
    EVSE_State = evse_state;
    EVSE_PowerLimitAchieved = evse_powerlimitachieved;
    EVSE_CurrentLimitAchieved = evse_currentlimitachieved;
    EVSE_VoltageLimitAchieved = evse_voltagelimitachieved;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_EVSEChargingValues_1::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( EVSE_EnergyToBeDelivered, packer );
        HamJet::Types::PackInto( EVSE_PeakCurrentRipple, packer );
        HamJet::Types::PackInto( EVSE_CurrentRegTolerance, packer );
        HamJet::Types::PackInto( EVSE_State, packer );
        HamJet::Types::PackInto<bool, 1>( EVSE_PowerLimitAchieved, packer );
        HamJet::Types::PackInto<bool, 1>( EVSE_CurrentLimitAchieved, packer );
        HamJet::Types::PackInto<bool, 1>( EVSE_VoltageLimitAchieved, packer );
        // 1 bit fill
        packer.Add( 0, 1 );
        //
        // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
        // 24 bit fill
        packer.Add( 0, 24 );
        static_assert( ( 64 % 8 ) == 0, "CCL_EVSEChargingValues_1: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_EVSEChargingValues_1::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 5 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    EVSE_EnergyToBeDelivered = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::BatteryEnergy>( unpacker );
    EVSE_PeakCurrentRipple = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::CurrentVeryLowShort>( unpacker );
    EVSE_CurrentRegTolerance = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::CurrentVeryLowShort>( unpacker );
    EVSE_State = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::EVSEState>( unpacker );
    EVSE_PowerLimitAchieved = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    EVSE_CurrentLimitAchieved = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    EVSE_VoltageLimitAchieved = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 1 bit fill
    unpacker.Skip(1);
    if ( bufferLength < 8 )
    {
        // We're awl dun here...
        return true;
    }

    // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
    //
    // 24 bit fill
    unpacker.Skip(24);
    return true;
}
bool InTechCCLProtocol::CCL_EVSEChargingValues_1::operator==( const InTechCCLProtocol::CCL_EVSEChargingValues_1& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_EnergyToBeDelivered == other.EVSE_EnergyToBeDelivered);
    isEqual = isEqual && (this->EVSE_PeakCurrentRipple == other.EVSE_PeakCurrentRipple);
    isEqual = isEqual && (this->EVSE_CurrentRegTolerance == other.EVSE_CurrentRegTolerance);
    isEqual = isEqual && (this->EVSE_State == other.EVSE_State);
    isEqual = isEqual && (this->EVSE_PowerLimitAchieved == other.EVSE_PowerLimitAchieved);
    isEqual = isEqual && (this->EVSE_CurrentLimitAchieved == other.EVSE_CurrentLimitAchieved);
    isEqual = isEqual && (this->EVSE_VoltageLimitAchieved == other.EVSE_VoltageLimitAchieved);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff03
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_EVSEMaxLimits::CCL_EVSEMaxLimits(HamJet::Types::InTechCCLTypes::CurrentHigh evse_maximumcurrentlimit, HamJet::Types::InTechCCLTypes::Voltage evse_maximumvoltagelimit, HamJet::Types::InTechCCLTypes::PowerHigh evse_maximumpowerlimit, HamJet::Types::InTechCCLTypes::RampRate evse_powerramplimitation)
{
    EVSE_MaximumCurrentLimit = evse_maximumcurrentlimit;
    EVSE_MaximumVoltageLimit = evse_maximumvoltagelimit;
    EVSE_MaximumPowerLimit = evse_maximumpowerlimit;
    EVSE_PowerRampLimitation = evse_powerramplimitation;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_EVSEMaxLimits::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( EVSE_MaximumCurrentLimit, packer );
        HamJet::Types::PackInto( EVSE_MaximumVoltageLimit, packer );
        HamJet::Types::PackInto( EVSE_MaximumPowerLimit, packer );
        HamJet::Types::PackInto( EVSE_PowerRampLimitation, packer );
        //
        // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
        // 8 bit fill
        packer.Add( 0, 8 );
        static_assert( ( 64 % 8 ) == 0, "CCL_EVSEMaxLimits: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_EVSEMaxLimits::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 7 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    EVSE_MaximumCurrentLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::CurrentHigh>( unpacker );
    EVSE_MaximumVoltageLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Voltage>( unpacker );
    EVSE_MaximumPowerLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerHigh>( unpacker );
    EVSE_PowerRampLimitation = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::RampRate>( unpacker );
    if ( bufferLength < 8 )
    {
        // We're awl dun here...
        return true;
    }

    // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
    //
    // 8 bit fill
    unpacker.Skip(8);
    return true;
}
bool InTechCCLProtocol::CCL_EVSEMaxLimits::operator==( const InTechCCLProtocol::CCL_EVSEMaxLimits& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_MaximumCurrentLimit == other.EVSE_MaximumCurrentLimit);
    isEqual = isEqual && (this->EVSE_MaximumVoltageLimit == other.EVSE_MaximumVoltageLimit);
    isEqual = isEqual && (this->EVSE_MaximumPowerLimit == other.EVSE_MaximumPowerLimit);
    isEqual = isEqual && (this->EVSE_PowerRampLimitation == other.EVSE_PowerRampLimitation);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff04
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_EVSEMinLimits::CCL_EVSEMinLimits(HamJet::Types::InTechCCLTypes::CurrentBipolar evse_minimumcurrentlimit, HamJet::Types::InTechCCLTypes::Voltage evse_minimumvoltagelimit)
{
    EVSE_MinimumCurrentLimit = evse_minimumcurrentlimit;
    EVSE_MinimumVoltageLimit = evse_minimumvoltagelimit;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_EVSEMinLimits::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( EVSE_MinimumCurrentLimit, packer );
        HamJet::Types::PackInto( EVSE_MinimumVoltageLimit, packer );
        //
        // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
        // 32 bit fill
        packer.Add( 0, 32 );
        static_assert( ( 64 % 8 ) == 0, "CCL_EVSEMinLimits: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_EVSEMinLimits::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 4 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    EVSE_MinimumCurrentLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::CurrentBipolar>( unpacker );
    EVSE_MinimumVoltageLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Voltage>( unpacker );
    if ( bufferLength < 8 )
    {
        // We're awl dun here...
        return true;
    }

    // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
    //
    // 32 bit fill
    unpacker.Skip(32);
    return true;
}
bool InTechCCLProtocol::CCL_EVSEMinLimits::operator==( const InTechCCLProtocol::CCL_EVSEMinLimits& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_MinimumCurrentLimit == other.EVSE_MinimumCurrentLimit);
    isEqual = isEqual && (this->EVSE_MinimumVoltageLimit == other.EVSE_MinimumVoltageLimit);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff05
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_VersionInformation::CCL_VersionInformation(uint8_t ccl_hwversion, uint8_t ccl_canversion, uint8_t ccl_swmajorversion, uint8_t ccl_swbuildversion, uint8_t ccl_swminorversion)
{
    CCL_HWVersion = ccl_hwversion;
    CCL_CANVersion = ccl_canversion;
    CCL_SWMajorVersion = ccl_swmajorversion;
    CCL_SWBuildVersion = ccl_swbuildversion;
    CCL_SWMinorVersion = ccl_swminorversion;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_VersionInformation::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint8_t, 8>( CCL_HWVersion, packer );
        HamJet::Types::PackInto<uint8_t, 8>( CCL_CANVersion, packer );
        HamJet::Types::PackInto<uint8_t, 8>( CCL_SWMajorVersion, packer );
        HamJet::Types::PackInto<uint8_t, 8>( CCL_SWBuildVersion, packer );
        HamJet::Types::PackInto<uint8_t, 8>( CCL_SWMinorVersion, packer );
        //
        // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
        // 24 bit fill
        packer.Add( 0, 24 );
        static_assert( ( 64 % 8 ) == 0, "CCL_VersionInformation: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_VersionInformation::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 5 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    CCL_HWVersion = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    CCL_CANVersion = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    CCL_SWMajorVersion = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    CCL_SWBuildVersion = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    CCL_SWMinorVersion = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    if ( bufferLength < 8 )
    {
        // We're awl dun here...
        return true;
    }

    // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
    //
    // 24 bit fill
    unpacker.Skip(24);
    return true;
}
bool InTechCCLProtocol::CCL_VersionInformation::operator==( const InTechCCLProtocol::CCL_VersionInformation& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->CCL_HWVersion == other.CCL_HWVersion);
    isEqual = isEqual && (this->CCL_CANVersion == other.CCL_CANVersion);
    isEqual = isEqual && (this->CCL_SWMajorVersion == other.CCL_SWMajorVersion);
    isEqual = isEqual && (this->CCL_SWBuildVersion == other.CCL_SWBuildVersion);
    isEqual = isEqual && (this->CCL_SWMinorVersion == other.CCL_SWMinorVersion);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff06
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_SafePlugStates::CCL_SafePlugStates(uint8_t ccl_crc, HamJet::Types::InTechCCLTypes::CounterShort ccl_sequencecounter, HamJet::Types::InTechCCLTypes::SwitchStateDemand ccl_hvsw1staterequest, HamJet::Types::InTechCCLTypes::SwitchStateDemand ccl_hvsw2staterequest, HamJet::Types::InTechCCLTypes::PlugState ccl_plugstate, HamJet::Types::InTechCCLTypes::SwitchStateFeedback ccl_il1state, HamJet::Types::InTechCCLTypes::SwitchStateFeedback ccl_il2state, bool ccl_emergencyshutdown, HamJet::Types::InTechCCLTypes::Discrete ccl_deactivateevisomeasurement, HamJet::Types::InTechCCLTypes::CCSPlugType ccl_safeproximitypinstate)
{
    CCL_CRC = ccl_crc;
    CCL_SequenceCounter = ccl_sequencecounter;
    CCL_HVSW1StateRequest = ccl_hvsw1staterequest;
    CCL_HVSW2StateRequest = ccl_hvsw2staterequest;
    CCL_PlugState = ccl_plugstate;
    CCL_IL1State = ccl_il1state;
    CCL_IL2State = ccl_il2state;
    CCL_EmergencyShutdown = ccl_emergencyshutdown;
    CCL_DeactivateEVIsoMeasurement = ccl_deactivateevisomeasurement;
    CCL_SafeProximityPinState = ccl_safeproximitypinstate;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_SafePlugStates::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint8_t, 8>( CCL_CRC, packer );
        HamJet::Types::PackInto( CCL_SequenceCounter, packer );
        HamJet::Types::PackInto( CCL_HVSW1StateRequest, packer );
        HamJet::Types::PackInto( CCL_HVSW2StateRequest, packer );
        HamJet::Types::PackInto( CCL_PlugState, packer );
        HamJet::Types::PackInto( CCL_IL1State, packer );
        HamJet::Types::PackInto( CCL_IL2State, packer );
        HamJet::Types::PackInto<bool, 1>( CCL_EmergencyShutdown, packer );
        // 1 bit fill
        packer.Add( 0, 1 );
        HamJet::Types::PackInto( CCL_DeactivateEVIsoMeasurement, packer );
        HamJet::Types::PackInto( CCL_SafeProximityPinState, packer );
        //
        // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
        // 32 bit fill
        packer.Add( 0, 32 );
        static_assert( ( 64 % 8 ) == 0, "CCL_SafePlugStates: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_SafePlugStates::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 4 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    CCL_CRC = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    CCL_SequenceCounter = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::CounterShort>( unpacker );
    CCL_HVSW1StateRequest = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::SwitchStateDemand>( unpacker );
    CCL_HVSW2StateRequest = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::SwitchStateDemand>( unpacker );
    CCL_PlugState = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PlugState>( unpacker );
    CCL_IL1State = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::SwitchStateFeedback>( unpacker );
    CCL_IL2State = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::SwitchStateFeedback>( unpacker );
    CCL_EmergencyShutdown = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 1 bit fill
    unpacker.Skip(1);
    CCL_DeactivateEVIsoMeasurement = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Discrete>( unpacker );
    CCL_SafeProximityPinState = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::CCSPlugType>( unpacker );
    if ( bufferLength < 8 )
    {
        // We're awl dun here...
        return true;
    }

    // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
    //
    // 32 bit fill
    unpacker.Skip(32);
    return true;
}
bool InTechCCLProtocol::CCL_SafePlugStates::operator==( const InTechCCLProtocol::CCL_SafePlugStates& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->CCL_CRC == other.CCL_CRC);
    isEqual = isEqual && (this->CCL_SequenceCounter == other.CCL_SequenceCounter);
    isEqual = isEqual && (this->CCL_HVSW1StateRequest == other.CCL_HVSW1StateRequest);
    isEqual = isEqual && (this->CCL_HVSW2StateRequest == other.CCL_HVSW2StateRequest);
    isEqual = isEqual && (this->CCL_PlugState == other.CCL_PlugState);
    isEqual = isEqual && (this->CCL_IL1State == other.CCL_IL1State);
    isEqual = isEqual && (this->CCL_IL2State == other.CCL_IL2State);
    isEqual = isEqual && (this->CCL_EmergencyShutdown == other.CCL_EmergencyShutdown);
    isEqual = isEqual && (this->CCL_DeactivateEVIsoMeasurement == other.CCL_DeactivateEVIsoMeasurement);
    isEqual = isEqual && (this->CCL_SafeProximityPinState == other.CCL_SafeProximityPinState);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff07
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_EVSEChargingValues_2::CCL_EVSEChargingValues_2(HamJet::Types::InTechCCLTypes::CurrentBipolar evse_presentcurrent, HamJet::Types::InTechCCLTypes::Voltage evse_presentvoltage)
{
    EVSE_PresentCurrent = evse_presentcurrent;
    EVSE_PresentVoltage = evse_presentvoltage;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_EVSEChargingValues_2::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( EVSE_PresentCurrent, packer );
        HamJet::Types::PackInto( EVSE_PresentVoltage, packer );
        //
        // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
        // 32 bit fill
        packer.Add( 0, 32 );
        static_assert( ( 64 % 8 ) == 0, "CCL_EVSEChargingValues_2: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_EVSEChargingValues_2::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 4 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    EVSE_PresentCurrent = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::CurrentBipolar>( unpacker );
    EVSE_PresentVoltage = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Voltage>( unpacker );
    if ( bufferLength < 8 )
    {
        // We're awl dun here...
        return true;
    }

    // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
    //
    // 32 bit fill
    unpacker.Skip(32);
    return true;
}
bool InTechCCLProtocol::CCL_EVSEChargingValues_2::operator==( const InTechCCLProtocol::CCL_EVSEChargingValues_2& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_PresentCurrent == other.EVSE_PresentCurrent);
    isEqual = isEqual && (this->EVSE_PresentVoltage == other.EVSE_PresentVoltage);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the base variant for the multiplexed PG 'CCL_EVSEID'.
//  All variants share the same PGN: 65288.
//  When received, the actual variant must be determined using the multiplex discriminant field 'EVSE_EVSEID_Mux'.
//  This PG should not be sent directly.: 0xff08
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_EVSEID::CCL_EVSEID(HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber evse_evseid_mux)
{
    EVSE_EVSEID_Mux = evse_evseid_mux;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_EVSEID::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        // 56 bit fill
        packer.AddULong( 0, 56 );
        HamJet::Types::PackInto( EVSE_EVSEID_Mux, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        static_assert( ( 64 % 8 ) == 0, "CCL_EVSEID: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_EVSEID::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    // 56 bit fill
    unpacker.Skip(56);
    EVSE_EVSEID_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    return true;
}
bool InTechCCLProtocol::CCL_EVSEID::operator==( const InTechCCLProtocol::CCL_EVSEID& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_EVSEID_Mux == other.EVSE_EVSEID_Mux);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the '1' variant for the multiplexed PG 'CCL_EVSEID'.
//  All variants share the same PGN: 65288.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_EVSEID_1::CCL_EVSEID_1(HamJet::Types::InTechCCLTypes::IDSegment evse_evseid1)
{
    EVSE_EVSEID1 = evse_evseid1;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_EVSEID_1::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( EVSE_EVSEID1, packer );
        HamJet::Types::PackInto( EVSE_EVSEID_Mux, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        static_assert( ( 64 % 8 ) == 0, "CCL_EVSEID_1: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_EVSEID_1::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    EVSE_EVSEID1 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::IDSegment>( unpacker );
    EVSE_EVSEID_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    return true;
}
bool InTechCCLProtocol::CCL_EVSEID_1::operator==( const InTechCCLProtocol::CCL_EVSEID_1& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_EVSEID1 == other.EVSE_EVSEID1);
    isEqual = isEqual && (this->EVSE_EVSEID_Mux == other.EVSE_EVSEID_Mux);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the '2' variant for the multiplexed PG 'CCL_EVSEID'.
//  All variants share the same PGN: 65288.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_EVSEID_2::CCL_EVSEID_2(HamJet::Types::InTechCCLTypes::IDSegment evse_evseid2)
{
    EVSE_EVSEID2 = evse_evseid2;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_EVSEID_2::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( EVSE_EVSEID2, packer );
        HamJet::Types::PackInto( EVSE_EVSEID_Mux, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        static_assert( ( 64 % 8 ) == 0, "CCL_EVSEID_2: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_EVSEID_2::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    EVSE_EVSEID2 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::IDSegment>( unpacker );
    EVSE_EVSEID_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    return true;
}
bool InTechCCLProtocol::CCL_EVSEID_2::operator==( const InTechCCLProtocol::CCL_EVSEID_2& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_EVSEID2 == other.EVSE_EVSEID2);
    isEqual = isEqual && (this->EVSE_EVSEID_Mux == other.EVSE_EVSEID_Mux);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the '3' variant for the multiplexed PG 'CCL_EVSEID'.
//  All variants share the same PGN: 65288.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_EVSEID_3::CCL_EVSEID_3(HamJet::Types::InTechCCLTypes::IDSegment evse_evseid3)
{
    EVSE_EVSEID3 = evse_evseid3;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_EVSEID_3::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( EVSE_EVSEID3, packer );
        HamJet::Types::PackInto( EVSE_EVSEID_Mux, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        static_assert( ( 64 % 8 ) == 0, "CCL_EVSEID_3: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_EVSEID_3::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    EVSE_EVSEID3 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::IDSegment>( unpacker );
    EVSE_EVSEID_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    return true;
}
bool InTechCCLProtocol::CCL_EVSEID_3::operator==( const InTechCCLProtocol::CCL_EVSEID_3& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_EVSEID3 == other.EVSE_EVSEID3);
    isEqual = isEqual && (this->EVSE_EVSEID_Mux == other.EVSE_EVSEID_Mux);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the '4' variant for the multiplexed PG 'CCL_EVSEID'.
//  All variants share the same PGN: 65288.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_EVSEID_4::CCL_EVSEID_4(HamJet::Types::InTechCCLTypes::IDSegment evse_evseid4)
{
    EVSE_EVSEID4 = evse_evseid4;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_EVSEID_4::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( EVSE_EVSEID4, packer );
        HamJet::Types::PackInto( EVSE_EVSEID_Mux, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        static_assert( ( 64 % 8 ) == 0, "CCL_EVSEID_4: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_EVSEID_4::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    EVSE_EVSEID4 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::IDSegment>( unpacker );
    EVSE_EVSEID_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    return true;
}
bool InTechCCLProtocol::CCL_EVSEID_4::operator==( const InTechCCLProtocol::CCL_EVSEID_4& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_EVSEID4 == other.EVSE_EVSEID4);
    isEqual = isEqual && (this->EVSE_EVSEID_Mux == other.EVSE_EVSEID_Mux);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the '5' variant for the multiplexed PG 'CCL_EVSEID'.
//  All variants share the same PGN: 65288.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_EVSEID_5::CCL_EVSEID_5(HamJet::Types::InTechCCLTypes::IDSegment evse_evseid5)
{
    EVSE_EVSEID5 = evse_evseid5;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_EVSEID_5::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( EVSE_EVSEID5, packer );
        HamJet::Types::PackInto( EVSE_EVSEID_Mux, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        static_assert( ( 64 % 8 ) == 0, "CCL_EVSEID_5: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_EVSEID_5::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    EVSE_EVSEID5 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::IDSegment>( unpacker );
    EVSE_EVSEID_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    return true;
}
bool InTechCCLProtocol::CCL_EVSEID_5::operator==( const InTechCCLProtocol::CCL_EVSEID_5& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_EVSEID5 == other.EVSE_EVSEID5);
    isEqual = isEqual && (this->EVSE_EVSEID_Mux == other.EVSE_EVSEID_Mux);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the '6' variant for the multiplexed PG 'CCL_EVSEID'.
//  All variants share the same PGN: 65288.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_EVSEID_Mux': 0xff08
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_EVSEID_6::CCL_EVSEID_6(HamJet::Types::InTechCCLTypes::EVSEFinalIDSegmentTruncated evse_evseid6)
{
    EVSE_EVSEID6 = evse_evseid6;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_EVSEID_6::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( EVSE_EVSEID6, packer );
        // 32 bit fill
        packer.Add( 0, 32 );
        HamJet::Types::PackInto( EVSE_EVSEID_Mux, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        static_assert( ( 64 % 8 ) == 0, "CCL_EVSEID_6: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_EVSEID_6::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    EVSE_EVSEID6 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::EVSEFinalIDSegmentTruncated>( unpacker );
    // 32 bit fill
    unpacker.Skip(32);
    EVSE_EVSEID_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::EVSEIDSequenceNumber>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    return true;
}
bool InTechCCLProtocol::CCL_EVSEID_6::operator==( const InTechCCLProtocol::CCL_EVSEID_6& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_EVSEID6 == other.EVSE_EVSEID6);
    isEqual = isEqual && (this->EVSE_EVSEID_Mux == other.EVSE_EVSEID_Mux);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff09
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_Temperature::CCL_Temperature(HamJet::Types::InTechCCLTypes::Temperature ccl_inletdctemperature, HamJet::Types::InTechCCLTypes::Temperature ccl_inletpt1temperature, HamJet::Types::InTechCCLTypes::Temperature ccl_inletpt2temperature, HamJet::Types::InTechCCLTypes::Temperature ccl_auxiliarytemperature)
{
    CCL_InletDCTemperature = ccl_inletdctemperature;
    CCL_InletPT1Temperature = ccl_inletpt1temperature;
    CCL_InletPT2Temperature = ccl_inletpt2temperature;
    CCL_AuxiliaryTemperature = ccl_auxiliarytemperature;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_Temperature::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( CCL_InletDCTemperature, packer );
        HamJet::Types::PackInto( CCL_InletPT1Temperature, packer );
        HamJet::Types::PackInto( CCL_InletPT2Temperature, packer );
        HamJet::Types::PackInto( CCL_AuxiliaryTemperature, packer );
        static_assert( ( 64 % 8 ) == 0, "CCL_Temperature: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_Temperature::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    CCL_InletDCTemperature = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Temperature>( unpacker );
    CCL_InletPT1Temperature = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Temperature>( unpacker );
    CCL_InletPT2Temperature = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Temperature>( unpacker );
    CCL_AuxiliaryTemperature = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Temperature>( unpacker );
    return true;
}
bool InTechCCLProtocol::CCL_Temperature::operator==( const InTechCCLProtocol::CCL_Temperature& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->CCL_InletDCTemperature == other.CCL_InletDCTemperature);
    isEqual = isEqual && (this->CCL_InletPT1Temperature == other.CCL_InletPT1Temperature);
    isEqual = isEqual && (this->CCL_InletPT2Temperature == other.CCL_InletPT2Temperature);
    isEqual = isEqual && (this->CCL_AuxiliaryTemperature == other.CCL_AuxiliaryTemperature);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff0a
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_External_AC::CCL_External_AC(HamJet::Types::InTechCCLTypes::CCSPlugType ccl_proximitypinstate, HamJet::Types::InTechCCLTypes::ControlPilotState ccl_controlpilotstate, bool ccl_acchargingpossible, HamJet::Types::InTechCCLTypes::DutyCycle ccl_controlpilotdutycycle, HamJet::Types::InTechCCLTypes::Temperature ccl_inletactemperature)
{
    CCL_ProximityPinState = ccl_proximitypinstate;
    CCL_ControlPilotState = ccl_controlpilotstate;
    CCL_ACChargingPossible = ccl_acchargingpossible;
    CCL_ControlPilotDutyCycle = ccl_controlpilotdutycycle;
    CCL_InletACTemperature = ccl_inletactemperature;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_External_AC::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        // 8 bit fill
        packer.Add( 0, 8 );
        HamJet::Types::PackInto( CCL_ProximityPinState, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        HamJet::Types::PackInto( CCL_ControlPilotState, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        HamJet::Types::PackInto<bool, 1>( CCL_ACChargingPossible, packer );
        HamJet::Types::PackInto( CCL_ControlPilotDutyCycle, packer );
        HamJet::Types::PackInto( CCL_InletACTemperature, packer );
        //
        // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
        // 16 bit fill
        packer.Add( 0, 16 );
        static_assert( ( 64 % 8 ) == 0, "CCL_External_AC: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_External_AC::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 6 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    // 8 bit fill
    unpacker.Skip(8);
    CCL_ProximityPinState = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::CCSPlugType>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    CCL_ControlPilotState = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::ControlPilotState>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    CCL_ACChargingPossible = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    CCL_ControlPilotDutyCycle = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::DutyCycle>( unpacker );
    CCL_InletACTemperature = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Temperature>( unpacker );
    if ( bufferLength < 8 )
    {
        // We're awl dun here...
        return true;
    }

    // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
    //
    // 16 bit fill
    unpacker.Skip(16);
    return true;
}
bool InTechCCLProtocol::CCL_External_AC::operator==( const InTechCCLProtocol::CCL_External_AC& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->CCL_ProximityPinState == other.CCL_ProximityPinState);
    isEqual = isEqual && (this->CCL_ControlPilotState == other.CCL_ControlPilotState);
    isEqual = isEqual && (this->CCL_ACChargingPossible == other.CCL_ACChargingPossible);
    isEqual = isEqual && (this->CCL_ControlPilotDutyCycle == other.CCL_ControlPilotDutyCycle);
    isEqual = isEqual && (this->CCL_InletACTemperature == other.CCL_InletACTemperature);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the base variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
//  All variants share the same PGN: 65291.
//  When received, the actual variant must be determined using the multiplex discriminant field 'EVSE_ACDCPower_Mux'.
//  This PG should not be sent directly.: 0xff0b
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_EVSEAcDcPower::CCL_EVSEAcDcPower(HamJet::Types::InTechCCLTypes::EVSEACDCParameterID evse_acdcpower_mux)
{
    EVSE_ACDCPower_Mux = evse_acdcpower_mux;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_EVSEAcDcPower::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        // 12 bit fill
        packer.Add( 0, 12 );
        HamJet::Types::PackInto( EVSE_ACDCPower_Mux, packer );
        //
        // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
        // 48 bit fill
        packer.AddULong( 0, 48 );
        static_assert( ( 64 % 8 ) == 0, "CCL_EVSEAcDcPower: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_EVSEAcDcPower::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 2 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    // 12 bit fill
    unpacker.Skip(12);
    EVSE_ACDCPower_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::EVSEACDCParameterID>( unpacker );
    if ( bufferLength < 8 )
    {
        // We're awl dun here...
        return true;
    }

    // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
    //
    // 48 bit fill
    unpacker.Skip(48);
    return true;
}
bool InTechCCLProtocol::CCL_EVSEAcDcPower::operator==( const InTechCCLProtocol::CCL_EVSEAcDcPower& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_ACDCPower_Mux == other.EVSE_ACDCPower_Mux);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the 'DC Max Discharge Values' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
//  All variants share the same PGN: 65291.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_EVSEAcDcPower_DCMaxDischargeValues::CCL_EVSEAcDcPower_DCMaxDischargeValues(HamJet::Types::InTechCCLTypes::CurrentDischarge evse_maximumdischargecurrentlim, HamJet::Types::InTechCCLTypes::PowerHigh evse_maximumdischargepowerlimit)
{
    EVSE_MaximumDischargeCurrentLim = evse_maximumdischargecurrentlim;
    EVSE_MaximumDischargePowerLimit = evse_maximumdischargepowerlimit;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_EVSEAcDcPower_DCMaxDischargeValues::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        // 12 bit fill
        packer.Add( 0, 12 );
        HamJet::Types::PackInto( EVSE_ACDCPower_Mux, packer );
        HamJet::Types::PackInto( EVSE_MaximumDischargeCurrentLim, packer );
        HamJet::Types::PackInto( EVSE_MaximumDischargePowerLimit, packer );
        //
        // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
        // 16 bit fill
        packer.Add( 0, 16 );
        static_assert( ( 64 % 8 ) == 0, "CCL_EVSEAcDcPower_DCMaxDischargeValues: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_EVSEAcDcPower_DCMaxDischargeValues::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 6 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    // 12 bit fill
    unpacker.Skip(12);
    EVSE_ACDCPower_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::EVSEACDCParameterID>( unpacker );
    EVSE_MaximumDischargeCurrentLim = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::CurrentDischarge>( unpacker );
    EVSE_MaximumDischargePowerLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerHigh>( unpacker );
    if ( bufferLength < 8 )
    {
        // We're awl dun here...
        return true;
    }

    // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
    //
    // 16 bit fill
    unpacker.Skip(16);
    return true;
}
bool InTechCCLProtocol::CCL_EVSEAcDcPower_DCMaxDischargeValues::operator==( const InTechCCLProtocol::CCL_EVSEAcDcPower_DCMaxDischargeValues& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_ACDCPower_Mux == other.EVSE_ACDCPower_Mux);
    isEqual = isEqual && (this->EVSE_MaximumDischargeCurrentLim == other.EVSE_MaximumDischargeCurrentLim);
    isEqual = isEqual && (this->EVSE_MaximumDischargePowerLimit == other.EVSE_MaximumDischargePowerLimit);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the 'DC Min Discharge Values' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
//  All variants share the same PGN: 65291.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_EVSEAcDcPower_DCMinDischargeValues::CCL_EVSEAcDcPower_DCMinDischargeValues(HamJet::Types::InTechCCLTypes::CurrentDischarge evse_minimumdischargecurrentlim, HamJet::Types::InTechCCLTypes::PowerHigh evse_minimumdischargepowerlimit)
{
    EVSE_MinimumDischargeCurrentLim = evse_minimumdischargecurrentlim;
    EVSE_MinimumDischargePowerLimit = evse_minimumdischargepowerlimit;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_EVSEAcDcPower_DCMinDischargeValues::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        // 12 bit fill
        packer.Add( 0, 12 );
        HamJet::Types::PackInto( EVSE_ACDCPower_Mux, packer );
        HamJet::Types::PackInto( EVSE_MinimumDischargeCurrentLim, packer );
        HamJet::Types::PackInto( EVSE_MinimumDischargePowerLimit, packer );
        //
        // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
        // 16 bit fill
        packer.Add( 0, 16 );
        static_assert( ( 64 % 8 ) == 0, "CCL_EVSEAcDcPower_DCMinDischargeValues: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_EVSEAcDcPower_DCMinDischargeValues::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 6 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    // 12 bit fill
    unpacker.Skip(12);
    EVSE_ACDCPower_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::EVSEACDCParameterID>( unpacker );
    EVSE_MinimumDischargeCurrentLim = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::CurrentDischarge>( unpacker );
    EVSE_MinimumDischargePowerLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerHigh>( unpacker );
    if ( bufferLength < 8 )
    {
        // We're awl dun here...
        return true;
    }

    // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
    //
    // 16 bit fill
    unpacker.Skip(16);
    return true;
}
bool InTechCCLProtocol::CCL_EVSEAcDcPower_DCMinDischargeValues::operator==( const InTechCCLProtocol::CCL_EVSEAcDcPower_DCMinDischargeValues& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_ACDCPower_Mux == other.EVSE_ACDCPower_Mux);
    isEqual = isEqual && (this->EVSE_MinimumDischargeCurrentLim == other.EVSE_MinimumDischargeCurrentLim);
    isEqual = isEqual && (this->EVSE_MinimumDischargePowerLimit == other.EVSE_MinimumDischargePowerLimit);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the 'AC/DC MinChargePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
//  All variants share the same PGN: 65291.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_EVSEAcDcPower_ACDCMinChargePower::CCL_EVSEAcDcPower_ACDCMinChargePower(HamJet::Types::InTechCCLTypes::PowerHigh evse_minimumchargepowerlimit, HamJet::Types::InTechCCLTypes::PowerHigh evse_minimumchargepowerlimit_l2, HamJet::Types::InTechCCLTypes::PowerHigh evse_minimumchargepowerlimit_l3)
{
    EVSE_MinimumChargePowerLimit = evse_minimumchargepowerlimit;
    EVSE_MinimumChargePowerLimit_L2 = evse_minimumchargepowerlimit_l2;
    EVSE_MinimumChargePowerLimit_L3 = evse_minimumchargepowerlimit_l3;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_EVSEAcDcPower_ACDCMinChargePower::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        // 12 bit fill
        packer.Add( 0, 12 );
        HamJet::Types::PackInto( EVSE_ACDCPower_Mux, packer );
        HamJet::Types::PackInto( EVSE_MinimumChargePowerLimit, packer );
        HamJet::Types::PackInto( EVSE_MinimumChargePowerLimit_L2, packer );
        HamJet::Types::PackInto( EVSE_MinimumChargePowerLimit_L3, packer );
        static_assert( ( 64 % 8 ) == 0, "CCL_EVSEAcDcPower_ACDCMinChargePower: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_EVSEAcDcPower_ACDCMinChargePower::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    // 12 bit fill
    unpacker.Skip(12);
    EVSE_ACDCPower_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::EVSEACDCParameterID>( unpacker );
    EVSE_MinimumChargePowerLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerHigh>( unpacker );
    EVSE_MinimumChargePowerLimit_L2 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerHigh>( unpacker );
    EVSE_MinimumChargePowerLimit_L3 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerHigh>( unpacker );
    return true;
}
bool InTechCCLProtocol::CCL_EVSEAcDcPower_ACDCMinChargePower::operator==( const InTechCCLProtocol::CCL_EVSEAcDcPower_ACDCMinChargePower& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_ACDCPower_Mux == other.EVSE_ACDCPower_Mux);
    isEqual = isEqual && (this->EVSE_MinimumChargePowerLimit == other.EVSE_MinimumChargePowerLimit);
    isEqual = isEqual && (this->EVSE_MinimumChargePowerLimit_L2 == other.EVSE_MinimumChargePowerLimit_L2);
    isEqual = isEqual && (this->EVSE_MinimumChargePowerLimit_L3 == other.EVSE_MinimumChargePowerLimit_L3);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the 'AC Max ChargePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
//  All variants share the same PGN: 65291.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_EVSEAcDcPower_ACMaxChargePower::CCL_EVSEAcDcPower_ACMaxChargePower(HamJet::Types::InTechCCLTypes::Frequency evse_nominalfrequency, HamJet::Types::InTechCCLTypes::PowerHigh evse_maximumchargepowerlimit, HamJet::Types::InTechCCLTypes::PowerHigh evse_maximumchargepowerlimit_l2, HamJet::Types::InTechCCLTypes::PowerHigh evse_maximumchargepowerlimit_l3)
{
    EVSE_NominalFrequency = evse_nominalfrequency;
    EVSE_MaximumChargePowerLimit = evse_maximumchargepowerlimit;
    EVSE_MaximumChargePowerLimit_L2 = evse_maximumchargepowerlimit_l2;
    EVSE_MaximumChargePowerLimit_L3 = evse_maximumchargepowerlimit_l3;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_EVSEAcDcPower_ACMaxChargePower::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( EVSE_NominalFrequency, packer );
        HamJet::Types::PackInto( EVSE_ACDCPower_Mux, packer );
        HamJet::Types::PackInto( EVSE_MaximumChargePowerLimit, packer );
        HamJet::Types::PackInto( EVSE_MaximumChargePowerLimit_L2, packer );
        HamJet::Types::PackInto( EVSE_MaximumChargePowerLimit_L3, packer );
        static_assert( ( 64 % 8 ) == 0, "CCL_EVSEAcDcPower_ACMaxChargePower: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_EVSEAcDcPower_ACMaxChargePower::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    EVSE_NominalFrequency = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Frequency>( unpacker );
    EVSE_ACDCPower_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::EVSEACDCParameterID>( unpacker );
    EVSE_MaximumChargePowerLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerHigh>( unpacker );
    EVSE_MaximumChargePowerLimit_L2 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerHigh>( unpacker );
    EVSE_MaximumChargePowerLimit_L3 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerHigh>( unpacker );
    return true;
}
bool InTechCCLProtocol::CCL_EVSEAcDcPower_ACMaxChargePower::operator==( const InTechCCLProtocol::CCL_EVSEAcDcPower_ACMaxChargePower& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_NominalFrequency == other.EVSE_NominalFrequency);
    isEqual = isEqual && (this->EVSE_ACDCPower_Mux == other.EVSE_ACDCPower_Mux);
    isEqual = isEqual && (this->EVSE_MaximumChargePowerLimit == other.EVSE_MaximumChargePowerLimit);
    isEqual = isEqual && (this->EVSE_MaximumChargePowerLimit_L2 == other.EVSE_MaximumChargePowerLimit_L2);
    isEqual = isEqual && (this->EVSE_MaximumChargePowerLimit_L3 == other.EVSE_MaximumChargePowerLimit_L3);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the 'AC PresentActivePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
//  All variants share the same PGN: 65291.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_EVSEAcDcPower_ACPresentActivePower::CCL_EVSEAcDcPower_ACPresentActivePower(HamJet::Types::InTechCCLTypes::PowerShortish evse_maximumpowerasymmetrylimit, HamJet::Types::InTechCCLTypes::PowerBipolar evse_presentactivepower, HamJet::Types::InTechCCLTypes::PowerBipolar evse_presentactivepower_l2, HamJet::Types::InTechCCLTypes::PowerBipolar evse_presentactivepower_l3)
{
    EVSE_MaximumPowerAsymmetryLimit = evse_maximumpowerasymmetrylimit;
    EVSE_PresentActivePower = evse_presentactivepower;
    EVSE_PresentActivePower_L2 = evse_presentactivepower_l2;
    EVSE_PresentActivePower_L3 = evse_presentactivepower_l3;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_EVSEAcDcPower_ACPresentActivePower::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( EVSE_MaximumPowerAsymmetryLimit, packer );
        HamJet::Types::PackInto( EVSE_ACDCPower_Mux, packer );
        HamJet::Types::PackInto( EVSE_PresentActivePower, packer );
        HamJet::Types::PackInto( EVSE_PresentActivePower_L2, packer );
        HamJet::Types::PackInto( EVSE_PresentActivePower_L3, packer );
        static_assert( ( 64 % 8 ) == 0, "CCL_EVSEAcDcPower_ACPresentActivePower: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_EVSEAcDcPower_ACPresentActivePower::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    EVSE_MaximumPowerAsymmetryLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerShortish>( unpacker );
    EVSE_ACDCPower_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::EVSEACDCParameterID>( unpacker );
    EVSE_PresentActivePower = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerBipolar>( unpacker );
    EVSE_PresentActivePower_L2 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerBipolar>( unpacker );
    EVSE_PresentActivePower_L3 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerBipolar>( unpacker );
    return true;
}
bool InTechCCLProtocol::CCL_EVSEAcDcPower_ACPresentActivePower::operator==( const InTechCCLProtocol::CCL_EVSEAcDcPower_ACPresentActivePower& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_MaximumPowerAsymmetryLimit == other.EVSE_MaximumPowerAsymmetryLimit);
    isEqual = isEqual && (this->EVSE_ACDCPower_Mux == other.EVSE_ACDCPower_Mux);
    isEqual = isEqual && (this->EVSE_PresentActivePower == other.EVSE_PresentActivePower);
    isEqual = isEqual && (this->EVSE_PresentActivePower_L2 == other.EVSE_PresentActivePower_L2);
    isEqual = isEqual && (this->EVSE_PresentActivePower_L3 == other.EVSE_PresentActivePower_L3);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the 'AC TargetActivePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
//  All variants share the same PGN: 65291.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_EVSEAcDcPower_ACTargetActivePower::CCL_EVSEAcDcPower_ACTargetActivePower(HamJet::Types::InTechCCLTypes::Frequency evse_targetfrequency, HamJet::Types::InTechCCLTypes::PowerBipolar evse_targetactivepower, HamJet::Types::InTechCCLTypes::PowerBipolar evse_targetactivepower_l2, HamJet::Types::InTechCCLTypes::PowerBipolar evse_targetactivepower_l3)
{
    EVSE_TargetFrequency = evse_targetfrequency;
    EVSE_TargetActivePower = evse_targetactivepower;
    EVSE_TargetActivePower_L2 = evse_targetactivepower_l2;
    EVSE_TargetActivePower_L3 = evse_targetactivepower_l3;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_EVSEAcDcPower_ACTargetActivePower::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( EVSE_TargetFrequency, packer );
        HamJet::Types::PackInto( EVSE_ACDCPower_Mux, packer );
        HamJet::Types::PackInto( EVSE_TargetActivePower, packer );
        HamJet::Types::PackInto( EVSE_TargetActivePower_L2, packer );
        HamJet::Types::PackInto( EVSE_TargetActivePower_L3, packer );
        static_assert( ( 64 % 8 ) == 0, "CCL_EVSEAcDcPower_ACTargetActivePower: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_EVSEAcDcPower_ACTargetActivePower::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    EVSE_TargetFrequency = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Frequency>( unpacker );
    EVSE_ACDCPower_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::EVSEACDCParameterID>( unpacker );
    EVSE_TargetActivePower = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerBipolar>( unpacker );
    EVSE_TargetActivePower_L2 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerBipolar>( unpacker );
    EVSE_TargetActivePower_L3 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerBipolar>( unpacker );
    return true;
}
bool InTechCCLProtocol::CCL_EVSEAcDcPower_ACTargetActivePower::operator==( const InTechCCLProtocol::CCL_EVSEAcDcPower_ACTargetActivePower& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_TargetFrequency == other.EVSE_TargetFrequency);
    isEqual = isEqual && (this->EVSE_ACDCPower_Mux == other.EVSE_ACDCPower_Mux);
    isEqual = isEqual && (this->EVSE_TargetActivePower == other.EVSE_TargetActivePower);
    isEqual = isEqual && (this->EVSE_TargetActivePower_L2 == other.EVSE_TargetActivePower_L2);
    isEqual = isEqual && (this->EVSE_TargetActivePower_L3 == other.EVSE_TargetActivePower_L3);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes
//  
//  This is the 'AC TargetReactivePower' variant for the multiplexed PG 'CCL_EVSEAcDcPower'.
//  All variants share the same PGN: 65291.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'EVSE_ACDCPower_Mux': 0xff0b
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_EVSEAcDcPower_ACTargetReactivePower::CCL_EVSEAcDcPower_ACTargetReactivePower(HamJet::Types::InTechCCLTypes::PowerBipolar evse_targetreactivepower, HamJet::Types::InTechCCLTypes::PowerBipolar evse_targetreactivepower_l2, HamJet::Types::InTechCCLTypes::PowerBipolar evse_targetreactivepower_l3)
{
    EVSE_TargetReactivePower = evse_targetreactivepower;
    EVSE_TargetReactivePower_L2 = evse_targetreactivepower_l2;
    EVSE_TargetReactivePower_L3 = evse_targetreactivepower_l3;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_EVSEAcDcPower_ACTargetReactivePower::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        // 12 bit fill
        packer.Add( 0, 12 );
        HamJet::Types::PackInto( EVSE_ACDCPower_Mux, packer );
        HamJet::Types::PackInto( EVSE_TargetReactivePower, packer );
        HamJet::Types::PackInto( EVSE_TargetReactivePower_L2, packer );
        HamJet::Types::PackInto( EVSE_TargetReactivePower_L3, packer );
        static_assert( ( 64 % 8 ) == 0, "CCL_EVSEAcDcPower_ACTargetReactivePower: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_EVSEAcDcPower_ACTargetReactivePower::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    // 12 bit fill
    unpacker.Skip(12);
    EVSE_ACDCPower_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::EVSEACDCParameterID>( unpacker );
    EVSE_TargetReactivePower = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerBipolar>( unpacker );
    EVSE_TargetReactivePower_L2 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerBipolar>( unpacker );
    EVSE_TargetReactivePower_L3 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerBipolar>( unpacker );
    return true;
}
bool InTechCCLProtocol::CCL_EVSEAcDcPower_ACTargetReactivePower::operator==( const InTechCCLProtocol::CCL_EVSEAcDcPower_ACTargetReactivePower& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_ACDCPower_Mux == other.EVSE_ACDCPower_Mux);
    isEqual = isEqual && (this->EVSE_TargetReactivePower == other.EVSE_TargetReactivePower);
    isEqual = isEqual && (this->EVSE_TargetReactivePower_L2 == other.EVSE_TargetReactivePower_L2);
    isEqual = isEqual && (this->EVSE_TargetReactivePower_L3 == other.EVSE_TargetReactivePower_L3);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff0c
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_Vdv261::CCL_Vdv261(HamJet::Types::InTechCCLTypes::TimeInterval evse_vdv261_driveoff, HamJet::Types::InTechCCLTypes::EVSEPrecondition evse_vdv261_prec_dsrd, HamJet::Types::InTechCCLTypes::AirConditioningPrecondition evse_vdv261_prec_hvac, HamJet::Types::InTechCCLTypes::TemperatureAmbient evse_vdv261_ambienttemp)
{
    EVSE_VDV261_Driveoff = evse_vdv261_driveoff;
    EVSE_VDV261_Prec_Dsrd = evse_vdv261_prec_dsrd;
    EVSE_VDV261_Prec_Hvac = evse_vdv261_prec_hvac;
    EVSE_VDV261_Ambienttemp = evse_vdv261_ambienttemp;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_Vdv261::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( EVSE_VDV261_Driveoff, packer );
        HamJet::Types::PackInto( EVSE_VDV261_Prec_Dsrd, packer );
        HamJet::Types::PackInto( EVSE_VDV261_Prec_Hvac, packer );
        // 6 bit fill
        packer.Add( 0, 6 );
        HamJet::Types::PackInto( EVSE_VDV261_Ambienttemp, packer );
        //
        // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
        // 24 bit fill
        packer.Add( 0, 24 );
        static_assert( ( 64 % 8 ) == 0, "CCL_Vdv261: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_Vdv261::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 5 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    EVSE_VDV261_Driveoff = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::TimeInterval>( unpacker );
    EVSE_VDV261_Prec_Dsrd = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::EVSEPrecondition>( unpacker );
    EVSE_VDV261_Prec_Hvac = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::AirConditioningPrecondition>( unpacker );
    // 6 bit fill
    unpacker.Skip(6);
    EVSE_VDV261_Ambienttemp = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::TemperatureAmbient>( unpacker );
    if ( bufferLength < 8 )
    {
        // We're awl dun here...
        return true;
    }

    // Extension. The CCL requires us to enforce full single frames when we send, but doesn't do so itself. We need to accept PGs that are not full.
    //
    // 24 bit fill
    unpacker.Skip(24);
    return true;
}
bool InTechCCLProtocol::CCL_Vdv261::operator==( const InTechCCLProtocol::CCL_Vdv261& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EVSE_VDV261_Driveoff == other.EVSE_VDV261_Driveoff);
    isEqual = isEqual && (this->EVSE_VDV261_Prec_Dsrd == other.EVSE_VDV261_Prec_Dsrd);
    isEqual = isEqual && (this->EVSE_VDV261_Prec_Hvac == other.EVSE_VDV261_Prec_Hvac);
    isEqual = isEqual && (this->EVSE_VDV261_Ambienttemp == other.EVSE_VDV261_Ambienttemp);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff0d
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_TemperatureResistors::CCL_TemperatureResistors(HamJet::Types::InTechCCLTypes::Resistance ccl_pt1resistor, HamJet::Types::InTechCCLTypes::Resistance ccl_pt2resistor, HamJet::Types::InTechCCLTypes::Resistance ccl_pt3resistor, HamJet::Types::InTechCCLTypes::Resistance ccl_pt4resistor)
{
    CCL_Pt1Resistor = ccl_pt1resistor;
    CCL_Pt2Resistor = ccl_pt2resistor;
    CCL_Pt3Resistor = ccl_pt3resistor;
    CCL_Pt4Resistor = ccl_pt4resistor;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_TemperatureResistors::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( CCL_Pt1Resistor, packer );
        HamJet::Types::PackInto( CCL_Pt2Resistor, packer );
        HamJet::Types::PackInto( CCL_Pt3Resistor, packer );
        HamJet::Types::PackInto( CCL_Pt4Resistor, packer );
        static_assert( ( 64 % 8 ) == 0, "CCL_TemperatureResistors: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_TemperatureResistors::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    CCL_Pt1Resistor = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Resistance>( unpacker );
    CCL_Pt2Resistor = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Resistance>( unpacker );
    CCL_Pt3Resistor = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Resistance>( unpacker );
    CCL_Pt4Resistor = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Resistance>( unpacker );
    return true;
}
bool InTechCCLProtocol::CCL_TemperatureResistors::operator==( const InTechCCLProtocol::CCL_TemperatureResistors& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->CCL_Pt1Resistor == other.CCL_Pt1Resistor);
    isEqual = isEqual && (this->CCL_Pt2Resistor == other.CCL_Pt2Resistor);
    isEqual = isEqual && (this->CCL_Pt3Resistor == other.CCL_Pt3Resistor);
    isEqual = isEqual && (this->CCL_Pt4Resistor == other.CCL_Pt4Resistor);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes: 0xff10
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_ChargingValues::VCU_ChargingValues(HamJet::Types::InTechCCLTypes::CurrentBipolar vcu_evtargetcurrent, HamJet::Types::InTechCCLTypes::Voltage vcu_evtargetvoltage, HamJet::Types::InTechCCLTypes::StateOfCharge vcu_evsoc, HamJet::Types::InTechCCLTypes::VCUErrorNumber vcu_everror, HamJet::Types::InTechCCLTypes::BatteryEnergyBipolar vcu_evenergyrequest)
{
    VCU_EVTargetCurrent = vcu_evtargetcurrent;
    VCU_EVTargetVoltage = vcu_evtargetvoltage;
    VCU_EVSOC = vcu_evsoc;
    VCU_EVError = vcu_everror;
    VCU_EVEnergyRequest = vcu_evenergyrequest;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_ChargingValues::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( VCU_EVTargetCurrent, packer );
        HamJet::Types::PackInto( VCU_EVTargetVoltage, packer );
        HamJet::Types::PackInto( VCU_EVSOC, packer );
        HamJet::Types::PackInto( VCU_EVError, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        HamJet::Types::PackInto( VCU_EVEnergyRequest, packer );
        static_assert( ( 64 % 8 ) == 0, "VCU_ChargingValues: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_ChargingValues::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_EVTargetCurrent = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::CurrentBipolar>( unpacker );
    VCU_EVTargetVoltage = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Voltage>( unpacker );
    VCU_EVSOC = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::StateOfCharge>( unpacker );
    VCU_EVError = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::VCUErrorNumber>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    VCU_EVEnergyRequest = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::BatteryEnergyBipolar>( unpacker );
    return true;
}
bool InTechCCLProtocol::VCU_ChargingValues::operator==( const InTechCCLProtocol::VCU_ChargingValues& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_EVTargetCurrent == other.VCU_EVTargetCurrent);
    isEqual = isEqual && (this->VCU_EVTargetVoltage == other.VCU_EVTargetVoltage);
    isEqual = isEqual && (this->VCU_EVSOC == other.VCU_EVSOC);
    isEqual = isEqual && (this->VCU_EVError == other.VCU_EVError);
    isEqual = isEqual && (this->VCU_EVEnergyRequest == other.VCU_EVEnergyRequest);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes: 0xff11
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_LimitsSettings::VCU_LimitsSettings(HamJet::Types::InTechCCLTypes::CurrentHigh vcu_evmaximumcurrentlimit, HamJet::Types::InTechCCLTypes::PowerHigh vcu_evmaximumpowerlimit, HamJet::Types::InTechCCLTypes::Voltage vcu_evmaximumvoltagelimit, HamJet::Types::InTechCCLTypes::BatteryEnergy vcu_evenergycapacity)
{
    VCU_EVMaximumCurrentLimit = vcu_evmaximumcurrentlimit;
    VCU_EVMaximumPowerLimit = vcu_evmaximumpowerlimit;
    VCU_EVMaximumVoltageLimit = vcu_evmaximumvoltagelimit;
    VCU_EVEnergyCapacity = vcu_evenergycapacity;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_LimitsSettings::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( VCU_EVMaximumCurrentLimit, packer );
        HamJet::Types::PackInto( VCU_EVMaximumPowerLimit, packer );
        HamJet::Types::PackInto( VCU_EVMaximumVoltageLimit, packer );
        HamJet::Types::PackInto( VCU_EVEnergyCapacity, packer );
        static_assert( ( 64 % 8 ) == 0, "VCU_LimitsSettings: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_LimitsSettings::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_EVMaximumCurrentLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::CurrentHigh>( unpacker );
    VCU_EVMaximumPowerLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerHigh>( unpacker );
    VCU_EVMaximumVoltageLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Voltage>( unpacker );
    VCU_EVEnergyCapacity = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::BatteryEnergy>( unpacker );
    return true;
}
bool InTechCCLProtocol::VCU_LimitsSettings::operator==( const InTechCCLProtocol::VCU_LimitsSettings& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_EVMaximumCurrentLimit == other.VCU_EVMaximumCurrentLimit);
    isEqual = isEqual && (this->VCU_EVMaximumPowerLimit == other.VCU_EVMaximumPowerLimit);
    isEqual = isEqual && (this->VCU_EVMaximumVoltageLimit == other.VCU_EVMaximumVoltageLimit);
    isEqual = isEqual && (this->VCU_EVEnergyCapacity == other.VCU_EVEnergyCapacity);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes: 0xff12
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_ChargingPermission::VCU_ChargingPermission(bool vcu_lockpermission, bool vcu_unlockpermission, bool vcu_hvready, bool vcu_chargepermission, HamJet::Types::InTechCCLTypes::RestartSignal vcu_restartchargingcycle, bool vcu_pauserequest, bool vcu_renegotiation, HamJet::Types::InTechCCLTypes::SleepRequest vcu_sleeprequest, HamJet::Types::InTechCCLTypes::SilentRequest vcu_silentrequest, HamJet::Types::InTechCCLTypes::FakeDisconnectDemand vcu_fakedisconnect)
{
    VCU_LockPermission = vcu_lockpermission;
    VCU_UnlockPermission = vcu_unlockpermission;
    VCU_HVReady = vcu_hvready;
    VCU_ChargePermission = vcu_chargepermission;
    VCU_RestartChargingCycle = vcu_restartchargingcycle;
    VCU_PauseRequest = vcu_pauserequest;
    VCU_Renegotiation = vcu_renegotiation;
    VCU_SleepRequest = vcu_sleeprequest;
    VCU_SilentRequest = vcu_silentrequest;
    VCU_FakeDisconnect = vcu_fakedisconnect;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_ChargingPermission::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<bool, 1>( VCU_LockPermission, packer );
        HamJet::Types::PackInto<bool, 1>( VCU_UnlockPermission, packer );
        HamJet::Types::PackInto<bool, 1>( VCU_HVReady, packer );
        HamJet::Types::PackInto<bool, 1>( VCU_ChargePermission, packer );
        HamJet::Types::PackInto( VCU_RestartChargingCycle, packer );
        HamJet::Types::PackInto<bool, 1>( VCU_PauseRequest, packer );
        HamJet::Types::PackInto<bool, 1>( VCU_Renegotiation, packer );
        HamJet::Types::PackInto( VCU_SleepRequest, packer );
        HamJet::Types::PackInto( VCU_SilentRequest, packer );
        HamJet::Types::PackInto( VCU_FakeDisconnect, packer );
        // 50 bit fill
        packer.AddULong( 0, 50 );
        static_assert( ( 64 % 8 ) == 0, "VCU_ChargingPermission: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_ChargingPermission::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_LockPermission = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    VCU_UnlockPermission = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    VCU_HVReady = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    VCU_ChargePermission = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    VCU_RestartChargingCycle = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::RestartSignal>( unpacker );
    VCU_PauseRequest = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    VCU_Renegotiation = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    VCU_SleepRequest = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::SleepRequest>( unpacker );
    VCU_SilentRequest = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::SilentRequest>( unpacker );
    VCU_FakeDisconnect = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::FakeDisconnectDemand>( unpacker );
    // 50 bit fill
    unpacker.Skip(50);
    return true;
}
bool InTechCCLProtocol::VCU_ChargingPermission::operator==( const InTechCCLProtocol::VCU_ChargingPermission& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_LockPermission == other.VCU_LockPermission);
    isEqual = isEqual && (this->VCU_UnlockPermission == other.VCU_UnlockPermission);
    isEqual = isEqual && (this->VCU_HVReady == other.VCU_HVReady);
    isEqual = isEqual && (this->VCU_ChargePermission == other.VCU_ChargePermission);
    isEqual = isEqual && (this->VCU_RestartChargingCycle == other.VCU_RestartChargingCycle);
    isEqual = isEqual && (this->VCU_PauseRequest == other.VCU_PauseRequest);
    isEqual = isEqual && (this->VCU_Renegotiation == other.VCU_Renegotiation);
    isEqual = isEqual && (this->VCU_SleepRequest == other.VCU_SleepRequest);
    isEqual = isEqual && (this->VCU_SilentRequest == other.VCU_SilentRequest);
    isEqual = isEqual && (this->VCU_FakeDisconnect == other.VCU_FakeDisconnect);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes: 0xff13
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_EVEnergyOfferSchedule::VCU_EVEnergyOfferSchedule(HamJet::Types::InTechCCLTypes::TimeIntervalLong vcu_evpowerscheduleduration, HamJet::Types::InTechCCLTypes::PowerScheduleIndex vcu_evpowerscheduleindex, HamJet::Types::InTechCCLTypes::PowerBipolar vcu_evpowerschedulepower)
{
    VCU_EVPowerScheduleDuration = vcu_evpowerscheduleduration;
    VCU_EVPowerScheduleIndex = vcu_evpowerscheduleindex;
    VCU_EVPowerSchedulePower = vcu_evpowerschedulepower;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_EVEnergyOfferSchedule::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( VCU_EVPowerScheduleDuration, packer );
        HamJet::Types::PackInto( VCU_EVPowerScheduleIndex, packer );
        HamJet::Types::PackInto( VCU_EVPowerSchedulePower, packer );
        // 8 bit fill
        packer.Add( 0, 8 );
        static_assert( ( 64 % 8 ) == 0, "VCU_EVEnergyOfferSchedule: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_EVEnergyOfferSchedule::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_EVPowerScheduleDuration = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::TimeIntervalLong>( unpacker );
    VCU_EVPowerScheduleIndex = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerScheduleIndex>( unpacker );
    VCU_EVPowerSchedulePower = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerBipolar>( unpacker );
    // 8 bit fill
    unpacker.Skip(8);
    return true;
}
bool InTechCCLProtocol::VCU_EVEnergyOfferSchedule::operator==( const InTechCCLProtocol::VCU_EVEnergyOfferSchedule& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_EVPowerScheduleDuration == other.VCU_EVPowerScheduleDuration);
    isEqual = isEqual && (this->VCU_EVPowerScheduleIndex == other.VCU_EVPowerScheduleIndex);
    isEqual = isEqual && (this->VCU_EVPowerSchedulePower == other.VCU_EVPowerSchedulePower);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes: 0xff14
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_StateOfCharge::VCU_StateOfCharge(HamJet::Types::InTechCCLTypes::TimeIntervalLongish vcu_evremainingtimetobulksoc, HamJet::Types::InTechCCLTypes::Discrete vcu_evcabinconditioning, HamJet::Types::InTechCCLTypes::Discrete vcu_evressconditioning, HamJet::Types::InTechCCLTypes::StateOfCharge vcu_evbulksoc, HamJet::Types::InTechCCLTypes::TimeIntervalLongish vcu_evremainingtimetofullsoc, HamJet::Types::InTechCCLTypes::Discrete vcu_evbulkchargingcomplete, HamJet::Types::InTechCCLTypes::StateOfCharge vcu_evfullsoc)
{
    VCU_EVRemainingTimeToBulkSoC = vcu_evremainingtimetobulksoc;
    VCU_EVCabinConditioning = vcu_evcabinconditioning;
    VCU_EVRESSConditioning = vcu_evressconditioning;
    VCU_EVBulkSOC = vcu_evbulksoc;
    VCU_EVRemainingTimeToFullSoC = vcu_evremainingtimetofullsoc;
    VCU_EVBulkChargingComplete = vcu_evbulkchargingcomplete;
    VCU_EVFullSOC = vcu_evfullsoc;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_StateOfCharge::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( VCU_EVRemainingTimeToBulkSoC, packer );
        HamJet::Types::PackInto( VCU_EVCabinConditioning, packer );
        HamJet::Types::PackInto( VCU_EVRESSConditioning, packer );
        // 2 bit fill
        packer.Add( 0, 2 );
        HamJet::Types::PackInto( VCU_EVBulkSOC, packer );
        HamJet::Types::PackInto( VCU_EVRemainingTimeToFullSoC, packer );
        // 2 bit fill
        packer.Add( 0, 2 );
        HamJet::Types::PackInto( VCU_EVBulkChargingComplete, packer );
        // 2 bit fill
        packer.Add( 0, 2 );
        HamJet::Types::PackInto( VCU_EVFullSOC, packer );
        static_assert( ( 64 % 8 ) == 0, "VCU_StateOfCharge: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_StateOfCharge::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_EVRemainingTimeToBulkSoC = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::TimeIntervalLongish>( unpacker );
    VCU_EVCabinConditioning = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Discrete>( unpacker );
    VCU_EVRESSConditioning = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Discrete>( unpacker );
    // 2 bit fill
    unpacker.Skip(2);
    VCU_EVBulkSOC = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::StateOfCharge>( unpacker );
    VCU_EVRemainingTimeToFullSoC = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::TimeIntervalLongish>( unpacker );
    // 2 bit fill
    unpacker.Skip(2);
    VCU_EVBulkChargingComplete = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Discrete>( unpacker );
    // 2 bit fill
    unpacker.Skip(2);
    VCU_EVFullSOC = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::StateOfCharge>( unpacker );
    return true;
}
bool InTechCCLProtocol::VCU_StateOfCharge::operator==( const InTechCCLProtocol::VCU_StateOfCharge& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_EVRemainingTimeToBulkSoC == other.VCU_EVRemainingTimeToBulkSoC);
    isEqual = isEqual && (this->VCU_EVCabinConditioning == other.VCU_EVCabinConditioning);
    isEqual = isEqual && (this->VCU_EVRESSConditioning == other.VCU_EVRESSConditioning);
    isEqual = isEqual && (this->VCU_EVBulkSOC == other.VCU_EVBulkSOC);
    isEqual = isEqual && (this->VCU_EVRemainingTimeToFullSoC == other.VCU_EVRemainingTimeToFullSoC);
    isEqual = isEqual && (this->VCU_EVBulkChargingComplete == other.VCU_EVBulkChargingComplete);
    isEqual = isEqual && (this->VCU_EVFullSOC == other.VCU_EVFullSOC);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes: 0xff15
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_SafeSignals::VCU_SafeSignals(uint8_t vcu_crc, HamJet::Types::InTechCCLTypes::CounterShort vcu_sequencecounter, HamJet::Types::InTechCCLTypes::SwitchStateFeedback vcu_hvsw1state, HamJet::Types::InTechCCLTypes::SwitchStateFeedback vcu_hvsw2state, HamJet::Types::InTechCCLTypes::Voltage vcu_vehiclevoltage, HamJet::Types::InTechCCLTypes::Voltage vcu_inletvoltage, bool vcu_emergencyseparation)
{
    VCU_CRC = vcu_crc;
    VCU_SequenceCounter = vcu_sequencecounter;
    VCU_HVSW1State = vcu_hvsw1state;
    VCU_HVSW2State = vcu_hvsw2state;
    VCU_VehicleVoltage = vcu_vehiclevoltage;
    VCU_InletVoltage = vcu_inletvoltage;
    VCU_EmergencySeparation = vcu_emergencyseparation;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_SafeSignals::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint8_t, 8>( VCU_CRC, packer );
        HamJet::Types::PackInto( VCU_SequenceCounter, packer );
        HamJet::Types::PackInto( VCU_HVSW1State, packer );
        HamJet::Types::PackInto( VCU_HVSW2State, packer );
        HamJet::Types::PackInto( VCU_VehicleVoltage, packer );
        HamJet::Types::PackInto( VCU_InletVoltage, packer );
        HamJet::Types::PackInto<bool, 1>( VCU_EmergencySeparation, packer );
        // 7 bit fill
        packer.Add( 0, 7 );
        // 8 bit fill
        packer.Add( 0, 8 );
        static_assert( ( 64 % 8 ) == 0, "VCU_SafeSignals: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_SafeSignals::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_CRC = HamJet::Types::UnpackFrom<uint8_t, 8>( unpacker );
    VCU_SequenceCounter = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::CounterShort>( unpacker );
    VCU_HVSW1State = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::SwitchStateFeedback>( unpacker );
    VCU_HVSW2State = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::SwitchStateFeedback>( unpacker );
    VCU_VehicleVoltage = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Voltage>( unpacker );
    VCU_InletVoltage = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Voltage>( unpacker );
    VCU_EmergencySeparation = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 7 bit fill
    unpacker.Skip(7);
    // 8 bit fill
    unpacker.Skip(8);
    return true;
}
bool InTechCCLProtocol::VCU_SafeSignals::operator==( const InTechCCLProtocol::VCU_SafeSignals& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_CRC == other.VCU_CRC);
    isEqual = isEqual && (this->VCU_SequenceCounter == other.VCU_SequenceCounter);
    isEqual = isEqual && (this->VCU_HVSW1State == other.VCU_HVSW1State);
    isEqual = isEqual && (this->VCU_HVSW2State == other.VCU_HVSW2State);
    isEqual = isEqual && (this->VCU_VehicleVoltage == other.VCU_VehicleVoltage);
    isEqual = isEqual && (this->VCU_InletVoltage == other.VCU_InletVoltage);
    isEqual = isEqual && (this->VCU_EmergencySeparation == other.VCU_EmergencySeparation);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes: 0xff16
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_LEDControl::VCU_LEDControl(HamJet::Types::InTechCCLTypes::LEDBrightness vcu_led1pwm, HamJet::Types::InTechCCLTypes::LEDBrightness vcu_led2pwm, HamJet::Types::InTechCCLTypes::LEDBrightness vcu_led3pwm, HamJet::Types::InTechCCLTypes::LEDBrightness vcu_led4pwm)
{
    VCU_LED1PWM = vcu_led1pwm;
    VCU_LED2PWM = vcu_led2pwm;
    VCU_LED3PWM = vcu_led3pwm;
    VCU_LED4PWM = vcu_led4pwm;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_LEDControl::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( VCU_LED1PWM, packer );
        // 6 bit fill
        packer.Add( 0, 6 );
        HamJet::Types::PackInto( VCU_LED2PWM, packer );
        // 6 bit fill
        packer.Add( 0, 6 );
        HamJet::Types::PackInto( VCU_LED3PWM, packer );
        // 6 bit fill
        packer.Add( 0, 6 );
        HamJet::Types::PackInto( VCU_LED4PWM, packer );
        // 6 bit fill
        packer.Add( 0, 6 );
        static_assert( ( 64 % 8 ) == 0, "VCU_LEDControl: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_LEDControl::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_LED1PWM = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::LEDBrightness>( unpacker );
    // 6 bit fill
    unpacker.Skip(6);
    VCU_LED2PWM = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::LEDBrightness>( unpacker );
    // 6 bit fill
    unpacker.Skip(6);
    VCU_LED3PWM = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::LEDBrightness>( unpacker );
    // 6 bit fill
    unpacker.Skip(6);
    VCU_LED4PWM = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::LEDBrightness>( unpacker );
    // 6 bit fill
    unpacker.Skip(6);
    return true;
}
bool InTechCCLProtocol::VCU_LEDControl::operator==( const InTechCCLProtocol::VCU_LEDControl& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_LED1PWM == other.VCU_LED1PWM);
    isEqual = isEqual && (this->VCU_LED2PWM == other.VCU_LED2PWM);
    isEqual = isEqual && (this->VCU_LED3PWM == other.VCU_LED3PWM);
    isEqual = isEqual && (this->VCU_LED4PWM == other.VCU_LED4PWM);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes: 0xff17
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_EVCCID::VCU_EVCCID(uint64_t vcu_evccidfield)
{
    VCU_EVCCIDField = vcu_evccidfield;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_EVCCID::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<uint64_t, 64>( VCU_EVCCIDField, packer );
        static_assert( ( 64 % 8 ) == 0, "VCU_EVCCID: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_EVCCID::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_EVCCIDField = HamJet::Types::UnpackFrom<uint64_t, 64>( unpacker );
    return true;
}
bool InTechCCLProtocol::VCU_EVCCID::operator==( const InTechCCLProtocol::VCU_EVCCID& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_EVCCIDField == other.VCU_EVCCIDField);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the base variant for the multiplexed PG 'VCU_Vdv261'.
//  All variants share the same PGN: 65304.
//  When received, the actual variant must be determined using the multiplex discriminant field 'VCU_VDV261_Mux'.
//  This PG should not be sent directly.: 0xff18
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_Vdv261::VCU_Vdv261(HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID vcu_vdv261_mux)
{
    VCU_VDV261_Mux = vcu_vdv261_mux;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_Vdv261::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( VCU_VDV261_Mux, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        // 56 bit fill
        packer.AddULong( 0, 56 );
        static_assert( ( 64 % 8 ) == 0, "VCU_Vdv261: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_Vdv261::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_VDV261_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    // 56 bit fill
    unpacker.Skip(56);
    return true;
}
bool InTechCCLProtocol::VCU_Vdv261::operator==( const InTechCCLProtocol::VCU_Vdv261& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_VDV261_Mux == other.VCU_VDV261_Mux);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '0' variant for the multiplexed PG 'VCU_Vdv261'.
//  All variants share the same PGN: 65304.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_Vdv261_0::VCU_Vdv261_0(HamJet::Types::InTechCCLTypes::IDSegment vcu_vdv261_vin0)
{
    VCU_VDV261_Vin0 = vcu_vdv261_vin0;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_Vdv261_0::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( VCU_VDV261_Mux, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        HamJet::Types::PackInto( VCU_VDV261_Vin0, packer );
        static_assert( ( 64 % 8 ) == 0, "VCU_Vdv261_0: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_Vdv261_0::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_VDV261_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    VCU_VDV261_Vin0 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::IDSegment>( unpacker );
    return true;
}
bool InTechCCLProtocol::VCU_Vdv261_0::operator==( const InTechCCLProtocol::VCU_Vdv261_0& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_VDV261_Mux == other.VCU_VDV261_Mux);
    isEqual = isEqual && (this->VCU_VDV261_Vin0 == other.VCU_VDV261_Vin0);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '1' variant for the multiplexed PG 'VCU_Vdv261'.
//  All variants share the same PGN: 65304.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_Vdv261_1::VCU_Vdv261_1(HamJet::Types::InTechCCLTypes::IDSegment vcu_vdv261_vin1)
{
    VCU_VDV261_Vin1 = vcu_vdv261_vin1;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_Vdv261_1::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( VCU_VDV261_Mux, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        HamJet::Types::PackInto( VCU_VDV261_Vin1, packer );
        static_assert( ( 64 % 8 ) == 0, "VCU_Vdv261_1: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_Vdv261_1::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_VDV261_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    VCU_VDV261_Vin1 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::IDSegment>( unpacker );
    return true;
}
bool InTechCCLProtocol::VCU_Vdv261_1::operator==( const InTechCCLProtocol::VCU_Vdv261_1& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_VDV261_Mux == other.VCU_VDV261_Mux);
    isEqual = isEqual && (this->VCU_VDV261_Vin1 == other.VCU_VDV261_Vin1);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '2' variant for the multiplexed PG 'VCU_Vdv261'.
//  All variants share the same PGN: 65304.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_Vdv261_2::VCU_Vdv261_2(HamJet::Types::InTechCCLTypes::VDC261FinalIDSegmentTruncated vcu_vdv261_vin2, HamJet::Types::InTechCCLTypes::DistanceOdometer vcu_vdv261_odo)
{
    VCU_VDV261_Vin2 = vcu_vdv261_vin2;
    VCU_VDV261_Odo = vcu_vdv261_odo;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_Vdv261_2::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( VCU_VDV261_Mux, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        HamJet::Types::PackInto( VCU_VDV261_Vin2, packer );
        HamJet::Types::PackInto( VCU_VDV261_Odo, packer );
        static_assert( ( 64 % 8 ) == 0, "VCU_Vdv261_2: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_Vdv261_2::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_VDV261_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    VCU_VDV261_Vin2 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::VDC261FinalIDSegmentTruncated>( unpacker );
    VCU_VDV261_Odo = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::DistanceOdometer>( unpacker );
    return true;
}
bool InTechCCLProtocol::VCU_Vdv261_2::operator==( const InTechCCLProtocol::VCU_Vdv261_2& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_VDV261_Mux == other.VCU_VDV261_Mux);
    isEqual = isEqual && (this->VCU_VDV261_Vin2 == other.VCU_VDV261_Vin2);
    isEqual = isEqual && (this->VCU_VDV261_Odo == other.VCU_VDV261_Odo);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '3' variant for the multiplexed PG 'VCU_Vdv261'.
//  All variants share the same PGN: 65304.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_Vdv261_3::VCU_Vdv261_3(HamJet::Types::InTechCCLTypes::TimeIntervalShort vcu_vdv261_prec_reqtime, HamJet::Types::InTechCCLTypes::TimeIntervalShort vcu_vdv261_bat_reqtime, HamJet::Types::InTechCCLTypes::VDV261ChargeState vcu_vdv261_chrg_stat)
{
    VCU_VDV261_Prec_Reqtime = vcu_vdv261_prec_reqtime;
    VCU_VDV261_Bat_Reqtime = vcu_vdv261_bat_reqtime;
    VCU_VDV261_Chrg_Stat = vcu_vdv261_chrg_stat;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_Vdv261_3::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( VCU_VDV261_Mux, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        HamJet::Types::PackInto( VCU_VDV261_Prec_Reqtime, packer );
        HamJet::Types::PackInto( VCU_VDV261_Bat_Reqtime, packer );
        HamJet::Types::PackInto( VCU_VDV261_Chrg_Stat, packer );
        // 24 bit fill
        packer.Add( 0, 24 );
        static_assert( ( 64 % 8 ) == 0, "VCU_Vdv261_3: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_Vdv261_3::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_VDV261_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    VCU_VDV261_Prec_Reqtime = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::TimeIntervalShort>( unpacker );
    VCU_VDV261_Bat_Reqtime = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::TimeIntervalShort>( unpacker );
    VCU_VDV261_Chrg_Stat = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::VDV261ChargeState>( unpacker );
    // 24 bit fill
    unpacker.Skip(24);
    return true;
}
bool InTechCCLProtocol::VCU_Vdv261_3::operator==( const InTechCCLProtocol::VCU_Vdv261_3& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_VDV261_Mux == other.VCU_VDV261_Mux);
    isEqual = isEqual && (this->VCU_VDV261_Prec_Reqtime == other.VCU_VDV261_Prec_Reqtime);
    isEqual = isEqual && (this->VCU_VDV261_Bat_Reqtime == other.VCU_VDV261_Bat_Reqtime);
    isEqual = isEqual && (this->VCU_VDV261_Chrg_Stat == other.VCU_VDV261_Chrg_Stat);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '4' variant for the multiplexed PG 'VCU_Vdv261'.
//  All variants share the same PGN: 65304.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_VDV261_Mux': 0xff18
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_Vdv261_4::VCU_Vdv261_4(HamJet::Types::InTechCCLTypes::BatteryEnergyCoarse vcu_vdv261_prec_eamount, HamJet::Types::InTechCCLTypes::BatteryEnergyCoarse vcu_vdv261_bat_eamount)
{
    VCU_VDV261_Prec_Eamount = vcu_vdv261_prec_eamount;
    VCU_VDV261_Bat_Eamount = vcu_vdv261_bat_eamount;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_Vdv261_4::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( VCU_VDV261_Mux, packer );
        // 4 bit fill
        packer.Add( 0, 4 );
        HamJet::Types::PackInto( VCU_VDV261_Prec_Eamount, packer );
        HamJet::Types::PackInto( VCU_VDV261_Bat_Eamount, packer );
        // 24 bit fill
        packer.Add( 0, 24 );
        static_assert( ( 64 % 8 ) == 0, "VCU_Vdv261_4: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_Vdv261_4::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_VDV261_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::VDV261VehicleConditioningParameterID>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    VCU_VDV261_Prec_Eamount = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::BatteryEnergyCoarse>( unpacker );
    VCU_VDV261_Bat_Eamount = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::BatteryEnergyCoarse>( unpacker );
    // 24 bit fill
    unpacker.Skip(24);
    return true;
}
bool InTechCCLProtocol::VCU_Vdv261_4::operator==( const InTechCCLProtocol::VCU_Vdv261_4& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_VDV261_Mux == other.VCU_VDV261_Mux);
    isEqual = isEqual && (this->VCU_VDV261_Prec_Eamount == other.VCU_VDV261_Prec_Eamount);
    isEqual = isEqual && (this->VCU_VDV261_Bat_Eamount == other.VCU_VDV261_Bat_Eamount);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the base variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
//  All variants share the same PGN: 65305.
//  When received, the actual variant must be determined using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux'.
//  This PG should not be sent directly.: 0xff19
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_LimitSettings_ISO20::VCU_LimitSettings_ISO20(HamJet::Types::InTechCCLTypes::ISO1511820LimitSettingsParameterID vcu_limitsettings_iso20_mux)
{
    VCU_LimitSettings_ISO20_Mux = vcu_limitsettings_iso20_mux;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_LimitSettings_ISO20::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( VCU_LimitSettings_ISO20_Mux, packer );
        // 5 bit fill
        packer.Add( 0, 5 );
        // 56 bit fill
        packer.AddULong( 0, 56 );
        static_assert( ( 64 % 8 ) == 0, "VCU_LimitSettings_ISO20: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_LimitSettings_ISO20::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_LimitSettings_ISO20_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::ISO1511820LimitSettingsParameterID>( unpacker );
    // 5 bit fill
    unpacker.Skip(5);
    // 56 bit fill
    unpacker.Skip(56);
    return true;
}
bool InTechCCLProtocol::VCU_LimitSettings_ISO20::operator==( const InTechCCLProtocol::VCU_LimitSettings_ISO20& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_LimitSettings_ISO20_Mux == other.VCU_LimitSettings_ISO20_Mux);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '0' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
//  All variants share the same PGN: 65305.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_LimitSettings_ISO20_0::VCU_LimitSettings_ISO20_0(HamJet::Types::InTechCCLTypes::CurrentHigh vcu_evminimumdischargecurrentlim, HamJet::Types::InTechCCLTypes::PowerHigh vcu_evmaximumdischargepowerlimit, HamJet::Types::InTechCCLTypes::PowerHigh vcu_evminimumdischargepowerlimit)
{
    VCU_EVMinimumDischargeCurrentLim = vcu_evminimumdischargecurrentlim;
    VCU_EVMaximumDischargePowerLimit = vcu_evmaximumdischargepowerlimit;
    VCU_EVMinimumDischargePowerLimit = vcu_evminimumdischargepowerlimit;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_LimitSettings_ISO20_0::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( VCU_LimitSettings_ISO20_Mux, packer );
        // 5 bit fill
        packer.Add( 0, 5 );
        HamJet::Types::PackInto( VCU_EVMinimumDischargeCurrentLim, packer );
        HamJet::Types::PackInto( VCU_EVMaximumDischargePowerLimit, packer );
        HamJet::Types::PackInto( VCU_EVMinimumDischargePowerLimit, packer );
        // 8 bit fill
        packer.Add( 0, 8 );
        static_assert( ( 64 % 8 ) == 0, "VCU_LimitSettings_ISO20_0: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_LimitSettings_ISO20_0::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_LimitSettings_ISO20_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::ISO1511820LimitSettingsParameterID>( unpacker );
    // 5 bit fill
    unpacker.Skip(5);
    VCU_EVMinimumDischargeCurrentLim = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::CurrentHigh>( unpacker );
    VCU_EVMaximumDischargePowerLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerHigh>( unpacker );
    VCU_EVMinimumDischargePowerLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerHigh>( unpacker );
    // 8 bit fill
    unpacker.Skip(8);
    return true;
}
bool InTechCCLProtocol::VCU_LimitSettings_ISO20_0::operator==( const InTechCCLProtocol::VCU_LimitSettings_ISO20_0& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_LimitSettings_ISO20_Mux == other.VCU_LimitSettings_ISO20_Mux);
    isEqual = isEqual && (this->VCU_EVMinimumDischargeCurrentLim == other.VCU_EVMinimumDischargeCurrentLim);
    isEqual = isEqual && (this->VCU_EVMaximumDischargePowerLimit == other.VCU_EVMaximumDischargePowerLimit);
    isEqual = isEqual && (this->VCU_EVMinimumDischargePowerLimit == other.VCU_EVMinimumDischargePowerLimit);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '1' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
//  All variants share the same PGN: 65305.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_LimitSettings_ISO20_1::VCU_LimitSettings_ISO20_1(HamJet::Types::InTechCCLTypes::PowerHigh vcu_evmaximumpowerlimit_l2, HamJet::Types::InTechCCLTypes::PowerHigh vcu_evmaximumpowerlimit_l3, HamJet::Types::InTechCCLTypes::BatteryEnergyBipolarShortish vcu_evmaximumv2xenergyrequestlim)
{
    VCU_EVMaximumPowerLimit_L2 = vcu_evmaximumpowerlimit_l2;
    VCU_EVMaximumPowerLimit_L3 = vcu_evmaximumpowerlimit_l3;
    VCU_EVMaximumV2XEnergyRequestLim = vcu_evmaximumv2xenergyrequestlim;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_LimitSettings_ISO20_1::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( VCU_LimitSettings_ISO20_Mux, packer );
        // 5 bit fill
        packer.Add( 0, 5 );
        HamJet::Types::PackInto( VCU_EVMaximumPowerLimit_L2, packer );
        HamJet::Types::PackInto( VCU_EVMaximumPowerLimit_L3, packer );
        HamJet::Types::PackInto( VCU_EVMaximumV2XEnergyRequestLim, packer );
        // 1 bit fill
        packer.Add( 0, 1 );
        // 8 bit fill
        packer.Add( 0, 8 );
        static_assert( ( 64 % 8 ) == 0, "VCU_LimitSettings_ISO20_1: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_LimitSettings_ISO20_1::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_LimitSettings_ISO20_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::ISO1511820LimitSettingsParameterID>( unpacker );
    // 5 bit fill
    unpacker.Skip(5);
    VCU_EVMaximumPowerLimit_L2 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerHigh>( unpacker );
    VCU_EVMaximumPowerLimit_L3 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerHigh>( unpacker );
    VCU_EVMaximumV2XEnergyRequestLim = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::BatteryEnergyBipolarShortish>( unpacker );
    // 1 bit fill
    unpacker.Skip(1);
    // 8 bit fill
    unpacker.Skip(8);
    return true;
}
bool InTechCCLProtocol::VCU_LimitSettings_ISO20_1::operator==( const InTechCCLProtocol::VCU_LimitSettings_ISO20_1& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_LimitSettings_ISO20_Mux == other.VCU_LimitSettings_ISO20_Mux);
    isEqual = isEqual && (this->VCU_EVMaximumPowerLimit_L2 == other.VCU_EVMaximumPowerLimit_L2);
    isEqual = isEqual && (this->VCU_EVMaximumPowerLimit_L3 == other.VCU_EVMaximumPowerLimit_L3);
    isEqual = isEqual && (this->VCU_EVMaximumV2XEnergyRequestLim == other.VCU_EVMaximumV2XEnergyRequestLim);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '2' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
//  All variants share the same PGN: 65305.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_LimitSettings_ISO20_2::VCU_LimitSettings_ISO20_2(HamJet::Types::InTechCCLTypes::VoltageReducedRange vcu_evminimumvoltagelimit, HamJet::Types::InTechCCLTypes::BatteryEnergyBipolar vcu_evminimumenergyrequestlimit, HamJet::Types::InTechCCLTypes::Current vcu_evminimumcurrentlimit)
{
    VCU_EVMinimumVoltageLimit = vcu_evminimumvoltagelimit;
    VCU_EVMinimumEnergyRequestLimit = vcu_evminimumenergyrequestlimit;
    VCU_EVMinimumCurrentLimit = vcu_evminimumcurrentlimit;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_LimitSettings_ISO20_2::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( VCU_LimitSettings_ISO20_Mux, packer );
        // 5 bit fill
        packer.Add( 0, 5 );
        HamJet::Types::PackInto( VCU_EVMinimumVoltageLimit, packer );
        HamJet::Types::PackInto( VCU_EVMinimumEnergyRequestLimit, packer );
        HamJet::Types::PackInto( VCU_EVMinimumCurrentLimit, packer );
        // 8 bit fill
        packer.Add( 0, 8 );
        static_assert( ( 64 % 8 ) == 0, "VCU_LimitSettings_ISO20_2: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_LimitSettings_ISO20_2::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_LimitSettings_ISO20_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::ISO1511820LimitSettingsParameterID>( unpacker );
    // 5 bit fill
    unpacker.Skip(5);
    VCU_EVMinimumVoltageLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::VoltageReducedRange>( unpacker );
    VCU_EVMinimumEnergyRequestLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::BatteryEnergyBipolar>( unpacker );
    VCU_EVMinimumCurrentLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Current>( unpacker );
    // 8 bit fill
    unpacker.Skip(8);
    return true;
}
bool InTechCCLProtocol::VCU_LimitSettings_ISO20_2::operator==( const InTechCCLProtocol::VCU_LimitSettings_ISO20_2& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_LimitSettings_ISO20_Mux == other.VCU_LimitSettings_ISO20_Mux);
    isEqual = isEqual && (this->VCU_EVMinimumVoltageLimit == other.VCU_EVMinimumVoltageLimit);
    isEqual = isEqual && (this->VCU_EVMinimumEnergyRequestLimit == other.VCU_EVMinimumEnergyRequestLimit);
    isEqual = isEqual && (this->VCU_EVMinimumCurrentLimit == other.VCU_EVMinimumCurrentLimit);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '3' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
//  All variants share the same PGN: 65305.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_LimitSettings_ISO20_3::VCU_LimitSettings_ISO20_3(HamJet::Types::InTechCCLTypes::PowerHigh vcu_evminimumpowerlimit_l3, HamJet::Types::InTechCCLTypes::PowerHigh vcu_evminimumpowerlimit_l2, HamJet::Types::InTechCCLTypes::PowerHigh vcu_evminimumpowerlimit)
{
    VCU_EVMinimumPowerLimit_L3 = vcu_evminimumpowerlimit_l3;
    VCU_EVMinimumPowerLimit_L2 = vcu_evminimumpowerlimit_l2;
    VCU_EVMinimumPowerLimit = vcu_evminimumpowerlimit;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_LimitSettings_ISO20_3::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( VCU_LimitSettings_ISO20_Mux, packer );
        // 5 bit fill
        packer.Add( 0, 5 );
        HamJet::Types::PackInto( VCU_EVMinimumPowerLimit_L3, packer );
        HamJet::Types::PackInto( VCU_EVMinimumPowerLimit_L2, packer );
        HamJet::Types::PackInto( VCU_EVMinimumPowerLimit, packer );
        // 8 bit fill
        packer.Add( 0, 8 );
        static_assert( ( 64 % 8 ) == 0, "VCU_LimitSettings_ISO20_3: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_LimitSettings_ISO20_3::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_LimitSettings_ISO20_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::ISO1511820LimitSettingsParameterID>( unpacker );
    // 5 bit fill
    unpacker.Skip(5);
    VCU_EVMinimumPowerLimit_L3 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerHigh>( unpacker );
    VCU_EVMinimumPowerLimit_L2 = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerHigh>( unpacker );
    VCU_EVMinimumPowerLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::PowerHigh>( unpacker );
    // 8 bit fill
    unpacker.Skip(8);
    return true;
}
bool InTechCCLProtocol::VCU_LimitSettings_ISO20_3::operator==( const InTechCCLProtocol::VCU_LimitSettings_ISO20_3& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_LimitSettings_ISO20_Mux == other.VCU_LimitSettings_ISO20_Mux);
    isEqual = isEqual && (this->VCU_EVMinimumPowerLimit_L3 == other.VCU_EVMinimumPowerLimit_L3);
    isEqual = isEqual && (this->VCU_EVMinimumPowerLimit_L2 == other.VCU_EVMinimumPowerLimit_L2);
    isEqual = isEqual && (this->VCU_EVMinimumPowerLimit == other.VCU_EVMinimumPowerLimit);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes
//  
//  This is the '4' variant for the multiplexed PG 'VCU_LimitSettings_ISO20'.
//  All variants share the same PGN: 65305.
//  This PG should be sent directly, but the receiver must then determine the variant using the multiplex discriminant field 'VCU_LimitSettings_ISO20_Mux': 0xff19
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_LimitSettings_ISO20_4::VCU_LimitSettings_ISO20_4(HamJet::Types::InTechCCLTypes::BatteryEnergyBipolarShortish vcu_evminimumv2xenergyrequestlim, HamJet::Types::InTechCCLTypes::BatteryEnergyBipolar vcu_evmaximumenergyrequestlimit, HamJet::Types::InTechCCLTypes::CurrentHigh vcu_evmaximumdischargecurrentlim)
{
    VCU_EVMinimumV2XEnergyRequestLim = vcu_evminimumv2xenergyrequestlim;
    VCU_EVMaximumEnergyRequestLimit = vcu_evmaximumenergyrequestlimit;
    VCU_EVMaximumDischargeCurrentLim = vcu_evmaximumdischargecurrentlim;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_LimitSettings_ISO20_4::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( VCU_LimitSettings_ISO20_Mux, packer );
        // 5 bit fill
        packer.Add( 0, 5 );
        HamJet::Types::PackInto( VCU_EVMinimumV2XEnergyRequestLim, packer );
        // 1 bit fill
        packer.Add( 0, 1 );
        HamJet::Types::PackInto( VCU_EVMaximumEnergyRequestLimit, packer );
        HamJet::Types::PackInto( VCU_EVMaximumDischargeCurrentLim, packer );
        // 8 bit fill
        packer.Add( 0, 8 );
        static_assert( ( 64 % 8 ) == 0, "VCU_LimitSettings_ISO20_4: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_LimitSettings_ISO20_4::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_LimitSettings_ISO20_Mux = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::ISO1511820LimitSettingsParameterID>( unpacker );
    // 5 bit fill
    unpacker.Skip(5);
    VCU_EVMinimumV2XEnergyRequestLim = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::BatteryEnergyBipolarShortish>( unpacker );
    // 1 bit fill
    unpacker.Skip(1);
    VCU_EVMaximumEnergyRequestLimit = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::BatteryEnergyBipolar>( unpacker );
    VCU_EVMaximumDischargeCurrentLim = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::CurrentHigh>( unpacker );
    // 8 bit fill
    unpacker.Skip(8);
    return true;
}
bool InTechCCLProtocol::VCU_LimitSettings_ISO20_4::operator==( const InTechCCLProtocol::VCU_LimitSettings_ISO20_4& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_LimitSettings_ISO20_Mux == other.VCU_LimitSettings_ISO20_Mux);
    isEqual = isEqual && (this->VCU_EVMinimumV2XEnergyRequestLim == other.VCU_EVMinimumV2XEnergyRequestLim);
    isEqual = isEqual && (this->VCU_EVMaximumEnergyRequestLimit == other.VCU_EVMaximumEnergyRequestLimit);
    isEqual = isEqual && (this->VCU_EVMaximumDischargeCurrentLim == other.VCU_EVMaximumDischargeCurrentLim);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by VCU Nodes: 0xff1a
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::VCU_SecuritySettings::VCU_SecuritySettings(HamJet::Types::InTechCCLTypes::UnixTime vcu_securityunixtime)
{
    VCU_SecurityUnixTime = vcu_securityunixtime;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::VCU_SecuritySettings::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( VCU_SecurityUnixTime, packer );
        // 16 bit fill
        packer.Add( 0, 16 );
        static_assert( ( 64 % 8 ) == 0, "VCU_SecuritySettings: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::VCU_SecuritySettings::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    VCU_SecurityUnixTime = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::UnixTime>( unpacker );
    // 16 bit fill
    unpacker.Skip(16);
    return true;
}
bool InTechCCLProtocol::VCU_SecuritySettings::operator==( const InTechCCLProtocol::VCU_SecuritySettings& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VCU_SecurityUnixTime == other.VCU_SecurityUnixTime);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Sent by CCL Nodes: 0xff1b
//////////////////////////////////////////////////////////////////////////////

InTechCCLProtocol::CCL_ParameterChecksums::CCL_ParameterChecksums(HamJet::Types::InTechCCLTypes::Checksum32 ccl_parameterstructchecksum, HamJet::Types::InTechCCLTypes::Checksum32 ccl_parametervaluechecksum)
{
    CCL_ParameterStructChecksum = ccl_parameterstructchecksum;
    CCL_ParameterValueChecksum = ccl_parametervaluechecksum;
}

/// Encode the packable struct into a buffer.
///
int32_t InTechCCLProtocol::CCL_ParameterChecksums::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( CCL_ParameterStructChecksum, packer );
        HamJet::Types::PackInto( CCL_ParameterValueChecksum, packer );
        static_assert( ( 64 % 8 ) == 0, "CCL_ParameterChecksums: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool InTechCCLProtocol::CCL_ParameterChecksums::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 8 )
    {
        // Fail - message too small!
        return false;
    }

    if ( pbuffer == nullptr )
    {
        // Fail - message has no data!
        return false;
    }
    Unpacker unpacker(pbuffer, bufferLength);

    CCL_ParameterStructChecksum = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Checksum32>( unpacker );
    CCL_ParameterValueChecksum = HamJet::Types::UnpackFrom<HamJet::Types::InTechCCLTypes::Checksum32>( unpacker );
    return true;
}
bool InTechCCLProtocol::CCL_ParameterChecksums::operator==( const InTechCCLProtocol::CCL_ParameterChecksums& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->CCL_ParameterStructChecksum == other.CCL_ParameterStructChecksum);
    isEqual = isEqual && (this->CCL_ParameterValueChecksum == other.CCL_ParameterValueChecksum);
    return isEqual;
}



