/// Electrical System specific error controlling.
///

// Includes
#include "ElectricalSystemErrorControllerData.h"
#include "ElectricalSystemInterfaceSourceTracker.h"
#include "HamRTime/Collections/Flags.h"
#include "HamRTime/Utilities/LeakyBucket.h"
#include "ElectricalSystemDirector.h"
#include "ElectricMachineManager.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Utilities;
using namespace XCPElectricalSystemModel;

using ErrorID = AVX3Types::ElectricalSystemErrorID;
using AVX3Types::ESIUControlInterfaceFaultFlagID;
using AVX3Types::ESIUBusGuardianFaultFlagID;
using HJTypes::ElectricMachineMode;
using XCTypes::ElectricalSystemFaultFlagID;
using XCTypes::ElectricPropulsionFaultFlagID;

// Not sure why Crossworks requires template<> here, but it keeps it happy...
template<>
const XCPElectricalSystemErrorControllerData::ErrorMap XCPElectricalSystemErrorControllerData::_Data[]
{
    {
        ErrorID::InternalPower,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ESIUControlInterfaceFaultFlags esiuControlInterfaceFaults(
            {
                ESIUControlInterfaceFaultFlagID::PowerInternal3V3,
                ESIUControlInterfaceFaultFlagID::PowerInternal5V,
            } );
            constexpr Flags esiuBusGuardianFaults(
            {
                ESIUBusGuardianFaultFlagID::PowerInternal3V3,
                ESIUBusGuardianFaultFlagID::PowerInternal3V3E,
                ESIUBusGuardianFaultFlagID::PowerInternal5V,
            } );
            return
            {
                faults.IsPresent( esiuControlInterfaceFaults ) ||
                faults.IsPresent( esiuBusGuardianFaults ),
                faults.LocalSubCode().Value
            };
        }
    },
    {
        ErrorID::LeaderRedundancy,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // PENDING:(WLF:) Assumes Poll time of 100 ms - better to define this somewhere...
            static InstantlyHealingLeakyBucket errorTracker( 101, 10 );
            constexpr Flags flag( ESIUControlInterfaceFaultFlagID::ControlInterfacePeer );
            return { errorTracker.Update( faults.IsPresent( flag ) ), faults.LocalSubCode().Value };
        }
    },
    {
        ErrorID::SourceRedundancy,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static InstantlyHealingLeakyBucket errorTracker( 101, 10 );
            constexpr Flags flag( ESIUControlInterfaceFaultFlagID::SourceRedundancy );
            return { errorTracker.Update( faults.IsPresent( flag ) ), faults.LocalSubCode().Value };
        }
    },
    {
        ErrorID::DEPRECATEDElectricalControlSystemConnection,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Deprecated: This has been moved to a Propulsion-Line Error
            return { false };
        }
    },
    {
        ErrorID::DEPRECATEDElectricalControlSystemComms,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Deprecated: This has been consolidated with the "Timeout" Error in a new Propulsion-Line Error
            return { false };
        }
    },
    {
        ErrorID::DEPRECATEDElectricalControlSystemTimeout,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Deprecated: This has been consolidated with the "Comms" Error in a new Propulsion-Line Error
            return { false };
        }
    },
    {
        ErrorID::DEPRECATEDBatterySystemControllerConnection,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::DEPRECATEDBatterySystemControllerComms,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::LostElectricMachineOutput,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            return cycler.CreateErrorData( ElectricalSystemInterfaceSourceTracker::IsElectricMachineOutputDysfunctional( cycler.Location() ) );
        }
    },
    {
        ErrorID::ElectricMachineRPMChangedUnexpectedly,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            return cycler.CreateErrorData( ElectricMachineManager::RPMChangedUnexpectedly( cycler.Location() ) );
        }
    },
    {
        ErrorID::ElectricMachineRPMNotFollowingUp,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            return cycler.CreateErrorData( ElectricMachineManager::RPMNotFollowingUp( cycler.Location() ) );
        }
    },
    {
        ErrorID::ElectricMachineRPMUnknown,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            return cycler.CreateErrorData( ElectricMachineManager::RPMUnknown( cycler.Location() ) );
        }
    },
    {
        ErrorID::ElectricMachinePowerChangedUnexpectedly,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachinePowerNotFollowingUp,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachinePowerUnknown,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineTorqueChangedUnexpectedly,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineTorqueNotFollowingUp,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineTorqueUnknown,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineModeUnknown,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            return cycler.CreateErrorData( ElectricMachineManager::ModeUnknown( cycler.Location() ) );
        }
    },
    {
        ErrorID::ElectricMachineEnteredOffUnexpectedly,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            return cycler.CreateErrorData( ElectricMachineManager::EnteredModeUnexpectedly( cycler.Location(), ElectricMachineMode::Off ) );
        }
    },
    {
        ErrorID::ElectricMachineEnteredRPMUnexpectedly,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            return cycler.CreateErrorData( ElectricMachineManager::EnteredModeUnexpectedly( cycler.Location(), ElectricMachineMode::RPM ) );
        }
    },
    {
        ErrorID::ElectricMachineEnteredPowerUnexpectedly,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            return cycler.CreateErrorData( ElectricMachineManager::EnteredModeUnexpectedly( cycler.Location(), ElectricMachineMode::Power ) );
        }
    },
    {
        ErrorID::ElectricMachineEnteredTorqueUnexpectedly,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineFailedToEnterOff,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            return cycler.CreateErrorData( ElectricMachineManager::FailedToEnterMode( cycler.Location(), ElectricMachineMode::Off ) );
        }
    },
    {
        ErrorID::ElectricMachineFailedToEnterRPM,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            return cycler.CreateErrorData( ElectricMachineManager::FailedToEnterMode( cycler.Location(), ElectricMachineMode::RPM ) );
        }
    },
    {
        ErrorID::ElectricMachineFailedToEnterPower,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            return cycler.CreateErrorData( ElectricMachineManager::FailedToEnterMode( cycler.Location(), ElectricMachineMode::Power ) );
        }
    },
    {
        ErrorID::ElectricMachineFailedToEnterTorque,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            return cycler.CreateErrorData( ElectricMachineManager::FailedToEnterMode( cycler.Location(), ElectricMachineMode::Torque ) );
        }
    },
    {
        ErrorID::ACIsolatorsOpen,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            constexpr ElectricPropulsionFaultFlags  flag( ElectricPropulsionFaultFlagID::ElectricMachineACIsolatorOpen );
            return cycler.CreateErrorData( faults.IsPresent( flag, cycler.Location() ) );
        }
    },
    {
        ErrorID::BatteryCellTemperatureHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryCellTemperatureLow,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryCellVoltageHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryChargeCurrentDeviation,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryControlSystem,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryControlSystemFault );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryConverter24VSupplyRedundancy,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterComms,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // PENDING - FBA2 - The battery converter errors should be Scope+Instance based (multiple converters per ESS)
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryConverterCommunications );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryConverterCooling,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // PENDING - FBA2 - The battery converter errors should be Scope+Instance based (multiple converters per ESS)
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryConverterCooling );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryConverterCurrentHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryConverterHighCurrent );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryConverterEmergencyStop,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryConverterEmergencyStop );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryConverterFault,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryConverterFault );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryConverterIGBT,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterLocalControl,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryConverterLocalControl );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryConverterShortCircuit,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterSoftware,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterTemperatureHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryConverterHighTemperature );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryConverterTemperatureHighWarning,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryConverterHighTemperatureWarning );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryConverterVoltageHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryConverterHighVoltage );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryCooling,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryCooling );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryCurrentHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryHighCurrent );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryCurrentHighWarning,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryHighCurrentWarning );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryEmergencyStopActivatedString,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryEmergencyStop );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryExtractorFanFailure,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryFault,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryFault );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryFilterCoilPackTemperatureHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryFilterCoilPackTemperatureHighWarning,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterFuse,

        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryGroundFault,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryHVCabinetDoorOpen,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryHVILHVMainCabinet,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryHVILStringConnector,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryInitialisation,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryInterlocked,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryInterlocked );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryIOUnitModbusCommsLost,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryLocalControlActivated,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryLocalControl );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryLowStateOfCharge,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryLowStateOfCharge );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryMaintenanceChargeWarning,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryMissingStringCurrentSensor,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryNoDriveReadyFeedback,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryProtectionChargeOvercurrent,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryProtectionDischargeOvercurrent,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryProtectionHVIL,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryProtectionNoComms,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryProtectionOverheat,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryProtectionOvervoltage,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryProtectionUndervoltage,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatterySpaceDoorOpen,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryRoomDoorOpen );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatterySpaceFireDetected,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryFireDetected );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatterySpaceFireDetection,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryFireDetectionFault );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatterySpaceGasDetectedStringGroup,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryGasDetected );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatterySpaceGasDetection,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryGasDetectionFault );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatterySpaceAmbientTemperatureHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatterySpaceCO2High,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryContactorFault,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryCurrentDeviation,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryServiceSwitchActivated,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryInternalCommsLost,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryTemperatureHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryHighTemperature );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryTemperatureHighWarning,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryHighTemperatureWarning );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryTemperatureLow,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryLowTemperature );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryVoltageHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryHighVoltage );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryVoltageLow,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryLowVoltage );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::BatteryVoltageLowWarning,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::CoolerFuse,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::DCLink24VSupplyRedundancy,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::DCLinkCapacitorOverpressure,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::DCLinkFault,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BusFault );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::DCLinkInsulation,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::DCLinkVoltageHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BusHighVoltage );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::DCLinkVoltageHighWarning,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::DCLinkVoltageLow,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BusLowVoltage );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::DCLinkVoltageLowWarning,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::DCLinkVoltageMeasurement,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineDBearingTemperatureSensor,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineDEndTemperature,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineDEndTemperatureWarning,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineFault,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            constexpr ElectricPropulsionFaultFlags flag( ElectricPropulsionFaultFlagID::ElectricMachineFault );
            return cycler.CreateErrorData( faults.IsPresent( flag, cycler.Location() ) );
        }
    },
    {
        ErrorID::ElectricMachineInitialisation,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineNBearingTemperatureSensor,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineNEndTemperature,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineNEndTemperatureWarning,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineTemperatureHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            constexpr ElectricPropulsionFaultFlags flag( ElectricPropulsionFaultFlagID::ElectricMachineTemperature );
            return cycler.CreateErrorData( faults.IsPresent( flag, cycler.Location() ) );
        }
    },
    {
        ErrorID::ElectricMachineTemperatureHighWarning,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            constexpr ElectricPropulsionFaultFlags flag( ElectricPropulsionFaultFlagID::ElectricMachineTemperatureWarning );
            return cycler.CreateErrorData( faults.IsPresent( flag, cycler.Location() ) );
        }
    },
    {
        ErrorID::ElectricMachineWindingTemperature,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineWindingTemperatureWarning,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricPropulsionCooling,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            constexpr ElectricPropulsionFaultFlags flag( ElectricPropulsionFaultFlagID::ElectricPropulsionCooling );
            return cycler.CreateErrorData( faults.IsPresent( flag, cycler.Location() ) );
        }
    },
    {
        ErrorID::ElectricalControlSystem24VSupplyRedundancy,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricalControlSystemBatteryComms,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::BatteryCommunication );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::ElectricalControlSystemFault,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            constexpr ElectricalSystemFaultFlags flag( ElectricalSystemFaultFlagID::ElectricControlSystemFault );
            return { faults.IsPresent( flag ), faults.ElectricalSystemSubCode().Value };
        }
    },
    {
        ErrorID::PropulsionInverter24VSupplyRedundancy,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::PropulsionInverterComms,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            constexpr ElectricPropulsionFaultFlags flag( ElectricPropulsionFaultFlagID::PropulsionInverterCommunications );
            return cycler.CreateErrorData( faults.IsPresent( flag, cycler.Location() ) );
        }
    },
    {
        ErrorID::PropulsionInverterCurrentHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            constexpr ElectricPropulsionFaultFlags flag( ElectricPropulsionFaultFlagID::PropulsionInverterHighCurrent );
            return cycler.CreateErrorData( faults.IsPresent( flag, cycler.Location() ) );
        }
    },
    {
        ErrorID::PropulsionInverterDCLinkVoltageLow,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            constexpr ElectricPropulsionFaultFlags flag( ElectricPropulsionFaultFlagID::PropulsionInverterLowInputVoltage );
            return cycler.CreateErrorData( faults.IsPresent( flag, cycler.Location() ) );
        }
    },
    {
        ErrorID::PropulsionInverterEmergencyStop,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            constexpr ElectricPropulsionFaultFlags flag( ElectricPropulsionFaultFlagID::PropulsionInverterEmergencyStop );
            return cycler.CreateErrorData( faults.IsPresent( flag, cycler.Location() ) );
        }
    },
    {
        ErrorID::PropulsionInverterFault,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            constexpr ElectricPropulsionFaultFlags flag( ElectricPropulsionFaultFlagID::PropulsionInverterFault );
            return cycler.CreateErrorData( faults.IsPresent( flag, cycler.Location() ) );
        }
    },
    {
        ErrorID::PropulsionInverterFrequency,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::PropulsionInverterFuse,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::PropulsionInverterIGBT,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::PropulsionInverterInLocalControl,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            constexpr ElectricPropulsionFaultFlags flag( ElectricPropulsionFaultFlagID::PropulsionInverterLocalControl );
            return cycler.CreateErrorData( faults.IsPresent( flag, cycler.Location() ) );
        }
    },
    {
        ErrorID::PropulsionInverterInitialisation,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::PropulsionInverterPowerLimit,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            constexpr ElectricPropulsionFaultFlags flag( ElectricPropulsionFaultFlagID::PropulsionInverterPowerLimit );
            return cycler.CreateErrorData( faults.IsPresent( flag, cycler.Location() ) );
        }
    },
    {
        ErrorID::PropulsionInverterShortCircuit,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::PropulsionInverterSoftware,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::PropulsionInverterSpeed,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::PropulsionInverterTemperatureHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            constexpr ElectricPropulsionFaultFlags flag( ElectricPropulsionFaultFlagID::PropulsionInverterHighTemperature );
            return cycler.CreateErrorData( faults.IsPresent( flag, cycler.Location() ) );
        }
    },
    {
        ErrorID::PropulsionInverterTemperatureHighWarning,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            constexpr ElectricPropulsionFaultFlags flag( ElectricPropulsionFaultFlagID::PropulsionInverterHighTemperatureWarning );
            return cycler.CreateErrorData( faults.IsPresent( flag, cycler.Location() ) );
        }
    },
    {
        ErrorID::PropulsionInverterVoltageHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            static ElectricPropulsionLineCycler cycler{};
            constexpr ElectricPropulsionFaultFlags flag( ElectricPropulsionFaultFlagID::PropulsionInverterHighVoltage );
            return cycler.CreateErrorData( faults.IsPresent( flag, cycler.Location() ) );
        }
    },
    {
        ErrorID::GeneratorEngineControllerTripped,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },

    {
        ErrorID::GeneratorEngineEmergencyStop,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorElectricMachineUWindingTemperatureWarning,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorElectricMachineVWindingTemperatureWarning,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorElectricMachineWWindingTemperatureWarning,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorElectricMachineUWindingTemperature,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorElectricMachineVWindingTemperature,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorElectricMachineWWindingTemperature,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorElectricMachineUWindingTemperatureSensor,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorElectricMachineVWindingTemperatureSensor,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorElectricMachineWWindingTemperatureSensor,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterFuse,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterStartTimeout,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterHardware,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterCurrentHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterVoltageHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterDCVoltageLow,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterShortCircuit,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterOverSpeed,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterOverFrequency,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterTripped,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterSoftware,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterPhaseLoss,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterCommunicationTimeout,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterEmergencyStop,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterBaseplateTemperatureHighWarning,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterJunctionTemperatureHighWarning,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterTemperatureHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterPowerLimit,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterResolver,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterEarth,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterLocalControlCommunicationTimeout,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::PropulsionInverterHardware,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::PropulsionInverterTripped,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::PropulsionInverterPhaseLoss,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::PropulsionInverterResolver,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::PropulsionInverterEarth,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::PropulsionInverterBaseplateTemperatureHighWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::PropulsionInverterJunctionTemperatureHighWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::PropulsionInverterLocalControlCommunicationTimeout,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineUWindingTemperatureWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineVWindingTemperatureWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineWWindingTemperatureWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineUWindingTemperature,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineVWindingTemperature,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineWWindingTemperature,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineUWindingTemperatureSensor,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineVWindingTemperatureSensor,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricMachineWWindingTemperatureSensor,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadFilterTemperatureHighWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadTransformerUWindingTemperatureHighWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadTransformerVWindingTemperatureHighWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadTransformerWWindingTemperatureHighWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadFilterTemperatureSensor,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadTransformerUWindingTemperatureSensor,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadTransformerVWindingTemperatureSensor,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadTransformerWWindingTemperatureSensor,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadFilterTemperatureHigh,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadTransformerUWindingTemperatureHigh,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadTransformerVWindingTemperatureHigh,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadTransformerWWindingTemperatureHigh,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterTripped,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterInLocalControl,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterCurrentHigh,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterVoltageHigh,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterDCLinkVoltageLow,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterTemperatureHigh,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterEmergencyStop,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterFrequencyLow,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterFrequencyHigh,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterShortCircuitFault,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterHardware,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterSoftware,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterIGBT,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterInitialisation,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterFuse,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterFailedToEstablishLocalGrid,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterComms,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterBaseplateTemperatureHighWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterJunctionTemperatureHighWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterPowerLimit,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverterLocalControlComms,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterTripped,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterDCLinkVoltageLow,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterHardware,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterUnexpectedStop,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterUWindingTemperatureHigh,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterVWindingTemperatureHigh,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterWWindingTemperatureHigh,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterBaseplateTemperatureHighWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterJunctionTemperatureHighWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterUWindingTemperatureHighWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterVWindingTemperatureHighWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterWWindingTemperatureHighWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterUWindingTemperatureSensor,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterVWindingTemperatureSensor,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterWWindingTemperatureSensor,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricalControlSystemToBatteryControlSystemComms,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryCellTemperatureHighWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryCellVoltageHighWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryCellVoltageLowWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryCellVoltageLow,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryLowTemperatureChargeCurrentHigh,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatterySafetyShutdown,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryCellTemperatureHighString,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryCellTemperatureHighWarningString,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryCellVoltageHighString,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryCellVoltageHighWarningString,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryCellVoltageLowString,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryCellVoltageLowWarningString,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryContactorFaultString,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryCurrentHighWarningString,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryEmergencyStopActivatedString,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryGroundFaultString,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryInternalCommsLostString,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryLowTemperatureChargeCurrentHighString,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryStringCellsOutOfBalance,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatterySafetyShutdownString,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryTemperatureHighString,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryTemperatureHighWarningString,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryCoolantLeak,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryCoolantInletTemperatureHigh,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryCoolantOutletTemperatureHigh,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryCoolantTemperatureSensor,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeCommandToOffNotAccepted,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeCommandToOffTimedOut,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeCommandToOffFailed,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeResetToOffNotAccepted,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeResetToOffTimedOut,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeResetToOffFailed,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeUnexpectedlyChangedToOff,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeCommandToElectricNotAccepted,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeCommandToElectricTimedOut,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeCommandToElectricFailed,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeResetToElectricNotAccepted,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeResetToElectricTimedOut,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeResetToElectricFailed,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeUnexpectedlyChangedToElectric,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeCommandToHybridNotAccepted,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeCommandToHybridTimedOut,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeCommandToHybridFailed,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeResetToHybridNotAccepted,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeResetToHybridTimedOut,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeResetToHybridFailed,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeUnexpectedlyChangedToHybrid,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeCommandToDieselElectricNotAccepted,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeCommandToDieselElectricTimedOut,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeCommandToDieselElectricFailed,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeResetToDieselElectricNotAccepted,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeResetToDieselElectricTimedOut,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeResetToDieselElectricFailed,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::VesselModeUnexpectedlyChangedToDieselElectric,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorStartedUnexpectedly,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryHVILOpenString,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryControllerRedundancyLost,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryStringRedundancyLost,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryServiceRequired,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryPreChargeTimedOut,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryPreChargeFailedOverEnergyLimit,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryPreChargeFailedOverTemperatureLimit,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryControlSystemCommsRedundancy,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryConverterVoltageSensor,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatterySpaceGasDetectedECS,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::DCLinkShoreChargingDiodeTemperatureSensor,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::DCLinkTemperatureHighWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::DCLinkTemperatureHigh,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::DCLinkVoltageSensor,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricalControlSystem24VSupply,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ElectricalControlSystemIOTerminal,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorDCCurrentSensor,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorEngineRPMFeedbackSensor,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverter24VSupplyRedundancy,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::HouseLoadInverter24VSupplyRedundancy,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::PropulsionInverterEmergencyStopInput,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorStartedDueToLowSOC,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorStartedDueToBatteryFault,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorEngineStartFailed,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorEngineNoLongerReadyWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorEngineNoLongerReady,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorEngineNotFollowingReferenceWarning,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorEngineNotFollowingReference,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterHighTemperaturePowerLimit,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::PropulsionInverterLowVoltagePowerLimit,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::PropulsionInverterHighTemperaturePowerLimit,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryTripped,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryStatusLost,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::BatteryUnexpectedStop,
        [] ( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargeController24VSupplyRedundancy,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargeControllerSoftware,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargeControllerToVehicleCommunicationsLost,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargerCommunicationFault,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargerDeniedRestartRequest,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargerIncompatible,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargerIncompatibleMaximumVoltage,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargerIncompatibleMinimumCurrent,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargerIncompatibleMinimumVoltage,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargerInitiatedShutdown,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargerIsolationTimeout,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargerReportsFault,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargerReportsIsolationFault,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingACTemperatureSensor,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingCurrentSensor,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingDCTemperatureSensor,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingDCLinkVoltageSensor,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingEmergencyStopActivated,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingFailedToEstablishDCOnlyHighLevelCommunication,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingHighVoltageContactorFault,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingHighVoltageContactorFeedback,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingHighVoltageContactorNotOpen,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingHighVoltageContactorOpenedWhileCharging,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingHighVoltageSystemNotReady,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingHighLevelCommunicationFault,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingHighLevelCommunicationIncompatible,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingInappropriateACUnlockPermisson,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingInletVoltageSensor,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingLockFault,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingLockFeedbackMeasurement,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingLockOpenedWhileLocked,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingLowLevelCommunicationFault,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingMissingLockPermission,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingMissingShoreChargerLimits,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingMissingVehicleParameters,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingNormalShutdownTimeout,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingPermissionRevokedWhileClosingHighVoltageContactors,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingPlugFault,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingPlugRemovedWhileCharging,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingPlugTemperatureHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingProximityPilotInvalid,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingReverseCurrent,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingSafetyShutdownUnspecified,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingSafetyShutdownChargePilot,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingSafetyShutdownControllerCurrentDraw,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingSafetyShutdownControllerPowerSupplyVoltageHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingSafetyShutdownControllerPowerSupplyVoltageLow,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingSafetyShutdownControllerSetup,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingSafetyShutdownControllerSoftware,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingSafetyShutdownControllerTemperatureHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingSafetyShutdownDCTemperatureSensor,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingSafetyShutdownEmergencyStopActivated,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingSafetyShutdownHardwareInterlock,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingSafetyShutdownHighVoltageContactor,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingSafetyShutdownLock,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingSafetyShutdownPlugRemoved,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingSafetyShutdownPotentiallyUnlockedPlugWithHighVoltageContactorsClosed,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingSafetyShutdownReverseCurrent,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingSafetyShutdownTemperatureHigh,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingSafetyShutdownVesselControllerComms,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingUnexpectedError,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingWeldingDetectionSequenceFailed,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::ShoreChargingHighVoltageContactorsUnderconnected,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorStoppedUnexpectedly,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    },
    {
        ErrorID::GeneratorInverterInLocalControl,
        []( const XCPElectricalSystemFaultCache& faults )->ErrorData
        {
            // Not supported for XCP
            return { false };
        }
    }
};