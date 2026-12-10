


///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsGen.py
/// XML Model:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsCodeModel.py
/// Generator Command Line:
///     -t ../Common/Templates/OptionalErrorCheckers.cpp.tmpl -o Source/Generated/CorvusErrorCheckers.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -D origin=Corvus ../../Platform/AVX3NotificationDefinitions/ElectricalSystemErrorsAndNotifications.xml
///
/// $generated
///

#include "CorvusErrors.h"
#include "Generated/ElectricalSystemErrorControllerData.h"

#include "CorvusESSTypes/Types.h"
#include "CorvusESSModelManager.h"

using namespace HamJet::Types::CorvusESSTypes;
using namespace HamJet::Models::System::CorvusESS;

using namespace AVX3;
using namespace AVX3::CorvusErrors;
using namespace HamJet::Types;

using HamJet::Types::AVX3Types::ElectricalSystemErrorID;

// The full set of Corvus faults checked by this implementation, partitioned by cycler.
// Required for masking Errors using the OtherCheckedFault method.
// Also useful for auditing.
namespace Checked
{
    namespace BatteryStack
    {
        constexpr StackAlarmStatusFlags StackAlarmStatusFlagIDs(
        {
            StackAlarmStatusFlagID::CoolantSensorFailure,
            StackAlarmStatusFlagID::InletTemperatureHigh,
            StackAlarmStatusFlagID::OutletTemperatureHigh,
            StackAlarmStatusFlagID::PotentialCoolingLeakDetected,
        } );

    }

    namespace BatteryString
    {
        constexpr Gen4StringFaultsFlags Gen4StringFaultsFlagIDs(
        {
            Gen4StringFaultsFlagID::CellOverTemperatureFault,
            Gen4StringFaultsFlagID::EstopActiveFault,
            Gen4StringFaultsFlagID::PowerPathOverTemperatureFault,
            Gen4StringFaultsFlagID::SEOverVoltageFault,
            Gen4StringFaultsFlagID::SEUnderVoltageFault,
            Gen4StringFaultsFlagID::StringContactorMalfunctionFault,
            Gen4StringFaultsFlagID::StringGroundFault,
            Gen4StringFaultsFlagID::StringHighVoltageInterlockOpen,
            Gen4StringFaultsFlagID::StringLowTemperatureOvercurrentFault,
            Gen4StringFaultsFlagID::StringSafetyShutdownFault,
        } );

        constexpr Gen4StringWarningsFlags Gen4StringWarningsFlagIDs(
        {
            Gen4StringWarningsFlagID::CellOverTemperatureWarning,
            Gen4StringWarningsFlagID::InternalCommsWarning,
            Gen4StringWarningsFlagID::OverCurrentWarning,
            Gen4StringWarningsFlagID::PowerPathOverTemperatureWarning,
            Gen4StringWarningsFlagID::SEOverVoltageWarning,
            Gen4StringWarningsFlagID::SEUnderVoltageWarning,
        } );

        constexpr Gen4StringStatusFlags Gen4StringStatusFlagIDs(
        {
            Gen4StringStatusFlagID::CellsOutOfBalance,
            Gen4StringStatusFlagID::ServiceRequired,
        } );

        constexpr StringRedundancyStatusFlags StringRedundancyStatusFlagIDs(
        {
            StringRedundancyStatusFlagID::LossOfRedundancyAtString,
        } );

        constexpr StringPreChargeStatusFlags StringPreChargeStatusFlagIDs(
        {
            StringPreChargeStatusFlagID::OverTemperatureCoolingDown,
            StringPreChargeStatusFlagID::TimedoutOverEnergyLimitTriggered,
            StringPreChargeStatusFlagID::TimedoutRetryReady,
        } );

    }

    namespace BatteryStringGroup
    {
        constexpr Gen4WarningsFlags Gen4WarningsFlagIDs(
        {
            Gen4WarningsFlagID::CellOverTemperatureWarning,
            Gen4WarningsFlagID::InternalCommsWarning,
            Gen4WarningsFlagID::OverCurrentWarning,
            Gen4WarningsFlagID::SEOverVoltageWarning,
            Gen4WarningsFlagID::SEUnderVoltageWarning,
        } );

        constexpr Faults2Flags Faults2FlagIDs(
        {
            Faults2FlagID::AlarmCellOverheat,
            Faults2FlagID::AlarmChargeCurrentDeviation,
            Faults2FlagID::AlarmDriveReadySystem,
            Faults2FlagID::AlarmExtractorFanBatterySystem,
            Faults2FlagID::AlarmFireDetectionBatterySystem,
            Faults2FlagID::AlarmHVILSystemHVCabinet,
            Faults2FlagID::AlarmHighAmbientTemperature,
            Faults2FlagID::AlarmMissingCurrentSensorSystem,
            Faults2FlagID::AlarmStringContactorFaultSystem,
            Faults2FlagID::AlarmStringHVILConnectorSystem,
            Faults2FlagID::AlarmStringServiceSwitchSystem,
            Faults2FlagID::GasAlarmBatteryRoom,
            Faults2FlagID::WarningCO2HighLimitBatteryRoom,
            Faults2FlagID::WarningHighCellVoltageSystem,
            Faults2FlagID::WarningLowCellTemperatureSystem,
            Faults2FlagID::xCanRxMonitorAlarm,
        } );

