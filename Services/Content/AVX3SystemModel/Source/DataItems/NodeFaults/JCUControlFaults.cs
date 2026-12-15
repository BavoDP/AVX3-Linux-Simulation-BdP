using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Diagnostics.System;


namespace HamJet.Models.SystemModels.AVX3
{
    public class JCUControlFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public JCUControlFaults( )
            : base( )
        {
            _node = new JCUControlNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }
        public JCUControlFaults( JCUControlNode node )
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

        [XmlElement( "PowerOutputPosition5VFault" )]
        public NodeFault PowerOutputPosition5VFault { get; set; }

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

        [XmlElement( "CANPropulsionLineBusFault" )]
        public NodeFault CANPropulsionLineBusFault { get; set; }

        [XmlElement( "SteeringAxisMeasurementsFault" )]
        public NodeFault SteeringAxisMeasurementsFault { get; set; }

        [XmlElement( "ReverseAxisMeasurementsFault" )]
        public NodeFault ReverseAxisMeasurementsFault { get; set; }

        [XmlElement( "CurrentControllerFault" )]
        public NodeFault CurrentControllerFault { get; set; }

        [XmlElement( "SteeringPositionControllerFault" )]
        public NodeFault SteeringPositionControllerFault { get; set; }

        [XmlElement( "ReversePositionControllerFault" )]
        public NodeFault ReversePositionControllerFault { get; set; }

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

        [XmlElement( "BearingOilTemperatureSensorFault" )]
        public NodeFault BearingOilTemperatureSensorFault { get; set; }

        [XmlElement( "BearingOilLevelSensorFault" )]
        public NodeFault BearingOilLevelSensorFault { get; set; }

        [XmlElement( "BearingOilPressureSensorFault" )]
        public NodeFault BearingOilPressureSensorFault { get; set; }

        [XmlElement( "BearingOilTemperatureFault" )]
        public NodeFault BearingOilTemperatureFault { get; set; }

        [XmlElement( "BearingOilLevelFault" )]
        public NodeFault BearingOilLevelFault { get; set; }

        [XmlElement( "BearingOilPressureFault" )]
        public NodeFault BearingOilPressureCriticalFault { get; set; }

