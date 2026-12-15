using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Diagnostics.System;


namespace HamJet.Models.SystemModels.AVX3
{
    public class VCUControlFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VCUControlFaults( )
            : base( )
        {
            _node = new VCUControlNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }
        public VCUControlFaults( VCUControlNode node )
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

        [XmlElement( "PowerOutputSystemRingBus48VFault" )]
        public NodeFault PowerOutputSystemRingBus48VFault { get; set; }

        [XmlElement( "PowerOutputExtensionBus48VFault" )]
        public NodeFault PowerOutputExtensionBus48VFault { get; set; }

        [XmlElement( "PowerInternal5VFault" )]
        public NodeFault PowerInternal5VFault { get; set; }

        // PENDING: PowerInternalSystemRingBus5V fault is not raised in VCU Rev C boards and newer. It will currently show as 'OK' but we would like to remove it
        // altogether for those units.
        [XmlElement( "PowerInternalSystemRingBus5VFault" )]
        public NodeFault PowerInternalSystemRingBus5VFault { get; set; }

        [XmlElement( "PowerInternal3V3Fault" )]
        public NodeFault PowerInternal3V3Fault { get; set; }

        [XmlElement( "RemoteControllerPeerFault" )]
        public NodeFault RemoteControllerPeerFault { get; set; }

        [XmlElement( "CANExtensionBusFault" )]
        public NodeFault CANExtensionBusFault { get; set; }

        [XmlElement( "CANSystemRingBusFault" )]
        public NodeFault CANSystemRingBusFault { get; set; }

        [XmlElement( "VCUGateKeeperLinkFault" )]
        public NodeFault VCUGateKeeperLinkFault { get; set; }

        [XmlElement( "SourceRedundancyFault" )]
        public NodeFault SourceRedundancyFault { get; set; }

        [XmlElement( "SourceFunctionalityFault" )]
        public NodeFault SourceFunctionalityFault { get; set; }

        [XmlElement( "ExtensionBusOutputVoltageDeviceFault" )]
        public NodeFault ExtensionBusOutputVoltageDeviceFault { get; set; }

        [XmlElement( "SystemRingBusOutputVoltageDeviceFault" )]
        public NodeFault SystemRingBusOutputVoltageDeviceFault { get; set; }

        [XmlElement( "ExpectedNodeMissingFault" )]
        public NodeFault ExpectedNodeMissingFault { get; set; }

        [XmlElement( "UnexpectedUnitSeenFault" )]
        public NodeFault UnexpectedUnitSeenFault { get; set; }

        [XmlElement( "NoRemoteControlSetInControlFault" )]
        public NodeFault NoRemoteControlSetInControlFault { get; set; }

        [XmlElement( "ThrustVectorControlFault" )]
        public NodeFault ThrustVectorControlFault { get; set; }

