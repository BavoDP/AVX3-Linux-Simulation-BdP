using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Diagnostics.System;


namespace HamJet.Models.SystemModels.AVX3
{
    public class VDRIUExternalInterfaceFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VDRIUExternalInterfaceFaults()
            : base()
        {
            _node = new VDRIUExternalInterfaceNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }

        public VDRIUExternalInterfaceFaults( VDRIUExternalInterfaceNode node )
            : base( node.Diagnostics )
        {
            _node = node;
            this.Initialise();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "PowerInternal5VFault" )]
        public NodeFault PowerInternal5VFault { get; set; }

        [XmlElement( "PowerInternal3V3Fault" )]
        public NodeFault PowerInternal3V3Fault { get; set; }

        [XmlElement( "PowerOutputSerialFault" )]
        public NodeFault PowerOutputSerialFault { get; set; }

        [XmlElement( "LeaderCommunicationFault" )]
        public NodeFault LeaderCommunicationFault { get; set; }

        [XmlElement( "VDRIUBusGuardian0LinkFault" )]
        public NodeFault VDRIUBusGuardian0LinkFault { get; set; }

        [XmlElement( "VDRIUBusGuardian1LinkFault" )]
        public NodeFault VDRIUBusGuardian1LinkFault { get; set; }

        [XmlElement( "SourceRedundancyFault" )]
        public NodeFault SourceRedundancyFault { get; set; }

        [XmlElement( "SourceFunctionalityFault" )]
        public NodeFault SourceFunctionalityFault { get; set; }

        [XmlElement( "TimeNotSetFault" )]
        public NodeFault TimeNotSetFault { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private VDRIUExternalInterfaceNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32) VDRIUExternalInterfaceFaultFlagID.Number; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Initialise()
        {
            this.PowerInternal5VFault = base.CreatePowerInternal5VFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();

            this.PowerOutputSerialFault = this.CreatePowerOutputSerialFault();
            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.VDRIUBusGuardian0LinkFault = this.CreateVDRIUBusGuardian0LinkFault();
            this.VDRIUBusGuardian1LinkFault = this.CreateVDRIUBusGuardian1LinkFault();
            this.SourceRedundancyFault = base.CreateSourceRedundancyFault();
            this.SourceFunctionalityFault = base.CreateSourceFunctionalityFault();
            this.TimeNotSetFault = this.CreateTimeNotSetFault();

        }

        private NodeFault CreateTimeNotSetFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (VDRIUExternalInterfaceFaultFlagID) faultFlagId )
            {
                case VDRIUExternalInterfaceFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case VDRIUExternalInterfaceFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case VDRIUExternalInterfaceFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case VDRIUExternalInterfaceFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case VDRIUExternalInterfaceFaultFlagID.PowerOutputSerial:
                {
                    fault = this.PowerOutputSerialFault;
                    break;
                }

                case VDRIUExternalInterfaceFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case VDRIUExternalInterfaceFaultFlagID.VDRIUBusGuardian0Link:
                {
                    fault = this.VDRIUBusGuardian0LinkFault;
                    break;
                }

                case VDRIUExternalInterfaceFaultFlagID.VDRIUBusGuardian1Link:
                {
                    fault = this.VDRIUBusGuardian1LinkFault;
                    break;
                }

                case VDRIUExternalInterfaceFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case VDRIUExternalInterfaceFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case VDRIUExternalInterfaceFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case VDRIUExternalInterfaceFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case VDRIUExternalInterfaceFaultFlagID.SourceRedundancy:
                {
                    fault = this.SourceRedundancyFault;
                    break;
                }

                case VDRIUExternalInterfaceFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case VDRIUExternalInterfaceFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case VDRIUExternalInterfaceFaultFlagID.SourceFunctionality:
                {
                    fault = this.SourceFunctionalityFault;
                    break;
                }

                case VDRIUExternalInterfaceFaultFlagID.TimeNotSet:
                {
                    fault = this.TimeNotSetFault;
                    break;
                }

                case VDRIUExternalInterfaceFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case VDRIUExternalInterfaceFaultFlagID.SystemConstraintsExceeded:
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

        private NodeFault CreateVDRIUBusGuardian0LinkFault()
        {
            var faultReasons = new Collection<FaultReason>();
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( ( UInt16 )DiagnosticCode.MainAMicroLinkCANReceiveErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( ( UInt16 )DiagnosticCode.MainAMicroLinkCANTransmitErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( ( UInt16 )DiagnosticCode.MainAMicroLinkNILSendErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( ( UInt16 )DiagnosticCode.MainAMicroLinkNILReceiveErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( ( UInt16 )DiagnosticCode.MainAMicroLinkUSARTReceiveErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( ( UInt16 )DiagnosticCode.MainAMicroLinkUSARTReceiveOverrunCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( ( UInt16 )DiagnosticCode.MainAMicroLinkUSARTTransmitOverrunCount ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateVDRIUBusGuardian1LinkFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( ( UInt16 )DiagnosticCode.MainBMicroLinkCANReceiveErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( ( UInt16 )DiagnosticCode.MainBMicroLinkCANTransmitErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( ( UInt16 )DiagnosticCode.MainBMicroLinkNILSendErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( ( UInt16 )DiagnosticCode.MainBMicroLinkNILReceiveErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( ( UInt16 )DiagnosticCode.MainBMicroLinkUSARTReceiveErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( ( UInt16 )DiagnosticCode.MainBMicroLinkUSARTReceiveOverrunCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( ( UInt16 )DiagnosticCode.MainBMicroLinkUSARTTransmitOverrunCount ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePowerOutputSerialFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( ( UInt16 )DiagnosticCode.PowerExternalSerial5V ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( ( UInt16 )DiagnosticCode.PowerExternalSerial12V ) ) );

            return new NodeFault( faultReasons );
        }

    }
}
