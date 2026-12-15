using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;

using HamJet.Diagnostics.System;


namespace HamJet.Models.SystemModels.AVX3
{
    public class XIUExternalInterfaceFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public XIUExternalInterfaceFaults( )
            : base( )
        {
            _node = new XIUExternalInterfaceNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }
        public XIUExternalInterfaceFaults( XIUExternalInterfaceNode node )
            : base( node.Diagnostics )
        {
            _node = node;
            this.Initialise();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "PowerInternal5VXFault" )]
        public NodeFault PowerInternal5VXFault { get; set; }

        [XmlElement( "PowerInternal5VAFault" )]
        public NodeFault PowerInternal5VAFault { get; set; }

        [XmlElement( "PowerInternal5VBFault" )]
        public NodeFault PowerInternal5VBFault { get; set; }

        [XmlElement( "PowerInternal3V3Fault" )]
        public NodeFault PowerInternal3V3Fault { get; set; }

        [XmlElement( "LeaderCommunicationFault" )]
        public NodeFault LeaderCommunicationFault { get; set; }

        [XmlElement( "CANExternalBusFault" )]
        public NodeFault CANExternalBusFault { get; set; }

        [XmlElement( "XIUBusGuardian0LinkFault" )]
        public NodeFault XIUBusGuardian0LinkFault { get; set; }

        [XmlElement( "XIUBusGuardian1LinkFault" )]
        public NodeFault XIUBusGuardian1LinkFault { get; set; }

        [XmlElement( "SourceRedundancyFault" )]
        public NodeFault SourceRedundancyFault { get; set; }

        [XmlElement( "SourceFunctionalityFault" )]
        public NodeFault SourceFunctionalityFault { get; set; }

        [XmlElement( "IlluminationControlInterfaceFault" )]
        public NodeFault IlluminationControlInterfaceFault { get; set; }

        [XmlElement( "IlluminationControlVoltageDeviceFault" )]
        public NodeFault IlluminationControlVoltageDeviceFault { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private XIUExternalInterfaceNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32)XIUExternalInterfaceFaultFlagID.Number; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Initialise()
        {
            this.PowerInternal5VXFault = base.CreatePowerInternal5VXFault();
            this.PowerInternal5VAFault = this.CreatePowerInternal5VAFault();
            this.PowerInternal5VBFault = this.CreatePowerInternal5VBFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();

            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.CANExternalBusFault = this.CreateCANExternalBusFault();
            this.XIUBusGuardian0LinkFault = this.CreateXIUBusGuardian0LinkFault();
            this.XIUBusGuardian1LinkFault = this.CreateXIUBusGuardian1LinkFault();
            this.SourceRedundancyFault = base.CreateSourceRedundancyFault();
            this.SourceFunctionalityFault = base.CreateSourceFunctionalityFault();
            this.IlluminationControlInterfaceFault = this.CreateIlluminationControlInterfaceFault();
            this.IlluminationControlVoltageDeviceFault = this.CreateIlluminationControlVoltageDeviceFault();

        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (XIUExternalInterfaceFaultFlagID)faultFlagId )
            {
                case XIUExternalInterfaceFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.PowerInternal5VX:
                {
                    fault = this.PowerInternal5VXFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.PowerInternal5VA:
                {
                    fault = this.PowerInternal5VAFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.PowerInternal5VB:
                {
                    fault = this.PowerInternal5VBFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.CANExternalBus:
                {
                    fault = this.CANExternalBusFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.XIUBusGuardian0Link:
                {
                    fault = this.XIUBusGuardian0LinkFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.XIUBusGuardian1Link:
                {
                    fault = this.XIUBusGuardian1LinkFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.SourceRedundancy:
                {
                    fault = this.SourceRedundancyFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.SourceFunctionality:
                {
                    fault = this.SourceFunctionalityFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.IlluminationControlInterface:
                {
                    fault = this.IlluminationControlInterfaceFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.IlluminationControlVoltageDevice:
                {
                    fault = this.IlluminationControlVoltageDeviceFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case XIUExternalInterfaceFaultFlagID.SystemConstraintsExceeded:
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

        private NodeFault CreatePowerInternal5VAFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PowerInternal5VA)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePowerInternal5VBFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PowerInternal5VB)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateCANExternalBusFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.NMEA2000CANTransmitErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.NMEA2000CANReceiveOverrunCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.NMEA2000CANDeviceTransmitErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.NMEA2000CANDeviceReceiveErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.NMEA2000CANBusOffCount)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateXIUBusGuardian0LinkFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateXIUBusGuardian1LinkFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateIlluminationControlInterfaceFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateIlluminationControlVoltageDeviceFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }
    }
}
