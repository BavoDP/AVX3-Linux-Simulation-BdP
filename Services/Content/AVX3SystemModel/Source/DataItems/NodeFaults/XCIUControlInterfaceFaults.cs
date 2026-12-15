using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Diagnostics.System;


namespace HamJet.Models.SystemModels.AVX3
{
    public class XCIUControlInterfaceFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public XCIUControlInterfaceFaults()
            : base()
        {
            _node = new XCIUControlInterfaceNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }

        public XCIUControlInterfaceFaults( XCIUControlInterfaceNode node )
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

        [XmlElement( "CAN1ExternalBusFault" )]
        public NodeFault CAN1ExternalBusFault { get; set; }

        [XmlElement( "CAN2ExternalBusFault" )]
        public NodeFault CAN2ExternalBusFault { get; set; }

        [XmlElement( "XCIUBusGuardian0LinkFault" )]
        public NodeFault XCIUBusGuardian0LinkFault { get; set; }

        [XmlElement( "XCIUBusGuardian1LinkFault" )]
        public NodeFault XCIUBusGuardian1LinkFault { get; set; }

        [XmlElement( "ExternalDemandTimeoutFault" )]
        public NodeFault ExternalDemandTimeoutFault { get; set; }

        [XmlElement( "SourceRedundancyFault" )]
        public NodeFault SourceRedundancyFault { get; set; }

        [XmlElement( "SourceFunctionalityFault" )]
        public NodeFault SourceFunctionalityFault { get; set; }

        [XmlElement( "TimeNotSetFault" )]
        public NodeFault TimeNotSetFault { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private XCIUControlInterfaceNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32) XCIUControlInterfaceFaultFlagID.Number; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Initialise()
        {
            this.PowerInput48VFault = base.CreatePowerInput48VFault();
            this.PowerInternal5VFault = base.CreatePowerInternal5VFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();

            this.PowerOutputSerialFault = base.CreateDefaultFault();
            this.PowerOutputCANFault = base.CreateDefaultFault();
            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.CAN1ExternalBusFault = this.CreateCAN1ExternalBusFault();
            this.CAN2ExternalBusFault = base.CreateDefaultFault();
            this.XCIUBusGuardian0LinkFault = base.CreateDefaultFault();
            this.XCIUBusGuardian1LinkFault = base.CreateDefaultFault();
            this.ExternalDemandTimeoutFault = base.CreateDefaultFault();
            this.SourceRedundancyFault = base.CreateSourceRedundancyFault();
            this.SourceFunctionalityFault = base.CreateSourceFunctionalityFault();
            this.TimeNotSetFault = base.CreateDefaultFault();

        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (XCIUControlInterfaceFaultFlagID) faultFlagId )
            {
                case XCIUControlInterfaceFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.CAN1ExternalBus:
                {
                    fault = this.CAN1ExternalBusFault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.CAN2ExternalBus:
                {
                    fault = this.CAN2ExternalBusFault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.XCIUBusGuardian0Link:
                {
                    fault = this.XCIUBusGuardian0LinkFault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.XCIUBusGuardian1Link:
                {
                    fault = this.XCIUBusGuardian1LinkFault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.ExternalDemandTimeout:
                {
                    fault = this.ExternalDemandTimeoutFault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.SourceRedundancy:
                {
                    fault = this.SourceRedundancyFault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.SourceFunctionality:
                {
                    fault = this.SourceFunctionalityFault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.SystemConstraintsExceeded:
                {
                    fault = base.SystemConstraintsExceededFault;
                    break;
                }

                case XCIUControlInterfaceFaultFlagID.TimeNotSet:
                {
                    fault = this.TimeNotSetFault;
                    break;
                }

                default:
                {
                    break;
                }
            }

            return fault;
        }
        private NodeFault CreateCAN1ExternalBusFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.NMEA2000CANTransmitErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.NMEA2000CANReceiveOverrunCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.NMEA2000CANDeviceTransmitErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.NMEA2000CANDeviceReceiveErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.NMEA2000CANBusOffCount ) ) );

            return new NodeFault( faultReasons );
        }
    }
}
