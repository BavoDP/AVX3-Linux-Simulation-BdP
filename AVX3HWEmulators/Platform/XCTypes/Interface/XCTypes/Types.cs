/// Protocol level XCTypes formats definition, version 1.0,
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.cs.tmpl -o ./Interface/XCTypes/Types.cs -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

using System;
using System.ComponentModel;

using HamJet.Data.Utilities;

namespace HamJet.Types.XCTypes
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

            if ( value is HamJet.Types.XCTypes.Discrete myDiscrete )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myDiscrete );
            }
            else if ( value is HamJet.Types.XCTypes.MonitoredStatus myMonitoredStatus )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myMonitoredStatus );
            }
            else if ( value is HamJet.Types.XCTypes.OperationalStatus myOperationalStatus )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myOperationalStatus );
            }
            else if ( value is HamJet.Types.XCTypes.GensetStatus myGensetStatus )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myGensetStatus );
            }
            else if ( value is HamJet.Types.XCTypes.ElectricPropulsionStatus myElectricPropulsionStatus )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myElectricPropulsionStatus );
            }
            else if ( value is HamJet.Types.XCTypes.HouseLoadStatus myHouseLoadStatus )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myHouseLoadStatus );
            }
            else if ( value is HamJet.Types.XCTypes.BatteryStringGroupStatus myBatteryStringGroupStatus )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myBatteryStringGroupStatus );
            }
            else if ( value is HamJet.Types.XCTypes.Function myFunction )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myFunction );
            }
            else if ( value is HamJet.Types.XCTypes.TransmissionGear myTransmissionGear )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myTransmissionGear );
            }
            else if ( value is HamJet.Types.XCTypes.ShiftDetail myShiftDetail )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myShiftDetail );
            }
            else if ( value is HamJet.Types.XCTypes.ShaftDirection myShaftDirection )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myShaftDirection );
            }
            else if ( value is HamJet.Types.XCTypes.SupplySource mySupplySource )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( mySupplySource );
            }
            else if ( value is HamJet.Types.XCTypes.TransferDetail myTransferDetail )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myTransferDetail );
            }
            else if ( value is HamJet.Types.XCTypes.AlarmSeverity myAlarmSeverity )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myAlarmSeverity );
            }
            else if ( value is HamJet.Types.XCTypes.AdvancedControlMode myAdvancedControlMode )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myAdvancedControlMode );
            }
            else if ( value is HamJet.Types.XCTypes.SensorStatus mySensorStatus )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( mySensorStatus );
            }
            else if ( value is HamJet.Types.XCTypes.ControlStatus myControlStatus )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myControlStatus );
            }
            else if ( value is HamJet.Types.XCTypes.AdvancedControlDetail myAdvancedControlDetail )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myAdvancedControlDetail );
            }
            else if ( value is HamJet.Types.XCTypes.ElectricMachineMode myElectricMachineMode )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myElectricMachineMode );
            }
            else if ( value is HamJet.Types.XCTypes.ElectricalSystemFaultFlagID myElectricalSystemFaultFlagID )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myElectricalSystemFaultFlagID );
            }
            else if ( value is HamJet.Types.XCTypes.ElectricPropulsionFaultFlagID myElectricPropulsionFaultFlagID )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myElectricPropulsionFaultFlagID );
            }
            else if ( value is HamJet.Types.XCTypes.EnergyStorageSystemStatus myEnergyStorageSystemStatus )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myEnergyStorageSystemStatus );
            }
            else if ( value is HamJet.Types.XCTypes.VesselPowerMode myVesselPowerMode )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myVesselPowerMode );
            }
            else if ( value is HamJet.Types.XCTypes.PropulsionLinePowerMode myPropulsionLinePowerMode )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myPropulsionLinePowerMode );
            }
            else if ( value is HamJet.Types.XCTypes.ShoreChargingPlugState myShoreChargingPlugState )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myShoreChargingPlugState );
            }
            else if ( value is HamJet.Types.XCTypes.ShoreChargingFaultsFlagID myShoreChargingFaultsFlagID )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myShoreChargingFaultsFlagID );
            }
            else if ( value is HamJet.Types.XCTypes.ShoreChargingChargeState myShoreChargingChargeState )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myShoreChargingChargeState );
            }
            else if ( value is HamJet.Types.XCTypes.ElectricConverterFunction myElectricConverterFunction )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myElectricConverterFunction );
            }
            else if ( value is HamJet.Types.XCTypes.BatteryChargeLevel myBatteryChargeLevel )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myBatteryChargeLevel );
            }
            else if ( value is HamJet.Types.XCTypes.ShaftBrakeStatus myShaftBrakeStatus )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myShaftBrakeStatus );
            }
            else if ( value is HamJet.Types.XCTypes.ElectricalSystemStartStopStatus myElectricalSystemStartStopStatus )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myElectricalSystemStartStopStatus );
            }
            else if ( value is HamJet.Types.XCTypes.ElectricalSystemPowerMode myElectricalSystemPowerMode )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myElectricalSystemPowerMode );
            }
            else if ( value is HamJet.Types.XCTypes.BreakerState myBreakerState )
            {
                isValid = HamJet.Types.XCTypes.TypeHelpers.IsValid( myBreakerState );
            }

            return isValid;
        }

        public static bool IsInRange( object value )
        {
            bool isInRange = true;

            if ( value is HamJet.Types.XCTypes.Discrete myDiscrete )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myDiscrete );
            }
            else if ( value is HamJet.Types.XCTypes.MonitoredStatus myMonitoredStatus )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myMonitoredStatus );
            }
            else if ( value is HamJet.Types.XCTypes.OperationalStatus myOperationalStatus )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myOperationalStatus );
            }
            else if ( value is HamJet.Types.XCTypes.GensetStatus myGensetStatus )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myGensetStatus );
            }
            else if ( value is HamJet.Types.XCTypes.ElectricPropulsionStatus myElectricPropulsionStatus )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myElectricPropulsionStatus );
            }
            else if ( value is HamJet.Types.XCTypes.HouseLoadStatus myHouseLoadStatus )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myHouseLoadStatus );
            }
            else if ( value is HamJet.Types.XCTypes.BatteryStringGroupStatus myBatteryStringGroupStatus )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myBatteryStringGroupStatus );
            }
            else if ( value is HamJet.Types.XCTypes.Function myFunction )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myFunction );
            }
            else if ( value is HamJet.Types.XCTypes.TransmissionGear myTransmissionGear )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myTransmissionGear );
            }
            else if ( value is HamJet.Types.XCTypes.ShiftDetail myShiftDetail )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myShiftDetail );
            }
            else if ( value is HamJet.Types.XCTypes.ShaftDirection myShaftDirection )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myShaftDirection );
            }
            else if ( value is HamJet.Types.XCTypes.SupplySource mySupplySource )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( mySupplySource );
            }
            else if ( value is HamJet.Types.XCTypes.TransferDetail myTransferDetail )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myTransferDetail );
            }
            else if ( value is HamJet.Types.XCTypes.AlarmSeverity myAlarmSeverity )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myAlarmSeverity );
            }
            else if ( value is HamJet.Types.XCTypes.AdvancedControlMode myAdvancedControlMode )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myAdvancedControlMode );
            }
            else if ( value is HamJet.Types.XCTypes.SensorStatus mySensorStatus )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( mySensorStatus );
            }
            else if ( value is HamJet.Types.XCTypes.ControlStatus myControlStatus )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myControlStatus );
            }
            else if ( value is HamJet.Types.XCTypes.AdvancedControlDetail myAdvancedControlDetail )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myAdvancedControlDetail );
            }
            else if ( value is HamJet.Types.XCTypes.ElectricMachineMode myElectricMachineMode )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myElectricMachineMode );
            }
            else if ( value is HamJet.Types.XCTypes.ElectricalSystemFaultFlagID myElectricalSystemFaultFlagID )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myElectricalSystemFaultFlagID );
            }
            else if ( value is HamJet.Types.XCTypes.ElectricPropulsionFaultFlagID myElectricPropulsionFaultFlagID )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myElectricPropulsionFaultFlagID );
            }
            else if ( value is HamJet.Types.XCTypes.EnergyStorageSystemStatus myEnergyStorageSystemStatus )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myEnergyStorageSystemStatus );
            }
            else if ( value is HamJet.Types.XCTypes.VesselPowerMode myVesselPowerMode )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myVesselPowerMode );
            }
            else if ( value is HamJet.Types.XCTypes.PropulsionLinePowerMode myPropulsionLinePowerMode )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myPropulsionLinePowerMode );
            }
            else if ( value is HamJet.Types.XCTypes.ShoreChargingPlugState myShoreChargingPlugState )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myShoreChargingPlugState );
            }
            else if ( value is HamJet.Types.XCTypes.ShoreChargingFaultsFlagID myShoreChargingFaultsFlagID )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myShoreChargingFaultsFlagID );
            }
            else if ( value is HamJet.Types.XCTypes.ShoreChargingChargeState myShoreChargingChargeState )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myShoreChargingChargeState );
            }
            else if ( value is HamJet.Types.XCTypes.ElectricConverterFunction myElectricConverterFunction )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myElectricConverterFunction );
            }
            else if ( value is HamJet.Types.XCTypes.BatteryChargeLevel myBatteryChargeLevel )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myBatteryChargeLevel );
            }
            else if ( value is HamJet.Types.XCTypes.ShaftBrakeStatus myShaftBrakeStatus )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myShaftBrakeStatus );
            }
            else if ( value is HamJet.Types.XCTypes.ElectricalSystemStartStopStatus myElectricalSystemStartStopStatus )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myElectricalSystemStartStopStatus );
            }
            else if ( value is HamJet.Types.XCTypes.ElectricalSystemPowerMode myElectricalSystemPowerMode )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myElectricalSystemPowerMode );
            }
            else if ( value is HamJet.Types.XCTypes.BreakerState myBreakerState )
            {
                isInRange = HamJet.Types.XCTypes.TypeHelpers.IsInRange( myBreakerState );
            }
            return isInRange;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private static bool IsValid( HamJet.Types.XCTypes.Discrete myDiscrete )
        {
            switch ( myDiscrete )
            {
                case Discrete.Off:
                case Discrete.On:
                case Discrete.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.Discrete myDiscrete )
        {
            switch ( myDiscrete )
            {
                case Discrete.Off:
                case Discrete.On:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.MonitoredStatus myMonitoredStatus )
        {
            switch ( myMonitoredStatus )
            {
                case MonitoredStatus.Warning:
                case MonitoredStatus.Alarm:
                case MonitoredStatus.OK:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.MonitoredStatus myMonitoredStatus )
        {
            switch ( myMonitoredStatus )
            {
                case MonitoredStatus.Warning:
                case MonitoredStatus.Alarm:
                case MonitoredStatus.OK:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.OperationalStatus myOperationalStatus )
        {
            switch ( myOperationalStatus )
            {
                case OperationalStatus.Offline:
                case OperationalStatus.PendingOnline:
                case OperationalStatus.Online:
                case OperationalStatus.PendingOffline:
                case OperationalStatus.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.OperationalStatus myOperationalStatus )
        {
            switch ( myOperationalStatus )
            {
                case OperationalStatus.Offline:
                case OperationalStatus.PendingOnline:
                case OperationalStatus.Online:
                case OperationalStatus.PendingOffline:
                case OperationalStatus.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.GensetStatus myGensetStatus )
        {
            switch ( myGensetStatus )
            {
                case GensetStatus.Offline:
                case GensetStatus.StartingDiesel:
                case GensetStatus.Online:
                case GensetStatus.StoppingDiesel:
                case GensetStatus.ReadyToStart:
                case GensetStatus.Tripped:
                case GensetStatus.RampingDownDiesel:
                case GensetStatus.StartingInverter:
                case GensetStatus.StoppingInverter:
                case GensetStatus.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.GensetStatus myGensetStatus )
        {
            switch ( myGensetStatus )
            {
                case GensetStatus.Offline:
                case GensetStatus.StartingDiesel:
                case GensetStatus.Online:
                case GensetStatus.StoppingDiesel:
                case GensetStatus.ReadyToStart:
                case GensetStatus.Tripped:
                case GensetStatus.RampingDownDiesel:
                case GensetStatus.StartingInverter:
                case GensetStatus.StoppingInverter:
                case GensetStatus.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.ElectricPropulsionStatus myElectricPropulsionStatus )
        {
            switch ( myElectricPropulsionStatus )
            {
                case ElectricPropulsionStatus.Offline:
                case ElectricPropulsionStatus.PendingOnline:
                case ElectricPropulsionStatus.Running:
                case ElectricPropulsionStatus.PendingOffline:
                case ElectricPropulsionStatus.ReadyToStart:
                case ElectricPropulsionStatus.Tripped:
                case ElectricPropulsionStatus.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.ElectricPropulsionStatus myElectricPropulsionStatus )
        {
            switch ( myElectricPropulsionStatus )
            {
                case ElectricPropulsionStatus.Offline:
                case ElectricPropulsionStatus.PendingOnline:
                case ElectricPropulsionStatus.Running:
                case ElectricPropulsionStatus.PendingOffline:
                case ElectricPropulsionStatus.ReadyToStart:
                case ElectricPropulsionStatus.Tripped:
                case ElectricPropulsionStatus.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.HouseLoadStatus myHouseLoadStatus )
        {
            switch ( myHouseLoadStatus )
            {
                case HouseLoadStatus.Offline:
                case HouseLoadStatus.StartingInGridMode:
                case HouseLoadStatus.OnlineInGridMode:
                case HouseLoadStatus.StoppingInGridMode:
                case HouseLoadStatus.ReadyToStart:
                case HouseLoadStatus.Tripped:
                case HouseLoadStatus.StartingInShoreMode:
                case HouseLoadStatus.OnlineInShoreMode:
                case HouseLoadStatus.StoppingInShoreMode:
                case HouseLoadStatus.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.HouseLoadStatus myHouseLoadStatus )
        {
            switch ( myHouseLoadStatus )
            {
                case HouseLoadStatus.Offline:
                case HouseLoadStatus.StartingInGridMode:
                case HouseLoadStatus.OnlineInGridMode:
                case HouseLoadStatus.StoppingInGridMode:
                case HouseLoadStatus.ReadyToStart:
                case HouseLoadStatus.Tripped:
                case HouseLoadStatus.StartingInShoreMode:
                case HouseLoadStatus.OnlineInShoreMode:
                case HouseLoadStatus.StoppingInShoreMode:
                case HouseLoadStatus.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.BatteryStringGroupStatus myBatteryStringGroupStatus )
        {
            switch ( myBatteryStringGroupStatus )
            {
                case BatteryStringGroupStatus.Offline:
                case BatteryStringGroupStatus.ConverterStarting:
                case BatteryStringGroupStatus.Online:
                case BatteryStringGroupStatus.ConverterStopping:
                case BatteryStringGroupStatus.ReadyToStart:
                case BatteryStringGroupStatus.Tripped:
                case BatteryStringGroupStatus.ESSStarting:
                case BatteryStringGroupStatus.ESSStopping:
                case BatteryStringGroupStatus.RampingDownCurrent:
                case BatteryStringGroupStatus.Standby:
                case BatteryStringGroupStatus.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.BatteryStringGroupStatus myBatteryStringGroupStatus )
        {
            switch ( myBatteryStringGroupStatus )
            {
                case BatteryStringGroupStatus.Offline:
                case BatteryStringGroupStatus.ConverterStarting:
                case BatteryStringGroupStatus.Online:
                case BatteryStringGroupStatus.ConverterStopping:
                case BatteryStringGroupStatus.ReadyToStart:
                case BatteryStringGroupStatus.Tripped:
                case BatteryStringGroupStatus.ESSStarting:
                case BatteryStringGroupStatus.ESSStopping:
                case BatteryStringGroupStatus.RampingDownCurrent:
                case BatteryStringGroupStatus.Standby:
                case BatteryStringGroupStatus.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.Function myFunction )
        {
            switch ( myFunction )
            {
                case Function.Station:
                case Function.WaterjetController:
                case Function.EngineController:
                case Function.ExternalControlInterface:
                case Function.JETanchor:
                case Function.AdvancedControlInterface:
                case Function.ElectricalSystemInterface:
                case Function.ElectricPowertrain:
                case Function.HighVoltagePowerSystem:
                case Function.ElectricalSystemAlarmController:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.Function myFunction )
        {
            switch ( myFunction )
            {
                case Function.Station:
                case Function.WaterjetController:
                case Function.EngineController:
                case Function.ExternalControlInterface:
                case Function.JETanchor:
                case Function.AdvancedControlInterface:
                case Function.ElectricalSystemInterface:
                case Function.ElectricPowertrain:
                case Function.HighVoltagePowerSystem:
                case Function.ElectricalSystemAlarmController:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.TransmissionGear myTransmissionGear )
        {
            switch ( myTransmissionGear )
            {
                case TransmissionGear.Unknown:
                case TransmissionGear.Reverse:
                case TransmissionGear.Reverse2:
                case TransmissionGear.Neutral:
                case TransmissionGear.Drive:
                case TransmissionGear.Drive2:
                case TransmissionGear.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.TransmissionGear myTransmissionGear )
        {
            switch ( myTransmissionGear )
            {
                case TransmissionGear.Reverse:
                case TransmissionGear.Reverse2:
                case TransmissionGear.Neutral:
                case TransmissionGear.Drive:
                case TransmissionGear.Drive2:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.ShiftDetail myShiftDetail )
        {
            switch ( myShiftDetail )
            {
                case ShiftDetail.Shifted:
                case ShiftDetail.OK:
                case ShiftDetail.NoGearbox:
                case ShiftDetail.UnknownPosition:
                case ShiftDetail.Inhibited:
                case ShiftDetail.LocalControl:
                case ShiftDetail.InvalidDemands:
                case ShiftDetail.InvalidTransition:
                case ShiftDetail.ThrottleHigh:
                case ShiftDetail.InvalidGear:
                case ShiftDetail.NotInControl:
                case ShiftDetail.NotZero:
                case ShiftDetail.Local:
                case ShiftDetail.ForcedLocal:
                case ShiftDetail.Test:
                case ShiftDetail.OnDPI:
                case ShiftDetail.OnACP:
                case ShiftDetail.InBackup:
                case ShiftDetail.Denied:
                case ShiftDetail.Unknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.ShiftDetail myShiftDetail )
        {
            switch ( myShiftDetail )
            {
                case ShiftDetail.Shifted:
                case ShiftDetail.OK:
                case ShiftDetail.NoGearbox:
                case ShiftDetail.UnknownPosition:
                case ShiftDetail.Inhibited:
                case ShiftDetail.LocalControl:
                case ShiftDetail.InvalidDemands:
                case ShiftDetail.InvalidTransition:
                case ShiftDetail.ThrottleHigh:
                case ShiftDetail.InvalidGear:
                case ShiftDetail.NotInControl:
                case ShiftDetail.NotZero:
                case ShiftDetail.Local:
                case ShiftDetail.ForcedLocal:
                case ShiftDetail.Test:
                case ShiftDetail.OnDPI:
                case ShiftDetail.OnACP:
                case ShiftDetail.InBackup:
                case ShiftDetail.Denied:
                case ShiftDetail.Unknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.ShaftDirection myShaftDirection )
        {
            switch ( myShaftDirection )
            {
                case ShaftDirection.Unknown:
                case ShaftDirection.Reverse:
                case ShaftDirection.Stopped:
                case ShaftDirection.Forward:
                case ShaftDirection.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.ShaftDirection myShaftDirection )
        {
            switch ( myShaftDirection )
            {
                case ShaftDirection.Unknown:
                case ShaftDirection.Reverse:
                case ShaftDirection.Stopped:
                case ShaftDirection.Forward:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.SupplySource mySupplySource )
        {
            switch ( mySupplySource )
            {
                case SupplySource.Unknown:
                case SupplySource.A:
                case SupplySource.B:
                case SupplySource.Feed:
                case SupplySource.Reserved1:
                case SupplySource.Reserved2:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.SupplySource mySupplySource )
        {
            switch ( mySupplySource )
            {
                case SupplySource.Unknown:
                case SupplySource.A:
                case SupplySource.B:
                case SupplySource.Feed:
                case SupplySource.Reserved1:
                case SupplySource.Reserved2:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.TransferDetail myTransferDetail )
        {
            switch ( myTransferDetail )
            {
                case TransferDetail.InControl:
                case TransferDetail.Matched:
                case TransferDetail.AtZeroSpeed:
                case TransferDetail.MatchedHeadingAndVelocity:
                case TransferDetail.Prohibited:
                case TransferDetail.CurrentlyChanging:
                case TransferDetail.CurrentlyInConflict:
                case TransferDetail.InvalidDemands:
                case TransferDetail.InBackup:
                case TransferDetail.OtherIsLocked:
                case TransferDetail.IncorrectDemands:
                case TransferDetail.ReverseNonZero:
                case TransferDetail.ThrottleHigh:
                case TransferDetail.AlarmPresent:
                case TransferDetail.Denied:
                case TransferDetail.Unknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.TransferDetail myTransferDetail )
        {
            switch ( myTransferDetail )
            {
                case TransferDetail.InControl:
                case TransferDetail.Matched:
                case TransferDetail.AtZeroSpeed:
                case TransferDetail.MatchedHeadingAndVelocity:
                case TransferDetail.Prohibited:
                case TransferDetail.CurrentlyChanging:
                case TransferDetail.CurrentlyInConflict:
                case TransferDetail.InvalidDemands:
                case TransferDetail.InBackup:
                case TransferDetail.OtherIsLocked:
                case TransferDetail.IncorrectDemands:
                case TransferDetail.ReverseNonZero:
                case TransferDetail.ThrottleHigh:
                case TransferDetail.AlarmPresent:
                case TransferDetail.Denied:
                case TransferDetail.Unknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.AlarmSeverity myAlarmSeverity )
        {
            switch ( myAlarmSeverity )
            {
                case AlarmSeverity.Excursion:
                case AlarmSeverity.Caution:
                case AlarmSeverity.Warning:
                case AlarmSeverity.Alarm:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.AlarmSeverity myAlarmSeverity )
        {
            switch ( myAlarmSeverity )
            {
                case AlarmSeverity.Excursion:
                case AlarmSeverity.Caution:
                case AlarmSeverity.Warning:
                case AlarmSeverity.Alarm:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.AdvancedControlMode myAdvancedControlMode )
        {
            switch ( myAdvancedControlMode )
            {
                case AdvancedControlMode.NotInControl:
                case AdvancedControlMode.VelocityMode:
                case AdvancedControlMode.StationKeeping:
                case AdvancedControlMode.VirtualAnchor:
                case AdvancedControlMode.VesselHeadingAndVelocity:
                case AdvancedControlMode.VesselThrustLimbo:
                case AdvancedControlMode.Unknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.AdvancedControlMode myAdvancedControlMode )
        {
            switch ( myAdvancedControlMode )
            {
                case AdvancedControlMode.NotInControl:
                case AdvancedControlMode.VelocityMode:
                case AdvancedControlMode.StationKeeping:
                case AdvancedControlMode.VirtualAnchor:
                case AdvancedControlMode.VesselHeadingAndVelocity:
                case AdvancedControlMode.VesselThrustLimbo:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.SensorStatus mySensorStatus )
        {
            switch ( mySensorStatus )
            {
                case SensorStatus.None:
                case SensorStatus.SensorFault:
                case SensorStatus.SensorDegraded:
                case SensorStatus.SensorAcquiringLock:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.SensorStatus mySensorStatus )
        {
            switch ( mySensorStatus )
            {
                case SensorStatus.None:
                case SensorStatus.SensorFault:
                case SensorStatus.SensorDegraded:
                case SensorStatus.SensorAcquiringLock:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.ControlStatus myControlStatus )
        {
            switch ( myControlStatus )
            {
                case ControlStatus.None:
                case ControlStatus.CantHoldWarning:
                case ControlStatus.CantHoldAlarm:
                case ControlStatus.ControlFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.ControlStatus myControlStatus )
        {
            switch ( myControlStatus )
            {
                case ControlStatus.None:
                case ControlStatus.CantHoldWarning:
                case ControlStatus.CantHoldAlarm:
                case ControlStatus.ControlFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.AdvancedControlDetail myAdvancedControlDetail )
        {
            switch ( myAdvancedControlDetail )
            {
                case AdvancedControlDetail.AdvancedControlOK:
                case AdvancedControlDetail.InsufficientPropulsionLinesAvailable:
                case AdvancedControlDetail.ControlFault:
                case AdvancedControlDetail.SensorFault:
                case AdvancedControlDetail.DPIActive:
                case AdvancedControlDetail.APIActive:
                case AdvancedControlDetail.Denied:
                case AdvancedControlDetail.Unknown:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.AdvancedControlDetail myAdvancedControlDetail )
        {
            switch ( myAdvancedControlDetail )
            {
                case AdvancedControlDetail.AdvancedControlOK:
                case AdvancedControlDetail.InsufficientPropulsionLinesAvailable:
                case AdvancedControlDetail.ControlFault:
                case AdvancedControlDetail.SensorFault:
                case AdvancedControlDetail.DPIActive:
                case AdvancedControlDetail.APIActive:
                case AdvancedControlDetail.Denied:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.ElectricMachineMode myElectricMachineMode )
        {
            switch ( myElectricMachineMode )
            {
                case ElectricMachineMode.Unknown:
                case ElectricMachineMode.Off:
                case ElectricMachineMode.RPM:
                case ElectricMachineMode.Power:
                case ElectricMachineMode.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.ElectricMachineMode myElectricMachineMode )
        {
            switch ( myElectricMachineMode )
            {
                case ElectricMachineMode.Unknown:
                case ElectricMachineMode.Off:
                case ElectricMachineMode.RPM:
                case ElectricMachineMode.Power:
                case ElectricMachineMode.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.ElectricalSystemFaultFlagID myElectricalSystemFaultFlagID )
        {
            switch ( myElectricalSystemFaultFlagID )
            {
                case ElectricalSystemFaultFlagID.ElectricControlSystemFault:
                case ElectricalSystemFaultFlagID.BatteryConverterFault:
                case ElectricalSystemFaultFlagID.BatteryConverterCommunications:
                case ElectricalSystemFaultFlagID.BatteryConverterEmergencyStop:
                case ElectricalSystemFaultFlagID.BatteryConverterLocalControl:
                case ElectricalSystemFaultFlagID.BatteryConverterHighCurrent:
                case ElectricalSystemFaultFlagID.BatteryConverterHighVoltage:
                case ElectricalSystemFaultFlagID.BatteryConverterHighTemperatureWarning:
                case ElectricalSystemFaultFlagID.BatteryConverterHighTemperature:
                case ElectricalSystemFaultFlagID.BatteryConverterCooling:
                case ElectricalSystemFaultFlagID.BatteryFault:
                case ElectricalSystemFaultFlagID.BatteryControlSystemFault:
                case ElectricalSystemFaultFlagID.BatteryCommunication:
                case ElectricalSystemFaultFlagID.BatteryLocalControl:
                case ElectricalSystemFaultFlagID.BatteryEmergencyStop:
                case ElectricalSystemFaultFlagID.BatteryInterlocked:
                case ElectricalSystemFaultFlagID.BatteryHighCurrentWarning:
                case ElectricalSystemFaultFlagID.BatteryHighCurrent:
                case ElectricalSystemFaultFlagID.BatteryLowVoltage:
                case ElectricalSystemFaultFlagID.BatteryHighVoltage:
                case ElectricalSystemFaultFlagID.BatteryHighTemperatureWarning:
                case ElectricalSystemFaultFlagID.BatteryHighTemperature:
                case ElectricalSystemFaultFlagID.BatteryLowTemperature:
                case ElectricalSystemFaultFlagID.BatteryCooling:
                case ElectricalSystemFaultFlagID.BatteryFireDetectionFault:
                case ElectricalSystemFaultFlagID.BatteryFireDetected:
                case ElectricalSystemFaultFlagID.BatteryGasDetectionFault:
                case ElectricalSystemFaultFlagID.BatteryGasDetected:
                case ElectricalSystemFaultFlagID.BatteryRoomDoorOpen:
                case ElectricalSystemFaultFlagID.BatteryLowStateOfCharge:
                case ElectricalSystemFaultFlagID.BusFault:
                case ElectricalSystemFaultFlagID.BusHighVoltage:
                case ElectricalSystemFaultFlagID.BusLowVoltage:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.ElectricalSystemFaultFlagID myElectricalSystemFaultFlagID )
        {
            switch ( myElectricalSystemFaultFlagID )
            {
                case ElectricalSystemFaultFlagID.ElectricControlSystemFault:
                case ElectricalSystemFaultFlagID.BatteryConverterFault:
                case ElectricalSystemFaultFlagID.BatteryConverterCommunications:
                case ElectricalSystemFaultFlagID.BatteryConverterEmergencyStop:
                case ElectricalSystemFaultFlagID.BatteryConverterLocalControl:
                case ElectricalSystemFaultFlagID.BatteryConverterHighCurrent:
                case ElectricalSystemFaultFlagID.BatteryConverterHighVoltage:
                case ElectricalSystemFaultFlagID.BatteryConverterHighTemperatureWarning:
                case ElectricalSystemFaultFlagID.BatteryConverterHighTemperature:
                case ElectricalSystemFaultFlagID.BatteryConverterCooling:
                case ElectricalSystemFaultFlagID.BatteryFault:
                case ElectricalSystemFaultFlagID.BatteryControlSystemFault:
                case ElectricalSystemFaultFlagID.BatteryCommunication:
                case ElectricalSystemFaultFlagID.BatteryLocalControl:
                case ElectricalSystemFaultFlagID.BatteryEmergencyStop:
                case ElectricalSystemFaultFlagID.BatteryInterlocked:
                case ElectricalSystemFaultFlagID.BatteryHighCurrentWarning:
                case ElectricalSystemFaultFlagID.BatteryHighCurrent:
                case ElectricalSystemFaultFlagID.BatteryLowVoltage:
                case ElectricalSystemFaultFlagID.BatteryHighVoltage:
                case ElectricalSystemFaultFlagID.BatteryHighTemperatureWarning:
                case ElectricalSystemFaultFlagID.BatteryHighTemperature:
                case ElectricalSystemFaultFlagID.BatteryLowTemperature:
                case ElectricalSystemFaultFlagID.BatteryCooling:
                case ElectricalSystemFaultFlagID.BatteryFireDetectionFault:
                case ElectricalSystemFaultFlagID.BatteryFireDetected:
                case ElectricalSystemFaultFlagID.BatteryGasDetectionFault:
                case ElectricalSystemFaultFlagID.BatteryGasDetected:
                case ElectricalSystemFaultFlagID.BatteryRoomDoorOpen:
                case ElectricalSystemFaultFlagID.BatteryLowStateOfCharge:
                case ElectricalSystemFaultFlagID.BusFault:
                case ElectricalSystemFaultFlagID.BusHighVoltage:
                case ElectricalSystemFaultFlagID.BusLowVoltage:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.ElectricPropulsionFaultFlagID myElectricPropulsionFaultFlagID )
        {
            switch ( myElectricPropulsionFaultFlagID )
            {
                case ElectricPropulsionFaultFlagID.ElectricPropulsionCooling:
                case ElectricPropulsionFaultFlagID.PropulsionInverterFault:
                case ElectricPropulsionFaultFlagID.PropulsionInverterCommunications:
                case ElectricPropulsionFaultFlagID.PropulsionInverterEmergencyStop:
                case ElectricPropulsionFaultFlagID.PropulsionInverterLocalControl:
                case ElectricPropulsionFaultFlagID.PropulsionInverterHighCurrent:
                case ElectricPropulsionFaultFlagID.PropulsionInverterHighVoltage:
                case ElectricPropulsionFaultFlagID.PropulsionInverterLowInputVoltage:
                case ElectricPropulsionFaultFlagID.PropulsionInverterPowerLimit:
                case ElectricPropulsionFaultFlagID.PropulsionInverterHighTemperatureWarning:
                case ElectricPropulsionFaultFlagID.PropulsionInverterHighTemperature:
                case ElectricPropulsionFaultFlagID.ElectricMachineFault:
                case ElectricPropulsionFaultFlagID.ElectricMachineTemperatureWarning:
                case ElectricPropulsionFaultFlagID.ElectricMachineTemperature:
                case ElectricPropulsionFaultFlagID.ElectricMachineACIsolatorOpen:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.ElectricPropulsionFaultFlagID myElectricPropulsionFaultFlagID )
        {
            switch ( myElectricPropulsionFaultFlagID )
            {
                case ElectricPropulsionFaultFlagID.ElectricPropulsionCooling:
                case ElectricPropulsionFaultFlagID.PropulsionInverterFault:
                case ElectricPropulsionFaultFlagID.PropulsionInverterCommunications:
                case ElectricPropulsionFaultFlagID.PropulsionInverterEmergencyStop:
                case ElectricPropulsionFaultFlagID.PropulsionInverterLocalControl:
                case ElectricPropulsionFaultFlagID.PropulsionInverterHighCurrent:
                case ElectricPropulsionFaultFlagID.PropulsionInverterHighVoltage:
                case ElectricPropulsionFaultFlagID.PropulsionInverterLowInputVoltage:
                case ElectricPropulsionFaultFlagID.PropulsionInverterPowerLimit:
                case ElectricPropulsionFaultFlagID.PropulsionInverterHighTemperatureWarning:
                case ElectricPropulsionFaultFlagID.PropulsionInverterHighTemperature:
                case ElectricPropulsionFaultFlagID.ElectricMachineFault:
                case ElectricPropulsionFaultFlagID.ElectricMachineTemperatureWarning:
                case ElectricPropulsionFaultFlagID.ElectricMachineTemperature:
                case ElectricPropulsionFaultFlagID.ElectricMachineACIsolatorOpen:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.EnergyStorageSystemStatus myEnergyStorageSystemStatus )
        {
            switch ( myEnergyStorageSystemStatus )
            {
                case EnergyStorageSystemStatus.Disconnected:
                case EnergyStorageSystemStatus.Discharging:
                case EnergyStorageSystemStatus.VesselCharging:
                case EnergyStorageSystemStatus.ShoreCharging:
                case EnergyStorageSystemStatus.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.EnergyStorageSystemStatus myEnergyStorageSystemStatus )
        {
            switch ( myEnergyStorageSystemStatus )
            {
                case EnergyStorageSystemStatus.Disconnected:
                case EnergyStorageSystemStatus.Discharging:
                case EnergyStorageSystemStatus.VesselCharging:
                case EnergyStorageSystemStatus.ShoreCharging:
                case EnergyStorageSystemStatus.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.VesselPowerMode myVesselPowerMode )
        {
            switch ( myVesselPowerMode )
            {
                case VesselPowerMode.Diesel:
                case VesselPowerMode.Electric:
                case VesselPowerMode.Generation:
                case VesselPowerMode.Boost:
                case VesselPowerMode.Automatic:
                case VesselPowerMode.HybridGensetNominal:
                case VesselPowerMode.HybridGensetMaximum:
                case VesselPowerMode.Failsafe:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.VesselPowerMode myVesselPowerMode )
        {
            switch ( myVesselPowerMode )
            {
                case VesselPowerMode.Diesel:
                case VesselPowerMode.Electric:
                case VesselPowerMode.Generation:
                case VesselPowerMode.Boost:
                case VesselPowerMode.Automatic:
                case VesselPowerMode.HybridGensetNominal:
                case VesselPowerMode.HybridGensetMaximum:
                case VesselPowerMode.Failsafe:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.PropulsionLinePowerMode myPropulsionLinePowerMode )
        {
            switch ( myPropulsionLinePowerMode )
            {
                case PropulsionLinePowerMode.Diesel:
                case PropulsionLinePowerMode.Electric:
                case PropulsionLinePowerMode.Generation:
                case PropulsionLinePowerMode.Boost:
                case PropulsionLinePowerMode.EngagingDiesel:
                case PropulsionLinePowerMode.EngagingElectric:
                case PropulsionLinePowerMode.EngagingGeneration:
                case PropulsionLinePowerMode.EngagingBoost:
                case PropulsionLinePowerMode.EngagingFailsafe:
                case PropulsionLinePowerMode.Failsafe:
                case PropulsionLinePowerMode.Error:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.PropulsionLinePowerMode myPropulsionLinePowerMode )
        {
            switch ( myPropulsionLinePowerMode )
            {
                case PropulsionLinePowerMode.Diesel:
                case PropulsionLinePowerMode.Electric:
                case PropulsionLinePowerMode.Generation:
                case PropulsionLinePowerMode.Boost:
                case PropulsionLinePowerMode.EngagingDiesel:
                case PropulsionLinePowerMode.EngagingElectric:
                case PropulsionLinePowerMode.EngagingGeneration:
                case PropulsionLinePowerMode.EngagingBoost:
                case PropulsionLinePowerMode.EngagingFailsafe:
                case PropulsionLinePowerMode.Failsafe:
                case PropulsionLinePowerMode.Error:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.ShoreChargingPlugState myShoreChargingPlugState )
        {
            switch ( myShoreChargingPlugState )
            {
                case ShoreChargingPlugState.PlugNotConnected:
                case ShoreChargingPlugState.PlugConnected:
                case ShoreChargingPlugState.PlugConnectedAndLockInProgress:
                case ShoreChargingPlugState.PlugConnectedAndLocked:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.ShoreChargingPlugState myShoreChargingPlugState )
        {
            switch ( myShoreChargingPlugState )
            {
                case ShoreChargingPlugState.PlugNotConnected:
                case ShoreChargingPlugState.PlugConnected:
                case ShoreChargingPlugState.PlugConnectedAndLockInProgress:
                case ShoreChargingPlugState.PlugConnectedAndLocked:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.ShoreChargingFaultsFlagID myShoreChargingFaultsFlagID )
        {
            switch ( myShoreChargingFaultsFlagID )
            {
                case ShoreChargingFaultsFlagID.PlugFault:
                case ShoreChargingFaultsFlagID.LockFault:
                case ShoreChargingFaultsFlagID.EVSEFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.ShoreChargingFaultsFlagID myShoreChargingFaultsFlagID )
        {
            switch ( myShoreChargingFaultsFlagID )
            {
                case ShoreChargingFaultsFlagID.PlugFault:
                case ShoreChargingFaultsFlagID.LockFault:
                case ShoreChargingFaultsFlagID.EVSEFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.ShoreChargingChargeState myShoreChargingChargeState )
        {
            switch ( myShoreChargingChargeState )
            {
                case ShoreChargingChargeState.Idle:
                case ShoreChargingChargeState.SignalToConnectPlug:
                case ShoreChargingChargeState.ConnectedWithPermissionToCharge:
                case ShoreChargingChargeState.ConnectedAwaitingPermissionToCharge:
                case ShoreChargingChargeState.LockedAndStartCharging:
                case ShoreChargingChargeState.LockedAndCharging:
                case ShoreChargingChargeState.LockedAndChargingComplete:
                case ShoreChargingChargeState.LockedAndStopCharging:
                case ShoreChargingChargeState.SignalToRemovePlugAndChargingComplete:
                case ShoreChargingChargeState.SignalToRemovePlugAndChargingStopped:
                case ShoreChargingChargeState.ChargingFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.ShoreChargingChargeState myShoreChargingChargeState )
        {
            switch ( myShoreChargingChargeState )
            {
                case ShoreChargingChargeState.Idle:
                case ShoreChargingChargeState.SignalToConnectPlug:
                case ShoreChargingChargeState.ConnectedWithPermissionToCharge:
                case ShoreChargingChargeState.ConnectedAwaitingPermissionToCharge:
                case ShoreChargingChargeState.LockedAndStartCharging:
                case ShoreChargingChargeState.LockedAndCharging:
                case ShoreChargingChargeState.LockedAndChargingComplete:
                case ShoreChargingChargeState.LockedAndStopCharging:
                case ShoreChargingChargeState.SignalToRemovePlugAndChargingComplete:
                case ShoreChargingChargeState.SignalToRemovePlugAndChargingStopped:
                case ShoreChargingChargeState.ChargingFault:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.ElectricConverterFunction myElectricConverterFunction )
        {
            switch ( myElectricConverterFunction )
            {
                case ElectricConverterFunction.Propulsion:
                case ElectricConverterFunction.Battery:
                case ElectricConverterFunction.Genset:
                case ElectricConverterFunction.House:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.ElectricConverterFunction myElectricConverterFunction )
        {
            switch ( myElectricConverterFunction )
            {
                case ElectricConverterFunction.Propulsion:
                case ElectricConverterFunction.Battery:
                case ElectricConverterFunction.Genset:
                case ElectricConverterFunction.House:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.BatteryChargeLevel myBatteryChargeLevel )
        {
            switch ( myBatteryChargeLevel )
            {
                case BatteryChargeLevel.High:
                case BatteryChargeLevel.Medium:
                case BatteryChargeLevel.Low:
                case BatteryChargeLevel.Invalid:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.BatteryChargeLevel myBatteryChargeLevel )
        {
            switch ( myBatteryChargeLevel )
            {
                case BatteryChargeLevel.High:
                case BatteryChargeLevel.Medium:
                case BatteryChargeLevel.Low:
                case BatteryChargeLevel.Invalid:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.ShaftBrakeStatus myShaftBrakeStatus )
        {
            switch ( myShaftBrakeStatus )
            {
                case ShaftBrakeStatus.Active:
                case ShaftBrakeStatus.Inhibited:
                case ShaftBrakeStatus.Failed:
                case ShaftBrakeStatus.Inactive:
                case ShaftBrakeStatus.Error:
                case ShaftBrakeStatus.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.ShaftBrakeStatus myShaftBrakeStatus )
        {
            switch ( myShaftBrakeStatus )
            {
                case ShaftBrakeStatus.Active:
                case ShaftBrakeStatus.Inhibited:
                case ShaftBrakeStatus.Failed:
                case ShaftBrakeStatus.Inactive:
                case ShaftBrakeStatus.Error:
                case ShaftBrakeStatus.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.ElectricalSystemStartStopStatus myElectricalSystemStartStopStatus )
        {
            switch ( myElectricalSystemStartStopStatus )
            {
                case ElectricalSystemStartStopStatus.None:
                case ElectricalSystemStartStopStatus.SwitchboardStartInitiated:
                case ElectricalSystemStartStopStatus.GensetStartInitiated:
                case ElectricalSystemStartStopStatus.GensetStartGensetWarmingUp:
                case ElectricalSystemStartStopStatus.GensetStartGensetReadyToLoad:
                case ElectricalSystemStartStopStatus.GensetStartGensetOnline:
                case ElectricalSystemStartStopStatus.GensetStartHotelStarting:
                case ElectricalSystemStartStopStatus.GensetStartHotelOnline:
                case ElectricalSystemStartStopStatus.StopInProgress:
                case ElectricalSystemStartStopStatus.SwitchboardStartBatteriesOnline:
                case ElectricalSystemStartStopStatus.SwitchboardStartHotelStarting:
                case ElectricalSystemStartStopStatus.SwitchboardStartHotelOnline:
                case ElectricalSystemStartStopStatus.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.ElectricalSystemStartStopStatus myElectricalSystemStartStopStatus )
        {
            switch ( myElectricalSystemStartStopStatus )
            {
                case ElectricalSystemStartStopStatus.None:
                case ElectricalSystemStartStopStatus.SwitchboardStartInitiated:
                case ElectricalSystemStartStopStatus.GensetStartInitiated:
                case ElectricalSystemStartStopStatus.GensetStartGensetWarmingUp:
                case ElectricalSystemStartStopStatus.GensetStartGensetReadyToLoad:
                case ElectricalSystemStartStopStatus.GensetStartGensetOnline:
                case ElectricalSystemStartStopStatus.GensetStartHotelStarting:
                case ElectricalSystemStartStopStatus.GensetStartHotelOnline:
                case ElectricalSystemStartStopStatus.StopInProgress:
                case ElectricalSystemStartStopStatus.SwitchboardStartBatteriesOnline:
                case ElectricalSystemStartStopStatus.SwitchboardStartHotelStarting:
                case ElectricalSystemStartStopStatus.SwitchboardStartHotelOnline:
                case ElectricalSystemStartStopStatus.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.ElectricalSystemPowerMode myElectricalSystemPowerMode )
        {
            switch ( myElectricalSystemPowerMode )
            {
                case ElectricalSystemPowerMode.Off:
                case ElectricalSystemPowerMode.Electric:
                case ElectricalSystemPowerMode.GensetNominal:
                case ElectricalSystemPowerMode.GensetMaximum:
                case ElectricalSystemPowerMode.DieselElectric:
                case ElectricalSystemPowerMode.EngagingOff:
                case ElectricalSystemPowerMode.EngagingElectric:
                case ElectricalSystemPowerMode.EngagingGensetNominal:
                case ElectricalSystemPowerMode.EngagingGensetMaximum:
                case ElectricalSystemPowerMode.EngagingDieselElectric:
                case ElectricalSystemPowerMode.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.ElectricalSystemPowerMode myElectricalSystemPowerMode )
        {
            switch ( myElectricalSystemPowerMode )
            {
                case ElectricalSystemPowerMode.Off:
                case ElectricalSystemPowerMode.Electric:
                case ElectricalSystemPowerMode.GensetNominal:
                case ElectricalSystemPowerMode.GensetMaximum:
                case ElectricalSystemPowerMode.DieselElectric:
                case ElectricalSystemPowerMode.EngagingOff:
                case ElectricalSystemPowerMode.EngagingElectric:
                case ElectricalSystemPowerMode.EngagingGensetNominal:
                case ElectricalSystemPowerMode.EngagingGensetMaximum:
                case ElectricalSystemPowerMode.EngagingDieselElectric:
                case ElectricalSystemPowerMode.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.XCTypes.BreakerState myBreakerState )
        {
            switch ( myBreakerState )
            {
                case BreakerState.Open:
                case BreakerState.Closed:
                case BreakerState.Tripped:
                case BreakerState.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.XCTypes.BreakerState myBreakerState )
        {
            switch ( myBreakerState )
            {
                case BreakerState.Open:
                case BreakerState.Closed:
                case BreakerState.Tripped:
                case BreakerState.NotFitted:
                    return true;
                default:
                    return false;
            }
        }

    }

    // Enums

    // A discrete value. Discrete values are used to represent parameters that may
    // be in error or may not be installed, and to represent commands that may be omitted.
    public enum Discrete : uint
    {
        [Description("Off")]
        // Disabled/Off/Passive
        Off = 0,
        [Description("On")]
        // Enabled/On/Active
        On = 1,
        [Description("Error")]
        // Error indicator
        Error = 2,
        [Description("Not Fitted")]
        // Not available or not installed
        NotFitted = 3,
    };

    public static class DiscreteExtensions
    {
        public static string ToString(this Discrete entry)
        {
            switch (entry)
            {
                case Discrete.Off:
                    return "Off";
                case Discrete.On:
                    return "On";
                case Discrete.Error:
                    return "Error";
                case Discrete.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum MonitoredStatus : uint
    {
        [Description("Warning")]
        // 0x1
        Warning = 1,
        [Description("Alarm")]
        // 0x2
        Alarm = 2,
        [Description("OK")]
        // 0x3: May also represent Not Fitted
        OK = 3,
    };

    public static class MonitoredStatusExtensions
    {
        public static string ToString(this MonitoredStatus entry)
        {
            switch (entry)
            {
                case MonitoredStatus.Warning:
                    return "Warning";
                case MonitoredStatus.Alarm:
                    return "Alarm";
                case MonitoredStatus.OK:
                    return "OK";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum OperationalStatus : uint
    {
        [Description("Offline")]
        // 0x0
        Offline = 0,
        [Description("Pending Online")]
        PendingOnline = 1,
        [Description("Online")]
        Online = 2,
        [Description("Pending Offline")]
        PendingOffline = 3,
        [Description("Not Fitted")]
        // 0xf
        NotFitted = 15,
        [Description("Invalid")]
        // 0xe
        Invalid = 14,
    };

    public static class OperationalStatusExtensions
    {
        public static string ToString(this OperationalStatus entry)
        {
            switch (entry)
            {
                case OperationalStatus.Offline:
                    return "Offline";
                case OperationalStatus.PendingOnline:
                    return "Pending Online";
                case OperationalStatus.Online:
                    return "Online";
                case OperationalStatus.PendingOffline:
                    return "Pending Offline";
                case OperationalStatus.Invalid:
                    return "Invalid";
                case OperationalStatus.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum GensetStatus : uint
    {
        [Description("Offline")]
        // 0x0
        Offline = 0,
        [Description("Starting Diesel")]
        StartingDiesel = 1,
        [Description("Online")]
        Online = 2,
        [Description("Stopping Diesel")]
        StoppingDiesel = 3,
        [Description("Ready To Start")]
        ReadyToStart = 4,
        [Description("Tripped")]
        Tripped = 5,
        [Description("Ramping Down Diesel")]
        RampingDownDiesel = 6,
        [Description("Starting Inverter")]
        StartingInverter = 7,
        [Description("Stopping Inverter")]
        StoppingInverter = 8,
        [Description("Not Fitted")]
        // 0xf
        NotFitted = 15,
        [Description("Invalid")]
        // 0xe
        Invalid = 14,
    };

    public static class GensetStatusExtensions
    {
        public static string ToString(this GensetStatus entry)
        {
            switch (entry)
            {
                case GensetStatus.Offline:
                    return "Offline";
                case GensetStatus.StartingDiesel:
                    return "Starting Diesel";
                case GensetStatus.Online:
                    return "Online";
                case GensetStatus.StoppingDiesel:
                    return "Stopping Diesel";
                case GensetStatus.ReadyToStart:
                    return "Ready To Start";
                case GensetStatus.Tripped:
                    return "Tripped";
                case GensetStatus.RampingDownDiesel:
                    return "Ramping Down Diesel";
                case GensetStatus.StartingInverter:
                    return "Starting Inverter";
                case GensetStatus.StoppingInverter:
                    return "Stopping Inverter";
                case GensetStatus.Invalid:
                    return "Invalid";
                case GensetStatus.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ElectricPropulsionStatus : uint
    {
        [Description("Offline")]
        // 0x0
        Offline = 0,
        [Description("Pending Online")]
        PendingOnline = 1,
        [Description("Running")]
        Running = 2,
        [Description("Pending Offline")]
        PendingOffline = 3,
        [Description("Ready To Start")]
        ReadyToStart = 4,
        [Description("Tripped")]
        Tripped = 5,
        [Description("Not Fitted")]
        // 0xf
        NotFitted = 15,
        [Description("Invalid")]
        // 0xe
        Invalid = 14,
    };

    public static class ElectricPropulsionStatusExtensions
    {
        public static string ToString(this ElectricPropulsionStatus entry)
        {
            switch (entry)
            {
                case ElectricPropulsionStatus.Offline:
                    return "Offline";
                case ElectricPropulsionStatus.PendingOnline:
                    return "Pending Online";
                case ElectricPropulsionStatus.Running:
                    return "Running";
                case ElectricPropulsionStatus.PendingOffline:
                    return "Pending Offline";
                case ElectricPropulsionStatus.ReadyToStart:
                    return "Ready To Start";
                case ElectricPropulsionStatus.Tripped:
                    return "Tripped";
                case ElectricPropulsionStatus.Invalid:
                    return "Invalid";
                case ElectricPropulsionStatus.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum HouseLoadStatus : uint
    {
        [Description("Offline")]
        // 0x0
        Offline = 0,
        [Description("Starting In Grid Mode")]
        StartingInGridMode = 1,
        [Description("Online In Grid Mode")]
        OnlineInGridMode = 2,
        [Description("Stopping In Grid Mode")]
        StoppingInGridMode = 3,
        [Description("Ready To Start")]
        ReadyToStart = 4,
        [Description("Tripped")]
        Tripped = 5,
        [Description("Starting In Shore Mode")]
        StartingInShoreMode = 6,
        [Description("Online In Shore Mode")]
        OnlineInShoreMode = 7,
        [Description("Stopping In Shore Mode")]
        StoppingInShoreMode = 8,
        [Description("Not Fitted")]
        // 0xf
        NotFitted = 15,
        [Description("Invalid")]
        // 0xe
        Invalid = 14,
    };

    public static class HouseLoadStatusExtensions
    {
        public static string ToString(this HouseLoadStatus entry)
        {
            switch (entry)
            {
                case HouseLoadStatus.Offline:
                    return "Offline";
                case HouseLoadStatus.StartingInGridMode:
                    return "Starting In Grid Mode";
                case HouseLoadStatus.OnlineInGridMode:
                    return "Online In Grid Mode";
                case HouseLoadStatus.StoppingInGridMode:
                    return "Stopping In Grid Mode";
                case HouseLoadStatus.ReadyToStart:
                    return "Ready To Start";
                case HouseLoadStatus.Tripped:
                    return "Tripped";
                case HouseLoadStatus.StartingInShoreMode:
                    return "Starting In Shore Mode";
                case HouseLoadStatus.OnlineInShoreMode:
                    return "Online In Shore Mode";
                case HouseLoadStatus.StoppingInShoreMode:
                    return "Stopping In Shore Mode";
                case HouseLoadStatus.Invalid:
                    return "Invalid";
                case HouseLoadStatus.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum BatteryStringGroupStatus : uint
    {
        [Description("Offline")]
        // 0x0
        Offline = 0,
        [Description("Converter Starting")]
        ConverterStarting = 1,
        [Description("Online")]
        Online = 2,
        [Description("Converter Stopping")]
        ConverterStopping = 3,
        [Description("Ready To Start")]
        ReadyToStart = 4,
        [Description("Tripped")]
        Tripped = 5,
        [Description("ESS Starting")]
        ESSStarting = 6,
        [Description("ESS Stopping")]
        ESSStopping = 7,
        [Description("Ramping Down Current")]
        RampingDownCurrent = 8,
        [Description("Standby")]
        Standby = 9,
        [Description("Not Fitted")]
        // 0xf
        NotFitted = 15,
        [Description("Invalid")]
        // 0xe
        Invalid = 14,
    };

    public static class BatteryStringGroupStatusExtensions
    {
        public static string ToString(this BatteryStringGroupStatus entry)
        {
            switch (entry)
            {
                case BatteryStringGroupStatus.Offline:
                    return "Offline";
                case BatteryStringGroupStatus.ConverterStarting:
                    return "Converter Starting";
                case BatteryStringGroupStatus.Online:
                    return "Online";
                case BatteryStringGroupStatus.ConverterStopping:
                    return "Converter Stopping";
                case BatteryStringGroupStatus.ReadyToStart:
                    return "Ready To Start";
                case BatteryStringGroupStatus.Tripped:
                    return "Tripped";
                case BatteryStringGroupStatus.ESSStarting:
                    return "ESS Starting";
                case BatteryStringGroupStatus.ESSStopping:
                    return "ESS Stopping";
                case BatteryStringGroupStatus.RampingDownCurrent:
                    return "Ramping Down Current";
                case BatteryStringGroupStatus.Standby:
                    return "Standby";
                case BatteryStringGroupStatus.Invalid:
                    return "Invalid";
                case BatteryStringGroupStatus.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Function used in ISO11783 Names
    public enum Function : uint
    {
        [Description("Station")]
        // 0xc8: Non-XCI station
        Station = 200,
        [Description("Waterjet Controller")]
        // Module controlling a waterjet
        WaterjetController = 201,
        [Description("Engine Controller")]
        // Module controlling an engine
        EngineController = 202,
        [Description("External Control Interface")]
        // External control interface
        ExternalControlInterface = 203,
        [Description("JETanchor")]
        // JETanchor control module
        JETanchor = 204,
        [Description("Advanced Control Interface")]
        // MECS ACI module
        AdvancedControlInterface = 205,
        [Description("Electrical System Interface")]
        // Electrical system interface
        ElectricalSystemInterface = 206,
        [Description("Electric Powertrain")]
        // System controlling Electric Machines, Inverters, AC-Isolators and other Electric Propulsion functions
        ElectricPowertrain = 207,
        [Description("High Voltage Power System")]
        // System containing DC-Link and attached modules, such as Batteries, Shore Charging, etc
        HighVoltagePowerSystem = 208,
        [Description("Electrical System Alarm Controller")]
        // Reports and controls alarms relating to the Electrical System 
        ElectricalSystemAlarmController = 209,
        [Description("Invalid")]
        // 0xff: Invalid value used internally by software
        Invalid = 255,
    };

    public static class FunctionExtensions
    {
        public static string ToString(this Function entry)
        {
            switch (entry)
            {
                case Function.Station:
                    return "Station";
                case Function.WaterjetController:
                    return "Waterjet Controller";
                case Function.EngineController:
                    return "Engine Controller";
                case Function.ExternalControlInterface:
                    return "External Control Interface";
                case Function.JETanchor:
                    return "JETanchor";
                case Function.AdvancedControlInterface:
                    return "Advanced Control Interface";
                case Function.ElectricalSystemInterface:
                    return "Electrical System Interface";
                case Function.ElectricPowertrain:
                    return "Electric Powertrain";
                case Function.HighVoltagePowerSystem:
                    return "High Voltage Power System";
                case Function.ElectricalSystemAlarmController:
                    return "Electrical System Alarm Controller";
                case Function.Invalid:
                    return "Invalid";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Represents the demanded gear and the current gear the transmission is
    // in.
    public enum TransmissionGear : uint
    {
        [Description("Unknown")]
        // The gear is temporarily unknown.
        Unknown = 0,
        [Description("Reverse")]
        // The first or main reverse gear.
        Reverse = 1,
        [Description("Reverse 2")]
        // The second reverse gear, if any.
        Reverse2 = 2,
        [Description("Neutral")]
        // Transmission disengaged.
        Neutral = 3,
        [Description("Drive")]
        // The first or main drive gear.
        Drive = 4,
        [Description("Drive 2")]
        // The second drive gear, if any.
        Drive2 = 5,
        [Description("Error")]
        // The transmission gear is invalid or inconsistent.
        Error = 6,
        [Description("Not Fitted")]
        // No transmission gearbox is fitted.
        NotFitted = 7,
    };

    public static class TransmissionGearExtensions
    {
        public static string ToString(this TransmissionGear entry)
        {
            switch (entry)
            {
                case TransmissionGear.Unknown:
                    return "Unknown";
                case TransmissionGear.Reverse:
                    return "Reverse";
                case TransmissionGear.Reverse2:
                    return "Reverse 2";
                case TransmissionGear.Neutral:
                    return "Neutral";
                case TransmissionGear.Drive:
                    return "Drive";
                case TransmissionGear.Drive2:
                    return "Drive 2";
                case TransmissionGear.Error:
                    return "Error";
                case TransmissionGear.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Provides detail about the transmission interlocks currently present.
    public enum ShiftDetail : uint
    {
        [Description("Shifted")]
        // 0x0: The transmission is in the currently demanded position.
        Shifted = 0,
        [Description("OK")]
        // 0x1: The requested shift is OK. The transmission is currently shifting.
        OK = 1,
        [Description("No Gearbox")]
        // 0x20: The system has no transmission.
        NoGearbox = 32,
        [Description("Unknown Position")]
        // The current transmission position is unknown.
        UnknownPosition = 33,
        [Description("Inhibited")]
        // The transmission has denied the change.
        Inhibited = 34,
        [Description("Local Control")]
        // The engine is currently under local control and does not allow transmission changes.
        LocalControl = 35,
        [Description("Invalid Demands")]
        // The current throttle demands are unknown and cannot be checked.
        InvalidDemands = 36,
        [Description("Invalid Transition")]
        // An invalid transition such as from drive to reverse has been requested.
        InvalidTransition = 37,
        [Description("Throttle High")]
        // The throttle demand is too high.
        ThrottleHigh = 38,
        [Description("Invalid Gear")]
        // The requested gear is invalid.
        InvalidGear = 39,
        [Description("Not In Control")]
        // The external controller is not in control and cannot change the gearbox.
        NotInControl = 40,
        [Description("Not Zero")]
        // The current reverse demand is not zero - not implemented in AVX.
        NotZero = 41,
        [Description("Local")]
        // The XCI is in local control and does not allow transmission changes - not implemented in AVX.
        Local = 42,
        [Description("Forced Local")]
        // The XCI is in local control and does not allow transmission changes - not implemented in AVX.
        ForcedLocal = 43,
        [Description("Test")]
        // The XCI is in test mode and does not allow transmission changes - not implemented in AVX.
        Test = 44,
        [Description("On DPI")]
        // The waterjet is under DPI control and does not allow transmission changes.
        OnDPI = 45,
        [Description("On ACP")]
        // The waterjet is under ACP override control and does not allow transmission changes - not implemented in AVX.
        OnACP = 46,
        [Description("In Backup")]
        // The waterjet is in backup mode and does not accept transmission changes from the remote system.
        InBackup = 47,
        [Description("Denied")]
        // 0x3f: Shifting is not allowed for some other reason.
        Denied = 63,
        [Description("Unknown")]
        // 0x40: The current reason is unknown.
        Unknown = 64,
    };

    public static class ShiftDetailExtensions
    {
        public static string ToString(this ShiftDetail entry)
        {
            switch (entry)
            {
                case ShiftDetail.Shifted:
                    return "Shifted";
                case ShiftDetail.OK:
                    return "OK";
                case ShiftDetail.NoGearbox:
                    return "No Gearbox";
                case ShiftDetail.UnknownPosition:
                    return "Unknown Position";
                case ShiftDetail.Inhibited:
                    return "Inhibited";
                case ShiftDetail.LocalControl:
                    return "Local Control";
                case ShiftDetail.InvalidDemands:
                    return "Invalid Demands";
                case ShiftDetail.InvalidTransition:
                    return "Invalid Transition";
                case ShiftDetail.ThrottleHigh:
                    return "Throttle High";
                case ShiftDetail.InvalidGear:
                    return "Invalid Gear";
                case ShiftDetail.NotInControl:
                    return "Not In Control";
                case ShiftDetail.NotZero:
                    return "Not Zero";
                case ShiftDetail.Local:
                    return "Local";
                case ShiftDetail.ForcedLocal:
                    return "Forced Local";
                case ShiftDetail.Test:
                    return "Test";
                case ShiftDetail.OnDPI:
                    return "On DPI";
                case ShiftDetail.OnACP:
                    return "On ACP";
                case ShiftDetail.InBackup:
                    return "In Backup";
                case ShiftDetail.Denied:
                    return "Denied";
                case ShiftDetail.Unknown:
                    return "Unknown";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Represents the direction of a shaft referenced to the waterjet. Coupled
    // with a shaft speed.
    public enum ShaftDirection : uint
    {
        [Description("Unknown")]
        // The sensor is not designed to detect shaft direction.
        Unknown = 0,
        [Description("Reverse")]
        // The shaft is spinning in reverse. The waterjet is not developing thrust.
        Reverse = 1,
        [Description("Stopped")]
        // The shaft is currently stopped. The corresponding shaft speed will be zero.
        Stopped = 2,
        [Description("Forward")]
        // The shaft is spinning in the forward direction. The waterjet may be developing thrust.
        Forward = 3,
        [Description("Error")]
        // Reserved
        Error = 4,
        [Description("Not Fitted")]
        // No sensor is fitted to this shaft.
        NotFitted = 5,
    };

    public static class ShaftDirectionExtensions
    {
        public static string ToString(this ShaftDirection entry)
        {
            switch (entry)
            {
                case ShaftDirection.Unknown:
                    return "Unknown";
                case ShaftDirection.Reverse:
                    return "Reverse";
                case ShaftDirection.Stopped:
                    return "Stopped";
                case ShaftDirection.Forward:
                    return "Forward";
                case ShaftDirection.Error:
                    return "Error";
                case ShaftDirection.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Represents the source of a power supply.
    public enum SupplySource : uint
    {
        [Description("Unknown")]
        // The power source is unknown.
        Unknown = 0,
        [Description("A")]
        // The source is the A or primary input to this module.
        A = 1,
        [Description("B")]
        // The source is the B or secondary input to this module.
        B = 2,
        [Description("Feed")]
        // The source is from an internal feed derived from A and/or B.
        Feed = 3,
        [Description("Reserved 1")]
        // Reserved for future use.
        Reserved1 = 4,
        [Description("Reserved 2")]
        // Reserved for future use.
        Reserved2 = 5,
    };

    public static class SupplySourceExtensions
    {
        public static string ToString(this SupplySource entry)
        {
            switch (entry)
            {
                case SupplySource.Unknown:
                    return "Unknown";
                case SupplySource.A:
                    return "A";
                case SupplySource.B:
                    return "B";
                case SupplySource.Feed:
                    return "Feed";
                case SupplySource.Reserved1:
                    return "Reserved 1";
                case SupplySource.Reserved2:
                    return "Reserved 2";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Provides further detail about the transfer state over and above
    // the `Transfer OK` field.
    public enum TransferDetail : uint
    {
        [Description("In Control")]
        // The gateway is currently in control
        InControl = 0,
        [Description("Matched")]
        // 0x10: The external controller demands match those of the currently in control module. The external controller may take control.
        Matched = 16,
        [Description("At Zero Speed")]
        // The external controller demands are for zero speed. The external controller may take control.
        AtZeroSpeed = 17,
        [Description("Matched Heading And Velocity")]
        // The external controller demands for heading and velocity match those of the vessel. The external controller may take control.
        MatchedHeadingAndVelocity = 18,
        [Description("Prohibited")]
        // 0x20: The external controller is not allowed to take control under any circumstances. External control may be configured off.
        Prohibited = 32,
        [Description("Currently Changing")]
        // Control is currently changing from one module to another. Try again in 1 s.
        CurrentlyChanging = 33,
        [Description("Currently In Conflict")]
        // More than one module claims to be in control. Wait 1 s for the problem to correct.
        CurrentlyInConflict = 34,
        [Description("Invalid Demands")]
        // Transfer cannot occur because one or more of the external demands is missing, in error, or otherwise invalid
        InvalidDemands = 35,
        [Description("In Backup")]
        // The system is in backup. Exit backup before taking control
        InBackup = 36,
        [Description("Other Is Locked")]
        // The in control module is currently locked. Unlock it before transferring
        OtherIsLocked = 37,
        [Description("Incorrect Demands")]
        // The current demands are not at zero speed, do not match the in control station, or are in some other way inappropriate for transfer.
        IncorrectDemands = 38,
        [Description("Reverse Non-Zero")]
        // The reverse demand is not at zero speed.
        ReverseNonZero = 39,
        [Description("Throttle High")]
        // The throttle demand is too high for transfer.
        ThrottleHigh = 40,
        [Description("Alarm Present")]
        // There is an alarm present blocking transfer.
        AlarmPresent = 41,
        [Description("Denied")]
        // 0x3f: Transfer is not allowed for some other reason
        Denied = 63,
        [Description("Unknown")]
        // 0x40: The current transfer state is unknown. Wait 1 s.
        Unknown = 64,
    };

    public static class TransferDetailExtensions
    {
        public static string ToString(this TransferDetail entry)
        {
            switch (entry)
            {
                case TransferDetail.InControl:
                    return "In Control";
                case TransferDetail.Matched:
                    return "Matched";
                case TransferDetail.AtZeroSpeed:
                    return "At Zero Speed";
                case TransferDetail.MatchedHeadingAndVelocity:
                    return "Matched Heading And Velocity";
                case TransferDetail.Prohibited:
                    return "Prohibited";
                case TransferDetail.CurrentlyChanging:
                    return "Currently Changing";
                case TransferDetail.CurrentlyInConflict:
                    return "Currently In Conflict";
                case TransferDetail.InvalidDemands:
                    return "Invalid Demands";
                case TransferDetail.InBackup:
                    return "In Backup";
                case TransferDetail.OtherIsLocked:
                    return "Other Is Locked";
                case TransferDetail.IncorrectDemands:
                    return "Incorrect Demands";
                case TransferDetail.ReverseNonZero:
                    return "Reverse Non-Zero";
                case TransferDetail.ThrottleHigh:
                    return "Throttle High";
                case TransferDetail.AlarmPresent:
                    return "Alarm Present";
                case TransferDetail.Denied:
                    return "Denied";
                case TransferDetail.Unknown:
                    return "Unknown";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // The severity of an alarm.
    public enum AlarmSeverity : uint
    {
        [Description("Excursion")]
        // 0x2: Internal alarm. Represents an early warning of a condition that may later be promoted to a audible alarm.
        Excursion = 2,
        [Description("Caution")]
        // 0x5: Shown but not sounded
        Caution = 5,
        [Description("Warning")]
        // 0x8: Shown and sounds for a short time
        Warning = 8,
        [Description("Alarm")]
        // 0xb: Shows and keeps sounding
        Alarm = 11,
    };

    public static class AlarmSeverityExtensions
    {
        public static string ToString(this AlarmSeverity entry)
        {
            switch (entry)
            {
                case AlarmSeverity.Excursion:
                    return "Excursion";
                case AlarmSeverity.Caution:
                    return "Caution";
                case AlarmSeverity.Warning:
                    return "Warning";
                case AlarmSeverity.Alarm:
                    return "Alarm";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Provides detail on the Advanced Control mode.
    public enum AdvancedControlMode : uint
    {
        [Description("Not In Control")]
        // 0x1: The Advanced Controls are not in control.
        NotInControl = 1,
        [Description("Velocity Mode")]
        // 0x2: The Advanced Controls are controlling in velocity mode.
        VelocityMode = 2,
        [Description("Station Keeping")]
        // 0x4: The Advanced Controls are controlling in station keeping mode.
        StationKeeping = 4,
        [Description("Virtual Anchor")]
        // 0x5: The Advanced Controls are controlling in virtual anchor mode.
        VirtualAnchor = 5,
        [Description("Vessel Heading And Velocity")]
        // 0xe: The Advanced Controls are controlling in vessel heading and velocity mode.
        VesselHeadingAndVelocity = 14,
        [Description("Vessel Thrust Limbo")]
        // 0x11: The Advanced Controls are controlling in a zero thrust mode due to a limbo state on controller.
        VesselThrustLimbo = 17,
        [Description("Unknown")]
        // 0xff: The Advanced Controls mode is unknown.
        Unknown = 255,
    };

    public static class AdvancedControlModeExtensions
    {
        public static string ToString(this AdvancedControlMode entry)
        {
            switch (entry)
            {
                case AdvancedControlMode.NotInControl:
                    return "Not In Control";
                case AdvancedControlMode.VelocityMode:
                    return "Velocity Mode";
                case AdvancedControlMode.StationKeeping:
                    return "Station Keeping";
                case AdvancedControlMode.VirtualAnchor:
                    return "Virtual Anchor";
                case AdvancedControlMode.VesselHeadingAndVelocity:
                    return "Vessel Heading And Velocity";
                case AdvancedControlMode.VesselThrustLimbo:
                    return "Vessel Thrust Limbo";
                case AdvancedControlMode.Unknown:
                    return "Unknown";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Provides detail on the Advanced Control sensors. This is a binary word which can contain any of the following bits.
    public enum SensorStatus : uint
    {
        [Description("None")]
        // 0x0: No flags set.
        None = 0,
        [Description("Sensor Fault")]
        // 0x1: The Advanced Control has a sensor fault. It is not possible to control the vessel with JETanchor if a sensor fault has occurred. See the User Guide for the Control System for a full list of possible causes for the sensor fault.
        SensorFault = 1,
        [Description("Sensor Degraded")]
        // 0x2: The Advanced Control sensor(s) have been degraded. JETanchor is available, but the system's performance is degraded due to low quality or erratic GPS or IMU data. See the User Guide for the Control System for a full list of causes for the sensor degraded.
        SensorDegraded = 2,
        [Description("Sensor Acquiring Lock")]
        // 0x4: The Advanced Control sensor(s) are still trying to acquire lock.
        SensorAcquiringLock = 4,
    };

    public static class SensorStatusExtensions
    {
        public static string ToString(this SensorStatus entry)
        {
            switch (entry)
            {
                case SensorStatus.None:
                    return "None";
                case SensorStatus.SensorFault:
                    return "Sensor Fault";
                case SensorStatus.SensorDegraded:
                    return "Sensor Degraded";
                case SensorStatus.SensorAcquiringLock:
                    return "Sensor Acquiring Lock";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Provides detail on the Advanced Control. This is a binary word which can contain any of the following bits.
    public enum ControlStatus : uint
    {
        [Description("None")]
        // 0x0: No flags set.
        None = 0,
        [Description("Can't Hold Warning")]
        // 0x1: JETanchor is having difficulty holding the vessel within the alarm radius (heading, position or too much effort). See the User Guide for the Control System for a full explanation.
        CantHoldWarning = 1,
        [Description("Can't Hold Alarm")]
        // 0x2: JETanchor cannot hold the vessel within the alarm radius (heading, position or too much effort). See the User Guide for the Control System for a full explanation. Interrogate the alarm system for more information on the axis that cannot hold.
        CantHoldAlarm = 2,
        [Description("Control Fault")]
        // 0x8: The Advanced Control has a control fault. The possible causes are: Missing module; System in backup; OR System in shutdown.
        ControlFault = 8,
    };

    public static class ControlStatusExtensions
    {
        public static string ToString(this ControlStatus entry)
        {
            switch (entry)
            {
                case ControlStatus.None:
                    return "None";
                case ControlStatus.CantHoldWarning:
                    return "Can't Hold Warning";
                case ControlStatus.CantHoldAlarm:
                    return "Can't Hold Alarm";
                case ControlStatus.ControlFault:
                    return "Control Fault";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Provides further detail about the Advanced Control availability
    // over above the `Advanced Control OK` field.
    public enum AdvancedControlDetail : uint
    {
        [Description("Advanced Control OK")]
        // 0x0: The system is available for Advanced Control.
        AdvancedControlOK = 0,
        [Description("Insufficient Propulsion-Lines Available")]
        // 0x1: A minimum of two operational Propulsion-Lines are required for Advanced Control.
        InsufficientPropulsionLinesAvailable = 1,
        [Description("Control Fault")]
        // 0x2: The system is in a state that prevents Advanced Control.
        ControlFault = 2,
        [Description("Sensor Fault")]
        // 0x3: The sensor data is incomplete or faulted.
        SensorFault = 3,
        [Description("DPI Active")]
        // 0x4: The system is already under DPI control.
        DPIActive = 4,
        [Description("API Active")]
        // 0x5: The system is already under autopilot control.
        APIActive = 5,
        [Description("Denied")]
        // 0xfe: Advanced Control is not allowed for some other reason
        Denied = 254,
        [Description("Unknown")]
        // 0xff: The Advanced Control Detail is unknown.
        Unknown = 255,
    };

    public static class AdvancedControlDetailExtensions
    {
        public static string ToString(this AdvancedControlDetail entry)
        {
            switch (entry)
            {
                case AdvancedControlDetail.AdvancedControlOK:
                    return "Advanced Control OK";
                case AdvancedControlDetail.InsufficientPropulsionLinesAvailable:
                    return "Insufficient Propulsion-Lines Available";
                case AdvancedControlDetail.ControlFault:
                    return "Control Fault";
                case AdvancedControlDetail.SensorFault:
                    return "Sensor Fault";
                case AdvancedControlDetail.DPIActive:
                    return "DPI Active";
                case AdvancedControlDetail.APIActive:
                    return "API Active";
                case AdvancedControlDetail.Denied:
                    return "Denied";
                case AdvancedControlDetail.Unknown:
                    return "Unknown";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Electric Machine operating mode.
    public enum ElectricMachineMode : uint
    {
        [Description("Unknown")]
        // The electric machine operating mode is unknown
        Unknown = 0,
        [Description("Off")]
        // The electric machine is off
        Off = 1,
        [Description("RPM")]
        // The electric machine is in RPM (PTI) mode
        RPM = 2,
        [Description("Power")]
        // The electric machine is in Power (PTO) mode
        Power = 3,
        [Description("Not Fitted")]
        // 0x7: An electric machine is not installed
        NotFitted = 7,
    };

    public static class ElectricMachineModeExtensions
    {
        public static string ToString(this ElectricMachineMode entry)
        {
            switch (entry)
            {
                case ElectricMachineMode.Unknown:
                    return "Unknown";
                case ElectricMachineMode.Off:
                    return "Off";
                case ElectricMachineMode.RPM:
                    return "RPM";
                case ElectricMachineMode.Power:
                    return "Power";
                case ElectricMachineMode.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Indicates what faults are currently present in the electrical system.
    public enum ElectricalSystemFaultFlagID : uint
    {
        [Description("Electric Control System Fault")]
        ElectricControlSystemFault = 0,
        [Description("Battery Converter Fault")]
        BatteryConverterFault = 1,
        [Description("Battery Converter Communications")]
        BatteryConverterCommunications = 2,
        [Description("Battery Converter Emergency Stop")]
        BatteryConverterEmergencyStop = 3,
        [Description("Battery Converter Local Control")]
        BatteryConverterLocalControl = 4,
        [Description("Battery Converter High Current")]
        BatteryConverterHighCurrent = 5,
        [Description("Battery Converter High Voltage")]
        BatteryConverterHighVoltage = 6,
        [Description("Battery Converter High Temperature Warning")]
        BatteryConverterHighTemperatureWarning = 7,
        [Description("Battery Converter High Temperature")]
        BatteryConverterHighTemperature = 8,
        [Description("Battery Converter Cooling")]
        BatteryConverterCooling = 9,
        [Description("Battery Fault")]
        BatteryFault = 10,
        [Description("Battery Control System Fault")]
        BatteryControlSystemFault = 11,
        [Description("Battery Communication")]
        BatteryCommunication = 12,
        [Description("Battery Local Control")]
        BatteryLocalControl = 13,
        [Description("Battery Emergency Stop")]
        BatteryEmergencyStop = 14,
        [Description("Battery Interlocked")]
        BatteryInterlocked = 15,
        [Description("Battery High Current Warning")]
        BatteryHighCurrentWarning = 16,
        [Description("Battery High Current")]
        BatteryHighCurrent = 17,
        [Description("Battery Low Voltage")]
        BatteryLowVoltage = 18,
        [Description("Battery High Voltage")]
        BatteryHighVoltage = 19,
        [Description("Battery High Temperature Warning")]
        BatteryHighTemperatureWarning = 20,
        [Description("Battery High Temperature")]
        BatteryHighTemperature = 21,
        [Description("Battery Low Temperature")]
        BatteryLowTemperature = 22,
        [Description("Battery Cooling")]
        BatteryCooling = 23,
        [Description("Battery Fire Detection Fault")]
        BatteryFireDetectionFault = 24,
        [Description("Battery Fire Detected")]
        BatteryFireDetected = 25,
        [Description("Battery Gas Detection Fault")]
        BatteryGasDetectionFault = 26,
        [Description("Battery Gas Detected")]
        BatteryGasDetected = 27,
        [Description("Battery Room Door Open")]
        BatteryRoomDoorOpen = 28,
        [Description("Battery Low State Of Charge")]
        BatteryLowStateOfCharge = 29,
        [Description("Bus Fault")]
        BusFault = 30,
        [Description("Bus High Voltage")]
        BusHighVoltage = 31,
        [Description("Bus Low Voltage")]
        BusLowVoltage = 32,
        [Description("Count")]
        Count = 33,
    };

    public static class ElectricalSystemFaultFlagIDExtensions
    {
        public static string ToString(this ElectricalSystemFaultFlagID entry)
        {
            switch (entry)
            {
                case ElectricalSystemFaultFlagID.ElectricControlSystemFault:
                    return "Electric Control System Fault";
                case ElectricalSystemFaultFlagID.BatteryConverterFault:
                    return "Battery Converter Fault";
                case ElectricalSystemFaultFlagID.BatteryConverterCommunications:
                    return "Battery Converter Communications";
                case ElectricalSystemFaultFlagID.BatteryConverterEmergencyStop:
                    return "Battery Converter Emergency Stop";
                case ElectricalSystemFaultFlagID.BatteryConverterLocalControl:
                    return "Battery Converter Local Control";
                case ElectricalSystemFaultFlagID.BatteryConverterHighCurrent:
                    return "Battery Converter High Current";
                case ElectricalSystemFaultFlagID.BatteryConverterHighVoltage:
                    return "Battery Converter High Voltage";
                case ElectricalSystemFaultFlagID.BatteryConverterHighTemperatureWarning:
                    return "Battery Converter High Temperature Warning";
                case ElectricalSystemFaultFlagID.BatteryConverterHighTemperature:
                    return "Battery Converter High Temperature";
                case ElectricalSystemFaultFlagID.BatteryConverterCooling:
                    return "Battery Converter Cooling";
                case ElectricalSystemFaultFlagID.BatteryFault:
                    return "Battery Fault";
                case ElectricalSystemFaultFlagID.BatteryControlSystemFault:
                    return "Battery Control System Fault";
                case ElectricalSystemFaultFlagID.BatteryCommunication:
                    return "Battery Communication";
                case ElectricalSystemFaultFlagID.BatteryLocalControl:
                    return "Battery Local Control";
                case ElectricalSystemFaultFlagID.BatteryEmergencyStop:
                    return "Battery Emergency Stop";
                case ElectricalSystemFaultFlagID.BatteryInterlocked:
                    return "Battery Interlocked";
                case ElectricalSystemFaultFlagID.BatteryHighCurrentWarning:
                    return "Battery High Current Warning";
                case ElectricalSystemFaultFlagID.BatteryHighCurrent:
                    return "Battery High Current";
                case ElectricalSystemFaultFlagID.BatteryLowVoltage:
                    return "Battery Low Voltage";
                case ElectricalSystemFaultFlagID.BatteryHighVoltage:
                    return "Battery High Voltage";
                case ElectricalSystemFaultFlagID.BatteryHighTemperatureWarning:
                    return "Battery High Temperature Warning";
                case ElectricalSystemFaultFlagID.BatteryHighTemperature:
                    return "Battery High Temperature";
                case ElectricalSystemFaultFlagID.BatteryLowTemperature:
                    return "Battery Low Temperature";
                case ElectricalSystemFaultFlagID.BatteryCooling:
                    return "Battery Cooling";
                case ElectricalSystemFaultFlagID.BatteryFireDetectionFault:
                    return "Battery Fire Detection Fault";
                case ElectricalSystemFaultFlagID.BatteryFireDetected:
                    return "Battery Fire Detected";
                case ElectricalSystemFaultFlagID.BatteryGasDetectionFault:
                    return "Battery Gas Detection Fault";
                case ElectricalSystemFaultFlagID.BatteryGasDetected:
                    return "Battery Gas Detected";
                case ElectricalSystemFaultFlagID.BatteryRoomDoorOpen:
                    return "Battery Room Door Open";
                case ElectricalSystemFaultFlagID.BatteryLowStateOfCharge:
                    return "Battery Low State Of Charge";
                case ElectricalSystemFaultFlagID.BusFault:
                    return "Bus Fault";
                case ElectricalSystemFaultFlagID.BusHighVoltage:
                    return "Bus High Voltage";
                case ElectricalSystemFaultFlagID.BusLowVoltage:
                    return "Bus Low Voltage";
                case ElectricalSystemFaultFlagID.Count:
                    return "Count";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Indicates what faults are currently present in an electric propulsion-line (electric machine and propulsion inverter).
    public enum ElectricPropulsionFaultFlagID : uint
    {
        [Description("Electric Propulsion Cooling")]
        ElectricPropulsionCooling = 0,
        [Description("Propulsion Inverter Fault")]
        PropulsionInverterFault = 1,
        [Description("Propulsion Inverter Communications")]
        PropulsionInverterCommunications = 2,
        [Description("Propulsion Inverter Emergency Stop")]
        PropulsionInverterEmergencyStop = 3,
        [Description("Propulsion Inverter Local Control")]
        PropulsionInverterLocalControl = 4,
        [Description("Propulsion Inverter High Current")]
        PropulsionInverterHighCurrent = 5,
        [Description("Propulsion Inverter High Voltage")]
        PropulsionInverterHighVoltage = 6,
        [Description("Propulsion Inverter Low Input Voltage")]
        PropulsionInverterLowInputVoltage = 7,
        [Description("Propulsion Inverter Power Limit")]
        PropulsionInverterPowerLimit = 8,
        [Description("Propulsion Inverter High Temperature Warning")]
        PropulsionInverterHighTemperatureWarning = 9,
        [Description("Propulsion Inverter High Temperature")]
        PropulsionInverterHighTemperature = 10,
        [Description("Electric Machine Fault")]
        ElectricMachineFault = 11,
        [Description("Electric Machine Temperature Warning")]
        ElectricMachineTemperatureWarning = 12,
        [Description("Electric Machine Temperature")]
        ElectricMachineTemperature = 13,
        [Description("Electric Machine AC Isolator Open")]
        ElectricMachineACIsolatorOpen = 14,
        [Description("Count")]
        Count = 15,
    };

    public static class ElectricPropulsionFaultFlagIDExtensions
    {
        public static string ToString(this ElectricPropulsionFaultFlagID entry)
        {
            switch (entry)
            {
                case ElectricPropulsionFaultFlagID.ElectricPropulsionCooling:
                    return "Electric Propulsion Cooling";
                case ElectricPropulsionFaultFlagID.PropulsionInverterFault:
                    return "Propulsion Inverter Fault";
                case ElectricPropulsionFaultFlagID.PropulsionInverterCommunications:
                    return "Propulsion Inverter Communications";
                case ElectricPropulsionFaultFlagID.PropulsionInverterEmergencyStop:
                    return "Propulsion Inverter Emergency Stop";
                case ElectricPropulsionFaultFlagID.PropulsionInverterLocalControl:
                    return "Propulsion Inverter Local Control";
                case ElectricPropulsionFaultFlagID.PropulsionInverterHighCurrent:
                    return "Propulsion Inverter High Current";
                case ElectricPropulsionFaultFlagID.PropulsionInverterHighVoltage:
                    return "Propulsion Inverter High Voltage";
                case ElectricPropulsionFaultFlagID.PropulsionInverterLowInputVoltage:
                    return "Propulsion Inverter Low Input Voltage";
                case ElectricPropulsionFaultFlagID.PropulsionInverterPowerLimit:
                    return "Propulsion Inverter Power Limit";
                case ElectricPropulsionFaultFlagID.PropulsionInverterHighTemperatureWarning:
                    return "Propulsion Inverter High Temperature Warning";
                case ElectricPropulsionFaultFlagID.PropulsionInverterHighTemperature:
                    return "Propulsion Inverter High Temperature";
                case ElectricPropulsionFaultFlagID.ElectricMachineFault:
                    return "Electric Machine Fault";
                case ElectricPropulsionFaultFlagID.ElectricMachineTemperatureWarning:
                    return "Electric Machine Temperature Warning";
                case ElectricPropulsionFaultFlagID.ElectricMachineTemperature:
                    return "Electric Machine Temperature";
                case ElectricPropulsionFaultFlagID.ElectricMachineACIsolatorOpen:
                    return "Electric Machine AC Isolator Open";
                case ElectricPropulsionFaultFlagID.Count:
                    return "Count";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Charge / discharge status for an energy storage or battery system.
    public enum EnergyStorageSystemStatus : uint
    {
        [Description("Unknown")]
        // The energy storage system status is unknown
        Unknown = 0,
        [Description("Disconnected")]
        // The energy storage system is not connected to the system
        Disconnected = 1,
        [Description("Discharging")]
        // The energy storage system is discharging
        Discharging = 2,
        [Description("Vessel Charging")]
        // The energy storage system is charging from a vessel based power supply
        VesselCharging = 3,
        [Description("Shore Charging")]
        // The energy storage system is charging from a shore based power supply
        ShoreCharging = 4,
        [Description("Not Fitted")]
        // 0xf: An energy storage system is not installed
        NotFitted = 15,
    };

    public static class EnergyStorageSystemStatusExtensions
    {
        public static string ToString(this EnergyStorageSystemStatus entry)
        {
            switch (entry)
            {
                case EnergyStorageSystemStatus.Unknown:
                    return "Unknown";
                case EnergyStorageSystemStatus.Disconnected:
                    return "Disconnected";
                case EnergyStorageSystemStatus.Discharging:
                    return "Discharging";
                case EnergyStorageSystemStatus.VesselCharging:
                    return "Vessel Charging";
                case EnergyStorageSystemStatus.ShoreCharging:
                    return "Shore Charging";
                case EnergyStorageSystemStatus.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // The vessel's overall power mode. This is intended to cover modes for all vessel types: Parallel, Series,
    // Electric-only, and ICE-only.
    public enum VesselPowerMode : uint
    {
        [Description("Diesel")]
        Diesel = 0,
        [Description("Electric")]
        Electric = 1,
        [Description("Generation")]
        Generation = 2,
        [Description("Boost")]
        Boost = 3,
        [Description("Automatic")]
        Automatic = 4,
        [Description("Hybrid Genset Nominal")]
        HybridGensetNominal = 5,
        [Description("Hybrid Genset Maximum")]
        HybridGensetMaximum = 6,
        [Description("Failsafe")]
        // 0xe
        Failsafe = 14,
        [Description("Invalid")]
        // 0xf
        Invalid = 15,
    };

    public static class VesselPowerModeExtensions
    {
        public static string ToString(this VesselPowerMode entry)
        {
            switch (entry)
            {
                case VesselPowerMode.Diesel:
                    return "Diesel";
                case VesselPowerMode.Electric:
                    return "Electric";
                case VesselPowerMode.Generation:
                    return "Generation";
                case VesselPowerMode.Boost:
                    return "Boost";
                case VesselPowerMode.Automatic:
                    return "Automatic";
                case VesselPowerMode.HybridGensetNominal:
                    return "Hybrid Genset Nominal";
                case VesselPowerMode.HybridGensetMaximum:
                    return "Hybrid Genset Maximum";
                case VesselPowerMode.Failsafe:
                    return "Failsafe";
                case VesselPowerMode.Invalid:
                    return "Invalid";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // The power mode of an individual propulsion line. Engaging modes indicate a transition is in progress.
    public enum PropulsionLinePowerMode : uint
    {
        [Description("Diesel")]
        Diesel = 0,
        [Description("Electric")]
        Electric = 1,
        [Description("Generation")]
        Generation = 2,
        [Description("Boost")]
        Boost = 3,
        [Description("Engaging Diesel")]
        EngagingDiesel = 4,
        [Description("Engaging Electric")]
        EngagingElectric = 5,
        [Description("Engaging Generation")]
        EngagingGeneration = 6,
        [Description("Engaging Boost")]
        EngagingBoost = 7,
        [Description("Engaging Failsafe")]
        // 0xd
        EngagingFailsafe = 13,
        [Description("Failsafe")]
        // 0xe
        Failsafe = 14,
        [Description("Error")]
        // 0xf
        Error = 15,
    };

    public static class PropulsionLinePowerModeExtensions
    {
        public static string ToString(this PropulsionLinePowerMode entry)
        {
            switch (entry)
            {
                case PropulsionLinePowerMode.Diesel:
                    return "Diesel";
                case PropulsionLinePowerMode.Electric:
                    return "Electric";
                case PropulsionLinePowerMode.Generation:
                    return "Generation";
                case PropulsionLinePowerMode.Boost:
                    return "Boost";
                case PropulsionLinePowerMode.EngagingDiesel:
                    return "Engaging Diesel";
                case PropulsionLinePowerMode.EngagingElectric:
                    return "Engaging Electric";
                case PropulsionLinePowerMode.EngagingGeneration:
                    return "Engaging Generation";
                case PropulsionLinePowerMode.EngagingBoost:
                    return "Engaging Boost";
                case PropulsionLinePowerMode.EngagingFailsafe:
                    return "Engaging Failsafe";
                case PropulsionLinePowerMode.Failsafe:
                    return "Failsafe";
                case PropulsionLinePowerMode.Error:
                    return "Error";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // The plug state of a shore charging inlet, also includes the plug's lock state.
    public enum ShoreChargingPlugState : uint
    {
        [Description("Plug Not Connected")]
        PlugNotConnected = 0,
        [Description("Plug Connected")]
        PlugConnected = 1,
        [Description("Plug Connected And Lock In Progress")]
        PlugConnectedAndLockInProgress = 2,
        [Description("Plug Connected And Locked")]
        PlugConnectedAndLocked = 3,
        [Description("Invalid")]
        // 0x7
        Invalid = 7,
    };

    public static class ShoreChargingPlugStateExtensions
    {
        public static string ToString(this ShoreChargingPlugState entry)
        {
            switch (entry)
            {
                case ShoreChargingPlugState.PlugNotConnected:
                    return "Plug Not Connected";
                case ShoreChargingPlugState.PlugConnected:
                    return "Plug Connected";
                case ShoreChargingPlugState.PlugConnectedAndLockInProgress:
                    return "Plug Connected And Lock In Progress";
                case ShoreChargingPlugState.PlugConnectedAndLocked:
                    return "Plug Connected And Locked";
                case ShoreChargingPlugState.Invalid:
                    return "Invalid";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Indicates the fault state of a shore charging inlet.
    public enum ShoreChargingFaultsFlagID : uint
    {
        [Description("Plug Fault")]
        PlugFault = 0,
        [Description("Lock Fault")]
        LockFault = 1,
        [Description("EVSE Fault")]
        EVSEFault = 2,
        [Description("Count")]
        Count = 3,
    };

    public static class ShoreChargingFaultsFlagIDExtensions
    {
        public static string ToString(this ShoreChargingFaultsFlagID entry)
        {
            switch (entry)
            {
                case ShoreChargingFaultsFlagID.PlugFault:
                    return "Plug Fault";
                case ShoreChargingFaultsFlagID.LockFault:
                    return "Lock Fault";
                case ShoreChargingFaultsFlagID.EVSEFault:
                    return "EVSE Fault";
                case ShoreChargingFaultsFlagID.Count:
                    return "Count";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // The charging state of a shore charging inlet.
    public enum ShoreChargingChargeState : uint
    {
        [Description("Idle")]
        Idle = 0,
        [Description("Signal To Connect Plug")]
        SignalToConnectPlug = 1,
        [Description("Connected With Permission To Charge")]
        ConnectedWithPermissionToCharge = 2,
        [Description("Connected Awaiting Permission To Charge")]
        ConnectedAwaitingPermissionToCharge = 3,
        [Description("Locked And Start Charging")]
        LockedAndStartCharging = 4,
        [Description("Locked And Charging")]
        LockedAndCharging = 5,
        [Description("Locked And Charging Complete")]
        LockedAndChargingComplete = 6,
        [Description("Locked And Stop Charging")]
        LockedAndStopCharging = 7,
        [Description("Signal To Remove Plug And Charging Complete")]
        SignalToRemovePlugAndChargingComplete = 8,
        [Description("Signal To Remove Plug And Charging Stopped")]
        SignalToRemovePlugAndChargingStopped = 9,
        [Description("Charging Fault")]
        ChargingFault = 10,
        [Description("Invalid")]
        // 0xf
        Invalid = 15,
    };

    public static class ShoreChargingChargeStateExtensions
    {
        public static string ToString(this ShoreChargingChargeState entry)
        {
            switch (entry)
            {
                case ShoreChargingChargeState.Idle:
                    return "Idle";
                case ShoreChargingChargeState.SignalToConnectPlug:
                    return "Signal To Connect Plug";
                case ShoreChargingChargeState.ConnectedWithPermissionToCharge:
                    return "Connected With Permission To Charge";
                case ShoreChargingChargeState.ConnectedAwaitingPermissionToCharge:
                    return "Connected Awaiting Permission To Charge";
                case ShoreChargingChargeState.LockedAndStartCharging:
                    return "Locked And Start Charging";
                case ShoreChargingChargeState.LockedAndCharging:
                    return "Locked And Charging";
                case ShoreChargingChargeState.LockedAndChargingComplete:
                    return "Locked And Charging Complete";
                case ShoreChargingChargeState.LockedAndStopCharging:
                    return "Locked And Stop Charging";
                case ShoreChargingChargeState.SignalToRemovePlugAndChargingComplete:
                    return "Signal To Remove Plug And Charging Complete";
                case ShoreChargingChargeState.SignalToRemovePlugAndChargingStopped:
                    return "Signal To Remove Plug And Charging Stopped";
                case ShoreChargingChargeState.ChargingFault:
                    return "Charging Fault";
                case ShoreChargingChargeState.Invalid:
                    return "Invalid";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Indicates the subsystem that the battery converter is attached to. As multiple subsystems can be
    // attached to each high voltage power system, the Subsystem field on the Electric Converter Parameter Group
    // should be used to identify the subsystem instance.
    public enum ElectricConverterFunction : uint
    {
        [Description("Propulsion")]
        Propulsion = 0,
        [Description("Battery")]
        Battery = 1,
        [Description("Genset")]
        Genset = 2,
        [Description("House")]
        House = 3,
        [Description("Error")]
        // 0xf
        Error = 15,
    };

    public static class ElectricConverterFunctionExtensions
    {
        public static string ToString(this ElectricConverterFunction entry)
        {
            switch (entry)
            {
                case ElectricConverterFunction.Propulsion:
                    return "Propulsion";
                case ElectricConverterFunction.Battery:
                    return "Battery";
                case ElectricConverterFunction.Genset:
                    return "Genset";
                case ElectricConverterFunction.House:
                    return "House";
                case ElectricConverterFunction.Error:
                    return "Error";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Discrete battery charge levels, each correspond to a battery State of Charge range.
    public enum BatteryChargeLevel : uint
    {
        [Description("High")]
        High = 0,
        [Description("Medium")]
        Medium = 1,
        [Description("Low")]
        Low = 2,
        [Description("Invalid")]
        // 0xf
        Invalid = 15,
    };

    public static class BatteryChargeLevelExtensions
    {
        public static string ToString(this BatteryChargeLevel entry)
        {
            switch (entry)
            {
                case BatteryChargeLevel.High:
                    return "High";
                case BatteryChargeLevel.Medium:
                    return "Medium";
                case BatteryChargeLevel.Low:
                    return "Low";
                case BatteryChargeLevel.Invalid:
                    return "Invalid";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Indicates the status of a propulsion-line's shaft brake.
    public enum ShaftBrakeStatus : uint
    {
        [Description("Active")]
        Active = 0,
        [Description("Inhibited")]
        Inhibited = 1,
        [Description("Failed")]
        Failed = 2,
        [Description("Inactive")]
        Inactive = 3,
        [Description("Error")]
        // 0x6
        Error = 6,
        [Description("Not Fitted")]
        // 0x7
        NotFitted = 7,
    };

    public static class ShaftBrakeStatusExtensions
    {
        public static string ToString(this ShaftBrakeStatus entry)
        {
            switch (entry)
            {
                case ShaftBrakeStatus.Active:
                    return "Active";
                case ShaftBrakeStatus.Inhibited:
                    return "Inhibited";
                case ShaftBrakeStatus.Failed:
                    return "Failed";
                case ShaftBrakeStatus.Inactive:
                    return "Inactive";
                case ShaftBrakeStatus.Error:
                    return "Error";
                case ShaftBrakeStatus.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum ElectricalSystemStartStopStatus : uint
    {
        [Description("None")]
        // 0x0
        None = 0,
        [Description("Switchboard Start: Initiated")]
        SwitchboardStartInitiated = 1,
        [Description("Genset Start: Initiated")]
        GensetStartInitiated = 2,
        [Description("Genset Start: Genset Warming Up")]
        GensetStartGensetWarmingUp = 3,
        [Description("Genset Start: Genset Ready To Load")]
        GensetStartGensetReadyToLoad = 4,
        [Description("Genset Start: Genset Online")]
        GensetStartGensetOnline = 5,
        [Description("Genset Start: Hotel Starting")]
        GensetStartHotelStarting = 6,
        [Description("Genset Start: Hotel Online")]
        GensetStartHotelOnline = 7,
        [Description("Stop In Progress")]
        StopInProgress = 8,
        [Description("Switchboard Start: Batteries Online")]
        SwitchboardStartBatteriesOnline = 9,
        [Description("Switchboard Start: Hotel Starting")]
        SwitchboardStartHotelStarting = 10,
        [Description("Switchboard Start: Hotel Online")]
        SwitchboardStartHotelOnline = 11,
        [Description("Error")]
        // 0xe
        Error = 14,
        [Description("Not Fitted")]
        // 0xf
        NotFitted = 15,
    };

    public static class ElectricalSystemStartStopStatusExtensions
    {
        public static string ToString(this ElectricalSystemStartStopStatus entry)
        {
            switch (entry)
            {
                case ElectricalSystemStartStopStatus.None:
                    return "None";
                case ElectricalSystemStartStopStatus.SwitchboardStartInitiated:
                    return "Switchboard Start: Initiated";
                case ElectricalSystemStartStopStatus.GensetStartInitiated:
                    return "Genset Start: Initiated";
                case ElectricalSystemStartStopStatus.GensetStartGensetWarmingUp:
                    return "Genset Start: Genset Warming Up";
                case ElectricalSystemStartStopStatus.GensetStartGensetReadyToLoad:
                    return "Genset Start: Genset Ready To Load";
                case ElectricalSystemStartStopStatus.GensetStartGensetOnline:
                    return "Genset Start: Genset Online";
                case ElectricalSystemStartStopStatus.GensetStartHotelStarting:
                    return "Genset Start: Hotel Starting";
                case ElectricalSystemStartStopStatus.GensetStartHotelOnline:
                    return "Genset Start: Hotel Online";
                case ElectricalSystemStartStopStatus.StopInProgress:
                    return "Stop In Progress";
                case ElectricalSystemStartStopStatus.SwitchboardStartBatteriesOnline:
                    return "Switchboard Start: Batteries Online";
                case ElectricalSystemStartStopStatus.SwitchboardStartHotelStarting:
                    return "Switchboard Start: Hotel Starting";
                case ElectricalSystemStartStopStatus.SwitchboardStartHotelOnline:
                    return "Switchboard Start: Hotel Online";
                case ElectricalSystemStartStopStatus.Error:
                    return "Error";
                case ElectricalSystemStartStopStatus.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Indicates the power source currently providing energy to an electrical system. Also indicates the mode that
    // the source is operating in, e.g, an electrical system sourced by gensets can be in "Nominal" or "Maximum"
    // mode, which determines the amount of power provided by the gensets.
    public enum ElectricalSystemPowerMode : uint
    {
        [Description("Off")]
        Off = 0,
        [Description("Electric")]
        Electric = 1,
        [Description("Genset Nominal")]
        GensetNominal = 2,
        [Description("Genset Maximum")]
        GensetMaximum = 3,
        [Description("Diesel Electric")]
        DieselElectric = 4,
        [Description("Engaging Off")]
        EngagingOff = 5,
        [Description("Engaging Electric")]
        EngagingElectric = 6,
        [Description("Engaging Genset Nominal")]
        EngagingGensetNominal = 7,
        [Description("Engaging Genset Maximum")]
        EngagingGensetMaximum = 8,
        [Description("Engaging Diesel Electric")]
        EngagingDieselElectric = 9,
        [Description("Invalid")]
        // 0xe
        Invalid = 14,
        [Description("Not Fitted")]
        // 0xf
        NotFitted = 15,
    };

    public static class ElectricalSystemPowerModeExtensions
    {
        public static string ToString(this ElectricalSystemPowerMode entry)
        {
            switch (entry)
            {
                case ElectricalSystemPowerMode.Off:
                    return "Off";
                case ElectricalSystemPowerMode.Electric:
                    return "Electric";
                case ElectricalSystemPowerMode.GensetNominal:
                    return "Genset Nominal";
                case ElectricalSystemPowerMode.GensetMaximum:
                    return "Genset Maximum";
                case ElectricalSystemPowerMode.DieselElectric:
                    return "Diesel Electric";
                case ElectricalSystemPowerMode.EngagingOff:
                    return "Engaging Off";
                case ElectricalSystemPowerMode.EngagingElectric:
                    return "Engaging Electric";
                case ElectricalSystemPowerMode.EngagingGensetNominal:
                    return "Engaging Genset Nominal";
                case ElectricalSystemPowerMode.EngagingGensetMaximum:
                    return "Engaging Genset Maximum";
                case ElectricalSystemPowerMode.EngagingDieselElectric:
                    return "Engaging Diesel Electric";
                case ElectricalSystemPowerMode.Invalid:
                    return "Invalid";
                case ElectricalSystemPowerMode.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // Indicates the state of circuit breaker.
    public enum BreakerState : uint
    {
        [Description("Open")]
        // 0x0
        Open = 0,
        [Description("Closed")]
        Closed = 1,
        [Description("Tripped")]
        Tripped = 2,
        [Description("Error")]
        // 0x6
        Error = 6,
        [Description("Not Fitted")]
        // 0x7
        NotFitted = 7,
    };

    public static class BreakerStateExtensions
    {
        public static string ToString(this BreakerState entry)
        {
            switch (entry)
            {
                case BreakerState.Open:
                    return "Open";
                case BreakerState.Closed:
                    return "Closed";
                case BreakerState.Tripped:
                    return "Tripped";
                case BreakerState.Error:
                    return "Error";
                case BreakerState.NotFitted:
                    return "Not Fitted";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }


    //////////////////////////////////////////////////////////////////////////
    // ADDRESS
    //////////////////////////////////////////////////////////////////////////
    public class Address : BaseNumericType
    {
        public enum Values : byte
        {
            // 0x0
            First = 0,
            // 0xd0
            XCI1 = 208,
            // 0xd1
            XCI2 = 209,
            // 0xd2
            Station1 = 210,
            // 0xd3
            Station2 = 211,
            // 0xd4
            Waterjet1 = 212,
            // 0xd5
            Waterjet2 = 213,
            // 0xd6
            Engine1 = 214,
            // 0xd7
            Engine2 = 215,
            // 0xd9
            AdvancedController1 = 217,
            // 0xdc
            Station3 = 220,
            // 0xdd
            Station4 = 221,
            // 0xde
            Station5 = 222,
            // 0xdf
            Station6 = 223,
            // 0xe0
            Waterjet3 = 224,
            // 0xe1
            Waterjet4 = 225,
            // 0xe2
            Waterjet5 = 226,
            // 0xe3
            Waterjet6 = 227,
            // 0xe4
            Engine3 = 228,
            // 0xe5
            Engine4 = 229,
            // 0xe6
            Engine5 = 230,
            // 0xe7
            Engine6 = 231,
            // 0xe8
            ElectricalSystemInterface1 = 232,
            // 0xe9
            ElectricalSystemInterface2 = 233,
            // 0xea
            ElectricPowertrain1 = 234,
            // 0xeb
            ElectricPowertrain2 = 235,
            // 0xec
            HighVoltagePowerSystem1 = 236,
            // 0xee
            ElectricalSystemAlarmController = 238,
            // 0xf2
            ElectricPowertrain3 = 242,
            // 0xf3
            ElectricPowertrain4 = 243,
            // 0xf4
            ElectricPowertrain5 = 244,
            // 0xf5
            ElectricPowertrain6 = 245,
            // 0xf6
            HighVoltagePowerSystem2 = 246,
            // 0xf7
            LastAssigned = 247,
            // 0xf8
            Reserved = 248,
            // 0xf9
            OffBoardDiagnosticTool1 = 249,
            // 0xfa
            OffBoardDiagnosticTool2 = 250,
            // 0xfb
            OffBoardDataLogger = 251,
            // 0xfc
            Experimental = 252,
            // 0xfd
            OEM = 253,
            // 0xfe: May be used by modules that have not yet acquired an address.
            Null = 254,
            // 0xff: The global broadcast address.
            Global = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)247 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 247;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Address()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Address( double initialValue )
        {
            this.Value = initialValue;
        }

        public Address( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)247 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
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
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.First:
                        case (byte)Values.XCI1:
                        case (byte)Values.XCI2:
                        case (byte)Values.Station1:
                        case (byte)Values.Station2:
                        case (byte)Values.Waterjet1:
                        case (byte)Values.Waterjet2:
                        case (byte)Values.Engine1:
                        case (byte)Values.Engine2:
                        case (byte)Values.AdvancedController1:
                        case (byte)Values.Station3:
                        case (byte)Values.Station4:
                        case (byte)Values.Station5:
                        case (byte)Values.Station6:
                        case (byte)Values.Waterjet3:
                        case (byte)Values.Waterjet4:
                        case (byte)Values.Waterjet5:
                        case (byte)Values.Waterjet6:
                        case (byte)Values.Engine3:
                        case (byte)Values.Engine4:
                        case (byte)Values.Engine5:
                        case (byte)Values.Engine6:
                        case (byte)Values.ElectricalSystemInterface1:
                        case (byte)Values.ElectricalSystemInterface2:
                        case (byte)Values.ElectricPowertrain1:
                        case (byte)Values.ElectricPowertrain2:
                        case (byte)Values.HighVoltagePowerSystem1:
                        case (byte)Values.ElectricalSystemAlarmController:
                        case (byte)Values.ElectricPowertrain3:
                        case (byte)Values.ElectricPowertrain4:
                        case (byte)Values.ElectricPowertrain5:
                        case (byte)Values.ElectricPowertrain6:
                        case (byte)Values.HighVoltagePowerSystem2:
                        case (byte)Values.LastAssigned:
                        case (byte)Values.Reserved:
                        case (byte)Values.OffBoardDiagnosticTool1:
                        case (byte)Values.OffBoardDiagnosticTool2:
                        case (byte)Values.OffBoardDataLogger:
                        case (byte)Values.Experimental:
                        case (byte)Values.OEM:
                        case (byte)Values.Null:
                        case (byte)Values.Global:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.First:
            case (byte)Values.XCI1:
            case (byte)Values.XCI2:
            case (byte)Values.Station1:
            case (byte)Values.Station2:
            case (byte)Values.Waterjet1:
            case (byte)Values.Waterjet2:
            case (byte)Values.Engine1:
            case (byte)Values.Engine2:
            case (byte)Values.AdvancedController1:
            case (byte)Values.Station3:
            case (byte)Values.Station4:
            case (byte)Values.Station5:
            case (byte)Values.Station6:
            case (byte)Values.Waterjet3:
            case (byte)Values.Waterjet4:
            case (byte)Values.Waterjet5:
            case (byte)Values.Waterjet6:
            case (byte)Values.Engine3:
            case (byte)Values.Engine4:
            case (byte)Values.Engine5:
            case (byte)Values.Engine6:
            case (byte)Values.ElectricalSystemInterface1:
            case (byte)Values.ElectricalSystemInterface2:
            case (byte)Values.ElectricPowertrain1:
            case (byte)Values.ElectricPowertrain2:
            case (byte)Values.HighVoltagePowerSystem1:
            case (byte)Values.ElectricalSystemAlarmController:
            case (byte)Values.ElectricPowertrain3:
            case (byte)Values.ElectricPowertrain4:
            case (byte)Values.ElectricPowertrain5:
            case (byte)Values.ElectricPowertrain6:
            case (byte)Values.HighVoltagePowerSystem2:
            case (byte)Values.LastAssigned:
            case (byte)Values.Reserved:
            case (byte)Values.OffBoardDiagnosticTool1:
            case (byte)Values.OffBoardDiagnosticTool2:
            case (byte)Values.OffBoardDataLogger:
            case (byte)Values.Experimental:
            case (byte)Values.OEM:
            case (byte)Values.Null:
            case (byte)Values.Global:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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

            Address t = obj as Address;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Address t )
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

        public static bool IsInRange( Address myAddress )
        {
            return ( ( _BaseMinimum <= (byte)myAddress.BaseValue ) &&
                     ( (byte)myAddress.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Address myAddress )
        {
            // return true for any type entries marked as valid
            switch ((byte)myAddress.BaseValue)
            {
            case (byte)Values.First:
            case (byte)Values.XCI1:
            case (byte)Values.XCI2:
            case (byte)Values.Station1:
            case (byte)Values.Station2:
            case (byte)Values.Waterjet1:
            case (byte)Values.Waterjet2:
            case (byte)Values.Engine1:
            case (byte)Values.Engine2:
            case (byte)Values.AdvancedController1:
            case (byte)Values.Station3:
            case (byte)Values.Station4:
            case (byte)Values.Station5:
            case (byte)Values.Station6:
            case (byte)Values.Waterjet3:
            case (byte)Values.Waterjet4:
            case (byte)Values.Waterjet5:
            case (byte)Values.Waterjet6:
            case (byte)Values.Engine3:
            case (byte)Values.Engine4:
            case (byte)Values.Engine5:
            case (byte)Values.Engine6:
            case (byte)Values.ElectricalSystemInterface1:
            case (byte)Values.ElectricalSystemInterface2:
            case (byte)Values.ElectricPowertrain1:
            case (byte)Values.ElectricPowertrain2:
            case (byte)Values.HighVoltagePowerSystem1:
            case (byte)Values.ElectricalSystemAlarmController:
            case (byte)Values.ElectricPowertrain3:
            case (byte)Values.ElectricPowertrain4:
            case (byte)Values.ElectricPowertrain5:
            case (byte)Values.ElectricPowertrain6:
            case (byte)Values.HighVoltagePowerSystem2:
            case (byte)Values.LastAssigned:
            case (byte)Values.Reserved:
            case (byte)Values.OffBoardDiagnosticTool1:
            case (byte)Values.OffBoardDiagnosticTool2:
            case (byte)Values.OffBoardDataLogger:
            case (byte)Values.Experimental:
            case (byte)Values.OEM:
            case (byte)Values.Null:
            case (byte)Values.Global:
                return true;
            default:
                break;
            }

            return Address.IsInRange( myAddress );
        }

        public static implicit operator Address( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"Address instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new Address();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator Address( byte baseValue )
        {
            var instance = new Address();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Address

    //////////////////////////////////////////////////////////////////////////
    // PERCENTAGE
    //////////////////////////////////////////////////////////////////////////
    public class Percentage : BaseNumericType
    {
        /* Represents the percentage of an attribute. */
        public enum Values : ushort
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)250 ) + -100.0;
        public const double MaximumValue = ( ( (double)50000 * (double)1 ) / (double)250 ) + -100.0;

        private const int _BaseOffset = -25000;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 50000;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 250;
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)250 ) + -100.0;

        public override double NominalMaximum => ( ( (double)50000 * (double)1 ) / (double)250 ) + -100.0;

        public override string Units => " %";

        public override double Resolution => ( (double)1 / (double)250 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (ushort)myPercentage.BaseValue ) &&
                     ( (ushort)myPercentage.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Percentage myPercentage )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myPercentage.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return Percentage.IsInRange( myPercentage );
        }

        public static implicit operator Percentage( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"Percentage instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new Percentage();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator Percentage( ushort baseValue )
        {
            var instance = new Percentage();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Percentage

    //////////////////////////////////////////////////////////////////////////
    // PERCENTAGE, SHORTISH
    //////////////////////////////////////////////////////////////////////////
    public class PercentageShortish : BaseNumericType
    {
        /* Represents the percentage (10 bit) of an attribute. */
        public enum Values : ushort
        {
            // 0x3ff
            NotFitted = 1023,
            // 0x3fe
            Error = 1022,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)5 ) + -100.0;
        public const double MaximumValue = ( ( (double)1000 * (double)1 ) / (double)5 ) + -100.0;

        private const int _BaseOffset = -500;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 1000;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 5;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PercentageShortish()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public PercentageShortish( double initialValue )
        {
            this.Value = initialValue;
        }

        public PercentageShortish( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)5 ) + -100.0;

        public override double NominalMaximum => ( ( (double)1000 * (double)1 ) / (double)5 ) + -100.0;

        public override string Units => " %";

        public override double Resolution => ( (double)1 / (double)5 );

        public override uint BaseWidth => 10;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            PercentageShortish t = obj as PercentageShortish;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( PercentageShortish t )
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

        public static bool IsInRange( PercentageShortish myPercentageShortish )
        {
            return ( ( _BaseMinimum <= (ushort)myPercentageShortish.BaseValue ) &&
                     ( (ushort)myPercentageShortish.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PercentageShortish myPercentageShortish )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myPercentageShortish.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return PercentageShortish.IsInRange( myPercentageShortish );
        }

        public static implicit operator PercentageShortish( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"PercentageShortish instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new PercentageShortish();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator PercentageShortish( ushort baseValue )
        {
            var instance = new PercentageShortish();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PercentageShortish

    //////////////////////////////////////////////////////////////////////////
    // PERCENTAGE, SINGLE SIDED
    //////////////////////////////////////////////////////////////////////////
    public class PercentageSingleSided : BaseNumericType
    {
        /* Represents the percentage (single sided) of an attribute. */
        public enum Values : ushort
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)500 ) + 0.0;
        public const double MaximumValue = ( ( (double)50000 * (double)1 ) / (double)500 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 50000;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 500;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PercentageSingleSided()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public PercentageSingleSided( double initialValue )
        {
            this.Value = initialValue;
        }

        public PercentageSingleSided( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)500 ) + 0.0;

        public override double NominalMaximum => ( ( (double)50000 * (double)1 ) / (double)500 ) + 0.0;

        public override string Units => " %";

        public override double Resolution => ( (double)1 / (double)500 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            PercentageSingleSided t = obj as PercentageSingleSided;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( PercentageSingleSided t )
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

        public static bool IsInRange( PercentageSingleSided myPercentageSingleSided )
        {
            return ( ( _BaseMinimum <= (ushort)myPercentageSingleSided.BaseValue ) &&
                     ( (ushort)myPercentageSingleSided.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PercentageSingleSided myPercentageSingleSided )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myPercentageSingleSided.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return PercentageSingleSided.IsInRange( myPercentageSingleSided );
        }

        public static implicit operator PercentageSingleSided( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"PercentageSingleSided instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new PercentageSingleSided();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator PercentageSingleSided( ushort baseValue )
        {
            var instance = new PercentageSingleSided();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PercentageSingleSided

    //////////////////////////////////////////////////////////////////////////
    // PERCENTAGE, SHORT
    //////////////////////////////////////////////////////////////////////////
    public class PercentageShort : BaseNumericType
    {
        public enum Values : byte
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)250 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 250;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)250 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " %";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)myPercentageShort.BaseValue ) &&
                     ( (byte)myPercentageShort.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PercentageShort myPercentageShort )
        {
            // return true for any type entries marked as valid
            switch ((byte)myPercentageShort.BaseValue)
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return PercentageShort.IsInRange( myPercentageShort );
        }

        public static implicit operator PercentageShort( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"PercentageShort instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new PercentageShort();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator PercentageShort( byte baseValue )
        {
            var instance = new PercentageShort();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PercentageShort

    //////////////////////////////////////////////////////////////////////////
    // TEMPERATURE
    //////////////////////////////////////////////////////////////////////////
    public class Temperature : BaseNumericType
    {
        /* Temperature with range -40 to 210 */
        public enum Values : byte
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + -40.0;
        public const double MaximumValue = ( ( (double)250 * (double)1 ) / (double)1 ) + -40.0;

        private const int _BaseOffset = -40;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 250;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + -40.0;

        public override double NominalMaximum => ( ( (double)250 * (double)1 ) / (double)1 ) + -40.0;

        public override string Units => " C";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)myTemperature.BaseValue ) &&
                     ( (byte)myTemperature.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Temperature myTemperature )
        {
            // return true for any type entries marked as valid
            switch ((byte)myTemperature.BaseValue)
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return Temperature.IsInRange( myTemperature );
        }

        public static implicit operator Temperature( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"Temperature instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new Temperature();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator Temperature( byte baseValue )
        {
            var instance = new Temperature();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Temperature

    //////////////////////////////////////////////////////////////////////////
    // TEMPERATURE, FINE
    //////////////////////////////////////////////////////////////////////////
    public class TemperatureFine : BaseNumericType
    {
        /* High resolution temperature with range -40.00 to 210.00°C */
        public enum Values : ushort
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)100 ) + -40.0;
        public const double MaximumValue = ( ( (double)25000 * (double)1 ) / (double)100 ) + -40.0;

        private const int _BaseOffset = -4000;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 25000;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 100;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TemperatureFine()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public TemperatureFine( double initialValue )
        {
            this.Value = initialValue;
        }

        public TemperatureFine( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)100 ) + -40.0;

        public override double NominalMaximum => ( ( (double)25000 * (double)1 ) / (double)100 ) + -40.0;

        public override string Units => " C";

        public override double Resolution => ( (double)1 / (double)100 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            TemperatureFine t = obj as TemperatureFine;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( TemperatureFine t )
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

        public static bool IsInRange( TemperatureFine myTemperatureFine )
        {
            return ( ( _BaseMinimum <= (ushort)myTemperatureFine.BaseValue ) &&
                     ( (ushort)myTemperatureFine.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( TemperatureFine myTemperatureFine )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myTemperatureFine.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return TemperatureFine.IsInRange( myTemperatureFine );
        }

        public static implicit operator TemperatureFine( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"TemperatureFine instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new TemperatureFine();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator TemperatureFine( ushort baseValue )
        {
            var instance = new TemperatureFine();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class TemperatureFine

    //////////////////////////////////////////////////////////////////////////
    // PRESSURE
    //////////////////////////////////////////////////////////////////////////
    public class Pressure : BaseNumericType
    {
        /* An absolute pressure. */
        public enum Values : byte
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)100 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)250 * (double)100 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 250;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 100;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Pressure()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Pressure( double initialValue )
        {
            this.Value = initialValue;
        }

        public Pressure( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)100 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)250 * (double)100 ) / (double)1 ) + 0.0;

        public override string Units => " kPa";

        public override double Resolution => ( (double)100 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Pressure t = obj as Pressure;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Pressure t )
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

        public static bool IsInRange( Pressure myPressure )
        {
            return ( ( _BaseMinimum <= (byte)myPressure.BaseValue ) &&
                     ( (byte)myPressure.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Pressure myPressure )
        {
            // return true for any type entries marked as valid
            switch ((byte)myPressure.BaseValue)
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return Pressure.IsInRange( myPressure );
        }

        public static implicit operator Pressure( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"Pressure instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new Pressure();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator Pressure( byte baseValue )
        {
            var instance = new Pressure();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Pressure

    //////////////////////////////////////////////////////////////////////////
    // RPM
    //////////////////////////////////////////////////////////////////////////
    public class RPM : BaseNumericType
    {
        /* Rotational velocity in revolutions per minute. Ranges from 0 to 8031.875 */
        public enum Values : ushort
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)8 ) + 0.0;
        public const double MaximumValue = ( ( (double)64255 * (double)1 ) / (double)8 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 64255;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 8;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public RPM()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public RPM( double initialValue )
        {
            this.Value = initialValue;
        }

        public RPM( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)8 ) + 0.0;

        public override double NominalMaximum => ( ( (double)64255 * (double)1 ) / (double)8 ) + 0.0;

        public override string Units => " RPM";

        public override double Resolution => ( (double)1 / (double)8 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            RPM t = obj as RPM;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( RPM t )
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

        public static bool IsInRange( RPM myRPM )
        {
            return ( ( _BaseMinimum <= (ushort)myRPM.BaseValue ) &&
                     ( (ushort)myRPM.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( RPM myRPM )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myRPM.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return RPM.IsInRange( myRPM );
        }

        public static implicit operator RPM( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"RPM instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new RPM();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator RPM( ushort baseValue )
        {
            var instance = new RPM();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class RPM

    //////////////////////////////////////////////////////////////////////////
    // RPM, BIPOLAR
    //////////////////////////////////////////////////////////////////////////
    public class RPMBipolar : BaseNumericType
    {
        /* Rotational velocity in revolutions per minute. Ranges from -8032 to 8032 */
        public enum Values : ushort
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)4 ) + -8032.0;
        public const double MaximumValue = ( ( (double)64256 * (double)1 ) / (double)4 ) + -8032.0;

        private const int _BaseOffset = -32128;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 64256;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 4;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public RPMBipolar()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public RPMBipolar( double initialValue )
        {
            this.Value = initialValue;
        }

        public RPMBipolar( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)4 ) + -8032.0;

        public override double NominalMaximum => ( ( (double)64256 * (double)1 ) / (double)4 ) + -8032.0;

        public override string Units => " RPM";

        public override double Resolution => ( (double)1 / (double)4 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            RPMBipolar t = obj as RPMBipolar;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( RPMBipolar t )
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

        public static bool IsInRange( RPMBipolar myRPMBipolar )
        {
            return ( ( _BaseMinimum <= (ushort)myRPMBipolar.BaseValue ) &&
                     ( (ushort)myRPMBipolar.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( RPMBipolar myRPMBipolar )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myRPMBipolar.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return RPMBipolar.IsInRange( myRPMBipolar );
        }

        public static implicit operator RPMBipolar( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"RPMBipolar instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new RPMBipolar();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator RPMBipolar( ushort baseValue )
        {
            var instance = new RPMBipolar();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class RPMBipolar

    //////////////////////////////////////////////////////////////////////////
    // VOLTAGE
    //////////////////////////////////////////////////////////////////////////
    public class Voltage : BaseNumericType
    {
        /* DC voltage. Ranges from 0 to 3212.75 V with 50 mV resolution. */
        public enum Values : ushort
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)20 ) + 0.0;
        public const double MaximumValue = ( ( (double)64255 * (double)1 ) / (double)20 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 64255;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 20;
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)20 ) + 0.0;

        public override double NominalMaximum => ( ( (double)64255 * (double)1 ) / (double)20 ) + 0.0;

        public override string Units => " V";

        public override double Resolution => ( (double)1 / (double)20 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (ushort)myVoltage.BaseValue ) &&
                     ( (ushort)myVoltage.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Voltage myVoltage )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myVoltage.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return Voltage.IsInRange( myVoltage );
        }

        public static implicit operator Voltage( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"Voltage instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new Voltage();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator Voltage( ushort baseValue )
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
        /* DC voltage. Ranges from 0 to 321.275 V with 5 mV resolution. */
        public enum Values : ushort
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)200 ) + 0.0;
        public const double MaximumValue = ( ( (double)64255 * (double)1 ) / (double)200 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 64255;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 200;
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)200 ) + 0.0;

        public override double NominalMaximum => ( ( (double)64255 * (double)1 ) / (double)200 ) + 0.0;

        public override string Units => " V";

        public override double Resolution => ( (double)1 / (double)200 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (ushort)myVoltageLow.BaseValue ) &&
                     ( (ushort)myVoltageLow.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( VoltageLow myVoltageLow )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myVoltageLow.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return VoltageLow.IsInRange( myVoltageLow );
        }

        public static implicit operator VoltageLow( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"VoltageLow instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new VoltageLow();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator VoltageLow( ushort baseValue )
        {
            var instance = new VoltageLow();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class VoltageLow

    //////////////////////////////////////////////////////////////////////////
    // VOLTAGE, SHORTISH
    //////////////////////////////////////////////////////////////////////////
    public class VoltageShortish : BaseNumericType
    {
        /* DC voltage. Ranges from 0 to 4090 V with 1V resolution. */
        public enum Values : ushort
        {
            // 0xffe
            Error = 4094,
            // 0xfff
            NotFitted = 4095,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)4090 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 4090;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public VoltageShortish()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public VoltageShortish( double initialValue )
        {
            this.Value = initialValue;
        }

        public VoltageShortish( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)4090 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " V";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 12;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            VoltageShortish t = obj as VoltageShortish;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( VoltageShortish t )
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

        public static bool IsInRange( VoltageShortish myVoltageShortish )
        {
            return ( ( _BaseMinimum <= (ushort)myVoltageShortish.BaseValue ) &&
                     ( (ushort)myVoltageShortish.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( VoltageShortish myVoltageShortish )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myVoltageShortish.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return VoltageShortish.IsInRange( myVoltageShortish );
        }

        public static implicit operator VoltageShortish( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"VoltageShortish instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new VoltageShortish();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator VoltageShortish( ushort baseValue )
        {
            var instance = new VoltageShortish();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class VoltageShortish

    //////////////////////////////////////////////////////////////////////////
    // CURRENT, BIPOLAR
    //////////////////////////////////////////////////////////////////////////
    public class CurrentBipolar : BaseNumericType
    {
        /* Current from -32.5 A to 32.5 A with 1 mA resolution. */
        public enum Values : short
        {
            // 0x7ffe
            Error = 32766,
            // 0x7fff
            NotFitted = 32767,
        };

        public const double MinimumValue = ( ( (double)-32500 * (double)1 ) / (double)1000 ) + 0.0;
        public const double MaximumValue = ( ( (double)32500 * (double)1 ) / (double)1000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32500;
        private const short _BaseMaximum = 32500;
        private const short _DefaultBaseValue = (short)Values.NotFitted;

        private const long _ScaleMultiplier = 1000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public CurrentBipolar()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public CurrentBipolar( double initialValue )
        {
            this.Value = initialValue;
        }

        public CurrentBipolar( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32500 * (double)1 ) / (double)1000 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32500 * (double)1 ) / (double)1000 ) + 0.0;

        public override string Units => " A";

        public override double Resolution => ( (double)1 / (double)1000 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (short)( Values.Error );
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (short)Values.Error;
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
                        case (short)Values.Error:
                        case (short)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (short)this.BaseValue )
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            CurrentBipolar t = obj as CurrentBipolar;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( CurrentBipolar t )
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

        public static bool IsInRange( CurrentBipolar myCurrentBipolar )
        {
            return ( ( _BaseMinimum <= (short)myCurrentBipolar.BaseValue ) &&
                     ( (short)myCurrentBipolar.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( CurrentBipolar myCurrentBipolar )
        {
            // return true for any type entries marked as valid
            switch ((short)myCurrentBipolar.BaseValue)
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            return CurrentBipolar.IsInRange( myCurrentBipolar );
        }

        public static implicit operator CurrentBipolar( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"CurrentBipolar instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"CurrentBipolar instantiated with baseValue ({baseValue}) < CurrentBipolar.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new CurrentBipolar();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator CurrentBipolar( short baseValue )
        {
            var instance = new CurrentBipolar();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class CurrentBipolar

    //////////////////////////////////////////////////////////////////////////
    // CURRENT, BIPOLAR, ULTRA HIGH
    //////////////////////////////////////////////////////////////////////////
    public class CurrentBipolarUltraHigh : BaseNumericType
    {
        /* Current from -32500 to +32500 Amp (+/-32.5kA) with single-Amp resolution.
This is designed for high power applications like Electric charging. */
        public enum Values : short
        {
            // 0x7ffe
            Error = 32766,
            // 0x7fff
            NotFitted = 32767,
        };

        public const double MinimumValue = ( ( (double)-32500 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)32500 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32500;
        private const short _BaseMaximum = 32500;
        private const short _DefaultBaseValue = (short)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public CurrentBipolarUltraHigh()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public CurrentBipolarUltraHigh( double initialValue )
        {
            this.Value = initialValue;
        }

        public CurrentBipolarUltraHigh( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32500 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32500 * (double)1 ) / (double)1 ) + 0.0;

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

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (short)( Values.Error );
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (short)Values.Error;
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
                        case (short)Values.Error:
                        case (short)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (short)this.BaseValue )
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            CurrentBipolarUltraHigh t = obj as CurrentBipolarUltraHigh;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( CurrentBipolarUltraHigh t )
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

        public static bool IsInRange( CurrentBipolarUltraHigh myCurrentBipolarUltraHigh )
        {
            return ( ( _BaseMinimum <= (short)myCurrentBipolarUltraHigh.BaseValue ) &&
                     ( (short)myCurrentBipolarUltraHigh.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( CurrentBipolarUltraHigh myCurrentBipolarUltraHigh )
        {
            // return true for any type entries marked as valid
            switch ((short)myCurrentBipolarUltraHigh.BaseValue)
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            return CurrentBipolarUltraHigh.IsInRange( myCurrentBipolarUltraHigh );
        }

        public static implicit operator CurrentBipolarUltraHigh( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"CurrentBipolarUltraHigh instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"CurrentBipolarUltraHigh instantiated with baseValue ({baseValue}) < CurrentBipolarUltraHigh.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new CurrentBipolarUltraHigh();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator CurrentBipolarUltraHigh( short baseValue )
        {
            var instance = new CurrentBipolarUltraHigh();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class CurrentBipolarUltraHigh

    //////////////////////////////////////////////////////////////////////////
    // CURRENT, BIPOLAR, VERY HIGH, SHORTISH
    //////////////////////////////////////////////////////////////////////////
    public class CurrentBipolarVeryHighShortish : BaseNumericType
    {
        /* Current from -8184 to +8184 Amp (+/-8.184kA) with single-Amp resolution.
This is designed for high power applications like Electric charging. */
        public enum Values : short
        {
            // 0x1ffe
            Error = 8190,
            // 0x1fff
            NotFitted = 8191,
        };

        public const double MinimumValue = ( ( (double)-8184 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)8184 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -8184;
        private const short _BaseMaximum = 8184;
        private const short _DefaultBaseValue = (short)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public CurrentBipolarVeryHighShortish()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public CurrentBipolarVeryHighShortish( double initialValue )
        {
            this.Value = initialValue;
        }

        public CurrentBipolarVeryHighShortish( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-8184 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)8184 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " A";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 14;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (short)( Values.Error );
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (short)Values.Error;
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
                        case (short)Values.Error:
                        case (short)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (short)this.BaseValue )
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            CurrentBipolarVeryHighShortish t = obj as CurrentBipolarVeryHighShortish;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( CurrentBipolarVeryHighShortish t )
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

        public static bool IsInRange( CurrentBipolarVeryHighShortish myCurrentBipolarVeryHighShortish )
        {
            return ( ( _BaseMinimum <= (short)myCurrentBipolarVeryHighShortish.BaseValue ) &&
                     ( (short)myCurrentBipolarVeryHighShortish.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( CurrentBipolarVeryHighShortish myCurrentBipolarVeryHighShortish )
        {
            // return true for any type entries marked as valid
            switch ((short)myCurrentBipolarVeryHighShortish.BaseValue)
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            return CurrentBipolarVeryHighShortish.IsInRange( myCurrentBipolarVeryHighShortish );
        }

        public static implicit operator CurrentBipolarVeryHighShortish( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"CurrentBipolarVeryHighShortish instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"CurrentBipolarVeryHighShortish instantiated with baseValue ({baseValue}) < CurrentBipolarVeryHighShortish.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new CurrentBipolarVeryHighShortish();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator CurrentBipolarVeryHighShortish( short baseValue )
        {
            var instance = new CurrentBipolarVeryHighShortish();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class CurrentBipolarVeryHighShortish

    //////////////////////////////////////////////////////////////////////////
    // FREQUENCY, SHORT
    //////////////////////////////////////////////////////////////////////////
    public class FrequencyShort : BaseNumericType
    {
        public enum Values : byte
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)250 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 250;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public FrequencyShort()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public FrequencyShort( double initialValue )
        {
            this.Value = initialValue;
        }

        public FrequencyShort( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)250 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " Hz";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            FrequencyShort t = obj as FrequencyShort;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( FrequencyShort t )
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

        public static bool IsInRange( FrequencyShort myFrequencyShort )
        {
            return ( ( _BaseMinimum <= (byte)myFrequencyShort.BaseValue ) &&
                     ( (byte)myFrequencyShort.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( FrequencyShort myFrequencyShort )
        {
            // return true for any type entries marked as valid
            switch ((byte)myFrequencyShort.BaseValue)
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return FrequencyShort.IsInRange( myFrequencyShort );
        }

        public static implicit operator FrequencyShort( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"FrequencyShort instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new FrequencyShort();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator FrequencyShort( byte baseValue )
        {
            var instance = new FrequencyShort();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class FrequencyShort

    //////////////////////////////////////////////////////////////////////////
    // VELOCITY
    //////////////////////////////////////////////////////////////////////////
    public class Velocity : BaseNumericType
    {
        /* Velocity. The number is signed and if value is unknown then the value will be set to 32768. */
        public enum Values : ushort
        {
            // 0xffff
            Unknown = 65535,
            // 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + -32767.0;
        public const double MaximumValue = ( ( (double)65534 * (double)1 ) / (double)1 ) + -32767.0;

        private const int _BaseOffset = -32767;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65534;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Velocity()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Velocity( double initialValue )
        {
            this.Value = initialValue;
        }

        public Velocity( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + -32767.0;

        public override double NominalMaximum => ( ( (double)65534 * (double)1 ) / (double)1 ) + -32767.0;

        public override string Units => " mm/second";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Unknown:
                        // case (ushort)Values.Error: // Duplicate case value
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Velocity t = obj as Velocity;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Velocity t )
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

        public static bool IsInRange( Velocity myVelocity )
        {
            return ( ( _BaseMinimum <= (ushort)myVelocity.BaseValue ) &&
                     ( (ushort)myVelocity.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Velocity myVelocity )
        {
            return Velocity.IsInRange( myVelocity );
        }

        public static implicit operator Velocity( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"Velocity instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new Velocity();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator Velocity( ushort baseValue )
        {
            var instance = new Velocity();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Velocity

    //////////////////////////////////////////////////////////////////////////
    // HEADING
    //////////////////////////////////////////////////////////////////////////
    public class Heading : BaseNumericType
    {
        /* Heading. */
        public enum Values : ushort
        {
            // 0xffff
            Unknown = 65535,
            // 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)100 ) + 0.0;
        public const double MaximumValue = ( ( (double)35999 * (double)1 ) / (double)100 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 35999;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 100;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Heading()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Heading( double initialValue )
        {
            this.Value = initialValue;
        }

        public Heading( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)100 ) + 0.0;

        public override double NominalMaximum => ( ( (double)35999 * (double)1 ) / (double)100 ) + 0.0;

        public override string Units => " degrees";

        public override double Resolution => ( (double)1 / (double)100 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Unknown:
                        // case (ushort)Values.Error: // Duplicate case value
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Heading t = obj as Heading;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Heading t )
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

        public static bool IsInRange( Heading myHeading )
        {
            return ( ( _BaseMinimum <= (ushort)myHeading.BaseValue ) &&
                     ( (ushort)myHeading.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Heading myHeading )
        {
            return Heading.IsInRange( myHeading );
        }

        public static implicit operator Heading( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"Heading instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new Heading();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator Heading( ushort baseValue )
        {
            var instance = new Heading();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Heading

    //////////////////////////////////////////////////////////////////////////
    // RATE OF TURN
    //////////////////////////////////////////////////////////////////////////
    public class RateOfTurn : BaseNumericType
    {
        /* Rate of turn in degrees per second.
The number is signed and if the rate of turn exceeds full scale then the value will saturate to +/-62.58005. */
        public enum Values : ushort
        {
            // 0xffff
            Unknown = 65535,
            // 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)38197 ) / (double)20000000 ) + -62.58005;
        public const double MaximumValue = ( ( (double)65534 * (double)38197 ) / (double)20000000 ) + -62.58005;

        private const int _BaseOffset = -32767;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65534;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 20000000;
        private const long _ScaleDivisor = 38197;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public RateOfTurn()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public RateOfTurn( double initialValue )
        {
            this.Value = initialValue;
        }

        public RateOfTurn( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)38197 ) / (double)20000000 ) + -62.58005;

        public override double NominalMaximum => ( ( (double)65534 * (double)38197 ) / (double)20000000 ) + -62.58005;

        public override string Units => " deg/s";

        public override double Resolution => ( (double)38197 / (double)20000000 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Unknown:
                        // case (ushort)Values.Error: // Duplicate case value
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            RateOfTurn t = obj as RateOfTurn;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( RateOfTurn t )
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

        public static bool IsInRange( RateOfTurn myRateOfTurn )
        {
            return ( ( _BaseMinimum <= (ushort)myRateOfTurn.BaseValue ) &&
                     ( (ushort)myRateOfTurn.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( RateOfTurn myRateOfTurn )
        {
            return RateOfTurn.IsInRange( myRateOfTurn );
        }

        public static implicit operator RateOfTurn( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"RateOfTurn instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new RateOfTurn();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator RateOfTurn( ushort baseValue )
        {
            var instance = new RateOfTurn();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class RateOfTurn

    //////////////////////////////////////////////////////////////////////////
    // MAXIMUM RATE OF TURN
    //////////////////////////////////////////////////////////////////////////
    public class MaximumRateOfTurn : BaseNumericType
    {
        /* Maximum Rate Of Turn in degrees per second.
The Maximum Rate Of Turn is limited between 0.25 deg/s and 63.5 deg/s. To have a Maximum Rate of Turn outside these limits use the value Unlimited. */
        public enum Values : byte
        {
            // 0x0: No maximum rate of turn will be applied. The rate of turn will be unlimited
            Unlimited = 0,
            // 0xff: No maximum rate of turn will be applied. The rate of turn will be unlimited
            Error = 255,
        };

        public const double MinimumValue = ( ( (double)1 * (double)1 ) / (double)4 ) + 0.0;
        public const double MaximumValue = ( ( (double)254 * (double)1 ) / (double)4 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 1;
        private const byte _BaseMaximum = 254;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 4;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public MaximumRateOfTurn()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public MaximumRateOfTurn( double initialValue )
        {
            this.Value = initialValue;
        }

        public MaximumRateOfTurn( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)1 * (double)1 ) / (double)4 ) + 0.0;

        public override double NominalMaximum => ( ( (double)254 * (double)1 ) / (double)4 ) + 0.0;

        public override string Units => " deg/s";

        public override double Resolution => ( (double)1 / (double)4 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Unlimited:
                        case (byte)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.Unlimited:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            MaximumRateOfTurn t = obj as MaximumRateOfTurn;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( MaximumRateOfTurn t )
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

        public static bool IsInRange( MaximumRateOfTurn myMaximumRateOfTurn )
        {
            return ( ( _BaseMinimum <= (byte)myMaximumRateOfTurn.BaseValue ) &&
                     ( (byte)myMaximumRateOfTurn.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( MaximumRateOfTurn myMaximumRateOfTurn )
        {
            // return true for any type entries marked as valid
            switch ((byte)myMaximumRateOfTurn.BaseValue)
            {
            case (byte)Values.Unlimited:
                return true;
            default:
                break;
            }

            return MaximumRateOfTurn.IsInRange( myMaximumRateOfTurn );
        }

        public static implicit operator MaximumRateOfTurn( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"MaximumRateOfTurn instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new MaximumRateOfTurn();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator MaximumRateOfTurn( byte baseValue )
        {
            var instance = new MaximumRateOfTurn();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class MaximumRateOfTurn

    //////////////////////////////////////////////////////////////////////////
    // MAXIMUM ACCELERATION
    //////////////////////////////////////////////////////////////////////////
    public class MaximumAcceleration : BaseNumericType
    {
        /* Maximum Acceleration in m/s2. The Maximum Acceleration applies to both acceleration and deceleration of the vessel.
The Maximum Acceleration is limited between 0.25 m/s2 and 12.5 m/s2. To have a Maximum Acceleration outside these limits use the value Unlimited.
12.5 m/s2 gives a 0-100 kph time of 2.22 s. A Bugatti Veyron does this in 2.5 s. */
        public enum Values : byte
        {
            // 0x0: No maximum acceleration will be applied. The acceleration will be unlimited
            Unlimited = 0,
            // 0xff: No maximum acceleration will be applied. The acceleration will be unlimited
            Error = 255,
        };

        public const double MinimumValue = ( ( (double)5 * (double)1 ) / (double)20 ) + 0.0;
        public const double MaximumValue = ( ( (double)250 * (double)1 ) / (double)20 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 5;
        private const byte _BaseMaximum = 250;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 20;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public MaximumAcceleration()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public MaximumAcceleration( double initialValue )
        {
            this.Value = initialValue;
        }

        public MaximumAcceleration( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)5 * (double)1 ) / (double)20 ) + 0.0;

        public override double NominalMaximum => ( ( (double)250 * (double)1 ) / (double)20 ) + 0.0;

        public override string Units => " m/s2";

        public override double Resolution => ( (double)1 / (double)20 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Unlimited:
                        case (byte)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.Unlimited:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            MaximumAcceleration t = obj as MaximumAcceleration;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( MaximumAcceleration t )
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

        public static bool IsInRange( MaximumAcceleration myMaximumAcceleration )
        {
            return ( ( _BaseMinimum <= (byte)myMaximumAcceleration.BaseValue ) &&
                     ( (byte)myMaximumAcceleration.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( MaximumAcceleration myMaximumAcceleration )
        {
            // return true for any type entries marked as valid
            switch ((byte)myMaximumAcceleration.BaseValue)
            {
            case (byte)Values.Unlimited:
                return true;
            default:
                break;
            }

            return MaximumAcceleration.IsInRange( myMaximumAcceleration );
        }

        public static implicit operator MaximumAcceleration( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"MaximumAcceleration instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new MaximumAcceleration();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator MaximumAcceleration( byte baseValue )
        {
            var instance = new MaximumAcceleration();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class MaximumAcceleration

    //////////////////////////////////////////////////////////////////////////
    // LATITUDE DEGREES
    //////////////////////////////////////////////////////////////////////////
    public class LatitudeDegrees : BaseNumericType
    {
        /* Latitude degrees. */
        public enum Values : byte
        {
            // 0xff
            Unknown = 255,
            // 0xff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + -90.0;
        public const double MaximumValue = ( ( (double)180 * (double)1 ) / (double)1 ) + -90.0;

        private const int _BaseOffset = -90;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 180;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public LatitudeDegrees()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public LatitudeDegrees( double initialValue )
        {
            this.Value = initialValue;
        }

        public LatitudeDegrees( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + -90.0;

        public override double NominalMaximum => ( ( (double)180 * (double)1 ) / (double)1 ) + -90.0;

        public override string Units => " degrees";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Unknown:
                        // case (byte)Values.Error: // Duplicate case value
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            LatitudeDegrees t = obj as LatitudeDegrees;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( LatitudeDegrees t )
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

        public static bool IsInRange( LatitudeDegrees myLatitudeDegrees )
        {
            return ( ( _BaseMinimum <= (byte)myLatitudeDegrees.BaseValue ) &&
                     ( (byte)myLatitudeDegrees.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( LatitudeDegrees myLatitudeDegrees )
        {
            return LatitudeDegrees.IsInRange( myLatitudeDegrees );
        }

        public static implicit operator LatitudeDegrees( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"LatitudeDegrees instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new LatitudeDegrees();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator LatitudeDegrees( byte baseValue )
        {
            var instance = new LatitudeDegrees();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class LatitudeDegrees

    //////////////////////////////////////////////////////////////////////////
    // LONGITUDE DEGREES
    //////////////////////////////////////////////////////////////////////////
    public class LongitudeDegrees : BaseNumericType
    {
        /* Longitude degrees. */
        public enum Values : ushort
        {
            // 0xffff
            Unknown = 65535,
            // 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + -180.0;
        public const double MaximumValue = ( ( (double)360 * (double)1 ) / (double)1 ) + -180.0;

        private const int _BaseOffset = -180;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 360;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public LongitudeDegrees()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public LongitudeDegrees( double initialValue )
        {
            this.Value = initialValue;
        }

        public LongitudeDegrees( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + -180.0;

        public override double NominalMaximum => ( ( (double)360 * (double)1 ) / (double)1 ) + -180.0;

        public override string Units => " degrees";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Unknown:
                        // case (ushort)Values.Error: // Duplicate case value
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            LongitudeDegrees t = obj as LongitudeDegrees;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( LongitudeDegrees t )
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

        public static bool IsInRange( LongitudeDegrees myLongitudeDegrees )
        {
            return ( ( _BaseMinimum <= (ushort)myLongitudeDegrees.BaseValue ) &&
                     ( (ushort)myLongitudeDegrees.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( LongitudeDegrees myLongitudeDegrees )
        {
            return LongitudeDegrees.IsInRange( myLongitudeDegrees );
        }

        public static implicit operator LongitudeDegrees( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"LongitudeDegrees instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new LongitudeDegrees();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator LongitudeDegrees( ushort baseValue )
        {
            var instance = new LongitudeDegrees();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class LongitudeDegrees

    //////////////////////////////////////////////////////////////////////////
    // FRACTION OF A DEGREE
    //////////////////////////////////////////////////////////////////////////
    public class FractionOfADegree : BaseNumericType
    {
        /* Fraction term for both latitude and longitude. */
        public enum Values : uint
        {
            // 0xffffffff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 4294967295,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)2147483645 ) + -1.0;
        public const double MaximumValue = ( ( (double)4294967290 * (double)1 ) / (double)2147483645 ) + -1.0;

        private const int _BaseOffset = -2147483645;
        private const uint _BaseMinimum = 0;
        private const uint _BaseMaximum = 4294967290;
        public const uint _DefaultBaseValue = 4294967295;

        private const long _ScaleMultiplier = 2147483645;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public FractionOfADegree()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public FractionOfADegree( double initialValue )
        {
            this.Value = initialValue;
        }

        public FractionOfADegree( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)2147483645 ) + -1.0;

        public override double NominalMaximum => ( ( (double)4294967290 * (double)1 ) / (double)2147483645 ) + -1.0;

        public override string Units => " degrees";

        public override double Resolution => ( (double)1 / (double)2147483645 );

        public override uint BaseWidth => 32;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                uint baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (uint)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (uint)( Values.Error );
                    }
                    else
                    {
                        baseValue = (uint)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (uint)Values.Error;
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
                        case (uint)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            FractionOfADegree t = obj as FractionOfADegree;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( FractionOfADegree t )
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

        public static bool IsInRange( FractionOfADegree myFractionOfADegree )
        {
            return ( ( _BaseMinimum <= (uint)myFractionOfADegree.BaseValue ) &&
                     ( (uint)myFractionOfADegree.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( FractionOfADegree myFractionOfADegree )
        {
            return FractionOfADegree.IsInRange( myFractionOfADegree );
        }

        public static implicit operator FractionOfADegree( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"FractionOfADegree instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new FractionOfADegree();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator FractionOfADegree( uint baseValue )
        {
            var instance = new FractionOfADegree();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class FractionOfADegree

    //////////////////////////////////////////////////////////////////////////
    // LATITUDE
    //////////////////////////////////////////////////////////////////////////
    public class Latitude : BaseNumericType
    {
        /* Latitude in standard J1939 format. From -210.0 deg (SOUTH) to 211.1008122 deg (NORTH). */
        public enum Values : uint
        {
            // 0xffffffff
            Unknown = 4294967295,
            // 0xffffffff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 4294967295,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10000000 ) + -210.0;
        public const double MaximumValue = ( ( (double)4211008122 * (double)1 ) / (double)10000000 ) + -210.0;

        private const int _BaseOffset = -2100000000;
        private const uint _BaseMinimum = 0;
        private const uint _BaseMaximum = 4211008122;
        public const uint _DefaultBaseValue = 4294967295;

        private const long _ScaleMultiplier = 10000000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Latitude()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Latitude( double initialValue )
        {
            this.Value = initialValue;
        }

        public Latitude( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)10000000 ) + -210.0;

        public override double NominalMaximum => ( ( (double)4211008122 * (double)1 ) / (double)10000000 ) + -210.0;

        public override string Units => " degrees";

        public override double Resolution => ( (double)1 / (double)10000000 );

        public override uint BaseWidth => 32;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                uint baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (uint)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (uint)( Values.Error );
                    }
                    else
                    {
                        baseValue = (uint)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (uint)Values.Error;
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
                        case (uint)Values.Unknown:
                        // case (uint)Values.Error: // Duplicate case value
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Latitude t = obj as Latitude;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Latitude t )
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

        public static bool IsInRange( Latitude myLatitude )
        {
            return ( ( _BaseMinimum <= (uint)myLatitude.BaseValue ) &&
                     ( (uint)myLatitude.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Latitude myLatitude )
        {
            return Latitude.IsInRange( myLatitude );
        }

        public static implicit operator Latitude( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"Latitude instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new Latitude();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator Latitude( uint baseValue )
        {
            var instance = new Latitude();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Latitude

    //////////////////////////////////////////////////////////////////////////
    // LONGITUDE
    //////////////////////////////////////////////////////////////////////////
    public class Longitude : BaseNumericType
    {
        /* Longitude in standard J1939 format. From -210.0 deg (WEST) to 211.1008122 deg (EAST). */
        public enum Values : uint
        {
            // 0xffffffff
            Unknown = 4294967295,
            // 0xffffffff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 4294967295,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10000000 ) + -210.0;
        public const double MaximumValue = ( ( (double)4211008122 * (double)1 ) / (double)10000000 ) + -210.0;

        private const int _BaseOffset = -2100000000;
        private const uint _BaseMinimum = 0;
        private const uint _BaseMaximum = 4211008122;
        public const uint _DefaultBaseValue = 4294967295;

        private const long _ScaleMultiplier = 10000000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Longitude()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Longitude( double initialValue )
        {
            this.Value = initialValue;
        }

        public Longitude( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)10000000 ) + -210.0;

        public override double NominalMaximum => ( ( (double)4211008122 * (double)1 ) / (double)10000000 ) + -210.0;

        public override string Units => " degrees";

        public override double Resolution => ( (double)1 / (double)10000000 );

        public override uint BaseWidth => 32;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                uint baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (uint)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (uint)( Values.Error );
                    }
                    else
                    {
                        baseValue = (uint)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (uint)Values.Error;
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
                        case (uint)Values.Unknown:
                        // case (uint)Values.Error: // Duplicate case value
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Longitude t = obj as Longitude;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Longitude t )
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

        public static bool IsInRange( Longitude myLongitude )
        {
            return ( ( _BaseMinimum <= (uint)myLongitude.BaseValue ) &&
                     ( (uint)myLongitude.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Longitude myLongitude )
        {
            return Longitude.IsInRange( myLongitude );
        }

        public static implicit operator Longitude( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"Longitude instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new Longitude();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator Longitude( uint baseValue )
        {
            var instance = new Longitude();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Longitude

    //////////////////////////////////////////////////////////////////////////
    // SATELLITES
    //////////////////////////////////////////////////////////////////////////
    public class Satellites : BaseNumericType
    {
        /* Number of satellites. */
        public enum Values : byte
        {
            // 0xff
            Unknown = 255,
            // 0xff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)250 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 250;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Satellites()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Satellites( double initialValue )
        {
            this.Value = initialValue;
        }

        public Satellites( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)250 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " satellites";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Unknown:
                        // case (byte)Values.Error: // Duplicate case value
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Satellites t = obj as Satellites;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Satellites t )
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

        public static bool IsInRange( Satellites mySatellites )
        {
            return ( ( _BaseMinimum <= (byte)mySatellites.BaseValue ) &&
                     ( (byte)mySatellites.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Satellites mySatellites )
        {
            return Satellites.IsInRange( mySatellites );
        }

        public static implicit operator Satellites( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"Satellites instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new Satellites();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator Satellites( byte baseValue )
        {
            var instance = new Satellites();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Satellites

    //////////////////////////////////////////////////////////////////////////
    // HDOP
    //////////////////////////////////////////////////////////////////////////
    public class HDOP : BaseNumericType
    {
        /* Horizontal dilution of precision. */
        public enum Values : byte
        {
            // 0xff
            Unknown = 255,
            // 0xff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10 ) + 0.0;
        public const double MaximumValue = ( ( (double)250 * (double)1 ) / (double)10 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 250;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public HDOP()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public HDOP( double initialValue )
        {
            this.Value = initialValue;
        }

        public HDOP( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)10 ) + 0.0;

        public override double NominalMaximum => ( ( (double)250 * (double)1 ) / (double)10 ) + 0.0;

        public override string Units => " Scalar";

        public override double Resolution => ( (double)1 / (double)10 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Unknown:
                        // case (byte)Values.Error: // Duplicate case value
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            HDOP t = obj as HDOP;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( HDOP t )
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

        public static bool IsInRange( HDOP myHDOP )
        {
            return ( ( _BaseMinimum <= (byte)myHDOP.BaseValue ) &&
                     ( (byte)myHDOP.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( HDOP myHDOP )
        {
            return HDOP.IsInRange( myHDOP );
        }

        public static implicit operator HDOP( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"HDOP instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new HDOP();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator HDOP( byte baseValue )
        {
            var instance = new HDOP();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class HDOP

    //////////////////////////////////////////////////////////////////////////
    // ERROR, DISTANCE
    //////////////////////////////////////////////////////////////////////////
    public class ErrorDistance : BaseNumericType
    {
        /* Represents the Advanced Control loop controller error for Surge and Sway (in mm): -32.767 - +32.767 m.
NOTE: Known as 'Error' in bA / MECS - renamed in AVX to avoid a name clash. */
        public enum Values : ushort
        {
            // 0xffff
            Unknown = 65535,
            // 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 65535,
            // 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
            NotFitted = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + -32767.0;
        public const double MaximumValue = ( ( (double)65534 * (double)1 ) / (double)1 ) + -32767.0;

        private const int _BaseOffset = -32767;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65534;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ErrorDistance()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public ErrorDistance( double initialValue )
        {
            this.Value = initialValue;
        }

        public ErrorDistance( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + -32767.0;

        public override double NominalMaximum => ( ( (double)65534 * (double)1 ) / (double)1 ) + -32767.0;

        public override string Units => " mm";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Unknown:
                        // case (ushort)Values.Error: // Duplicate case value
                        // case (ushort)Values.NotFitted: // Duplicate case value
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            ErrorDistance t = obj as ErrorDistance;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( ErrorDistance t )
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

        public static bool IsInRange( ErrorDistance myErrorDistance )
        {
            return ( ( _BaseMinimum <= (ushort)myErrorDistance.BaseValue ) &&
                     ( (ushort)myErrorDistance.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( ErrorDistance myErrorDistance )
        {
            return ErrorDistance.IsInRange( myErrorDistance );
        }

        public static implicit operator ErrorDistance( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"ErrorDistance instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new ErrorDistance();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator ErrorDistance( ushort baseValue )
        {
            var instance = new ErrorDistance();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class ErrorDistance

    //////////////////////////////////////////////////////////////////////////
    // ERROR, ANGULAR
    //////////////////////////////////////////////////////////////////////////
    public class ErrorAngular : BaseNumericType
    {
        /* Represents the Advanced Control loop controller error for Yaw (in 0.1 mrad): -3.2767 - +3.2767 rad.
NOTE: Known as 'Error' in bA / MECS - renamed in AVX to avoid a name clash. */
        public enum Values : ushort
        {
            // 0xffff
            Unknown = 65535,
            // 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 65535,
            // 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
            NotFitted = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10 ) + -3276.7;
        public const double MaximumValue = ( ( (double)65534 * (double)1 ) / (double)10 ) + -3276.7;

        private const int _BaseOffset = -32767;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65534;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ErrorAngular()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public ErrorAngular( double initialValue )
        {
            this.Value = initialValue;
        }

        public ErrorAngular( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)10 ) + -3276.7;

        public override double NominalMaximum => ( ( (double)65534 * (double)1 ) / (double)10 ) + -3276.7;

        public override string Units => " mrad";

        public override double Resolution => ( (double)1 / (double)10 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Unknown:
                        // case (ushort)Values.Error: // Duplicate case value
                        // case (ushort)Values.NotFitted: // Duplicate case value
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            ErrorAngular t = obj as ErrorAngular;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( ErrorAngular t )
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

        public static bool IsInRange( ErrorAngular myErrorAngular )
        {
            return ( ( _BaseMinimum <= (ushort)myErrorAngular.BaseValue ) &&
                     ( (ushort)myErrorAngular.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( ErrorAngular myErrorAngular )
        {
            return ErrorAngular.IsInRange( myErrorAngular );
        }

        public static implicit operator ErrorAngular( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"ErrorAngular instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new ErrorAngular();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator ErrorAngular( ushort baseValue )
        {
            var instance = new ErrorAngular();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class ErrorAngular

    //////////////////////////////////////////////////////////////////////////
    // ALARM CODE
    //////////////////////////////////////////////////////////////////////////
    public class AlarmCode : BaseNumericType
    {
        /* The unique code of an alarm.
This code is globally unique. Any module that sends an alarm of this code has the same type of internal fault. */
        public enum Values : ushort
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)64255 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 64255;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public AlarmCode()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public AlarmCode( double initialValue )
        {
            this.Value = initialValue;
        }

        public AlarmCode( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)64255 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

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

            AlarmCode t = obj as AlarmCode;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( AlarmCode t )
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

        public static bool IsInRange( AlarmCode myAlarmCode )
        {
            return ( ( _BaseMinimum <= (ushort)myAlarmCode.BaseValue ) &&
                     ( (ushort)myAlarmCode.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( AlarmCode myAlarmCode )
        {
            return AlarmCode.IsInRange( myAlarmCode );
        }

        public static implicit operator AlarmCode( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"AlarmCode instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new AlarmCode();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator AlarmCode( ushort baseValue )
        {
            var instance = new AlarmCode();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class AlarmCode

    //////////////////////////////////////////////////////////////////////////
    // ALARM SUBCODE
    //////////////////////////////////////////////////////////////////////////
    public class AlarmSubcode : BaseNumericType
    {
        /* The alarm code specific sub code. Provides detail about the fault or alarm. */
        public enum Values : ushort
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)64255 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 64255;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public AlarmSubcode()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public AlarmSubcode( double initialValue )
        {
            this.Value = initialValue;
        }

        public AlarmSubcode( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)64255 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " None";

        public override double Resolution => ( (double)1 / (double)1 );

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

            AlarmSubcode t = obj as AlarmSubcode;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( AlarmSubcode t )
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

        public static bool IsInRange( AlarmSubcode myAlarmSubcode )
        {
            return ( ( _BaseMinimum <= (ushort)myAlarmSubcode.BaseValue ) &&
                     ( (ushort)myAlarmSubcode.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( AlarmSubcode myAlarmSubcode )
        {
            return AlarmSubcode.IsInRange( myAlarmSubcode );
        }

        public static implicit operator AlarmSubcode( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"AlarmSubcode instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new AlarmSubcode();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator AlarmSubcode( ushort baseValue )
        {
            var instance = new AlarmSubcode();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class AlarmSubcode

    //////////////////////////////////////////////////////////////////////////
    // ALARM ORIGIN
    //////////////////////////////////////////////////////////////////////////
    public class AlarmOrigin : BaseNumericType
    {
        /* The original source of this alarm.
In some situations a module may report a fault that originates from a different module. The alarm generating module may use this
field to distinguish between multiple original modules.
Note that this field may not correspond to a J1939 address. */
        public enum Values : byte
        {
            // 0xff: May be used to indicate that this alarm originates from the source module
            NotApplicable = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)251 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 251;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public AlarmOrigin()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public AlarmOrigin( double initialValue )
        {
            this.Value = initialValue;
        }

        public AlarmOrigin( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)251 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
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
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.NotApplicable:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.NotApplicable:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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

            AlarmOrigin t = obj as AlarmOrigin;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( AlarmOrigin t )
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

        public static bool IsInRange( AlarmOrigin myAlarmOrigin )
        {
            return ( ( _BaseMinimum <= (byte)myAlarmOrigin.BaseValue ) &&
                     ( (byte)myAlarmOrigin.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( AlarmOrigin myAlarmOrigin )
        {
            // return true for any type entries marked as valid
            switch ((byte)myAlarmOrigin.BaseValue)
            {
            case (byte)Values.NotApplicable:
                return true;
            default:
                break;
            }

            return AlarmOrigin.IsInRange( myAlarmOrigin );
        }

        public static implicit operator AlarmOrigin( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"AlarmOrigin instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new AlarmOrigin();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator AlarmOrigin( byte baseValue )
        {
            var instance = new AlarmOrigin();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class AlarmOrigin

    //////////////////////////////////////////////////////////////////////////
    // ERROR CODE
    //////////////////////////////////////////////////////////////////////////
    public class ErrorCode : BaseNumericType
    {
        /* The unique code of the error; identifies the error or fault reason.
The encoding of the Error Code is defined by the implementation. */
        public enum Values : ushort
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)65535 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65535;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ErrorCode()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public ErrorCode( double initialValue )
        {
            this.Value = initialValue;
        }

        public ErrorCode( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)65535 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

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

            ErrorCode t = obj as ErrorCode;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( ErrorCode t )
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

        public static bool IsInRange( ErrorCode myErrorCode )
        {
            return ( ( _BaseMinimum <= (ushort)myErrorCode.BaseValue ) &&
                     ( (ushort)myErrorCode.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( ErrorCode myErrorCode )
        {
            return ErrorCode.IsInRange( myErrorCode );
        }

        public static implicit operator ErrorCode( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"ErrorCode instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new ErrorCode();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator ErrorCode( ushort baseValue )
        {
            var instance = new ErrorCode();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class ErrorCode

    //////////////////////////////////////////////////////////////////////////
    // ERROR SUBCODE
    //////////////////////////////////////////////////////////////////////////
    public class ErrorSubcode : BaseNumericType
    {
        /* The Error Subcode identifies the location, i.e., the specific component instance to which the error pertains.
The encoding of the Error Subcode is defined by the implementation. */
        public enum Values : ushort
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)65535 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65535;
        public const ushort _DefaultBaseValue = 65535;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ErrorSubcode()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public ErrorSubcode( double initialValue )
        {
            this.Value = initialValue;
        }

        public ErrorSubcode( Values initialValue )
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

        public override double NominalMaximum => ( ( (double)65535 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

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

            ErrorSubcode t = obj as ErrorSubcode;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( ErrorSubcode t )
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

        public static bool IsInRange( ErrorSubcode myErrorSubcode )
        {
            return ( ( _BaseMinimum <= (ushort)myErrorSubcode.BaseValue ) &&
                     ( (ushort)myErrorSubcode.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( ErrorSubcode myErrorSubcode )
        {
            return ErrorSubcode.IsInRange( myErrorSubcode );
        }

        public static implicit operator ErrorSubcode( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"ErrorSubcode instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new ErrorSubcode();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator ErrorSubcode( ushort baseValue )
        {
            var instance = new ErrorSubcode();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class ErrorSubcode

    //////////////////////////////////////////////////////////////////////////
    // POWER, BIPOLAR
    //////////////////////////////////////////////////////////////////////////
    public class PowerBipolar : BaseNumericType
    {
        /* Power from -32750000 to 32750000 Watts (32.75 MW) with 1000 W (1 kW) resolution. */
        public enum Values : ushort
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1000 ) / (double)1 ) + -32750000.0;
        public const double MaximumValue = ( ( (double)65500 * (double)1000 ) / (double)1 ) + -32750000.0;

        private const int _BaseOffset = -32750;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65500;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1000;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PowerBipolar()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public PowerBipolar( double initialValue )
        {
            this.Value = initialValue;
        }

        public PowerBipolar( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1000 ) / (double)1 ) + -32750000.0;

        public override double NominalMaximum => ( ( (double)65500 * (double)1000 ) / (double)1 ) + -32750000.0;

        public override string Units => " W";

        public override double Resolution => ( (double)1000 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            PowerBipolar t = obj as PowerBipolar;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( PowerBipolar t )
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

        public static bool IsInRange( PowerBipolar myPowerBipolar )
        {
            return ( ( _BaseMinimum <= (ushort)myPowerBipolar.BaseValue ) &&
                     ( (ushort)myPowerBipolar.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PowerBipolar myPowerBipolar )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myPowerBipolar.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return PowerBipolar.IsInRange( myPowerBipolar );
        }

        public static implicit operator PowerBipolar( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"PowerBipolar instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new PowerBipolar();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator PowerBipolar( ushort baseValue )
        {
            var instance = new PowerBipolar();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PowerBipolar

    //////////////////////////////////////////////////////////////////////////
    // ENERGY
    //////////////////////////////////////////////////////////////////////////
    public class Energy : BaseNumericType
    {
        /* Energy from 0 to 65000 kWh with 1 kWh resolution. */
        public enum Values : ushort
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)65000 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65000;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)65000 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " kWh";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (ushort)myEnergy.BaseValue ) &&
                     ( (ushort)myEnergy.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Energy myEnergy )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myEnergy.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return Energy.IsInRange( myEnergy );
        }

        public static implicit operator Energy( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"Energy instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new Energy();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator Energy( ushort baseValue )
        {
            var instance = new Energy();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Energy

    //////////////////////////////////////////////////////////////////////////
    // ENERGY, SHORTISH
    //////////////////////////////////////////////////////////////////////////
    public class EnergyShortish : BaseNumericType
    {
        /* Energy from 0 to 8000 kWh with 0.5 kWh resolution. */
        public enum Values : ushort
        {
            // 0x3ffe
            Error = 16382,
            // 0x3fff
            NotFitted = 16383,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)2 ) + 0.0;
        public const double MaximumValue = ( ( (double)16000 * (double)1 ) / (double)2 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 16000;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 2;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public EnergyShortish()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public EnergyShortish( double initialValue )
        {
            this.Value = initialValue;
        }

        public EnergyShortish( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)2 ) + 0.0;

        public override double NominalMaximum => ( ( (double)16000 * (double)1 ) / (double)2 ) + 0.0;

        public override string Units => " kWh";

        public override double Resolution => ( (double)1 / (double)2 );

        public override uint BaseWidth => 14;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            EnergyShortish t = obj as EnergyShortish;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( EnergyShortish t )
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

        public static bool IsInRange( EnergyShortish myEnergyShortish )
        {
            return ( ( _BaseMinimum <= (ushort)myEnergyShortish.BaseValue ) &&
                     ( (ushort)myEnergyShortish.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( EnergyShortish myEnergyShortish )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myEnergyShortish.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return EnergyShortish.IsInRange( myEnergyShortish );
        }

        public static implicit operator EnergyShortish( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"EnergyShortish instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new EnergyShortish();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator EnergyShortish( ushort baseValue )
        {
            var instance = new EnergyShortish();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class EnergyShortish

    //////////////////////////////////////////////////////////////////////////
    // CONTROL STATION
    //////////////////////////////////////////////////////////////////////////
    public class ControlStation : BaseNumericType
    {
        /* The control station location. */
        public enum Values : byte
        {
            // 0x0
            Unknown = 0,
            // 0x7
            Error = 7,
        };

        public const double MinimumValue = ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)6 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 1;
        private const byte _BaseMaximum = 6;
        public const byte _DefaultBaseValue = 7;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ControlStation()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public ControlStation( double initialValue )
        {
            this.Value = initialValue;
        }

        public ControlStation( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)6 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 3;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Unknown:
                        case (byte)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            ControlStation t = obj as ControlStation;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( ControlStation t )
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

        public static bool IsInRange( ControlStation myControlStation )
        {
            return ( ( _BaseMinimum <= (byte)myControlStation.BaseValue ) &&
                     ( (byte)myControlStation.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( ControlStation myControlStation )
        {
            // return true for any type entries marked as valid
            switch ((byte)myControlStation.BaseValue)
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            return ControlStation.IsInRange( myControlStation );
        }

        public static implicit operator ControlStation( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"ControlStation instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new ControlStation();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator ControlStation( byte baseValue )
        {
            var instance = new ControlStation();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class ControlStation

    //////////////////////////////////////////////////////////////////////////
    // OPERATOR POSITION
    //////////////////////////////////////////////////////////////////////////
    public class OperatorPosition : BaseNumericType
    {
        /* The operator position location within the control station. */
        public enum Values : byte
        {
            // 0x0
            Unknown = 0,
            // 0x7
            Error = 7,
        };

        public const double MinimumValue = ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)4 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 1;
        private const byte _BaseMaximum = 4;
        public const byte _DefaultBaseValue = 7;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public OperatorPosition()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public OperatorPosition( double initialValue )
        {
            this.Value = initialValue;
        }

        public OperatorPosition( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)4 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 3;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Unknown:
                        case (byte)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            OperatorPosition t = obj as OperatorPosition;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( OperatorPosition t )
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

        public static bool IsInRange( OperatorPosition myOperatorPosition )
        {
            return ( ( _BaseMinimum <= (byte)myOperatorPosition.BaseValue ) &&
                     ( (byte)myOperatorPosition.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( OperatorPosition myOperatorPosition )
        {
            // return true for any type entries marked as valid
            switch ((byte)myOperatorPosition.BaseValue)
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            return OperatorPosition.IsInRange( myOperatorPosition );
        }

        public static implicit operator OperatorPosition( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"OperatorPosition instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new OperatorPosition();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator OperatorPosition( byte baseValue )
        {
            var instance = new OperatorPosition();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class OperatorPosition

    //////////////////////////////////////////////////////////////////////////
    // CONTROL SET
    //////////////////////////////////////////////////////////////////////////
    public class ControlSet : BaseNumericType
    {
        /* The control set instance within the operator position. */
        public enum Values : byte
        {
            // 0x0
            Unknown = 0,
            // 0x7
            Error = 7,
        };

        public const double MinimumValue = ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)4 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 1;
        private const byte _BaseMaximum = 4;
        public const byte _DefaultBaseValue = 7;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ControlSet()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public ControlSet( double initialValue )
        {
            this.Value = initialValue;
        }

        public ControlSet( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)4 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 3;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Unknown:
                        case (byte)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            ControlSet t = obj as ControlSet;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( ControlSet t )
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

        public static bool IsInRange( ControlSet myControlSet )
        {
            return ( ( _BaseMinimum <= (byte)myControlSet.BaseValue ) &&
                     ( (byte)myControlSet.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( ControlSet myControlSet )
        {
            // return true for any type entries marked as valid
            switch ((byte)myControlSet.BaseValue)
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            return ControlSet.IsInRange( myControlSet );
        }

        public static implicit operator ControlSet( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"ControlSet instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new ControlSet();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator ControlSet( byte baseValue )
        {
            var instance = new ControlSet();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class ControlSet

    //////////////////////////////////////////////////////////////////////////
    // PROPULSION INVERTER
    //////////////////////////////////////////////////////////////////////////
    public class PropulsionInverter : BaseNumericType
    {
        /* The propulsion inverter instance within the electric propulsion line. */
        public enum Values : byte
        {
            // 0x0
            Unknown = 0,
            // 0xf
            Error = 15,
        };

        public const double MinimumValue = ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)14 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 1;
        private const byte _BaseMaximum = 14;
        public const byte _DefaultBaseValue = 15;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PropulsionInverter()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public PropulsionInverter( double initialValue )
        {
            this.Value = initialValue;
        }

        public PropulsionInverter( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)14 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 4;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Unknown:
                        case (byte)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            PropulsionInverter t = obj as PropulsionInverter;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( PropulsionInverter t )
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

        public static bool IsInRange( PropulsionInverter myPropulsionInverter )
        {
            return ( ( _BaseMinimum <= (byte)myPropulsionInverter.BaseValue ) &&
                     ( (byte)myPropulsionInverter.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PropulsionInverter myPropulsionInverter )
        {
            // return true for any type entries marked as valid
            switch ((byte)myPropulsionInverter.BaseValue)
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            return PropulsionInverter.IsInRange( myPropulsionInverter );
        }

        public static implicit operator PropulsionInverter( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"PropulsionInverter instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new PropulsionInverter();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator PropulsionInverter( byte baseValue )
        {
            var instance = new PropulsionInverter();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PropulsionInverter

    //////////////////////////////////////////////////////////////////////////
    // GENSET
    //////////////////////////////////////////////////////////////////////////
    public class Genset : BaseNumericType
    {
        /* The genset instance within the high voltage power system. */
        public enum Values : byte
        {
            // 0x0
            Unknown = 0,
            // 0xf
            Error = 15,
        };

        public const double MinimumValue = ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)14 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 1;
        private const byte _BaseMaximum = 14;
        public const byte _DefaultBaseValue = 15;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Genset()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Genset( double initialValue )
        {
            this.Value = initialValue;
        }

        public Genset( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)14 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 4;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Unknown:
                        case (byte)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Genset t = obj as Genset;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Genset t )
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

        public static bool IsInRange( Genset myGenset )
        {
            return ( ( _BaseMinimum <= (byte)myGenset.BaseValue ) &&
                     ( (byte)myGenset.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Genset myGenset )
        {
            // return true for any type entries marked as valid
            switch ((byte)myGenset.BaseValue)
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            return Genset.IsInRange( myGenset );
        }

        public static implicit operator Genset( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"Genset instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new Genset();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator Genset( byte baseValue )
        {
            var instance = new Genset();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Genset

    //////////////////////////////////////////////////////////////////////////
    // BATTERY STRING GROUP
    //////////////////////////////////////////////////////////////////////////
    public class BatteryStringGroup : BaseNumericType
    {
        /* The battery string group instance within the high voltage electrical system. A string group consists
of a DC/DC converter, plus one or more battery strings. */
        public enum Values : byte
        {
            // 0x0
            Unknown = 0,
            // 0x1f
            Error = 31,
        };

        public const double MinimumValue = ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)30 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 1;
        private const byte _BaseMaximum = 30;
        public const byte _DefaultBaseValue = 31;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public BatteryStringGroup()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public BatteryStringGroup( double initialValue )
        {
            this.Value = initialValue;
        }

        public BatteryStringGroup( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)30 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 5;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Unknown:
                        case (byte)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            BatteryStringGroup t = obj as BatteryStringGroup;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( BatteryStringGroup t )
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

        public static bool IsInRange( BatteryStringGroup myBatteryStringGroup )
        {
            return ( ( _BaseMinimum <= (byte)myBatteryStringGroup.BaseValue ) &&
                     ( (byte)myBatteryStringGroup.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( BatteryStringGroup myBatteryStringGroup )
        {
            // return true for any type entries marked as valid
            switch ((byte)myBatteryStringGroup.BaseValue)
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            return BatteryStringGroup.IsInRange( myBatteryStringGroup );
        }

        public static implicit operator BatteryStringGroup( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"BatteryStringGroup instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new BatteryStringGroup();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator BatteryStringGroup( byte baseValue )
        {
            var instance = new BatteryStringGroup();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class BatteryStringGroup

    //////////////////////////////////////////////////////////////////////////
    // BATTERY STRING
    //////////////////////////////////////////////////////////////////////////
    public class BatteryString : BaseNumericType
    {
        /* The battery string instance within the high voltage electrical system. */
        public enum Values : byte
        {
            // 0x0
            Unknown = 0,
            // 0xff
            Error = 255,
        };

        public const double MinimumValue = ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)254 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 1;
        private const byte _BaseMaximum = 254;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public BatteryString()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public BatteryString( double initialValue )
        {
            this.Value = initialValue;
        }

        public BatteryString( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)254 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Unknown:
                        case (byte)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            BatteryString t = obj as BatteryString;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( BatteryString t )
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

        public static bool IsInRange( BatteryString myBatteryString )
        {
            return ( ( _BaseMinimum <= (byte)myBatteryString.BaseValue ) &&
                     ( (byte)myBatteryString.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( BatteryString myBatteryString )
        {
            // return true for any type entries marked as valid
            switch ((byte)myBatteryString.BaseValue)
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            return BatteryString.IsInRange( myBatteryString );
        }

        public static implicit operator BatteryString( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"BatteryString instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new BatteryString();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator BatteryString( byte baseValue )
        {
            var instance = new BatteryString();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class BatteryString

    //////////////////////////////////////////////////////////////////////////
    // BATTERY STACK
    //////////////////////////////////////////////////////////////////////////
    public class BatteryStack : BaseNumericType
    {
        /* The battery stack instance within the battery system. A battery stack consists of one
or more modules physically stacked together. */
        public enum Values : byte
        {
            // 0x0
            Unknown = 0,
            // 0xff
            Error = 255,
        };

        public const double MinimumValue = ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)254 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 1;
        private const byte _BaseMaximum = 254;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public BatteryStack()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public BatteryStack( double initialValue )
        {
            this.Value = initialValue;
        }

        public BatteryStack( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)254 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Unknown:
                        case (byte)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            BatteryStack t = obj as BatteryStack;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( BatteryStack t )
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

        public static bool IsInRange( BatteryStack myBatteryStack )
        {
            return ( ( _BaseMinimum <= (byte)myBatteryStack.BaseValue ) &&
                     ( (byte)myBatteryStack.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( BatteryStack myBatteryStack )
        {
            // return true for any type entries marked as valid
            switch ((byte)myBatteryStack.BaseValue)
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            return BatteryStack.IsInRange( myBatteryStack );
        }

        public static implicit operator BatteryStack( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"BatteryStack instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new BatteryStack();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator BatteryStack( byte baseValue )
        {
            var instance = new BatteryStack();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class BatteryStack

    //////////////////////////////////////////////////////////////////////////
    // ELECTRIC CONVERTER
    //////////////////////////////////////////////////////////////////////////
    public class ElectricConverter : BaseNumericType
    {
        /* Each converter instance is identified by the combination of the Function + Subsystem + Converter fields.
Each converter instance within a subsystem is enumerated from 1 to N. */
        public enum Values : byte
        {
            // 0x0
            Unknown = 0,
            // 0xf
            Error = 15,
        };

        public const double MinimumValue = ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)14 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 1;
        private const byte _BaseMaximum = 14;
        public const byte _DefaultBaseValue = 15;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ElectricConverter()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public ElectricConverter( double initialValue )
        {
            this.Value = initialValue;
        }

        public ElectricConverter( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)14 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 4;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Unknown:
                        case (byte)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            ElectricConverter t = obj as ElectricConverter;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( ElectricConverter t )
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

        public static bool IsInRange( ElectricConverter myElectricConverter )
        {
            return ( ( _BaseMinimum <= (byte)myElectricConverter.BaseValue ) &&
                     ( (byte)myElectricConverter.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( ElectricConverter myElectricConverter )
        {
            // return true for any type entries marked as valid
            switch ((byte)myElectricConverter.BaseValue)
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            return ElectricConverter.IsInRange( myElectricConverter );
        }

        public static implicit operator ElectricConverter( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"ElectricConverter instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new ElectricConverter();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator ElectricConverter( byte baseValue )
        {
            var instance = new ElectricConverter();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class ElectricConverter

    //////////////////////////////////////////////////////////////////////////
    // SHORE CHARGING INLET
    //////////////////////////////////////////////////////////////////////////
    public class ShoreChargingInlet : BaseNumericType
    {
        /* The shore charging inlet instance within the high voltage electrical system. */
        public enum Values : byte
        {
            // 0x0
            Unknown = 0,
            // 0xf
            Error = 15,
        };

        public const double MinimumValue = ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)14 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 1;
        private const byte _BaseMaximum = 14;
        public const byte _DefaultBaseValue = 15;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ShoreChargingInlet()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public ShoreChargingInlet( double initialValue )
        {
            this.Value = initialValue;
        }

        public ShoreChargingInlet( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)14 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 4;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Unknown:
                        case (byte)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            ShoreChargingInlet t = obj as ShoreChargingInlet;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( ShoreChargingInlet t )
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

        public static bool IsInRange( ShoreChargingInlet myShoreChargingInlet )
        {
            return ( ( _BaseMinimum <= (byte)myShoreChargingInlet.BaseValue ) &&
                     ( (byte)myShoreChargingInlet.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( ShoreChargingInlet myShoreChargingInlet )
        {
            // return true for any type entries marked as valid
            switch ((byte)myShoreChargingInlet.BaseValue)
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            return ShoreChargingInlet.IsInRange( myShoreChargingInlet );
        }

        public static implicit operator ShoreChargingInlet( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"ShoreChargingInlet instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new ShoreChargingInlet();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator ShoreChargingInlet( byte baseValue )
        {
            var instance = new ShoreChargingInlet();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class ShoreChargingInlet

    //////////////////////////////////////////////////////////////////////////
    // HOUSE LOAD
    //////////////////////////////////////////////////////////////////////////
    public class HouseLoad : BaseNumericType
    {
        /* The house load instance within the high voltage electrical system. */
        public enum Values : byte
        {
            // 0x0
            Unknown = 0,
            // 0xf
            Error = 15,
        };

        public const double MinimumValue = ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)14 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 1;
        private const byte _BaseMaximum = 14;
        public const byte _DefaultBaseValue = 15;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public HouseLoad()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public HouseLoad( double initialValue )
        {
            this.Value = initialValue;
        }

        public HouseLoad( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)14 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 4;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Unknown:
                        case (byte)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            HouseLoad t = obj as HouseLoad;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( HouseLoad t )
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

        public static bool IsInRange( HouseLoad myHouseLoad )
        {
            return ( ( _BaseMinimum <= (byte)myHouseLoad.BaseValue ) &&
                     ( (byte)myHouseLoad.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( HouseLoad myHouseLoad )
        {
            // return true for any type entries marked as valid
            switch ((byte)myHouseLoad.BaseValue)
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            return HouseLoad.IsInRange( myHouseLoad );
        }

        public static implicit operator HouseLoad( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"HouseLoad instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new HouseLoad();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator HouseLoad( byte baseValue )
        {
            var instance = new HouseLoad();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class HouseLoad

    //////////////////////////////////////////////////////////////////////////
    // COUNT
    //////////////////////////////////////////////////////////////////////////
    public class Count : BaseNumericType
    {
        /* Generic count */
        public enum Values : byte
        {
            // 0xff
            Error = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)254 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 254;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Count()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Count( double initialValue )
        {
            this.Value = initialValue;
        }

        public Count( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)254 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Count t = obj as Count;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Count t )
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

        public static bool IsInRange( Count myCount )
        {
            return ( ( _BaseMinimum <= (byte)myCount.BaseValue ) &&
                     ( (byte)myCount.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Count myCount )
        {
            return Count.IsInRange( myCount );
        }

        public static implicit operator Count( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"Count instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new Count();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator Count( byte baseValue )
        {
            var instance = new Count();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Count

    //////////////////////////////////////////////////////////////////////////
    // RANGE, DISTANCE
    //////////////////////////////////////////////////////////////////////////
    public class RangeDistance : BaseNumericType
    {
        /* Distance from 0 to 6,550km with 100m resolution. */
        public enum Values : ushort
        {
            // 0xfffd
            Unlimited = 65533,
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)100 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)65500 * (double)100 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65500;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 100;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public RangeDistance()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public RangeDistance( double initialValue )
        {
            this.Value = initialValue;
        }

        public RangeDistance( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)100 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)65500 * (double)100 ) / (double)1 ) + 0.0;

        public override string Units => " m";

        public override double Resolution => ( (double)100 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Unlimited:
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.Unlimited:
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            RangeDistance t = obj as RangeDistance;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( RangeDistance t )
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

        public static bool IsInRange( RangeDistance myRangeDistance )
        {
            return ( ( _BaseMinimum <= (ushort)myRangeDistance.BaseValue ) &&
                     ( (ushort)myRangeDistance.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( RangeDistance myRangeDistance )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myRangeDistance.BaseValue)
            {
            case (ushort)Values.Unlimited:
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return RangeDistance.IsInRange( myRangeDistance );
        }

        public static implicit operator RangeDistance( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"RangeDistance instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new RangeDistance();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator RangeDistance( ushort baseValue )
        {
            var instance = new RangeDistance();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class RangeDistance

    //////////////////////////////////////////////////////////////////////////
    // RANGE, TIME
    //////////////////////////////////////////////////////////////////////////
    public class RangeTime : BaseNumericType
    {
        /* Time from 0 to 6,550 minutes (~4.5 days) with 6 second (0.1 minute) resolution. */
        public enum Values : ushort
        {
            // 0xfffd
            Unlimited = 65533,
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)6 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)65500 * (double)6 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65500;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 6;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public RangeTime()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public RangeTime( double initialValue )
        {
            this.Value = initialValue;
        }

        public RangeTime( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)6 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)65500 * (double)6 ) / (double)1 ) + 0.0;

        public override string Units => " s";

        public override double Resolution => ( (double)6 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.Unlimited:
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.Unlimited:
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            RangeTime t = obj as RangeTime;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( RangeTime t )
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

        public static bool IsInRange( RangeTime myRangeTime )
        {
            return ( ( _BaseMinimum <= (ushort)myRangeTime.BaseValue ) &&
                     ( (ushort)myRangeTime.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( RangeTime myRangeTime )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myRangeTime.BaseValue)
            {
            case (ushort)Values.Unlimited:
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return RangeTime.IsInRange( myRangeTime );
        }

        public static implicit operator RangeTime( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"RangeTime instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new RangeTime();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator RangeTime( ushort baseValue )
        {
            var instance = new RangeTime();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class RangeTime

    //////////////////////////////////////////////////////////////////////////
    // TORQUE, BIPOLAR
    //////////////////////////////////////////////////////////////////////////
    public class TorqueBipolar : BaseNumericType
    {
        /* Power from -32500 to 32500 Newton-metres (+/-32.5kN m) with 1N m resolution. */
        public enum Values : short
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        public const double MinimumValue = ( ( (double)-32500 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)32500 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32500;
        private const short _BaseMaximum = 32500;
        private const short _DefaultBaseValue = (short)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TorqueBipolar()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public TorqueBipolar( double initialValue )
        {
            this.Value = initialValue;
        }

        public TorqueBipolar( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32500 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32500 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " N m";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (short)( Values.Error );
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (short)Values.Error;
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
                        case (short)Values.Error:
                        case (short)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (short)this.BaseValue )
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            TorqueBipolar t = obj as TorqueBipolar;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( TorqueBipolar t )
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

        public static bool IsInRange( TorqueBipolar myTorqueBipolar )
        {
            return ( ( _BaseMinimum <= (short)myTorqueBipolar.BaseValue ) &&
                     ( (short)myTorqueBipolar.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( TorqueBipolar myTorqueBipolar )
        {
            // return true for any type entries marked as valid
            switch ((short)myTorqueBipolar.BaseValue)
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            return TorqueBipolar.IsInRange( myTorqueBipolar );
        }

        public static implicit operator TorqueBipolar( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"TorqueBipolar instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"TorqueBipolar instantiated with baseValue ({baseValue}) < TorqueBipolar.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new TorqueBipolar();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator TorqueBipolar( short baseValue )
        {
            var instance = new TorqueBipolar();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class TorqueBipolar

    //////////////////////////////////////////////////////////////////////////
    // TIME INTERVAL, SHORT
    //////////////////////////////////////////////////////////////////////////
    public class TimeIntervalShort : BaseNumericType
    {
        /* Time interval from 0 to 250 s with second resolution. Values higher than 250 seconds can be represented by Out of Range High */
        public enum Values : byte
        {
            // 0xfd
            OutOfRangeHigh = 253,
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)250 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 250;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TimeIntervalShort()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public TimeIntervalShort( double initialValue )
        {
            this.Value = initialValue;
        }

        public TimeIntervalShort( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)250 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " s";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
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
                        case (byte)Values.OutOfRangeHigh:
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.OutOfRangeHigh:
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            TimeIntervalShort t = obj as TimeIntervalShort;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( TimeIntervalShort t )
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

        public static bool IsInRange( TimeIntervalShort myTimeIntervalShort )
        {
            return ( ( _BaseMinimum <= (byte)myTimeIntervalShort.BaseValue ) &&
                     ( (byte)myTimeIntervalShort.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( TimeIntervalShort myTimeIntervalShort )
        {
            // return true for any type entries marked as valid
            switch ((byte)myTimeIntervalShort.BaseValue)
            {
            case (byte)Values.OutOfRangeHigh:
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return TimeIntervalShort.IsInRange( myTimeIntervalShort );
        }

        public static implicit operator TimeIntervalShort( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"TimeIntervalShort instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new TimeIntervalShort();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator TimeIntervalShort( byte baseValue )
        {
            var instance = new TimeIntervalShort();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class TimeIntervalShort

    //////////////////////////////////////////////////////////////////////////
    // TIME INTERVAL, COARSE
    //////////////////////////////////////////////////////////////////////////
    public class TimeIntervalCoarse : BaseNumericType
    {
        /* Time interval from 0 to 7.5 days with 10 second resolution */
        public enum Values : ushort
        {
            // 0xfffd
            OutOfRangeHigh = 65533,
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted = 65535,
        };

        public const double MinimumValue = ( ( (double)0 * (double)10 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)65500 * (double)10 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65500;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 10;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TimeIntervalCoarse()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public TimeIntervalCoarse( double initialValue )
        {
            this.Value = initialValue;
        }

        public TimeIntervalCoarse( Values initialValue )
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
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)10 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)65500 * (double)10 ) / (double)1 ) + 0.0;

        public override string Units => " s";

        public override double Resolution => ( (double)10 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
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
                        case (ushort)Values.OutOfRangeHigh:
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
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
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.OutOfRangeHigh:
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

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
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            TimeIntervalCoarse t = obj as TimeIntervalCoarse;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( TimeIntervalCoarse t )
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

        public static bool IsInRange( TimeIntervalCoarse myTimeIntervalCoarse )
        {
            return ( ( _BaseMinimum <= (ushort)myTimeIntervalCoarse.BaseValue ) &&
                     ( (ushort)myTimeIntervalCoarse.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( TimeIntervalCoarse myTimeIntervalCoarse )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myTimeIntervalCoarse.BaseValue)
            {
            case (ushort)Values.OutOfRangeHigh:
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return TimeIntervalCoarse.IsInRange( myTimeIntervalCoarse );
        }

        public static implicit operator TimeIntervalCoarse( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"TimeIntervalCoarse instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new TimeIntervalCoarse();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator TimeIntervalCoarse( ushort baseValue )
        {
            var instance = new TimeIntervalCoarse();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class TimeIntervalCoarse


// Structs

    // MONITORED TEMPERATURE

    public class MonitoredTemperature
    {
        public HamJet.Types.XCTypes.Temperature Value = new HamJet.Types.XCTypes.Temperature();
        public HamJet.Types.XCTypes.MonitoredStatus Status = new HamJet.Types.XCTypes.MonitoredStatus();

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            Value.PackInto( packer );
            Status.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            Value.UnpackFrom( unpacker );
            Status.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{Value: {Value}, Status: {Status}}}";
        }

        public void Deconstruct( out HamJet.Types.XCTypes.Temperature Value, out HamJet.Types.XCTypes.MonitoredStatus Status )
        {
            Value = this.Value;
            Status = this.Status;
        }

        public static implicit operator(HamJet.Types.XCTypes.Temperature Value, HamJet.Types.XCTypes.MonitoredStatus Status)( MonitoredTemperature value ) =>
        (
            value.Value,
            value.Status
        );

        // PENDING - struct entries not yet supported in C#
        // static const MonitoredTemperature NotFitted = { Temperature::Values::NotFitted, MonitoredStatus::OK };
    };

    // MONITORED TEMPERATURE, FINE

    public class MonitoredTemperatureFine
    {
        public HamJet.Types.XCTypes.TemperatureFine Value = new HamJet.Types.XCTypes.TemperatureFine();
        public HamJet.Types.XCTypes.MonitoredStatus Status = new HamJet.Types.XCTypes.MonitoredStatus();

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            Value.PackInto( packer );
            Status.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            Value.UnpackFrom( unpacker );
            Status.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{Value: {Value}, Status: {Status}}}";
        }

        public void Deconstruct( out HamJet.Types.XCTypes.TemperatureFine Value, out HamJet.Types.XCTypes.MonitoredStatus Status )
        {
            Value = this.Value;
            Status = this.Status;
        }

        public static implicit operator(HamJet.Types.XCTypes.TemperatureFine Value, HamJet.Types.XCTypes.MonitoredStatus Status)( MonitoredTemperatureFine value ) =>
        (
            value.Value,
            value.Status
        );

        // PENDING - struct entries not yet supported in C#
        // static const MonitoredTemperatureFine NotFitted = { TemperatureFine::Values::NotFitted, MonitoredStatus::OK };
    };

    // MONITORED PERCENTAGE, SHORT

    public class MonitoredPercentageShort
    {
        public HamJet.Types.XCTypes.PercentageShort Value = new HamJet.Types.XCTypes.PercentageShort();
        public HamJet.Types.XCTypes.MonitoredStatus Status = new HamJet.Types.XCTypes.MonitoredStatus();

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            Value.PackInto( packer );
            Status.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            Value.UnpackFrom( unpacker );
            Status.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{Value: {Value}, Status: {Status}}}";
        }

        public void Deconstruct( out HamJet.Types.XCTypes.PercentageShort Value, out HamJet.Types.XCTypes.MonitoredStatus Status )
        {
            Value = this.Value;
            Status = this.Status;
        }

        public static implicit operator(HamJet.Types.XCTypes.PercentageShort Value, HamJet.Types.XCTypes.MonitoredStatus Status)( MonitoredPercentageShort value ) =>
        (
            value.Value,
            value.Status
        );

        // PENDING - struct entries not yet supported in C#
        // static const MonitoredPercentageShort NotFitted = { PercentageShort::Values::NotFitted, MonitoredStatus::OK };
    };

    // MONITORED VOLTAGE, SHORTISH

    public class MonitoredVoltageShortish
    {
        public HamJet.Types.XCTypes.VoltageShortish Value = new HamJet.Types.XCTypes.VoltageShortish();
        public HamJet.Types.XCTypes.MonitoredStatus Status = new HamJet.Types.XCTypes.MonitoredStatus();

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            Value.PackInto( packer );
            Status.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            Value.UnpackFrom( unpacker );
            Status.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{Value: {Value}, Status: {Status}}}";
        }

        public void Deconstruct( out HamJet.Types.XCTypes.VoltageShortish Value, out HamJet.Types.XCTypes.MonitoredStatus Status )
        {
            Value = this.Value;
            Status = this.Status;
        }

        public static implicit operator(HamJet.Types.XCTypes.VoltageShortish Value, HamJet.Types.XCTypes.MonitoredStatus Status)( MonitoredVoltageShortish value ) =>
        (
            value.Value,
            value.Status
        );

        // PENDING - struct entries not yet supported in C#
        // static const MonitoredVoltageShortish NotFitted = { VoltageShortish::Values::NotFitted, MonitoredStatus::OK };
    };

    // MONITORED VOLTAGE, LOW

    public class MonitoredVoltageLow
    {
        public HamJet.Types.XCTypes.VoltageLow Value = new HamJet.Types.XCTypes.VoltageLow();
        public HamJet.Types.XCTypes.MonitoredStatus Status = new HamJet.Types.XCTypes.MonitoredStatus();

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            Value.PackInto( packer );
            Status.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            Value.UnpackFrom( unpacker );
            Status.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{Value: {Value}, Status: {Status}}}";
        }

        public void Deconstruct( out HamJet.Types.XCTypes.VoltageLow Value, out HamJet.Types.XCTypes.MonitoredStatus Status )
        {
            Value = this.Value;
            Status = this.Status;
        }

        public static implicit operator(HamJet.Types.XCTypes.VoltageLow Value, HamJet.Types.XCTypes.MonitoredStatus Status)( MonitoredVoltageLow value ) =>
        (
            value.Value,
            value.Status
        );

        // PENDING - struct entries not yet supported in C#
        // static const MonitoredVoltageLow NotFitted = { VoltageLow::Values::NotFitted, MonitoredStatus::OK };
    };

    // MONITORED CURRENT, BIPOLAR, VERY HIGH, SHORTISH

    public class MonitoredCurrentBipolarVeryHighShortish
    {
        public HamJet.Types.XCTypes.CurrentBipolarVeryHighShortish Value = new HamJet.Types.XCTypes.CurrentBipolarVeryHighShortish();
        public HamJet.Types.XCTypes.MonitoredStatus Status = new HamJet.Types.XCTypes.MonitoredStatus();

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            Value.PackInto( packer );
            Status.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            Value.UnpackFrom( unpacker );
            Status.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{Value: {Value}, Status: {Status}}}";
        }

        public void Deconstruct( out HamJet.Types.XCTypes.CurrentBipolarVeryHighShortish Value, out HamJet.Types.XCTypes.MonitoredStatus Status )
        {
            Value = this.Value;
            Status = this.Status;
        }

        public static implicit operator(HamJet.Types.XCTypes.CurrentBipolarVeryHighShortish Value, HamJet.Types.XCTypes.MonitoredStatus Status)( MonitoredCurrentBipolarVeryHighShortish value ) =>
        (
            value.Value,
            value.Status
        );

        // PENDING - struct entries not yet supported in C#
        // static const MonitoredCurrentBipolarVeryHighShortish NotFitted = { CurrentBipolarVeryHighShortish::Values::NotFitted, MonitoredStatus::OK };
    };

    // MONITORED POWER, BIPOLAR

    public class MonitoredPowerBipolar
    {
        public HamJet.Types.XCTypes.PowerBipolar Value = new HamJet.Types.XCTypes.PowerBipolar();
        public HamJet.Types.XCTypes.MonitoredStatus Status = new HamJet.Types.XCTypes.MonitoredStatus();

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            Value.PackInto( packer );
            Status.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            Value.UnpackFrom( unpacker );
            Status.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{Value: {Value}, Status: {Status}}}";
        }

        public void Deconstruct( out HamJet.Types.XCTypes.PowerBipolar Value, out HamJet.Types.XCTypes.MonitoredStatus Status )
        {
            Value = this.Value;
            Status = this.Status;
        }

        public static implicit operator(HamJet.Types.XCTypes.PowerBipolar Value, HamJet.Types.XCTypes.MonitoredStatus Status)( MonitoredPowerBipolar value ) =>
        (
            value.Value,
            value.Status
        );

        // PENDING - struct entries not yet supported in C#
        // static const MonitoredPowerBipolar NotFitted = { PowerBipolar::Values::NotFitted, MonitoredStatus::OK };
    };

    // MONITORED FREQUENCY, SHORT

    public class MonitoredFrequencyShort
    {
        public HamJet.Types.XCTypes.FrequencyShort Value = new HamJet.Types.XCTypes.FrequencyShort();
        public HamJet.Types.XCTypes.MonitoredStatus Status = new HamJet.Types.XCTypes.MonitoredStatus();

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            Value.PackInto( packer );
            Status.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            Value.UnpackFrom( unpacker );
            Status.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{Value: {Value}, Status: {Status}}}";
        }

        public void Deconstruct( out HamJet.Types.XCTypes.FrequencyShort Value, out HamJet.Types.XCTypes.MonitoredStatus Status )
        {
            Value = this.Value;
            Status = this.Status;
        }

        public static implicit operator(HamJet.Types.XCTypes.FrequencyShort Value, HamJet.Types.XCTypes.MonitoredStatus Status)( MonitoredFrequencyShort value ) =>
        (
            value.Value,
            value.Status
        );

        // PENDING - struct entries not yet supported in C#
        // static const MonitoredFrequencyShort NotFitted = { FrequencyShort::Values::NotFitted, MonitoredStatus::OK };
    };

    // MONITORED TORQUE, BIPOLAR

    public class MonitoredTorqueBipolar
    {
        public HamJet.Types.XCTypes.TorqueBipolar Value = new HamJet.Types.XCTypes.TorqueBipolar();
        public HamJet.Types.XCTypes.MonitoredStatus Status = new HamJet.Types.XCTypes.MonitoredStatus();

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            Value.PackInto( packer );
            Status.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            Value.UnpackFrom( unpacker );
            Status.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{Value: {Value}, Status: {Status}}}";
        }

        public void Deconstruct( out HamJet.Types.XCTypes.TorqueBipolar Value, out HamJet.Types.XCTypes.MonitoredStatus Status )
        {
            Value = this.Value;
            Status = this.Status;
        }

        public static implicit operator(HamJet.Types.XCTypes.TorqueBipolar Value, HamJet.Types.XCTypes.MonitoredStatus Status)( MonitoredTorqueBipolar value ) =>
        (
            value.Value,
            value.Status
        );

        // PENDING - struct entries not yet supported in C#
        // static const MonitoredTorqueBipolar NotFitted = { TorqueBipolar::Values::NotFitted, MonitoredStatus::OK };
    };


    // Type Metadata:
    public static class DiscreteMetadata
    {
        public const uint Width = 2;
    }

    public static class MonitoredStatusMetadata
    {
        public const uint Width = 2;
    }

    public static class OperationalStatusMetadata
    {
        public const uint Width = 4;
    }

    public static class GensetStatusMetadata
    {
        public const uint Width = 4;
    }

    public static class ElectricPropulsionStatusMetadata
    {
        public const uint Width = 4;
    }

    public static class HouseLoadStatusMetadata
    {
        public const uint Width = 4;
    }

    public static class BatteryStringGroupStatusMetadata
    {
        public const uint Width = 4;
    }

    public static class FunctionMetadata
    {
        public const uint Width = 8;
    }

    public static class TransmissionGearMetadata
    {
        public const uint Width = 4;
    }

    public static class ShiftDetailMetadata
    {
        public const uint Width = 8;
    }

    public static class ShaftDirectionMetadata
    {
        public const uint Width = 4;
    }

    public static class SupplySourceMetadata
    {
        public const uint Width = 4;
    }

    public static class TransferDetailMetadata
    {
        public const uint Width = 8;
    }

    public static class AlarmSeverityMetadata
    {
        public const uint Width = 4;
    }

    public static class AdvancedControlModeMetadata
    {
        public const uint Width = 8;
    }

    public static class SensorStatusMetadata
    {
        public const uint Width = 8;
    }

    public static class ControlStatusMetadata
    {
        public const uint Width = 8;
    }

    public static class AdvancedControlDetailMetadata
    {
        public const uint Width = 8;
    }

    public static class ElectricMachineModeMetadata
    {
        public const uint Width = 3;
    }

    public static class ElectricalSystemFaultFlagIDMetadata
    {
        public const uint Width = 6;
    }

    public static class ElectricPropulsionFaultFlagIDMetadata
    {
        public const uint Width = 6;
    }

    public static class EnergyStorageSystemStatusMetadata
    {
        public const uint Width = 4;
    }

    public static class VesselPowerModeMetadata
    {
        public const uint Width = 4;
    }

    public static class PropulsionLinePowerModeMetadata
    {
        public const uint Width = 4;
    }

    public static class ShoreChargingPlugStateMetadata
    {
        public const uint Width = 3;
    }

    public static class ShoreChargingFaultsFlagIDMetadata
    {
        public const uint Width = 4;
    }

    public static class ShoreChargingChargeStateMetadata
    {
        public const uint Width = 4;
    }

    public static class ElectricConverterFunctionMetadata
    {
        public const uint Width = 4;
    }

    public static class BatteryChargeLevelMetadata
    {
        public const uint Width = 4;
    }

    public static class ShaftBrakeStatusMetadata
    {
        public const uint Width = 3;
    }

    public static class ElectricalSystemStartStopStatusMetadata
    {
        public const uint Width = 4;
    }

    public static class ElectricalSystemPowerModeMetadata
    {
        public const uint Width = 4;
    }

    public static class BreakerStateMetadata
    {
        public const uint Width = 3;
    }

    public static class AddressMetadata
    {
        public const uint Width = 8;
    }

    public static class PercentageMetadata
    {
        public const uint Width = 16;
    }

    public static class PercentageShortishMetadata
    {
        public const uint Width = 10;
    }

    public static class PercentageSingleSidedMetadata
    {
        public const uint Width = 16;
    }

    public static class PercentageShortMetadata
    {
        public const uint Width = 8;
    }

    public static class TemperatureMetadata
    {
        public const uint Width = 8;
    }

    public static class TemperatureFineMetadata
    {
        public const uint Width = 16;
    }

    public static class PressureMetadata
    {
        public const uint Width = 8;
    }

    public static class RPMMetadata
    {
        public const uint Width = 16;
    }

    public static class RPMBipolarMetadata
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

    public static class VoltageShortishMetadata
    {
        public const uint Width = 12;
    }

    public static class CurrentBipolarMetadata
    {
        public const uint Width = 16;
    }

    public static class CurrentBipolarUltraHighMetadata
    {
        public const uint Width = 16;
    }

    public static class CurrentBipolarVeryHighShortishMetadata
    {
        public const uint Width = 14;
    }

    public static class FrequencyShortMetadata
    {
        public const uint Width = 8;
    }

    public static class VelocityMetadata
    {
        public const uint Width = 16;
    }

    public static class HeadingMetadata
    {
        public const uint Width = 16;
    }

    public static class RateOfTurnMetadata
    {
        public const uint Width = 16;
    }

    public static class MaximumRateOfTurnMetadata
    {
        public const uint Width = 8;
    }

    public static class MaximumAccelerationMetadata
    {
        public const uint Width = 8;
    }

    public static class LatitudeDegreesMetadata
    {
        public const uint Width = 8;
    }

    public static class LongitudeDegreesMetadata
    {
        public const uint Width = 16;
    }

    public static class FractionOfADegreeMetadata
    {
        public const uint Width = 32;
    }

    public static class LatitudeMetadata
    {
        public const uint Width = 32;
    }

    public static class LongitudeMetadata
    {
        public const uint Width = 32;
    }

    public static class SatellitesMetadata
    {
        public const uint Width = 8;
    }

    public static class HDOPMetadata
    {
        public const uint Width = 8;
    }

    public static class ErrorDistanceMetadata
    {
        public const uint Width = 16;
    }

    public static class ErrorAngularMetadata
    {
        public const uint Width = 16;
    }

    public static class AlarmCodeMetadata
    {
        public const uint Width = 16;
    }

    public static class AlarmSubcodeMetadata
    {
        public const uint Width = 16;
    }

    public static class AlarmOriginMetadata
    {
        public const uint Width = 8;
    }

    public static class ErrorCodeMetadata
    {
        public const uint Width = 16;
    }

    public static class ErrorSubcodeMetadata
    {
        public const uint Width = 16;
    }

    public static class PowerBipolarMetadata
    {
        public const uint Width = 16;
    }

    public static class EnergyMetadata
    {
        public const uint Width = 16;
    }

    public static class EnergyShortishMetadata
    {
        public const uint Width = 14;
    }

    public static class ControlStationMetadata
    {
        public const uint Width = 3;
    }

    public static class OperatorPositionMetadata
    {
        public const uint Width = 3;
    }

    public static class ControlSetMetadata
    {
        public const uint Width = 3;
    }

    public static class PropulsionInverterMetadata
    {
        public const uint Width = 4;
    }

    public static class GensetMetadata
    {
        public const uint Width = 4;
    }

    public static class BatteryStringGroupMetadata
    {
        public const uint Width = 5;
    }

    public static class BatteryStringMetadata
    {
        public const uint Width = 8;
    }

    public static class BatteryStackMetadata
    {
        public const uint Width = 8;
    }

    public static class ElectricConverterMetadata
    {
        public const uint Width = 4;
    }

    public static class ShoreChargingInletMetadata
    {
        public const uint Width = 4;
    }

    public static class HouseLoadMetadata
    {
        public const uint Width = 4;
    }

    public static class CountMetadata
    {
        public const uint Width = 8;
    }

    public static class RangeDistanceMetadata
    {
        public const uint Width = 16;
    }

    public static class RangeTimeMetadata
    {
        public const uint Width = 16;
    }

    public static class TorqueBipolarMetadata
    {
        public const uint Width = 16;
    }

    public static class TimeIntervalShortMetadata
    {
        public const uint Width = 8;
    }

    public static class TimeIntervalCoarseMetadata
    {
        public const uint Width = 16;
    }

    public static class MonitoredTemperatureMetadata
    {
        public const uint Width = HamJet.Types.XCTypes.TemperatureMetadata.Width +
                                  HamJet.Types.XCTypes.MonitoredStatusMetadata.Width;
    }

    public static class MonitoredTemperatureFineMetadata
    {
        public const uint Width = HamJet.Types.XCTypes.TemperatureFineMetadata.Width +
                                  HamJet.Types.XCTypes.MonitoredStatusMetadata.Width;
    }

    public static class MonitoredPercentageShortMetadata
    {
        public const uint Width = HamJet.Types.XCTypes.PercentageShortMetadata.Width +
                                  HamJet.Types.XCTypes.MonitoredStatusMetadata.Width;
    }

    public static class MonitoredVoltageShortishMetadata
    {
        public const uint Width = HamJet.Types.XCTypes.VoltageShortishMetadata.Width +
                                  HamJet.Types.XCTypes.MonitoredStatusMetadata.Width;
    }

    public static class MonitoredVoltageLowMetadata
    {
        public const uint Width = HamJet.Types.XCTypes.VoltageLowMetadata.Width +
                                  HamJet.Types.XCTypes.MonitoredStatusMetadata.Width;
    }

    public static class MonitoredCurrentBipolarVeryHighShortishMetadata
    {
        public const uint Width = HamJet.Types.XCTypes.CurrentBipolarVeryHighShortishMetadata.Width +
                                  HamJet.Types.XCTypes.MonitoredStatusMetadata.Width;
    }

    public static class MonitoredPowerBipolarMetadata
    {
        public const uint Width = HamJet.Types.XCTypes.PowerBipolarMetadata.Width +
                                  HamJet.Types.XCTypes.MonitoredStatusMetadata.Width;
    }

    public static class MonitoredFrequencyShortMetadata
    {
        public const uint Width = HamJet.Types.XCTypes.FrequencyShortMetadata.Width +
                                  HamJet.Types.XCTypes.MonitoredStatusMetadata.Width;
    }

    public static class MonitoredTorqueBipolarMetadata
    {
        public const uint Width = HamJet.Types.XCTypes.TorqueBipolarMetadata.Width +
                                  HamJet.Types.XCTypes.MonitoredStatusMetadata.Width;
    }

}

// Serialisation (Pack and Unpack) Extensions:
namespace HamJet.Data.Utilities
{
    public static class XCTypesSerialisationExtensions
    {
        public static void PackInto( this HamJet.Types.XCTypes.Discrete value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.Discrete value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.XCTypes.Discrete)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.MonitoredStatus value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.MonitoredStatus value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.XCTypes.MonitoredStatus)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.OperationalStatus value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.OperationalStatus value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.XCTypes.OperationalStatus)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.GensetStatus value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.GensetStatus value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.XCTypes.GensetStatus)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.ElectricPropulsionStatus value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.ElectricPropulsionStatus value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.XCTypes.ElectricPropulsionStatus)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.HouseLoadStatus value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.HouseLoadStatus value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.XCTypes.HouseLoadStatus)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.BatteryStringGroupStatus value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.BatteryStringGroupStatus value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.XCTypes.BatteryStringGroupStatus)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.Function value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.Function value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.XCTypes.Function)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.TransmissionGear value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.TransmissionGear value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.XCTypes.TransmissionGear)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.ShiftDetail value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.ShiftDetail value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.XCTypes.ShiftDetail)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.ShaftDirection value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.ShaftDirection value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.XCTypes.ShaftDirection)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.SupplySource value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.SupplySource value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.XCTypes.SupplySource)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.TransferDetail value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.TransferDetail value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.XCTypes.TransferDetail)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.AlarmSeverity value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.AlarmSeverity value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.XCTypes.AlarmSeverity)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.AdvancedControlMode value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.AdvancedControlMode value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.XCTypes.AdvancedControlMode)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.SensorStatus value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.SensorStatus value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.XCTypes.SensorStatus)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.ControlStatus value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.ControlStatus value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.XCTypes.ControlStatus)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.AdvancedControlDetail value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.AdvancedControlDetail value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.XCTypes.AdvancedControlDetail)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.ElectricMachineMode value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 3u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.ElectricMachineMode value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 3u, unpacker );
            value = (HamJet.Types.XCTypes.ElectricMachineMode)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.ElectricalSystemFaultFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 6u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.ElectricalSystemFaultFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 6u, unpacker );
            value = (HamJet.Types.XCTypes.ElectricalSystemFaultFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.ElectricPropulsionFaultFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 6u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.ElectricPropulsionFaultFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 6u, unpacker );
            value = (HamJet.Types.XCTypes.ElectricPropulsionFaultFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.EnergyStorageSystemStatus value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.EnergyStorageSystemStatus value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.XCTypes.EnergyStorageSystemStatus)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.VesselPowerMode value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.VesselPowerMode value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.XCTypes.VesselPowerMode)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.PropulsionLinePowerMode value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.PropulsionLinePowerMode value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.XCTypes.PropulsionLinePowerMode)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.ShoreChargingPlugState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 3u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.ShoreChargingPlugState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 3u, unpacker );
            value = (HamJet.Types.XCTypes.ShoreChargingPlugState)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.ShoreChargingFaultsFlagID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.ShoreChargingFaultsFlagID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.XCTypes.ShoreChargingFaultsFlagID)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.ShoreChargingChargeState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.ShoreChargingChargeState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.XCTypes.ShoreChargingChargeState)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.ElectricConverterFunction value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.ElectricConverterFunction value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.XCTypes.ElectricConverterFunction)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.BatteryChargeLevel value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.BatteryChargeLevel value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.XCTypes.BatteryChargeLevel)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.ShaftBrakeStatus value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 3u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.ShaftBrakeStatus value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 3u, unpacker );
            value = (HamJet.Types.XCTypes.ShaftBrakeStatus)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.ElectricalSystemStartStopStatus value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.ElectricalSystemStartStopStatus value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.XCTypes.ElectricalSystemStartStopStatus)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.ElectricalSystemPowerMode value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.ElectricalSystemPowerMode value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.XCTypes.ElectricalSystemPowerMode)( newValue );
        }

        public static void PackInto( this HamJet.Types.XCTypes.BreakerState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 3u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.XCTypes.BreakerState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 3u, unpacker );
            value = (HamJet.Types.XCTypes.BreakerState)( newValue );
        }

     }
}

