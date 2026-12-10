/// Protocol level CorvusESSTypes formats definition, version 1.0,
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.cs.tmpl -o ./Interface/CorvusESSTypes/Types.cs -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd -d ../../Platform/HJTypes/Definitions/Types.xml Definitions/Types.xml
///
/// $generated
///

using System;
using System.ComponentModel;

using HamJet.Data.Utilities;

namespace HamJet.Types.CorvusESSTypes
{
    // Type Helpers
    public static class TypeHelpers
    {
        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public static bool IsValid( object value )
        {
            bool isValid = true;

            if ( value is HamJet.Types.CorvusESSTypes.Faults1FlagID myFaults1FlagID )
            {
                isValid = HamJet.Types.CorvusESSTypes.TypeHelpers.IsValid( myFaults1FlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.Faults2FlagID myFaults2FlagID )
            {
                isValid = HamJet.Types.CorvusESSTypes.TypeHelpers.IsValid( myFaults2FlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.Faults3FlagID myFaults3FlagID )
            {
                isValid = HamJet.Types.CorvusESSTypes.TypeHelpers.IsValid( myFaults3FlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.StringStatus myStringStatus )
            {
                isValid = HamJet.Types.CorvusESSTypes.TypeHelpers.IsValid( myStringStatus );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.Gen4FaultsFlagID myGen4FaultsFlagID )
            {
                isValid = HamJet.Types.CorvusESSTypes.TypeHelpers.IsValid( myGen4FaultsFlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.Gen4StringFaultsFlagID myGen4StringFaultsFlagID )
            {
                isValid = HamJet.Types.CorvusESSTypes.TypeHelpers.IsValid( myGen4StringFaultsFlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.Gen4WarningsFlagID myGen4WarningsFlagID )
            {
                isValid = HamJet.Types.CorvusESSTypes.TypeHelpers.IsValid( myGen4WarningsFlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.Gen4StringWarningsFlagID myGen4StringWarningsFlagID )
            {
                isValid = HamJet.Types.CorvusESSTypes.TypeHelpers.IsValid( myGen4StringWarningsFlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.StringRedundancyStatusFlagID myStringRedundancyStatusFlagID )
            {
                isValid = HamJet.Types.CorvusESSTypes.TypeHelpers.IsValid( myStringRedundancyStatusFlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.Gen4StringStatusFlagID myGen4StringStatusFlagID )
            {
                isValid = HamJet.Types.CorvusESSTypes.TypeHelpers.IsValid( myGen4StringStatusFlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.StringPreChargeStatusFlagID myStringPreChargeStatusFlagID )
            {
                isValid = HamJet.Types.CorvusESSTypes.TypeHelpers.IsValid( myStringPreChargeStatusFlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.PackControllerStatusFlagID myPackControllerStatusFlagID )
            {
                isValid = HamJet.Types.CorvusESSTypes.TypeHelpers.IsValid( myPackControllerStatusFlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.StackAlarmStatusFlagID myStackAlarmStatusFlagID )
            {
                isValid = HamJet.Types.CorvusESSTypes.TypeHelpers.IsValid( myStackAlarmStatusFlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.ModbusInterfaceVersion myModbusInterfaceVersion )
            {
                isValid = HamJet.Types.CorvusESSTypes.TypeHelpers.IsValid( myModbusInterfaceVersion );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.BatterySystemControllerSubSections myBatterySystemControllerSubSections )
            {
                isValid = HamJet.Types.CorvusESSTypes.TypeHelpers.IsValid( myBatterySystemControllerSubSections );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.BatteryStringSubSections myBatteryStringSubSections )
            {
                isValid = HamJet.Types.CorvusESSTypes.TypeHelpers.IsValid( myBatteryStringSubSections );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.BatteryStackSubSections myBatteryStackSubSections )
            {
                isValid = HamJet.Types.CorvusESSTypes.TypeHelpers.IsValid( myBatteryStackSubSections );
            }

            return isValid;
        }

        public static bool IsInRange( object value )
        {
            bool isInRange = true;

            if ( value is HamJet.Types.CorvusESSTypes.Faults1FlagID myFaults1FlagID )
            {
                isInRange = HamJet.Types.CorvusESSTypes.TypeHelpers.IsInRange( myFaults1FlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.Faults2FlagID myFaults2FlagID )
            {
                isInRange = HamJet.Types.CorvusESSTypes.TypeHelpers.IsInRange( myFaults2FlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.Faults3FlagID myFaults3FlagID )
            {
                isInRange = HamJet.Types.CorvusESSTypes.TypeHelpers.IsInRange( myFaults3FlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.StringStatus myStringStatus )
            {
                isInRange = HamJet.Types.CorvusESSTypes.TypeHelpers.IsInRange( myStringStatus );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.Gen4FaultsFlagID myGen4FaultsFlagID )
            {
                isInRange = HamJet.Types.CorvusESSTypes.TypeHelpers.IsInRange( myGen4FaultsFlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.Gen4StringFaultsFlagID myGen4StringFaultsFlagID )
            {
                isInRange = HamJet.Types.CorvusESSTypes.TypeHelpers.IsInRange( myGen4StringFaultsFlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.Gen4WarningsFlagID myGen4WarningsFlagID )
            {
                isInRange = HamJet.Types.CorvusESSTypes.TypeHelpers.IsInRange( myGen4WarningsFlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.Gen4StringWarningsFlagID myGen4StringWarningsFlagID )
            {
                isInRange = HamJet.Types.CorvusESSTypes.TypeHelpers.IsInRange( myGen4StringWarningsFlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.StringRedundancyStatusFlagID myStringRedundancyStatusFlagID )
            {
                isInRange = HamJet.Types.CorvusESSTypes.TypeHelpers.IsInRange( myStringRedundancyStatusFlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.Gen4StringStatusFlagID myGen4StringStatusFlagID )
            {
                isInRange = HamJet.Types.CorvusESSTypes.TypeHelpers.IsInRange( myGen4StringStatusFlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.StringPreChargeStatusFlagID myStringPreChargeStatusFlagID )
            {
                isInRange = HamJet.Types.CorvusESSTypes.TypeHelpers.IsInRange( myStringPreChargeStatusFlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.PackControllerStatusFlagID myPackControllerStatusFlagID )
            {
                isInRange = HamJet.Types.CorvusESSTypes.TypeHelpers.IsInRange( myPackControllerStatusFlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.StackAlarmStatusFlagID myStackAlarmStatusFlagID )
            {
                isInRange = HamJet.Types.CorvusESSTypes.TypeHelpers.IsInRange( myStackAlarmStatusFlagID );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.ModbusInterfaceVersion myModbusInterfaceVersion )
            {
                isInRange = HamJet.Types.CorvusESSTypes.TypeHelpers.IsInRange( myModbusInterfaceVersion );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.BatterySystemControllerSubSections myBatterySystemControllerSubSections )
            {
                isInRange = HamJet.Types.CorvusESSTypes.TypeHelpers.IsInRange( myBatterySystemControllerSubSections );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.BatteryStringSubSections myBatteryStringSubSections )
            {
                isInRange = HamJet.Types.CorvusESSTypes.TypeHelpers.IsInRange( myBatteryStringSubSections );
            }
            else if ( value is HamJet.Types.CorvusESSTypes.BatteryStackSubSections myBatteryStackSubSections )
            {
                isInRange = HamJet.Types.CorvusESSTypes.TypeHelpers.IsInRange( myBatteryStackSubSections );
            }
            return isInRange;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private static bool IsValid( HamJet.Types.CorvusESSTypes.Faults1FlagID myFaults1FlagID )
        {
            switch ( myFaults1FlagID )
            {
                case Faults1FlagID.MaintChargeWarning:
                case Faults1FlagID.xRedFlagLowVoltageSys:
                case Faults1FlagID.xRedFlagHighTempSys:
                case Faults1FlagID.xRedFlagHighCurrentSys:
                case Faults1FlagID.WarningDoorSwitchHVCabinet:
                case Faults1FlagID.WarningDoorSwitchBatterySpace:
                case Faults1FlagID.AlarmGroundFaultSystem:
                case Faults1FlagID.AlarmEmergencyStopActivated:
                case Faults1FlagID.xStringCurrentDeviation:
                case Faults1FlagID.xProtFlagUndervoltageSys:
                case Faults1FlagID.xProtFlagOvervoltageSys:
                case Faults1FlagID.xProtFlagOverheatSys:
                case Faults1FlagID.xProtFlagNoCommSys:
                case Faults1FlagID.xProtFlagHVILSys:
                case Faults1FlagID.xProtFlagDischrgOvercurrentSys:
                case Faults1FlagID.xProtFlagChrgOvercurrentSys:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.CorvusESSTypes.Faults1FlagID myFaults1FlagID )
        {
            switch ( myFaults1FlagID )
            {
                case Faults1FlagID.MaintChargeWarning:
                case Faults1FlagID.xRedFlagLowVoltageSys:
                case Faults1FlagID.xRedFlagHighTempSys:
                case Faults1FlagID.xRedFlagHighCurrentSys:
                case Faults1FlagID.WarningDoorSwitchHVCabinet:
                case Faults1FlagID.WarningDoorSwitchBatterySpace:
                case Faults1FlagID.AlarmGroundFaultSystem:
                case Faults1FlagID.AlarmEmergencyStopActivated:
                case Faults1FlagID.xStringCurrentDeviation:
                case Faults1FlagID.xProtFlagUndervoltageSys:
                case Faults1FlagID.xProtFlagOvervoltageSys:
                case Faults1FlagID.xProtFlagOverheatSys:
                case Faults1FlagID.xProtFlagNoCommSys:
                case Faults1FlagID.xProtFlagHVILSys:
                case Faults1FlagID.xProtFlagDischrgOvercurrentSys:
                case Faults1FlagID.xProtFlagChrgOvercurrentSys:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.CorvusESSTypes.Faults2FlagID myFaults2FlagID )
        {
            switch ( myFaults2FlagID )
            {
                case Faults2FlagID.AlarmDriveReadySystem:
                case Faults2FlagID.AlarmHVILSystemHVCabinet:
                case Faults2FlagID.AlarmFireDetectionBatterySystem:
                case Faults2FlagID.AlarmExtractorFanBatterySystem:
                case Faults2FlagID.AlarmHighAmbientTemperature:
                case Faults2FlagID.AlarmStringServiceSwitchSystem:
                case Faults2FlagID.AlarmStringContactorFaultSystem:
                case Faults2FlagID.AlarmStringHVILConnectorSystem:
                case Faults2FlagID.AlarmChargeCurrentDeviation:
                case Faults2FlagID.xCanRxMonitorAlarm:
                case Faults2FlagID.WarningCO2HighLimitBatteryRoom:
                case Faults2FlagID.WarningHighCellVoltageSystem:
                case Faults2FlagID.WarningLowCellTemperatureSystem:
                case Faults2FlagID.AlarmMissingCurrentSensorSystem:
                case Faults2FlagID.GasAlarmBatteryRoom:
                case Faults2FlagID.AlarmCellOverheat:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.CorvusESSTypes.Faults2FlagID myFaults2FlagID )
        {
            switch ( myFaults2FlagID )
            {
                case Faults2FlagID.AlarmDriveReadySystem:
                case Faults2FlagID.AlarmHVILSystemHVCabinet:
                case Faults2FlagID.AlarmFireDetectionBatterySystem:
                case Faults2FlagID.AlarmExtractorFanBatterySystem:
                case Faults2FlagID.AlarmHighAmbientTemperature:
                case Faults2FlagID.AlarmStringServiceSwitchSystem:
                case Faults2FlagID.AlarmStringContactorFaultSystem:
                case Faults2FlagID.AlarmStringHVILConnectorSystem:
                case Faults2FlagID.AlarmChargeCurrentDeviation:
                case Faults2FlagID.xCanRxMonitorAlarm:
                case Faults2FlagID.WarningCO2HighLimitBatteryRoom:
                case Faults2FlagID.WarningHighCellVoltageSystem:
                case Faults2FlagID.WarningLowCellTemperatureSystem:
                case Faults2FlagID.AlarmMissingCurrentSensorSystem:
                case Faults2FlagID.GasAlarmBatteryRoom:
                case Faults2FlagID.AlarmCellOverheat:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.CorvusESSTypes.Faults3FlagID myFaults3FlagID )
        {
            switch ( myFaults3FlagID )
            {
                case Faults3FlagID.AlarmModbusCommunicationLostWithIOUnitSystem:
                case Faults3FlagID.LocalControlBatterySystemActivated:
                case Faults3FlagID.WarningAllStringsNotActiveReasonUnbalancedVoltages:
                case Faults3FlagID.WarningAllStringsNotConnected:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.CorvusESSTypes.Faults3FlagID myFaults3FlagID )
        {
            switch ( myFaults3FlagID )
            {
                case Faults3FlagID.AlarmModbusCommunicationLostWithIOUnitSystem:
                case Faults3FlagID.LocalControlBatterySystemActivated:
                case Faults3FlagID.WarningAllStringsNotActiveReasonUnbalancedVoltages:
                case Faults3FlagID.WarningAllStringsNotConnected:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.CorvusESSTypes.StringStatus myStringStatus )
        {
            switch ( myStringStatus )
            {
                case StringStatus.Inactive:
                case StringStatus.Active:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.CorvusESSTypes.StringStatus myStringStatus )
        {
            switch ( myStringStatus )
            {
                case StringStatus.Inactive:
                case StringStatus.Active:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.CorvusESSTypes.Gen4FaultsFlagID myGen4FaultsFlagID )
        {
            switch ( myGen4FaultsFlagID )
            {
                case Gen4FaultsFlagID.SEOverVoltageFault:
                case Gen4FaultsFlagID.SEUnderVoltageFault:
                case Gen4FaultsFlagID.CellOverTemperatureFault:
                case Gen4FaultsFlagID.EstopActiveFault:
                case Gen4FaultsFlagID.StringSafetyShutdownFault:
                case Gen4FaultsFlagID.StringGroundFault:
                case Gen4FaultsFlagID.StringContactorMalfunctionFault:
                case Gen4FaultsFlagID.StringLowTemperatureOvercurrentFault:
                case Gen4FaultsFlagID.StringHighVoltageInterlockOpen:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.CorvusESSTypes.Gen4FaultsFlagID myGen4FaultsFlagID )
        {
            switch ( myGen4FaultsFlagID )
            {
                case Gen4FaultsFlagID.SEOverVoltageFault:
                case Gen4FaultsFlagID.SEUnderVoltageFault:
                case Gen4FaultsFlagID.CellOverTemperatureFault:
                case Gen4FaultsFlagID.EstopActiveFault:
                case Gen4FaultsFlagID.StringSafetyShutdownFault:
                case Gen4FaultsFlagID.StringGroundFault:
                case Gen4FaultsFlagID.StringContactorMalfunctionFault:
                case Gen4FaultsFlagID.StringLowTemperatureOvercurrentFault:
                case Gen4FaultsFlagID.StringHighVoltageInterlockOpen:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.CorvusESSTypes.Gen4StringFaultsFlagID myGen4StringFaultsFlagID )
        {
            switch ( myGen4StringFaultsFlagID )
            {
                case Gen4StringFaultsFlagID.SEOverVoltageFault:
                case Gen4StringFaultsFlagID.SEUnderVoltageFault:
                case Gen4StringFaultsFlagID.CellOverTemperatureFault:
                case Gen4StringFaultsFlagID.EstopActiveFault:
                case Gen4StringFaultsFlagID.StringSafetyShutdownFault:
                case Gen4StringFaultsFlagID.StringGroundFault:
                case Gen4StringFaultsFlagID.StringContactorMalfunctionFault:
                case Gen4StringFaultsFlagID.StringLowTemperatureOvercurrentFault:
                case Gen4StringFaultsFlagID.StringHighVoltageInterlockOpen:
                case Gen4StringFaultsFlagID.PowerPathOverTemperatureFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.CorvusESSTypes.Gen4StringFaultsFlagID myGen4StringFaultsFlagID )
        {
            switch ( myGen4StringFaultsFlagID )
            {
                case Gen4StringFaultsFlagID.SEOverVoltageFault:
                case Gen4StringFaultsFlagID.SEUnderVoltageFault:
                case Gen4StringFaultsFlagID.CellOverTemperatureFault:
                case Gen4StringFaultsFlagID.EstopActiveFault:
                case Gen4StringFaultsFlagID.StringSafetyShutdownFault:
                case Gen4StringFaultsFlagID.StringGroundFault:
                case Gen4StringFaultsFlagID.StringContactorMalfunctionFault:
                case Gen4StringFaultsFlagID.StringLowTemperatureOvercurrentFault:
                case Gen4StringFaultsFlagID.StringHighVoltageInterlockOpen:
                case Gen4StringFaultsFlagID.PowerPathOverTemperatureFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.CorvusESSTypes.Gen4WarningsFlagID myGen4WarningsFlagID )
        {
            switch ( myGen4WarningsFlagID )
            {
                case Gen4WarningsFlagID.SEOverVoltageWarning:
                case Gen4WarningsFlagID.SEUnderVoltageWarning:
                case Gen4WarningsFlagID.CellOverTemperatureWarning:
                case Gen4WarningsFlagID.InternalCommsWarning:
                case Gen4WarningsFlagID.OverCurrentWarning:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.CorvusESSTypes.Gen4WarningsFlagID myGen4WarningsFlagID )
        {
            switch ( myGen4WarningsFlagID )
            {
                case Gen4WarningsFlagID.SEOverVoltageWarning:
                case Gen4WarningsFlagID.SEUnderVoltageWarning:
                case Gen4WarningsFlagID.CellOverTemperatureWarning:
                case Gen4WarningsFlagID.InternalCommsWarning:
                case Gen4WarningsFlagID.OverCurrentWarning:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.CorvusESSTypes.Gen4StringWarningsFlagID myGen4StringWarningsFlagID )
        {
            switch ( myGen4StringWarningsFlagID )
            {
                case Gen4StringWarningsFlagID.SEOverVoltageWarning:
                case Gen4StringWarningsFlagID.SEUnderVoltageWarning:
                case Gen4StringWarningsFlagID.CellOverTemperatureWarning:
                case Gen4StringWarningsFlagID.InternalCommsWarning:
                case Gen4StringWarningsFlagID.OverCurrentWarning:
                case Gen4StringWarningsFlagID.PowerPathOverTemperatureWarning:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.CorvusESSTypes.Gen4StringWarningsFlagID myGen4StringWarningsFlagID )
        {
            switch ( myGen4StringWarningsFlagID )
            {
                case Gen4StringWarningsFlagID.SEOverVoltageWarning:
                case Gen4StringWarningsFlagID.SEUnderVoltageWarning:
                case Gen4StringWarningsFlagID.CellOverTemperatureWarning:
                case Gen4StringWarningsFlagID.InternalCommsWarning:
                case Gen4StringWarningsFlagID.OverCurrentWarning:
                case Gen4StringWarningsFlagID.PowerPathOverTemperatureWarning:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.CorvusESSTypes.StringRedundancyStatusFlagID myStringRedundancyStatusFlagID )
        {
            switch ( myStringRedundancyStatusFlagID )
            {
                case StringRedundancyStatusFlagID.LossOfRedundancyAtString:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.CorvusESSTypes.StringRedundancyStatusFlagID myStringRedundancyStatusFlagID )
        {
            switch ( myStringRedundancyStatusFlagID )
            {
                case StringRedundancyStatusFlagID.LossOfRedundancyAtString:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.CorvusESSTypes.Gen4StringStatusFlagID myGen4StringStatusFlagID )
        {
            switch ( myGen4StringStatusFlagID )
            {
                case Gen4StringStatusFlagID.Fault:
                case Gen4StringStatusFlagID.Warning:
                case Gen4StringStatusFlagID.Connected:
                case Gen4StringStatusFlagID.Connecting:
                case Gen4StringStatusFlagID.ServiceRequired:
                case Gen4StringStatusFlagID.CellBalancingStatus:
                case Gen4StringStatusFlagID.CellsOutOfBalance:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.CorvusESSTypes.Gen4StringStatusFlagID myGen4StringStatusFlagID )
        {
            switch ( myGen4StringStatusFlagID )
            {
                case Gen4StringStatusFlagID.Fault:
                case Gen4StringStatusFlagID.Warning:
                case Gen4StringStatusFlagID.Connected:
                case Gen4StringStatusFlagID.Connecting:
                case Gen4StringStatusFlagID.ServiceRequired:
                case Gen4StringStatusFlagID.CellBalancingStatus:
                case Gen4StringStatusFlagID.CellsOutOfBalance:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.CorvusESSTypes.StringPreChargeStatusFlagID myStringPreChargeStatusFlagID )
        {
            switch ( myStringPreChargeStatusFlagID )
            {
                case StringPreChargeStatusFlagID.NoData:
                case StringPreChargeStatusFlagID.Ready:
                case StringPreChargeStatusFlagID.PreCharging:
                case StringPreChargeStatusFlagID.Finished:
                case StringPreChargeStatusFlagID.TimedoutRetryReady:
                case StringPreChargeStatusFlagID.TimedoutOverEnergyLimitTriggered:
                case StringPreChargeStatusFlagID.OverTemperatureCoolingDown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.CorvusESSTypes.StringPreChargeStatusFlagID myStringPreChargeStatusFlagID )
        {
            switch ( myStringPreChargeStatusFlagID )
            {
                case StringPreChargeStatusFlagID.NoData:
                case StringPreChargeStatusFlagID.Ready:
                case StringPreChargeStatusFlagID.PreCharging:
                case StringPreChargeStatusFlagID.Finished:
                case StringPreChargeStatusFlagID.TimedoutRetryReady:
                case StringPreChargeStatusFlagID.TimedoutOverEnergyLimitTriggered:
                case StringPreChargeStatusFlagID.OverTemperatureCoolingDown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.CorvusESSTypes.PackControllerStatusFlagID myPackControllerStatusFlagID )
        {
            switch ( myPackControllerStatusFlagID )
            {
                case PackControllerStatusFlagID.PackControllerRedundancyLost:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.CorvusESSTypes.PackControllerStatusFlagID myPackControllerStatusFlagID )
        {
            switch ( myPackControllerStatusFlagID )
            {
                case PackControllerStatusFlagID.PackControllerRedundancyLost:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.CorvusESSTypes.StackAlarmStatusFlagID myStackAlarmStatusFlagID )
        {
            switch ( myStackAlarmStatusFlagID )
            {
                case StackAlarmStatusFlagID.PotentialCoolingLeakDetected:
                case StackAlarmStatusFlagID.InletTemperatureHigh:
                case StackAlarmStatusFlagID.OutletTemperatureHigh:
                case StackAlarmStatusFlagID.CoolantSensorFailure:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.CorvusESSTypes.StackAlarmStatusFlagID myStackAlarmStatusFlagID )
        {
            switch ( myStackAlarmStatusFlagID )
            {
                case StackAlarmStatusFlagID.PotentialCoolingLeakDetected:
                case StackAlarmStatusFlagID.InletTemperatureHigh:
                case StackAlarmStatusFlagID.OutletTemperatureHigh:
                case StackAlarmStatusFlagID.CoolantSensorFailure:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.CorvusESSTypes.ModbusInterfaceVersion myModbusInterfaceVersion )
        {
            switch ( myModbusInterfaceVersion )
            {
                case ModbusInterfaceVersion.Unknown:
                case ModbusInterfaceVersion.Gen1:
                case ModbusInterfaceVersion.Gen4:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.CorvusESSTypes.ModbusInterfaceVersion myModbusInterfaceVersion )
        {
            switch ( myModbusInterfaceVersion )
            {
                case ModbusInterfaceVersion.Unknown:
                case ModbusInterfaceVersion.Gen1:
                case ModbusInterfaceVersion.Gen4:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.CorvusESSTypes.BatterySystemControllerSubSections myBatterySystemControllerSubSections )
        {
            switch ( myBatterySystemControllerSubSections )
            {
                case BatterySystemControllerSubSections.Layout:
                case BatterySystemControllerSubSections.Faults:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.CorvusESSTypes.BatterySystemControllerSubSections myBatterySystemControllerSubSections )
        {
            switch ( myBatterySystemControllerSubSections )
            {
                case BatterySystemControllerSubSections.Layout:
                case BatterySystemControllerSubSections.Faults:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.CorvusESSTypes.BatteryStringSubSections myBatteryStringSubSections )
        {
            switch ( myBatteryStringSubSections )
            {
                case BatteryStringSubSections.Layout:
                case BatteryStringSubSections.Faults:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.CorvusESSTypes.BatteryStringSubSections myBatteryStringSubSections )
        {
            switch ( myBatteryStringSubSections )
            {
                case BatteryStringSubSections.Layout:
                case BatteryStringSubSections.Faults:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.CorvusESSTypes.BatteryStackSubSections myBatteryStackSubSections )
        {
            switch ( myBatteryStackSubSections )
            {
                case BatteryStackSubSections.Binding:
                case BatteryStackSubSections.Layout:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.CorvusESSTypes.BatteryStackSubSections myBatteryStackSubSections )
        {
            switch ( myBatteryStackSubSections )
            {
                case BatteryStackSubSections.Binding:
                case BatteryStackSubSections.Layout:
                    return true;
                default:
                    return false;
            }
        }

    }

    // Enums

    public enum Faults1FlagID : uint
    {
        [Description("Maint Charge Warning")]
        MaintChargeWarning = 0,
        [Description("x Red Flag Low Voltage Sys")]
        xRedFlagLowVoltageSys = 1,
        [Description("x Red Flag High Temp Sys")]
        xRedFlagHighTempSys = 2,
        [Description("x Red Flag High Current Sys")]
        xRedFlagHighCurrentSys = 3,
        [Description("Warning Door Switch HV Cabinet")]
        WarningDoorSwitchHVCabinet = 4,
        [Description("Warning Door Switch BatterySpace")]
        WarningDoorSwitchBatterySpace = 5,
        [Description("Alarm Ground Fault System")]
        AlarmGroundFaultSystem = 6,
        [Description("Alarm Emergency Stop Activated")]
        AlarmEmergencyStopActivated = 7,
        [Description("x String Current Deviation")]
        xStringCurrentDeviation = 8,
        [Description("x Prot Flag Undervoltage Sys")]
        xProtFlagUndervoltageSys = 9,
        [Description("x Prot Flag Overvoltage Sys")]
        xProtFlagOvervoltageSys = 10,
        [Description("x Prot Flag Overheat Sys")]
        xProtFlagOverheatSys = 11,
        [Description("x Prot Flag No Comm Sys")]
        xProtFlagNoCommSys = 12,
        [Description("x Prot Flag HVIL Sys")]
        xProtFlagHVILSys = 13,
        [Description("x Prot Flag Dischrg Overcurrent Sys")]
        xProtFlagDischrgOvercurrentSys = 14,
        [Description("x Prot Flag Chrg Overcurrent Sys")]
        xProtFlagChrgOvercurrentSys = 15,
    };

    public static class Faults1FlagIDExtensions
    {
        public static string ToString(this Faults1FlagID entry)
        {
            switch (entry)
            {
                case Faults1FlagID.MaintChargeWarning:
                    return "Maint Charge Warning";
                case Faults1FlagID.xRedFlagLowVoltageSys:
                    return "x Red Flag Low Voltage Sys";
                case Faults1FlagID.xRedFlagHighTempSys:
                    return "x Red Flag High Temp Sys";
                case Faults1FlagID.xRedFlagHighCurrentSys:
                    return "x Red Flag High Current Sys";
                case Faults1FlagID.WarningDoorSwitchHVCabinet:
                    return "Warning Door Switch HV Cabinet";
                case Faults1FlagID.WarningDoorSwitchBatterySpace:
                    return "Warning Door Switch BatterySpace";
                case Faults1FlagID.AlarmGroundFaultSystem:
                    return "Alarm Ground Fault System";
                case Faults1FlagID.AlarmEmergencyStopActivated:
                    return "Alarm Emergency Stop Activated";
                case Faults1FlagID.xStringCurrentDeviation:
                    return "x String Current Deviation";
                case Faults1FlagID.xProtFlagUndervoltageSys:
                    return "x Prot Flag Undervoltage Sys";
                case Faults1FlagID.xProtFlagOvervoltageSys:
                    return "x Prot Flag Overvoltage Sys";
                case Faults1FlagID.xProtFlagOverheatSys:
                    return "x Prot Flag Overheat Sys";
                case Faults1FlagID.xProtFlagNoCommSys:
                    return "x Prot Flag No Comm Sys";
                case Faults1FlagID.xProtFlagHVILSys:
                    return "x Prot Flag HVIL Sys";
                case Faults1FlagID.xProtFlagDischrgOvercurrentSys:
                    return "x Prot Flag Dischrg Overcurrent Sys";
                case Faults1FlagID.xProtFlagChrgOvercurrentSys:
                    return "x Prot Flag Chrg Overcurrent Sys";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum Faults2FlagID : uint
    {
        [Description("Alarm Drive Ready System")]
        AlarmDriveReadySystem = 0,
        [Description("Alarm HVIL System HV Cabinet")]
        AlarmHVILSystemHVCabinet = 1,
        [Description("Alarm Fire Detection Battery System")]
        AlarmFireDetectionBatterySystem = 2,
        [Description("Alarm Extractor Fan Battery System")]
        AlarmExtractorFanBatterySystem = 3,
        [Description("Alarm High Ambient Temperature")]
        AlarmHighAmbientTemperature = 4,
        [Description("Alarm String Service SwitchSystem")]
        AlarmStringServiceSwitchSystem = 5,
        [Description("Alarm String Contactor Fault System")]
        AlarmStringContactorFaultSystem = 6,
        [Description("Alarm String HVIL Connector System")]
        AlarmStringHVILConnectorSystem = 7,
        [Description("Alarm Charge Current Deviation")]
        AlarmChargeCurrentDeviation = 8,
        [Description("x Can Rx Monitor Alarm")]
        xCanRxMonitorAlarm = 9,
        [Description("Warning CO2 High Limit Battery Room")]
        WarningCO2HighLimitBatteryRoom = 10,
        [Description("Warning High Cell Voltage System")]
        WarningHighCellVoltageSystem = 11,
        [Description("Warning Low Cell Temperature System")]
        WarningLowCellTemperatureSystem = 12,
        [Description("Alarm Missing Current Sensor System")]
        AlarmMissingCurrentSensorSystem = 13,
        [Description("Gas Alarm Battery Room")]
        GasAlarmBatteryRoom = 14,
        [Description("Alarm Cell Overheat")]
        AlarmCellOverheat = 15,
    };

    public static class Faults2FlagIDExtensions
    {
        public static string ToString(this Faults2FlagID entry)
        {
            switch (entry)
            {
                case Faults2FlagID.AlarmDriveReadySystem:
                    return "Alarm Drive Ready System";
                case Faults2FlagID.AlarmHVILSystemHVCabinet:
                    return "Alarm HVIL System HV Cabinet";
                case Faults2FlagID.AlarmFireDetectionBatterySystem:
                    return "Alarm Fire Detection Battery System";
                case Faults2FlagID.AlarmExtractorFanBatterySystem:
                    return "Alarm Extractor Fan Battery System";
                case Faults2FlagID.AlarmHighAmbientTemperature:
                    return "Alarm High Ambient Temperature";
                case Faults2FlagID.AlarmStringServiceSwitchSystem:
                    return "Alarm String Service SwitchSystem";
                case Faults2FlagID.AlarmStringContactorFaultSystem:
                    return "Alarm String Contactor Fault System";
                case Faults2FlagID.AlarmStringHVILConnectorSystem:
                    return "Alarm String HVIL Connector System";
                case Faults2FlagID.AlarmChargeCurrentDeviation:
                    return "Alarm Charge Current Deviation";
                case Faults2FlagID.xCanRxMonitorAlarm:
                    return "x Can Rx Monitor Alarm";
                case Faults2FlagID.WarningCO2HighLimitBatteryRoom:
                    return "Warning CO2 High Limit Battery Room";
                case Faults2FlagID.WarningHighCellVoltageSystem:
                    return "Warning High Cell Voltage System";
                case Faults2FlagID.WarningLowCellTemperatureSystem:
                    return "Warning Low Cell Temperature System";
                case Faults2FlagID.AlarmMissingCurrentSensorSystem:
                    return "Alarm Missing Current Sensor System";
                case Faults2FlagID.GasAlarmBatteryRoom:
                    return "Gas Alarm Battery Room";
                case Faults2FlagID.AlarmCellOverheat:
                    return "Alarm Cell Overheat";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum Faults3FlagID : uint
    {
        [Description("Alarm Modbus Communication Lost With IO Unit System")]
        AlarmModbusCommunicationLostWithIOUnitSystem = 0,
        [Description("Local Control Battery System Activated")]
        LocalControlBatterySystemActivated = 1,
        [Description("Warning All Strings Not Active Reason Unbalanced Voltages")]
        WarningAllStringsNotActiveReasonUnbalancedVoltages = 2,
        [Description("Warning All Strings Not Connected")]
        WarningAllStringsNotConnected = 3,
    };

    public static class Faults3FlagIDExtensions
    {
        public static string ToString(this Faults3FlagID entry)
        {
            switch (entry)
            {
                case Faults3FlagID.AlarmModbusCommunicationLostWithIOUnitSystem:
                    return "Alarm Modbus Communication Lost With IO Unit System";
                case Faults3FlagID.LocalControlBatterySystemActivated:
                    return "Local Control Battery System Activated";
                case Faults3FlagID.WarningAllStringsNotActiveReasonUnbalancedVoltages:
                    return "Warning All Strings Not Active Reason Unbalanced Voltages";
                case Faults3FlagID.WarningAllStringsNotConnected:
                    return "Warning All Strings Not Connected";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum StringStatus : uint
    {
        [Description("Inactive")]
        Inactive = 0,
        [Description("Active")]
        Active = 1,
    };

    public static class StringStatusExtensions
    {
        public static string ToString(this StringStatus entry)
        {
            switch (entry)
            {
                case StringStatus.Inactive:
                    return "Inactive";
                case StringStatus.Active:
                    return "Active";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // These fault flags are defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev F)" Section 3.8 (Array Alarms Register Group).
    // These apply at the Array/String Group Level. Most (but not all) of these flags are identical in name, value, and meaning
    // compared to the Gen4 String Faults Flag ID, except aggregated over all Strings belonging to this Array.
    public enum Gen4FaultsFlagID : uint
    {
        [Description("SE Over Voltage Fault")]
        // 0x0
        SEOverVoltageFault = 0,
        [Description("SE Under Voltage Fault")]
        // 0x1
        SEUnderVoltageFault = 1,
        [Description("Cell Over Temperature Fault")]
        // 0x2
        CellOverTemperatureFault = 2,
        [Description("E-stop Active Fault")]
        // 0x4
        EstopActiveFault = 4,
        [Description("String Safety Shutdown Fault")]
        // 0x5
        StringSafetyShutdownFault = 5,
        [Description("String Ground Fault")]
        // 0x6
        StringGroundFault = 6,
        [Description("String Contactor Malfunction Fault")]
        // 0x7
        StringContactorMalfunctionFault = 7,
        [Description("String Low Temperature Overcurrent Fault")]
        // 0x8
        StringLowTemperatureOvercurrentFault = 8,
        [Description("String High Voltage Interlock Open")]
        // 0x9
        StringHighVoltageInterlockOpen = 9,
    };

    public static class Gen4FaultsFlagIDExtensions
    {
        public static string ToString(this Gen4FaultsFlagID entry)
        {
            switch (entry)
            {
                case Gen4FaultsFlagID.SEOverVoltageFault:
                    return "SE Over Voltage Fault";
                case Gen4FaultsFlagID.SEUnderVoltageFault:
                    return "SE Under Voltage Fault";
                case Gen4FaultsFlagID.CellOverTemperatureFault:
                    return "Cell Over Temperature Fault";
                case Gen4FaultsFlagID.EstopActiveFault:
                    return "E-stop Active Fault";
                case Gen4FaultsFlagID.StringSafetyShutdownFault:
                    return "String Safety Shutdown Fault";
                case Gen4FaultsFlagID.StringGroundFault:
                    return "String Ground Fault";
                case Gen4FaultsFlagID.StringContactorMalfunctionFault:
                    return "String Contactor Malfunction Fault";
                case Gen4FaultsFlagID.StringLowTemperatureOvercurrentFault:
                    return "String Low Temperature Overcurrent Fault";
                case Gen4FaultsFlagID.StringHighVoltageInterlockOpen:
                    return "String High Voltage Interlock Open";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // These fault flags are defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev A)" Section 2.8.1 (Alarm Details Register).
    public enum Gen4StringFaultsFlagID : uint
    {
        [Description("SE Over Voltage Fault")]
        // 0x0
        SEOverVoltageFault = 0,
        [Description("SE Under Voltage Fault")]
        // 0x1
        SEUnderVoltageFault = 1,
        [Description("Cell Over Temperature Fault")]
        // 0x2
        CellOverTemperatureFault = 2,
        [Description("E-stop Active Fault")]
        // 0x4
        EstopActiveFault = 4,
        [Description("String Safety Shutdown Fault")]
        // 0x5
        StringSafetyShutdownFault = 5,
        [Description("String Ground Fault")]
        // 0x6
        StringGroundFault = 6,
        [Description("String Contactor Malfunction Fault")]
        // 0x7
        StringContactorMalfunctionFault = 7,
        [Description("String Low Temperature Overcurrent Fault")]
        // 0x8
        StringLowTemperatureOvercurrentFault = 8,
        [Description("String High Voltage Interlock Open")]
        // 0x9
        StringHighVoltageInterlockOpen = 9,
        [Description("Power Path Over Temperature Fault")]
        // 0xb
        PowerPathOverTemperatureFault = 11,
    };

    public static class Gen4StringFaultsFlagIDExtensions
    {
        public static string ToString(this Gen4StringFaultsFlagID entry)
        {
            switch (entry)
            {
                case Gen4StringFaultsFlagID.SEOverVoltageFault:
                    return "SE Over Voltage Fault";
                case Gen4StringFaultsFlagID.SEUnderVoltageFault:
                    return "SE Under Voltage Fault";
                case Gen4StringFaultsFlagID.CellOverTemperatureFault:
                    return "Cell Over Temperature Fault";
                case Gen4StringFaultsFlagID.EstopActiveFault:
                    return "E-stop Active Fault";
                case Gen4StringFaultsFlagID.StringSafetyShutdownFault:
                    return "String Safety Shutdown Fault";
                case Gen4StringFaultsFlagID.StringGroundFault:
                    return "String Ground Fault";
                case Gen4StringFaultsFlagID.StringContactorMalfunctionFault:
                    return "String Contactor Malfunction Fault";
                case Gen4StringFaultsFlagID.StringLowTemperatureOvercurrentFault:
                    return "String Low Temperature Overcurrent Fault";
                case Gen4StringFaultsFlagID.StringHighVoltageInterlockOpen:
                    return "String High Voltage Interlock Open";
                case Gen4StringFaultsFlagID.PowerPathOverTemperatureFault:
                    return "Power Path Over Temperature Fault";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // These warning flags are defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev F)" Section 3.8 (Array Alarms Register Group).
    // These apply at the Array/String Group Level. Most (but not all) of these flags are identical in name, value, and meaning
    // compared to the Gen4 String Warnings Flag ID, except aggregated over all Strings belonging to this Array.
    public enum Gen4WarningsFlagID : uint
    {
        [Description("SE Over Voltage Warning")]
        // 0x0
        SEOverVoltageWarning = 0,
        [Description("SE Under Voltage Warning")]
        // 0x1
        SEUnderVoltageWarning = 1,
        [Description("Cell Over Temperature Warning")]
        // 0x2
        CellOverTemperatureWarning = 2,
        [Description("Internal Comms Warning")]
        // 0x3
        InternalCommsWarning = 3,
        [Description("Over Current Warning")]
        // 0x4
        OverCurrentWarning = 4,
    };

    public static class Gen4WarningsFlagIDExtensions
    {
        public static string ToString(this Gen4WarningsFlagID entry)
        {
            switch (entry)
            {
                case Gen4WarningsFlagID.SEOverVoltageWarning:
                    return "SE Over Voltage Warning";
                case Gen4WarningsFlagID.SEUnderVoltageWarning:
                    return "SE Under Voltage Warning";
                case Gen4WarningsFlagID.CellOverTemperatureWarning:
                    return "Cell Over Temperature Warning";
                case Gen4WarningsFlagID.InternalCommsWarning:
                    return "Internal Comms Warning";
                case Gen4WarningsFlagID.OverCurrentWarning:
                    return "Over Current Warning";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // These warning flags are defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev A)" Section 2.8.1 (Alarm Details Register).
    public enum Gen4StringWarningsFlagID : uint
    {
        [Description("SE Over Voltage Warning")]
        // 0x0
        SEOverVoltageWarning = 0,
        [Description("SE Under Voltage Warning")]
        // 0x1
        SEUnderVoltageWarning = 1,
        [Description("Cell Over Temperature Warning")]
        // 0x2
        CellOverTemperatureWarning = 2,
        [Description("Internal Comms Warning")]
        // 0x3
        InternalCommsWarning = 3,
        [Description("Over Current Warning")]
        // 0x4
        OverCurrentWarning = 4,
        [Description("Power Path Over Temperature Warning")]
        // 0x6
        PowerPathOverTemperatureWarning = 6,
    };

    public static class Gen4StringWarningsFlagIDExtensions
    {
        public static string ToString(this Gen4StringWarningsFlagID entry)
        {
            switch (entry)
            {
                case Gen4StringWarningsFlagID.SEOverVoltageWarning:
                    return "SE Over Voltage Warning";
                case Gen4StringWarningsFlagID.SEUnderVoltageWarning:
                    return "SE Under Voltage Warning";
                case Gen4StringWarningsFlagID.CellOverTemperatureWarning:
                    return "Cell Over Temperature Warning";
                case Gen4StringWarningsFlagID.InternalCommsWarning:
                    return "Internal Comms Warning";
                case Gen4StringWarningsFlagID.OverCurrentWarning:
                    return "Over Current Warning";
                case Gen4StringWarningsFlagID.PowerPathOverTemperatureWarning:
                    return "Power Path Over Temperature Warning";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum StringRedundancyStatusFlagID : uint
    {
        [Description("Loss Of Redundancy At String")]
        LossOfRedundancyAtString = 0,
    };

    public static class StringRedundancyStatusFlagIDExtensions
    {
        public static string ToString(this StringRedundancyStatusFlagID entry)
        {
            switch (entry)
            {
                case StringRedundancyStatusFlagID.LossOfRedundancyAtString:
                    return "Loss Of Redundancy At String";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Byte 1 (0:7) is String Pre-charge status flag, defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev D)" Section 3.5.1 (Strings Detailed Status).
    public enum Gen4StringStatusFlagID : uint
    {
        [Description("Fault")]
        // 0x0
        Fault = 0,
        [Description("Warning")]
        // 0x1
        Warning = 1,
        [Description("Connected")]
        // 0x2
        Connected = 2,
        [Description("Connecting")]
        // 0x3
        Connecting = 3,
        [Description("Service Required")]
        // 0x4
        ServiceRequired = 4,
        [Description("Cell Balancing Status")]
        // 0x5
        CellBalancingStatus = 5,
        [Description("Cells Out Of Balance")]
        // 0x6
        CellsOutOfBalance = 6,
    };

    public static class Gen4StringStatusFlagIDExtensions
    {
        public static string ToString(this Gen4StringStatusFlagID entry)
        {
            switch (entry)
            {
                case Gen4StringStatusFlagID.Fault:
                    return "Fault";
                case Gen4StringStatusFlagID.Warning:
                    return "Warning";
                case Gen4StringStatusFlagID.Connected:
                    return "Connected";
                case Gen4StringStatusFlagID.Connecting:
                    return "Connecting";
                case Gen4StringStatusFlagID.ServiceRequired:
                    return "Service Required";
                case Gen4StringStatusFlagID.CellBalancingStatus:
                    return "Cell Balancing Status";
                case Gen4StringStatusFlagID.CellsOutOfBalance:
                    return "Cells Out Of Balance";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum StringPreChargeStatusFlagID : uint
    {
        [Description("No Data")]
        // 0x0
        NoData = 0,
        [Description("Ready")]
        // 0x1
        Ready = 1,
        [Description("Pre-Charging")]
        // 0x2
        PreCharging = 2,
        [Description("Finished")]
        // 0x3
        Finished = 3,
        [Description("Timed-out Retry Ready")]
        // 0x4
        TimedoutRetryReady = 4,
        [Description("Timed-out Over Energy Limit Triggered")]
        // 0x5
        TimedoutOverEnergyLimitTriggered = 5,
        [Description("Over Temperature Cooling Down")]
        // 0x6
        OverTemperatureCoolingDown = 6,
    };

    public static class StringPreChargeStatusFlagIDExtensions
    {
        public static string ToString(this StringPreChargeStatusFlagID entry)
        {
            switch (entry)
            {
                case StringPreChargeStatusFlagID.NoData:
                    return "No Data";
                case StringPreChargeStatusFlagID.Ready:
                    return "Ready";
                case StringPreChargeStatusFlagID.PreCharging:
                    return "Pre-Charging";
                case StringPreChargeStatusFlagID.Finished:
                    return "Finished";
                case StringPreChargeStatusFlagID.TimedoutRetryReady:
                    return "Timed-out Retry Ready";
                case StringPreChargeStatusFlagID.TimedoutOverEnergyLimitTriggered:
                    return "Timed-out Over Energy Limit Triggered";
                case StringPreChargeStatusFlagID.OverTemperatureCoolingDown:
                    return "Over Temperature Cooling Down";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum PackControllerStatusFlagID : uint
    {
        [Description("Pack Controller Redundancy Lost")]
        // 0x0
        PackControllerRedundancyLost = 0,
    };

    public static class PackControllerStatusFlagIDExtensions
    {
        public static string ToString(this PackControllerStatusFlagID entry)
        {
            switch (entry)
            {
                case PackControllerStatusFlagID.PackControllerRedundancyLost:
                    return "Pack Controller Redundancy Lost";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Byte 1 (0:7) is Minimum Coolant Flow, defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev D)" Section 3.10.
    public enum StackAlarmStatusFlagID : uint
    {
        [Description("Potential Cooling Leak Detected")]
        // 0x0
        PotentialCoolingLeakDetected = 0,
        [Description("Inlet Temperature High")]
        // 0x1
        InletTemperatureHigh = 1,
        [Description("Outlet Temperature High")]
        // 0x2
        OutletTemperatureHigh = 2,
        [Description("Coolant Sensor Failure")]
        // 0x3
        CoolantSensorFailure = 3,
    };

    public static class StackAlarmStatusFlagIDExtensions
    {
        public static string ToString(this StackAlarmStatusFlagID entry)
        {
            switch (entry)
            {
                case StackAlarmStatusFlagID.PotentialCoolingLeakDetected:
                    return "Potential Cooling Leak Detected";
                case StackAlarmStatusFlagID.InletTemperatureHigh:
                    return "Inlet Temperature High";
                case StackAlarmStatusFlagID.OutletTemperatureHigh:
                    return "Outlet Temperature High";
                case StackAlarmStatusFlagID.CoolantSensorFailure:
                    return "Coolant Sensor Failure";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ModbusInterfaceVersion : uint
    {
        [Description("Unknown")]
        // 0x0
        Unknown = 0,
        [Description("Gen1")]
        // 0x1
        Gen1 = 1,
        [Description("Gen4")]
        // 0x2
        Gen4 = 2,
    };

    public static class ModbusInterfaceVersionExtensions
    {
        public static string ToString(this ModbusInterfaceVersion entry)
        {
            switch (entry)
            {
                case ModbusInterfaceVersion.Unknown:
                    return "Unknown";
                case ModbusInterfaceVersion.Gen1:
                    return "Gen1";
                case ModbusInterfaceVersion.Gen4:
                    return "Gen4";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum BatterySystemControllerSubSections : uint
    {
        [Description("Layout")]
        // 0x0
        Layout = 0,
        [Description("Faults")]
        Faults = 1,
    };

    public static class BatterySystemControllerSubSectionsExtensions
    {
        public static string ToString(this BatterySystemControllerSubSections entry)
        {
            switch (entry)
            {
                case BatterySystemControllerSubSections.Layout:
                    return "Layout";
                case BatterySystemControllerSubSections.Faults:
                    return "Faults";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum BatteryStringSubSections : uint
    {
        [Description("Layout")]
        // 0x0
        Layout = 0,
        [Description("Faults")]
        Faults = 1,
    };

    public static class BatteryStringSubSectionsExtensions
    {
        public static string ToString(this BatteryStringSubSections entry)
        {
            switch (entry)
            {
                case BatteryStringSubSections.Layout:
                    return "Layout";
                case BatteryStringSubSections.Faults:
                    return "Faults";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum BatteryStackSubSections : uint
    {
        [Description("Binding")]
        // 0x0
        Binding = 0,
        [Description("Layout")]
        Layout = 1,
    };

    public static class BatteryStackSubSectionsExtensions
    {
        public static string ToString(this BatteryStackSubSections entry)
        {
            switch (entry)
            {
                case BatteryStackSubSections.Binding:
                    return "Binding";
                case BatteryStackSubSections.Layout:
                    return "Layout";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }


    //////////////////////////////////////////////////////////////////////////
    // NUMERIC VALUE, BIPOLAR
    //////////////////////////////////////////////////////////////////////////
    public class NumericValueBipolar : BaseNumericType
    {
        /* Place-holder type for Modbus registers where the scaling is not known */
        public enum Values : int
        {
        };

        public const double MinimumValue = ( ( (double)-2147483647 * (double)1 ) / (double)1000 ) + 0.0;
        public const double MaximumValue = ( ( (double)2147483647 * (double)1 ) / (double)1000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const int _BaseMinimum = -2147483647;
        private const int _BaseMaximum = 2147483647;
        public const int _DefaultBaseValue = 2147483647;

        private const long _ScaleMultiplier = 1000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public NumericValueBipolar()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public NumericValueBipolar( double initialValue )
        {
            this.Value = initialValue;
        }

        public NumericValueBipolar( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-2147483647 * (double)1 ) / (double)1000 ) + 0.0;

        public override double NominalMaximum => ( ( (double)2147483647 * (double)1 ) / (double)1000 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1000 );

        public override uint BaseWidth => 32;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                int baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (int)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (int)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                int baseValue = (int)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (int)this.BaseValue ) &&
                     ( (int)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            NumericValueBipolar t = obj as NumericValueBipolar;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( NumericValueBipolar t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( NumericValueBipolar myNumericValueBipolar )
        {
            return ( ( _BaseMinimum <= (int)myNumericValueBipolar.BaseValue ) &&
                     ( (int)myNumericValueBipolar.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( NumericValueBipolar myNumericValueBipolar )
        {
            return NumericValueBipolar.IsInRange( myNumericValueBipolar );
        }

        public static implicit operator NumericValueBipolar( Int64 baseValue )
        {
            if ( baseValue > int.MaxValue )
            {
                throw new InvalidCastException( $"NumericValueBipolar instantiated with baseValue ({baseValue}) > int.MaxValue ({int.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"NumericValueBipolar instantiated with baseValue ({baseValue}) < NumericValueBipolar.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new NumericValueBipolar();
                instance.BaseValue = (int)baseValue;
                return instance;
            }
        }

        public static implicit operator NumericValueBipolar( int baseValue )
        {
            var instance = new NumericValueBipolar();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class NumericValueBipolar

    //////////////////////////////////////////////////////////////////////////
    // PERCENTAGE
    //////////////////////////////////////////////////////////////////////////
    public class Percentage : BaseNumericType
    {
        /* Percentage from 0 to 100% with 1% resolution */
        public enum Values : short
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)100 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = 0;
        private const short _BaseMaximum = 100;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Percentage()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Percentage( double initialValue )
        {
            this.Value = initialValue;
        }

        public Percentage( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)100 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " %";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Percentage t = obj as Percentage;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Percentage t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Percentage myPercentage )
        {
            return ( ( _BaseMinimum <= (short)myPercentage.BaseValue ) &&
                     ( (short)myPercentage.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Percentage myPercentage )
        {
            return Percentage.IsInRange( myPercentage );
        }

        public static implicit operator Percentage( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"Percentage instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"Percentage instantiated with baseValue ({baseValue}) < Percentage.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new Percentage();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator Percentage( short baseValue )
        {
            var instance = new Percentage();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Percentage

    //////////////////////////////////////////////////////////////////////////
    // PERCENTAGE, SHORT
    //////////////////////////////////////////////////////////////////////////
    public class PercentageShort : BaseNumericType
    {
        /* Percentage from 0 to 100% with 1% resolution */
        public enum Values : sbyte
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)100 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const sbyte _BaseMinimum = 0;
        private const sbyte _BaseMaximum = 100;
        public const sbyte _DefaultBaseValue = 127;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PercentageShort()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public PercentageShort( double initialValue )
        {
            this.Value = initialValue;
        }

        public PercentageShort( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)100 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " %";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                sbyte baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (sbyte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (sbyte)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                sbyte baseValue = (sbyte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (sbyte)this.BaseValue ) &&
                     ( (sbyte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            PercentageShort t = obj as PercentageShort;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( PercentageShort t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( PercentageShort myPercentageShort )
        {
            return ( ( _BaseMinimum <= (sbyte)myPercentageShort.BaseValue ) &&
                     ( (sbyte)myPercentageShort.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PercentageShort myPercentageShort )
        {
            return PercentageShort.IsInRange( myPercentageShort );
        }

        public static implicit operator PercentageShort( Int64 baseValue )
        {
            if ( baseValue > sbyte.MaxValue )
            {
                throw new InvalidCastException( $"PercentageShort instantiated with baseValue ({baseValue}) > sbyte.MaxValue ({sbyte.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"PercentageShort instantiated with baseValue ({baseValue}) < PercentageShort.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new PercentageShort();
                instance.BaseValue = (sbyte)baseValue;
                return instance;
            }
        }

        public static implicit operator PercentageShort( sbyte baseValue )
        {
            var instance = new PercentageShort();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PercentageShort

    //////////////////////////////////////////////////////////////////////////
    // PERCENTAGE, FINE
    //////////////////////////////////////////////////////////////////////////
    public class PercentageFine : BaseNumericType
    {
        /* Percentage from 0 to 100% with 0.1% resolution */
        public enum Values : short
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10 ) + 0.0;
        public const double MaximumValue = ( ( (double)1000 * (double)1 ) / (double)10 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = 0;
        private const short _BaseMaximum = 1000;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PercentageFine()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public PercentageFine( double initialValue )
        {
            this.Value = initialValue;
        }

        public PercentageFine( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)10 ) + 0.0;

        public override double NominalMaximum => ( ( (double)1000 * (double)1 ) / (double)10 ) + 0.0;

        public override string Units => " %";

        public override double Resolution => ( (double)1 / (double)10 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            PercentageFine t = obj as PercentageFine;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( PercentageFine t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( PercentageFine myPercentageFine )
        {
            return ( ( _BaseMinimum <= (short)myPercentageFine.BaseValue ) &&
                     ( (short)myPercentageFine.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PercentageFine myPercentageFine )
        {
            return PercentageFine.IsInRange( myPercentageFine );
        }

        public static implicit operator PercentageFine( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"PercentageFine instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"PercentageFine instantiated with baseValue ({baseValue}) < PercentageFine.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new PercentageFine();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator PercentageFine( short baseValue )
        {
            var instance = new PercentageFine();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PercentageFine

    //////////////////////////////////////////////////////////////////////////
    // TEMPERATURE
    //////////////////////////////////////////////////////////////////////////
    public class Temperature : BaseNumericType
    {
        /* Temperature from -100 to 154 degC with 0.1 degC resolution */
        public enum Values : short
        {
        };

        public const double MinimumValue = ( ( (double)-1000 * (double)1 ) / (double)10 ) + 0.0;
        public const double MaximumValue = ( ( (double)1540 * (double)1 ) / (double)10 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -1000;
        private const short _BaseMaximum = 1540;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Temperature()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Temperature( double initialValue )
        {
            this.Value = initialValue;
        }

        public Temperature( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-1000 * (double)1 ) / (double)10 ) + 0.0;

        public override double NominalMaximum => ( ( (double)1540 * (double)1 ) / (double)10 ) + 0.0;

        public override string Units => " degC";

        public override double Resolution => ( (double)1 / (double)10 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Temperature t = obj as Temperature;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Temperature t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Temperature myTemperature )
        {
            return ( ( _BaseMinimum <= (short)myTemperature.BaseValue ) &&
                     ( (short)myTemperature.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Temperature myTemperature )
        {
            return Temperature.IsInRange( myTemperature );
        }

        public static implicit operator Temperature( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"Temperature instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"Temperature instantiated with baseValue ({baseValue}) < Temperature.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new Temperature();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator Temperature( short baseValue )
        {
            var instance = new Temperature();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Temperature

    //////////////////////////////////////////////////////////////////////////
    // TEMPERATURE, COARSE
    //////////////////////////////////////////////////////////////////////////
    public class TemperatureCoarse : BaseNumericType
    {
        /* Temperature from -100 to 154 degC with 1 degC resolution */
        public enum Values : short
        {
        };

        public const double MinimumValue = ( ( (double)-100 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)154 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -100;
        private const short _BaseMaximum = 154;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TemperatureCoarse()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public TemperatureCoarse( double initialValue )
        {
            this.Value = initialValue;
        }

        public TemperatureCoarse( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-100 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)154 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " degC";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            TemperatureCoarse t = obj as TemperatureCoarse;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( TemperatureCoarse t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( TemperatureCoarse myTemperatureCoarse )
        {
            return ( ( _BaseMinimum <= (short)myTemperatureCoarse.BaseValue ) &&
                     ( (short)myTemperatureCoarse.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( TemperatureCoarse myTemperatureCoarse )
        {
            return TemperatureCoarse.IsInRange( myTemperatureCoarse );
        }

        public static implicit operator TemperatureCoarse( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"TemperatureCoarse instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"TemperatureCoarse instantiated with baseValue ({baseValue}) < TemperatureCoarse.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new TemperatureCoarse();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator TemperatureCoarse( short baseValue )
        {
            var instance = new TemperatureCoarse();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class TemperatureCoarse

    //////////////////////////////////////////////////////////////////////////
    // VOLTAGE
    //////////////////////////////////////////////////////////////////////////
    public class Voltage : BaseNumericType
    {
        /* Voltage from -32,768 to 32,767 V with 1 V resolution.
The range isn't actually specified by Corvus, we infer it from the range of int16 */
        public enum Values : short
        {
        };

        public const double MinimumValue = ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)32767 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32768;
        private const short _BaseMaximum = 32767;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Voltage()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Voltage( double initialValue )
        {
            this.Value = initialValue;
        }

        public Voltage( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32767 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " V";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Voltage t = obj as Voltage;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Voltage t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Voltage myVoltage )
        {
            return ( ( _BaseMinimum <= (short)myVoltage.BaseValue ) &&
                     ( (short)myVoltage.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Voltage myVoltage )
        {
            return Voltage.IsInRange( myVoltage );
        }

        public static implicit operator Voltage( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"Voltage instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"Voltage instantiated with baseValue ({baseValue}) < Voltage.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new Voltage();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator Voltage( short baseValue )
        {
            var instance = new Voltage();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Voltage

    //////////////////////////////////////////////////////////////////////////
    // VOLTAGE, LOW
    //////////////////////////////////////////////////////////////////////////
    public class VoltageLow : BaseNumericType
    {
        /* Voltage from 0 to 4.55 V with 0.01 V resolution. */
        public enum Values : short
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)100 ) + 0.0;
        public const double MaximumValue = ( ( (double)455 * (double)1 ) / (double)100 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = 0;
        private const short _BaseMaximum = 455;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 100;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public VoltageLow()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public VoltageLow( double initialValue )
        {
            this.Value = initialValue;
        }

        public VoltageLow( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)100 ) + 0.0;

        public override double NominalMaximum => ( ( (double)455 * (double)1 ) / (double)100 ) + 0.0;

        public override string Units => " V";

        public override double Resolution => ( (double)1 / (double)100 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            VoltageLow t = obj as VoltageLow;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( VoltageLow t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( VoltageLow myVoltageLow )
        {
            return ( ( _BaseMinimum <= (short)myVoltageLow.BaseValue ) &&
                     ( (short)myVoltageLow.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( VoltageLow myVoltageLow )
        {
            return VoltageLow.IsInRange( myVoltageLow );
        }

        public static implicit operator VoltageLow( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"VoltageLow instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"VoltageLow instantiated with baseValue ({baseValue}) < VoltageLow.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new VoltageLow();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator VoltageLow( short baseValue )
        {
            var instance = new VoltageLow();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class VoltageLow

    //////////////////////////////////////////////////////////////////////////
    // VOLTAGE, FINE
    //////////////////////////////////////////////////////////////////////////
    public class VoltageFine : BaseNumericType
    {
        /* Voltage from 0 to 65.0 V with 0.001 V resolution. */
        public enum Values : ushort
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1000 ) + 0.0;
        public const double MaximumValue = ( ( (double)65000 * (double)1 ) / (double)1000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65000;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public VoltageFine()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public VoltageFine( double initialValue )
        {
            this.Value = initialValue;
        }

        public VoltageFine( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1000 ) + 0.0;

        public override double NominalMaximum => ( ( (double)65000 * (double)1 ) / (double)1000 ) + 0.0;

        public override string Units => " V";

        public override double Resolution => ( (double)1 / (double)1000 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                ushort baseValue = (ushort)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            VoltageFine t = obj as VoltageFine;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( VoltageFine t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( VoltageFine myVoltageFine )
        {
            return ( ( _BaseMinimum <= (ushort)myVoltageFine.BaseValue ) &&
                     ( (ushort)myVoltageFine.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( VoltageFine myVoltageFine )
        {
            return VoltageFine.IsInRange( myVoltageFine );
        }

        public static implicit operator VoltageFine( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"VoltageFine instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new VoltageFine();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator VoltageFine( ushort baseValue )
        {
            var instance = new VoltageFine();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class VoltageFine

    //////////////////////////////////////////////////////////////////////////
    // POWER
    //////////////////////////////////////////////////////////////////////////
    public class Power : BaseNumericType
    {
        /* Power from -32,768,000 W (-32,768 kW) to 32,767,000 W (32,767 kW) with 1000 W (1 kW) resolution.
Positive is power in to the battery, negative is power out.
The range isn't actually specified by Corvus, we infer it from the range of int16.
Note that Corvus specify this in kW, but we convert to W as is the AVX convention */
        public enum Values : short
        {
        };

        public const double MinimumValue = ( ( (double)-32768 * (double)1000 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)32767 * (double)1000 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32768;
        private const short _BaseMaximum = 32767;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1000;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Power()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Power( double initialValue )
        {
            this.Value = initialValue;
        }

        public Power( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32768 * (double)1000 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32767 * (double)1000 ) / (double)1 ) + 0.0;

        public override string Units => " W";

        public override double Resolution => ( (double)1000 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Power t = obj as Power;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Power t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Power myPower )
        {
            return ( ( _BaseMinimum <= (short)myPower.BaseValue ) &&
                     ( (short)myPower.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Power myPower )
        {
            return Power.IsInRange( myPower );
        }

        public static implicit operator Power( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"Power instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"Power instantiated with baseValue ({baseValue}) < Power.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new Power();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator Power( short baseValue )
        {
            var instance = new Power();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Power

    //////////////////////////////////////////////////////////////////////////
    // POWER, LOW
    //////////////////////////////////////////////////////////////////////////
    public class PowerLow : BaseNumericType
    {
        /* Power from -3,276,800 W (-3,267.8 kW) to 3,276,700 W (3,276.7 kW) with 100 W (0.1 kW) resolution.
Positive is power in to the battery, Negative is power out.
The range isn't actually specified by Corvus, we infer it from the range of int16.
Note that Corvus specify this in kW, but we convert to W as is the AVX convention */
        public enum Values : short
        {
        };

        public const double MinimumValue = ( ( (double)-32768 * (double)100 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)32767 * (double)100 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32768;
        private const short _BaseMaximum = 32767;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 100;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PowerLow()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public PowerLow( double initialValue )
        {
            this.Value = initialValue;
        }

        public PowerLow( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32768 * (double)100 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32767 * (double)100 ) / (double)1 ) + 0.0;

        public override string Units => " W";

        public override double Resolution => ( (double)100 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            PowerLow t = obj as PowerLow;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( PowerLow t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( PowerLow myPowerLow )
        {
            return ( ( _BaseMinimum <= (short)myPowerLow.BaseValue ) &&
                     ( (short)myPowerLow.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PowerLow myPowerLow )
        {
            return PowerLow.IsInRange( myPowerLow );
        }

        public static implicit operator PowerLow( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"PowerLow instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"PowerLow instantiated with baseValue ({baseValue}) < PowerLow.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new PowerLow();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator PowerLow( short baseValue )
        {
            var instance = new PowerLow();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PowerLow

    //////////////////////////////////////////////////////////////////////////
    // CURRENT
    //////////////////////////////////////////////////////////////////////////
    public class Current : BaseNumericType
    {
        /* Current from -32,768 A to 32,767 A with 1 A resolution.
Positive is current in to the battery, negative is current out.
The range isn't actually specified by Corvus, we infer it from the range of int16. */
        public enum Values : short
        {
        };

        public const double MinimumValue = ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)32767 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32768;
        private const short _BaseMaximum = 32767;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Current()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Current( double initialValue )
        {
            this.Value = initialValue;
        }

        public Current( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32767 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " A";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Current t = obj as Current;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Current t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Current myCurrent )
        {
            return ( ( _BaseMinimum <= (short)myCurrent.BaseValue ) &&
                     ( (short)myCurrent.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Current myCurrent )
        {
            return Current.IsInRange( myCurrent );
        }

        public static implicit operator Current( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"Current instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"Current instantiated with baseValue ({baseValue}) < Current.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new Current();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator Current( short baseValue )
        {
            var instance = new Current();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Current

    //////////////////////////////////////////////////////////////////////////
    // ENERGY
    //////////////////////////////////////////////////////////////////////////
    public class Energy : BaseNumericType
    {
        /* Energy from -32,768 kWh to 32,767 kWh with 1 kWh resolution.
The range isn't actually specified by Corvus, we infer it from the range of int16. */
        public enum Values : short
        {
        };

        public const double MinimumValue = ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)32767 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32768;
        private const short _BaseMaximum = 32767;
        public const short _DefaultBaseValue = 32767;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Energy()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Energy( double initialValue )
        {
            this.Value = initialValue;
        }

        public Energy( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32768 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32767 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " kWh";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Energy t = obj as Energy;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Energy t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Energy myEnergy )
        {
            return ( ( _BaseMinimum <= (short)myEnergy.BaseValue ) &&
                     ( (short)myEnergy.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Energy myEnergy )
        {
            return Energy.IsInRange( myEnergy );
        }

        public static implicit operator Energy( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"Energy instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"Energy instantiated with baseValue ({baseValue}) < Energy.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new Energy();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator Energy( short baseValue )
        {
            var instance = new Energy();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Energy

    //////////////////////////////////////////////////////////////////////////
    // TIME, FINE
    //////////////////////////////////////////////////////////////////////////
    public class TimeFine : BaseNumericType
    {
        /* Timestamp in seconds. When used as a Heartbeat, represents the number of seconds
since the last restart of the pack controller module (or the last wrap, every ~55 minutes). */
        public enum Values : ushort
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)20 ) + 0.0;
        public const double MaximumValue = ( ( (double)65535 * (double)1 ) / (double)20 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65535;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 20;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TimeFine()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public TimeFine( double initialValue )
        {
            this.Value = initialValue;
        }

        public TimeFine( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)20 ) + 0.0;

        public override double NominalMaximum => ( ( (double)65535 * (double)1 ) / (double)20 ) + 0.0;

        public override string Units => " s";

        public override double Resolution => ( (double)1 / (double)20 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                ushort baseValue = (ushort)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            TimeFine t = obj as TimeFine;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( TimeFine t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( TimeFine myTimeFine )
        {
            return ( ( _BaseMinimum <= (ushort)myTimeFine.BaseValue ) &&
                     ( (ushort)myTimeFine.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( TimeFine myTimeFine )
        {
            return TimeFine.IsInRange( myTimeFine );
        }

        public static implicit operator TimeFine( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"TimeFine instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new TimeFine();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator TimeFine( ushort baseValue )
        {
            var instance = new TimeFine();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class TimeFine

    //////////////////////////////////////////////////////////////////////////
    // TIME, LONG
    //////////////////////////////////////////////////////////////////////////
    public class TimeLong : BaseNumericType
    {
        /* Timestamp in seconds. When used as a Heartbeat, represents the number of seconds
since the last restart of the pack controller module.
The range isn't actually specified by Corvus, we infer it from the range of uint32. */
        public enum Values : uint
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)4294967295 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const uint _BaseMinimum = 0;
        private const uint _BaseMaximum = 4294967295;
        public const uint _DefaultBaseValue = 4294967295;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TimeLong()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public TimeLong( double initialValue )
        {
            this.Value = initialValue;
        }

        public TimeLong( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)4294967295 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " s";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 32;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                uint baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (uint)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (uint)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                uint baseValue = (uint)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (uint)this.BaseValue ) &&
                     ( (uint)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            TimeLong t = obj as TimeLong;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( TimeLong t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( TimeLong myTimeLong )
        {
            return ( ( _BaseMinimum <= (uint)myTimeLong.BaseValue ) &&
                     ( (uint)myTimeLong.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( TimeLong myTimeLong )
        {
            return TimeLong.IsInRange( myTimeLong );
        }

        public static implicit operator TimeLong( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"TimeLong instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new TimeLong();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator TimeLong( uint baseValue )
        {
            var instance = new TimeLong();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class TimeLong


// Structs

    // GEN1 BATTERY SYSTEM CONTROLLER LAYOUT BINDING

    public class Gen1BatterySystemControllerLayoutBinding
    {
        public HamJet.Types.HJTypes.HoldingRegisterAddress Faults1Offset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Faults2Offset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress Faults3Offset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress MinStateOfChargeConnectedStringsOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress MinStateOfChargeVisibleStringsOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress StateOfHealthOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress AverageConnectedStringVoltageOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TotalPowerOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TotalCurrentOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress MaximumCellTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress MinimumCellTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress AmbientBatteryTemperature1Offset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress AmbientBatteryTemperature2Offset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress AvailableChargeEnergyOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress AvailableDischargeEnergyOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress AvailableChargePowerOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress AvailableDischargePowerOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress NumberConnectedStringsOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress BusVoltageOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress HeartbeatOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            Faults1Offset = 0,
            Faults2Offset,
            Faults3Offset,
            MinStateOfChargeConnectedStringsOffset,
            MinStateOfChargeVisibleStringsOffset,
            StateOfHealthOffset,
            AverageConnectedStringVoltageOffset,
            TotalPowerOffset,
            TotalCurrentOffset,
            MaximumCellTemperatureOffset,
            MinimumCellTemperatureOffset,
            AmbientBatteryTemperature1Offset,
            AmbientBatteryTemperature2Offset,
            AvailableChargeEnergyOffset,
            AvailableDischargeEnergyOffset,
            AvailableChargePowerOffset,
            AvailableDischargePowerOffset,
            NumberConnectedStringsOffset,
            BusVoltageOffset,
            HeartbeatOffset,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            Faults1Offset.PackInto( packer );
            Faults2Offset.PackInto( packer );
            Faults3Offset.PackInto( packer );
            MinStateOfChargeConnectedStringsOffset.PackInto( packer );
            MinStateOfChargeVisibleStringsOffset.PackInto( packer );
            StateOfHealthOffset.PackInto( packer );
            AverageConnectedStringVoltageOffset.PackInto( packer );
            TotalPowerOffset.PackInto( packer );
            TotalCurrentOffset.PackInto( packer );
            MaximumCellTemperatureOffset.PackInto( packer );
            MinimumCellTemperatureOffset.PackInto( packer );
            AmbientBatteryTemperature1Offset.PackInto( packer );
            AmbientBatteryTemperature2Offset.PackInto( packer );
            AvailableChargeEnergyOffset.PackInto( packer );
            AvailableDischargeEnergyOffset.PackInto( packer );
            AvailableChargePowerOffset.PackInto( packer );
            AvailableDischargePowerOffset.PackInto( packer );
            NumberConnectedStringsOffset.PackInto( packer );
            BusVoltageOffset.PackInto( packer );
            HeartbeatOffset.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            Faults1Offset.UnpackFrom( unpacker );
            Faults2Offset.UnpackFrom( unpacker );
            Faults3Offset.UnpackFrom( unpacker );
            MinStateOfChargeConnectedStringsOffset.UnpackFrom( unpacker );
            MinStateOfChargeVisibleStringsOffset.UnpackFrom( unpacker );
            StateOfHealthOffset.UnpackFrom( unpacker );
            AverageConnectedStringVoltageOffset.UnpackFrom( unpacker );
            TotalPowerOffset.UnpackFrom( unpacker );
            TotalCurrentOffset.UnpackFrom( unpacker );
            MaximumCellTemperatureOffset.UnpackFrom( unpacker );
            MinimumCellTemperatureOffset.UnpackFrom( unpacker );
            AmbientBatteryTemperature1Offset.UnpackFrom( unpacker );
            AmbientBatteryTemperature2Offset.UnpackFrom( unpacker );
            AvailableChargeEnergyOffset.UnpackFrom( unpacker );
            AvailableDischargeEnergyOffset.UnpackFrom( unpacker );
            AvailableChargePowerOffset.UnpackFrom( unpacker );
            AvailableDischargePowerOffset.UnpackFrom( unpacker );
            NumberConnectedStringsOffset.UnpackFrom( unpacker );
            BusVoltageOffset.UnpackFrom( unpacker );
            HeartbeatOffset.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{Faults1Offset: {Faults1Offset}, Faults2Offset: {Faults2Offset}, Faults3Offset: {Faults3Offset}, MinStateOfChargeConnectedStringsOffset: {MinStateOfChargeConnectedStringsOffset}, MinStateOfChargeVisibleStringsOffset: {MinStateOfChargeVisibleStringsOffset}, StateOfHealthOffset: {StateOfHealthOffset}, AverageConnectedStringVoltageOffset: {AverageConnectedStringVoltageOffset}, TotalPowerOffset: {TotalPowerOffset}, TotalCurrentOffset: {TotalCurrentOffset}, MaximumCellTemperatureOffset: {MaximumCellTemperatureOffset}, MinimumCellTemperatureOffset: {MinimumCellTemperatureOffset}, AmbientBatteryTemperature1Offset: {AmbientBatteryTemperature1Offset}, AmbientBatteryTemperature2Offset: {AmbientBatteryTemperature2Offset}, AvailableChargeEnergyOffset: {AvailableChargeEnergyOffset}, AvailableDischargeEnergyOffset: {AvailableDischargeEnergyOffset}, AvailableChargePowerOffset: {AvailableChargePowerOffset}, AvailableDischargePowerOffset: {AvailableDischargePowerOffset}, NumberConnectedStringsOffset: {NumberConnectedStringsOffset}, BusVoltageOffset: {BusVoltageOffset}, HeartbeatOffset: {HeartbeatOffset}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.HoldingRegisterAddress Faults1Offset, out HamJet.Types.HJTypes.HoldingRegisterAddress Faults2Offset, out HamJet.Types.HJTypes.HoldingRegisterAddress Faults3Offset, out HamJet.Types.HJTypes.HoldingRegisterAddress MinStateOfChargeConnectedStringsOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress MinStateOfChargeVisibleStringsOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress StateOfHealthOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress AverageConnectedStringVoltageOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress TotalPowerOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress TotalCurrentOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress MaximumCellTemperatureOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress MinimumCellTemperatureOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress AmbientBatteryTemperature1Offset, out HamJet.Types.HJTypes.HoldingRegisterAddress AmbientBatteryTemperature2Offset, out HamJet.Types.HJTypes.HoldingRegisterAddress AvailableChargeEnergyOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress AvailableDischargeEnergyOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress AvailableChargePowerOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress AvailableDischargePowerOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress NumberConnectedStringsOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress BusVoltageOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress HeartbeatOffset )
        {
            Faults1Offset = this.Faults1Offset;
            Faults2Offset = this.Faults2Offset;
            Faults3Offset = this.Faults3Offset;
            MinStateOfChargeConnectedStringsOffset = this.MinStateOfChargeConnectedStringsOffset;
            MinStateOfChargeVisibleStringsOffset = this.MinStateOfChargeVisibleStringsOffset;
            StateOfHealthOffset = this.StateOfHealthOffset;
            AverageConnectedStringVoltageOffset = this.AverageConnectedStringVoltageOffset;
            TotalPowerOffset = this.TotalPowerOffset;
            TotalCurrentOffset = this.TotalCurrentOffset;
            MaximumCellTemperatureOffset = this.MaximumCellTemperatureOffset;
            MinimumCellTemperatureOffset = this.MinimumCellTemperatureOffset;
            AmbientBatteryTemperature1Offset = this.AmbientBatteryTemperature1Offset;
            AmbientBatteryTemperature2Offset = this.AmbientBatteryTemperature2Offset;
            AvailableChargeEnergyOffset = this.AvailableChargeEnergyOffset;
            AvailableDischargeEnergyOffset = this.AvailableDischargeEnergyOffset;
            AvailableChargePowerOffset = this.AvailableChargePowerOffset;
            AvailableDischargePowerOffset = this.AvailableDischargePowerOffset;
            NumberConnectedStringsOffset = this.NumberConnectedStringsOffset;
            BusVoltageOffset = this.BusVoltageOffset;
            HeartbeatOffset = this.HeartbeatOffset;
        }

        public static implicit operator(HamJet.Types.HJTypes.HoldingRegisterAddress Faults1Offset, HamJet.Types.HJTypes.HoldingRegisterAddress Faults2Offset, HamJet.Types.HJTypes.HoldingRegisterAddress Faults3Offset, HamJet.Types.HJTypes.HoldingRegisterAddress MinStateOfChargeConnectedStringsOffset, HamJet.Types.HJTypes.HoldingRegisterAddress MinStateOfChargeVisibleStringsOffset, HamJet.Types.HJTypes.HoldingRegisterAddress StateOfHealthOffset, HamJet.Types.HJTypes.HoldingRegisterAddress AverageConnectedStringVoltageOffset, HamJet.Types.HJTypes.HoldingRegisterAddress TotalPowerOffset, HamJet.Types.HJTypes.HoldingRegisterAddress TotalCurrentOffset, HamJet.Types.HJTypes.HoldingRegisterAddress MaximumCellTemperatureOffset, HamJet.Types.HJTypes.HoldingRegisterAddress MinimumCellTemperatureOffset, HamJet.Types.HJTypes.HoldingRegisterAddress AmbientBatteryTemperature1Offset, HamJet.Types.HJTypes.HoldingRegisterAddress AmbientBatteryTemperature2Offset, HamJet.Types.HJTypes.HoldingRegisterAddress AvailableChargeEnergyOffset, HamJet.Types.HJTypes.HoldingRegisterAddress AvailableDischargeEnergyOffset, HamJet.Types.HJTypes.HoldingRegisterAddress AvailableChargePowerOffset, HamJet.Types.HJTypes.HoldingRegisterAddress AvailableDischargePowerOffset, HamJet.Types.HJTypes.HoldingRegisterAddress NumberConnectedStringsOffset, HamJet.Types.HJTypes.HoldingRegisterAddress BusVoltageOffset, HamJet.Types.HJTypes.HoldingRegisterAddress HeartbeatOffset)( Gen1BatterySystemControllerLayoutBinding value ) =>
        (
            value.Faults1Offset,
            value.Faults2Offset,
            value.Faults3Offset,
            value.MinStateOfChargeConnectedStringsOffset,
            value.MinStateOfChargeVisibleStringsOffset,
            value.StateOfHealthOffset,
            value.AverageConnectedStringVoltageOffset,
            value.TotalPowerOffset,
            value.TotalCurrentOffset,
            value.MaximumCellTemperatureOffset,
            value.MinimumCellTemperatureOffset,
            value.AmbientBatteryTemperature1Offset,
            value.AmbientBatteryTemperature2Offset,
            value.AvailableChargeEnergyOffset,
            value.AvailableDischargeEnergyOffset,
            value.AvailableChargePowerOffset,
            value.AvailableDischargePowerOffset,
            value.NumberConnectedStringsOffset,
            value.BusVoltageOffset,
            value.HeartbeatOffset
        );

    };

    // GEN4 BATTERY SYSTEM CONTROLLER LAYOUT BINDING

    public class Gen4BatterySystemControllerLayoutBinding
    {
        public HamJet.Types.HJTypes.HoldingRegisterAddress NumberConnectedStringsOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress BusVoltageOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress BusCurrentOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress ChargeCurrentLimitOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress DischargeCurrentLimitOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress AvailableDischargeEnergyOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress MinStateOfChargeConnectedStringsOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress HeartbeatOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress PackControllerStatusOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            NumberConnectedStringsOffset = 0,
            BusVoltageOffset,
            BusCurrentOffset,
            ChargeCurrentLimitOffset,
            DischargeCurrentLimitOffset,
            AvailableDischargeEnergyOffset,
            MinStateOfChargeConnectedStringsOffset,
            HeartbeatOffset,
            PackControllerStatusOffset,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            NumberConnectedStringsOffset.PackInto( packer );
            BusVoltageOffset.PackInto( packer );
            BusCurrentOffset.PackInto( packer );
            ChargeCurrentLimitOffset.PackInto( packer );
            DischargeCurrentLimitOffset.PackInto( packer );
            AvailableDischargeEnergyOffset.PackInto( packer );
            MinStateOfChargeConnectedStringsOffset.PackInto( packer );
            HeartbeatOffset.PackInto( packer );
            PackControllerStatusOffset.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            NumberConnectedStringsOffset.UnpackFrom( unpacker );
            BusVoltageOffset.UnpackFrom( unpacker );
            BusCurrentOffset.UnpackFrom( unpacker );
            ChargeCurrentLimitOffset.UnpackFrom( unpacker );
            DischargeCurrentLimitOffset.UnpackFrom( unpacker );
            AvailableDischargeEnergyOffset.UnpackFrom( unpacker );
            MinStateOfChargeConnectedStringsOffset.UnpackFrom( unpacker );
            HeartbeatOffset.UnpackFrom( unpacker );
            PackControllerStatusOffset.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{NumberConnectedStringsOffset: {NumberConnectedStringsOffset}, BusVoltageOffset: {BusVoltageOffset}, BusCurrentOffset: {BusCurrentOffset}, ChargeCurrentLimitOffset: {ChargeCurrentLimitOffset}, DischargeCurrentLimitOffset: {DischargeCurrentLimitOffset}, AvailableDischargeEnergyOffset: {AvailableDischargeEnergyOffset}, MinStateOfChargeConnectedStringsOffset: {MinStateOfChargeConnectedStringsOffset}, HeartbeatOffset: {HeartbeatOffset}, PackControllerStatusOffset: {PackControllerStatusOffset}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.HoldingRegisterAddress NumberConnectedStringsOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress BusVoltageOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress BusCurrentOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress ChargeCurrentLimitOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress DischargeCurrentLimitOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress AvailableDischargeEnergyOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress MinStateOfChargeConnectedStringsOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress HeartbeatOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress PackControllerStatusOffset )
        {
            NumberConnectedStringsOffset = this.NumberConnectedStringsOffset;
            BusVoltageOffset = this.BusVoltageOffset;
            BusCurrentOffset = this.BusCurrentOffset;
            ChargeCurrentLimitOffset = this.ChargeCurrentLimitOffset;
            DischargeCurrentLimitOffset = this.DischargeCurrentLimitOffset;
            AvailableDischargeEnergyOffset = this.AvailableDischargeEnergyOffset;
            MinStateOfChargeConnectedStringsOffset = this.MinStateOfChargeConnectedStringsOffset;
            HeartbeatOffset = this.HeartbeatOffset;
            PackControllerStatusOffset = this.PackControllerStatusOffset;
        }

        public static implicit operator(HamJet.Types.HJTypes.HoldingRegisterAddress NumberConnectedStringsOffset, HamJet.Types.HJTypes.HoldingRegisterAddress BusVoltageOffset, HamJet.Types.HJTypes.HoldingRegisterAddress BusCurrentOffset, HamJet.Types.HJTypes.HoldingRegisterAddress ChargeCurrentLimitOffset, HamJet.Types.HJTypes.HoldingRegisterAddress DischargeCurrentLimitOffset, HamJet.Types.HJTypes.HoldingRegisterAddress AvailableDischargeEnergyOffset, HamJet.Types.HJTypes.HoldingRegisterAddress MinStateOfChargeConnectedStringsOffset, HamJet.Types.HJTypes.HoldingRegisterAddress HeartbeatOffset, HamJet.Types.HJTypes.HoldingRegisterAddress PackControllerStatusOffset)( Gen4BatterySystemControllerLayoutBinding value ) =>
        (
            value.NumberConnectedStringsOffset,
            value.BusVoltageOffset,
            value.BusCurrentOffset,
            value.ChargeCurrentLimitOffset,
            value.DischargeCurrentLimitOffset,
            value.AvailableDischargeEnergyOffset,
            value.MinStateOfChargeConnectedStringsOffset,
            value.HeartbeatOffset,
            value.PackControllerStatusOffset
        );

    };

    // GEN4 BATTERY SYSTEM CONTROLLER FAULTS LAYOUT BINDING

    public class Gen4BatterySystemControllerFaultsLayoutBinding
    {
        public HamJet.Types.HJTypes.HoldingRegisterAddress FaultFlagsOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress WarningFlagsOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            FaultFlagsOffset = 0,
            WarningFlagsOffset,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            FaultFlagsOffset.PackInto( packer );
            WarningFlagsOffset.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            FaultFlagsOffset.UnpackFrom( unpacker );
            WarningFlagsOffset.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{FaultFlagsOffset: {FaultFlagsOffset}, WarningFlagsOffset: {WarningFlagsOffset}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.HoldingRegisterAddress FaultFlagsOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress WarningFlagsOffset )
        {
            FaultFlagsOffset = this.FaultFlagsOffset;
            WarningFlagsOffset = this.WarningFlagsOffset;
        }

        public static implicit operator(HamJet.Types.HJTypes.HoldingRegisterAddress FaultFlagsOffset, HamJet.Types.HJTypes.HoldingRegisterAddress WarningFlagsOffset)( Gen4BatterySystemControllerFaultsLayoutBinding value ) =>
        (
            value.FaultFlagsOffset,
            value.WarningFlagsOffset
        );

    };

    // BATTERY SYSTEM CONTROLLER BINDING

    public class BatterySystemControllerBinding
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress FaultsAddress = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            BaseAddress.PackInto( packer );
            FaultsAddress.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            BaseAddress.UnpackFrom( unpacker );
            FaultsAddress.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, BaseAddress: {BaseAddress}, FaultsAddress: {FaultsAddress}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress, out HamJet.Types.HJTypes.HoldingRegisterAddress FaultsAddress )
        {
            GlobalIndex = this.GlobalIndex;
            BaseAddress = this.BaseAddress;
            FaultsAddress = this.FaultsAddress;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress, HamJet.Types.HJTypes.HoldingRegisterAddress FaultsAddress)( BatterySystemControllerBinding value ) =>
        (
            value.GlobalIndex,
            value.BaseAddress,
            value.FaultsAddress
        );

    };

    // GEN1 BATTERY STRING LAYOUT BINDING

    public class Gen1BatteryStringLayoutBinding
    {
        public HamJet.Types.HJTypes.HoldingRegisterAddress StatusOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress StateOfChargeOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress AverageStateOfChargeOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress StateOfHealthOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress TotalVoltageOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CurrentOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CellMinimumVoltageOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CellMaximumVoltageOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CellAverageVoltageOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CellMinimumTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CellMaximumTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CellAverageTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CellMinimumBalanceOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CellMaximumBalanceOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CellAverageBalanceOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            StatusOffset = 0,
            StateOfChargeOffset,
            AverageStateOfChargeOffset,
            StateOfHealthOffset,
            TotalVoltageOffset,
            CurrentOffset,
            CellMinimumVoltageOffset,
            CellMaximumVoltageOffset,
            CellAverageVoltageOffset,
            CellMinimumTemperatureOffset,
            CellMaximumTemperatureOffset,
            CellAverageTemperatureOffset,
            CellMinimumBalanceOffset,
            CellMaximumBalanceOffset,
            CellAverageBalanceOffset,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            StatusOffset.PackInto( packer );
            StateOfChargeOffset.PackInto( packer );
            AverageStateOfChargeOffset.PackInto( packer );
            StateOfHealthOffset.PackInto( packer );
            TotalVoltageOffset.PackInto( packer );
            CurrentOffset.PackInto( packer );
            CellMinimumVoltageOffset.PackInto( packer );
            CellMaximumVoltageOffset.PackInto( packer );
            CellAverageVoltageOffset.PackInto( packer );
            CellMinimumTemperatureOffset.PackInto( packer );
            CellMaximumTemperatureOffset.PackInto( packer );
            CellAverageTemperatureOffset.PackInto( packer );
            CellMinimumBalanceOffset.PackInto( packer );
            CellMaximumBalanceOffset.PackInto( packer );
            CellAverageBalanceOffset.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            StatusOffset.UnpackFrom( unpacker );
            StateOfChargeOffset.UnpackFrom( unpacker );
            AverageStateOfChargeOffset.UnpackFrom( unpacker );
            StateOfHealthOffset.UnpackFrom( unpacker );
            TotalVoltageOffset.UnpackFrom( unpacker );
            CurrentOffset.UnpackFrom( unpacker );
            CellMinimumVoltageOffset.UnpackFrom( unpacker );
            CellMaximumVoltageOffset.UnpackFrom( unpacker );
            CellAverageVoltageOffset.UnpackFrom( unpacker );
            CellMinimumTemperatureOffset.UnpackFrom( unpacker );
            CellMaximumTemperatureOffset.UnpackFrom( unpacker );
            CellAverageTemperatureOffset.UnpackFrom( unpacker );
            CellMinimumBalanceOffset.UnpackFrom( unpacker );
            CellMaximumBalanceOffset.UnpackFrom( unpacker );
            CellAverageBalanceOffset.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{StatusOffset: {StatusOffset}, StateOfChargeOffset: {StateOfChargeOffset}, AverageStateOfChargeOffset: {AverageStateOfChargeOffset}, StateOfHealthOffset: {StateOfHealthOffset}, TotalVoltageOffset: {TotalVoltageOffset}, CurrentOffset: {CurrentOffset}, CellMinimumVoltageOffset: {CellMinimumVoltageOffset}, CellMaximumVoltageOffset: {CellMaximumVoltageOffset}, CellAverageVoltageOffset: {CellAverageVoltageOffset}, CellMinimumTemperatureOffset: {CellMinimumTemperatureOffset}, CellMaximumTemperatureOffset: {CellMaximumTemperatureOffset}, CellAverageTemperatureOffset: {CellAverageTemperatureOffset}, CellMinimumBalanceOffset: {CellMinimumBalanceOffset}, CellMaximumBalanceOffset: {CellMaximumBalanceOffset}, CellAverageBalanceOffset: {CellAverageBalanceOffset}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.HoldingRegisterAddress StatusOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress StateOfChargeOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress AverageStateOfChargeOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress StateOfHealthOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress TotalVoltageOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress CurrentOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress CellMinimumVoltageOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress CellMaximumVoltageOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress CellAverageVoltageOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress CellMinimumTemperatureOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress CellMaximumTemperatureOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress CellAverageTemperatureOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress CellMinimumBalanceOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress CellMaximumBalanceOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress CellAverageBalanceOffset )
        {
            StatusOffset = this.StatusOffset;
            StateOfChargeOffset = this.StateOfChargeOffset;
            AverageStateOfChargeOffset = this.AverageStateOfChargeOffset;
            StateOfHealthOffset = this.StateOfHealthOffset;
            TotalVoltageOffset = this.TotalVoltageOffset;
            CurrentOffset = this.CurrentOffset;
            CellMinimumVoltageOffset = this.CellMinimumVoltageOffset;
            CellMaximumVoltageOffset = this.CellMaximumVoltageOffset;
            CellAverageVoltageOffset = this.CellAverageVoltageOffset;
            CellMinimumTemperatureOffset = this.CellMinimumTemperatureOffset;
            CellMaximumTemperatureOffset = this.CellMaximumTemperatureOffset;
            CellAverageTemperatureOffset = this.CellAverageTemperatureOffset;
            CellMinimumBalanceOffset = this.CellMinimumBalanceOffset;
            CellMaximumBalanceOffset = this.CellMaximumBalanceOffset;
            CellAverageBalanceOffset = this.CellAverageBalanceOffset;
        }

        public static implicit operator(HamJet.Types.HJTypes.HoldingRegisterAddress StatusOffset, HamJet.Types.HJTypes.HoldingRegisterAddress StateOfChargeOffset, HamJet.Types.HJTypes.HoldingRegisterAddress AverageStateOfChargeOffset, HamJet.Types.HJTypes.HoldingRegisterAddress StateOfHealthOffset, HamJet.Types.HJTypes.HoldingRegisterAddress TotalVoltageOffset, HamJet.Types.HJTypes.HoldingRegisterAddress CurrentOffset, HamJet.Types.HJTypes.HoldingRegisterAddress CellMinimumVoltageOffset, HamJet.Types.HJTypes.HoldingRegisterAddress CellMaximumVoltageOffset, HamJet.Types.HJTypes.HoldingRegisterAddress CellAverageVoltageOffset, HamJet.Types.HJTypes.HoldingRegisterAddress CellMinimumTemperatureOffset, HamJet.Types.HJTypes.HoldingRegisterAddress CellMaximumTemperatureOffset, HamJet.Types.HJTypes.HoldingRegisterAddress CellAverageTemperatureOffset, HamJet.Types.HJTypes.HoldingRegisterAddress CellMinimumBalanceOffset, HamJet.Types.HJTypes.HoldingRegisterAddress CellMaximumBalanceOffset, HamJet.Types.HJTypes.HoldingRegisterAddress CellAverageBalanceOffset)( Gen1BatteryStringLayoutBinding value ) =>
        (
            value.StatusOffset,
            value.StateOfChargeOffset,
            value.AverageStateOfChargeOffset,
            value.StateOfHealthOffset,
            value.TotalVoltageOffset,
            value.CurrentOffset,
            value.CellMinimumVoltageOffset,
            value.CellMaximumVoltageOffset,
            value.CellAverageVoltageOffset,
            value.CellMinimumTemperatureOffset,
            value.CellMaximumTemperatureOffset,
            value.CellAverageTemperatureOffset,
            value.CellMinimumBalanceOffset,
            value.CellMaximumBalanceOffset,
            value.CellAverageBalanceOffset
        );

    };

    // GEN4 BATTERY STRING LAYOUT BINDING

    public class Gen4BatteryStringLayoutBinding
    {
        public HamJet.Types.HJTypes.HoldingRegisterAddress DetailedStatusOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress StringVoltageOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress StringBusVoltageOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress StateOfChargeOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress StateOfHealthOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CurrentOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CellMinimumVoltageOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CellMaximumVoltageOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CellAverageVoltageOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CellMinimumTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CellMaximumTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress CellAverageTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress RedundancyLostOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress AverageStateOfChargeOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            DetailedStatusOffset = 0,
            StringVoltageOffset,
            StringBusVoltageOffset,
            StateOfChargeOffset,
            StateOfHealthOffset,
            CurrentOffset,
            CellMinimumVoltageOffset,
            CellMaximumVoltageOffset,
            CellAverageVoltageOffset,
            CellMinimumTemperatureOffset,
            CellMaximumTemperatureOffset,
            CellAverageTemperatureOffset,
            RedundancyLostOffset,
            AverageStateOfChargeOffset,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            DetailedStatusOffset.PackInto( packer );
            StringVoltageOffset.PackInto( packer );
            StringBusVoltageOffset.PackInto( packer );
            StateOfChargeOffset.PackInto( packer );
            StateOfHealthOffset.PackInto( packer );
            CurrentOffset.PackInto( packer );
            CellMinimumVoltageOffset.PackInto( packer );
            CellMaximumVoltageOffset.PackInto( packer );
            CellAverageVoltageOffset.PackInto( packer );
            CellMinimumTemperatureOffset.PackInto( packer );
            CellMaximumTemperatureOffset.PackInto( packer );
            CellAverageTemperatureOffset.PackInto( packer );
            RedundancyLostOffset.PackInto( packer );
            AverageStateOfChargeOffset.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            DetailedStatusOffset.UnpackFrom( unpacker );
            StringVoltageOffset.UnpackFrom( unpacker );
            StringBusVoltageOffset.UnpackFrom( unpacker );
            StateOfChargeOffset.UnpackFrom( unpacker );
            StateOfHealthOffset.UnpackFrom( unpacker );
            CurrentOffset.UnpackFrom( unpacker );
            CellMinimumVoltageOffset.UnpackFrom( unpacker );
            CellMaximumVoltageOffset.UnpackFrom( unpacker );
            CellAverageVoltageOffset.UnpackFrom( unpacker );
            CellMinimumTemperatureOffset.UnpackFrom( unpacker );
            CellMaximumTemperatureOffset.UnpackFrom( unpacker );
            CellAverageTemperatureOffset.UnpackFrom( unpacker );
            RedundancyLostOffset.UnpackFrom( unpacker );
            AverageStateOfChargeOffset.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{DetailedStatusOffset: {DetailedStatusOffset}, StringVoltageOffset: {StringVoltageOffset}, StringBusVoltageOffset: {StringBusVoltageOffset}, StateOfChargeOffset: {StateOfChargeOffset}, StateOfHealthOffset: {StateOfHealthOffset}, CurrentOffset: {CurrentOffset}, CellMinimumVoltageOffset: {CellMinimumVoltageOffset}, CellMaximumVoltageOffset: {CellMaximumVoltageOffset}, CellAverageVoltageOffset: {CellAverageVoltageOffset}, CellMinimumTemperatureOffset: {CellMinimumTemperatureOffset}, CellMaximumTemperatureOffset: {CellMaximumTemperatureOffset}, CellAverageTemperatureOffset: {CellAverageTemperatureOffset}, RedundancyLostOffset: {RedundancyLostOffset}, AverageStateOfChargeOffset: {AverageStateOfChargeOffset}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.HoldingRegisterAddress DetailedStatusOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress StringVoltageOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress StringBusVoltageOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress StateOfChargeOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress StateOfHealthOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress CurrentOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress CellMinimumVoltageOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress CellMaximumVoltageOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress CellAverageVoltageOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress CellMinimumTemperatureOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress CellMaximumTemperatureOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress CellAverageTemperatureOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress RedundancyLostOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress AverageStateOfChargeOffset )
        {
            DetailedStatusOffset = this.DetailedStatusOffset;
            StringVoltageOffset = this.StringVoltageOffset;
            StringBusVoltageOffset = this.StringBusVoltageOffset;
            StateOfChargeOffset = this.StateOfChargeOffset;
            StateOfHealthOffset = this.StateOfHealthOffset;
            CurrentOffset = this.CurrentOffset;
            CellMinimumVoltageOffset = this.CellMinimumVoltageOffset;
            CellMaximumVoltageOffset = this.CellMaximumVoltageOffset;
            CellAverageVoltageOffset = this.CellAverageVoltageOffset;
            CellMinimumTemperatureOffset = this.CellMinimumTemperatureOffset;
            CellMaximumTemperatureOffset = this.CellMaximumTemperatureOffset;
            CellAverageTemperatureOffset = this.CellAverageTemperatureOffset;
            RedundancyLostOffset = this.RedundancyLostOffset;
            AverageStateOfChargeOffset = this.AverageStateOfChargeOffset;
        }

        public static implicit operator(HamJet.Types.HJTypes.HoldingRegisterAddress DetailedStatusOffset, HamJet.Types.HJTypes.HoldingRegisterAddress StringVoltageOffset, HamJet.Types.HJTypes.HoldingRegisterAddress StringBusVoltageOffset, HamJet.Types.HJTypes.HoldingRegisterAddress StateOfChargeOffset, HamJet.Types.HJTypes.HoldingRegisterAddress StateOfHealthOffset, HamJet.Types.HJTypes.HoldingRegisterAddress CurrentOffset, HamJet.Types.HJTypes.HoldingRegisterAddress CellMinimumVoltageOffset, HamJet.Types.HJTypes.HoldingRegisterAddress CellMaximumVoltageOffset, HamJet.Types.HJTypes.HoldingRegisterAddress CellAverageVoltageOffset, HamJet.Types.HJTypes.HoldingRegisterAddress CellMinimumTemperatureOffset, HamJet.Types.HJTypes.HoldingRegisterAddress CellMaximumTemperatureOffset, HamJet.Types.HJTypes.HoldingRegisterAddress CellAverageTemperatureOffset, HamJet.Types.HJTypes.HoldingRegisterAddress RedundancyLostOffset, HamJet.Types.HJTypes.HoldingRegisterAddress AverageStateOfChargeOffset)( Gen4BatteryStringLayoutBinding value ) =>
        (
            value.DetailedStatusOffset,
            value.StringVoltageOffset,
            value.StringBusVoltageOffset,
            value.StateOfChargeOffset,
            value.StateOfHealthOffset,
            value.CurrentOffset,
            value.CellMinimumVoltageOffset,
            value.CellMaximumVoltageOffset,
            value.CellAverageVoltageOffset,
            value.CellMinimumTemperatureOffset,
            value.CellMaximumTemperatureOffset,
            value.CellAverageTemperatureOffset,
            value.RedundancyLostOffset,
            value.AverageStateOfChargeOffset
        );

    };

    // GEN4 BATTERY STRING FAULTS LAYOUT BINDING

    public class Gen4BatteryStringFaultsLayoutBinding
    {
        public HamJet.Types.HJTypes.HoldingRegisterAddress StringFaultFlagsOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress StringWarningFlagsOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            StringFaultFlagsOffset = 0,
            StringWarningFlagsOffset,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            StringFaultFlagsOffset.PackInto( packer );
            StringWarningFlagsOffset.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            StringFaultFlagsOffset.UnpackFrom( unpacker );
            StringWarningFlagsOffset.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{StringFaultFlagsOffset: {StringFaultFlagsOffset}, StringWarningFlagsOffset: {StringWarningFlagsOffset}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.HoldingRegisterAddress StringFaultFlagsOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress StringWarningFlagsOffset )
        {
            StringFaultFlagsOffset = this.StringFaultFlagsOffset;
            StringWarningFlagsOffset = this.StringWarningFlagsOffset;
        }

        public static implicit operator(HamJet.Types.HJTypes.HoldingRegisterAddress StringFaultFlagsOffset, HamJet.Types.HJTypes.HoldingRegisterAddress StringWarningFlagsOffset)( Gen4BatteryStringFaultsLayoutBinding value ) =>
        (
            value.StringFaultFlagsOffset,
            value.StringWarningFlagsOffset
        );

    };

    // GEN4 BATTERY STRING DETAILED STATUS

    public class Gen4BatteryStringDetailedStatus
    {
        public byte Status = new byte();
        public byte PreChargeStatus = new byte();

        public enum Fields : ushort
        {
            Status = 0,
            PreChargeStatus,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            Status.PackInto( 8u, packer );
            PreChargeStatus.PackInto( 8u, packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            Status.UnpackFrom( 8u, unpacker );
            PreChargeStatus.UnpackFrom( 8u, unpacker );
        }

        public override string ToString()
        {
            return $"{{Status: {Status}, PreChargeStatus: {PreChargeStatus}}}";
        }

        public void Deconstruct( out byte Status, out byte PreChargeStatus )
        {
            Status = this.Status;
            PreChargeStatus = this.PreChargeStatus;
        }

        public static implicit operator(byte Status, byte PreChargeStatus)( Gen4BatteryStringDetailedStatus value ) =>
        (
            value.Status,
            value.PreChargeStatus
        );

    };

    // BATTERY STRING BINDING

    public class BatteryStringBinding
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.StringGroupID StringGroup = new HamJet.Types.HJTypes.StringGroupID();
        public HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress FaultsAddress = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            StringGroup.PackInto( packer );
            BaseAddress.PackInto( packer );
            FaultsAddress.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            StringGroup.UnpackFrom( unpacker );
            BaseAddress.UnpackFrom( unpacker );
            FaultsAddress.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, StringGroup: {StringGroup}, BaseAddress: {BaseAddress}, FaultsAddress: {FaultsAddress}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.StringGroupID StringGroup, out HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress, out HamJet.Types.HJTypes.HoldingRegisterAddress FaultsAddress )
        {
            GlobalIndex = this.GlobalIndex;
            StringGroup = this.StringGroup;
            BaseAddress = this.BaseAddress;
            FaultsAddress = this.FaultsAddress;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.StringGroupID StringGroup, HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress, HamJet.Types.HJTypes.HoldingRegisterAddress FaultsAddress)( BatteryStringBinding value ) =>
        (
            value.GlobalIndex,
            value.StringGroup,
            value.BaseAddress,
            value.FaultsAddress
        );

    };

    // GEN4 BATTERY STACK LAYOUT BINDING

    public class Gen4BatteryStackLayoutBinding
    {
        public HamJet.Types.HJTypes.HoldingRegisterAddress StackInletTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress StackOutletTemperatureOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();
        public HamJet.Types.HJTypes.HoldingRegisterAddress StackStatusAndMinimumCoolantFlowOffset = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public enum Fields : ushort
        {
            StackInletTemperatureOffset = 0,
            StackOutletTemperatureOffset,
            StackStatusAndMinimumCoolantFlowOffset,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            StackInletTemperatureOffset.PackInto( packer );
            StackOutletTemperatureOffset.PackInto( packer );
            StackStatusAndMinimumCoolantFlowOffset.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            StackInletTemperatureOffset.UnpackFrom( unpacker );
            StackOutletTemperatureOffset.UnpackFrom( unpacker );
            StackStatusAndMinimumCoolantFlowOffset.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{StackInletTemperatureOffset: {StackInletTemperatureOffset}, StackOutletTemperatureOffset: {StackOutletTemperatureOffset}, StackStatusAndMinimumCoolantFlowOffset: {StackStatusAndMinimumCoolantFlowOffset}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.HoldingRegisterAddress StackInletTemperatureOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress StackOutletTemperatureOffset, out HamJet.Types.HJTypes.HoldingRegisterAddress StackStatusAndMinimumCoolantFlowOffset )
        {
            StackInletTemperatureOffset = this.StackInletTemperatureOffset;
            StackOutletTemperatureOffset = this.StackOutletTemperatureOffset;
            StackStatusAndMinimumCoolantFlowOffset = this.StackStatusAndMinimumCoolantFlowOffset;
        }

        public static implicit operator(HamJet.Types.HJTypes.HoldingRegisterAddress StackInletTemperatureOffset, HamJet.Types.HJTypes.HoldingRegisterAddress StackOutletTemperatureOffset, HamJet.Types.HJTypes.HoldingRegisterAddress StackStatusAndMinimumCoolantFlowOffset)( Gen4BatteryStackLayoutBinding value ) =>
        (
            value.StackInletTemperatureOffset,
            value.StackOutletTemperatureOffset,
            value.StackStatusAndMinimumCoolantFlowOffset
        );

    };

    // STACK STATUS AND MINIMUM COOLANT FLOW

    public class StackStatusAndMinimumCoolantFlow
    {
        public byte StackAlarmStatus = new byte();
        public HamJet.Types.CorvusESSTypes.PercentageShort MinimumCoolantFlow = new HamJet.Types.CorvusESSTypes.PercentageShort();

        public enum Fields : ushort
        {
            StackAlarmStatus = 0,
            MinimumCoolantFlow,
            Count,
        }

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            StackAlarmStatus.PackInto( 8u, packer );
            MinimumCoolantFlow.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            StackAlarmStatus.UnpackFrom( 8u, unpacker );
            MinimumCoolantFlow.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{StackAlarmStatus: {StackAlarmStatus}, MinimumCoolantFlow: {MinimumCoolantFlow}}}";
        }

        public void Deconstruct( out byte StackAlarmStatus, out HamJet.Types.CorvusESSTypes.PercentageShort MinimumCoolantFlow )
        {
            StackAlarmStatus = this.StackAlarmStatus;
            MinimumCoolantFlow = this.MinimumCoolantFlow;
        }

        public static implicit operator(byte StackAlarmStatus, HamJet.Types.CorvusESSTypes.PercentageShort MinimumCoolantFlow)( StackStatusAndMinimumCoolantFlow value ) =>
        (
            value.StackAlarmStatus,
            value.MinimumCoolantFlow
        );

    };

    // BATTERY STACK BINDING

    public class BatteryStackBinding
    {
        public HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex = new HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex();
        public HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress = new HamJet.Types.HJTypes.HoldingRegisterAddress();

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GlobalIndex.PackInto( packer );
            BaseAddress.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GlobalIndex.UnpackFrom( unpacker );
            BaseAddress.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GlobalIndex: {GlobalIndex}, BaseAddress: {BaseAddress}}}";
        }

        public void Deconstruct( out HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, out HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress )
        {
            GlobalIndex = this.GlobalIndex;
            BaseAddress = this.BaseAddress;
        }

        public static implicit operator(HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndex GlobalIndex, HamJet.Types.HJTypes.HoldingRegisterAddress BaseAddress)( BatteryStackBinding value ) =>
        (
            value.GlobalIndex,
            value.BaseAddress
        );

    };


    // Type Metadata:
    public static class Faults1FlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class Faults2FlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class Faults3FlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class StringStatusMetadata
    {
        public const uint Width = 16;
    }

    public static class Gen4FaultsFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class Gen4StringFaultsFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class Gen4WarningsFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class Gen4StringWarningsFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class StringRedundancyStatusFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class Gen4StringStatusFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class StringPreChargeStatusFlagIDMetadata
    {
        public const uint Width = 8;
    }

    public static class PackControllerStatusFlagIDMetadata
    {
        public const uint Width = 8;
    }

    public static class StackAlarmStatusFlagIDMetadata
    {
        public const uint Width = 16;
    }

    public static class ModbusInterfaceVersionMetadata
    {
        public const uint Width = 4;
    }

    public static class BatterySystemControllerSubSectionsMetadata
    {
        public const uint Width = 16;
    }

    public static class BatteryStringSubSectionsMetadata
    {
        public const uint Width = 16;
    }

    public static class BatteryStackSubSectionsMetadata
    {
        public const uint Width = 16;
    }

    public static class NumericValueBipolarMetadata
    {
        public const uint Width = 32;
    }

    public static class PercentageMetadata
    {
        public const uint Width = 16;
    }

    public static class PercentageShortMetadata
    {
        public const uint Width = 8;
    }

    public static class PercentageFineMetadata
    {
        public const uint Width = 16;
    }

    public static class TemperatureMetadata
    {
        public const uint Width = 16;
    }

    public static class TemperatureCoarseMetadata
    {
        public const uint Width = 16;
    }

    public static class VoltageMetadata
    {
        public const uint Width = 16;
    }

    public static class VoltageLowMetadata
    {
        public const uint Width = 16;
    }

    public static class VoltageFineMetadata
    {
        public const uint Width = 16;
    }

    public static class PowerMetadata
    {
        public const uint Width = 16;
    }

    public static class PowerLowMetadata
    {
        public const uint Width = 16;
    }

    public static class CurrentMetadata
    {
        public const uint Width = 16;
    }

    public static class EnergyMetadata
    {
        public const uint Width = 16;
    }

    public static class TimeFineMetadata
    {
        public const uint Width = 16;
    }

    public static class TimeLongMetadata
    {
        public const uint Width = 32;
    }

    public static class Gen1BatterySystemControllerLayoutBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class Gen4BatterySystemControllerLayoutBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class Gen4BatterySystemControllerFaultsLayoutBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class BatterySystemControllerBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class Gen1BatteryStringLayoutBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class Gen4BatteryStringLayoutBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class Gen4BatteryStringFaultsLayoutBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class Gen4BatteryStringDetailedStatusMetadata
    {
        public const uint Width = 8 +
                                  8;
    }

    public static class BatteryStringBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.StringGroupIDMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class Gen4BatteryStackLayoutBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

    public static class StackStatusAndMinimumCoolantFlowMetadata
    {
        public const uint Width = 8 +
                                  HamJet.Types.CorvusESSTypes.PercentageShortMetadata.Width;
    }

    public static class BatteryStackBindingMetadata
    {
        public const uint Width = HamJet.Types.HJTypes.ExternalElectricalSystemFunctionIndexMetadata.Width +
                                  HamJet.Types.HJTypes.HoldingRegisterAddressMetadata.Width;
    }

}

// Serialisation (Pack and Unpack) Extensions:
namespace HamJet.Data.Utilities
{
    public static class CorvusESSTypesSerialisationExtensions
    {
        public static void PackInto( this HamJet.Types.CorvusESSTypes.Faults1FlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.CorvusESSTypes.Faults1FlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.CorvusESSTypes.Faults1FlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.CorvusESSTypes.Faults2FlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.CorvusESSTypes.Faults2FlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.CorvusESSTypes.Faults2FlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.CorvusESSTypes.Faults3FlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.CorvusESSTypes.Faults3FlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.CorvusESSTypes.Faults3FlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.CorvusESSTypes.StringStatus value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.CorvusESSTypes.StringStatus value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.CorvusESSTypes.StringStatus)( newValue );
        }

        public static void PackInto( this HamJet.Types.CorvusESSTypes.Gen4FaultsFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.CorvusESSTypes.Gen4FaultsFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.CorvusESSTypes.Gen4FaultsFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.CorvusESSTypes.Gen4StringFaultsFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.CorvusESSTypes.Gen4StringFaultsFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.CorvusESSTypes.Gen4StringFaultsFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.CorvusESSTypes.Gen4WarningsFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.CorvusESSTypes.Gen4WarningsFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.CorvusESSTypes.Gen4WarningsFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.CorvusESSTypes.Gen4StringWarningsFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.CorvusESSTypes.Gen4StringWarningsFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.CorvusESSTypes.Gen4StringWarningsFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.CorvusESSTypes.StringRedundancyStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.CorvusESSTypes.StringRedundancyStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.CorvusESSTypes.StringRedundancyStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.CorvusESSTypes.Gen4StringStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.CorvusESSTypes.Gen4StringStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.CorvusESSTypes.Gen4StringStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.CorvusESSTypes.StringPreChargeStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.CorvusESSTypes.StringPreChargeStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.CorvusESSTypes.StringPreChargeStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.CorvusESSTypes.PackControllerStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.CorvusESSTypes.PackControllerStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.CorvusESSTypes.PackControllerStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.CorvusESSTypes.StackAlarmStatusFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.CorvusESSTypes.StackAlarmStatusFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.CorvusESSTypes.StackAlarmStatusFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.CorvusESSTypes.ModbusInterfaceVersion value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.CorvusESSTypes.ModbusInterfaceVersion value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.CorvusESSTypes.ModbusInterfaceVersion)( newValue );
        }

        public static void PackInto( this HamJet.Types.CorvusESSTypes.BatterySystemControllerSubSections value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.CorvusESSTypes.BatterySystemControllerSubSections value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.CorvusESSTypes.BatterySystemControllerSubSections)( newValue );
        }

        public static void PackInto( this HamJet.Types.CorvusESSTypes.BatteryStringSubSections value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.CorvusESSTypes.BatteryStringSubSections value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.CorvusESSTypes.BatteryStringSubSections)( newValue );
        }

        public static void PackInto( this HamJet.Types.CorvusESSTypes.BatteryStackSubSections value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 16u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.CorvusESSTypes.BatteryStackSubSections value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 16u, unpacker );
            value = (HamJet.Types.CorvusESSTypes.BatteryStackSubSections)( newValue );
        }

     }
}

