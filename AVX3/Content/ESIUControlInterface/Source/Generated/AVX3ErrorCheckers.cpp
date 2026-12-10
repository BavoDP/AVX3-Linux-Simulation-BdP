


///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsGen.py
/// XML Model:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsCodeModel.py
/// Generator Command Line:
///     -t ../Common/Templates/OptionalErrorCheckers.cpp.tmpl -o Source/Generated/AVX3ErrorCheckers.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -D origin=AVX3 ../../Platform/AVX3NotificationDefinitions/ElectricalSystemErrorsAndNotifications.xml
///
/// $generated
///

#include "AVX3Errors.h"
#include "Generated/ElectricalSystemErrorControllerData.h"

#include "ElectricMachineManager.h"
#include "ElectricalSystemDirector.h"
#include "ChargeControllerDirector.h"
#include "ElectricalSystemInterfaceSourceTracker.h"
#include "EnergyStorageSystemDirector.h"
#include "HJTypes/Types.h"
#include "DanfossECSTypes/Types.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"

using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::DanfossECSTypes;

using namespace AVX3;
using namespace AVX3::AVX3Errors;
using namespace HamJet::Types;

using HamJet::Types::AVX3Types::ElectricalSystemErrorID;

// The full set of AVX3 faults checked by this implementation, partitioned by cycler.
// Required for masking Errors using the OtherCheckedFault method.
// Also useful for auditing.
namespace Checked
{
    namespace 
    {
        constexpr ESIUControlInterfaceFaultFlags ESIUControlInterfaceFaultFlagIDs(
        {
            ESIUControlInterfaceFaultFlagID::ControlInterfacePeer,
            ESIUControlInterfaceFaultFlagID::PowerInternal3V3,
            ESIUControlInterfaceFaultFlagID::PowerInternal5V,
            ESIUControlInterfaceFaultFlagID::SourceRedundancy,
        } );

        constexpr ESIUBusGuardianFaultFlags ESIUBusGuardianFaultFlagIDs(
        {
            ESIUBusGuardianFaultFlagID::PowerInternal3V3,
            ESIUBusGuardianFaultFlagID::PowerInternal3V3E,
            ESIUBusGuardianFaultFlagID::PowerInternal5V,
        } );

    }

    namespace BatteryString
    {
    }

    namespace ElectricPropulsionLine
    {
    }

    namespace ElectricalSystem
    {
        constexpr ESIUControlInterfaceFaultFlags ESIUControlInterfaceFaultFlagIDs(
        {
            ESIUControlInterfaceFaultFlagID::DCLinkVoltageHigh,
            ESIUControlInterfaceFaultFlagID::DCLinkVoltageHighWarning,
            ESIUControlInterfaceFaultFlagID::DCLinkVoltageLow,
            ESIUControlInterfaceFaultFlagID::DCLinkVoltageLowWarning,
            ESIUControlInterfaceFaultFlagID::DCLinkVoltageMeasurement,
        } );

    }

    namespace Genset
    {
    }

    namespace ShoreChargingSystem
    {
    }

}