        [XmlElement( "SourceFunctionalityFault" )]
        public NodeFault SourceFunctionalityFault { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private JCUControlNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32)JCUControlFaultFlagID.Number; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Initialise()
        {
            this.PowerInput48VFault = base.CreatePowerInput48VFault();
            this.PowerOutputPosition5VFault = this.CreatePowerOutputPosition5VFault();
            this.PowerOutputSensor5VFault = this.CreatePowerOutputSensor5VFault();
            this.PowerOutputJHPU5VFault = this.CreatePowerOutputJHPU5VFault();
            this.PowerOutputFlex12VFault = this.CreatePowerOutputFlex12VFault();
            this.PowerOutputRPM12VFault = this.CreatePowerOutputRPM12VFault();
            this.PowerInternal5VFault = base.CreatePowerInternal5VFault();
            this.PowerInternal13V6Fault = this.CreatePowerInternal13V6Fault();
            this.PowerInternal12VFault = this.CreatePowerInternal12VFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();

            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.CANPropulsionLineBusFault = this.CreateCANPropulsionLineBusFault();
            this.SteeringAxisMeasurementsFault = this.CreateSteeringAxisMeasurementsFault();
            this.ReverseAxisMeasurementsFault = this.CreateReverseAxisMeasurementsFault();
            this.CurrentControllerFault = this.CreateCurrentControllerFault();
            this.SteeringPositionControllerFault = this.CreateSteeringPositionControllerFault();
            this.ReversePositionControllerFault = this.CreateReversePositionControllerFault();
            this.ShaftSpeedSensorFault = this.CreateShaftSpeedSensorFault();
            this.HydraulicOilPumpTemperatureSensorFault = this.CreateHydraulicOilPumpTemperatureSensorFault();
            this.HydraulicOilPumpLevelSensorFault = this.CreateHydraulicOilPumpLevelSensorFault();
            this.HydraulicOilPumpTemperatureFault = this.CreateHydraulicOilPumpTemperatureFault();
            this.HydraulicOilPumpLevelFault = this.CreateHydraulicOilPumpLevelFault();
            this.SourceFunctionalityFault = this.CreateSourceFunctionalityFault();
            this.HydraulicOilPumpPressureSensorFault = this.CreateHydraulicOilPumpPressureSensorFault();
            this.HydraulicOilPumpPressureHighFault = this.CreateHydraulicOilPumpPressureHighFault();
            this.HydraulicOilPumpPressureLowFault = this.CreateHydraulicOilPumpPressureLowFault();
            this.BearingOilTemperatureSensorFault = this.CreateBearingOilTemperatureSensorFault();
            this.BearingOilLevelSensorFault = this.CreateBearingOilLevelSensorFault();
            this.BearingOilPressureSensorFault = this.CreateBearingOilPressureSensorFault();
            this.BearingOilTemperatureFault = this.CreateBearingOilTemperatureFault();
            this.BearingOilLevelFault = this.CreateBearingOilLevelFault();
            this.BearingOilPressureCriticalFault = this.CreateBearingOilPressureFault();

        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (JCUControlFaultFlagID)faultFlagId )
            {
                case JCUControlFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case JCUControlFaultFlagID.PowerInput48V:
                {
                    fault = this.PowerInput48VFault;
                    break;
                }

                case JCUControlFaultFlagID.PowerOutputPosition5V:
                {
                    fault = this.PowerOutputPosition5VFault;
                    break;
                }

                case JCUControlFaultFlagID.PowerOutputSensor5V:
                {
                    fault = this.PowerOutputSensor5VFault;
                    break;
                }

                case JCUControlFaultFlagID.PowerOutputJHPU5V:
                {
                    fault = this.PowerOutputJHPU5VFault;
                    break;
                }

                case JCUControlFaultFlagID.PowerOutputFlex12V:
                {
                    fault = this.PowerOutputFlex12VFault;
                    break;
                }

                case JCUControlFaultFlagID.PowerOutputRPM12V:
                {
                    fault = this.PowerOutputRPM12VFault;
                    break;
                }

                case JCUControlFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case JCUControlFaultFlagID.PowerInternal13V6:
                {
                    fault = this.PowerInternal13V6Fault;
                    break;
                }

                case JCUControlFaultFlagID.PowerInternal12V:
                {
                    fault = this.PowerInternal12VFault;
                    break;
                }

                case JCUControlFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case JCUControlFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case JCUControlFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case JCUControlFaultFlagID.CANPropulsionLineBus:
                {
                    fault = this.CANPropulsionLineBusFault;
                    break;
                }

                case JCUControlFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case JCUControlFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case JCUControlFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case JCUControlFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case JCUControlFaultFlagID.SteeringAxisMeasurements:
                {
                    fault = this.SteeringAxisMeasurementsFault;
                    break;
                }

                case JCUControlFaultFlagID.ReverseAxisMeasurements:
                {
                    fault = this.ReverseAxisMeasurementsFault;
                    break;
                }

                case JCUControlFaultFlagID.CurrentController:
                {
                    fault = this.CurrentControllerFault;
                    break;
                }

                case JCUControlFaultFlagID.SteeringPositionController:
                {
                    fault = this.SteeringPositionControllerFault;
                    break;
                }

                case JCUControlFaultFlagID.ReversePositionController:
                {
                    fault = this.ReversePositionControllerFault;
                    break;
                }

                case JCUControlFaultFlagID.ShaftSpeedSensor:
                {
                    fault = this.ShaftSpeedSensorFault;
                    break;
                }

                case JCUControlFaultFlagID.HydraulicOilPumpTemperatureSensor:
                {
                    fault = this.HydraulicOilPumpTemperatureSensorFault;
                    break;
                }

                case JCUControlFaultFlagID.HydraulicOilPumpLevelSensor:
                {
                    fault = this.HydraulicOilPumpLevelSensorFault;
                    break;
                }

                case JCUControlFaultFlagID.HydraulicOilPumpPressureSensor:
                {
                    fault = this.HydraulicOilPumpPressureSensorFault;
                    break;
                }

                case JCUControlFaultFlagID.HydraulicOilPumpTemperature:
                {
                    fault = this.HydraulicOilPumpTemperatureFault;
                    break;
                }

                case JCUControlFaultFlagID.HydraulicOilPumpLevel:
                {
                    fault = this.HydraulicOilPumpLevelFault;
                    break;
                }

                case JCUControlFaultFlagID.HydraulicOilPumpPressureLow:
                {
                    fault = this.HydraulicOilPumpPressureLowFault;
                    break;
                }

                case JCUControlFaultFlagID.HydraulicOilPumpPressureHigh:
                {
                    fault = this.HydraulicOilPumpPressureHighFault;
                    break;
                }

                case JCUControlFaultFlagID.BearingOilTemperatureSensor:
                {
                    fault = this.BearingOilTemperatureSensorFault;
                    break;
                }

                case JCUControlFaultFlagID.BearingOilLevelSensor:
                {
                    fault = this.BearingOilLevelSensorFault;
                    break;
                }

                case JCUControlFaultFlagID.BearingOilPressureSensor:
                {
                    fault = this.BearingOilPressureSensorFault;
                    break;
                }

                case JCUControlFaultFlagID.BearingOilTemperature:
                {
                    fault = this.BearingOilTemperatureFault;
                    break;
                }

                case JCUControlFaultFlagID.BearingOilLevel:
                {
                    fault = this.BearingOilLevelFault;
                    break;
                }

                case JCUControlFaultFlagID.BearingOilPressureCritical:
                {
                    fault = this.BearingOilPressureCriticalFault;
                    break;
                }

                case JCUControlFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case JCUControlFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case JCUControlFaultFlagID.SourceFunctionality:
                {
                    fault = this.SourceFunctionalityFault;
                    break;
                }

                case JCUControlFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case JCUControlFaultFlagID.SystemConstraintsExceeded:
                {
                    fault = base.SystemConstraintsExceededFault;
                    break;
                }

                default:
                {
                    break;
                }
            }