        constexpr Gen4FaultsFlags Gen4FaultsFlagIDs(
        {
            Gen4FaultsFlagID::CellOverTemperatureFault,
            Gen4FaultsFlagID::EstopActiveFault,
            Gen4FaultsFlagID::SEOverVoltageFault,
            Gen4FaultsFlagID::SEUnderVoltageFault,
            Gen4FaultsFlagID::StringContactorMalfunctionFault,
            Gen4FaultsFlagID::StringGroundFault,
            Gen4FaultsFlagID::StringHighVoltageInterlockOpen,
            Gen4FaultsFlagID::StringLowTemperatureOvercurrentFault,
            Gen4FaultsFlagID::StringSafetyShutdownFault,
        } );

        constexpr Faults1Flags Faults1FlagIDs(
        {
            Faults1FlagID::AlarmEmergencyStopActivated,
            Faults1FlagID::AlarmGroundFaultSystem,
            Faults1FlagID::MaintChargeWarning,
            Faults1FlagID::WarningDoorSwitchBatterySpace,
            Faults1FlagID::WarningDoorSwitchHVCabinet,
            Faults1FlagID::xProtFlagChrgOvercurrentSys,
            Faults1FlagID::xProtFlagDischrgOvercurrentSys,
            Faults1FlagID::xProtFlagHVILSys,
            Faults1FlagID::xProtFlagNoCommSys,
            Faults1FlagID::xProtFlagOverheatSys,
            Faults1FlagID::xProtFlagOvervoltageSys,
            Faults1FlagID::xProtFlagUndervoltageSys,
            Faults1FlagID::xRedFlagHighCurrentSys,
            Faults1FlagID::xRedFlagHighTempSys,
            Faults1FlagID::xRedFlagLowVoltageSys,
            Faults1FlagID::xStringCurrentDeviation,
        } );

        constexpr Faults3Flags Faults3FlagIDs(
        {
            Faults3FlagID::AlarmModbusCommunicationLostWithIOUnitSystem,
            Faults3FlagID::LocalControlBatterySystemActivated,
        } );

        constexpr PackControllerStatusFlags PackControllerStatusFlagIDs(
        {
            PackControllerStatusFlagID::PackControllerRedundancyLost,
        } );

    }

}

