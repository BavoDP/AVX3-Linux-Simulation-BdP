using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Diagnostics.System;


namespace HamJet.Models.SystemModels.AVX3
{
    public class ACUControlFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ACUControlFaults()
            : base()
        {
            _node = new ACUControlNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }

        public ACUControlFaults( ACUControlNode node )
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

        [XmlElement( "PowerInternal5VFault" )]
        public NodeFault PowerInternal5VFault { get; set; }

        [XmlElement( "PowerInternal3V3Fault" )]
        public NodeFault PowerInternal3V3Fault { get; set; }

        [XmlElement( "PowerOutputCANFault" )]
        public NodeFault PowerOutputCANFault { get; set; }

        [XmlElement( "PowerOutputSerialFault" )]
        public NodeFault PowerOutputSerialFault { get; set; }

        [XmlElement( "LeaderCommunicationFault" )]
        public NodeFault LeaderCommunicationFault { get; set; }

        [XmlElement( "CANExternalBusFault" )]
        public NodeFault CANExternalBusFault { get; set; }

        [XmlElement( "ACUBusGuardian0LinkFault" )]
        public NodeFault ACUBusGuardian0LinkFault { get; set; }

        [XmlElement( "ACUBusGuardian1LinkFault" )]
        public NodeFault ACUBusGuardian1LinkFault { get; set; }

        [XmlElement( "SourceRedundancyFault" )]
        public NodeFault SourceRedundancyFault { get; set; }

        [XmlElement( "SourceFunctionalityFault" )]
        public NodeFault SourceFunctionalityFault { get; set; }

        [XmlElement( "GPSInputFault" )]
        public NodeFault GPSInputFault { get; set; }

        [XmlElement( "NoGPSFault" )]
        public NodeFault NoGPSFault { get; set; }

        [XmlElement( "DegradedGPSFault" )]
        public NodeFault DegradedGPSFault { get; set; }

        [XmlElement( "DifferentialGPSInputFault" )]
        public NodeFault DifferentialGPSInputFault { get; set; }

        [XmlElement( "NoDifferentialGPSFault" )]
        public NodeFault NoDifferentialGPSFault { get; set; }

        [XmlElement( "DisallowedGPSAntennaSoftwareVersion" )]
        public NodeFault DisallowedGPSAntennaSoftwareVersionFault { get; set; }

        [XmlElement( "MotionSensorInputFault" )]
        public NodeFault MotionSensorInputFault { get; set; }

        [XmlElement( "DegradedMotionSensorFault" )]
        public NodeFault DegradedMotionSensorFault { get; set; }

        [XmlElement( "MaximumThrustFault" )]
        public NodeFault MaximumThrustFault { get; set; }

        [XmlElement( "AdvancedControlsSetupFault" )]
        public NodeFault AdvancedControlsSetupFault { get; set; }

