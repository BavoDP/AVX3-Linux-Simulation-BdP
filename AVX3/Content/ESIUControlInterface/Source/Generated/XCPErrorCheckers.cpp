


///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsGen.py
/// XML Model:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsCodeModel.py
/// Generator Command Line:
///     -t ../Common/Templates/OptionalErrorCheckers.cpp.tmpl -o Source/Generated/XCPErrorCheckers.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -D origin=XCP ../../Platform/AVX3NotificationDefinitions/ElectricalSystemErrorsAndNotifications.xml
///
/// $generated
///

#include "XCPErrors.h"
#include "Generated/ElectricalSystemErrorControllerData.h"

#include "XCTypes/Types.h"

using namespace HamJet::Types::XCTypes;
using namespace AVX3::XCPElectricalSystemModel;

using namespace AVX3;
using namespace AVX3::XCPErrors;
using namespace HamJet::Types;

using HamJet::Types::AVX3Types::ElectricalSystemErrorID;

// The full set of XCP faults checked by this implementation, partitioned by cycler.
// Required for masking Errors using the OtherCheckedFault method.
// Also useful for auditing.
namespace Checked
{
    namespace BatteryString
    {
        constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
        {
            ElectricalSystemFaultFlagID::BatteryLowStateOfCharge,
        } );

    }

    namespace BatteryStringGroup
    {
        constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
        {
            ElectricalSystemFaultFlagID::BatteryControlSystemFault,
            ElectricalSystemFaultFlagID::BatteryConverterCommunications,
            ElectricalSystemFaultFlagID::BatteryConverterCooling,
            ElectricalSystemFaultFlagID::BatteryConverterEmergencyStop,
            ElectricalSystemFaultFlagID::BatteryConverterFault,
            ElectricalSystemFaultFlagID::BatteryConverterHighCurrent,
            ElectricalSystemFaultFlagID::BatteryConverterHighTemperature,
            ElectricalSystemFaultFlagID::BatteryConverterHighTemperatureWarning,
            ElectricalSystemFaultFlagID::BatteryConverterHighVoltage,
            ElectricalSystemFaultFlagID::BatteryConverterLocalControl,
            ElectricalSystemFaultFlagID::BatteryCooling,
            ElectricalSystemFaultFlagID::BatteryEmergencyStop,
            ElectricalSystemFaultFlagID::BatteryFault,
            ElectricalSystemFaultFlagID::BatteryFireDetected,
            ElectricalSystemFaultFlagID::BatteryFireDetectionFault,
            ElectricalSystemFaultFlagID::BatteryGasDetected,
            ElectricalSystemFaultFlagID::BatteryGasDetectionFault,
            ElectricalSystemFaultFlagID::BatteryHighCurrent,
            ElectricalSystemFaultFlagID::BatteryHighCurrentWarning,
            ElectricalSystemFaultFlagID::BatteryHighTemperature,
            ElectricalSystemFaultFlagID::BatteryHighTemperatureWarning,
            ElectricalSystemFaultFlagID::BatteryHighVoltage,
            ElectricalSystemFaultFlagID::BatteryInterlocked,
            ElectricalSystemFaultFlagID::BatteryLocalControl,
            ElectricalSystemFaultFlagID::BatteryLowTemperature,
            ElectricalSystemFaultFlagID::BatteryLowVoltage,
            ElectricalSystemFaultFlagID::BatteryRoomDoorOpen,
        } );

    }

    namespace ElectricPropulsionLine
    {
        constexpr ElectricPropulsionFaultFlags ElectricPropulsionFaultFlagIDs(
        {
            ElectricPropulsionFaultFlagID::ElectricMachineACIsolatorOpen,
            ElectricPropulsionFaultFlagID::ElectricMachineFault,
            ElectricPropulsionFaultFlagID::ElectricMachineTemperature,
            ElectricPropulsionFaultFlagID::ElectricMachineTemperatureWarning,
            ElectricPropulsionFaultFlagID::ElectricPropulsionCooling,
        } );

    }

    namespace ElectricalControlSystem
    {
        constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
        {
            ElectricalSystemFaultFlagID::BatteryCommunication,
            ElectricalSystemFaultFlagID::ElectricControlSystemFault,
        } );

    }

    namespace ElectricalSystem
    {
        constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
        {
            ElectricalSystemFaultFlagID::BusFault,
            ElectricalSystemFaultFlagID::BusHighVoltage,
            ElectricalSystemFaultFlagID::BusLowVoltage,
        } );

    }

    namespace PropulsionInverter
    {
        constexpr ElectricPropulsionFaultFlags ElectricPropulsionFaultFlagIDs(
        {
            ElectricPropulsionFaultFlagID::PropulsionInverterCommunications,
            ElectricPropulsionFaultFlagID::PropulsionInverterEmergencyStop,
            ElectricPropulsionFaultFlagID::PropulsionInverterFault,
            ElectricPropulsionFaultFlagID::PropulsionInverterHighCurrent,
            ElectricPropulsionFaultFlagID::PropulsionInverterHighTemperature,
            ElectricPropulsionFaultFlagID::PropulsionInverterHighTemperatureWarning,
            ElectricPropulsionFaultFlagID::PropulsionInverterHighVoltage,
            ElectricPropulsionFaultFlagID::PropulsionInverterLocalControl,
            ElectricPropulsionFaultFlagID::PropulsionInverterLowInputVoltage,
            ElectricPropulsionFaultFlagID::PropulsionInverterPowerLimit,
        } );

    }

}