void ElectricalSystemErrorControllerData::CheckAVX3Errors()
{
    // Local:
    {
        Cycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // Internal Power
            {
                constexpr ESIUControlInterfaceFaultFlags ESIUControlInterfaceFaultFlagIDs(
                {
                    ESIUControlInterfaceFaultFlagID::PowerInternal3V3,
                    ESIUControlInterfaceFaultFlagID::PowerInternal5V,
                } );

                constexpr ESIUBusGuardianFaultFlags ESIUBusGuardianFaultFlagIDs(
                {
                    ESIUBusGuardianFaultFlagID::PowerInternal3V3,
                    ESIUBusGuardianFaultFlagID::PowerInternal3V3E,
                    ESIUBusGuardianFaultFlagID::PowerInternal5V,
                } );

                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, ESIUControlInterfaceFaultFlagIDs );
                    isPresent = isPresent || ContainsAny( component, ESIUBusGuardianFaultFlagIDs );

                    if ( isPresent )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::InternalPower, subCode );
                    }
                }
            }

            // Leader Redundancy
            {
                constexpr ESIUControlInterfaceFaultFlags ESIUControlInterfaceFaultFlagIDs(
                {
                    ESIUControlInterfaceFaultFlagID::ControlInterfacePeer,
                } );

                {
                    if ( ContainsAny( component, ESIUControlInterfaceFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::LeaderRedundancy, subCode );
                    }
                }
            }

            // Source Redundancy
            {
                constexpr ESIUControlInterfaceFaultFlags ESIUControlInterfaceFaultFlagIDs(
                {
                    ESIUControlInterfaceFaultFlagID::SourceRedundancy,
                } );

                {
                    if ( ContainsAny( component, ESIUControlInterfaceFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::SourceRedundancy, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

    }

    // ElectricMachineControl:
    {
        ElectricPropulsionLineCycler cycler;
        do
        {
            const auto subCode = cycler.ErrorSubCode().Key();
            // Lost Electric Machine Output
            {
                {
                    if ( ElectricalSystemInterfaceSourceTracker::IsElectricMachineOutputDysfunctional( cycler.Location() ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::LostElectricMachineOutput, subCode );
                    }
                }
            }

            // Electric Machine RPM Changed Unexpectedly
            {
                bool isMasked = false;

                isMasked = isMasked || ElectricMachineManager::PowerLimitIsReducingRPM( cycler.Location() );

                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::ElectricMachineRPMChangedUnexpectedly, subCode );
                }
                {
                    if ( ElectricMachineManager::RPMChangedUnexpectedly( cycler.Location() ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::ElectricMachineRPMChangedUnexpectedly, subCode );
                    }
                }
            }

            // Electric Machine RPM Not Following Up
            {
                bool isMasked = false;

                isMasked = isMasked || ElectricMachineManager::PowerLimitIsReducingRPM( cycler.Location() );

                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::ElectricMachineRPMNotFollowingUp, subCode );
                }
                {
                    if ( ElectricMachineManager::RPMNotFollowingUp( cycler.Location() ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::ElectricMachineRPMNotFollowingUp, subCode );
                    }
                }
            }

            // Electric Machine RPM Unknown
            {
                {
                    if ( ElectricMachineManager::RPMUnknown( cycler.Location() ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineRPMUnknown, subCode );
                    }
                }
            }

            // Electric Machine Power Changed Unexpectedly
            {
                {
                    if ( ElectricMachineManager::PowerChangedUnexpectedly( cycler.Location() ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachinePowerChangedUnexpectedly, subCode );
                    }
                }
            }

            // Electric Machine Power Not Following Up
            {
                {
                    if ( ElectricMachineManager::PowerNotFollowingUp( cycler.Location() ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachinePowerNotFollowingUp, subCode );
                    }
                }
            }

            // Electric Machine Power Unknown
            {
                {
                    if ( ElectricMachineManager::PowerUnknown( cycler.Location() ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachinePowerUnknown, subCode );
                    }
                }
            }

            // Electric Machine Torque Changed Unexpectedly
            {
                {
                    if ( ElectricMachineManager::TorqueChangedUnexpectedly( cycler.Location() ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineTorqueChangedUnexpectedly, subCode );
                    }
                }
            }

            // Electric Machine Torque Not Following Up
            {
                {
                    if ( ElectricMachineManager::TorqueNotFollowingUp( cycler.Location() ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineTorqueNotFollowingUp, subCode );
                    }
                }
            }

            // Electric Machine Torque Unknown
            {
                {
                    if ( ElectricMachineManager::TorqueUnknown( cycler.Location() ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineTorqueUnknown, subCode );
                    }
                }
            }

            // Electric Machine Mode Unknown
            {
                {
                    if ( ElectricMachineManager::ModeUnknown( cycler.Location() ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineModeUnknown, subCode );
                    }
                }
            }

            // Electric Machine Entered Off Unexpectedly
            {
                {
                    if ( ElectricMachineManager::EnteredModeUnexpectedly( cycler.Location(), ElectricMachineMode::Off ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineEnteredOffUnexpectedly, subCode );
                    }
                }
            }

            // Electric Machine Entered RPM Unexpectedly
            {
                {
                    if ( ElectricMachineManager::EnteredModeUnexpectedly( cycler.Location(), ElectricMachineMode::RPM ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineEnteredRPMUnexpectedly, subCode );
                    }
                }
            }

            // Electric Machine Entered Power Unexpectedly
            {
                {
                    if ( ElectricMachineManager::EnteredModeUnexpectedly( cycler.Location(), ElectricMachineMode::Power ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineEnteredPowerUnexpectedly, subCode );
                    }
                }
            }

            // Electric Machine Entered Torque Unexpectedly
            {
                {
                    if ( ElectricMachineManager::EnteredModeUnexpectedly( cycler.Location(), ElectricMachineMode::Torque ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineEnteredTorqueUnexpectedly, subCode );
                    }
                }
            }

            // Electric Machine Failed To Enter Off
            {
                {
                    if ( ElectricMachineManager::FailedToEnterMode( cycler.Location(), ElectricMachineMode::Off ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineFailedToEnterOff, subCode );
                    }
                }
            }

            // Electric Machine Failed To Enter RPM
            {
                {
                    if ( ElectricMachineManager::FailedToEnterMode( cycler.Location(), ElectricMachineMode::RPM ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineFailedToEnterRPM, subCode );
                    }
                }
            }

            // Electric Machine Failed To Enter Power
            {
                {
                    if ( ElectricMachineManager::FailedToEnterMode( cycler.Location(), ElectricMachineMode::Power ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineFailedToEnterPower, subCode );
                    }
                }
            }

            // Electric Machine Failed To Enter Torque
            {
                {
                    if ( ElectricMachineManager::FailedToEnterMode( cycler.Location(), ElectricMachineMode::Torque ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineFailedToEnterTorque, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

    }

    // BatteryString:
    {
        BatteryStringCycler cycler;
        do
        {
            const auto subCode = cycler.ErrorSubCode().Key();
            // Battery Low State Of Charge Warning
            {
                {
                    if ( ElectricalSystemDirector::BatteryStringIsFlat( cycler ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryLowStateOfChargeWarning, subCode );
                    }
                }
            }

            // Battery Low State Of Charge
            {
                {
                    if ( ElectricalSystemDirector::BatteryStringIsDeadFlatAndGeneratorAlreadyRunningOrFailedToStart( cycler ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryLowStateOfCharge, subCode );
                    }
                }
            }

            // Battery Low State Of Charge And Generator Started
            {
                {
                    if ( ElectricalSystemDirector::BatteryStringIsDeadFlatAndGeneratorStarted( cycler ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryLowStateOfChargeAndGeneratorStarted, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for AVX3:
        // - Battery Cell Temperature Critically High (String)
        // - Battery Cell Temperature High (String)
        // - Battery Cell Voltage High (String)
        // - Battery Cell Voltage High Warning (String)
        // - Battery Cell Voltage Low (String)
        // - Battery Cell Voltage Low Warning (String)
        // - Battery Contactor Fault (String)
        // - Battery Current High Warning (String)
        // - Battery Emergency Stop Activated (String)
        // - Battery Ground Fault (String)
        // - Battery Internal Comms Lost (String)
        // - Battery Low Temperature Charge Current High (String)
        // - Battery Safety Shutdown (String)
        // - Battery Temperature High (String)
        // - Battery Temperature High Warning (String)
        // - Battery HVIL Open (String)
        // - Battery String Cells Out Of Balance
        // - Battery String Redundancy Lost
        // - Battery Service Required
        // - Battery Pre-Charge Timed Out
        // - Battery Pre-Charge Failed Over Energy Limit
        // - Battery Pre-Charge Failed Over Temperature Limit
    }

    // DCLink:
    {
        ElectricalSystemCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // DC-Link Failed To Go Offline
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().DCLinkFailedToGoOffline() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::DCLinkFailedToGoOffline, subCode );
                    }
                }
            }

            // DC-Link Insulation Monitor Disabled Unexpectedly
            {
                bool isMasked = false;

                isMasked = isMasked || ChargeControllerDirector::DisableInsulationMonitoring();

                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::DCLinkInsulationMonitorDisabledUnexpectedly, subCode );
                }
                {
                    if ( ElectricalSystemDirector::Diagnostics().InsulationMonitorState() == Discrete::Off )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::DCLinkInsulationMonitorDisabledUnexpectedly, subCode );
                    }
                }
            }

            // DC-Link Voltage High
            {
                constexpr ESIUControlInterfaceFaultFlags ESIUControlInterfaceFaultFlagIDs(
                {
                    ESIUControlInterfaceFaultFlagID::DCLinkVoltageHigh,
                } );

                {
                    if ( ContainsAny( component, ESIUControlInterfaceFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::DCLinkVoltageHigh, subCode );
                    }
                }
            }

            // DC-Link Voltage High Warning
            {
                constexpr ESIUControlInterfaceFaultFlags ESIUControlInterfaceFaultFlagIDs(
                {
                    ESIUControlInterfaceFaultFlagID::DCLinkVoltageHighWarning,
                } );

                bool isMasked = false;

                constexpr ESIUControlInterfaceFaultFlags MaskingESIUControlInterfaceFaultFlagIDs(
                {
                    ESIUControlInterfaceFaultFlagID::DCLinkVoltageHigh,
                } );

                isMasked = isMasked || ContainsAny( component, MaskingESIUControlInterfaceFaultFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::DCLinkVoltageHighWarning, subCode );
                }
                {
                    if ( ContainsAny( component, ESIUControlInterfaceFaultFlagIDs ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::DCLinkVoltageHighWarning, subCode );
                    }
                }
            }

            // DC-Link Voltage Low
            {
                constexpr ESIUControlInterfaceFaultFlags ESIUControlInterfaceFaultFlagIDs(
                {
                    ESIUControlInterfaceFaultFlagID::DCLinkVoltageLow,
                } );

                {
                    if ( ContainsAny( component, ESIUControlInterfaceFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::DCLinkVoltageLow, subCode );
                    }
                }
            }

            // DC-Link Voltage Low Warning
            {
                constexpr ESIUControlInterfaceFaultFlags ESIUControlInterfaceFaultFlagIDs(
                {
                    ESIUControlInterfaceFaultFlagID::DCLinkVoltageLowWarning,
                } );

                bool isMasked = false;

                constexpr ESIUControlInterfaceFaultFlags MaskingESIUControlInterfaceFaultFlagIDs(
                {
                    ESIUControlInterfaceFaultFlagID::DCLinkVoltageLow,
                } );

                isMasked = isMasked || ContainsAny( component, MaskingESIUControlInterfaceFaultFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::DCLinkVoltageLowWarning, subCode );
                }
                {
                    if ( ContainsAny( component, ESIUControlInterfaceFaultFlagIDs ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::DCLinkVoltageLowWarning, subCode );
                    }
                }
            }

            // DC-Link Voltage Measurement
            {
                constexpr ESIUControlInterfaceFaultFlags ESIUControlInterfaceFaultFlagIDs(
                {
                    ESIUControlInterfaceFaultFlagID::DCLinkVoltageMeasurement,
                } );

                {
                    if ( ContainsAny( component, ESIUControlInterfaceFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::DCLinkVoltageMeasurement, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for AVX3:
        // - DC-Link 24V Supply Redundancy
        // - DC-Link Capacitor Overpressure
        // - DC-Link Fault
        // - DC-Link Insulation
        // - DC-Link Temperature High Warning
        // - DC-Link Temperature High
        // - DC-Link Voltage Sensor
    }

    // Genset:
    {
        GensetCycler cycler;
        do
        {
            const auto subCode = cycler.ErrorSubCode().Key();
            // Generator Start Failed
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().GeneratorFailedToStart() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorStartFailed, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for AVX3:
        // - Generator Control Module Tripped
        // - Generator DC Current Sensor
        // - Generator Electric Machine U Winding Temperature
        // - Generator Electric Machine V Winding Temperature
        // - Generator Electric Machine W Winding Temperature
        // - Generator Electric Machine U Winding Temperature Warning
        // - Generator Electric Machine V Winding Temperature Warning
        // - Generator Electric Machine W Winding Temperature Warning
        // - Generator Electric Machine U Winding Temperature Sensor
        // - Generator Electric Machine V Winding Temperature Sensor
        // - Generator Electric Machine W Winding Temperature Sensor
        // - Generator Engine Controller Tripped
        // - Generator Engine Emergency Stop
        // - Generator Engine Start Failed
        // - Generator Engine No Longer Ready Warning
        // - Generator Engine No Longer Ready
        // - Generator Engine Not Following Reference Warning
        // - Generator Engine Not Following Reference
        // - Generator Engine RPM Feedback Sensor
        // - Generator Inverter 24V Supply Redundancy
    }

    // ElectricalSystemControl:
    {
        ElectricalSystemCycler cycler;
        do
        {
            const auto subCode = cycler.ErrorSubCode().Key();
            // Vessel Mode Command To Off Not Accepted
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().CommandToModeNotAccepted( SeriesMode::Off ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeCommandToOffNotAccepted, subCode );
                    }
                }
            }

            // Vessel Mode Command To Off Timed Out
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().CommandToModeTimedOut( SeriesMode::Off ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeCommandToOffTimedOut, subCode );
                    }
                }
            }

            // Vessel Mode Reset To Off Not Accepted
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().ResetToModeNotAccepted( SeriesMode::Off ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeResetToOffNotAccepted, subCode );
                    }
                }
            }

            // Vessel Mode Reset To Off Timed Out
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().ResetToModeTimedOut( SeriesMode::Off ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeResetToOffTimedOut, subCode );
                    }
                }
            }

            // Vessel Mode Unexpectedly Changed To Off
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().ChangedToModeUnexpectedly( SeriesMode::Off ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeUnexpectedlyChangedToOff, subCode );
                    }
                }
            }

            // Vessel Mode Command To Electric Not Accepted
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().CommandToModeNotAccepted( SeriesMode::Electric ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeCommandToElectricNotAccepted, subCode );
                    }
                }
            }

            // Vessel Mode Command To Electric Timed Out
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().CommandToModeTimedOut( SeriesMode::Electric ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeCommandToElectricTimedOut, subCode );
                    }
                }
            }

            // Vessel Mode Reset To Electric Not Accepted
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().ResetToModeNotAccepted( SeriesMode::Electric ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeResetToElectricNotAccepted, subCode );
                    }
                }
            }

            // Vessel Mode Reset To Electric Timed Out
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().ResetToModeTimedOut( SeriesMode::Electric ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeResetToElectricTimedOut, subCode );
                    }
                }
            }

            // Vessel Mode Unexpectedly Changed To Electric
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().ChangedToModeUnexpectedly( SeriesMode::Electric ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeUnexpectedlyChangedToElectric, subCode );
                    }
                }
            }

            // Vessel Mode Command To Hybrid Not Accepted
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().CommandToModeNotAccepted( SeriesMode::Hybrid ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeCommandToHybridNotAccepted, subCode );
                    }
                }
            }

            // Vessel Mode Command To Hybrid Timed Out
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().CommandToModeTimedOut( SeriesMode::Hybrid ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeCommandToHybridTimedOut, subCode );
                    }
                }
            }

            // Vessel Mode Reset To Hybrid Not Accepted
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().ResetToModeNotAccepted( SeriesMode::Hybrid ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeResetToHybridNotAccepted, subCode );
                    }
                }
            }

            // Vessel Mode Reset To Hybrid Timed Out
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().ResetToModeTimedOut( SeriesMode::Hybrid ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeResetToHybridTimedOut, subCode );
                    }
                }
            }

            // Vessel Mode Unexpectedly Changed To Hybrid
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().ChangedToModeUnexpectedly( SeriesMode::Hybrid ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeUnexpectedlyChangedToHybrid, subCode );
                    }
                }
            }

            // Vessel Mode Command To Diesel-Electric Not Accepted
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().CommandToModeNotAccepted( SeriesMode::DieselElectric ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeCommandToDieselElectricNotAccepted, subCode );
                    }
                }
            }

            // Vessel Mode Command To Diesel-Electric Timed Out
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().CommandToModeTimedOut( SeriesMode::DieselElectric ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeCommandToDieselElectricTimedOut, subCode );
                    }
                }
            }

            // Vessel Mode Reset To Diesel-Electric Not Accepted
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().ResetToModeNotAccepted( SeriesMode::DieselElectric ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeResetToDieselElectricNotAccepted, subCode );
                    }
                }
            }

            // Vessel Mode Reset To Diesel-Electric Timed Out
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().ResetToModeTimedOut( SeriesMode::DieselElectric ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeResetToDieselElectricTimedOut, subCode );
                    }
                }
            }

            // Vessel Mode Unexpectedly Changed To Diesel-Electric
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().ChangedToModeUnexpectedly( SeriesMode::DieselElectric ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeUnexpectedlyChangedToDieselElectric, subCode );
                    }
                }
            }

            // Vessel Mode Command To Shore Charging Not Accepted
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().CommandToModeNotAccepted( SeriesMode::ShoreCharging ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeCommandToShoreChargingNotAccepted, subCode );
                    }
                }
            }

            // Vessel Mode Command To Shore Charging Timed Out
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().CommandToModeTimedOut( SeriesMode::ShoreCharging ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeCommandToShoreChargingTimedOut, subCode );
                    }
                }
            }

            // Vessel Mode Reset To Shore Charging Not Accepted
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().ResetToModeNotAccepted( SeriesMode::ShoreCharging ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeResetToShoreChargingNotAccepted, subCode );
                    }
                }
            }

            // Vessel Mode Reset To Shore Charging Timed Out
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().ResetToModeTimedOut( SeriesMode::ShoreCharging ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeResetToShoreChargingTimedOut, subCode );
                    }
                }
            }

            // Vessel Mode Unexpectedly Changed To Shore Charging
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().ChangedToModeUnexpectedly( SeriesMode::ShoreCharging ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::VesselModeUnexpectedlyChangedToShoreCharging, subCode );
                    }
                }
            }

            // Generator Started Unexpectedly
            {
                {
                    if ( ElectricalSystemDirector::GeneratorStartedUnexpectedly() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorStartedUnexpectedly, subCode );
                    }
                }
            }

            // Generator Stopped Unexpectedly
            {
                {
                    if ( ElectricalSystemDirector::GeneratorStoppedUnexpectedly() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorStoppedUnexpectedly, subCode );
                    }
                }
            }

            // Generator Started Due To Battery Fault
            {
                {
                    if ( ElectricalSystemDirector::GeneratorStartedDueToBatteryFault() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::GeneratorStartedDueToBatteryFault, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

    }

    // ShoreChargingControl:
    {
        ShoreChargingSystemCycler cycler;
        do
        {
            const auto subCode = cycler.ErrorSubCode().Key();
            // Shore Charging High Voltage Contactors Underconnected
            {
                {
                    if ( ChargeControllerDirector::HighVoltageContactorsAreUnderconnected() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ShoreChargingHighVoltageContactorsUnderconnected, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for AVX3:
        // - Shore Charge Controller 24V Supply Redundancy
        // - DC-Link Shore Charging Diode Temperature Sensor
        // - DC-Link Shore Charging Diode Temperature High Warning
        // - DC-Link Shore Charging Diode Temperature High
    }

    // EnergyStorageSystem:
    {
        ElectricalSystemCycler cycler;
        do
        {
            const auto subCode = cycler.ErrorSubCode().Key();
            // Battery Status Lost
            {
                {
                    if ( EnergyStorageSystemDirector::StatusIsDysfunctional() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryStatusLost, subCode );
                    }
                }
            }

            // Battery Failed To Connect
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().EnergyStorageSystemFailedToConnect() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryFailedToConnect, subCode );
                    }
                }
            }

            // Battery Failed To Fully Connect
            {
                {
                    if ( ElectricalSystemDirector::Diagnostics().EnergyStorageSystemFailedToFullyConnect() )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryFailedToFullyConnect, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

    }

}
