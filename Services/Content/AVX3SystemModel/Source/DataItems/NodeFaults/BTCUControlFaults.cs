using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;
using HamJet.Diagnostics.System;
using HamJet.Types.AVX3Types;


namespace HamJet.Models.SystemModels.AVX3
{
    public class BTCUControlFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public BTCUControlFaults()
            : base()
        {
            _node = new BTCUControlNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }
        public BTCUControlFaults( BTCUControlNode node )
            : base( node.Diagnostics )
        {
            _node = node;
            this.Initialise();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "PowerInput48VFault" )]
        public NodeFault PowerInput48VFault { get; set; }

        [XmlElement( "PowerOutputSensor5VFault" )]
        public NodeFault PowerOutputSensor5VFault { get; set; }

        [XmlElement( "PowerOutputJHPU5VFault" )]
        public NodeFault PowerOutputJHPU5VFault { get; set; }

        [XmlElement( "PowerOutputFlex12VFault" )]
        public NodeFault PowerOutputFlex12VFault { get; set; }

        [XmlElement( "PowerOutputRPM12VFault" )]
        public NodeFault PowerOutputRPM12VFault { get; set; }

        [XmlElement( "PowerInternal5VFault" )]
        public NodeFault PowerInternal5VFault { get; set; }

        [XmlElement( "PowerInternal13V6Fault" )]
        public NodeFault PowerInternal13V6Fault { get; set; }

        [XmlElement( "PowerInternal12VFault" )]
        public NodeFault PowerInternal12VFault { get; set; }

        [XmlElement( "PowerInternal3V3Fault" )]
        public NodeFault PowerInternal3V3Fault { get; set; }

        [XmlElement( "LeaderCommunicationFault" )]
        public NodeFault LeaderCommunicationFault { get; set; }

        [XmlElement( "CANBusFault" )]
        public NodeFault CANBusFault { get; set; }

        [XmlElement( "CurrentControllerFault" )]
        public NodeFault CurrentControllerFault { get; set; }

        [XmlElement( "SourceFunctionalityFault" )]
        public NodeFault SourceFunctionalityFault { get; set; }

        [XmlElement( "ShaftSpeedSensorFault" )]
        public NodeFault ShaftSpeedSensorFault { get; set; }

        [XmlElement( "HydraulicOilPumpTemperatureSensorFault" )]
        public NodeFault HydraulicOilPumpTemperatureSensorFault { get; set; }

        [XmlElement( "HydraulicOilPumpLevelSensorFault" )]
        public NodeFault HydraulicOilPumpLevelSensorFault { get; set; }

        [XmlElement( "HydraulicOilPumpPressureSensorFault" )]
        public NodeFault HydraulicOilPumpPressureSensorFault { get; set; }

        [XmlElement( "HydraulicOilPumpTemperatureFault" )]
        public NodeFault HydraulicOilPumpTemperatureFault { get; set; }

        [XmlElement( "HydraulicOilPumpLevelFault" )]
        public NodeFault HydraulicOilPumpLevelFault { get; set; }

        [XmlElement( "HydraulicOilPumpPressureLowFault" )]
        public NodeFault HydraulicOilPumpPressureLowFault { get; set; }

        [XmlElement( "HydraulicOilPumpPressureHighFault" )]
        public NodeFault HydraulicOilPumpPressureHighFault { get; set; }

        [XmlElement( "BowThrusterFaultInputFault" )]
        public NodeFault BowThrusterFaultInputFault { get; set; }

        [XmlElement( "BowThrusterFaultInputSwitchFault" )]
        public NodeFault BowThrusterFaultInputSwitchFault { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private BTCUControlNode _node;

        protected override UInt32 FaultFlagIdCount => (UInt32)BTCUControlFaultFlagID.Number;

        ///////////////////////////////////////////////////////////////////////
        // Protected Routines
        ///////////////////////////////////////////////////////////////////////
        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (BTCUControlFaultFlagID)faultFlagId )
            {
                case BTCUControlFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case BTCUControlFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case BTCUControlFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case BTCUControlFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case BTCUControlFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case BTCUControlFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case BTCUControlFaultFlagID.PowerInput48V:
                {
                    fault = this.PowerInput48VFault;
                    break;
                }

                case BTCUControlFaultFlagID.PowerOutputSensor5V:
                {
                    fault = this.PowerOutputSensor5VFault;
                    break;
                }

                case BTCUControlFaultFlagID.PowerOutputJHPU5V:
                {
                    fault = this.PowerOutputJHPU5VFault;
                    break;
                }

                case BTCUControlFaultFlagID.PowerOutputFlex12V:
                {
                    fault = this.PowerOutputFlex12VFault;
                    break;
                }

                case BTCUControlFaultFlagID.PowerOutputRPM12V:
                {
                    fault = this.PowerOutputRPM12VFault;
                    break;
                }

                case BTCUControlFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case BTCUControlFaultFlagID.PowerInternal13V6:
                {
                    fault = this.PowerInternal13V6Fault;
                    break;
                }

                case BTCUControlFaultFlagID.PowerInternal12V:
                {
                    fault = this.PowerInternal12VFault;
                    break;
                }

                case BTCUControlFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case BTCUControlFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case BTCUControlFaultFlagID.CANBus:
                {
                    fault = this.CANBusFault;
                    break;
                }

                case BTCUControlFaultFlagID.CurrentController:
                {
                    fault = this.CurrentControllerFault;
                    break;
                }

                case BTCUControlFaultFlagID.SourceFunctionality:
                {
                    fault = this.SourceFunctionalityFault;
                    break;
                }

                case BTCUControlFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case BTCUControlFaultFlagID.SystemConstraintsExceeded:
                {
                    fault = base.SystemConstraintsExceededFault;
                    break;
                }

                case BTCUControlFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case BTCUControlFaultFlagID.ShaftSpeedSensor:
                {
                    fault = this.ShaftSpeedSensorFault;
                    break;
                }

                case BTCUControlFaultFlagID.HydraulicOilPumpTemperatureSensor:
                {
                    fault = this.HydraulicOilPumpTemperatureSensorFault;
                    break;
                }

                case BTCUControlFaultFlagID.HydraulicOilPumpLevelSensor:
                {
                    fault = this.HydraulicOilPumpLevelSensorFault;
                    break;
                }

                case BTCUControlFaultFlagID.HydraulicOilPumpPressureSensor:
                {
                    fault = this.HydraulicOilPumpPressureSensorFault;
                    break;
                }

                case BTCUControlFaultFlagID.HydraulicOilPumpTemperature:
                {
                    fault = this.HydraulicOilPumpTemperatureFault;
                    break;
                }

                case BTCUControlFaultFlagID.HydraulicOilPumpLevel:
                {
                    fault = this.HydraulicOilPumpLevelFault;
                    break;
                }

                case BTCUControlFaultFlagID.HydraulicOilPumpPressureLow:
                {
                    fault = this.HydraulicOilPumpPressureLowFault;
                    break;
                }

                case BTCUControlFaultFlagID.HydraulicOilPumpPressureHigh:
                {
                    fault = this.HydraulicOilPumpPressureHighFault;
                    break;
                }

                case BTCUControlFaultFlagID.BowThrusterFaultInput:
                {
                    fault = this.BowThrusterFaultInputFault;
                    break;
                }

                case BTCUControlFaultFlagID.BowThrusterFaultInputSwitch:
                {
                    fault = this.BowThrusterFaultInputSwitchFault;
                    break;
                }

                default:
                {
                    // Not supported or not monitored
                    break;
                }
            }

            return fault;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Initialise()
        {
            this.PowerInput48VFault = base.CreatePowerInput48VFault();
            this.PowerOutputSensor5VFault = this.CreatePowerOutputSensor5VFault();
            this.PowerOutputJHPU5VFault = this.CreatePowerOutputJHPU5VFault();
            this.PowerOutputFlex12VFault = this.CreatePowerOutputFlex12VFault();
            this.PowerOutputRPM12VFault = this.CreatePowerOutputRPM12VFault();
            this.PowerInternal5VFault = base.CreatePowerInternal5VFault();
            this.PowerInternal13V6Fault = this.CreatePowerInternal13V6Fault();
            this.PowerInternal12VFault = this.CreatePowerInternal12VFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();

            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.CANBusFault = this.CreateCANBusFault();
            this.SourceFunctionalityFault = this.CreateSourceFunctionalityFault();
            this.CurrentControllerFault = this.CreateCurrentControllerFault();

            this.ShaftSpeedSensorFault = this.CreateShaftSpeedSensorFault();
            this.HydraulicOilPumpTemperatureSensorFault = this.CreateHydraulicOilPumpTemperatureSensorFault();
            this.HydraulicOilPumpLevelSensorFault = this.CreateHydraulicOilPumpLevelSensorFault();
            this.HydraulicOilPumpTemperatureFault = this.CreateHydraulicOilPumpTemperatureFault();
            this.HydraulicOilPumpLevelFault = this.CreateHydraulicOilPumpLevelFault();
            this.HydraulicOilPumpPressureSensorFault = this.CreateHydraulicOilPumpPressureSensorFault();
            this.HydraulicOilPumpPressureHighFault = this.CreateHydraulicOilPumpPressureHighFault();
            this.HydraulicOilPumpPressureLowFault = this.CreateHydraulicOilPumpPressureLowFault();
            this.BowThrusterFaultInputFault = this.CreateBowThrusterFaultInputFault();
            this.BowThrusterFaultInputSwitchFault = this.CreateBowThrusterFaultInputSwitchFault();
        }

        private NodeFault CreatePowerOutputSensor5VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerOutputSensor5V ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePowerOutputJHPU5VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerOutputJHPU5V ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePowerOutputFlex12VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerOutputFlex12V ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePowerOutputRPM12VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerOutputRPM12V ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePowerInternal13V6Fault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInternal13V6 ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePowerInternal12VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInternal12V ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateCurrentControllerFault()
        {
            var faultReasons = new Collection<FaultReason>();

            // PENDING: BT: faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateShaftSpeedSensorFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.JetShaftSpeed ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateHydraulicOilPumpTemperatureSensorFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.HydraulicOilTemperature ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateHydraulicOilPumpLevelSensorFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.HydraulicOilLevel ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateHydraulicOilPumpTemperatureFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.HydraulicOilTemperature ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateHydraulicOilPumpLevelFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.HydraulicOilLevel ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateHydraulicOilPumpPressureSensorFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.HydraulicOilPressure ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateHydraulicOilPumpPressureHighFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.HydraulicOilPressure ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateHydraulicOilPumpPressureLowFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.HydraulicOilPressure ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateBowThrusterFaultInputFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.BowThrusterFaultInput ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateBowThrusterFaultInputSwitchFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.BowThrusterFaultInput ) ) );

            return new NodeFault( faultReasons );
        }

    }
}
