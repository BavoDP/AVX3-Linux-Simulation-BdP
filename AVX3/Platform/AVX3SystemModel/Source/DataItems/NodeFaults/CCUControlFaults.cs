using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Diagnostics.System;

namespace HamJet.Models.SystemModels.AVX3
{
    public class CCUControlFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////

        public CCUControlFaults()
            : base()
        {
            _node = new CCUControlNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }
        public CCUControlFaults( DiscoveredNode node )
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

        [XmlElement( "PowerInputAVFault" )]
        public NodeFault PowerInputAVFault { get; set; }

        [XmlElement("PowerInputBVFault")]
        public NodeFault PowerInputBVFault { get; set; }

        [XmlElement( "PowerGearboxInputDrive3V8Fault" )]
        public NodeFault PowerGearboxInputDrive3V8Fault { get; set; }

        [XmlElement( "PowerGearboxInputNeutral3V8Fault" )]
        public NodeFault PowerGearboxInputNeutral3V8Fault { get; set; }

        [XmlElement( "PowerGearboxInputBackflush3V8Fault" )]
        public NodeFault PowerGearboxInputBackflush3V8Fault { get; set; }

        [XmlElement( "PowerInternal24VFault" )]
        public NodeFault PowerInternal24VFault { get; set; }

        [XmlElement( "PowerInternal5VFault" )]
        public NodeFault PowerInternal5VFault { get; set; }

        [XmlElement( "PowerInternal5VJFault" )]
        public NodeFault PowerInternal5VJFault { get; set; }

        [XmlElement( "PowerInternal3V3Fault" )]
        public NodeFault PowerInternal3V3Fault { get; set; }

        [XmlElement( "PowerInternal3V3EGFault" )]
        public NodeFault PowerInternal3V3EGFault { get; set; }

        [XmlElement( "PowerInternal3V3JFault" )]
        public NodeFault PowerInternal3V3JFault { get; set; }

        [XmlElement( "PowerInternal13V2Fault" )]
        public NodeFault PowerInternal13V2Fault { get; set; }

        [XmlElement( "PowerStationA48VFault" )]
        public NodeFault PowerStationA48VFault { get; set; }

        [XmlElement( "PowerStationB48VFault" )]
        public NodeFault PowerStationB48VFault { get; set; }

        [XmlElement( "PowerOutputPositionFault" )]
        public NodeFault PowerOutputPositionFault { get; set; }

        [XmlElement( "PowerOutputSteering9VFault" )]
        public NodeFault PowerOutputSteering9VFault { get; set; }

        [XmlElement( "PowerOutputReverse9VFault" )]
        public NodeFault PowerOutputReverse9VFault { get; set; }

        [XmlElement( "PowerSensorAFault" )]
        public NodeFault PowerOutputSensorAFault { get; set; }

        [XmlElement( "PowerSensorBFault" )]
        public NodeFault PowerOutputSensorBFault { get; set; }

        [XmlElement( "PowerSensorCFault" )]
        public NodeFault PowerOutputSensorCFault { get; set; }

        [XmlElement( "PowerSensorDFault" )]
        public NodeFault PowerOutputSensorDFault { get; set; }

        [XmlElement( "RemoteControllerPeerFault" )]
        public NodeFault RemoteControllerPeerFault { get; set; }

        [XmlElement( "PropulsionControllerPeerFault" )]
        public NodeFault PropulsionControllerPeerFault { get; set; }

        [XmlElement( "CANRingCrossBusFault" )]
        public NodeFault CANRingCrossBusFault { get; set; }

        [XmlElement( "CANStationBusEndFault" )]
        public NodeFault CANStationBusEndFault { get; set; }

        [XmlElement( "PeerLinkFault" )]
        public NodeFault PeerLinkFault { get; set; }

        [XmlElement( "SourceRedundancyFault" )]
        public NodeFault SourceRedundancyFault { get; set; }

        [XmlElement( "SourceFunctionalityFault" )]
        public NodeFault SourceFunctionalityFault { get; set; }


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

        [XmlElement( "NoRemoteControlSetInControlFault" )]
        public NodeFault NoRemoteControlSetInControlFault { get; set; }

        [XmlElement( "ThrustVectorControlFault" )]
        public NodeFault ThrustVectorControlFault { get; set; }

        [XmlElement( "RegistrationRequiredFault" )]
        public NodeFault RegistrationRequiredFault { get; set; }

        [XmlElement( "ExpectedNodeMissingFault" )]
        public NodeFault ExpectedNodeMissingFault { get; set; }