        [XmlElement( "AdvancedControlsMeasurementsFault" )]
        public NodeFault AdvancedControlsMeasurementsFault { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private ACUControlNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32)ACUControlFaultFlagID.Number; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Initialise()
        {
            this.PowerInput48VFault = base.CreatePowerInput48VFault();
            this.PowerInternal5VFault = base.CreatePowerInternal5VFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();

            this.PowerOutputSerialFault = this.CreatePowerOutputSerialFault();
            this.PowerOutputCANFault = this.CreatePowerOutputCANFault();
            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.CANExternalBusFault = this.CreateCANExternalBusFault();
            this.ACUBusGuardian0LinkFault = this.CreateACUBusGuardian0LinkFault();
            this.ACUBusGuardian1LinkFault = this.CreateACUBusGuardian1LinkFault();
            this.SourceRedundancyFault = base.CreateSourceRedundancyFault();
            this.SourceFunctionalityFault = base.CreateSourceFunctionalityFault();
            this.GPSInputFault = this.CreateGPSInputFault();
            this.NoGPSFault = this.CreateNoGPSFault();
            this.DegradedGPSFault = this.CreateDegradedGPSFault();
            this.DifferentialGPSInputFault = this.CreateDifferentialGPSInputFault();
            this.NoDifferentialGPSFault = this.CreateNoDifferentialGPSFault();
            this.DisallowedGPSAntennaSoftwareVersionFault = this.CreateDisallowedGPSAntennaSoftwareVersionFault();
            this.MotionSensorInputFault = this.CreateMotionSensorInputFault();
            this.DegradedMotionSensorFault = this.CreateDegradedMotionSensorFault();
            this.MaximumThrustFault = this.CreateMaximumThrustFault();
            this.AdvancedControlsSetupFault = this.CreateAdvancedControlsSetupFault();
            this.AdvancedControlsMeasurementsFault = this.CreateAdvancedControlsMeasurementsFault();
        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (ACUControlFaultFlagID)faultFlagId )
            {
                case ACUControlFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case ACUControlFaultFlagID.PowerInput48V:
                {
                    fault = this.PowerInput48VFault;
                    break;
                }

                case ACUControlFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case ACUControlFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case ACUControlFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case ACUControlFaultFlagID.PowerOutputCAN:
                {
                    fault = this.PowerOutputCANFault;
                    break;
                }

                case ACUControlFaultFlagID.PowerOutputSerial:
                {
                    fault = this.PowerOutputSerialFault;
                    break;
                }

                case ACUControlFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case ACUControlFaultFlagID.CANExternalBus:
                {
                    fault = this.CANExternalBusFault;
                    break;
                }

                case ACUControlFaultFlagID.ACUBusGuardian0Link:
                {
                    fault = this.ACUBusGuardian0LinkFault;
                    break;
                }

                case ACUControlFaultFlagID.ACUBusGuardian1Link:
                {
                    fault = this.ACUBusGuardian1LinkFault;
                    break;
                }

                case ACUControlFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case ACUControlFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case ACUControlFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case ACUControlFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case ACUControlFaultFlagID.SourceRedundancy:
                {
                    fault = this.SourceRedundancyFault;
                    break;
                }

                case ACUControlFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case ACUControlFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case ACUControlFaultFlagID.SourceFunctionality:
                {
                    fault = this.SourceFunctionalityFault;
                    break;
                }

                case ACUControlFaultFlagID.GPSInput:
                {
                    fault = this.GPSInputFault;
                    break;
                }

                case ACUControlFaultFlagID.NoGPS:
                {
                    fault = this.NoGPSFault;
                    break;
                }

                case ACUControlFaultFlagID.DegradedGPS:
                {
                    fault = this.DegradedGPSFault;
                    break;
                }

                case ACUControlFaultFlagID.DifferentialGPSInput:
                {
                    fault = this.DifferentialGPSInputFault;
                    break;
                }

                case ACUControlFaultFlagID.NoDifferentialGPS:
                {
                    fault = this.NoDifferentialGPSFault;
                    break;
                }

                case ACUControlFaultFlagID.DisallowedGPSSoftwareVersion:
                {
                    fault = this.DisallowedGPSAntennaSoftwareVersionFault;
                    break;
                }

                case ACUControlFaultFlagID.MotionSensorInput:
                {
                    fault = this.MotionSensorInputFault;
                    break;
                }

                case ACUControlFaultFlagID.DegradedMotionSensor:
                {
                    fault = this.DegradedMotionSensorFault;
                    break;
                }

                case ACUControlFaultFlagID.MaximumThrust:
                {
                    fault = this.MaximumThrustFault;
                    break;
                }

                case ACUControlFaultFlagID.AdvancedControlsSetup:
                {
                    fault = this.AdvancedControlsSetupFault;
                    break;
                }

                case ACUControlFaultFlagID.AdvancedControlsMeasurements:
                {
                    fault = this.AdvancedControlsMeasurementsFault;
                    break;
                }

                case ACUControlFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case ACUControlFaultFlagID.SystemConstraintsExceeded:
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
        private NodeFault CreateCANExternalBusFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.NMEA2000CANTransmitErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.NMEA2000CANReceiveOverrunCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.NMEA2000CANDeviceTransmitErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.NMEA2000CANDeviceReceiveErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.NMEA2000CANBusOffCount ) ) );

            return new NodeFault( faultReasons );
        }
        private NodeFault CreateACUBusGuardian0LinkFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateACUBusGuardian1LinkFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateACUControlLinkFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePowerOutputCANFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePowerOutputSerialFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateGPSInputFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateNoGPSFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateDegradedGPSFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateDifferentialGPSInputFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateNoDifferentialGPSFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateDisallowedGPSAntennaSoftwareVersionFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateMotionSensorInputFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateDegradedMotionSensorFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateMaximumThrustFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateAdvancedControlsSetupFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateAdvancedControlsMeasurementsFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }
    }
}
