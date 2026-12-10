/// Packing, unpacking and initialisation of structs for XC Protocol.
/// Protocol Version = 1.5
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/Protocol.cpp.tmpl -o ./Source/Generated/Protocol.cpp -d ../../Platform/XCTypes/Definitions/Types.xml Definitions/Protocol.xml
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

#include "XCProtocol/ProtocolDefinitions.h"
#include "XCProtocol/Protocol.h"


// Defines & Macros

// Types

// Local functions

using namespace HamJet::Protocols;
using namespace HamJet::Protocols::BaseProtocol;
using namespace HamJet::Data::Utilities;

bool HamJet::Protocols::XCProtocol::IsFastPacketPGN( PGNumber PGN )
{
    // We could use a switch here but we need multiple PGNs in the PGNumber enum with the same value:
    if (PGN == PGNSystemStatus)
    {
        return false;
    }
    if (PGN == PGNExternalControlInterface)
    {
        return false;
    }
    if (PGN == PGNAutopilotStatus)
    {
        return false;
    }
    if (PGN == PGNWaterjetSteeringStatus)
    {
        return false;
    }
    if (PGN == PGNWaterjetReverseStatus)
    {
        return false;
    }
    if (PGN == PGNThrustBearing)
    {
        return false;
    }
    if (PGN == PGNHydraulicPowerUnit)
    {
        return false;
    }
    if (PGN == PGNWaterjetControllerStatus)
    {
        return false;
    }
    if (PGN == PGNTransmissionStatus)
    {
        return false;
    }
    if (PGN == PGNShaftStatus)
    {
        return false;
    }
    if (PGN == PGNEngineStatus)
    {
        return false;
    }
    if (PGN == PGNEngineControllerStatus)
    {
        return false;
    }
    if (PGN == PGNSupplyStatus)
    {
        return false;
    }
    if (PGN == PGNAlarm)
    {
        return false;
    }
    if (PGN == PGNAlarmText)
    {
        return false;
    }
    if (PGN == PGNWaterjetSteeringDemand)
    {
        return false;
    }
    if (PGN == PGNWaterjetReverseDemand)
    {
        return false;
    }
    if (PGN == PGNEngineDemand)
    {
        return false;
    }
    if (PGN == PGNIdleRPMDemand)
    {
        return false;
    }
    if (PGN == PGNVesselThrustDemand)
    {
        return false;
    }
    if (PGN == PGNTransmissionDemand)
    {
        return false;
    }
    if (PGN == PGNTransferDemand)
    {
        return false;
    }
    if (PGN == PGNAlarmAcknowledge)
    {
        return false;
    }
    if (PGN == PGNControlSetFeedback)
    {
        return false;
    }
    if (PGN == PGNAdvancedControlStatus)
    {
        return false;
    }
    if (PGN == PGNAdvancedControlErrors)
    {
        return false;
    }
    if (PGN == PGNAdvancedControlGPSDynamics)
    {
        return false;
    }
    if (PGN == PGNAdvancedControlGPSPositionAndAccuracy)
    {
        return false;
    }
    if (PGN == PGNAdvancedControlDemand)
    {
        return false;
    }
    if (PGN == PGNVesselHeadingAndVelocityStatus)
    {
        return false;
    }
    if (PGN == PGNVesselHeadingAndVelocityDemand)
    {
        return false;
    }
    if (PGN == PGNVesselHeadingAndSurgeThrustDemand)
    {
        return false;
    }
    if (PGN == PGNVesselYawThrustAndVelocityDemand)
    {
        return false;
    }
    if (PGN == PGNElectricMachineDemand)
    {
        return false;
    }
    if (PGN == PGNElectricMachineFeedback)
    {
        return false;
    }
    if (PGN == PGNElectricalSystemFaults)
    {
        return false;
    }
    if (PGN == PGNElectricPropulsionFaults)
    {
        return false;
    }
    if (PGN == PGNEnergyStorageSystemStatus)
    {
        return false;
    }
    if (PGN == PGNElectricMachineDemandFlagBased)
    {
        return false;
    }
    if (PGN == PGNElectricMachineFeedbackFlagBased)
    {
        return false;
    }
    if (PGN == PGNDCLinkStatus)
    {
        return false;
    }
    if (PGN == PGNGensetStatus)
    {
        return false;
    }
    if (PGN == PGNGensetEngineStatus)
    {
        return false;
    }
    if (PGN == PGNGensetElectricMachineStatus)
    {
        return false;
    }
    if (PGN == PGNBatterySystemStatus)
    {
        return false;
    }
    if (PGN == PGNBatterySystemPowerStatus)
    {
        return false;
    }
    if (PGN == PGNBatterySystemEnvironmentStatus)
    {
        return false;
    }
    if (PGN == PGNBatteryStringGroupStatus)
    {
        return false;
    }
    if (PGN == PGNBatteryStringGroupFilterStatus)
    {
        return false;
    }
    if (PGN == PGNBatteryStringStatus)
    {
        return false;
    }
    if (PGN == PGNBatteryStringElectricalStatus)
    {
        return false;
    }
    if (PGN == PGNBatteryCellVoltages)
    {
        return false;
    }
    if (PGN == PGNBatteryCellStatus)
    {
        return false;
    }
    if (PGN == PGNHouseLoadStatus)
    {
        return false;
    }
    if (PGN == PGNHouseLoadFeedback)
    {
        return false;
    }
    if (PGN == PGNHouseLoadTransformerStatus)
    {
        return false;
    }
    if (PGN == PGNShoreChargingSystemStatus)
    {
        return false;
    }
    if (PGN == PGNShoreChargingInletStatus)
    {
        return false;
    }
    if (PGN == PGNShoreChargingInletElectricalStatus)
    {
        return false;
    }
    if (PGN == PGNShoreChargingInletTemperatureStatus)
    {
        return false;
    }
    if (PGN == PGNElectricConverterStatus)
    {
        return false;
    }
    if (PGN == PGNHighVoltagePowerSystemStatus)
    {
        return false;
    }
    if (PGN == PGNHybridPowertrainDemand)
    {
        return false;
    }
    if (PGN == PGNHybridPowertrainStatus)
    {
        return false;
    }
    if (PGN == PGNHybridPowertrainModeLimits)
    {
        return false;
    }
    if (PGN == PGNHybridPowertrainLimits)
    {
        return false;
    }
    if (PGN == PGNElectricMachineStatus)
    {
        return false;
    }
    if (PGN == PGNElectricMachineTemperatures)
    {
        return false;
    }
    if (PGN == PGNElectricRangeFeedback)
    {
        return false;
    }
    if (PGN == PGNElectricAndHybridVesselStatus)
    {
        return false;
    }
    if (PGN == PGNElectricAndHybridButtonInput)
    {
        return false;
    }
    if (PGN == PGNOperatorPositionButtonInput)
    {
        return false;
    }
    if (PGN == PGNOperatorPositionStatus)
    {
        return false;
    }
    if (PGN == PGNSubSystemReset)
    {
        return false;
    }
    if (PGN == PGNBatteryStackStatus)
    {
        return false;
    }
    if (PGN == PGNBatteryCellTemperatures)
    {
        return false;
    }
    if (PGN == PGNErrorPage)
    {
        return false;
    }
    // default:
    return false;
}

//////////////////////////////////////////////////////////////////////////////
//  : 0xff00
//////////////////////////////////////////////////////////////////////////////