        [XmlElement( "UnexpectedUnitSeenFault" )]
        public NodeFault UnexpectedUnitSeenFault { get; set; }

        [XmlElement( "JetPositionSwitchMismatchFault" )]
        public NodeFault JetPositionSwitchMismatchFault { get; set; }

        [XmlElement( "PrimaryThrottleActuatorFault" )]
        public NodeFault PrimaryThrottleActuatorFault { get; set; }

        [XmlElement( "SecondaryThrottleActuatorFault" )]
        public NodeFault SecondaryThrottleActuatorFault { get; set; }

        [XmlElement( "ThrottleControlFault" )]
        public NodeFault ThrottleControlFault { get; set; }

        [XmlElement( "GearboxActuatorFault" )]
        public NodeFault GearboxActuatorFault { get; set; }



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

        [XmlElement( "ShaftNotRotatingFault" )]
        public NodeFault ShaftNotRotatingFault { get; set; }

        [XmlElement( "EngineStartInhibitFault" )]
        public NodeFault EngineStartInhibitFault { get; set; }

        [XmlElement( "PowerPrimaryThrottleRefFault" )]
        public NodeFault PowerPrimaryThrottleRefFault { get; set; }

        [XmlElement( "PowerSecondaryThrottleRefFault" )]
        public NodeFault PowerSecondaryThrottleRefFault { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////

        private DiscoveredNode _node;

        protected override UInt32 FaultFlagIdCount => (UInt32)CCUControlFaultFlagID.Number;

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        public void Initialise()
        {
            this.PowerInput48VFault = this.CreateNodeFault( Types.AVX3Types.DiagnosticCode.PowerInput48V );
            this.PowerInputAVFault = this.CreateNodeFault( Types.AVX3Types.DiagnosticCode.PowerInputAV );
            this.PowerInputBVFault = this.CreateNodeFault( Types.AVX3Types.DiagnosticCode.PowerInputBV );
            this.PowerGearboxInputDrive3V8Fault = base.CreateDefaultFault();
            this.PowerGearboxInputNeutral3V8Fault = base.CreateDefaultFault();
            this.PowerGearboxInputBackflush3V8Fault = base.CreateDefaultFault();
            this.PowerInternal24VFault = base.CreateDefaultFault();
            this.PowerInternal5VFault = base.CreateDefaultFault();
            this.PowerInternal5VJFault = base.CreateDefaultFault();
            this.PowerInternal3V3Fault = base.CreateDefaultFault();
            this.PowerInternal3V3EGFault = base.CreateDefaultFault();
            this.PowerInternal3V3JFault = base.CreateDefaultFault();
            this.PowerInternal13V2Fault = base.CreateDefaultFault();
            this.PowerStationA48VFault = base.CreateDefaultFault();
            this.PowerStationB48VFault = base.CreateDefaultFault();
            this.PowerOutputPositionFault = base.CreateDefaultFault();
            this.PowerOutputSteering9VFault = base.CreateDefaultFault();
            this.PowerOutputReverse9VFault = base.CreateDefaultFault();
            this.PowerOutputSensorAFault = this.CreateNodeFault( Types.AVX3Types.DiagnosticCode.PowerOutputSensorA );
            this.PowerOutputSensorBFault = this.CreateNodeFault( Types.AVX3Types.DiagnosticCode.PowerOutputSensorB );
            this.PowerOutputSensorCFault = this.CreateNodeFault( Types.AVX3Types.DiagnosticCode.PowerOutputSensorC );
            this.PowerOutputSensorDFault = this.CreateNodeFault( Types.AVX3Types.DiagnosticCode.PowerOutputSensorD );

            this.RemoteControllerPeerFault = base.CreateDefaultFault();
            this.PropulsionControllerPeerFault = base.CreateDefaultFault();
            this.CANRingCrossBusFault = this.CreateCANCrossBusFault();
            this.CANStationBusEndFault = base.CreateDefaultFault();
            this.PeerLinkFault = base.CreateDefaultFault();
            this.SourceRedundancyFault = base.CreateSourceRedundancyFault();
            this.SourceFunctionalityFault = base.CreateSourceFunctionalityFault();
            this.SteeringAxisMeasurementsFault = base.CreateDefaultFault();
            this.ReverseAxisMeasurementsFault = base.CreateDefaultFault();
            this.CurrentControllerFault = base.CreateDefaultFault();
            this.SteeringPositionControllerFault = this.CreateSteeringPositionControllerFault();
            this.ReversePositionControllerFault = this.CreateReversePositionControllerFault();
            this.ShaftSpeedSensorFault = base.CreateDefaultFault();

            this.NoRemoteControlSetInControlFault = this.CreateDefaultFault();
            this.ThrustVectorControlFault = this.CreateDefaultFault();
            this.RegistrationRequiredFault = this.CreateDefaultFault();
            this.ExpectedNodeMissingFault = this.CreateExpectedNodeMissingFault();
            this.UnexpectedUnitSeenFault = this.CreateUnexpectedUnitSeenFault();
            this.JetPositionSwitchMismatchFault = this.CreateDefaultFault();
            this.PrimaryThrottleActuatorFault = this.CreatePrimaryThrottleActuatorFault();
            this.SecondaryThrottleActuatorFault = this.CreateSecondaryThrottleActuatorFault();
            this.ThrottleControlFault = this.CreateThrottleControlFault();
            this.GearboxActuatorFault = this.CreateGearboxActuatorFault();

            this.HydraulicOilPumpTemperatureSensorFault = this.CreateHydraulicOilPumpTemperatureSensorFault();
            this.HydraulicOilPumpLevelSensorFault = this.CreateHydraulicOilPumpLevelSensorFault();
            this.HydraulicOilPumpTemperatureFault = this.CreateHydraulicOilPumpTemperatureFault();
            this.HydraulicOilPumpLevelFault = this.CreateHydraulicOilPumpLevelFault();
            this.HydraulicOilPumpPressureSensorFault = this.CreateHydraulicOilPumpPressureSensorFault();
            this.HydraulicOilPumpPressureHighFault = this.CreateHydraulicOilPumpPressureHighFault();
            this.HydraulicOilPumpPressureLowFault = this.CreateHydraulicOilPumpPressureLowFault();
            this.BearingOilTemperatureSensorFault = this.CreateBearingOilTemperatureSensorFault();
            this.BearingOilLevelSensorFault = this.CreateBearingOilLevelSensorFault();
            this.BearingOilPressureSensorFault = this.CreateBearingOilPressureSensorFault();
            this.BearingOilTemperatureFault = this.CreateBearingOilTemperatureFault();
            this.BearingOilLevelFault = this.CreateBearingOilLevelFault();
            this.BearingOilPressureCriticalFault = this.CreateBearingOilPressureFault();
            this.ShaftNotRotatingFault = this.CreateDefaultFault();
            this.EngineStartInhibitFault = this.CreateEngineStartInhibitFault();

            this.PowerPrimaryThrottleRefFault = this.CreateNodeFault( Types.AVX3Types.DiagnosticCode.PowerPrimaryThrottleRef );
            this.PowerSecondaryThrottleRefFault = this.CreateNodeFault( Types.AVX3Types.DiagnosticCode.PowerSecondaryThrottleRef );
        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (CCUControlFaultFlagID)faultFlagId )
            {
                case CCUControlFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case CCUControlFaultFlagID.PowerInputAV:
                {
                    fault = this.PowerInputAVFault;
                    break;
                }

                case CCUControlFaultFlagID.PowerInputBV:
                {
                    fault = this.PowerInputBVFault;
                    break;
                }

                case CCUControlFaultFlagID.PowerGearboxInputDrive3V8:
                {
                    fault = this.PowerGearboxInputDrive3V8Fault;
                    break;
                }

                case CCUControlFaultFlagID.PowerGearboxInputNeutral3V8:
                {
                    fault = this.PowerGearboxInputNeutral3V8Fault;
                    break;
                }

                case CCUControlFaultFlagID.PowerGearboxInputBackflush3V8:
                {
                    fault = this.PowerGearboxInputBackflush3V8Fault;
                    break;
                }

                case CCUControlFaultFlagID.PowerInternal24V:
                {
                    fault = this.PowerInternal24VFault;
                    break;
                }

                case CCUControlFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case CCUControlFaultFlagID.PowerInternal5VJ:
                {
                    fault = this.PowerInternal5VJFault;
                    break;
                }

                case CCUControlFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case CCUControlFaultFlagID.PowerInternal3V3EG:
                {
                    fault = this.PowerInternal3V3EGFault;
                    break;
                }

                case CCUControlFaultFlagID.PowerInternal3V3J:
                {
                    fault = this.PowerInternal3V3JFault;
                    break;
                }

                case CCUControlFaultFlagID.PowerInternal13V2:
                {
                    fault = this.PowerInternal13V2Fault;
                    break;
                }

                case CCUControlFaultFlagID.PowerStationA48V:
                {
                    fault = this.PowerStationA48VFault;
                    break;
                }

                case CCUControlFaultFlagID.PowerStationB48V:
                {
                    fault = this.PowerStationB48VFault;
                    break;
                }

                case CCUControlFaultFlagID.PowerOutputPosition:
                {
                    fault = this.PowerOutputPositionFault;
                    break;
                }

                case CCUControlFaultFlagID.PowerOutputSteering9V:
                {
                    fault = this.PowerOutputSteering9VFault;
                    break;
                }

                case CCUControlFaultFlagID.PowerOutputReverse9V:
                {
                    fault = this.PowerOutputReverse9VFault;
                    break;
                }

                case CCUControlFaultFlagID.PowerOutputSensorA:
                {
                    fault = this.PowerOutputSensorAFault;
                    break;
                }

                case CCUControlFaultFlagID.PowerOutputSensorB:
                {
                    fault = this.PowerOutputSensorBFault;
                    break;
                }

                case CCUControlFaultFlagID.PowerOutputSensorC:
                {
                    fault = this.PowerOutputSensorCFault;
                    break;
                }

                case CCUControlFaultFlagID.PowerOutputSensorD:
                {
                    fault = this.PowerOutputSensorDFault;
                    break;
                }

                case CCUControlFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case CCUControlFaultFlagID.RemoteControllerPeer:
                {
                    fault = this.RemoteControllerPeerFault;
                    break;
                }

                case CCUControlFaultFlagID.PropulsionControllerPeer:
                {
                    fault = this.PropulsionControllerPeerFault;
                    break;
                }

                case CCUControlFaultFlagID.CANRingCrossBus:
                {
                    fault = this.CANRingCrossBusFault;
                    break;
                }

                case CCUControlFaultFlagID.CANStationBusEnd:
                {
                    fault = this.CANStationBusEndFault;
                    break;
                }

                case CCUControlFaultFlagID.PeerLink:
                {
                    fault = this.PeerLinkFault;
                    break;
                }

                case CCUControlFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case CCUControlFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case CCUControlFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case CCUControlFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case CCUControlFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case CCUControlFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case CCUControlFaultFlagID.SourceRedundancy:
                {
                    fault = this.SourceRedundancyFault;
                    break;
                }

                case CCUControlFaultFlagID.SourceFunctionality:
                {
                    fault = this.SourceFunctionalityFault;
                    break;
                }

                case CCUControlFaultFlagID.SteeringAxisMeasurements:
                {
                    fault = this.SteeringAxisMeasurementsFault;
                    break;
                }

                case CCUControlFaultFlagID.ReverseAxisMeasurements:
                {
                    fault = this.ReverseAxisMeasurementsFault;
                    break;
                }

                case CCUControlFaultFlagID.CurrentController:
                {
                    fault = this.CurrentControllerFault;
                    break;
                }

                case CCUControlFaultFlagID.SteeringPositionController:
                {
                    fault = this.SteeringPositionControllerFault;
                    break;
                }

                case CCUControlFaultFlagID.ReversePositionController:
                {
                    fault = this.ReversePositionControllerFault;
                    break;
                }

                case CCUControlFaultFlagID.ShaftSpeedSensor:
                {
                    fault = this.ShaftSpeedSensorFault;
                    break;
                }

                case CCUControlFaultFlagID.NoRemoteControlSetInControl:
                {
                    fault = this.NoRemoteControlSetInControlFault;
                    break;
                }

                case CCUControlFaultFlagID.ThrustVectorControl:
                {
                    fault = this.ThrustVectorControlFault;
                    break;
                }

                case CCUControlFaultFlagID.RegistrationRequired:
                {
                    fault = this.RegistrationRequiredFault;
                    break;
                }

                case CCUControlFaultFlagID.ExpectedNodeMissing:
                {
                    fault = this.ExpectedNodeMissingFault;
                    break;
                }

                case CCUControlFaultFlagID.UnexpectedUnitSeen:
                {
                    fault = this.UnexpectedUnitSeenFault;
                    break;
                }

                case CCUControlFaultFlagID.JetPositionSwitchMismatch:
                {
                    fault = this.JetPositionSwitchMismatchFault;
                    break;
                }

                case CCUControlFaultFlagID.PrimaryThrottleActuator:
                {
                    fault = this.PrimaryThrottleActuatorFault;
                    break;
                }

                case CCUControlFaultFlagID.SecondaryThrottleActuator:
                {
                    fault = this.SecondaryThrottleActuatorFault;
                    break;
                }

                case CCUControlFaultFlagID.ThrottleControl:
                {
                    fault = this.ThrottleControlFault;
                    break;
                }

                case CCUControlFaultFlagID.GearboxActuator:
                {
                    fault = this.GearboxActuatorFault;
                    break;
                }

                case CCUControlFaultFlagID.HydraulicOilPumpTemperatureSensor:
                {
                    fault = this.HydraulicOilPumpTemperatureSensorFault;
                    break;
                }

                case CCUControlFaultFlagID.HydraulicOilPumpLevelSensor:
                {
                    fault = this.HydraulicOilPumpLevelSensorFault;
                    break;
                }

                case CCUControlFaultFlagID.HydraulicOilPumpPressureSensor:
                {
                    fault = this.HydraulicOilPumpPressureSensorFault;
                    break;
                }

                case CCUControlFaultFlagID.HydraulicOilPumpTemperature:
                {
                    fault = this.HydraulicOilPumpTemperatureFault;
                    break;
                }

                case CCUControlFaultFlagID.HydraulicOilPumpLevel:
                {
                    fault = this.HydraulicOilPumpLevelFault;
                    break;
                }

                case CCUControlFaultFlagID.HydraulicOilPumpPressureLow:
                {
                    fault = this.HydraulicOilPumpPressureLowFault;
                    break;
                }

                case CCUControlFaultFlagID.HydraulicOilPumpPressureHigh:
                {
                    fault = this.HydraulicOilPumpPressureHighFault;
                    break;
                }

                case CCUControlFaultFlagID.BearingOilTemperatureSensor:
                {
                    fault = this.BearingOilTemperatureSensorFault;
                    break;
                }

                case CCUControlFaultFlagID.BearingOilLevelSensor:
                {
                    fault = this.BearingOilLevelSensorFault;
                    break;
                }

                case CCUControlFaultFlagID.BearingOilPressureSensor:
                {
                    fault = this.BearingOilPressureSensorFault;
                    break;
                }

                case CCUControlFaultFlagID.BearingOilTemperature:
                {
                    fault = this.BearingOilTemperatureFault;
                    break;
                }

                case CCUControlFaultFlagID.BearingOilLevel:
                {
                    fault = this.BearingOilLevelFault;
                    break;
                }

                case CCUControlFaultFlagID.BearingOilPressureCritical:
                {
                    fault = this.BearingOilPressureCriticalFault;
                    break;
                }

                case CCUControlFaultFlagID.EngineStartInhibit:
                {
                    fault = this.EngineStartInhibitFault;
                    break;
                }

                case CCUControlFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case CCUControlFaultFlagID.SystemConstraintsExceeded:
                {
                    fault = base.SystemConstraintsExceededFault;
                    break;
                }
                case CCUControlFaultFlagID.ShaftNotRotating:
                {
                    fault = this.ShaftNotRotatingFault;
                    break;
                }
                case CCUControlFaultFlagID.PrimaryThrottleRef:
                {
                    fault = this.PowerPrimaryThrottleRefFault;
                    break;
                }
                case CCUControlFaultFlagID.SecondaryThrottleRef:
                {
                    fault = this.PowerSecondaryThrottleRefFault;
                    break;
                }

                default:
                {
                    break;
                }
            }

            return fault;
        }

