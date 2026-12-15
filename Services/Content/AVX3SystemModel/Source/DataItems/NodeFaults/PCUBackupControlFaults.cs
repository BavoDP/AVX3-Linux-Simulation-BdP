using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Diagnostics.System;


namespace HamJet.Models.SystemModels.AVX3
{
    public class PCUBackupControlFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PCUBackupControlFaults( )
            : base( )
        {
            _node = new PCUBackupControlNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }
        public PCUBackupControlFaults( PCUBackupControlNode node )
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

        [XmlElement( "PowerOutputBackupBus48VFault" )]
        public NodeFault PowerOutputBackupBus48VFault { get; set; }

        [XmlElement( "PowerInternal5VFault" )]
        public NodeFault PowerInternal5VFault { get; set; }

        [XmlElement( "PowerInternal3V3Fault" )]
        public NodeFault PowerInternal3V3Fault { get; set; }

        [XmlElement( "LeaderCommunicationFault" )]
        public NodeFault LeaderCommunicationFault { get; set; }

        [XmlElement( "CANBackupBusFault" )]
        public NodeFault CANBackupBusFault { get; set; }

        [XmlElement( "PCUPropulsionLine0LinkFault" )]
        public NodeFault PCUPropulsionLine0LinkFault { get; set; }

        [XmlElement( "PCUPropulsionLine1LinkFault" )]
        public NodeFault PCUPropulsionLine1LinkFault { get; set; }

        [XmlElement( "SourceRedundancyFault" )]
        public NodeFault SourceRedundancyFault { get; set; }

        [XmlElement( "SourceFunctionalityFault" )]
        public NodeFault SourceFunctionalityFault { get; set; }

        [XmlElement( "BackupBusVoltageDeviceFault" )]
        public NodeFault BackupBusVoltageDeviceFault { get; set; }

        [XmlElement( "ExpectedNodeMissingFault" )]
        public NodeFault ExpectedNodeMissingFault { get; set; }

        [XmlElement( "UnexpectedUnitSeenFault" )]
        public NodeFault UnexpectedUnitSeenFault { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        PCUBackupControlNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32)PCUBackupControlFaultFlagID.Number; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Initialise()
        {
            this.PowerInput48VFault = base.CreatePowerInput48VFault();
            this.PowerOutputBackupBus48VFault = this.CreatePowerOutputBackupBus48VFault();
            this.PowerInternal5VFault = base.CreatePowerInternal5VFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();

            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.CANBackupBusFault = this.CreateCANBackupBusFault();
            this.PCUPropulsionLine0LinkFault = this.CreatePCUPropulsionLine0LinkFault();
            this.PCUPropulsionLine1LinkFault = this.CreatePCUPropulsionLine1LinkFault();
            this.SourceRedundancyFault = base.CreateSourceRedundancyFault();
            this.SourceFunctionalityFault = base.CreateSourceFunctionalityFault();
            this.BackupBusVoltageDeviceFault = this.CreateBackupBusVoltageDeviceFault();
            this.ExpectedNodeMissingFault = base.CreateExpectedNodeMissingFault();
            this.UnexpectedUnitSeenFault = base.CreateUnexpectedUnitSeenFault();

        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (PCUBackupControlFaultFlagID)faultFlagId )
            {
                case PCUBackupControlFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.PowerInput48V:
                {
                    fault = this.PowerInput48VFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.PowerOutputBackupBus48V:
                {
                    fault = this.PowerOutputBackupBus48VFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case PCUBackupControlFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.CANBackupBus:
                {
                    fault = this.CANBackupBusFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.PCUPropulsionLine0Link:
                {
                    fault = this.PCUPropulsionLine0LinkFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.PCUPropulsionLine1Link:
                {
                    fault = this.PCUPropulsionLine1LinkFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.SourceRedundancy:
                {
                    fault = this.SourceRedundancyFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.SourceFunctionality:
                {
                    fault = this.SourceFunctionalityFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.BackupBusVoltageDevice:
                {
                    fault = this.BackupBusVoltageDeviceFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.ExpectedNodeMissing:
                {
                    fault = this.ExpectedNodeMissingFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.UnexpectedUnitSeen:
                {
                    fault = this.UnexpectedUnitSeenFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case PCUBackupControlFaultFlagID.SystemConstraintsExceeded:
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

        private NodeFault CreatePowerOutputBackupBus48VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PowerOutputBackupBus48V)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePCUPropulsionLine0LinkFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateCANBackupBusFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.BackupCANTransmitErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.BackupCANReceiveOverrunCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.BackupCANDeviceTransmitErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.BackupCANDeviceReceiveErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.BackupCANBusOffCount)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePCUPropulsionLine1LinkFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateBackupBusVoltageDeviceFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }
    }
}