void ElectricalSystemErrorControllerData::CheckCorvusErrors()
{
    // BatteryStringGroup:
    {
        BatteryStringGroupCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // Battery Cell Temperature High
            {
                constexpr Gen4WarningsFlags Gen4WarningsFlagIDs(
                {
                    Gen4WarningsFlagID::CellOverTemperatureWarning,
                } );

                bool isMasked = false;

                // Mask on related flags in the BatteryStrings subcomponent:
                constexpr Gen4StringWarningsFlags SubcomponentGen4StringWarningsFlagIDs(
                {
                    Gen4StringWarningsFlagID::CellOverTemperatureWarning,
                } );

                isMasked = isMasked || ContainsAny( component.BatteryStrings(), SubcomponentGen4StringWarningsFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatteryCellTemperatureHigh, subCode );
                }
                {
                    if ( ContainsAny( component, Gen4WarningsFlagIDs ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryCellTemperatureHigh, subCode );
                    }
                }
            }

            // Battery Cell Temperature Critically High
            {
                constexpr Faults2Flags Faults2FlagIDs(
                {
                    Faults2FlagID::AlarmCellOverheat,
                } );

                constexpr Gen4FaultsFlags Gen4FaultsFlagIDs(
                {
                    Gen4FaultsFlagID::CellOverTemperatureFault,
                } );

                bool isMasked = false;

                // Mask on related flags in the BatteryStrings subcomponent:
                constexpr Gen4StringFaultsFlags SubcomponentGen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::CellOverTemperatureFault,
                } );

                isMasked = isMasked || ContainsAny( component.BatteryStrings(), SubcomponentGen4StringFaultsFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatteryCellTemperatureCriticallyHigh, subCode );
                }
                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, Faults2FlagIDs );
                    isPresent = isPresent || ContainsAny( component, Gen4FaultsFlagIDs );

                    if ( isPresent )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryCellTemperatureCriticallyHigh, subCode );
                    }
                }
            }

            // Battery Cell Temperature Low
            {
                constexpr Faults2Flags Faults2FlagIDs(
                {
                    Faults2FlagID::WarningLowCellTemperatureSystem,
                } );

                {
                    if ( ContainsAny( component, Faults2FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryCellTemperatureLow, subCode );
                    }
                }
            }

            // Battery Cell Voltage High Warning
            {
                constexpr Gen4WarningsFlags Gen4WarningsFlagIDs(
                {
                    Gen4WarningsFlagID::SEOverVoltageWarning,
                } );

                bool isMasked = false;

                // Mask on related flags in the BatteryStrings subcomponent:
                constexpr Gen4StringWarningsFlags SubcomponentGen4StringWarningsFlagIDs(
                {
                    Gen4StringWarningsFlagID::SEOverVoltageWarning,
                } );

                isMasked = isMasked || ContainsAny( component.BatteryStrings(), SubcomponentGen4StringWarningsFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatteryCellVoltageHighWarning, subCode );
                }
                {
                    if ( ContainsAny( component, Gen4WarningsFlagIDs ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryCellVoltageHighWarning, subCode );
                    }
                }
            }

            // Battery Cell Voltage High
            {
                constexpr Faults2Flags Faults2FlagIDs(
                {
                    Faults2FlagID::WarningHighCellVoltageSystem,
                } );

                constexpr Gen4FaultsFlags Gen4FaultsFlagIDs(
                {
                    Gen4FaultsFlagID::SEOverVoltageFault,
                } );

                bool isMasked = false;

                // Mask on related flags in the BatteryStrings subcomponent:
                constexpr Gen4StringFaultsFlags SubcomponentGen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::SEOverVoltageFault,
                } );

                isMasked = isMasked || ContainsAny( component.BatteryStrings(), SubcomponentGen4StringFaultsFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatteryCellVoltageHigh, subCode );
                }
                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, Faults2FlagIDs );
                    isPresent = isPresent || ContainsAny( component, Gen4FaultsFlagIDs );

                    if ( isPresent )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryCellVoltageHigh, subCode );
                    }
                }
            }

            // Battery Cell Voltage Low Warning
            {
                constexpr Gen4WarningsFlags Gen4WarningsFlagIDs(
                {
                    Gen4WarningsFlagID::SEUnderVoltageWarning,
                } );

                bool isMasked = false;

                // Mask on related flags in the BatteryStrings subcomponent:
                constexpr Gen4StringWarningsFlags SubcomponentGen4StringWarningsFlagIDs(
                {
                    Gen4StringWarningsFlagID::SEUnderVoltageWarning,
                } );

                isMasked = isMasked || ContainsAny( component.BatteryStrings(), SubcomponentGen4StringWarningsFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatteryCellVoltageLowWarning, subCode );
                }
                {
                    if ( ContainsAny( component, Gen4WarningsFlagIDs ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryCellVoltageLowWarning, subCode );
                    }
                }
            }

            // Battery Cell Voltage Low
            {
                constexpr Gen4FaultsFlags Gen4FaultsFlagIDs(
                {
                    Gen4FaultsFlagID::SEUnderVoltageFault,
                } );

                bool isMasked = false;

                // Mask on related flags in the BatteryStrings subcomponent:
                constexpr Gen4StringFaultsFlags SubcomponentGen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::SEUnderVoltageFault,
                } );

                isMasked = isMasked || ContainsAny( component.BatteryStrings(), SubcomponentGen4StringFaultsFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatteryCellVoltageLow, subCode );
                }
                {
                    if ( ContainsAny( component, Gen4FaultsFlagIDs ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryCellVoltageLow, subCode );
                    }
                }
            }

            // Battery Charge Current Deviation
            {
                constexpr Faults2Flags Faults2FlagIDs(
                {
                    Faults2FlagID::AlarmChargeCurrentDeviation,
                } );

                {
                    if ( ContainsAny( component, Faults2FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryChargeCurrentDeviation, subCode );
                    }
                }
            }

            // Battery Contactor Fault
            {
                constexpr Faults2Flags Faults2FlagIDs(
                {
                    Faults2FlagID::AlarmStringContactorFaultSystem,
                } );

                constexpr Gen4FaultsFlags Gen4FaultsFlagIDs(
                {
                    Gen4FaultsFlagID::StringContactorMalfunctionFault,
                } );

                bool isMasked = false;

                // Mask on related flags in the BatteryStrings subcomponent:
                constexpr Gen4StringFaultsFlags SubcomponentGen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::StringContactorMalfunctionFault,
                } );

                isMasked = isMasked || ContainsAny( component.BatteryStrings(), SubcomponentGen4StringFaultsFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatteryContactorFault, subCode );
                }
                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, Faults2FlagIDs );
                    isPresent = isPresent || ContainsAny( component, Gen4FaultsFlagIDs );

                    if ( isPresent )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryContactorFault, subCode );
                    }
                }
            }

            // Battery Control Module Tripped (Masking only)
            {
                bool isMasked = false;

                constexpr Gen4FaultsFlags MaskingGen4FaultsFlagIDs(
                {
                    Gen4FaultsFlagID::EstopActiveFault,
                } );

                isMasked = isMasked || ContainsAny( component, MaskingGen4FaultsFlagIDs );

                // Mask on related flags in the BatteryStrings subcomponent:
                constexpr Gen4StringFaultsFlags SubcomponentGen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::EstopActiveFault,
                } );

                isMasked = isMasked || ContainsAny( component.BatteryStrings(), SubcomponentGen4StringFaultsFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatteryControlModuleTripped, subCode );
                }
            }

            // Battery Current Deviation
            {
                constexpr Faults1Flags Faults1FlagIDs(
                {
                    Faults1FlagID::xStringCurrentDeviation,
                } );

                {
                    if ( ContainsAny( component, Faults1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryCurrentDeviation, subCode );
                    }
                }
            }

            // Battery Current High Warning
            {
                constexpr Gen4WarningsFlags Gen4WarningsFlagIDs(
                {
                    Gen4WarningsFlagID::OverCurrentWarning,
                } );

                bool isMasked = false;

                // Mask on related flags in the BatteryStrings subcomponent:
                constexpr Gen4StringWarningsFlags SubcomponentGen4StringWarningsFlagIDs(
                {
                    Gen4StringWarningsFlagID::OverCurrentWarning,
                } );

                isMasked = isMasked || ContainsAny( component.BatteryStrings(), SubcomponentGen4StringWarningsFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatteryCurrentHighWarning, subCode );
                }
                {
                    if ( ContainsAny( component, Gen4WarningsFlagIDs ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryCurrentHighWarning, subCode );
                    }
                }
            }

            // Battery Current High
            {
                constexpr Faults1Flags Faults1FlagIDs(
                {
                    Faults1FlagID::xRedFlagHighCurrentSys,
                } );

                {
                    if ( ContainsAny( component, Faults1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryCurrentHigh, subCode );
                    }
                }
            }

            // Battery Emergency Stop Activated
            {
                constexpr Faults1Flags Faults1FlagIDs(
                {
                    Faults1FlagID::AlarmEmergencyStopActivated,
                } );

                constexpr Gen4FaultsFlags Gen4FaultsFlagIDs(
                {
                    Gen4FaultsFlagID::EstopActiveFault,
                } );

                bool isMasked = false;

                // Mask on related flags in the BatteryStrings subcomponent:
                constexpr Gen4StringFaultsFlags SubcomponentGen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::EstopActiveFault,
                } );

                isMasked = isMasked || ContainsAny( component.BatteryStrings(), SubcomponentGen4StringFaultsFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatteryEmergencyStopActivated, subCode );
                }
                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, Faults1FlagIDs );
                    isPresent = isPresent || ContainsAny( component, Gen4FaultsFlagIDs );

                    if ( isPresent )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryEmergencyStopActivated, subCode );
                    }
                }
            }

            // Battery Extractor Fan Failure
            {
                constexpr Faults2Flags Faults2FlagIDs(
                {
                    Faults2FlagID::AlarmExtractorFanBatterySystem,
                } );

                {
                    if ( ContainsAny( component, Faults2FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryExtractorFanFailure, subCode );
                    }
                }
            }

            // Battery Ground Fault
            {
                constexpr Faults1Flags Faults1FlagIDs(
                {
                    Faults1FlagID::AlarmGroundFaultSystem,
                } );

                constexpr Gen4FaultsFlags Gen4FaultsFlagIDs(
                {
                    Gen4FaultsFlagID::StringGroundFault,
                } );

                bool isMasked = false;

                // Mask on related flags in the BatteryStrings subcomponent:
                constexpr Gen4StringFaultsFlags SubcomponentGen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::StringGroundFault,
                } );

                isMasked = isMasked || ContainsAny( component.BatteryStrings(), SubcomponentGen4StringFaultsFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatteryGroundFault, subCode );
                }
                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, Faults1FlagIDs );
                    isPresent = isPresent || ContainsAny( component, Gen4FaultsFlagIDs );

                    if ( isPresent )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryGroundFault, subCode );
                    }
                }
            }

            // Battery HV Cabinet Door Open
            {
                constexpr Faults1Flags Faults1FlagIDs(
                {
                    Faults1FlagID::WarningDoorSwitchHVCabinet,
                } );

                {
                    if ( ContainsAny( component, Faults1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryHVCabinetDoorOpen, subCode );
                    }
                }
            }

            // Battery HVIL HV Main Cabinet
            {
                constexpr Faults2Flags Faults2FlagIDs(
                {
                    Faults2FlagID::AlarmHVILSystemHVCabinet,
                } );

                {
                    if ( ContainsAny( component, Faults2FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryHVILHVMainCabinet, subCode );
                    }
                }
            }

            // Battery HVIL String Connector
            {
                constexpr Faults2Flags Faults2FlagIDs(
                {
                    Faults2FlagID::AlarmStringHVILConnectorSystem,
                } );

                constexpr Gen4FaultsFlags Gen4FaultsFlagIDs(
                {
                    Gen4FaultsFlagID::StringHighVoltageInterlockOpen,
                } );

                bool isMasked = false;

                // Mask on related flags in the BatteryStrings subcomponent:
                constexpr Gen4StringFaultsFlags SubcomponentGen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::StringHighVoltageInterlockOpen,
                } );

                isMasked = isMasked || ContainsAny( component.BatteryStrings(), SubcomponentGen4StringFaultsFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatteryHVILStringConnector, subCode );
                }
                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, Faults2FlagIDs );
                    isPresent = isPresent || ContainsAny( component, Gen4FaultsFlagIDs );

                    if ( isPresent )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryHVILStringConnector, subCode );
                    }
                }
            }

            // Battery Internal Comms Lost
            {
                constexpr Faults2Flags Faults2FlagIDs(
                {
                    Faults2FlagID::xCanRxMonitorAlarm,
                } );

                constexpr Gen4WarningsFlags Gen4WarningsFlagIDs(
                {
                    Gen4WarningsFlagID::InternalCommsWarning,
                } );

                bool isMasked = false;

                // Mask on related flags in the BatteryStrings subcomponent:
                constexpr Gen4StringWarningsFlags SubcomponentGen4StringWarningsFlagIDs(
                {
                    Gen4StringWarningsFlagID::InternalCommsWarning,
                } );

                isMasked = isMasked || ContainsAny( component.BatteryStrings(), SubcomponentGen4StringWarningsFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatteryInternalCommsLost, subCode );
                }
                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, Faults2FlagIDs );
                    isPresent = isPresent || ContainsAny( component, Gen4WarningsFlagIDs );

                    if ( isPresent )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryInternalCommsLost, subCode );
                    }
                }
            }

            // Battery IO Unit Modbus Comms Lost
            {
                constexpr Faults3Flags Faults3FlagIDs(
                {
                    Faults3FlagID::AlarmModbusCommunicationLostWithIOUnitSystem,
                } );

                {
                    if ( ContainsAny( component, Faults3FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryIOUnitModbusCommsLost, subCode );
                    }
                }
            }

            // Battery Local Control Activated
            {
                constexpr Faults3Flags Faults3FlagIDs(
                {
                    Faults3FlagID::LocalControlBatterySystemActivated,
                } );

                {
                    if ( ContainsAny( component, Faults3FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryLocalControlActivated, subCode );
                    }
                }
            }

            // Battery Low Temperature Charge Current High
            {
                constexpr Gen4FaultsFlags Gen4FaultsFlagIDs(
                {
                    Gen4FaultsFlagID::StringLowTemperatureOvercurrentFault,
                } );

                bool isMasked = false;

                // Mask on related flags in the BatteryStrings subcomponent:
                constexpr Gen4StringFaultsFlags SubcomponentGen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::StringLowTemperatureOvercurrentFault,
                } );

                isMasked = isMasked || ContainsAny( component.BatteryStrings(), SubcomponentGen4StringFaultsFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatteryLowTemperatureChargeCurrentHigh, subCode );
                }
                {
                    if ( ContainsAny( component, Gen4FaultsFlagIDs ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryLowTemperatureChargeCurrentHigh, subCode );
                    }
                }
            }

            // Battery Maintenance Charge Warning
            {
                constexpr Faults1Flags Faults1FlagIDs(
                {
                    Faults1FlagID::MaintChargeWarning,
                } );

                {
                    if ( ContainsAny( component, Faults1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryMaintenanceChargeWarning, subCode );
                    }
                }
            }

            // Battery Missing String Current Sensor
            {
                constexpr Faults2Flags Faults2FlagIDs(
                {
                    Faults2FlagID::AlarmMissingCurrentSensorSystem,
                } );

                {
                    if ( ContainsAny( component, Faults2FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryMissingStringCurrentSensor, subCode );
                    }
                }
            }

            // Battery No Drive Ready Feedback
            {
                constexpr Faults2Flags Faults2FlagIDs(
                {
                    Faults2FlagID::AlarmDriveReadySystem,
                } );

                {
                    if ( ContainsAny( component, Faults2FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryNoDriveReadyFeedback, subCode );
                    }
                }
            }

            // Battery Protection Charge Overcurrent
            {
                constexpr Faults1Flags Faults1FlagIDs(
                {
                    Faults1FlagID::xProtFlagChrgOvercurrentSys,
                } );

                {
                    if ( ContainsAny( component, Faults1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryProtectionChargeOvercurrent, subCode );
                    }
                }
            }

            // Battery Protection Discharge Overcurrent
            {
                constexpr Faults1Flags Faults1FlagIDs(
                {
                    Faults1FlagID::xProtFlagDischrgOvercurrentSys,
                } );

                {
                    if ( ContainsAny( component, Faults1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryProtectionDischargeOvercurrent, subCode );
                    }
                }
            }

            // Battery Protection HVIL
            {
                constexpr Faults1Flags Faults1FlagIDs(
                {
                    Faults1FlagID::xProtFlagHVILSys,
                } );

                {
                    if ( ContainsAny( component, Faults1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryProtectionHVIL, subCode );
                    }
                }
            }

            // Battery Protection No Comms
            {
                constexpr Faults1Flags Faults1FlagIDs(
                {
                    Faults1FlagID::xProtFlagNoCommSys,
                } );

                {
                    if ( ContainsAny( component, Faults1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryProtectionNoComms, subCode );
                    }
                }
            }

            // Battery Protection Overheat
            {
                constexpr Faults1Flags Faults1FlagIDs(
                {
                    Faults1FlagID::xProtFlagOverheatSys,
                } );

                {
                    if ( ContainsAny( component, Faults1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryProtectionOverheat, subCode );
                    }
                }
            }

            // Battery Protection Overvoltage
            {
                constexpr Faults1Flags Faults1FlagIDs(
                {
                    Faults1FlagID::xProtFlagOvervoltageSys,
                } );

                {
                    if ( ContainsAny( component, Faults1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryProtectionOvervoltage, subCode );
                    }
                }
            }

            // Battery Protection Undervoltage
            {
                constexpr Faults1Flags Faults1FlagIDs(
                {
                    Faults1FlagID::xProtFlagUndervoltageSys,
                } );

                {
                    if ( ContainsAny( component, Faults1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryProtectionUndervoltage, subCode );
                    }
                }
            }

            // Battery Safety Shutdown
            {
                constexpr Gen4FaultsFlags Gen4FaultsFlagIDs(
                {
                    Gen4FaultsFlagID::StringSafetyShutdownFault,
                } );

                bool isMasked = false;

                // Mask on related flags in the BatteryStrings subcomponent:
                constexpr Gen4StringFaultsFlags SubcomponentGen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::StringSafetyShutdownFault,
                } );

                isMasked = isMasked || ContainsAny( component.BatteryStrings(), SubcomponentGen4StringFaultsFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatterySafetyShutdown, subCode );
                }
                {
                    if ( ContainsAny( component, Gen4FaultsFlagIDs ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatterySafetyShutdown, subCode );
                    }
                }
            }

            // Battery Service Switch Activated
            {
                constexpr Faults2Flags Faults2FlagIDs(
                {
                    Faults2FlagID::AlarmStringServiceSwitchSystem,
                } );

                {
                    if ( ContainsAny( component, Faults2FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryServiceSwitchActivated, subCode );
                    }
                }
            }

            // Battery Space Ambient Temperature High
            {
                constexpr Faults2Flags Faults2FlagIDs(
                {
                    Faults2FlagID::AlarmHighAmbientTemperature,
                } );

                {
                    if ( ContainsAny( component, Faults2FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatterySpaceAmbientTemperatureHigh, subCode );
                    }
                }
            }

            // Battery Space CO2 High
            {
                constexpr Faults2Flags Faults2FlagIDs(
                {
                    Faults2FlagID::WarningCO2HighLimitBatteryRoom,
                } );

                {
                    if ( ContainsAny( component, Faults2FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatterySpaceCO2High, subCode );
                    }
                }
            }

            // Battery Space Door Open
            {
                constexpr Faults1Flags Faults1FlagIDs(
                {
                    Faults1FlagID::WarningDoorSwitchBatterySpace,
                } );

                {
                    if ( ContainsAny( component, Faults1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatterySpaceDoorOpen, subCode );
                    }
                }
            }

            // Battery Space Fire Detection
            {
                constexpr Faults2Flags Faults2FlagIDs(
                {
                    Faults2FlagID::AlarmFireDetectionBatterySystem,
                } );

                {
                    if ( ContainsAny( component, Faults2FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatterySpaceFireDetection, subCode );
                    }
                }
            }

            // Battery Space Gas Detected (String Group)
            {
                constexpr Faults2Flags Faults2FlagIDs(
                {
                    Faults2FlagID::GasAlarmBatteryRoom,
                } );

                {
                    if ( ContainsAny( component, Faults2FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatterySpaceGasDetectedStringGroup, subCode );
                    }
                }
            }

            // Battery Temperature High
            {
                constexpr Faults1Flags Faults1FlagIDs(
                {
                    Faults1FlagID::xRedFlagHighTempSys,
                } );

                {
                    if ( ContainsAny( component, Faults1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryTemperatureHigh, subCode );
                    }
                }
            }

            // Battery Voltage Low
            {
                constexpr Faults1Flags Faults1FlagIDs(
                {
                    Faults1FlagID::xRedFlagLowVoltageSys,
                } );

                {
                    if ( ContainsAny( component, Faults1FlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryVoltageLow, subCode );
                    }
                }
            }

            // Battery Controller Redundancy Lost
            {
                constexpr PackControllerStatusFlags PackControllerStatusFlagIDs(
                {
                    PackControllerStatusFlagID::PackControllerRedundancyLost,
                } );

                bool isMasked = false;

                isMasked = isMasked || CorvusESSModelManager::Instance().InterfaceFunctionalityLost( cycler );

                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatteryControllerRedundancyLost, subCode );
                }
                {
                    bool isPresent = false;

                    isPresent = isPresent || ContainsAny( component, PackControllerStatusFlagIDs );
                    isPresent = isPresent || CorvusESSModelManager::Instance().InterfaceRedundancyLost( cycler );

                    if ( isPresent )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryControllerRedundancyLost, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for Corvus:
        // - Battery Control System
        // - Battery Cooling
        // - Battery Converter Voltage Sensor
        // - Battery Initialisation
        // - Battery Tripped
        // - Battery Unexpected Stop
        // - Cooler Fuse
        // - Battery Voltage High
        // - Battery Voltage Low Warning
        // - Electrical Control System To Battery Control System Comms
        // - Battery Fault
        // - Battery Interlocked
        // - Battery Space Fire Detected
        // - Battery Space Gas Detection
        // - Battery Temperature High Warning
        // - Battery Temperature Low
    }

    // BatteryString:
    {
        BatteryStringCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // Battery Cell Temperature Critically High (String)
            {
                constexpr Gen4StringFaultsFlags Gen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::CellOverTemperatureFault,
                } );

                {
                    if ( ContainsAny( component, Gen4StringFaultsFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryCellTemperatureCriticallyHighString, subCode );
                    }
                }
            }

            // Battery Cell Temperature High (String)
            {
                constexpr Gen4StringWarningsFlags Gen4StringWarningsFlagIDs(
                {
                    Gen4StringWarningsFlagID::CellOverTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, Gen4StringWarningsFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryCellTemperatureHighString, subCode );
                    }
                }
            }

            // Battery Cell Voltage High (String)
            {
                constexpr Gen4StringFaultsFlags Gen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::SEOverVoltageFault,
                } );

                {
                    if ( ContainsAny( component, Gen4StringFaultsFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryCellVoltageHighString, subCode );
                    }
                }
            }

            // Battery Cell Voltage High Warning (String)
            {
                constexpr Gen4StringWarningsFlags Gen4StringWarningsFlagIDs(
                {
                    Gen4StringWarningsFlagID::SEOverVoltageWarning,
                } );

                {
                    if ( ContainsAny( component, Gen4StringWarningsFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryCellVoltageHighWarningString, subCode );
                    }
                }
            }

            // Battery Cell Voltage Low (String)
            {
                constexpr Gen4StringFaultsFlags Gen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::SEUnderVoltageFault,
                } );

                {
                    if ( ContainsAny( component, Gen4StringFaultsFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryCellVoltageLowString, subCode );
                    }
                }
            }

            // Battery Cell Voltage Low Warning (String)
            {
                constexpr Gen4StringWarningsFlags Gen4StringWarningsFlagIDs(
                {
                    Gen4StringWarningsFlagID::SEUnderVoltageWarning,
                } );

                {
                    if ( ContainsAny( component, Gen4StringWarningsFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryCellVoltageLowWarningString, subCode );
                    }
                }
            }

            // Battery Contactor Fault (String)
            {
                constexpr Gen4StringFaultsFlags Gen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::StringContactorMalfunctionFault,
                } );

                {
                    if ( ContainsAny( component, Gen4StringFaultsFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryContactorFaultString, subCode );
                    }
                }
            }

            // Battery Current High Warning (String)
            {
                constexpr Gen4StringWarningsFlags Gen4StringWarningsFlagIDs(
                {
                    Gen4StringWarningsFlagID::OverCurrentWarning,
                } );

                {
                    if ( ContainsAny( component, Gen4StringWarningsFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryCurrentHighWarningString, subCode );
                    }
                }
            }

            // Battery Emergency Stop Activated (String)
            {
                constexpr Gen4StringFaultsFlags Gen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::EstopActiveFault,
                } );

                {
                    if ( ContainsAny( component, Gen4StringFaultsFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryEmergencyStopActivatedString, subCode );
                    }
                }
            }

            // Battery Ground Fault (String)
            {
                constexpr Gen4StringFaultsFlags Gen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::StringGroundFault,
                } );

                {
                    if ( ContainsAny( component, Gen4StringFaultsFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryGroundFaultString, subCode );
                    }
                }
            }

            // Battery Internal Comms Lost (String)
            {
                constexpr Gen4StringWarningsFlags Gen4StringWarningsFlagIDs(
                {
                    Gen4StringWarningsFlagID::InternalCommsWarning,
                } );

                {
                    if ( ContainsAny( component, Gen4StringWarningsFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryInternalCommsLostString, subCode );
                    }
                }
            }

            // Battery Low Temperature Charge Current High (String)
            {
                constexpr Gen4StringFaultsFlags Gen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::StringLowTemperatureOvercurrentFault,
                } );

                {
                    if ( ContainsAny( component, Gen4StringFaultsFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryLowTemperatureChargeCurrentHighString, subCode );
                    }
                }
            }

            // Battery Safety Shutdown (String)
            {
                constexpr Gen4StringFaultsFlags Gen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::StringSafetyShutdownFault,
                } );

                {
                    if ( ContainsAny( component, Gen4StringFaultsFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatterySafetyShutdownString, subCode );
                    }
                }
            }

            // Battery Temperature High (String)
            {
                constexpr Gen4StringFaultsFlags Gen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::PowerPathOverTemperatureFault,
                } );

                {
                    if ( ContainsAny( component, Gen4StringFaultsFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryTemperatureHighString, subCode );
                    }
                }
            }

            // Battery Temperature High Warning (String)
            {
                constexpr Gen4StringWarningsFlags Gen4StringWarningsFlagIDs(
                {
                    Gen4StringWarningsFlagID::PowerPathOverTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, Gen4StringWarningsFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryTemperatureHighWarningString, subCode );
                    }
                }
            }

            // Battery HVIL Open (String)
            {
                constexpr Gen4StringFaultsFlags Gen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::StringHighVoltageInterlockOpen,
                } );

                {
                    if ( ContainsAny( component, Gen4StringFaultsFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryHVILOpenString, subCode );
                    }
                }
            }

            // Battery String Cells Out Of Balance
            {
                constexpr Gen4StringStatusFlags Gen4StringStatusFlagIDs(
                {
                    Gen4StringStatusFlagID::CellsOutOfBalance,
                } );

                {
                    if ( ContainsAny( component, Gen4StringStatusFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryStringCellsOutOfBalance, subCode );
                    }
                }
            }

            // Battery String Redundancy Lost
            {
                constexpr StringRedundancyStatusFlags StringRedundancyStatusFlagIDs(
                {
                    StringRedundancyStatusFlagID::LossOfRedundancyAtString,
                } );

                {
                    if ( ContainsAny( component, StringRedundancyStatusFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryStringRedundancyLost, subCode );
                    }
                }
            }

            // Battery Service Required
            {
                constexpr Gen4StringStatusFlags Gen4StringStatusFlagIDs(
                {
                    Gen4StringStatusFlagID::ServiceRequired,
                } );

                {
                    if ( ContainsAny( component, Gen4StringStatusFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryServiceRequired, subCode );
                    }
                }
            }

            // Battery Pre-Charge Timed Out
            {
                constexpr StringPreChargeStatusFlags StringPreChargeStatusFlagIDs(
                {
                    StringPreChargeStatusFlagID::TimedoutRetryReady,
                } );

                {
                    if ( ContainsAny( component, StringPreChargeStatusFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryPreChargeTimedOut, subCode );
                    }
                }
            }

            // Battery Pre-Charge Failed Over Energy Limit
            {
                constexpr StringPreChargeStatusFlags StringPreChargeStatusFlagIDs(
                {
                    StringPreChargeStatusFlagID::TimedoutOverEnergyLimitTriggered,
                } );

                {
                    if ( ContainsAny( component, StringPreChargeStatusFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryPreChargeFailedOverEnergyLimit, subCode );
                    }
                }
            }

            // Battery Pre-Charge Failed Over Temperature Limit
            {
                constexpr StringPreChargeStatusFlags StringPreChargeStatusFlagIDs(
                {
                    StringPreChargeStatusFlagID::OverTemperatureCoolingDown,
                } );

                {
                    if ( ContainsAny( component, StringPreChargeStatusFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryPreChargeFailedOverTemperatureLimit, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for Corvus:
        // - Battery Low State Of Charge Warning
        // - Battery Low State Of Charge
        // - Battery Low State Of Charge And Generator Started
    }

    // BatteryStack:
    {
        BatteryStackCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // Battery Coolant Leak
            {
                constexpr StackAlarmStatusFlags StackAlarmStatusFlagIDs(
                {
                    StackAlarmStatusFlagID::PotentialCoolingLeakDetected,
                } );

                {
                    if ( ContainsAny( component, StackAlarmStatusFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryCoolantLeak, subCode );
                    }
                }
            }

            // Battery Coolant Inlet Temperature High
            {
                constexpr StackAlarmStatusFlags StackAlarmStatusFlagIDs(
                {
                    StackAlarmStatusFlagID::InletTemperatureHigh,
                } );

                {
                    if ( ContainsAny( component, StackAlarmStatusFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryCoolantInletTemperatureHigh, subCode );
                    }
                }
            }

            // Battery Coolant Outlet Temperature High
            {
                constexpr StackAlarmStatusFlags StackAlarmStatusFlagIDs(
                {
                    StackAlarmStatusFlagID::OutletTemperatureHigh,
                } );

                {
                    if ( ContainsAny( component, StackAlarmStatusFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryCoolantOutletTemperatureHigh, subCode );
                    }
                }
            }

            // Battery Coolant Temperature Sensor
            {
                constexpr StackAlarmStatusFlags StackAlarmStatusFlagIDs(
                {
                    StackAlarmStatusFlagID::CoolantSensorFailure,
                } );

                {
                    if ( ContainsAny( component, StackAlarmStatusFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryCoolantTemperatureSensor, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

    }

    // BatteryConverter:
    {
        BatteryStringGroupCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // Battery Converter Tripped (Masking only)
            {
                bool isMasked = false;

                constexpr Gen4FaultsFlags MaskingGen4FaultsFlagIDs(
                {
                    Gen4FaultsFlagID::EstopActiveFault,
                } );

                isMasked = isMasked || ContainsAny( component, MaskingGen4FaultsFlagIDs );

                // Mask on related flags in the BatteryStrings subcomponent:
                constexpr Gen4StringFaultsFlags SubcomponentGen4StringFaultsFlagIDs(
                {
                    Gen4StringFaultsFlagID::EstopActiveFault,
                } );

                isMasked = isMasked || ContainsAny( component.BatteryStrings(), SubcomponentGen4StringFaultsFlagIDs );


                if ( isMasked )
                {
                    RecordErrorIsMasked( ElectricalSystemErrorID::BatteryConverterTripped, subCode );
                }
            }

        } while ( cycler.Next() );

        // Not supported for Corvus:
        // - Battery Converter Comms
        // - Battery Converter Cooling
        // - Battery Converter Current High
        // - Battery Converter Emergency Stop
        // - Battery Converter Fault
        // - Battery Converter IGBT
        // - Battery Converter Local Control
        // - Battery Converter Short Circuit
        // - Battery Converter Software
        // - Battery Converter Temperature High
        // - Battery Converter Temperature High Warning
        // - Battery Converter Voltage High
        // - Battery Filter Coil Pack Temperature High
        // - Battery Filter Coil Pack Temperature High Warning
        // - Battery Converter Fuse
        // - Battery Converter DC-Link Voltage Low
        // - Battery Converter Hardware
        // - Battery Converter Unexpected Stop
        // - Battery Converter U Winding Temperature High
        // - Battery Converter V Winding Temperature High
        // - Battery Converter W Winding Temperature High
        // - Battery Converter Baseplate Temperature High Warning
        // - Battery Converter Junction Temperature High Warning
        // - Battery Converter U Winding Temperature High Warning
        // - Battery Converter V Winding Temperature High Warning
        // - Battery Converter W Winding Temperature High Warning
        // - Battery Converter U Winding Temperature Sensor
        // - Battery Converter V Winding Temperature Sensor
        // - Battery Converter W Winding Temperature Sensor
    }

}
