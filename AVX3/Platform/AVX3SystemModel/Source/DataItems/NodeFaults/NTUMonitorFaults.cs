using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Diagnostics.System;


namespace HamJet.Models.SystemModels.AVX3
{
    public class NTUMonitorFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public NTUMonitorFaults( )
            : base( )
        {
            _node = new NTUMonitorNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }
        public NTUMonitorFaults( NTUMonitorNode node )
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

        [XmlElement( "PowerInputCrossBus48VFault" )]
        public NodeFault PowerInputCrossBus48VFault { get; set; }

        [XmlElement( "PowerOutputCrossBus48VFault" )]
        public NodeFault PowerOutputCrossBus48VFault { get; set; }

        [XmlElement( "PowerInternal5VFault" )]
        public NodeFault PowerInternal5VFault { get; set; }

        [XmlElement( "PowerInternal3V3Fault" )]
        public NodeFault PowerInternal3V3Fault { get; set; }

        [XmlElement( "LeaderCommunicationFault" )]
        public NodeFault LeaderCommunicationFault { get; set; }

        [XmlElement( "CANExtensionBusFault" )]
        public NodeFault CANExtensionBusFault { get; set; }

        [XmlElement( "CANCrossBusFault" )]
        public NodeFault CANCrossBusFault { get; set; }

        [XmlElement( "CrossBusInputVoltageDeviceFault" )]
        public NodeFault CrossBusInputVoltageDeviceFault { get; set; }

        [XmlElement( "CrossBusOutputVoltageDeviceFault" )]
        public NodeFault CrossBusOutputVoltageDeviceFault { get; set; }

        [XmlElement( "ExpectedNodeMissingFault" )]
        public NodeFault ExpectedNodeMissingFault { get; set; }

        [XmlElement( "UnexpectedUnitSeenFault" )]
        public NodeFault UnexpectedUnitSeenFault { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private NTUMonitorNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32)NTUMonitorFaultFlagID.Number; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Initialise()
        {
            this.PowerInput48VFault = base.CreatePowerInput48VFault();
            this.PowerInputCrossBus48VFault = this.CreatePowerInputCrossBus48VFault();
            this.PowerOutputCrossBus48VFault = this.CreatePowerOutputCrossBus48VFault();
            this.PowerInternal5VFault = base.CreatePowerInternal5VFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();

            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.CANExtensionBusFault = this.CreateCANExtensionBusFault();
            this.CANCrossBusFault = this.CreateCANCrossBusFault();
            this.CrossBusInputVoltageDeviceFault = this.CreateCrossBusInputVoltageDeviceFault();
            this.CrossBusOutputVoltageDeviceFault = this.CreateCrossBusOutputVoltageDeviceFault();
            this.ExpectedNodeMissingFault = this.CreateExpectedNodeMissingFault();
            this.UnexpectedUnitSeenFault = base.CreateUnexpectedUnitSeenFault();

        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (NTUMonitorFaultFlagID)faultFlagId )
            {
                case NTUMonitorFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case NTUMonitorFaultFlagID.PowerInput48V:
                {
                    fault = this.PowerInput48VFault;
                    break;
                }

                case NTUMonitorFaultFlagID.PowerInputCrossBus48V:
                {
                    fault = this.PowerInputCrossBus48VFault;
                    break;
                }

                case NTUMonitorFaultFlagID.PowerOutputCrossBus48V:
                {
                    fault = this.PowerOutputCrossBus48VFault;
                    break;
                }

                case NTUMonitorFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case NTUMonitorFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case NTUMonitorFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case NTUMonitorFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case NTUMonitorFaultFlagID.CANExtensionBus:
                {
                    fault = this.CANExtensionBusFault;
                    break;
                }

                case NTUMonitorFaultFlagID.CANCrossBus:
                {
                    fault = this.CANCrossBusFault;
                    break;
                }

                case NTUMonitorFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case NTUMonitorFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case NTUMonitorFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case NTUMonitorFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case NTUMonitorFaultFlagID.CrossBusInputVoltageDevice:
                {
                    fault = this.CrossBusInputVoltageDeviceFault;
                    break;
                }

                case NTUMonitorFaultFlagID.CrossBusOutputVoltageDevice:
                {
                    fault = this.CrossBusOutputVoltageDeviceFault;
                    break;
                }

                case NTUMonitorFaultFlagID.ExpectedNodeMissing:
                {
                    fault = this.ExpectedNodeMissingFault;
                    break;
                }

                case NTUMonitorFaultFlagID.UnexpectedUnitSeen:
                {
                    fault = this.UnexpectedUnitSeenFault;
                    break;
                }

                case NTUMonitorFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case NTUMonitorFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case NTUMonitorFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case NTUMonitorFaultFlagID.SystemConstraintsExceeded:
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

        private NodeFault CreatePowerInputCrossBus48VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PowerInputCrossBus48V)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePowerOutputCrossBus48VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PowerOutputCrossBus48V)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateCANExtensionBusFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ExtensionCANTransmitErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ExtensionCANReceiveOverrunCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ExtensionCANDeviceTransmitErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ExtensionCANDeviceReceiveErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ExtensionCANBusOffCount)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateCANCrossBusFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.CrossCANTransmitErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.CrossCANReceiveOverrunCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.CrossCANDeviceTransmitErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.CrossCANDeviceReceiveErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.CrossCANBusOffCount)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateCrossBusInputVoltageDeviceFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateCrossBusOutputVoltageDeviceFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }
    }
}