        private NodeFault CreateCANCrossBusFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)Types.AVX3Types.DiagnosticCode.CrossCANTransmitErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)Types.AVX3Types.DiagnosticCode.CrossCANReceiveOverrunCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)Types.AVX3Types.DiagnosticCode.CrossCANDeviceTransmitErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)Types.AVX3Types.DiagnosticCode.CrossCANDeviceReceiveErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)Types.AVX3Types.DiagnosticCode.CrossCANBusOffCount ) ) );

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreateNodeFault( Types.AVX3Types.DiagnosticCode diagnosticCode )
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add(new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)diagnosticCode ) ) );
            }

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateSteeringPositionControllerFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.SteeringFailedFlags ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.SteeringDegradedFlags ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateReversePositionControllerFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.ReverseFailedFlags ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.ReverseDegradedFlags ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePrimaryThrottleActuatorFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateSecondaryThrottleActuatorFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateThrottleControlFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateGearboxActuatorFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.GearboxDriveOutputCurrent ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.GearboxNeutralOutputCurrent ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.GearboxBackflushOutputCurrent ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateEngineStartInhibitFault()
        {
            var faultReasons = new Collection<FaultReason>();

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

            //faultReasons.Add( new FaultReason<Diagnostic>(_diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? )) );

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

            //faultReasons.Add( new FaultReason<Diagnostic>(_diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? )) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateBearingOilTemperatureFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.BearingOilTemperature ) ) );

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

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.BearingOilPressure ) ) );

            return new NodeFault( faultReasons );
        }
    }
}