XCProtocol::SystemStatus::SystemStatus(HamJet::Types::XCTypes::Address incontrol, bool locked, bool inbackup, bool insetup, bool alarmpresent, bool warningpresent, bool cautionpresent)
{
    InControl = incontrol;
    Locked = locked;
    InBackup = inbackup;
    InSetup = insetup;
    AlarmPresent = alarmpresent;
    WarningPresent = warningpresent;
    CautionPresent = cautionpresent;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::SystemStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( InControl, packer );
        HamJet::Types::PackInto<bool, 1>( Locked, packer );
        HamJet::Types::PackInto<bool, 1>( InBackup, packer );
        HamJet::Types::PackInto<bool, 1>( InSetup, packer );
        HamJet::Types::PackInto<bool, 1>( AlarmPresent, packer );
        HamJet::Types::PackInto<bool, 1>( WarningPresent, packer );
        HamJet::Types::PackInto<bool, 1>( CautionPresent, packer );
        // 50 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 50 );
        static_assert( ( 64 % 8 ) == 0, "SystemStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::SystemStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    InControl = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
    Locked = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    InBackup = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    InSetup = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    AlarmPresent = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    WarningPresent = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    CautionPresent = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 50 bit fill
    unpacker.Skip(50);
    return true;
}
bool XCProtocol::SystemStatus::operator==( const XCProtocol::SystemStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->InControl == other.InControl);
    isEqual = isEqual && (this->Locked == other.Locked);
    isEqual = isEqual && (this->InBackup == other.InBackup);
    isEqual = isEqual && (this->InSetup == other.InSetup);
    isEqual = isEqual && (this->AlarmPresent == other.AlarmPresent);
    isEqual = isEqual && (this->WarningPresent == other.WarningPresent);
    isEqual = isEqual && (this->CautionPresent == other.CautionPresent);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  This message represents the state of an External Control Interface.
//  This message is used by an external controller to detect the current control state and to help during transfer.: 0xff01
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ExternalControlInterface::ExternalControlInterface(bool incontrol, bool locked, bool onautopilot, bool transferok, bool onadvancedcontrol, bool ontest, bool onforcedlocal, bool demandtimeout, HamJet::Types::XCTypes::TransferDetail transferdetail, bool ondpi, bool onoverride)
{
    InControl = incontrol;
    Locked = locked;
    OnAutopilot = onautopilot;
    TransferOK = transferok;
    OnAdvancedControl = onadvancedcontrol;
    OnTest = ontest;
    OnForcedLocal = onforcedlocal;
    DemandTimeout = demandtimeout;
    TransferDetail = transferdetail;
    OnDPI = ondpi;
    OnOverride = onoverride;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ExternalControlInterface::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<bool, 1>( InControl, packer );
        HamJet::Types::PackInto<bool, 1>( Locked, packer );
        HamJet::Types::PackInto<bool, 1>( OnAutopilot, packer );
        HamJet::Types::PackInto<bool, 1>( TransferOK, packer );
        HamJet::Types::PackInto<bool, 1>( OnAdvancedControl, packer );
        HamJet::Types::PackInto<bool, 1>( OnTest, packer );
        HamJet::Types::PackInto<bool, 1>( OnForcedLocal, packer );
        HamJet::Types::PackInto<bool, 1>( DemandTimeout, packer );
        HamJet::Types::PackInto( TransferDetail, packer );
        HamJet::Types::PackInto<bool, 1>( OnDPI, packer );
        HamJet::Types::PackInto<bool, 1>( OnOverride, packer );
        // 46 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 46 );
        static_assert( ( 64 % 8 ) == 0, "ExternalControlInterface: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ExternalControlInterface::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    InControl = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    Locked = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    OnAutopilot = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    TransferOK = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    OnAdvancedControl = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    OnTest = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    OnForcedLocal = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    DemandTimeout = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    TransferDetail = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::TransferDetail>( unpacker );
    OnDPI = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    OnOverride = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 46 bit fill
    unpacker.Skip(46);
    return true;
}
bool XCProtocol::ExternalControlInterface::operator==( const XCProtocol::ExternalControlInterface& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->InControl == other.InControl);
    isEqual = isEqual && (this->Locked == other.Locked);
    isEqual = isEqual && (this->OnAutopilot == other.OnAutopilot);
    isEqual = isEqual && (this->TransferOK == other.TransferOK);
    isEqual = isEqual && (this->OnAdvancedControl == other.OnAdvancedControl);
    isEqual = isEqual && (this->OnTest == other.OnTest);
    isEqual = isEqual && (this->OnForcedLocal == other.OnForcedLocal);
    isEqual = isEqual && (this->DemandTimeout == other.DemandTimeout);
    isEqual = isEqual && (this->TransferDetail == other.TransferDetail);
    isEqual = isEqual && (this->OnDPI == other.OnDPI);
    isEqual = isEqual && (this->OnOverride == other.OnOverride);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Describes the state of the autopilot. Does not describe if the autopilot is currently in control.: 0xff02
//////////////////////////////////////////////////////////////////////////////

XCProtocol::AutopilotStatus::AutopilotStatus(HamJet::Types::XCTypes::Percentage order, HamJet::Types::XCTypes::Discrete engaged)
{
    Order = order;
    Engaged = engaged;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::AutopilotStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Order, packer );
        HamJet::Types::PackInto( Engaged, packer );
        // 46 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 46 );
        static_assert( ( 64 % 8 ) == 0, "AutopilotStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::AutopilotStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Order = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Percentage>( unpacker );
    Engaged = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    // 46 bit fill
    unpacker.Skip(46);
    return true;
}
bool XCProtocol::AutopilotStatus::operator==( const XCProtocol::AutopilotStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Order == other.Order);
    isEqual = isEqual && (this->Engaged == other.Engaged);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  : 0xff03
//////////////////////////////////////////////////////////////////////////////

XCProtocol::WaterjetSteeringStatus::WaterjetSteeringStatus(HamJet::Types::XCTypes::Percentage position)
{
    Position = position;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::WaterjetSteeringStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Position, packer );
        // 48 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 48 );
        static_assert( ( 64 % 8 ) == 0, "WaterjetSteeringStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::WaterjetSteeringStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Position = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Percentage>( unpacker );
    // 48 bit fill
    unpacker.Skip(48);
    return true;
}
bool XCProtocol::WaterjetSteeringStatus::operator==( const XCProtocol::WaterjetSteeringStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Position == other.Position);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  : 0xff04
//////////////////////////////////////////////////////////////////////////////

XCProtocol::WaterjetReverseStatus::WaterjetReverseStatus(HamJet::Types::XCTypes::Percentage position, HamJet::Types::XCTypes::PercentageSingleSided linearposition)
{
    Position = position;
    LinearPosition = linearposition;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::WaterjetReverseStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Position, packer );
        HamJet::Types::PackInto( LinearPosition, packer );
        // 32 bit fill
        packer.Add( 0xFFFFFFFFuL, 32 );
        static_assert( ( 64 % 8 ) == 0, "WaterjetReverseStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::WaterjetReverseStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Position = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Percentage>( unpacker );
    LinearPosition = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageSingleSided>( unpacker );
    // 32 bit fill
    unpacker.Skip(32);
    return true;
}
bool XCProtocol::WaterjetReverseStatus::operator==( const XCProtocol::WaterjetReverseStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Position == other.Position);
    isEqual = isEqual && (this->LinearPosition == other.LinearPosition);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Represents the state of the thrust bearing on the waterjet.: 0xff05
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ThrustBearing::ThrustBearing(HamJet::Types::XCTypes::PercentageShort oillevel, HamJet::Types::XCTypes::Temperature oiltemperature, HamJet::Types::XCTypes::Discrete oillevelok, HamJet::Types::XCTypes::Discrete oiltemperatureok, HamJet::Types::XCTypes::Discrete flowok)
{
    OilLevel = oillevel;
    OilTemperature = oiltemperature;
    OilLevelOK = oillevelok;
    OilTemperatureOK = oiltemperatureok;
    FlowOK = flowok;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ThrustBearing::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( OilLevel, packer );
        HamJet::Types::PackInto( OilTemperature, packer );
        HamJet::Types::PackInto( OilLevelOK, packer );
        HamJet::Types::PackInto( OilTemperatureOK, packer );
        HamJet::Types::PackInto( FlowOK, packer );
        // 42 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 42 );
        static_assert( ( 64 % 8 ) == 0, "ThrustBearing: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ThrustBearing::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    OilLevel = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageShort>( unpacker );
    OilTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Temperature>( unpacker );
    OilLevelOK = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    OilTemperatureOK = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    FlowOK = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    // 42 bit fill
    unpacker.Skip(42);
    return true;
}
bool XCProtocol::ThrustBearing::operator==( const XCProtocol::ThrustBearing& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->OilLevel == other.OilLevel);
    isEqual = isEqual && (this->OilTemperature == other.OilTemperature);
    isEqual = isEqual && (this->OilLevelOK == other.OilLevelOK);
    isEqual = isEqual && (this->OilTemperatureOK == other.OilTemperatureOK);
    isEqual = isEqual && (this->FlowOK == other.FlowOK);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  : 0xff06
//////////////////////////////////////////////////////////////////////////////

XCProtocol::HydraulicPowerUnit::HydraulicPowerUnit(HamJet::Types::XCTypes::PercentageShort oillevel, HamJet::Types::XCTypes::Temperature oiltemperature, HamJet::Types::XCTypes::Pressure oilpressure, HamJet::Types::XCTypes::Discrete oillevelok, HamJet::Types::XCTypes::Discrete oiltemperatureok, HamJet::Types::XCTypes::Discrete oilpressureok, HamJet::Types::XCTypes::Discrete powerpresent)
{
    OilLevel = oillevel;
    OilTemperature = oiltemperature;
    OilPressure = oilpressure;
    OilLevelOK = oillevelok;
    OilTemperatureOK = oiltemperatureok;
    OilPressureOK = oilpressureok;
    PowerPresent = powerpresent;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::HydraulicPowerUnit::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( OilLevel, packer );
        HamJet::Types::PackInto( OilTemperature, packer );
        HamJet::Types::PackInto( OilPressure, packer );
        HamJet::Types::PackInto( OilLevelOK, packer );
        HamJet::Types::PackInto( OilTemperatureOK, packer );
        HamJet::Types::PackInto( OilPressureOK, packer );
        HamJet::Types::PackInto( PowerPresent, packer );
        // 32 bit fill
        packer.Add( 0xFFFFFFFFuL, 32 );
        static_assert( ( 64 % 8 ) == 0, "HydraulicPowerUnit: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::HydraulicPowerUnit::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    OilLevel = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageShort>( unpacker );
    OilTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Temperature>( unpacker );
    OilPressure = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Pressure>( unpacker );
    OilLevelOK = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    OilTemperatureOK = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    OilPressureOK = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    PowerPresent = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    // 32 bit fill
    unpacker.Skip(32);
    return true;
}
bool XCProtocol::HydraulicPowerUnit::operator==( const XCProtocol::HydraulicPowerUnit& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->OilLevel == other.OilLevel);
    isEqual = isEqual && (this->OilTemperature == other.OilTemperature);
    isEqual = isEqual && (this->OilPressure == other.OilPressure);
    isEqual = isEqual && (this->OilLevelOK == other.OilLevelOK);
    isEqual = isEqual && (this->OilTemperatureOK == other.OilTemperatureOK);
    isEqual = isEqual && (this->OilPressureOK == other.OilPressureOK);
    isEqual = isEqual && (this->PowerPresent == other.PowerPresent);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Represents the state of the module controlling the waterjet.: 0xff07
//////////////////////////////////////////////////////////////////////////////

XCProtocol::WaterjetControllerStatus::WaterjetControllerStatus(bool inbackup, bool jetavailable, HamJet::Types::XCTypes::Discrete underlocalcontrol, HamJet::Types::XCTypes::Discrete waterjethasfault)
{
    InBackup = inbackup;
    JetAvailable = jetavailable;
    UnderLocalControl = underlocalcontrol;
    WaterjetHasFault = waterjethasfault;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::WaterjetControllerStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<bool, 1>( InBackup, packer );
        HamJet::Types::PackInto<bool, 1>( JetAvailable, packer );
        HamJet::Types::PackInto( UnderLocalControl, packer );
        HamJet::Types::PackInto( WaterjetHasFault, packer );
        // 58 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 58 );
        static_assert( ( 64 % 8 ) == 0, "WaterjetControllerStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::WaterjetControllerStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    InBackup = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    JetAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    UnderLocalControl = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    WaterjetHasFault = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    // 58 bit fill
    unpacker.Skip(58);
    return true;
}
bool XCProtocol::WaterjetControllerStatus::operator==( const XCProtocol::WaterjetControllerStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->InBackup == other.InBackup);
    isEqual = isEqual && (this->JetAvailable == other.JetAvailable);
    isEqual = isEqual && (this->UnderLocalControl == other.UnderLocalControl);
    isEqual = isEqual && (this->WaterjetHasFault == other.WaterjetHasFault);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  : 0xff08
//////////////////////////////////////////////////////////////////////////////

XCProtocol::TransmissionStatus::TransmissionStatus(HamJet::Types::XCTypes::TransmissionGear gear, HamJet::Types::XCTypes::Discrete shiftinhibit, bool shiftok, HamJet::Types::XCTypes::ShiftDetail shiftdetail)
{
    Gear = gear;
    ShiftInhibit = shiftinhibit;
    ShiftOK = shiftok;
    ShiftDetail = shiftdetail;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::TransmissionStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Gear, packer );
        HamJet::Types::PackInto( ShiftInhibit, packer );
        HamJet::Types::PackInto<bool, 1>( ShiftOK, packer );
        // 1 bit fill
        packer.Add( 0xFFFFFFFFuL, 1 );
        HamJet::Types::PackInto( ShiftDetail, packer );
        // 48 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 48 );
        static_assert( ( 64 % 8 ) == 0, "TransmissionStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::TransmissionStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Gear = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::TransmissionGear>( unpacker );
    ShiftInhibit = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    ShiftOK = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 1 bit fill
    unpacker.Skip(1);
    ShiftDetail = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ShiftDetail>( unpacker );
    // 48 bit fill
    unpacker.Skip(48);
    return true;
}
bool XCProtocol::TransmissionStatus::operator==( const XCProtocol::TransmissionStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Gear == other.Gear);
    isEqual = isEqual && (this->ShiftInhibit == other.ShiftInhibit);
    isEqual = isEqual && (this->ShiftOK == other.ShiftOK);
    isEqual = isEqual && (this->ShiftDetail == other.ShiftDetail);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  : 0xff09
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ShaftStatus::ShaftStatus(HamJet::Types::XCTypes::RPM speed, HamJet::Types::XCTypes::ShaftDirection direction, HamJet::Types::XCTypes::ShaftBrakeStatus shaftbrakestate, HamJet::Types::XCTypes::Discrete powerlimitisactive)
{
    Speed = speed;
    Direction = direction;
    ShaftBrakeState = shaftbrakestate;
    PowerLimitIsActive = powerlimitisactive;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ShaftStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Speed, packer );
        HamJet::Types::PackInto( Direction, packer );
        HamJet::Types::PackInto( ShaftBrakeState, packer );
        HamJet::Types::PackInto( PowerLimitIsActive, packer );
        // 39 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 39 );
        static_assert( ( 64 % 8 ) == 0, "ShaftStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ShaftStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Speed = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RPM>( unpacker );
    Direction = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ShaftDirection>( unpacker );
    ShaftBrakeState = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ShaftBrakeStatus>( unpacker );
    PowerLimitIsActive = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    // 39 bit fill
    unpacker.Skip(39);
    return true;
}
bool XCProtocol::ShaftStatus::operator==( const XCProtocol::ShaftStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Speed == other.Speed);
    isEqual = isEqual && (this->Direction == other.Direction);
    isEqual = isEqual && (this->ShaftBrakeState == other.ShaftBrakeState);
    isEqual = isEqual && (this->PowerLimitIsActive == other.PowerLimitIsActive);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Describes the state of an engine.: 0xff0a
//////////////////////////////////////////////////////////////////////////////

XCProtocol::EngineStatus::EngineStatus(HamJet::Types::XCTypes::RPM speed, HamJet::Types::XCTypes::Discrete running, HamJet::Types::XCTypes::Discrete warmup, HamJet::Types::XCTypes::Discrete underlocalcontrol)
{
    Speed = speed;
    Running = running;
    Warmup = warmup;
    UnderLocalControl = underlocalcontrol;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::EngineStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Speed, packer );
        HamJet::Types::PackInto( Running, packer );
        HamJet::Types::PackInto( Warmup, packer );
        HamJet::Types::PackInto( UnderLocalControl, packer );
        // 42 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 42 );
        static_assert( ( 64 % 8 ) == 0, "EngineStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::EngineStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Speed = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RPM>( unpacker );
    Running = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    Warmup = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    UnderLocalControl = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    // 42 bit fill
    unpacker.Skip(42);
    return true;
}
bool XCProtocol::EngineStatus::operator==( const XCProtocol::EngineStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Speed == other.Speed);
    isEqual = isEqual && (this->Running == other.Running);
    isEqual = isEqual && (this->Warmup == other.Warmup);
    isEqual = isEqual && (this->UnderLocalControl == other.UnderLocalControl);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Describes the state of the module controlling the engine.: 0xff0b
//////////////////////////////////////////////////////////////////////////////

XCProtocol::EngineControllerStatus::EngineControllerStatus(bool inshutdown, bool inbackup, HamJet::Types::XCTypes::Discrete startallowed)
{
    InShutdown = inshutdown;
    InBackup = inbackup;
    StartAllowed = startallowed;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::EngineControllerStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<bool, 1>( InShutdown, packer );
        HamJet::Types::PackInto<bool, 1>( InBackup, packer );
        HamJet::Types::PackInto( StartAllowed, packer );
        // 60 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 60 );
        static_assert( ( 64 % 8 ) == 0, "EngineControllerStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::EngineControllerStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    InShutdown = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    InBackup = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    StartAllowed = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    // 60 bit fill
    unpacker.Skip(60);
    return true;
}
bool XCProtocol::EngineControllerStatus::operator==( const XCProtocol::EngineControllerStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->InShutdown == other.InShutdown);
    isEqual = isEqual && (this->InBackup == other.InBackup);
    isEqual = isEqual && (this->StartAllowed == other.StartAllowed);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Describes the state of a power supply into one module.: 0xff0c
//////////////////////////////////////////////////////////////////////////////

XCProtocol::SupplyStatus::SupplyStatus(HamJet::Types::XCTypes::Voltage voltage, HamJet::Types::XCTypes::SupplySource source, HamJet::Types::XCTypes::Discrete voltageok)
{
    Voltage = voltage;
    Source = source;
    VoltageOK = voltageok;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::SupplyStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Voltage, packer );
        HamJet::Types::PackInto( Source, packer );
        HamJet::Types::PackInto( VoltageOK, packer );
        // 42 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 42 );
        static_assert( ( 64 % 8 ) == 0, "SupplyStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::SupplyStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Voltage = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Voltage>( unpacker );
    Source = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::SupplySource>( unpacker );
    VoltageOK = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    // 42 bit fill
    unpacker.Skip(42);
    return true;
}
bool XCProtocol::SupplyStatus::operator==( const XCProtocol::SupplyStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Voltage == other.Voltage);
    isEqual = isEqual && (this->Source == other.Source);
    isEqual = isEqual && (this->VoltageOK == other.VoltageOK);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  The alarm message represents one alarm on one module. An alarm is uniquely identified by the combination
//  of source module, code, sub-code, and origin.
//  Only one alarm with that combination may exist at any one time.: 0xff0d
//////////////////////////////////////////////////////////////////////////////

XCProtocol::Alarm::Alarm(HamJet::Types::XCTypes::AlarmCode code, HamJet::Types::XCTypes::AlarmSubcode subcode, HamJet::Types::XCTypes::AlarmOrigin origin, HamJet::Types::XCTypes::AlarmSeverity severity, bool acknowledged, bool cleared, bool silenced, bool retriggered)
{
    Code = code;
    Subcode = subcode;
    Origin = origin;
    Severity = severity;
    Acknowledged = acknowledged;
    Cleared = cleared;
    Silenced = silenced;
    Retriggered = retriggered;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::Alarm::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Code, packer );
        HamJet::Types::PackInto( Subcode, packer );
        HamJet::Types::PackInto( Origin, packer );
        HamJet::Types::PackInto( Severity, packer );
        HamJet::Types::PackInto<bool, 1>( Acknowledged, packer );
        HamJet::Types::PackInto<bool, 1>( Cleared, packer );
        HamJet::Types::PackInto<bool, 1>( Silenced, packer );
        HamJet::Types::PackInto<bool, 1>( Retriggered, packer );
        // 16 bit fill
        packer.Add( 0xFFFFFFFFuL, 16 );
        static_assert( ( 64 % 8 ) == 0, "Alarm: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::Alarm::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Code = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::AlarmCode>( unpacker );
    Subcode = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::AlarmSubcode>( unpacker );
    Origin = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::AlarmOrigin>( unpacker );
    Severity = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::AlarmSeverity>( unpacker );
    Acknowledged = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    Cleared = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    Silenced = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    Retriggered = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 16 bit fill
    unpacker.Skip(16);
    return true;
}
bool XCProtocol::Alarm::operator==( const XCProtocol::Alarm& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Code == other.Code);
    isEqual = isEqual && (this->Subcode == other.Subcode);
    isEqual = isEqual && (this->Origin == other.Origin);
    isEqual = isEqual && (this->Severity == other.Severity);
    isEqual = isEqual && (this->Acknowledged == other.Acknowledged);
    isEqual = isEqual && (this->Cleared == other.Cleared);
    isEqual = isEqual && (this->Silenced == other.Silenced);
    isEqual = isEqual && (this->Retriggered == other.Retriggered);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  The text of the alarm in an appropriate form to show the operator.
//  The text may be different for a different code, sub-code, source address, or origin.
//  The module will provide text in only one language. It is the responsibility of the external
//  controller to translate this into the appropriate language for the operator.: 0xff0e
//////////////////////////////////////////////////////////////////////////////

XCProtocol::AlarmText::AlarmText(HamJet::Types::XCTypes::AlarmCode code, HamJet::Types::XCTypes::AlarmSubcode subcode, HamJet::Types::XCTypes::AlarmOrigin origin, HamJet::RTE::Collections::Blob* text)
{
    Code = code;
    Subcode = subcode;
    Origin = origin;
    if ( text != nullptr )
    {
        Text.Set( text->WritableData(), text->Count() );
    }
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::AlarmText::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Code, packer );
        HamJet::Types::PackInto( Subcode, packer );
        HamJet::Types::PackInto( Origin, packer );
        if ( !Text.IsEmpty() )
        {
            for ( uint32_t i = 0; i < Text.Count(); i++ )
            {
                packer.Add( Text.Byte(i), 8 );
            }
        }
        static_assert( ( 40 % 8 ) == 0, "AlarmText: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::AlarmText::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Code = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::AlarmCode>( unpacker );
    Subcode = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::AlarmSubcode>( unpacker );
    Origin = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::AlarmOrigin>( unpacker );
    if ( !Text.IsEmpty() )
    {
        uint32_t count = 0;
        while ( ( count < Text.Count() ) && ( (unpacker.RemainingBits()) >= 8 ) )
        {
            Text.SetByte( count, static_cast<uint8_t>(unpacker.Get(8)) );
            count++;
        }
        Text.Truncate( count );
    }
    else
    {
        Text.Set( const_cast<uint8_t*>(unpacker.Peek()), unpacker.Remaining() );
    }
    return true;
}
bool XCProtocol::AlarmText::operator==( const XCProtocol::AlarmText& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Code == other.Code);
    isEqual = isEqual && (this->Subcode == other.Subcode);
    isEqual = isEqual && (this->Origin == other.Origin);
    isEqual = isEqual && this->Text.Count() == other.Text.Count();
    isEqual = isEqual && ( memcmp( this->Text.Data(), other.Text.Data(), this->Text.Count() ) == 0 );
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Controls the steering nozzle position.: 0xff0f
//////////////////////////////////////////////////////////////////////////////

XCProtocol::WaterjetSteeringDemand::WaterjetSteeringDemand(HamJet::Types::XCTypes::Address target, HamJet::Types::XCTypes::Percentage position)
{
    Target = target;
    Position = position;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::WaterjetSteeringDemand::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Target, packer );
        HamJet::Types::PackInto( Position, packer );
        // 40 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 40 );
        static_assert( ( 64 % 8 ) == 0, "WaterjetSteeringDemand: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::WaterjetSteeringDemand::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Target = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
    Position = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Percentage>( unpacker );
    // 40 bit fill
    unpacker.Skip(40);
    return true;
}
bool XCProtocol::WaterjetSteeringDemand::operator==( const XCProtocol::WaterjetSteeringDemand& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Target == other.Target);
    isEqual = isEqual && (this->Position == other.Position);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Controls the reverse duct position.: 0xff10
//////////////////////////////////////////////////////////////////////////////

XCProtocol::WaterjetReverseDemand::WaterjetReverseDemand(HamJet::Types::XCTypes::Address target, HamJet::Types::XCTypes::Percentage position)
{
    Target = target;
    Position = position;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::WaterjetReverseDemand::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Target, packer );
        HamJet::Types::PackInto( Position, packer );
        // 40 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 40 );
        static_assert( ( 64 % 8 ) == 0, "WaterjetReverseDemand: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::WaterjetReverseDemand::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Target = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
    Position = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Percentage>( unpacker );
    // 40 bit fill
    unpacker.Skip(40);
    return true;
}
bool XCProtocol::WaterjetReverseDemand::operator==( const XCProtocol::WaterjetReverseDemand& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Target == other.Target);
    isEqual = isEqual && (this->Position == other.Position);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Controls the engine throttle.: 0xff11
//////////////////////////////////////////////////////////////////////////////

XCProtocol::EngineDemand::EngineDemand(HamJet::Types::XCTypes::Address target, HamJet::Types::XCTypes::PercentageSingleSided position)
{
    Target = target;
    Position = position;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::EngineDemand::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Target, packer );
        HamJet::Types::PackInto( Position, packer );
        // 40 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 40 );
        static_assert( ( 64 % 8 ) == 0, "EngineDemand: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::EngineDemand::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Target = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
    Position = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageSingleSided>( unpacker );
    // 40 bit fill
    unpacker.Skip(40);
    return true;
}
bool XCProtocol::EngineDemand::operator==( const XCProtocol::EngineDemand& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Target == other.Target);
    isEqual = isEqual && (this->Position == other.Position);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Controls the Idle RPM for all Engines.: 0xff1c
//////////////////////////////////////////////////////////////////////////////

XCProtocol::IdleRPMDemand::IdleRPMDemand(HamJet::Types::XCTypes::PercentageSingleSided idle)
{
    Idle = idle;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::IdleRPMDemand::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Idle, packer );
        // 48 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 48 );
        static_assert( ( 64 % 8 ) == 0, "IdleRPMDemand: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::IdleRPMDemand::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Idle = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageSingleSided>( unpacker );
    // 48 bit fill
    unpacker.Skip(48);
    return true;
}
bool XCProtocol::IdleRPMDemand::operator==( const XCProtocol::IdleRPMDemand& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Idle == other.Idle);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Controls the overall thrust on the boat by appropriately setting the
//  steering, reverse, and throttle positions on all engines and waterjets.
//  
//  The vessel thrust demand is limited to the manoeuvring thrust envelope intended
//  for low speed manoeuvring of the vessel.
//  
//  This thrust may be an approximation, may be non-linear, and may require
//  calibration of the vessel at commissioning time. Contact your HamiltonJet
//  representative for details on the implementation and your vessel.: 0xff12
//////////////////////////////////////////////////////////////////////////////

XCProtocol::VesselThrustDemand::VesselThrustDemand(HamJet::Types::XCTypes::Percentage surge, HamJet::Types::XCTypes::Percentage sway, HamJet::Types::XCTypes::Percentage yaw)
{
    Surge = surge;
    Sway = sway;
    Yaw = yaw;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::VesselThrustDemand::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Surge, packer );
        HamJet::Types::PackInto( Sway, packer );
        HamJet::Types::PackInto( Yaw, packer );
        // 16 bit fill
        packer.Add( 0xFFFFFFFFuL, 16 );
        static_assert( ( 64 % 8 ) == 0, "VesselThrustDemand: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::VesselThrustDemand::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Surge = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Percentage>( unpacker );
    Sway = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Percentage>( unpacker );
    Yaw = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Percentage>( unpacker );
    // 16 bit fill
    unpacker.Skip(16);
    return true;
}
bool XCProtocol::VesselThrustDemand::operator==( const XCProtocol::VesselThrustDemand& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Surge == other.Surge);
    isEqual = isEqual && (this->Sway == other.Sway);
    isEqual = isEqual && (this->Yaw == other.Yaw);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Controls the gear on a transmission. The gear may not change if the interlocks are present.: 0xff13
//////////////////////////////////////////////////////////////////////////////

XCProtocol::TransmissionDemand::TransmissionDemand(HamJet::Types::XCTypes::Address target, HamJet::Types::XCTypes::TransmissionGear position)
{
    Target = target;
    Position = position;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::TransmissionDemand::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Target, packer );
        HamJet::Types::PackInto( Position, packer );
        // 52 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 52 );
        static_assert( ( 64 % 8 ) == 0, "TransmissionDemand: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::TransmissionDemand::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Target = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
    Position = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::TransmissionGear>( unpacker );
    // 52 bit fill
    unpacker.Skip(52);
    return true;
}
bool XCProtocol::TransmissionDemand::operator==( const XCProtocol::TransmissionDemand& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Target == other.Target);
    isEqual = isEqual && (this->Position == other.Position);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Represents the requested state of transfer and the intended control
//  location. Sent by the external controller to take control, lock, and to engage and
//  disengage the autopilot.
//  
//  An interlock may stop control from transferring. The external system should monitor
//  the `Transfer detail` field in the External Control Interface message for the deny
//  reason.: 0xff14
//////////////////////////////////////////////////////////////////////////////

XCProtocol::TransferDemand::TransferDemand(bool takecontrol, bool lockcontrol, bool autopilotallowed)
{
    TakeControl = takecontrol;
    LockControl = lockcontrol;
    AutopilotAllowed = autopilotallowed;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::TransferDemand::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<bool, 1>( TakeControl, packer );
        HamJet::Types::PackInto<bool, 1>( LockControl, packer );
        HamJet::Types::PackInto<bool, 1>( AutopilotAllowed, packer );
        // 61 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 61 );
        static_assert( ( 64 % 8 ) == 0, "TransferDemand: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::TransferDemand::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    TakeControl = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    LockControl = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    AutopilotAllowed = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 61 bit fill
    unpacker.Skip(61);
    return true;
}
bool XCProtocol::TransferDemand::operator==( const XCProtocol::TransferDemand& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->TakeControl == other.TakeControl);
    isEqual = isEqual && (this->LockControl == other.LockControl);
    isEqual = isEqual && (this->AutopilotAllowed == other.AutopilotAllowed);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Acknowledges an alarm. Sent by the external controller.
//  If sent to the global address, acknowledges all alarms of this code and sub code.: 0xff15
//////////////////////////////////////////////////////////////////////////////

XCProtocol::AlarmAcknowledge::AlarmAcknowledge(HamJet::Types::XCTypes::Address target, HamJet::Types::XCTypes::AlarmCode code, HamJet::Types::XCTypes::AlarmSubcode subcode, HamJet::Types::XCTypes::AlarmOrigin origin)
{
    Target = target;
    Code = code;
    Subcode = subcode;
    Origin = origin;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::AlarmAcknowledge::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Target, packer );
        HamJet::Types::PackInto( Code, packer );
        HamJet::Types::PackInto( Subcode, packer );
        HamJet::Types::PackInto( Origin, packer );
        // 16 bit fill
        packer.Add( 0xFFFFFFFFuL, 16 );
        static_assert( ( 64 % 8 ) == 0, "AlarmAcknowledge: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::AlarmAcknowledge::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Target = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
    Code = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::AlarmCode>( unpacker );
    Subcode = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::AlarmSubcode>( unpacker );
    Origin = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::AlarmOrigin>( unpacker );
    // 16 bit fill
    unpacker.Skip(16);
    return true;
}
bool XCProtocol::AlarmAcknowledge::operator==( const XCProtocol::AlarmAcknowledge& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Target == other.Target);
    isEqual = isEqual && (this->Code == other.Code);
    isEqual = isEqual && (this->Subcode == other.Subcode);
    isEqual = isEqual && (this->Origin == other.Origin);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Represents the current state of a control set from a defined operating position.: 0xff3c
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ControlSetFeedback::ControlSetFeedback(HamJet::Types::XCTypes::ControlStation controlstation, HamJet::Types::XCTypes::OperatorPosition operatorposition, HamJet::Types::XCTypes::ControlSet controlset, bool incontrol, bool locked, bool threeaxis, HamJet::Types::XCTypes::PercentageShortish position0, HamJet::Types::XCTypes::PercentageShortish position1, HamJet::Types::XCTypes::PercentageShortish position2, HamJet::Types::XCTypes::PercentageShortish position3, HamJet::Types::XCTypes::PercentageShortish position4)
{
    ControlStation = controlstation;
    OperatorPosition = operatorposition;
    ControlSet = controlset;
    InControl = incontrol;
    Locked = locked;
    ThreeAxis = threeaxis;
    Position0 = position0;
    Position1 = position1;
    Position2 = position2;
    Position3 = position3;
    Position4 = position4;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ControlSetFeedback::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( ControlStation, packer );
        HamJet::Types::PackInto( OperatorPosition, packer );
        HamJet::Types::PackInto( ControlSet, packer );
        HamJet::Types::PackInto<bool, 1>( InControl, packer );
        HamJet::Types::PackInto<bool, 1>( Locked, packer );
        HamJet::Types::PackInto<bool, 1>( ThreeAxis, packer );
        // 2 bit fill
        packer.Add( 0xFFFFFFFFuL, 2 );
        HamJet::Types::PackInto( Position0, packer );
        HamJet::Types::PackInto( Position1, packer );
        HamJet::Types::PackInto( Position2, packer );
        HamJet::Types::PackInto( Position3, packer );
        HamJet::Types::PackInto( Position4, packer );
        static_assert( ( 64 % 8 ) == 0, "ControlSetFeedback: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ControlSetFeedback::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    ControlStation = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ControlStation>( unpacker );
    OperatorPosition = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::OperatorPosition>( unpacker );
    ControlSet = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ControlSet>( unpacker );
    InControl = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    Locked = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    ThreeAxis = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 2 bit fill
    unpacker.Skip(2);
    Position0 = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageShortish>( unpacker );
    Position1 = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageShortish>( unpacker );
    Position2 = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageShortish>( unpacker );
    Position3 = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageShortish>( unpacker );
    Position4 = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageShortish>( unpacker );
    return true;
}
bool XCProtocol::ControlSetFeedback::operator==( const XCProtocol::ControlSetFeedback& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->ControlStation == other.ControlStation);
    isEqual = isEqual && (this->OperatorPosition == other.OperatorPosition);
    isEqual = isEqual && (this->ControlSet == other.ControlSet);
    isEqual = isEqual && (this->InControl == other.InControl);
    isEqual = isEqual && (this->Locked == other.Locked);
    isEqual = isEqual && (this->ThreeAxis == other.ThreeAxis);
    isEqual = isEqual && (this->Position0 == other.Position0);
    isEqual = isEqual && (this->Position1 == other.Position1);
    isEqual = isEqual && (this->Position2 == other.Position2);
    isEqual = isEqual && (this->Position3 == other.Position3);
    isEqual = isEqual && (this->Position4 == other.Position4);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  This message describes the state of the Advanced Control.: 0xff17
//////////////////////////////////////////////////////////////////////////////

XCProtocol::AdvancedControlStatus::AdvancedControlStatus(bool advancedcontrolok, HamJet::Types::XCTypes::AdvancedControlMode advancedcontrolmode, HamJet::Types::XCTypes::SensorStatus sensorstatus, HamJet::Types::XCTypes::ControlStatus controlstatus, HamJet::Types::XCTypes::AdvancedControlDetail advancedcontroldetail)
{
    AdvancedControlOK = advancedcontrolok;
    AdvancedControlMode = advancedcontrolmode;
    SensorStatus = sensorstatus;
    ControlStatus = controlstatus;
    AdvancedControlDetail = advancedcontroldetail;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::AdvancedControlStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<bool, 1>( AdvancedControlOK, packer );
        // 7 bit fill
        packer.Add( 0xFFFFFFFFuL, 7 );
        HamJet::Types::PackInto( AdvancedControlMode, packer );
        HamJet::Types::PackInto( SensorStatus, packer );
        HamJet::Types::PackInto( ControlStatus, packer );
        HamJet::Types::PackInto( AdvancedControlDetail, packer );
        // 24 bit fill
        packer.Add( 0xFFFFFFFFuL, 24 );
        static_assert( ( 64 % 8 ) == 0, "AdvancedControlStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::AdvancedControlStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    AdvancedControlOK = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 7 bit fill
    unpacker.Skip(7);
    AdvancedControlMode = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::AdvancedControlMode>( unpacker );
    SensorStatus = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::SensorStatus>( unpacker );
    ControlStatus = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ControlStatus>( unpacker );
    AdvancedControlDetail = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::AdvancedControlDetail>( unpacker );
    // 24 bit fill
    unpacker.Skip(24);
    return true;
}
bool XCProtocol::AdvancedControlStatus::operator==( const XCProtocol::AdvancedControlStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->AdvancedControlOK == other.AdvancedControlOK);
    isEqual = isEqual && (this->AdvancedControlMode == other.AdvancedControlMode);
    isEqual = isEqual && (this->SensorStatus == other.SensorStatus);
    isEqual = isEqual && (this->ControlStatus == other.ControlStatus);
    isEqual = isEqual && (this->AdvancedControlDetail == other.AdvancedControlDetail);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  This message outputs the errors in the internal control loop.: 0xff18
//////////////////////////////////////////////////////////////////////////////

XCProtocol::AdvancedControlErrors::AdvancedControlErrors(HamJet::Types::XCTypes::ErrorDistance errorsurge, HamJet::Types::XCTypes::ErrorDistance errorsway, HamJet::Types::XCTypes::ErrorAngular erroryaw)
{
    ErrorSurge = errorsurge;
    ErrorSway = errorsway;
    ErrorYaw = erroryaw;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::AdvancedControlErrors::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( ErrorSurge, packer );
        HamJet::Types::PackInto( ErrorSway, packer );
        HamJet::Types::PackInto( ErrorYaw, packer );
        // 16 bit fill
        packer.Add( 0xFFFFFFFFuL, 16 );
        static_assert( ( 64 % 8 ) == 0, "AdvancedControlErrors: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::AdvancedControlErrors::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    ErrorSurge = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ErrorDistance>( unpacker );
    ErrorSway = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ErrorDistance>( unpacker );
    ErrorYaw = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ErrorAngular>( unpacker );
    // 16 bit fill
    unpacker.Skip(16);
    return true;
}
bool XCProtocol::AdvancedControlErrors::operator==( const XCProtocol::AdvancedControlErrors& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->ErrorSurge == other.ErrorSurge);
    isEqual = isEqual && (this->ErrorSway == other.ErrorSway);
    isEqual = isEqual && (this->ErrorYaw == other.ErrorYaw);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  This message outputs the dynamic information from the GPS.: 0xff19
//////////////////////////////////////////////////////////////////////////////

XCProtocol::AdvancedControlGPSDynamics::AdvancedControlGPSDynamics(HamJet::Types::XCTypes::Velocity gpsvelocitynorth, HamJet::Types::XCTypes::Velocity gpsvelocityeast, HamJet::Types::XCTypes::Heading gpsheading, HamJet::Types::XCTypes::RateOfTurn gpsrateofturn)
{
    GPSVelocityNorth = gpsvelocitynorth;
    GPSVelocityEast = gpsvelocityeast;
    GPSHeading = gpsheading;
    GPSRateOfTurn = gpsrateofturn;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::AdvancedControlGPSDynamics::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( GPSVelocityNorth, packer );
        HamJet::Types::PackInto( GPSVelocityEast, packer );
        HamJet::Types::PackInto( GPSHeading, packer );
        HamJet::Types::PackInto( GPSRateOfTurn, packer );
        static_assert( ( 64 % 8 ) == 0, "AdvancedControlGPSDynamics: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::AdvancedControlGPSDynamics::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    GPSVelocityNorth = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Velocity>( unpacker );
    GPSVelocityEast = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Velocity>( unpacker );
    GPSHeading = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Heading>( unpacker );
    GPSRateOfTurn = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RateOfTurn>( unpacker );
    return true;
}
bool XCProtocol::AdvancedControlGPSDynamics::operator==( const XCProtocol::AdvancedControlGPSDynamics& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->GPSVelocityNorth == other.GPSVelocityNorth);
    isEqual = isEqual && (this->GPSVelocityEast == other.GPSVelocityEast);
    isEqual = isEqual && (this->GPSHeading == other.GPSHeading);
    isEqual = isEqual && (this->GPSRateOfTurn == other.GPSRateOfTurn);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  This message outputs the information from the GPS.: 0xff1a
//////////////////////////////////////////////////////////////////////////////

XCProtocol::AdvancedControlGPSPositionAndAccuracy::AdvancedControlGPSPositionAndAccuracy(HamJet::Types::XCTypes::LatitudeDegrees gpslatitudedegrees, HamJet::Types::XCTypes::FractionOfADegree gpslatitudefraction, HamJet::Types::XCTypes::LongitudeDegrees gpslongitudedegrees, HamJet::Types::XCTypes::FractionOfADegree gpslongitudefraction, HamJet::Types::XCTypes::Satellites gpsnumberofsatellites, HamJet::Types::XCTypes::HDOP gpshdop)
{
    GPSLatitudeDegrees = gpslatitudedegrees;
    GPSLatitudeFraction = gpslatitudefraction;
    GPSLongitudeDegrees = gpslongitudedegrees;
    GPSLongitudeFraction = gpslongitudefraction;
    GPSNumberOfSatellites = gpsnumberofsatellites;
    GPSHDOP = gpshdop;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::AdvancedControlGPSPositionAndAccuracy::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( GPSLatitudeDegrees, packer );
        HamJet::Types::PackInto( GPSLatitudeFraction, packer );
        HamJet::Types::PackInto( GPSLongitudeDegrees, packer );
        HamJet::Types::PackInto( GPSLongitudeFraction, packer );
        HamJet::Types::PackInto( GPSNumberOfSatellites, packer );
        HamJet::Types::PackInto( GPSHDOP, packer );
        static_assert( ( 104 % 8 ) == 0, "AdvancedControlGPSPositionAndAccuracy: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::AdvancedControlGPSPositionAndAccuracy::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
{
    if ( bufferLength < 13 )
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

    GPSLatitudeDegrees = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::LatitudeDegrees>( unpacker );
    GPSLatitudeFraction = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::FractionOfADegree>( unpacker );
    GPSLongitudeDegrees = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::LongitudeDegrees>( unpacker );
    GPSLongitudeFraction = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::FractionOfADegree>( unpacker );
    GPSNumberOfSatellites = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Satellites>( unpacker );
    GPSHDOP = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::HDOP>( unpacker );
    return true;
}
bool XCProtocol::AdvancedControlGPSPositionAndAccuracy::operator==( const XCProtocol::AdvancedControlGPSPositionAndAccuracy& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->GPSLatitudeDegrees == other.GPSLatitudeDegrees);
    isEqual = isEqual && (this->GPSLatitudeFraction == other.GPSLatitudeFraction);
    isEqual = isEqual && (this->GPSLongitudeDegrees == other.GPSLongitudeDegrees);
    isEqual = isEqual && (this->GPSLongitudeFraction == other.GPSLongitudeFraction);
    isEqual = isEqual && (this->GPSNumberOfSatellites == other.GPSNumberOfSatellites);
    isEqual = isEqual && (this->GPSHDOP == other.GPSHDOP);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Enable Advanced Control modes.: 0xff1b
//////////////////////////////////////////////////////////////////////////////

XCProtocol::AdvancedControlDemand::AdvancedControlDemand(bool enablestationkeeping, bool enablevirtualanchor)
{
    EnableStationKeeping = enablestationkeeping;
    EnableVirtualAnchor = enablevirtualanchor;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::AdvancedControlDemand::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto<bool, 1>( EnableStationKeeping, packer );
        HamJet::Types::PackInto<bool, 1>( EnableVirtualAnchor, packer );
        // 62 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 62 );
        static_assert( ( 64 % 8 ) == 0, "AdvancedControlDemand: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::AdvancedControlDemand::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    EnableStationKeeping = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    EnableVirtualAnchor = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 62 bit fill
    unpacker.Skip(62);
    return true;
}
bool XCProtocol::AdvancedControlDemand::operator==( const XCProtocol::AdvancedControlDemand& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->EnableStationKeeping == other.EnableStationKeeping);
    isEqual = isEqual && (this->EnableVirtualAnchor == other.EnableVirtualAnchor);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  This message outputs the information from the vessel controller.: 0xff25
//////////////////////////////////////////////////////////////////////////////

XCProtocol::VesselHeadingAndVelocityStatus::VesselHeadingAndVelocityStatus(HamJet::Types::XCTypes::Heading heading, HamJet::Types::XCTypes::Velocity velocity, HamJet::Types::XCTypes::RateOfTurn rateofturn)
{
    Heading = heading;
    Velocity = velocity;
    RateOfTurn = rateofturn;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::VesselHeadingAndVelocityStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Heading, packer );
        HamJet::Types::PackInto( Velocity, packer );
        HamJet::Types::PackInto( RateOfTurn, packer );
        // 16 bit fill
        packer.Add( 0xFFFFFFFFuL, 16 );
        static_assert( ( 64 % 8 ) == 0, "VesselHeadingAndVelocityStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::VesselHeadingAndVelocityStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Heading = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Heading>( unpacker );
    Velocity = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Velocity>( unpacker );
    RateOfTurn = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RateOfTurn>( unpacker );
    // 16 bit fill
    unpacker.Skip(16);
    return true;
}
bool XCProtocol::VesselHeadingAndVelocityStatus::operator==( const XCProtocol::VesselHeadingAndVelocityStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Heading == other.Heading);
    isEqual = isEqual && (this->Velocity == other.Velocity);
    isEqual = isEqual && (this->RateOfTurn == other.RateOfTurn);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Controls the vessel heading and velocity demand.: 0xff39
//////////////////////////////////////////////////////////////////////////////

XCProtocol::VesselHeadingAndVelocityDemand::VesselHeadingAndVelocityDemand(HamJet::Types::XCTypes::Heading heading, HamJet::Types::XCTypes::Velocity velocity, HamJet::Types::XCTypes::MaximumRateOfTurn maximumrateofturn, HamJet::Types::XCTypes::MaximumAcceleration maximumsurgeacceleration)
{
    Heading = heading;
    Velocity = velocity;
    MaximumRateOfTurn = maximumrateofturn;
    MaximumSurgeAcceleration = maximumsurgeacceleration;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::VesselHeadingAndVelocityDemand::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Heading, packer );
        HamJet::Types::PackInto( Velocity, packer );
        HamJet::Types::PackInto( MaximumRateOfTurn, packer );
        HamJet::Types::PackInto( MaximumSurgeAcceleration, packer );
        // 16 bit fill
        packer.Add( 0xFFFFFFFFuL, 16 );
        static_assert( ( 64 % 8 ) == 0, "VesselHeadingAndVelocityDemand: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::VesselHeadingAndVelocityDemand::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Heading = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Heading>( unpacker );
    Velocity = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Velocity>( unpacker );
    MaximumRateOfTurn = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MaximumRateOfTurn>( unpacker );
    MaximumSurgeAcceleration = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MaximumAcceleration>( unpacker );
    // 16 bit fill
    unpacker.Skip(16);
    return true;
}
bool XCProtocol::VesselHeadingAndVelocityDemand::operator==( const XCProtocol::VesselHeadingAndVelocityDemand& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Heading == other.Heading);
    isEqual = isEqual && (this->Velocity == other.Velocity);
    isEqual = isEqual && (this->MaximumRateOfTurn == other.MaximumRateOfTurn);
    isEqual = isEqual && (this->MaximumSurgeAcceleration == other.MaximumSurgeAcceleration);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Controls the vessel heading and surge thrust demand.: 0xff3a
//////////////////////////////////////////////////////////////////////////////

XCProtocol::VesselHeadingAndSurgeThrustDemand::VesselHeadingAndSurgeThrustDemand(HamJet::Types::XCTypes::Heading heading, HamJet::Types::XCTypes::Percentage surgethrust, HamJet::Types::XCTypes::MaximumRateOfTurn maximumrateofturn)
{
    Heading = heading;
    SurgeThrust = surgethrust;
    MaximumRateOfTurn = maximumrateofturn;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::VesselHeadingAndSurgeThrustDemand::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Heading, packer );
        HamJet::Types::PackInto( SurgeThrust, packer );
        HamJet::Types::PackInto( MaximumRateOfTurn, packer );
        // 24 bit fill
        packer.Add( 0xFFFFFFFFuL, 24 );
        static_assert( ( 64 % 8 ) == 0, "VesselHeadingAndSurgeThrustDemand: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::VesselHeadingAndSurgeThrustDemand::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Heading = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Heading>( unpacker );
    SurgeThrust = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Percentage>( unpacker );
    MaximumRateOfTurn = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MaximumRateOfTurn>( unpacker );
    // 24 bit fill
    unpacker.Skip(24);
    return true;
}
bool XCProtocol::VesselHeadingAndSurgeThrustDemand::operator==( const XCProtocol::VesselHeadingAndSurgeThrustDemand& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Heading == other.Heading);
    isEqual = isEqual && (this->SurgeThrust == other.SurgeThrust);
    isEqual = isEqual && (this->MaximumRateOfTurn == other.MaximumRateOfTurn);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Controls the vessel velocity and yaw thrust demand.: 0xff3b
//////////////////////////////////////////////////////////////////////////////

XCProtocol::VesselYawThrustAndVelocityDemand::VesselYawThrustAndVelocityDemand(HamJet::Types::XCTypes::Percentage yawthrust, HamJet::Types::XCTypes::Velocity velocity, HamJet::Types::XCTypes::MaximumAcceleration maximumsurgeacceleration)
{
    YawThrust = yawthrust;
    Velocity = velocity;
    MaximumSurgeAcceleration = maximumsurgeacceleration;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::VesselYawThrustAndVelocityDemand::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( YawThrust, packer );
        HamJet::Types::PackInto( Velocity, packer );
        HamJet::Types::PackInto( MaximumSurgeAcceleration, packer );
        // 24 bit fill
        packer.Add( 0xFFFFFFFFuL, 24 );
        static_assert( ( 64 % 8 ) == 0, "VesselYawThrustAndVelocityDemand: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::VesselYawThrustAndVelocityDemand::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    YawThrust = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Percentage>( unpacker );
    Velocity = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Velocity>( unpacker );
    MaximumSurgeAcceleration = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MaximumAcceleration>( unpacker );
    // 24 bit fill
    unpacker.Skip(24);
    return true;
}
bool XCProtocol::VesselYawThrustAndVelocityDemand::operator==( const XCProtocol::VesselYawThrustAndVelocityDemand& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->YawThrust == other.YawThrust);
    isEqual = isEqual && (this->Velocity == other.Velocity);
    isEqual = isEqual && (this->MaximumSurgeAcceleration == other.MaximumSurgeAcceleration);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Demands for the mode and RPM specific electric machine.: 0xff3d
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ElectricMachineDemand::ElectricMachineDemand(HamJet::Types::XCTypes::Address location, HamJet::Types::XCTypes::ElectricMachineMode operatingmode, HamJet::Types::XCTypes::RPMBipolar rpm)
{
    Location = location;
    OperatingMode = operatingmode;
    RPM = rpm;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ElectricMachineDemand::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Location, packer );
        HamJet::Types::PackInto( OperatingMode, packer );
        // 5 bit fill
        packer.Add( 0xFFFFFFFFuL, 5 );
        HamJet::Types::PackInto( RPM, packer );
        // 32 bit fill
        packer.Add( 0xFFFFFFFFuL, 32 );
        static_assert( ( 64 % 8 ) == 0, "ElectricMachineDemand: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ElectricMachineDemand::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Location = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
    OperatingMode = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ElectricMachineMode>( unpacker );
    // 5 bit fill
    unpacker.Skip(5);
    RPM = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RPMBipolar>( unpacker );
    // 32 bit fill
    unpacker.Skip(32);
    return true;
}
bool XCProtocol::ElectricMachineDemand::operator==( const XCProtocol::ElectricMachineDemand& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Location == other.Location);
    isEqual = isEqual && (this->OperatingMode == other.OperatingMode);
    isEqual = isEqual && (this->RPM == other.RPM);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Feedback for a specific electric machine.: 0xff3e
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ElectricMachineFeedback::ElectricMachineFeedback(HamJet::Types::XCTypes::Address location, HamJet::Types::XCTypes::ElectricMachineMode operatingmode, bool gearboxinterlock, bool electricmodeavailable, bool generationmodeavailable, bool rpmcontrolisok, bool powerisok, HamJet::Types::XCTypes::RPMBipolar rpm, HamJet::Types::XCTypes::PowerBipolar power, HamJet::Types::XCTypes::TorqueBipolar torque)
{
    Location = location;
    OperatingMode = operatingmode;
    GearboxInterlock = gearboxinterlock;
    ElectricModeAvailable = electricmodeavailable;
    GenerationModeAvailable = generationmodeavailable;
    RPMControlIsOK = rpmcontrolisok;
    PowerIsOK = powerisok;
    RPM = rpm;
    Power = power;
    Torque = torque;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ElectricMachineFeedback::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Location, packer );
        HamJet::Types::PackInto( OperatingMode, packer );
        HamJet::Types::PackInto<bool, 1>( GearboxInterlock, packer );
        HamJet::Types::PackInto<bool, 1>( ElectricModeAvailable, packer );
        HamJet::Types::PackInto<bool, 1>( GenerationModeAvailable, packer );
        HamJet::Types::PackInto<bool, 1>( RPMControlIsOK, packer );
        HamJet::Types::PackInto<bool, 1>( PowerIsOK, packer );
        HamJet::Types::PackInto( RPM, packer );
        HamJet::Types::PackInto( Power, packer );
        HamJet::Types::PackInto( Torque, packer );
        static_assert( ( 64 % 8 ) == 0, "ElectricMachineFeedback: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ElectricMachineFeedback::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Location = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
    OperatingMode = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ElectricMachineMode>( unpacker );
    GearboxInterlock = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    ElectricModeAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    GenerationModeAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    RPMControlIsOK = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    PowerIsOK = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    RPM = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RPMBipolar>( unpacker );
    Power = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PowerBipolar>( unpacker );
    Torque = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::TorqueBipolar>( unpacker );
    return true;
}
bool XCProtocol::ElectricMachineFeedback::operator==( const XCProtocol::ElectricMachineFeedback& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Location == other.Location);
    isEqual = isEqual && (this->OperatingMode == other.OperatingMode);
    isEqual = isEqual && (this->GearboxInterlock == other.GearboxInterlock);
    isEqual = isEqual && (this->ElectricModeAvailable == other.ElectricModeAvailable);
    isEqual = isEqual && (this->GenerationModeAvailable == other.GenerationModeAvailable);
    isEqual = isEqual && (this->RPMControlIsOK == other.RPMControlIsOK);
    isEqual = isEqual && (this->PowerIsOK == other.PowerIsOK);
    isEqual = isEqual && (this->RPM == other.RPM);
    isEqual = isEqual && (this->Power == other.Power);
    isEqual = isEqual && (this->Torque == other.Torque);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  : 0xff3f
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ElectricalSystemFaults::ElectricalSystemFaults(HamJet::Types::XCTypes::Address location, uint64_t faults)
{
    Location = location;
    Faults = faults;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ElectricalSystemFaults::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Location, packer );
        HamJet::Types::PackInto<uint64_t, 56>( Faults, packer );
        static_assert( ( 64 % 8 ) == 0, "ElectricalSystemFaults: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ElectricalSystemFaults::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Location = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
    Faults = HamJet::Types::UnpackFrom<uint64_t, 56>( unpacker );
    return true;
}
bool XCProtocol::ElectricalSystemFaults::operator==( const XCProtocol::ElectricalSystemFaults& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Location == other.Location);
    isEqual = isEqual && (this->Faults == other.Faults);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  : 0xff40
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ElectricPropulsionFaults::ElectricPropulsionFaults(HamJet::Types::XCTypes::Address location, uint64_t faults)
{
    Location = location;
    Faults = faults;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ElectricPropulsionFaults::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Location, packer );
        HamJet::Types::PackInto<uint64_t, 56>( Faults, packer );
        static_assert( ( 64 % 8 ) == 0, "ElectricPropulsionFaults: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ElectricPropulsionFaults::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Location = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
    Faults = HamJet::Types::UnpackFrom<uint64_t, 56>( unpacker );
    return true;
}
bool XCProtocol::ElectricPropulsionFaults::operator==( const XCProtocol::ElectricPropulsionFaults& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Location == other.Location);
    isEqual = isEqual && (this->Faults == other.Faults);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  : 0xff41
//////////////////////////////////////////////////////////////////////////////

XCProtocol::EnergyStorageSystemStatus::EnergyStorageSystemStatus(HamJet::Types::XCTypes::Address location, HamJet::Types::XCTypes::PercentageShort stateofcharge, HamJet::Types::XCTypes::PowerBipolar dischargepower, HamJet::Types::XCTypes::EnergyStorageSystemStatus status)
{
    Location = location;
    StateOfCharge = stateofcharge;
    DischargePower = dischargepower;
    Status = status;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::EnergyStorageSystemStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Location, packer );
        HamJet::Types::PackInto( StateOfCharge, packer );
        HamJet::Types::PackInto( DischargePower, packer );
        HamJet::Types::PackInto( Status, packer );
        // 28 bit fill
        packer.Add( 0xFFFFFFFFuL, 28 );
        static_assert( ( 64 % 8 ) == 0, "EnergyStorageSystemStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::EnergyStorageSystemStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Location = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
    StateOfCharge = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageShort>( unpacker );
    DischargePower = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PowerBipolar>( unpacker );
    Status = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::EnergyStorageSystemStatus>( unpacker );
    // 28 bit fill
    unpacker.Skip(28);
    return true;
}
bool XCProtocol::EnergyStorageSystemStatus::operator==( const XCProtocol::EnergyStorageSystemStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Location == other.Location);
    isEqual = isEqual && (this->StateOfCharge == other.StateOfCharge);
    isEqual = isEqual && (this->DischargePower == other.DischargePower);
    isEqual = isEqual && (this->Status == other.Status);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Demands for the mode and RPM specific electric machine.: 0xff42
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ElectricMachineDemandFlagBased::ElectricMachineDemandFlagBased(HamJet::Types::XCTypes::Address location, bool ptimoderequest, bool ptomoderequest, bool ptimodestop, bool ptomodestop, uint8_t resetfaultssequence, HamJet::Types::XCTypes::RPMBipolar rpm)
{
    Location = location;
    PTIModeRequest = ptimoderequest;
    PTOModeRequest = ptomoderequest;
    PTIModeStop = ptimodestop;
    PTOModeStop = ptomodestop;
    ResetFaultsSequence = resetfaultssequence;
    RPM = rpm;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ElectricMachineDemandFlagBased::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Location, packer );
        HamJet::Types::PackInto<bool, 1>( PTIModeRequest, packer );
        HamJet::Types::PackInto<bool, 1>( PTOModeRequest, packer );
        HamJet::Types::PackInto<bool, 1>( PTIModeStop, packer );
        HamJet::Types::PackInto<bool, 1>( PTOModeStop, packer );
        HamJet::Types::PackInto<uint8_t, 2>( ResetFaultsSequence, packer );
        // 2 bit fill
        packer.Add( 0xFFFFFFFFuL, 2 );
        HamJet::Types::PackInto( RPM, packer );
        // 32 bit fill
        packer.Add( 0xFFFFFFFFuL, 32 );
        static_assert( ( 64 % 8 ) == 0, "ElectricMachineDemandFlagBased: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ElectricMachineDemandFlagBased::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Location = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
    PTIModeRequest = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    PTOModeRequest = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    PTIModeStop = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    PTOModeStop = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    ResetFaultsSequence = HamJet::Types::UnpackFrom<uint8_t, 2>( unpacker );
    // 2 bit fill
    unpacker.Skip(2);
    RPM = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RPMBipolar>( unpacker );
    // 32 bit fill
    unpacker.Skip(32);
    return true;
}
bool XCProtocol::ElectricMachineDemandFlagBased::operator==( const XCProtocol::ElectricMachineDemandFlagBased& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Location == other.Location);
    isEqual = isEqual && (this->PTIModeRequest == other.PTIModeRequest);
    isEqual = isEqual && (this->PTOModeRequest == other.PTOModeRequest);
    isEqual = isEqual && (this->PTIModeStop == other.PTIModeStop);
    isEqual = isEqual && (this->PTOModeStop == other.PTOModeStop);
    isEqual = isEqual && (this->ResetFaultsSequence == other.ResetFaultsSequence);
    isEqual = isEqual && (this->RPM == other.RPM);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Feedback for a specific electric machine.: 0xff43
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ElectricMachineFeedbackFlagBased::ElectricMachineFeedbackFlagBased(HamJet::Types::XCTypes::Address location, bool ptimodeactive, bool ptomodeactive, bool ptimodeavailable, bool ptomodeavailable, HamJet::Types::XCTypes::RPMBipolar rpm)
{
    Location = location;
    PTIModeActive = ptimodeactive;
    PTOModeActive = ptomodeactive;
    PTIModeAvailable = ptimodeavailable;
    PTOModeAvailable = ptomodeavailable;
    RPM = rpm;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ElectricMachineFeedbackFlagBased::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Location, packer );
        HamJet::Types::PackInto<bool, 1>( PTIModeActive, packer );
        HamJet::Types::PackInto<bool, 1>( PTOModeActive, packer );
        HamJet::Types::PackInto<bool, 1>( PTIModeAvailable, packer );
        HamJet::Types::PackInto<bool, 1>( PTOModeAvailable, packer );
        // 4 bit fill
        packer.Add( 0xFFFFFFFFuL, 4 );
        HamJet::Types::PackInto( RPM, packer );
        // 32 bit fill
        packer.Add( 0xFFFFFFFFuL, 32 );
        static_assert( ( 64 % 8 ) == 0, "ElectricMachineFeedbackFlagBased: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ElectricMachineFeedbackFlagBased::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Location = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
    PTIModeActive = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    PTOModeActive = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    PTIModeAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    PTOModeAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 4 bit fill
    unpacker.Skip(4);
    RPM = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RPMBipolar>( unpacker );
    // 32 bit fill
    unpacker.Skip(32);
    return true;
}
bool XCProtocol::ElectricMachineFeedbackFlagBased::operator==( const XCProtocol::ElectricMachineFeedbackFlagBased& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Location == other.Location);
    isEqual = isEqual && (this->PTIModeActive == other.PTIModeActive);
    isEqual = isEqual && (this->PTOModeActive == other.PTOModeActive);
    isEqual = isEqual && (this->PTIModeAvailable == other.PTIModeAvailable);
    isEqual = isEqual && (this->PTOModeAvailable == other.PTOModeAvailable);
    isEqual = isEqual && (this->RPM == other.RPM);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the status of an electrical system's DC-Link. This is reported for each DC-Link on the vessel,
//  which can be maximum of one per electrical system.: 0xff44
//////////////////////////////////////////////////////////////////////////////

XCProtocol::DCLinkStatus::DCLinkStatus(HamJet::Types::XCTypes::OperationalStatus status, HamJet::Types::XCTypes::MonitoredVoltageShortish voltage, bool hasfault, HamJet::Types::XCTypes::Discrete insulationfault, bool busfault)
{
    Status = status;
    Voltage = voltage;
    HasFault = hasfault;
    InsulationFault = insulationfault;
    BusFault = busfault;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::DCLinkStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Status, packer );
        HamJet::Types::PackInto( Voltage, packer );
        HamJet::Types::PackInto<bool, 1>( HasFault, packer );
        HamJet::Types::PackInto( InsulationFault, packer );
        HamJet::Types::PackInto<bool, 1>( BusFault, packer );
        // 42 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 42 );
        static_assert( ( 64 % 8 ) == 0, "DCLinkStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::DCLinkStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Status = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::OperationalStatus>( unpacker );
    Voltage = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredVoltageShortish>( unpacker );
    HasFault = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    InsulationFault = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    BusFault = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 42 bit fill
    unpacker.Skip(42);
    return true;
}
bool XCProtocol::DCLinkStatus::operator==( const XCProtocol::DCLinkStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Status == other.Status);
    isEqual = isEqual && (this->Voltage == other.Voltage);
    isEqual = isEqual && (this->HasFault == other.HasFault);
    isEqual = isEqual && (this->InsulationFault == other.InsulationFault);
    isEqual = isEqual && (this->BusFault == other.BusFault);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the overall operational status of a Genset (Generator Set), output loading, and faults.
//  The Genset instance within the electrical system is specified in the "Genset" field.: 0xff45
//////////////////////////////////////////////////////////////////////////////

XCProtocol::GensetStatus::GensetStatus(HamJet::Types::XCTypes::Genset genset, HamJet::Types::XCTypes::GensetStatus status, bool hasfault, bool inlocal, HamJet::Types::XCTypes::MonitoredPercentageShort loadpercentage, HamJet::Types::XCTypes::MonitoredPowerBipolar power, HamJet::Types::XCTypes::MonitoredTorqueBipolar torque, bool warmupinprogress)
{
    Genset = genset;
    Status = status;
    HasFault = hasfault;
    InLocal = inlocal;
    LoadPercentage = loadpercentage;
    Power = power;
    Torque = torque;
    WarmUpInProgress = warmupinprogress;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::GensetStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Genset, packer );
        HamJet::Types::PackInto( Status, packer );
        HamJet::Types::PackInto<bool, 1>( HasFault, packer );
        HamJet::Types::PackInto<bool, 1>( InLocal, packer );
        HamJet::Types::PackInto( LoadPercentage, packer );
        HamJet::Types::PackInto( Power, packer );
        HamJet::Types::PackInto( Torque, packer );
        HamJet::Types::PackInto<bool, 1>( WarmUpInProgress, packer );
        // 7 bit fill
        packer.Add( 0xFFFFFFFFuL, 7 );
        static_assert( ( 64 % 8 ) == 0, "GensetStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::GensetStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Genset = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Genset>( unpacker );
    Status = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::GensetStatus>( unpacker );
    HasFault = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    InLocal = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    LoadPercentage = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredPercentageShort>( unpacker );
    Power = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredPowerBipolar>( unpacker );
    Torque = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTorqueBipolar>( unpacker );
    WarmUpInProgress = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 7 bit fill
    unpacker.Skip(7);
    return true;
}
bool XCProtocol::GensetStatus::operator==( const XCProtocol::GensetStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Genset == other.Genset);
    isEqual = isEqual && (this->Status == other.Status);
    isEqual = isEqual && (this->HasFault == other.HasFault);
    isEqual = isEqual && (this->InLocal == other.InLocal);
    isEqual = isEqual && (this->LoadPercentage == other.LoadPercentage);
    isEqual = isEqual && (this->Power == other.Power);
    isEqual = isEqual && (this->Torque == other.Torque);
    isEqual = isEqual && (this->WarmUpInProgress == other.WarmUpInProgress);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the operational status of a Genset's engine, its speed, and faults.: 0xff46
//////////////////////////////////////////////////////////////////////////////

XCProtocol::GensetEngineStatus::GensetEngineStatus(HamJet::Types::XCTypes::Genset genset, HamJet::Types::XCTypes::OperationalStatus enginestatus, bool hasfault, bool inlocal, HamJet::Types::XCTypes::RPM rpm)
{
    Genset = genset;
    EngineStatus = enginestatus;
    HasFault = hasfault;
    InLocal = inlocal;
    RPM = rpm;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::GensetEngineStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Genset, packer );
        HamJet::Types::PackInto( EngineStatus, packer );
        HamJet::Types::PackInto<bool, 1>( HasFault, packer );
        HamJet::Types::PackInto<bool, 1>( InLocal, packer );
        HamJet::Types::PackInto( RPM, packer );
        // 38 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 38 );
        static_assert( ( 64 % 8 ) == 0, "GensetEngineStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::GensetEngineStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Genset = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Genset>( unpacker );
    EngineStatus = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::OperationalStatus>( unpacker );
    HasFault = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    InLocal = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    RPM = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RPM>( unpacker );
    // 38 bit fill
    unpacker.Skip(38);
    return true;
}
bool XCProtocol::GensetEngineStatus::operator==( const XCProtocol::GensetEngineStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Genset == other.Genset);
    isEqual = isEqual && (this->EngineStatus == other.EngineStatus);
    isEqual = isEqual && (this->HasFault == other.HasFault);
    isEqual = isEqual && (this->InLocal == other.InLocal);
    isEqual = isEqual && (this->RPM == other.RPM);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the operational status of a Genset's electric machine, its fault status, and temperatures.: 0xff47
//////////////////////////////////////////////////////////////////////////////

XCProtocol::GensetElectricMachineStatus::GensetElectricMachineStatus(HamJet::Types::XCTypes::Genset genset, HamJet::Types::XCTypes::OperationalStatus status, bool hasfault, HamJet::Types::XCTypes::MonitoredTemperature uwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature vwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature wwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature dbearingtemperature, HamJet::Types::XCTypes::MonitoredTemperature nbearingtemperature)
{
    Genset = genset;
    Status = status;
    HasFault = hasfault;
    UWindingTemperature = uwindingtemperature;
    VWindingTemperature = vwindingtemperature;
    WWindingTemperature = wwindingtemperature;
    DBearingTemperature = dbearingtemperature;
    NBearingTemperature = nbearingtemperature;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::GensetElectricMachineStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Genset, packer );
        HamJet::Types::PackInto( Status, packer );
        HamJet::Types::PackInto<bool, 1>( HasFault, packer );
        HamJet::Types::PackInto( UWindingTemperature, packer );
        HamJet::Types::PackInto( VWindingTemperature, packer );
        HamJet::Types::PackInto( WWindingTemperature, packer );
        HamJet::Types::PackInto( DBearingTemperature, packer );
        HamJet::Types::PackInto( NBearingTemperature, packer );
        // 5 bit fill
        packer.Add( 0xFFFFFFFFuL, 5 );
        static_assert( ( 64 % 8 ) == 0, "GensetElectricMachineStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::GensetElectricMachineStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Genset = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Genset>( unpacker );
    Status = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::OperationalStatus>( unpacker );
    HasFault = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    UWindingTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    VWindingTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    WWindingTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    DBearingTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    NBearingTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    // 5 bit fill
    unpacker.Skip(5);
    return true;
}
bool XCProtocol::GensetElectricMachineStatus::operator==( const XCProtocol::GensetElectricMachineStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Genset == other.Genset);
    isEqual = isEqual && (this->Status == other.Status);
    isEqual = isEqual && (this->HasFault == other.HasFault);
    isEqual = isEqual && (this->UWindingTemperature == other.UWindingTemperature);
    isEqual = isEqual && (this->VWindingTemperature == other.VWindingTemperature);
    isEqual = isEqual && (this->WWindingTemperature == other.WWindingTemperature);
    isEqual = isEqual && (this->DBearingTemperature == other.DBearingTemperature);
    isEqual = isEqual && (this->NBearingTemperature == other.NBearingTemperature);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the operational status of an electrical system's Battery System, its fault status, and state of charge.: 0xff48
//////////////////////////////////////////////////////////////////////////////

XCProtocol::BatterySystemStatus::BatterySystemStatus(HamJet::Types::XCTypes::OperationalStatus status, bool hasfault, bool inlocal, HamJet::Types::XCTypes::PercentageShort stateofcharge, HamJet::Types::XCTypes::BatteryChargeLevel chargelevel, HamJet::Types::XCTypes::Voltage packvoltage, HamJet::Types::XCTypes::CurrentBipolarUltraHigh current, HamJet::Types::XCTypes::EnergyShortish availableenergy)
{
    Status = status;
    HasFault = hasfault;
    InLocal = inlocal;
    StateOfCharge = stateofcharge;
    ChargeLevel = chargelevel;
    PackVoltage = packvoltage;
    Current = current;
    AvailableEnergy = availableenergy;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::BatterySystemStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Status, packer );
        HamJet::Types::PackInto<bool, 1>( HasFault, packer );
        HamJet::Types::PackInto<bool, 1>( InLocal, packer );
        HamJet::Types::PackInto( StateOfCharge, packer );
        HamJet::Types::PackInto( ChargeLevel, packer );
        HamJet::Types::PackInto( PackVoltage, packer );
        HamJet::Types::PackInto( Current, packer );
        HamJet::Types::PackInto( AvailableEnergy, packer );
        static_assert( ( 64 % 8 ) == 0, "BatterySystemStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::BatterySystemStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Status = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::OperationalStatus>( unpacker );
    HasFault = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    InLocal = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    StateOfCharge = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageShort>( unpacker );
    ChargeLevel = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::BatteryChargeLevel>( unpacker );
    PackVoltage = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Voltage>( unpacker );
    Current = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::CurrentBipolarUltraHigh>( unpacker );
    AvailableEnergy = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::EnergyShortish>( unpacker );
    return true;
}
bool XCProtocol::BatterySystemStatus::operator==( const XCProtocol::BatterySystemStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Status == other.Status);
    isEqual = isEqual && (this->HasFault == other.HasFault);
    isEqual = isEqual && (this->InLocal == other.InLocal);
    isEqual = isEqual && (this->StateOfCharge == other.StateOfCharge);
    isEqual = isEqual && (this->ChargeLevel == other.ChargeLevel);
    isEqual = isEqual && (this->PackVoltage == other.PackVoltage);
    isEqual = isEqual && (this->Current == other.Current);
    isEqual = isEqual && (this->AvailableEnergy == other.AvailableEnergy);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the power of a Battery System, and also its available charge and discharge powers.: 0xff49
//////////////////////////////////////////////////////////////////////////////

XCProtocol::BatterySystemPowerStatus::BatterySystemPowerStatus(HamJet::Types::XCTypes::PowerBipolar power, HamJet::Types::XCTypes::PercentageShort powerpercentage, HamJet::Types::XCTypes::PowerBipolar availabledischargepower, HamJet::Types::XCTypes::PowerBipolar availablechargepower)
{
    Power = power;
    PowerPercentage = powerpercentage;
    AvailableDischargePower = availabledischargepower;
    AvailableChargePower = availablechargepower;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::BatterySystemPowerStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Power, packer );
        HamJet::Types::PackInto( PowerPercentage, packer );
        HamJet::Types::PackInto( AvailableDischargePower, packer );
        HamJet::Types::PackInto( AvailableChargePower, packer );
        // 8 bit fill
        packer.Add( 0xFFFFFFFFuL, 8 );
        static_assert( ( 64 % 8 ) == 0, "BatterySystemPowerStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::BatterySystemPowerStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Power = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PowerBipolar>( unpacker );
    PowerPercentage = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageShort>( unpacker );
    AvailableDischargePower = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PowerBipolar>( unpacker );
    AvailableChargePower = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PowerBipolar>( unpacker );
    // 8 bit fill
    unpacker.Skip(8);
    return true;
}
bool XCProtocol::BatterySystemPowerStatus::operator==( const XCProtocol::BatterySystemPowerStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Power == other.Power);
    isEqual = isEqual && (this->PowerPercentage == other.PowerPercentage);
    isEqual = isEqual && (this->AvailableDischargePower == other.AvailableDischargePower);
    isEqual = isEqual && (this->AvailableChargePower == other.AvailableChargePower);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the temperature and humidity of a Battery System's environment, i.e., the battery space.: 0xff4a
//////////////////////////////////////////////////////////////////////////////

XCProtocol::BatterySystemEnvironmentStatus::BatterySystemEnvironmentStatus(HamJet::Types::XCTypes::MonitoredTemperature ambienttemperature, HamJet::Types::XCTypes::MonitoredPercentageShort ambienthumidity)
{
    AmbientTemperature = ambienttemperature;
    AmbientHumidity = ambienthumidity;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::BatterySystemEnvironmentStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( AmbientTemperature, packer );
        HamJet::Types::PackInto( AmbientHumidity, packer );
        // 44 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 44 );
        static_assert( ( 64 % 8 ) == 0, "BatterySystemEnvironmentStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::BatterySystemEnvironmentStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    AmbientTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    AmbientHumidity = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredPercentageShort>( unpacker );
    // 44 bit fill
    unpacker.Skip(44);
    return true;
}
bool XCProtocol::BatterySystemEnvironmentStatus::operator==( const XCProtocol::BatterySystemEnvironmentStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->AmbientTemperature == other.AmbientTemperature);
    isEqual = isEqual && (this->AmbientHumidity == other.AmbientHumidity);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports a Battery String Group's operational status, fault status, and electrical status.
//  A Battery String Group is a collection of battery strings connected in parallel, with a DC/DC converter
//  to connect to the DC-Link.: 0xff4b
//////////////////////////////////////////////////////////////////////////////

XCProtocol::BatteryStringGroupStatus::BatteryStringGroupStatus(HamJet::Types::XCTypes::BatteryStringGroup batterystringgroup, HamJet::Types::XCTypes::BatteryStringGroupStatus status, bool hasfault, bool inlocal, HamJet::Types::XCTypes::MonitoredPowerBipolar power, HamJet::Types::XCTypes::MonitoredVoltageShortish batterybusvoltage, HamJet::Types::XCTypes::MonitoredCurrentBipolarVeryHighShortish current)
{
    BatteryStringGroup = batterystringgroup;
    Status = status;
    HasFault = hasfault;
    InLocal = inlocal;
    Power = power;
    BatteryBusVoltage = batterybusvoltage;
    Current = current;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::BatteryStringGroupStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( BatteryStringGroup, packer );
        HamJet::Types::PackInto( Status, packer );
        HamJet::Types::PackInto<bool, 1>( HasFault, packer );
        HamJet::Types::PackInto<bool, 1>( InLocal, packer );
        HamJet::Types::PackInto( Power, packer );
        HamJet::Types::PackInto( BatteryBusVoltage, packer );
        HamJet::Types::PackInto( Current, packer );
        // 5 bit fill
        packer.Add( 0xFFFFFFFFuL, 5 );
        static_assert( ( 64 % 8 ) == 0, "BatteryStringGroupStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::BatteryStringGroupStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    BatteryStringGroup = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::BatteryStringGroup>( unpacker );
    Status = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::BatteryStringGroupStatus>( unpacker );
    HasFault = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    InLocal = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    Power = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredPowerBipolar>( unpacker );
    BatteryBusVoltage = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredVoltageShortish>( unpacker );
    Current = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredCurrentBipolarVeryHighShortish>( unpacker );
    // 5 bit fill
    unpacker.Skip(5);
    return true;
}
bool XCProtocol::BatteryStringGroupStatus::operator==( const XCProtocol::BatteryStringGroupStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->BatteryStringGroup == other.BatteryStringGroup);
    isEqual = isEqual && (this->Status == other.Status);
    isEqual = isEqual && (this->HasFault == other.HasFault);
    isEqual = isEqual && (this->InLocal == other.InLocal);
    isEqual = isEqual && (this->Power == other.Power);
    isEqual = isEqual && (this->BatteryBusVoltage == other.BatteryBusVoltage);
    isEqual = isEqual && (this->Current == other.Current);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the status of the filter attached to the Battery String Group's DC/DC converter.
//  A Battery String Group's filter typically contains 3 physical windings, named U, V, and W. These are
//  reported in the associated fields.
//  A Battery String Group is a collection of battery strings connected in parallel, with a DC/DC converter
//  to connect to the DC-Link.: 0xff4c
//////////////////////////////////////////////////////////////////////////////

XCProtocol::BatteryStringGroupFilterStatus::BatteryStringGroupFilterStatus(HamJet::Types::XCTypes::BatteryStringGroup batterystringgroup, bool hasfault, HamJet::Types::XCTypes::MonitoredTemperature uwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature vwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature wwindingtemperature)
{
    BatteryStringGroup = batterystringgroup;
    HasFault = hasfault;
    UWindingTemperature = uwindingtemperature;
    VWindingTemperature = vwindingtemperature;
    WWindingTemperature = wwindingtemperature;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::BatteryStringGroupFilterStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( BatteryStringGroup, packer );
        HamJet::Types::PackInto<bool, 1>( HasFault, packer );
        HamJet::Types::PackInto( UWindingTemperature, packer );
        HamJet::Types::PackInto( VWindingTemperature, packer );
        HamJet::Types::PackInto( WWindingTemperature, packer );
        // 28 bit fill
        packer.Add( 0xFFFFFFFFuL, 28 );
        static_assert( ( 64 % 8 ) == 0, "BatteryStringGroupFilterStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::BatteryStringGroupFilterStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    BatteryStringGroup = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::BatteryStringGroup>( unpacker );
    HasFault = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    UWindingTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    VWindingTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    WWindingTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    // 28 bit fill
    unpacker.Skip(28);
    return true;
}
bool XCProtocol::BatteryStringGroupFilterStatus::operator==( const XCProtocol::BatteryStringGroupFilterStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->BatteryStringGroup == other.BatteryStringGroup);
    isEqual = isEqual && (this->HasFault == other.HasFault);
    isEqual = isEqual && (this->UWindingTemperature == other.UWindingTemperature);
    isEqual = isEqual && (this->VWindingTemperature == other.VWindingTemperature);
    isEqual = isEqual && (this->WWindingTemperature == other.WWindingTemperature);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the status of a Battery String including: operational status, disconnector state, fault status,
//  local control status, state of charge, and cell balancing state.: 0xff4d
//////////////////////////////////////////////////////////////////////////////

XCProtocol::BatteryStringStatus::BatteryStringStatus(HamJet::Types::XCTypes::BatteryString batterystring, HamJet::Types::XCTypes::OperationalStatus status, HamJet::Types::XCTypes::Discrete disconnectorstate, bool stringhasfault, bool disconnectorhasfault, bool inlocal, HamJet::Types::XCTypes::PercentageShort stateofcharge, HamJet::Types::XCTypes::BatteryChargeLevel chargelevel, HamJet::Types::XCTypes::PercentageShort absolutestateofcharge, HamJet::Types::XCTypes::PercentageShort stateofhealth)
{
    BatteryString = batterystring;
    Status = status;
    DisconnectorState = disconnectorstate;
    StringHasFault = stringhasfault;
    DisconnectorHasFault = disconnectorhasfault;
    InLocal = inlocal;
    StateOfCharge = stateofcharge;
    ChargeLevel = chargelevel;
    AbsoluteStateOfCharge = absolutestateofcharge;
    StateOfHealth = stateofhealth;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::BatteryStringStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( BatteryString, packer );
        HamJet::Types::PackInto( Status, packer );
        HamJet::Types::PackInto( DisconnectorState, packer );
        HamJet::Types::PackInto<bool, 1>( StringHasFault, packer );
        HamJet::Types::PackInto<bool, 1>( DisconnectorHasFault, packer );
        HamJet::Types::PackInto<bool, 1>( InLocal, packer );
        HamJet::Types::PackInto( StateOfCharge, packer );
        HamJet::Types::PackInto( ChargeLevel, packer );
        HamJet::Types::PackInto( AbsoluteStateOfCharge, packer );
        HamJet::Types::PackInto( StateOfHealth, packer );
        // 19 bit fill
        packer.Add( 0xFFFFFFFFuL, 19 );
        static_assert( ( 64 % 8 ) == 0, "BatteryStringStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::BatteryStringStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    BatteryString = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::BatteryString>( unpacker );
    Status = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::OperationalStatus>( unpacker );
    DisconnectorState = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    StringHasFault = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    DisconnectorHasFault = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    InLocal = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    StateOfCharge = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageShort>( unpacker );
    ChargeLevel = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::BatteryChargeLevel>( unpacker );
    AbsoluteStateOfCharge = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageShort>( unpacker );
    StateOfHealth = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageShort>( unpacker );
    // 19 bit fill
    unpacker.Skip(19);
    return true;
}
bool XCProtocol::BatteryStringStatus::operator==( const XCProtocol::BatteryStringStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->BatteryString == other.BatteryString);
    isEqual = isEqual && (this->Status == other.Status);
    isEqual = isEqual && (this->DisconnectorState == other.DisconnectorState);
    isEqual = isEqual && (this->StringHasFault == other.StringHasFault);
    isEqual = isEqual && (this->DisconnectorHasFault == other.DisconnectorHasFault);
    isEqual = isEqual && (this->InLocal == other.InLocal);
    isEqual = isEqual && (this->StateOfCharge == other.StateOfCharge);
    isEqual = isEqual && (this->ChargeLevel == other.ChargeLevel);
    isEqual = isEqual && (this->AbsoluteStateOfCharge == other.AbsoluteStateOfCharge);
    isEqual = isEqual && (this->StateOfHealth == other.StateOfHealth);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the electrical status of a Battery String including: Voltage, Current, and Power.: 0xff4e
//////////////////////////////////////////////////////////////////////////////

XCProtocol::BatteryStringElectricalStatus::BatteryStringElectricalStatus(HamJet::Types::XCTypes::BatteryString batterystring, HamJet::Types::XCTypes::MonitoredVoltageShortish voltage, HamJet::Types::XCTypes::CurrentBipolarUltraHigh current, HamJet::Types::XCTypes::PowerBipolar power)
{
    BatteryString = batterystring;
    Voltage = voltage;
    Current = current;
    Power = power;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::BatteryStringElectricalStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( BatteryString, packer );
        HamJet::Types::PackInto( Voltage, packer );
        HamJet::Types::PackInto( Current, packer );
        HamJet::Types::PackInto( Power, packer );
        // 10 bit fill
        packer.Add( 0xFFFFFFFFuL, 10 );
        static_assert( ( 64 % 8 ) == 0, "BatteryStringElectricalStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::BatteryStringElectricalStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    BatteryString = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::BatteryString>( unpacker );
    Voltage = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredVoltageShortish>( unpacker );
    Current = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::CurrentBipolarUltraHigh>( unpacker );
    Power = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PowerBipolar>( unpacker );
    // 10 bit fill
    unpacker.Skip(10);
    return true;
}
bool XCProtocol::BatteryStringElectricalStatus::operator==( const XCProtocol::BatteryStringElectricalStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->BatteryString == other.BatteryString);
    isEqual = isEqual && (this->Voltage == other.Voltage);
    isEqual = isEqual && (this->Current == other.Current);
    isEqual = isEqual && (this->Power == other.Power);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the Battery String's Cell Voltage status.: 0xff4f
//////////////////////////////////////////////////////////////////////////////

XCProtocol::BatteryCellVoltages::BatteryCellVoltages(HamJet::Types::XCTypes::BatteryString batterystring, HamJet::Types::XCTypes::MonitoredVoltageLow minimumcellvoltage, HamJet::Types::XCTypes::MonitoredVoltageLow averagecellvoltage, HamJet::Types::XCTypes::MonitoredVoltageLow maximumcellvoltage)
{
    BatteryString = batterystring;
    MinimumCellVoltage = minimumcellvoltage;
    AverageCellVoltage = averagecellvoltage;
    MaximumCellVoltage = maximumcellvoltage;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::BatteryCellVoltages::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( BatteryString, packer );
        HamJet::Types::PackInto( MinimumCellVoltage, packer );
        HamJet::Types::PackInto( AverageCellVoltage, packer );
        HamJet::Types::PackInto( MaximumCellVoltage, packer );
        // 2 bit fill
        packer.Add( 0xFFFFFFFFuL, 2 );
        static_assert( ( 64 % 8 ) == 0, "BatteryCellVoltages: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::BatteryCellVoltages::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    BatteryString = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::BatteryString>( unpacker );
    MinimumCellVoltage = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredVoltageLow>( unpacker );
    AverageCellVoltage = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredVoltageLow>( unpacker );
    MaximumCellVoltage = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredVoltageLow>( unpacker );
    // 2 bit fill
    unpacker.Skip(2);
    return true;
}
bool XCProtocol::BatteryCellVoltages::operator==( const XCProtocol::BatteryCellVoltages& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->BatteryString == other.BatteryString);
    isEqual = isEqual && (this->MinimumCellVoltage == other.MinimumCellVoltage);
    isEqual = isEqual && (this->AverageCellVoltage == other.AverageCellVoltage);
    isEqual = isEqual && (this->MaximumCellVoltage == other.MaximumCellVoltage);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the Battery String's Cell status.: 0xff50
//////////////////////////////////////////////////////////////////////////////

XCProtocol::BatteryCellStatus::BatteryCellStatus(HamJet::Types::XCTypes::BatteryString batterystring, HamJet::Types::XCTypes::PercentageShort cellbalanceminimum, HamJet::Types::XCTypes::PercentageShort cellbalancemaximum, HamJet::Types::XCTypes::PercentageShort cellbalanceaverage, HamJet::Types::XCTypes::Discrete cellbalancingisactive)
{
    BatteryString = batterystring;
    CellBalanceMinimum = cellbalanceminimum;
    CellBalanceMaximum = cellbalancemaximum;
    CellBalanceAverage = cellbalanceaverage;
    CellBalancingIsActive = cellbalancingisactive;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::BatteryCellStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( BatteryString, packer );
        HamJet::Types::PackInto( CellBalanceMinimum, packer );
        HamJet::Types::PackInto( CellBalanceMaximum, packer );
        HamJet::Types::PackInto( CellBalanceAverage, packer );
        HamJet::Types::PackInto( CellBalancingIsActive, packer );
        // 30 bit fill
        packer.Add( 0xFFFFFFFFuL, 30 );
        static_assert( ( 64 % 8 ) == 0, "BatteryCellStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::BatteryCellStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    BatteryString = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::BatteryString>( unpacker );
    CellBalanceMinimum = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageShort>( unpacker );
    CellBalanceMaximum = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageShort>( unpacker );
    CellBalanceAverage = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageShort>( unpacker );
    CellBalancingIsActive = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    // 30 bit fill
    unpacker.Skip(30);
    return true;
}
bool XCProtocol::BatteryCellStatus::operator==( const XCProtocol::BatteryCellStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->BatteryString == other.BatteryString);
    isEqual = isEqual && (this->CellBalanceMinimum == other.CellBalanceMinimum);
    isEqual = isEqual && (this->CellBalanceMaximum == other.CellBalanceMaximum);
    isEqual = isEqual && (this->CellBalanceAverage == other.CellBalanceAverage);
    isEqual = isEqual && (this->CellBalancingIsActive == other.CellBalancingIsActive);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the operational status of a House Load attached to an electrical system.
//  Also reports its fault status, local control status, and its input (DC-Link) Voltage.: 0xff51
//////////////////////////////////////////////////////////////////////////////

XCProtocol::HouseLoadStatus::HouseLoadStatus(HamJet::Types::XCTypes::HouseLoad houseload, HamJet::Types::XCTypes::HouseLoadStatus status, bool hasfault, bool inlocal, HamJet::Types::XCTypes::MonitoredVoltageShortish dclinkvoltage, HamJet::Types::XCTypes::BreakerState breakerstate)
{
    HouseLoad = houseload;
    Status = status;
    HasFault = hasfault;
    InLocal = inlocal;
    DCLinkVoltage = dclinkvoltage;
    BreakerState = breakerstate;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::HouseLoadStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( HouseLoad, packer );
        HamJet::Types::PackInto( Status, packer );
        HamJet::Types::PackInto<bool, 1>( HasFault, packer );
        HamJet::Types::PackInto<bool, 1>( InLocal, packer );
        HamJet::Types::PackInto( DCLinkVoltage, packer );
        HamJet::Types::PackInto( BreakerState, packer );
        // 37 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 37 );
        static_assert( ( 64 % 8 ) == 0, "HouseLoadStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::HouseLoadStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    HouseLoad = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::HouseLoad>( unpacker );
    Status = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::HouseLoadStatus>( unpacker );
    HasFault = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    InLocal = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    DCLinkVoltage = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredVoltageShortish>( unpacker );
    BreakerState = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::BreakerState>( unpacker );
    // 37 bit fill
    unpacker.Skip(37);
    return true;
}
bool XCProtocol::HouseLoadStatus::operator==( const XCProtocol::HouseLoadStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->HouseLoad == other.HouseLoad);
    isEqual = isEqual && (this->Status == other.Status);
    isEqual = isEqual && (this->HasFault == other.HasFault);
    isEqual = isEqual && (this->InLocal == other.InLocal);
    isEqual = isEqual && (this->DCLinkVoltage == other.DCLinkVoltage);
    isEqual = isEqual && (this->BreakerState == other.BreakerState);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports a House Load's electrical status including: AC Voltage, Output Power, Output Current, and Frequency.: 0xff52
//////////////////////////////////////////////////////////////////////////////

XCProtocol::HouseLoadFeedback::HouseLoadFeedback(HamJet::Types::XCTypes::HouseLoad houseload, HamJet::Types::XCTypes::MonitoredVoltageShortish acvoltage, HamJet::Types::XCTypes::MonitoredPowerBipolar power, HamJet::Types::XCTypes::MonitoredCurrentBipolarVeryHighShortish current, HamJet::Types::XCTypes::MonitoredFrequencyShort frequency)
{
    HouseLoad = houseload;
    ACVoltage = acvoltage;
    Power = power;
    Current = current;
    Frequency = frequency;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::HouseLoadFeedback::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( HouseLoad, packer );
        HamJet::Types::PackInto( ACVoltage, packer );
        HamJet::Types::PackInto( Power, packer );
        HamJet::Types::PackInto( Current, packer );
        HamJet::Types::PackInto( Frequency, packer );
        // 2 bit fill
        packer.Add( 0xFFFFFFFFuL, 2 );
        static_assert( ( 64 % 8 ) == 0, "HouseLoadFeedback: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::HouseLoadFeedback::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    HouseLoad = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::HouseLoad>( unpacker );
    ACVoltage = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredVoltageShortish>( unpacker );
    Power = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredPowerBipolar>( unpacker );
    Current = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredCurrentBipolarVeryHighShortish>( unpacker );
    Frequency = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredFrequencyShort>( unpacker );
    // 2 bit fill
    unpacker.Skip(2);
    return true;
}
bool XCProtocol::HouseLoadFeedback::operator==( const XCProtocol::HouseLoadFeedback& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->HouseLoad == other.HouseLoad);
    isEqual = isEqual && (this->ACVoltage == other.ACVoltage);
    isEqual = isEqual && (this->Power == other.Power);
    isEqual = isEqual && (this->Current == other.Current);
    isEqual = isEqual && (this->Frequency == other.Frequency);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the status of a House Load's transformer and filter, including: fault status, winding temperatures, and filter temperature.
//  A House transformer typically has 3 windings, named U, V, and W.: 0xff53
//////////////////////////////////////////////////////////////////////////////

XCProtocol::HouseLoadTransformerStatus::HouseLoadTransformerStatus(HamJet::Types::XCTypes::HouseLoad houseload, bool filterhasfault, bool transformerhasfault, HamJet::Types::XCTypes::MonitoredTemperature uwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature vwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature wwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature filtertemperature)
{
    HouseLoad = houseload;
    FilterHasFault = filterhasfault;
    TransformerHasFault = transformerhasfault;
    UWindingTemperature = uwindingtemperature;
    VWindingTemperature = vwindingtemperature;
    WWindingTemperature = wwindingtemperature;
    FilterTemperature = filtertemperature;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::HouseLoadTransformerStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( HouseLoad, packer );
        HamJet::Types::PackInto<bool, 1>( FilterHasFault, packer );
        HamJet::Types::PackInto<bool, 1>( TransformerHasFault, packer );
        HamJet::Types::PackInto( UWindingTemperature, packer );
        HamJet::Types::PackInto( VWindingTemperature, packer );
        HamJet::Types::PackInto( WWindingTemperature, packer );
        HamJet::Types::PackInto( FilterTemperature, packer );
        // 18 bit fill
        packer.Add( 0xFFFFFFFFuL, 18 );
        static_assert( ( 64 % 8 ) == 0, "HouseLoadTransformerStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::HouseLoadTransformerStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    HouseLoad = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::HouseLoad>( unpacker );
    FilterHasFault = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    TransformerHasFault = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    UWindingTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    VWindingTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    WWindingTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    FilterTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    // 18 bit fill
    unpacker.Skip(18);
    return true;
}
bool XCProtocol::HouseLoadTransformerStatus::operator==( const XCProtocol::HouseLoadTransformerStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->HouseLoad == other.HouseLoad);
    isEqual = isEqual && (this->FilterHasFault == other.FilterHasFault);
    isEqual = isEqual && (this->TransformerHasFault == other.TransformerHasFault);
    isEqual = isEqual && (this->UWindingTemperature == other.UWindingTemperature);
    isEqual = isEqual && (this->VWindingTemperature == other.VWindingTemperature);
    isEqual = isEqual && (this->WWindingTemperature == other.WWindingTemperature);
    isEqual = isEqual && (this->FilterTemperature == other.FilterTemperature);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the overall status of all Shore Charging systems within the electrical system.: 0xff54
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ShoreChargingSystemStatus::ShoreChargingSystemStatus(HamJet::Types::XCTypes::OperationalStatus status, HamJet::Types::XCTypes::PercentageShort targetstateofcharge, HamJet::Types::XCTypes::TimeIntervalCoarse chargetimeremaining, bool hasfault, bool chargepermissionisgranted)
{
    Status = status;
    TargetStateOfCharge = targetstateofcharge;
    ChargeTimeRemaining = chargetimeremaining;
    HasFault = hasfault;
    ChargePermissionIsGranted = chargepermissionisgranted;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ShoreChargingSystemStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Status, packer );
        HamJet::Types::PackInto( TargetStateOfCharge, packer );
        HamJet::Types::PackInto( ChargeTimeRemaining, packer );
        HamJet::Types::PackInto<bool, 1>( HasFault, packer );
        HamJet::Types::PackInto<bool, 1>( ChargePermissionIsGranted, packer );
        // 34 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 34 );
        static_assert( ( 64 % 8 ) == 0, "ShoreChargingSystemStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ShoreChargingSystemStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Status = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::OperationalStatus>( unpacker );
    TargetStateOfCharge = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageShort>( unpacker );
    ChargeTimeRemaining = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::TimeIntervalCoarse>( unpacker );
    HasFault = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    ChargePermissionIsGranted = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 34 bit fill
    unpacker.Skip(34);
    return true;
}
bool XCProtocol::ShoreChargingSystemStatus::operator==( const XCProtocol::ShoreChargingSystemStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Status == other.Status);
    isEqual = isEqual && (this->TargetStateOfCharge == other.TargetStateOfCharge);
    isEqual = isEqual && (this->ChargeTimeRemaining == other.ChargeTimeRemaining);
    isEqual = isEqual && (this->HasFault == other.HasFault);
    isEqual = isEqual && (this->ChargePermissionIsGranted == other.ChargePermissionIsGranted);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the status of a Shore Charging Inlet within an electrical system. Includes the plug state,
//  charge state, disconnector state, and fuse state.: 0xff55
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ShoreChargingInletStatus::ShoreChargingInletStatus(HamJet::Types::XCTypes::ShoreChargingInlet inlet, HamJet::Types::XCTypes::ShoreChargingPlugState plugstate, HamJet::Types::XCTypes::ShoreChargingChargeState chargestate, uint8_t faults, HamJet::Types::XCTypes::Discrete highsidedisconnectorstate, HamJet::Types::XCTypes::Discrete lowsidedisconnectorstate, HamJet::Types::XCTypes::Discrete highsidefusestate, HamJet::Types::XCTypes::Discrete lowsidefusestate)
{
    Inlet = inlet;
    PlugState = plugstate;
    ChargeState = chargestate;
    Faults = faults;
    HighSideDisconnectorState = highsidedisconnectorstate;
    LowSideDisconnectorState = lowsidedisconnectorstate;
    HighSideFuseState = highsidefusestate;
    LowSideFuseState = lowsidefusestate;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ShoreChargingInletStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Inlet, packer );
        HamJet::Types::PackInto( PlugState, packer );
        HamJet::Types::PackInto( ChargeState, packer );
        HamJet::Types::PackInto<uint8_t, 4>( Faults, packer );
        HamJet::Types::PackInto( HighSideDisconnectorState, packer );
        HamJet::Types::PackInto( LowSideDisconnectorState, packer );
        HamJet::Types::PackInto( HighSideFuseState, packer );
        HamJet::Types::PackInto( LowSideFuseState, packer );
        // 41 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 41 );
        static_assert( ( 64 % 8 ) == 0, "ShoreChargingInletStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ShoreChargingInletStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Inlet = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ShoreChargingInlet>( unpacker );
    PlugState = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ShoreChargingPlugState>( unpacker );
    ChargeState = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ShoreChargingChargeState>( unpacker );
    Faults = HamJet::Types::UnpackFrom<uint8_t, 4>( unpacker );
    HighSideDisconnectorState = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    LowSideDisconnectorState = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    HighSideFuseState = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    LowSideFuseState = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    // 41 bit fill
    unpacker.Skip(41);
    return true;
}
bool XCProtocol::ShoreChargingInletStatus::operator==( const XCProtocol::ShoreChargingInletStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Inlet == other.Inlet);
    isEqual = isEqual && (this->PlugState == other.PlugState);
    isEqual = isEqual && (this->ChargeState == other.ChargeState);
    isEqual = isEqual && (this->Faults == other.Faults);
    isEqual = isEqual && (this->HighSideDisconnectorState == other.HighSideDisconnectorState);
    isEqual = isEqual && (this->LowSideDisconnectorState == other.LowSideDisconnectorState);
    isEqual = isEqual && (this->HighSideFuseState == other.HighSideFuseState);
    isEqual = isEqual && (this->LowSideFuseState == other.LowSideFuseState);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the electrical state of a Shore Charging Inlet within an electrical system.: 0xff56
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ShoreChargingInletElectricalStatus::ShoreChargingInletElectricalStatus(HamJet::Types::XCTypes::ShoreChargingInlet inlet, HamJet::Types::XCTypes::Voltage voltage, HamJet::Types::XCTypes::CurrentBipolarUltraHigh current, HamJet::Types::XCTypes::PowerBipolar power)
{
    Inlet = inlet;
    Voltage = voltage;
    Current = current;
    Power = power;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ShoreChargingInletElectricalStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Inlet, packer );
        HamJet::Types::PackInto( Voltage, packer );
        HamJet::Types::PackInto( Current, packer );
        HamJet::Types::PackInto( Power, packer );
        // 12 bit fill
        packer.Add( 0xFFFFFFFFuL, 12 );
        static_assert( ( 64 % 8 ) == 0, "ShoreChargingInletElectricalStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ShoreChargingInletElectricalStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Inlet = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ShoreChargingInlet>( unpacker );
    Voltage = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Voltage>( unpacker );
    Current = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::CurrentBipolarUltraHigh>( unpacker );
    Power = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PowerBipolar>( unpacker );
    // 12 bit fill
    unpacker.Skip(12);
    return true;
}
bool XCProtocol::ShoreChargingInletElectricalStatus::operator==( const XCProtocol::ShoreChargingInletElectricalStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Inlet == other.Inlet);
    isEqual = isEqual && (this->Voltage == other.Voltage);
    isEqual = isEqual && (this->Current == other.Current);
    isEqual = isEqual && (this->Power == other.Power);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the temperature state of a Shore Charging Inlet within an electrical system.: 0xff57
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ShoreChargingInletTemperatureStatus::ShoreChargingInletTemperatureStatus(HamJet::Types::XCTypes::ShoreChargingInlet inlet, HamJet::Types::XCTypes::Temperature highsideinlettemperature, HamJet::Types::XCTypes::Temperature lowsideinlettemperature)
{
    Inlet = inlet;
    HighSideInletTemperature = highsideinlettemperature;
    LowSideInletTemperature = lowsideinlettemperature;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ShoreChargingInletTemperatureStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Inlet, packer );
        HamJet::Types::PackInto( HighSideInletTemperature, packer );
        HamJet::Types::PackInto( LowSideInletTemperature, packer );
        // 44 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 44 );
        static_assert( ( 64 % 8 ) == 0, "ShoreChargingInletTemperatureStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ShoreChargingInletTemperatureStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Inlet = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ShoreChargingInlet>( unpacker );
    HighSideInletTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Temperature>( unpacker );
    LowSideInletTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Temperature>( unpacker );
    // 44 bit fill
    unpacker.Skip(44);
    return true;
}
bool XCProtocol::ShoreChargingInletTemperatureStatus::operator==( const XCProtocol::ShoreChargingInletTemperatureStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Inlet == other.Inlet);
    isEqual = isEqual && (this->HighSideInletTemperature == other.HighSideInletTemperature);
    isEqual = isEqual && (this->LowSideInletTemperature == other.LowSideInletTemperature);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the operational status of an Electric Converter within an electrical system.
//  An Electric Converter generically refers to a variety of devices.
//  The specific function is identified in the Function field.: 0xff58
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ElectricConverterStatus::ElectricConverterStatus(HamJet::Types::XCTypes::ElectricConverterFunction function, uint8_t functioninstance, HamJet::Types::XCTypes::ElectricConverter converter, HamJet::Types::XCTypes::OperationalStatus status, bool hasfault, bool inlocal, HamJet::Types::XCTypes::Discrete disconnectorstate, HamJet::Types::XCTypes::Discrete fusestate, HamJet::Types::XCTypes::MonitoredTemperature junctiontemperature, HamJet::Types::XCTypes::MonitoredTemperature baseplatetemperature)
{
    Function = function;
    FunctionInstance = functioninstance;
    Converter = converter;
    Status = status;
    HasFault = hasfault;
    InLocal = inlocal;
    DisconnectorState = disconnectorstate;
    FuseState = fusestate;
    JunctionTemperature = junctiontemperature;
    BaseplateTemperature = baseplatetemperature;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ElectricConverterStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Function, packer );
        HamJet::Types::PackInto<uint8_t, 4>( FunctionInstance, packer );
        HamJet::Types::PackInto( Converter, packer );
        HamJet::Types::PackInto( Status, packer );
        HamJet::Types::PackInto<bool, 1>( HasFault, packer );
        HamJet::Types::PackInto<bool, 1>( InLocal, packer );
        HamJet::Types::PackInto( DisconnectorState, packer );
        HamJet::Types::PackInto( FuseState, packer );
        HamJet::Types::PackInto( JunctionTemperature, packer );
        HamJet::Types::PackInto( BaseplateTemperature, packer );
        // 22 bit fill
        packer.Add( 0xFFFFFFFFuL, 22 );
        static_assert( ( 64 % 8 ) == 0, "ElectricConverterStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ElectricConverterStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Function = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ElectricConverterFunction>( unpacker );
    FunctionInstance = HamJet::Types::UnpackFrom<uint8_t, 4>( unpacker );
    Converter = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ElectricConverter>( unpacker );
    Status = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::OperationalStatus>( unpacker );
    HasFault = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    InLocal = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    DisconnectorState = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    FuseState = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    JunctionTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    BaseplateTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    // 22 bit fill
    unpacker.Skip(22);
    return true;
}
bool XCProtocol::ElectricConverterStatus::operator==( const XCProtocol::ElectricConverterStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Function == other.Function);
    isEqual = isEqual && (this->FunctionInstance == other.FunctionInstance);
    isEqual = isEqual && (this->Converter == other.Converter);
    isEqual = isEqual && (this->Status == other.Status);
    isEqual = isEqual && (this->HasFault == other.HasFault);
    isEqual = isEqual && (this->InLocal == other.InLocal);
    isEqual = isEqual && (this->DisconnectorState == other.DisconnectorState);
    isEqual = isEqual && (this->FuseState == other.FuseState);
    isEqual = isEqual && (this->JunctionTemperature == other.JunctionTemperature);
    isEqual = isEqual && (this->BaseplateTemperature == other.BaseplateTemperature);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the overall status of the Electrical System.: 0xff59
//////////////////////////////////////////////////////////////////////////////

XCProtocol::HighVoltagePowerSystemStatus::HighVoltagePowerSystemStatus(HamJet::Types::XCTypes::ElectricalSystemStartStopStatus startstopstatus, HamJet::Types::XCTypes::ElectricalSystemPowerMode powermode, bool resetisrequired)
{
    StartStopStatus = startstopstatus;
    PowerMode = powermode;
    ResetIsRequired = resetisrequired;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::HighVoltagePowerSystemStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( StartStopStatus, packer );
        HamJet::Types::PackInto( PowerMode, packer );
        HamJet::Types::PackInto<bool, 1>( ResetIsRequired, packer );
        // 55 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 55 );
        static_assert( ( 64 % 8 ) == 0, "HighVoltagePowerSystemStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::HighVoltagePowerSystemStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    StartStopStatus = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ElectricalSystemStartStopStatus>( unpacker );
    PowerMode = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ElectricalSystemPowerMode>( unpacker );
    ResetIsRequired = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 55 bit fill
    unpacker.Skip(55);
    return true;
}
bool XCProtocol::HighVoltagePowerSystemStatus::operator==( const XCProtocol::HighVoltagePowerSystemStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->StartStopStatus == other.StartStopStatus);
    isEqual = isEqual && (this->PowerMode == other.PowerMode);
    isEqual = isEqual && (this->ResetIsRequired == other.ResetIsRequired);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the Demand (control set point) values provided to the powertrain's control system.: 0xff5a
//////////////////////////////////////////////////////////////////////////////

XCProtocol::HybridPowertrainDemand::HybridPowertrainDemand(HamJet::Types::XCTypes::RPM propulsionlinerpm)
{
    PropulsionLineRPM = propulsionlinerpm;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::HybridPowertrainDemand::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( PropulsionLineRPM, packer );
        // 48 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 48 );
        static_assert( ( 64 % 8 ) == 0, "HybridPowertrainDemand: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::HybridPowertrainDemand::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    PropulsionLineRPM = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RPM>( unpacker );
    // 48 bit fill
    unpacker.Skip(48);
    return true;
}
bool XCProtocol::HybridPowertrainDemand::operator==( const XCProtocol::HybridPowertrainDemand& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->PropulsionLineRPM == other.PropulsionLineRPM);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the state of a Hybrid Powertrain.: 0xff5b
//////////////////////////////////////////////////////////////////////////////

XCProtocol::HybridPowertrainStatus::HybridPowertrainStatus(HamJet::Types::XCTypes::ElectricPropulsionStatus electricpropulsionstatus, bool electricpropulsionhasfault, bool electricpropulsioninlocal, HamJet::Types::XCTypes::RPMBipolar propulsionlinerpm, HamJet::Types::XCTypes::PropulsionLinePowerMode powermode, HamJet::Types::XCTypes::TransmissionGear shaftengagement, HamJet::Types::XCTypes::Discrete zerothrustelectricstopstatus, HamJet::Types::XCTypes::TimeIntervalShort zerothrustelectricstoptimeout, HamJet::Types::XCTypes::TimeIntervalShort enginestoptimeout)
{
    ElectricPropulsionStatus = electricpropulsionstatus;
    ElectricPropulsionHasFault = electricpropulsionhasfault;
    ElectricPropulsionInLocal = electricpropulsioninlocal;
    PropulsionLineRPM = propulsionlinerpm;
    PowerMode = powermode;
    ShaftEngagement = shaftengagement;
    ZeroThrustElectricStopStatus = zerothrustelectricstopstatus;
    ZeroThrustElectricStopTimeout = zerothrustelectricstoptimeout;
    EngineStopTimeout = enginestoptimeout;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::HybridPowertrainStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( ElectricPropulsionStatus, packer );
        HamJet::Types::PackInto<bool, 1>( ElectricPropulsionHasFault, packer );
        HamJet::Types::PackInto<bool, 1>( ElectricPropulsionInLocal, packer );
        HamJet::Types::PackInto( PropulsionLineRPM, packer );
        HamJet::Types::PackInto( PowerMode, packer );
        HamJet::Types::PackInto( ShaftEngagement, packer );
        HamJet::Types::PackInto( ZeroThrustElectricStopStatus, packer );
        HamJet::Types::PackInto( ZeroThrustElectricStopTimeout, packer );
        HamJet::Types::PackInto( EngineStopTimeout, packer );
        // 16 bit fill
        packer.Add( 0xFFFFFFFFuL, 16 );
        static_assert( ( 64 % 8 ) == 0, "HybridPowertrainStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::HybridPowertrainStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    ElectricPropulsionStatus = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ElectricPropulsionStatus>( unpacker );
    ElectricPropulsionHasFault = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    ElectricPropulsionInLocal = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    PropulsionLineRPM = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RPMBipolar>( unpacker );
    PowerMode = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PropulsionLinePowerMode>( unpacker );
    ShaftEngagement = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::TransmissionGear>( unpacker );
    ZeroThrustElectricStopStatus = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    ZeroThrustElectricStopTimeout = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::TimeIntervalShort>( unpacker );
    EngineStopTimeout = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::TimeIntervalShort>( unpacker );
    // 16 bit fill
    unpacker.Skip(16);
    return true;
}
bool XCProtocol::HybridPowertrainStatus::operator==( const XCProtocol::HybridPowertrainStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->ElectricPropulsionStatus == other.ElectricPropulsionStatus);
    isEqual = isEqual && (this->ElectricPropulsionHasFault == other.ElectricPropulsionHasFault);
    isEqual = isEqual && (this->ElectricPropulsionInLocal == other.ElectricPropulsionInLocal);
    isEqual = isEqual && (this->PropulsionLineRPM == other.PropulsionLineRPM);
    isEqual = isEqual && (this->PowerMode == other.PowerMode);
    isEqual = isEqual && (this->ShaftEngagement == other.ShaftEngagement);
    isEqual = isEqual && (this->ZeroThrustElectricStopStatus == other.ZeroThrustElectricStopStatus);
    isEqual = isEqual && (this->ZeroThrustElectricStopTimeout == other.ZeroThrustElectricStopTimeout);
    isEqual = isEqual && (this->EngineStopTimeout == other.EngineStopTimeout);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the maximum available RPM value for each Propulsion-Line mode.
//  Modes that are not available will be set to NotFitted.: 0xff5c
//////////////////////////////////////////////////////////////////////////////

XCProtocol::HybridPowertrainModeLimits::HybridPowertrainModeLimits(HamJet::Types::XCTypes::RPM maximumelectricrpm, HamJet::Types::XCTypes::RPM maximumdieselrpm, HamJet::Types::XCTypes::RPM maximumgenerationrpm, HamJet::Types::XCTypes::RPM maximumboostrpm)
{
    MaximumElectricRPM = maximumelectricrpm;
    MaximumDieselRPM = maximumdieselrpm;
    MaximumGenerationRPM = maximumgenerationrpm;
    MaximumBoostRPM = maximumboostrpm;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::HybridPowertrainModeLimits::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( MaximumElectricRPM, packer );
        HamJet::Types::PackInto( MaximumDieselRPM, packer );
        HamJet::Types::PackInto( MaximumGenerationRPM, packer );
        HamJet::Types::PackInto( MaximumBoostRPM, packer );
        static_assert( ( 64 % 8 ) == 0, "HybridPowertrainModeLimits: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::HybridPowertrainModeLimits::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    MaximumElectricRPM = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RPM>( unpacker );
    MaximumDieselRPM = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RPM>( unpacker );
    MaximumGenerationRPM = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RPM>( unpacker );
    MaximumBoostRPM = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RPM>( unpacker );
    return true;
}
bool XCProtocol::HybridPowertrainModeLimits::operator==( const XCProtocol::HybridPowertrainModeLimits& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->MaximumElectricRPM == other.MaximumElectricRPM);
    isEqual = isEqual && (this->MaximumDieselRPM == other.MaximumDieselRPM);
    isEqual = isEqual && (this->MaximumGenerationRPM == other.MaximumGenerationRPM);
    isEqual = isEqual && (this->MaximumBoostRPM == other.MaximumBoostRPM);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the overall RPM limits of the Propulsion-Line.: 0xff5d
//////////////////////////////////////////////////////////////////////////////

XCProtocol::HybridPowertrainLimits::HybridPowertrainLimits(HamJet::Types::XCTypes::RPM idlerpm, HamJet::Types::XCTypes::RPM maximumrpm, HamJet::Types::XCTypes::RPM maximumgenerationpowerpoint)
{
    IdleRPM = idlerpm;
    MaximumRPM = maximumrpm;
    MaximumGenerationPowerPoint = maximumgenerationpowerpoint;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::HybridPowertrainLimits::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( IdleRPM, packer );
        HamJet::Types::PackInto( MaximumRPM, packer );
        HamJet::Types::PackInto( MaximumGenerationPowerPoint, packer );
        // 16 bit fill
        packer.Add( 0xFFFFFFFFuL, 16 );
        static_assert( ( 64 % 8 ) == 0, "HybridPowertrainLimits: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::HybridPowertrainLimits::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    IdleRPM = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RPM>( unpacker );
    MaximumRPM = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RPM>( unpacker );
    MaximumGenerationPowerPoint = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RPM>( unpacker );
    // 16 bit fill
    unpacker.Skip(16);
    return true;
}
bool XCProtocol::HybridPowertrainLimits::operator==( const XCProtocol::HybridPowertrainLimits& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->IdleRPM == other.IdleRPM);
    isEqual = isEqual && (this->MaximumRPM == other.MaximumRPM);
    isEqual = isEqual && (this->MaximumGenerationPowerPoint == other.MaximumGenerationPowerPoint);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the operational status of a Propulsion-Line's Electric Machine. Also reports its fault status and load percentage.: 0xff5e
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ElectricMachineStatus::ElectricMachineStatus(HamJet::Types::XCTypes::OperationalStatus status, bool hasfault, HamJet::Types::XCTypes::MonitoredPercentageShort loadpercentage)
{
    Status = status;
    HasFault = hasfault;
    LoadPercentage = loadpercentage;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ElectricMachineStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Status, packer );
        HamJet::Types::PackInto<bool, 1>( HasFault, packer );
        HamJet::Types::PackInto( LoadPercentage, packer );
        // 49 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 49 );
        static_assert( ( 64 % 8 ) == 0, "ElectricMachineStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ElectricMachineStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Status = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::OperationalStatus>( unpacker );
    HasFault = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    LoadPercentage = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredPercentageShort>( unpacker );
    // 49 bit fill
    unpacker.Skip(49);
    return true;
}
bool XCProtocol::ElectricMachineStatus::operator==( const XCProtocol::ElectricMachineStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Status == other.Status);
    isEqual = isEqual && (this->HasFault == other.HasFault);
    isEqual = isEqual && (this->LoadPercentage == other.LoadPercentage);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the temperature of a Propulsion-Line's Electric Machine. Includes winding and bearing temperatures.
//  An Electric Machine typically contains 3 physical windings, named U, V, and W. And it typically
//  has two bearings, named D (drive) and N (neutral).: 0xff5f
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ElectricMachineTemperatures::ElectricMachineTemperatures(HamJet::Types::XCTypes::MonitoredTemperature uwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature vwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature wwindingtemperature, HamJet::Types::XCTypes::MonitoredTemperature dbearingtemperature, HamJet::Types::XCTypes::MonitoredTemperature nbearingtemperature)
{
    UWindingTemperature = uwindingtemperature;
    VWindingTemperature = vwindingtemperature;
    WWindingTemperature = wwindingtemperature;
    DBearingTemperature = dbearingtemperature;
    NBearingTemperature = nbearingtemperature;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ElectricMachineTemperatures::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( UWindingTemperature, packer );
        HamJet::Types::PackInto( VWindingTemperature, packer );
        HamJet::Types::PackInto( WWindingTemperature, packer );
        HamJet::Types::PackInto( DBearingTemperature, packer );
        HamJet::Types::PackInto( NBearingTemperature, packer );
        // 14 bit fill
        packer.Add( 0xFFFFFFFFuL, 14 );
        static_assert( ( 64 % 8 ) == 0, "ElectricMachineTemperatures: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ElectricMachineTemperatures::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    UWindingTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    VWindingTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    WWindingTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    DBearingTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    NBearingTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    // 14 bit fill
    unpacker.Skip(14);
    return true;
}
bool XCProtocol::ElectricMachineTemperatures::operator==( const XCProtocol::ElectricMachineTemperatures& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->UWindingTemperature == other.UWindingTemperature);
    isEqual = isEqual && (this->VWindingTemperature == other.VWindingTemperature);
    isEqual = isEqual && (this->WWindingTemperature == other.WWindingTemperature);
    isEqual = isEqual && (this->DBearingTemperature == other.DBearingTemperature);
    isEqual = isEqual && (this->NBearingTemperature == other.NBearingTemperature);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the vessel's estimated remaining range in distance and time.: 0xff60
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ElectricRangeFeedback::ElectricRangeFeedback(HamJet::Types::XCTypes::RangeDistance distanceremaining, HamJet::Types::XCTypes::RangeTime timeremaining, HamJet::Types::XCTypes::RangeTime timetofullcharge)
{
    DistanceRemaining = distanceremaining;
    TimeRemaining = timeremaining;
    TimeToFullCharge = timetofullcharge;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ElectricRangeFeedback::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( DistanceRemaining, packer );
        HamJet::Types::PackInto( TimeRemaining, packer );
        HamJet::Types::PackInto( TimeToFullCharge, packer );
        // 16 bit fill
        packer.Add( 0xFFFFFFFFuL, 16 );
        static_assert( ( 64 % 8 ) == 0, "ElectricRangeFeedback: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ElectricRangeFeedback::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    DistanceRemaining = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RangeDistance>( unpacker );
    TimeRemaining = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RangeTime>( unpacker );
    TimeToFullCharge = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::RangeTime>( unpacker );
    // 16 bit fill
    unpacker.Skip(16);
    return true;
}
bool XCProtocol::ElectricRangeFeedback::operator==( const XCProtocol::ElectricRangeFeedback& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->DistanceRemaining == other.DistanceRemaining);
    isEqual = isEqual && (this->TimeRemaining == other.TimeRemaining);
    isEqual = isEqual && (this->TimeToFullCharge == other.TimeToFullCharge);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Vessel power mode and mode availability information for Electric and Hybrid vessels.: 0xff61
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ElectricAndHybridVesselStatus::ElectricAndHybridVesselStatus(HamJet::Types::XCTypes::VesselPowerMode vesselpowermode, bool hybridautomaticisavailable, bool hybridelectricisavailable, bool hybridboostisavailable, bool hybriddieselisavailable, bool hybridgenerationisavailable, bool shorechargingstartisavailable, bool shorechargingstopisavailable, const bool* electricalsystemstopisavailable, uint32_t numElectricalSystemStopIsAvailable, const bool* electricalsystemswitchboardstartisavailable, uint32_t numElectricalSystemSwitchboardStartIsAvailable, const bool* electricalsystemgensetstartisavailable, uint32_t numElectricalSystemGensetStartIsAvailable, const bool* begingensetwarmupisavailable, uint32_t numBeginGensetWarmUpIsAvailable, const bool* cancelgensetwarmupisavailable, uint32_t numCancelGensetWarmUpIsAvailable)
{
    uint32_t toCopy;
    VesselPowerMode = vesselpowermode;
    HybridAutomaticIsAvailable = hybridautomaticisavailable;
    HybridElectricIsAvailable = hybridelectricisavailable;
    HybridBoostIsAvailable = hybridboostisavailable;
    HybridDieselIsAvailable = hybriddieselisavailable;
    HybridGenerationIsAvailable = hybridgenerationisavailable;
    ShoreChargingStartIsAvailable = shorechargingstartisavailable;
    ShoreChargingStopIsAvailable = shorechargingstopisavailable;
    toCopy = numElectricalSystemStopIsAvailable;
    if (numElectricalSystemStopIsAvailable > 2)
    {
        toCopy = 2;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        ElectricalSystemStopIsAvailable[i] = electricalsystemstopisavailable[i];
    }
    toCopy = numElectricalSystemSwitchboardStartIsAvailable;
    if (numElectricalSystemSwitchboardStartIsAvailable > 2)
    {
        toCopy = 2;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        ElectricalSystemSwitchboardStartIsAvailable[i] = electricalsystemswitchboardstartisavailable[i];
    }
    toCopy = numElectricalSystemGensetStartIsAvailable;
    if (numElectricalSystemGensetStartIsAvailable > 2)
    {
        toCopy = 2;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        ElectricalSystemGensetStartIsAvailable[i] = electricalsystemgensetstartisavailable[i];
    }
    toCopy = numBeginGensetWarmUpIsAvailable;
    if (numBeginGensetWarmUpIsAvailable > 2)
    {
        toCopy = 2;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        BeginGensetWarmUpIsAvailable[i] = begingensetwarmupisavailable[i];
    }
    toCopy = numCancelGensetWarmUpIsAvailable;
    if (numCancelGensetWarmUpIsAvailable > 2)
    {
        toCopy = 2;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        CancelGensetWarmUpIsAvailable[i] = cancelgensetwarmupisavailable[i];
    }
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ElectricAndHybridVesselStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( VesselPowerMode, packer );
        HamJet::Types::PackInto<bool, 1>( HybridAutomaticIsAvailable, packer );
        HamJet::Types::PackInto<bool, 1>( HybridElectricIsAvailable, packer );
        HamJet::Types::PackInto<bool, 1>( HybridBoostIsAvailable, packer );
        HamJet::Types::PackInto<bool, 1>( HybridDieselIsAvailable, packer );
        HamJet::Types::PackInto<bool, 1>( HybridGenerationIsAvailable, packer );
        HamJet::Types::PackInto<bool, 1>( ShoreChargingStartIsAvailable, packer );
        HamJet::Types::PackInto<bool, 1>( ShoreChargingStopIsAvailable, packer );
        for (uint32_t i = 0; i < 2; i++)
        {
            HamJet::Types::PackInto<bool, 1>( ElectricalSystemStopIsAvailable[i], packer );
        }
        for (uint32_t i = 0; i < 2; i++)
        {
            HamJet::Types::PackInto<bool, 1>( ElectricalSystemSwitchboardStartIsAvailable[i], packer );
        }
        for (uint32_t i = 0; i < 2; i++)
        {
            HamJet::Types::PackInto<bool, 1>( ElectricalSystemGensetStartIsAvailable[i], packer );
        }
        for (uint32_t i = 0; i < 2; i++)
        {
            HamJet::Types::PackInto<bool, 1>( BeginGensetWarmUpIsAvailable[i], packer );
        }
        for (uint32_t i = 0; i < 2; i++)
        {
            HamJet::Types::PackInto<bool, 1>( CancelGensetWarmUpIsAvailable[i], packer );
        }
        // 43 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 43 );
        static_assert( ( 64 % 8 ) == 0, "ElectricAndHybridVesselStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ElectricAndHybridVesselStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    VesselPowerMode = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::VesselPowerMode>( unpacker );
    HybridAutomaticIsAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    HybridElectricIsAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    HybridBoostIsAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    HybridDieselIsAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    HybridGenerationIsAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    ShoreChargingStartIsAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    ShoreChargingStopIsAvailable = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    for (uint32_t i = 0; ( ( i < 2 ) && ( (unpacker.RemainingBits()) >= 1 ) ); i++)
    {
         ElectricalSystemStopIsAvailable[i] = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    }
    for (uint32_t i = 0; ( ( i < 2 ) && ( (unpacker.RemainingBits()) >= 1 ) ); i++)
    {
         ElectricalSystemSwitchboardStartIsAvailable[i] = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    }
    for (uint32_t i = 0; ( ( i < 2 ) && ( (unpacker.RemainingBits()) >= 1 ) ); i++)
    {
         ElectricalSystemGensetStartIsAvailable[i] = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    }
    for (uint32_t i = 0; ( ( i < 2 ) && ( (unpacker.RemainingBits()) >= 1 ) ); i++)
    {
         BeginGensetWarmUpIsAvailable[i] = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    }
    for (uint32_t i = 0; ( ( i < 2 ) && ( (unpacker.RemainingBits()) >= 1 ) ); i++)
    {
         CancelGensetWarmUpIsAvailable[i] = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    }
    // 43 bit fill
    unpacker.Skip(43);
    return true;
}
bool XCProtocol::ElectricAndHybridVesselStatus::operator==( const XCProtocol::ElectricAndHybridVesselStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->VesselPowerMode == other.VesselPowerMode);
    isEqual = isEqual && (this->HybridAutomaticIsAvailable == other.HybridAutomaticIsAvailable);
    isEqual = isEqual && (this->HybridElectricIsAvailable == other.HybridElectricIsAvailable);
    isEqual = isEqual && (this->HybridBoostIsAvailable == other.HybridBoostIsAvailable);
    isEqual = isEqual && (this->HybridDieselIsAvailable == other.HybridDieselIsAvailable);
    isEqual = isEqual && (this->HybridGenerationIsAvailable == other.HybridGenerationIsAvailable);
    isEqual = isEqual && (this->ShoreChargingStartIsAvailable == other.ShoreChargingStartIsAvailable);
    isEqual = isEqual && (this->ShoreChargingStopIsAvailable == other.ShoreChargingStopIsAvailable);
    for (uint32_t i = 0; i < 2 && isEqual; i++)
    {
        isEqual = isEqual && (this->ElectricalSystemStopIsAvailable[i] == other.ElectricalSystemStopIsAvailable[i]);
    }
    for (uint32_t i = 0; i < 2 && isEqual; i++)
    {
        isEqual = isEqual && (this->ElectricalSystemSwitchboardStartIsAvailable[i] == other.ElectricalSystemSwitchboardStartIsAvailable[i]);
    }
    for (uint32_t i = 0; i < 2 && isEqual; i++)
    {
        isEqual = isEqual && (this->ElectricalSystemGensetStartIsAvailable[i] == other.ElectricalSystemGensetStartIsAvailable[i]);
    }
    for (uint32_t i = 0; i < 2 && isEqual; i++)
    {
        isEqual = isEqual && (this->BeginGensetWarmUpIsAvailable[i] == other.BeginGensetWarmUpIsAvailable[i]);
    }
    for (uint32_t i = 0; i < 2 && isEqual; i++)
    {
        isEqual = isEqual && (this->CancelGensetWarmUpIsAvailable[i] == other.CancelGensetWarmUpIsAvailable[i]);
    }
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Electric and hybrid-specific button input for associated input to an Operator Position.: 0xff62
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ElectricAndHybridButtonInput::ElectricAndHybridButtonInput(HamJet::Types::XCTypes::Discrete hybridautomatic, HamJet::Types::XCTypes::Discrete hybridelectric, HamJet::Types::XCTypes::Discrete hybriddiesel, HamJet::Types::XCTypes::Discrete hybridgeneration, HamJet::Types::XCTypes::Discrete hybridboost, const HamJet::Types::XCTypes::Discrete* clearelectricalsystemfaults, uint32_t numClearElectricalSystemFaults, HamJet::Types::XCTypes::Discrete shorechargingstart, HamJet::Types::XCTypes::Discrete shorechargingstop, HamJet::Types::XCTypes::Discrete hybridgensetnominal, HamJet::Types::XCTypes::Discrete hybridgensetmaximum, const HamJet::Types::XCTypes::Discrete* electricalsystemstop, uint32_t numElectricalSystemStop, const HamJet::Types::XCTypes::Discrete* electricalsystemswitchboardstart, uint32_t numElectricalSystemSwitchboardStart, const HamJet::Types::XCTypes::Discrete* electricalsystemgensetstart, uint32_t numElectricalSystemGensetStart, const HamJet::Types::XCTypes::Discrete* begingensetwarmup, uint32_t numBeginGensetWarmUp, const HamJet::Types::XCTypes::Discrete* cancelgensetwarmup, uint32_t numCancelGensetWarmUp)
{
    uint32_t toCopy;
    HybridAutomatic = hybridautomatic;
    HybridElectric = hybridelectric;
    HybridDiesel = hybriddiesel;
    HybridGeneration = hybridgeneration;
    HybridBoost = hybridboost;
    toCopy = numClearElectricalSystemFaults;
    if (numClearElectricalSystemFaults > 2)
    {
        toCopy = 2;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        ClearElectricalSystemFaults[i] = clearelectricalsystemfaults[i];
    }
    ShoreChargingStart = shorechargingstart;
    ShoreChargingStop = shorechargingstop;
    HybridGensetNominal = hybridgensetnominal;
    HybridGensetMaximum = hybridgensetmaximum;
    toCopy = numElectricalSystemStop;
    if (numElectricalSystemStop > 2)
    {
        toCopy = 2;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        ElectricalSystemStop[i] = electricalsystemstop[i];
    }
    toCopy = numElectricalSystemSwitchboardStart;
    if (numElectricalSystemSwitchboardStart > 2)
    {
        toCopy = 2;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        ElectricalSystemSwitchboardStart[i] = electricalsystemswitchboardstart[i];
    }
    toCopy = numElectricalSystemGensetStart;
    if (numElectricalSystemGensetStart > 2)
    {
        toCopy = 2;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        ElectricalSystemGensetStart[i] = electricalsystemgensetstart[i];
    }
    toCopy = numBeginGensetWarmUp;
    if (numBeginGensetWarmUp > 2)
    {
        toCopy = 2;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        BeginGensetWarmUp[i] = begingensetwarmup[i];
    }
    toCopy = numCancelGensetWarmUp;
    if (numCancelGensetWarmUp > 2)
    {
        toCopy = 2;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        CancelGensetWarmUp[i] = cancelgensetwarmup[i];
    }
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ElectricAndHybridButtonInput::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( HybridAutomatic, packer );
        HamJet::Types::PackInto( HybridElectric, packer );
        HamJet::Types::PackInto( HybridDiesel, packer );
        HamJet::Types::PackInto( HybridGeneration, packer );
        HamJet::Types::PackInto( HybridBoost, packer );
        for (uint32_t i = 0; i < 2; i++)
        {
            HamJet::Types::PackInto( ClearElectricalSystemFaults[i], packer );
        }
        HamJet::Types::PackInto( ShoreChargingStart, packer );
        HamJet::Types::PackInto( ShoreChargingStop, packer );
        HamJet::Types::PackInto( HybridGensetNominal, packer );
        HamJet::Types::PackInto( HybridGensetMaximum, packer );
        for (uint32_t i = 0; i < 2; i++)
        {
            HamJet::Types::PackInto( ElectricalSystemStop[i], packer );
        }
        for (uint32_t i = 0; i < 2; i++)
        {
            HamJet::Types::PackInto( ElectricalSystemSwitchboardStart[i], packer );
        }
        for (uint32_t i = 0; i < 2; i++)
        {
            HamJet::Types::PackInto( ElectricalSystemGensetStart[i], packer );
        }
        for (uint32_t i = 0; i < 2; i++)
        {
            HamJet::Types::PackInto( BeginGensetWarmUp[i], packer );
        }
        for (uint32_t i = 0; i < 2; i++)
        {
            HamJet::Types::PackInto( CancelGensetWarmUp[i], packer );
        }
        // 22 bit fill
        packer.Add( 0xFFFFFFFFuL, 22 );
        static_assert( ( 64 % 8 ) == 0, "ElectricAndHybridButtonInput: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ElectricAndHybridButtonInput::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    HybridAutomatic = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    HybridElectric = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    HybridDiesel = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    HybridGeneration = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    HybridBoost = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    for (uint32_t i = 0; ( ( i < 2 ) && ( (unpacker.RemainingBits()) >= 2 ) ); i++)
    {
         ClearElectricalSystemFaults[i] = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    }
    ShoreChargingStart = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    ShoreChargingStop = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    HybridGensetNominal = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    HybridGensetMaximum = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    for (uint32_t i = 0; ( ( i < 2 ) && ( (unpacker.RemainingBits()) >= 2 ) ); i++)
    {
         ElectricalSystemStop[i] = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    }
    for (uint32_t i = 0; ( ( i < 2 ) && ( (unpacker.RemainingBits()) >= 2 ) ); i++)
    {
         ElectricalSystemSwitchboardStart[i] = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    }
    for (uint32_t i = 0; ( ( i < 2 ) && ( (unpacker.RemainingBits()) >= 2 ) ); i++)
    {
         ElectricalSystemGensetStart[i] = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    }
    for (uint32_t i = 0; ( ( i < 2 ) && ( (unpacker.RemainingBits()) >= 2 ) ); i++)
    {
         BeginGensetWarmUp[i] = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    }
    for (uint32_t i = 0; ( ( i < 2 ) && ( (unpacker.RemainingBits()) >= 2 ) ); i++)
    {
         CancelGensetWarmUp[i] = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    }
    // 22 bit fill
    unpacker.Skip(22);
    return true;
}
bool XCProtocol::ElectricAndHybridButtonInput::operator==( const XCProtocol::ElectricAndHybridButtonInput& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->HybridAutomatic == other.HybridAutomatic);
    isEqual = isEqual && (this->HybridElectric == other.HybridElectric);
    isEqual = isEqual && (this->HybridDiesel == other.HybridDiesel);
    isEqual = isEqual && (this->HybridGeneration == other.HybridGeneration);
    isEqual = isEqual && (this->HybridBoost == other.HybridBoost);
    for (uint32_t i = 0; i < 2 && isEqual; i++)
    {
        isEqual = isEqual && (this->ClearElectricalSystemFaults[i] == other.ClearElectricalSystemFaults[i]);
    }
    isEqual = isEqual && (this->ShoreChargingStart == other.ShoreChargingStart);
    isEqual = isEqual && (this->ShoreChargingStop == other.ShoreChargingStop);
    isEqual = isEqual && (this->HybridGensetNominal == other.HybridGensetNominal);
    isEqual = isEqual && (this->HybridGensetMaximum == other.HybridGensetMaximum);
    for (uint32_t i = 0; i < 2 && isEqual; i++)
    {
        isEqual = isEqual && (this->ElectricalSystemStop[i] == other.ElectricalSystemStop[i]);
    }
    for (uint32_t i = 0; i < 2 && isEqual; i++)
    {
        isEqual = isEqual && (this->ElectricalSystemSwitchboardStart[i] == other.ElectricalSystemSwitchboardStart[i]);
    }
    for (uint32_t i = 0; i < 2 && isEqual; i++)
    {
        isEqual = isEqual && (this->ElectricalSystemGensetStart[i] == other.ElectricalSystemGensetStart[i]);
    }
    for (uint32_t i = 0; i < 2 && isEqual; i++)
    {
        isEqual = isEqual && (this->BeginGensetWarmUp[i] == other.BeginGensetWarmUp[i]);
    }
    for (uint32_t i = 0; i < 2 && isEqual; i++)
    {
        isEqual = isEqual && (this->CancelGensetWarmUp[i] == other.CancelGensetWarmUp[i]);
    }
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Button input for associated input to an Operator Position.: 0xff63
//////////////////////////////////////////////////////////////////////////////

XCProtocol::OperatorPositionButtonInput::OperatorPositionButtonInput(HamJet::Types::XCTypes::Discrete alarmackorsilence)
{
    AlarmAckOrSilence = alarmackorsilence;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::OperatorPositionButtonInput::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( AlarmAckOrSilence, packer );
        // 62 bit fill
        packer.AddULong( 0xFFFFFFFFFFFFFFFFuLL, 62 );
        static_assert( ( 64 % 8 ) == 0, "OperatorPositionButtonInput: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::OperatorPositionButtonInput::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    AlarmAckOrSilence = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Discrete>( unpacker );
    // 62 bit fill
    unpacker.Skip(62);
    return true;
}
bool XCProtocol::OperatorPositionButtonInput::operator==( const XCProtocol::OperatorPositionButtonInput& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->AlarmAckOrSilence == other.AlarmAckOrSilence);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Operator Position Alarm Status: 0xff64
//////////////////////////////////////////////////////////////////////////////

XCProtocol::OperatorPositionStatus::OperatorPositionStatus(HamJet::Types::XCTypes::ControlStation controlstation, HamJet::Types::XCTypes::OperatorPosition operatorposition, HamJet::Types::XCTypes::AlarmCode indicatedalarmcode, HamJet::Types::XCTypes::Address indicatedalarmsource, HamJet::Types::XCTypes::AlarmSubcode indicatedalarmsubcode, HamJet::Types::XCTypes::AlarmOrigin indicatedalarmorigin, bool incontrol)
{
    ControlStation = controlstation;
    OperatorPosition = operatorposition;
    IndicatedAlarmCode = indicatedalarmcode;
    IndicatedAlarmSource = indicatedalarmsource;
    IndicatedAlarmSubcode = indicatedalarmsubcode;
    IndicatedAlarmOrigin = indicatedalarmorigin;
    InControl = incontrol;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::OperatorPositionStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( ControlStation, packer );
        HamJet::Types::PackInto( OperatorPosition, packer );
        HamJet::Types::PackInto( IndicatedAlarmCode, packer );
        HamJet::Types::PackInto( IndicatedAlarmSource, packer );
        HamJet::Types::PackInto( IndicatedAlarmSubcode, packer );
        HamJet::Types::PackInto( IndicatedAlarmOrigin, packer );
        HamJet::Types::PackInto<bool, 1>( InControl, packer );
        // 9 bit fill
        packer.Add( 0xFFFFFFFFuL, 9 );
        static_assert( ( 64 % 8 ) == 0, "OperatorPositionStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::OperatorPositionStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    ControlStation = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ControlStation>( unpacker );
    OperatorPosition = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::OperatorPosition>( unpacker );
    IndicatedAlarmCode = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::AlarmCode>( unpacker );
    IndicatedAlarmSource = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
    IndicatedAlarmSubcode = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::AlarmSubcode>( unpacker );
    IndicatedAlarmOrigin = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::AlarmOrigin>( unpacker );
    InControl = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 9 bit fill
    unpacker.Skip(9);
    return true;
}
bool XCProtocol::OperatorPositionStatus::operator==( const XCProtocol::OperatorPositionStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->ControlStation == other.ControlStation);
    isEqual = isEqual && (this->OperatorPosition == other.OperatorPosition);
    isEqual = isEqual && (this->IndicatedAlarmCode == other.IndicatedAlarmCode);
    isEqual = isEqual && (this->IndicatedAlarmSource == other.IndicatedAlarmSource);
    isEqual = isEqual && (this->IndicatedAlarmSubcode == other.IndicatedAlarmSubcode);
    isEqual = isEqual && (this->IndicatedAlarmOrigin == other.IndicatedAlarmOrigin);
    isEqual = isEqual && (this->InControl == other.InControl);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Attempt to reset the sub-system related to an alarm.
//  Not supported on all systems, and may not be supported for all alarm codes.: 0xff65
//////////////////////////////////////////////////////////////////////////////

XCProtocol::SubSystemReset::SubSystemReset(HamJet::Types::XCTypes::Address target, HamJet::Types::XCTypes::AlarmCode code, HamJet::Types::XCTypes::AlarmSubcode subcode, HamJet::Types::XCTypes::AlarmOrigin origin)
{
    Target = target;
    Code = code;
    Subcode = subcode;
    Origin = origin;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::SubSystemReset::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Target, packer );
        HamJet::Types::PackInto( Code, packer );
        HamJet::Types::PackInto( Subcode, packer );
        HamJet::Types::PackInto( Origin, packer );
        // 16 bit fill
        packer.Add( 0xFFFFFFFFuL, 16 );
        static_assert( ( 64 % 8 ) == 0, "SubSystemReset: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::SubSystemReset::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Target = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Address>( unpacker );
    Code = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::AlarmCode>( unpacker );
    Subcode = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::AlarmSubcode>( unpacker );
    Origin = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::AlarmOrigin>( unpacker );
    // 16 bit fill
    unpacker.Skip(16);
    return true;
}
bool XCProtocol::SubSystemReset::operator==( const XCProtocol::SubSystemReset& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Target == other.Target);
    isEqual = isEqual && (this->Code == other.Code);
    isEqual = isEqual && (this->Subcode == other.Subcode);
    isEqual = isEqual && (this->Origin == other.Origin);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the fault status and coolant temperature values of a stack of battery modules.: 0xff66
//////////////////////////////////////////////////////////////////////////////

XCProtocol::BatteryStackStatus::BatteryStackStatus(HamJet::Types::XCTypes::BatteryStack stack, HamJet::Types::XCTypes::MonitoredTemperature inletcoolanttemperature, HamJet::Types::XCTypes::MonitoredTemperature outletcoolanttemperature, HamJet::Types::XCTypes::PercentageShort minimumrequiredcoolantflow, bool hasfault)
{
    Stack = stack;
    InletCoolantTemperature = inletcoolanttemperature;
    OutletCoolantTemperature = outletcoolanttemperature;
    MinimumRequiredCoolantFlow = minimumrequiredcoolantflow;
    HasFault = hasfault;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::BatteryStackStatus::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( Stack, packer );
        HamJet::Types::PackInto( InletCoolantTemperature, packer );
        HamJet::Types::PackInto( OutletCoolantTemperature, packer );
        HamJet::Types::PackInto( MinimumRequiredCoolantFlow, packer );
        HamJet::Types::PackInto<bool, 1>( HasFault, packer );
        // 27 bit fill
        packer.Add( 0xFFFFFFFFuL, 27 );
        static_assert( ( 64 % 8 ) == 0, "BatteryStackStatus: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::BatteryStackStatus::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    Stack = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::BatteryStack>( unpacker );
    InletCoolantTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    OutletCoolantTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperature>( unpacker );
    MinimumRequiredCoolantFlow = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageShort>( unpacker );
    HasFault = HamJet::Types::UnpackFrom<bool, 1>( unpacker );
    // 27 bit fill
    unpacker.Skip(27);
    return true;
}
bool XCProtocol::BatteryStackStatus::operator==( const XCProtocol::BatteryStackStatus& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->Stack == other.Stack);
    isEqual = isEqual && (this->InletCoolantTemperature == other.InletCoolantTemperature);
    isEqual = isEqual && (this->OutletCoolantTemperature == other.OutletCoolantTemperature);
    isEqual = isEqual && (this->MinimumRequiredCoolantFlow == other.MinimumRequiredCoolantFlow);
    isEqual = isEqual && (this->HasFault == other.HasFault);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  Reports the Battery String's Cell Temperature status.: 0xff67
//////////////////////////////////////////////////////////////////////////////

XCProtocol::BatteryCellTemperatures::BatteryCellTemperatures(HamJet::Types::XCTypes::BatteryString batterystring, HamJet::Types::XCTypes::MonitoredTemperatureFine minimumcelltemperature, HamJet::Types::XCTypes::MonitoredTemperatureFine averagecelltemperature, HamJet::Types::XCTypes::MonitoredTemperatureFine maximumcelltemperature)
{
    BatteryString = batterystring;
    MinimumCellTemperature = minimumcelltemperature;
    AverageCellTemperature = averagecelltemperature;
    MaximumCellTemperature = maximumcelltemperature;
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::BatteryCellTemperatures::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        HamJet::Types::PackInto( BatteryString, packer );
        HamJet::Types::PackInto( MinimumCellTemperature, packer );
        HamJet::Types::PackInto( AverageCellTemperature, packer );
        HamJet::Types::PackInto( MaximumCellTemperature, packer );
        // 2 bit fill
        packer.Add( 0xFFFFFFFFuL, 2 );
        static_assert( ( 64 % 8 ) == 0, "BatteryCellTemperatures: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::BatteryCellTemperatures::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    BatteryString = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::BatteryString>( unpacker );
    MinimumCellTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperatureFine>( unpacker );
    AverageCellTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperatureFine>( unpacker );
    MaximumCellTemperature = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredTemperatureFine>( unpacker );
    // 2 bit fill
    unpacker.Skip(2);
    return true;
}
bool XCProtocol::BatteryCellTemperatures::operator==( const XCProtocol::BatteryCellTemperatures& other ) const
{
    bool isEqual = true;
    isEqual = isEqual && (this->BatteryString == other.BatteryString);
    isEqual = isEqual && (this->MinimumCellTemperature == other.MinimumCellTemperature);
    isEqual = isEqual && (this->AverageCellTemperature == other.AverageCellTemperature);
    isEqual = isEqual && (this->MaximumCellTemperature == other.MaximumCellTemperature);
    return isEqual;
}
//////////////////////////////////////////////////////////////////////////////
//  An Error Page contains up to two (Error Code, Error Subcode) pairs. Each error is uniquely identified
//  by the combination of Error Code, Error Subcode, and sending address. The sending address identifies
//  the origin. Multiple Error Pages are sent to comprise an error list of active errors. Each unique error
//  only occurs once in the error list.
//  The encoding of the Error Code and Error Subcode depends on the sending address.
//  The encoding is implementation specific, and not documented here.: 0xff6e
//////////////////////////////////////////////////////////////////////////////

XCProtocol::ErrorPage::ErrorPage(const HamJet::Types::XCTypes::ErrorCode* errorcodes, uint32_t numErrorCodes, const HamJet::Types::XCTypes::ErrorSubcode* errorsubcodes, uint32_t numErrorSubcodes)
{
    uint32_t toCopy;
    toCopy = numErrorCodes;
    if (numErrorCodes > 2)
    {
        toCopy = 2;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        ErrorCodes[i] = errorcodes[i];
    }
    toCopy = numErrorSubcodes;
    if (numErrorSubcodes > 2)
    {
        toCopy = 2;
    }
    for (uint32_t i = 0; i < toCopy; i++)
    {
        ErrorSubcodes[i] = errorsubcodes[i];
    }
}

/// Encode the packable struct into a buffer.
///
int32_t XCProtocol::ErrorPage::PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const
{
    if ( bufferCapacity >= EncodedSize() )
    {
        Packer packer(pbuffer, bufferCapacity);
        for (uint32_t i = 0; i < 2; i++)
        {
            HamJet::Types::PackInto( ErrorCodes[i], packer );
        }
        for (uint32_t i = 0; i < 2; i++)
        {
            HamJet::Types::PackInto( ErrorSubcodes[i], packer );
        }
        static_assert( ( 64 % 8 ) == 0, "ErrorPage: must be byte aligned." );

        return packer.Size();
    }
    else
    {
        return 0;
    }
}

/// Decode the fields from the bytes stored in a buffer.
///
bool XCProtocol::ErrorPage::UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength )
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

    for (uint32_t i = 0; ( ( i < 2 ) && ( (unpacker.RemainingBits()) >= 16 ) ); i++)
    {
         ErrorCodes[i] = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ErrorCode>( unpacker );
    }
    for (uint32_t i = 0; ( ( i < 2 ) && ( (unpacker.RemainingBits()) >= 16 ) ); i++)
    {
         ErrorSubcodes[i] = HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::ErrorSubcode>( unpacker );
    }
    return true;
}
bool XCProtocol::ErrorPage::operator==( const XCProtocol::ErrorPage& other ) const
{
    bool isEqual = true;
    for (uint32_t i = 0; i < 2 && isEqual; i++)
    {
        isEqual = isEqual && (this->ErrorCodes[i] == other.ErrorCodes[i]);
    }
    for (uint32_t i = 0; i < 2 && isEqual; i++)
    {
        isEqual = isEqual && (this->ErrorSubcodes[i] == other.ErrorSubcodes[i]);
    }
    return isEqual;
}