void ElectricalSystemErrorControllerData::CheckXCPErrors()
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
            // Battery Control System
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryControlSystemFault,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryControlSystem, subCode );
                    }
                }
            }

            // Battery Cooling
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryCooling,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryCooling, subCode );
                    }
                }
            }

            // Battery Voltage High
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryHighVoltage,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryVoltageHigh, subCode );
                    }
                }
            }

            // Battery Voltage Low Warning
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryLowVoltage,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryVoltageLowWarning, subCode );
                    }
                }
            }

            // Battery Current High Warning
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryHighCurrentWarning,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryCurrentHighWarning, subCode );
                    }
                }
            }

            // Battery Current High
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryHighCurrent,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryCurrentHigh, subCode );
                    }
                }
            }

            // Battery Emergency Stop Activated
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryEmergencyStop,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordPotentiallyMaskedErrorIsActive( ElectricalSystemErrorID::BatteryEmergencyStopActivated, subCode );
                    }
                }
            }

            // Battery Fault
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryFault,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryFault, subCode );
                    }
                }
            }

            // Battery Interlocked
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryInterlocked,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryInterlocked, subCode );
                    }
                }
            }

            // Battery Local Control Activated
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryLocalControl,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryLocalControlActivated, subCode );
                    }
                }
            }

            // Battery Space Door Open
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryRoomDoorOpen,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatterySpaceDoorOpen, subCode );
                    }
                }
            }

            // Battery Space Fire Detected
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryFireDetected,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatterySpaceFireDetected, subCode );
                    }
                }
            }

            // Battery Space Fire Detection
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryFireDetectionFault,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatterySpaceFireDetection, subCode );
                    }
                }
            }

            // Battery Space Gas Detected (String Group)
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryGasDetected,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatterySpaceGasDetectedStringGroup, subCode );
                    }
                }
            }

            // Battery Space Gas Detection
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryGasDetectionFault,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatterySpaceGasDetection, subCode );
                    }
                }
            }

            // Battery Temperature High Warning
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryHighTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryTemperatureHighWarning, subCode );
                    }
                }
            }

            // Battery Temperature High
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryHighTemperature,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryTemperatureHigh, subCode );
                    }
                }
            }

            // Battery Temperature Low
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryLowTemperature,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryTemperatureLow, subCode );
                    }
                }
            }

            // Battery Voltage Low
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryLowVoltage,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryVoltageLow, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for XCP:
        // - Battery Converter Voltage Sensor
        // - Battery Initialisation
        // - Battery Tripped
        // - Battery Unexpected Stop
        // - Cooler Fuse
        // - Electrical Control System To Battery Control System Comms
        // - Battery Cell Temperature High
        // - Battery Cell Temperature Critically High
        // - Battery Cell Temperature Low
        // - Battery Cell Voltage High Warning
        // - Battery Cell Voltage High
        // - Battery Cell Voltage Low Warning
        // - Battery Cell Voltage Low
        // - Battery Charge Current Deviation
        // - Battery Contactor Fault
        // - Battery Control Module Tripped
        // - Battery Current Deviation
        // - Battery Extractor Fan Failure
        // - Battery Ground Fault
        // - Battery HV Cabinet Door Open
        // - Battery HVIL HV Main Cabinet
        // - Battery HVIL String Connector
        // - Battery Internal Comms Lost
        // - Battery IO Unit Modbus Comms Lost
        // - Battery Low Temperature Charge Current High
        // - Battery Maintenance Charge Warning
        // - Battery Missing String Current Sensor
        // - Battery No Drive Ready Feedback
        // - Battery Protection Charge Overcurrent
        // - Battery Protection Discharge Overcurrent
        // - Battery Protection HVIL
        // - Battery Protection No Comms
        // - Battery Protection Overheat
        // - Battery Protection Overvoltage
        // - Battery Protection Undervoltage
        // - Battery Safety Shutdown
        // - Battery Service Switch Activated
        // - Battery Space Ambient Temperature High
        // - Battery Space CO2 High
        // - Battery Controller Redundancy Lost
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
            // Battery Low State Of Charge
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryLowStateOfCharge,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryLowStateOfCharge, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for XCP:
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
        // - Battery Low State Of Charge Warning
        // - Battery Low State Of Charge And Generator Started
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
            // Battery Converter Comms
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryConverterCommunications,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterComms, subCode );
                    }
                }
            }

            // Battery Converter Cooling
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryConverterCooling,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterCooling, subCode );
                    }
                }
            }

            // Battery Converter Current High
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryConverterHighCurrent,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterCurrentHigh, subCode );
                    }
                }
            }

            // Battery Converter Emergency Stop
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryConverterEmergencyStop,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterEmergencyStop, subCode );
                    }
                }
            }

            // Battery Converter Fault
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryConverterFault,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterFault, subCode );
                    }
                }
            }

            // Battery Converter Local Control
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryConverterLocalControl,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterLocalControl, subCode );
                    }
                }
            }

            // Battery Converter Temperature High
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryConverterHighTemperature,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterTemperatureHigh, subCode );
                    }
                }
            }

            // Battery Converter Temperature High Warning
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryConverterHighTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterTemperatureHighWarning, subCode );
                    }
                }
            }

            // Battery Converter Voltage High
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryConverterHighVoltage,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::BatteryConverterVoltageHigh, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for XCP:
        // - Battery Converter IGBT
        // - Battery Converter Short Circuit
        // - Battery Converter Software
        // - Battery Filter Coil Pack Temperature High
        // - Battery Filter Coil Pack Temperature High Warning
        // - Battery Converter Fuse
        // - Battery Converter Tripped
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
            // DC-Link Fault
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BusFault,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::DCLinkFault, subCode );
                    }
                }
            }

            // DC-Link Voltage High
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BusHighVoltage,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::DCLinkVoltageHigh, subCode );
                    }
                }
            }

            // DC-Link Voltage Low
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BusLowVoltage,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::DCLinkVoltageLow, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for XCP:
        // - DC-Link 24V Supply Redundancy
        // - DC-Link Capacitor Overpressure
        // - DC-Link Failed To Go Offline
        // - DC-Link Insulation
        // - DC-Link Insulation Monitor Disabled Unexpectedly
        // - DC-Link Temperature High Warning
        // - DC-Link Temperature High
        // - DC-Link Voltage High Warning
        // - DC-Link Voltage Low Warning
        // - DC-Link Voltage Measurement
        // - DC-Link Voltage Sensor
    }

    // ElectricPropulsion:
    {
        ElectricPropulsionLineCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // AC Isolators Open
            {
                constexpr ElectricPropulsionFaultFlags ElectricPropulsionFaultFlagIDs(
                {
                    ElectricPropulsionFaultFlagID::ElectricMachineACIsolatorOpen,
                } );

                {
                    if ( ContainsAny( component, ElectricPropulsionFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ACIsolatorsOpen, subCode );
                    }
                }
            }

            // Electric Machine Fault
            {
                constexpr ElectricPropulsionFaultFlags ElectricPropulsionFaultFlagIDs(
                {
                    ElectricPropulsionFaultFlagID::ElectricMachineFault,
                } );

                {
                    if ( ContainsAny( component, ElectricPropulsionFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineFault, subCode );
                    }
                }
            }

            // Electric Machine Temperature High
            {
                constexpr ElectricPropulsionFaultFlags ElectricPropulsionFaultFlagIDs(
                {
                    ElectricPropulsionFaultFlagID::ElectricMachineTemperature,
                } );

                {
                    if ( ContainsAny( component, ElectricPropulsionFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineTemperatureHigh, subCode );
                    }
                }
            }

            // Electric Machine Temperature High Warning
            {
                constexpr ElectricPropulsionFaultFlags ElectricPropulsionFaultFlagIDs(
                {
                    ElectricPropulsionFaultFlagID::ElectricMachineTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, ElectricPropulsionFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricMachineTemperatureHighWarning, subCode );
                    }
                }
            }

            // Electric Propulsion Cooling
            {
                constexpr ElectricPropulsionFaultFlags ElectricPropulsionFaultFlagIDs(
                {
                    ElectricPropulsionFaultFlagID::ElectricPropulsionCooling,
                } );

                {
                    if ( ContainsAny( component, ElectricPropulsionFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricPropulsionCooling, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for XCP:
        // - Electric Machine D-Bearing Temperature Sensor
        // - Electric Machine D-End Temperature
        // - Electric Machine D-End Temperature Warning
        // - Electric Machine Initialisation
        // - Electric Machine N-Bearing Temperature Sensor
        // - Electric Machine N-End Temperature
        // - Electric Machine N-End Temperature Warning
        // - Electric Machine Winding Temperature
        // - Electric Machine Winding Temperature Warning
        // - Electric Machine U Winding Temperature Warning
        // - Electric Machine V Winding Temperature Warning
        // - Electric Machine W Winding Temperature Warning
        // - Electric Machine U Winding Temperature
        // - Electric Machine V Winding Temperature
        // - Electric Machine W Winding Temperature
        // - Electric Machine U Winding Temperature Sensor
        // - Electric Machine V Winding Temperature Sensor
        // - Electric Machine W Winding Temperature Sensor
        // - Propulsion Inverter 24V Supply Redundancy
        // - Propulsion Inverter Emergency Stop Input
        // - Propulsion Control Module Tripped
    }

    // ElectricControlSystem:
    {
        ElectricalControlSystemCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // Electrical Control System Battery Comms
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::BatteryCommunication,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricalControlSystemBatteryComms, subCode );
                    }
                }
            }

            // Electrical Control System Fault
            {
                constexpr ElectricalSystemFaultFlags ElectricalSystemFaultFlagIDs(
                {
                    ElectricalSystemFaultFlagID::ElectricControlSystemFault,
                } );

                {
                    if ( ContainsAny( component, ElectricalSystemFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::ElectricalControlSystemFault, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for XCP:
        // - Battery Converter 24V Supply Redundancy
        // - Battery Space Gas Detected (ECS)
        // - Electrical Control System 24V Supply Redundancy
        // - Battery Control System Comms Redundancy
        // - Electrical Control System 24V Supply
        // - Electrical Control System IO Terminal
    }

    // PropulsionInverter:
    {
        PropulsionInverterCycler cycler;
        do
        {
            const auto* pcomponent = Find( cycler );
            if ( pcomponent == nullptr )
            {
                continue;
            }
            const auto& component = *pcomponent;
            const auto subCode = cycler.ErrorSubCode().Key();
            // Propulsion Inverter Comms
            {
                constexpr ElectricPropulsionFaultFlags ElectricPropulsionFaultFlagIDs(
                {
                    ElectricPropulsionFaultFlagID::PropulsionInverterCommunications,
                } );

                {
                    if ( ContainsAny( component, ElectricPropulsionFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterComms, subCode );
                    }
                }
            }

            // Propulsion Inverter Current High
            {
                constexpr ElectricPropulsionFaultFlags ElectricPropulsionFaultFlagIDs(
                {
                    ElectricPropulsionFaultFlagID::PropulsionInverterHighCurrent,
                } );

                {
                    if ( ContainsAny( component, ElectricPropulsionFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterCurrentHigh, subCode );
                    }
                }
            }

            // Propulsion Inverter DC-Link Voltage Low
            {
                constexpr ElectricPropulsionFaultFlags ElectricPropulsionFaultFlagIDs(
                {
                    ElectricPropulsionFaultFlagID::PropulsionInverterLowInputVoltage,
                } );

                {
                    if ( ContainsAny( component, ElectricPropulsionFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterDCLinkVoltageLow, subCode );
                    }
                }
            }

            // Propulsion Inverter Emergency Stop
            {
                constexpr ElectricPropulsionFaultFlags ElectricPropulsionFaultFlagIDs(
                {
                    ElectricPropulsionFaultFlagID::PropulsionInverterEmergencyStop,
                } );

                {
                    if ( ContainsAny( component, ElectricPropulsionFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterEmergencyStop, subCode );
                    }
                }
            }

            // Propulsion Inverter Fault
            {
                constexpr ElectricPropulsionFaultFlags ElectricPropulsionFaultFlagIDs(
                {
                    ElectricPropulsionFaultFlagID::PropulsionInverterFault,
                } );

                {
                    if ( ContainsAny( component, ElectricPropulsionFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterFault, subCode );
                    }
                }
            }

            // Propulsion Inverter In Local Control
            {
                constexpr ElectricPropulsionFaultFlags ElectricPropulsionFaultFlagIDs(
                {
                    ElectricPropulsionFaultFlagID::PropulsionInverterLocalControl,
                } );

                {
                    if ( ContainsAny( component, ElectricPropulsionFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterInLocalControl, subCode );
                    }
                }
            }

            // Propulsion Inverter Power Limit
            {
                constexpr ElectricPropulsionFaultFlags ElectricPropulsionFaultFlagIDs(
                {
                    ElectricPropulsionFaultFlagID::PropulsionInverterPowerLimit,
                } );

                {
                    if ( ContainsAny( component, ElectricPropulsionFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterPowerLimit, subCode );
                    }
                }
            }

            // Propulsion Inverter Temperature High
            {
                constexpr ElectricPropulsionFaultFlags ElectricPropulsionFaultFlagIDs(
                {
                    ElectricPropulsionFaultFlagID::PropulsionInverterHighTemperature,
                } );

                {
                    if ( ContainsAny( component, ElectricPropulsionFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterTemperatureHigh, subCode );
                    }
                }
            }

            // Propulsion Inverter Temperature High Warning
            {
                constexpr ElectricPropulsionFaultFlags ElectricPropulsionFaultFlagIDs(
                {
                    ElectricPropulsionFaultFlagID::PropulsionInverterHighTemperatureWarning,
                } );

                {
                    if ( ContainsAny( component, ElectricPropulsionFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterTemperatureHighWarning, subCode );
                    }
                }
            }

            // Propulsion Inverter Voltage High
            {
                constexpr ElectricPropulsionFaultFlags ElectricPropulsionFaultFlagIDs(
                {
                    ElectricPropulsionFaultFlagID::PropulsionInverterHighVoltage,
                } );

                {
                    if ( ContainsAny( component, ElectricPropulsionFaultFlagIDs ) )
                    {
                        RecordErrorIsActive( ElectricalSystemErrorID::PropulsionInverterVoltageHigh, subCode );
                    }
                }
            }

        } while ( cycler.Next() );

        // Not supported for XCP:
        // - Propulsion Inverter Frequency
        // - Propulsion Inverter Fuse
        // - Propulsion Inverter High Temperature Power Limit
        // - Propulsion Inverter IGBT
        // - Propulsion Inverter Initialisation
        // - Propulsion Inverter Short Circuit
        // - Propulsion Inverter Software
        // - Propulsion Inverter Speed
        // - Propulsion Inverter Hardware
        // - Propulsion Inverter Tripped
        // - Propulsion Inverter Phase Loss
        // - Propulsion Inverter Resolver
        // - Propulsion Inverter Earth
        // - Propulsion Inverter Baseplate Temperature High Warning
        // - Propulsion Inverter Junction Temperature High Warning
        // - Propulsion Inverter Local Control Communication Timeout
    }

}
