using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;


namespace HamJet.Models.SystemModels.AVX3
{
    public class ESIUBusGuardianFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ESIUBusGuardianFaults()
            : base()
        {
            _node = new ESIUBusGuardianNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }

        public ESIUBusGuardianFaults( ESIUBusGuardianNode node )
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

        [XmlElement( "PowerInternal3V3EFault" )]
        public NodeFault PowerInternal3V3EFault { get; set; }

        [XmlElement( "LeaderCommunicationFault" )]
        public NodeFault LeaderCommunicationFault { get; set; }

        [XmlElement( "CANBusFault" )]
        public NodeFault CANBusFault { get; set; }

        [XmlElement( "ESIUControlInterfaceLinkFault" )]
        public NodeFault ESIUControlInterfaceLinkFault { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private ESIUBusGuardianNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32)ESIUBusGuardianFaultFlagID.Number; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Initialise()
        {
            this.PowerInput48VFault = base.CreatePowerInput48VFault();
            this.PowerInternal5VFault = base.CreatePowerInternal5VFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();
            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.CANBusFault = base.CreateCANBusFault();
            this.ESIUControlInterfaceLinkFault = this.CreateDefaultFault();

            this.PowerInternal3V3EFault = this.CreateFault( [ DiagnosticCode.PowerInternal3V3E ] );
        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (ESIUBusGuardianFaultFlagID)faultFlagId )
            {
                case ESIUBusGuardianFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case ESIUBusGuardianFaultFlagID.PowerInput48V:
                {
                    fault = this.PowerInput48VFault;
                    break;
                }

                case ESIUBusGuardianFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case ESIUBusGuardianFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case ESIUBusGuardianFaultFlagID.PowerInternal3V3E:
                {
                    fault = this.PowerInternal3V3EFault;
                    break;
                }

                case ESIUBusGuardianFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case ESIUBusGuardianFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case ESIUBusGuardianFaultFlagID.CANBus:
                {
                    fault = this.CANBusFault;
                    break;
                }

                case ESIUBusGuardianFaultFlagID.ESIUControlInterfaceLink:
                {
                    fault = this.ESIUControlInterfaceLinkFault;
                    break;
                }

                case ESIUBusGuardianFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case ESIUBusGuardianFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case ESIUBusGuardianFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case ESIUBusGuardianFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case ESIUBusGuardianFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case ESIUBusGuardianFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case ESIUBusGuardianFaultFlagID.InvalidHardwareTable:
                {
                    fault = this.InvalidHardwareTableFault;
                    break;
                }

                case ESIUBusGuardianFaultFlagID.SystemConstraintsExceeded:
                {
                    fault = this.SystemConstraintsExceededFault;
                    break;
                }

                default:
                {
                    break;
                }
            }

            return fault;
        }
    }
}