            return fault;
        }

        private NodeFault CreatePowerOutputPosition5VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PowerOutputPosition5V)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePowerOutputSensor5VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PowerOutputSensor5V)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePowerOutputJHPU5VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PowerOutputJHPU5V)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePowerOutputFlex12VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PowerOutputFlex12V)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePowerOutputRPM12VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PowerOutputRPM12V)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePowerInternal13V6Fault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PowerInternal13V6)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePowerInternal12VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PowerInternal12V)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateCANPropulsionLineBusFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PropulsionLineCANTransmitErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PropulsionLineCANReceiveOverrunCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PropulsionLineCANDeviceTransmitErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PropulsionLineCANDeviceReceiveErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PropulsionLineCANBusOffCount)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateSteeringAxisMeasurementsFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateReverseAxisMeasurementsFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateCurrentControllerFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateSteeringPositionControllerFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.SteeringFailedFlags)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.SteeringDegradedFlags)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateReversePositionControllerFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ReverseFailedFlags)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ReverseDegradedFlags)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateShaftSpeedSensorFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.JetShaftSpeed)));

            return new NodeFault( faultReasons );
        }


        private NodeFault CreateHydraulicOilPumpTemperatureSensorFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.HydraulicOilTemperature)));

            return new NodeFault( faultReasons );
        }


        private NodeFault CreateHydraulicOilPumpLevelSensorFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.HydraulicOilLevel)));

            return new NodeFault( faultReasons );
        }


        private NodeFault CreateHydraulicOilPumpTemperatureFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.HydraulicOilTemperature)));

            return new NodeFault( faultReasons );
        }


        private NodeFault CreateHydraulicOilPumpLevelFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>(_diagnostics.Diagnostic( (UInt16)DiagnosticCode.HydraulicOilLevel )) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateHydraulicOilPumpPressureSensorFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( new FaultReason<Diagnostic>(_diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? )) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateHydraulicOilPumpPressureHighFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>(_diagnostics.Diagnostic( (UInt16)DiagnosticCode.HydraulicOilPressure )) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateHydraulicOilPumpPressureLowFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>(_diagnostics.Diagnostic( (UInt16)DiagnosticCode.HydraulicOilPressure )) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateBearingOilTemperatureSensorFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( new FaultReason<Diagnostic>(_diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? )) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateBearingOilLevelSensorFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( new FaultReason<Diagnostic>(_diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? )) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateBearingOilPressureSensorFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.BearingOilPressure ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateBearingOilTemperatureFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>(_diagnostics.Diagnostic( (UInt16)DiagnosticCode.BearingOilTemperature ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateBearingOilLevelFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.BearingOilLevel ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateBearingOilPressureFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>(_diagnostics.Diagnostic( (UInt16)DiagnosticCode.BearingOilPressure )) );

            return new NodeFault( faultReasons );
        }
    }
}