        [XmlElement( "RegistrationRequiredFault" )]
        public NodeFault RegistrationRequiredFault { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private VCUControlNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32)VCUControlFaultFlagID.Number; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Initialise()
        {
            this.PowerInput48VFault = base.CreatePowerInput48VFault();
            this.PowerOutputSystemRingBus48VFault = this.CreatePowerOutputSystemRingBus48VFault();
            this.PowerOutputExtensionBus48VFault = this.CreatePowerOutputExtensionBus48VFault();
            this.PowerInternal5VFault = base.CreatePowerInternal5VFault();
            this.PowerInternalSystemRingBus5VFault = this.CreatePowerInternalSystemRingBus5VFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();

            this.RemoteControllerPeerFault = this.CreateRemoteControllerPeerFault();
            this.CANExtensionBusFault = this.CreateCANExtensionBusFault();
            this.CANSystemRingBusFault = this.CreateCANSystemRingBusFault();
            this.VCUGateKeeperLinkFault = this.CreateVCUGateKeeperLinkFault();
            this.SourceRedundancyFault = base.CreateSourceRedundancyFault();
            this.SourceFunctionalityFault = base.CreateSourceFunctionalityFault();
            this.ExtensionBusOutputVoltageDeviceFault = this.CreateExtensionBusOutputVoltageDeviceFault();
            this.SystemRingBusOutputVoltageDeviceFault = this.CreateSystemRingBusOutputVoltageDeviceFault();
            this.ExpectedNodeMissingFault = base.CreateExpectedNodeMissingFault();
            this.UnexpectedUnitSeenFault = base.CreateUnexpectedUnitSeenFault();
            this.NoRemoteControlSetInControlFault = this.CreateNoRemoteControlSetInControlFault();
            this.ThrustVectorControlFault = this.CreateThrustVectorControlFault();
            this.RegistrationRequiredFault = this.CreateRegistrationRequiredFault();

        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (VCUControlFaultFlagID)faultFlagId )
            {
                case VCUControlFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case VCUControlFaultFlagID.PowerInput48V:
                {
                    fault = this.PowerInput48VFault;
                    break;
                }

                case VCUControlFaultFlagID.PowerOutputSystemRingBus48V:
                {
                    fault = this.PowerOutputSystemRingBus48VFault;
                    break;
                }

                case VCUControlFaultFlagID.PowerOutputExtensionBus48V:
                {
                    fault = this.PowerOutputExtensionBus48VFault;
                    break;
                }

                case VCUControlFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case VCUControlFaultFlagID.PowerInternalSystemRingBus5V:
                {
                    fault = this.PowerInternalSystemRingBus5VFault;
                    break;
                }

                case VCUControlFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case VCUControlFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case VCUControlFaultFlagID.RemoteControllerPeer:
                {
                    fault = this.RemoteControllerPeerFault;
                    break;
                }

                case VCUControlFaultFlagID.CANExtensionBus:
                {
                    fault = this.CANExtensionBusFault;
                    break;
                }

                case VCUControlFaultFlagID.CANSystemRingBus:
                {
                    fault = this.CANSystemRingBusFault;
                    break;
                }

                case VCUControlFaultFlagID.VCUGateKeeperLink:
                {
                    fault = this.VCUGateKeeperLinkFault;
                    break;
                }

                case VCUControlFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case VCUControlFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case VCUControlFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case VCUControlFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case VCUControlFaultFlagID.SourceRedundancy:
                {
                    fault = this.SourceRedundancyFault;
                    break;
                }

                case VCUControlFaultFlagID.SourceFunctionality:
                {
                    fault = this.SourceFunctionalityFault;
                    break;
                }

                case VCUControlFaultFlagID.ExtensionBusOutputVoltageDevice:
                {
                    fault = this.ExtensionBusOutputVoltageDeviceFault;
                    break;
                }

                case VCUControlFaultFlagID.SystemRingBusOutputVoltageDevice:
                {
                    fault = this.SystemRingBusOutputVoltageDeviceFault;
                    break;
                }

                case VCUControlFaultFlagID.ExpectedNodeMissing:
                {
                    fault = this.ExpectedNodeMissingFault;
                    break;
                }

                case VCUControlFaultFlagID.UnexpectedUnitSeen:
                {
                    fault = this.UnexpectedUnitSeenFault;
                    break;
                }

                case VCUControlFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case VCUControlFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case VCUControlFaultFlagID.NoRemoteControlSetInControl:
                {
                    fault = this.NoRemoteControlSetInControlFault;
                    break;
                }

                case VCUControlFaultFlagID.ThrustVectorControl:
                {
                    fault = this.ThrustVectorControlFault;
                    break;
                }

                case VCUControlFaultFlagID.RegistrationRequired:
                {
                    fault = this.RegistrationRequiredFault;
                    break;
                }

                case VCUControlFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case VCUControlFaultFlagID.SystemConstraintsExceeded:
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

        private NodeFault CreatePowerOutputSystemRingBus48VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PowerOutputSystemRingBus48V)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePowerOutputExtensionBus48VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PowerOutputExtensionBus48V)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePowerInternalSystemRingBus5VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PowerInternalSystemRingBus5V)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateRemoteControllerPeerFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateCANExtensionBusFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ExtensionCANTransmitErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ExtensionCANDeviceTransmitErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ExtensionCANDeviceReceiveErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ExtensionCANReceiveOverrunCount)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateCANSystemRingBusFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.SystemRingCANTransmitErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.SystemRingCANReceiveOverrunCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.SystemRingCANDeviceTransmitErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.SystemRingCANDeviceReceiveErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.SystemRingCANBusOffCount)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateVCUGateKeeperLinkFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateExtensionBusOutputVoltageDeviceFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateSystemRingBusOutputVoltageDeviceFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateNoRemoteControlSetInControlFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateThrustVectorControlFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateRegistrationRequiredFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }
    }
}
