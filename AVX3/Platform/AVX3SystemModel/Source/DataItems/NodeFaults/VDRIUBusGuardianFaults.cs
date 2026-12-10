using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;


namespace HamJet.Models.SystemModels.AVX3
{
    public class VDRIUBusGuardianFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VDRIUBusGuardianFaults()
            : base()
        {
            _node = new VDRIUBusGuardianNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }

        public VDRIUBusGuardianFaults( VDRIUBusGuardianNode node )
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

        [XmlElement( "LeaderCommunicationFault" )]
        public NodeFault LeaderCommunicationFault { get; set; }

        [XmlElement( "CANBusFault" )]
        public NodeFault CANBusFault { get; set; }

        [XmlElement( "VDRIUExternalInterfaceLinkFault" )]
        public NodeFault VDRIUExternalInterfaceLinkFault { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private VDRIUBusGuardianNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32)VDRIUBusGuardianFaultFlagID.Number; }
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
            this.VDRIUExternalInterfaceLinkFault = this.CreateVDRIUExternalInterfaceLinkFault();

        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (VDRIUBusGuardianFaultFlagID)faultFlagId )
            {
                case VDRIUBusGuardianFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case VDRIUBusGuardianFaultFlagID.PowerInput48V:
                {
                    fault = this.PowerInput48VFault;
                    break;
                }

                case VDRIUBusGuardianFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case VDRIUBusGuardianFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case VDRIUBusGuardianFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case VDRIUBusGuardianFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case VDRIUBusGuardianFaultFlagID.CANBus:
                {
                    fault = this.CANBusFault;
                    break;
                }

                case VDRIUBusGuardianFaultFlagID.VDRIUExternalInterfaceLink:
                {
                    fault = this.VDRIUExternalInterfaceLinkFault;
                    break;
                }

                case VDRIUBusGuardianFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case VDRIUBusGuardianFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case VDRIUBusGuardianFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case VDRIUBusGuardianFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case VDRIUBusGuardianFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case VDRIUBusGuardianFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case VDRIUBusGuardianFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case VDRIUBusGuardianFaultFlagID.SystemConstraintsExceeded:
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

        private NodeFault CreateVDRIUExternalInterfaceLinkFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }
    }
}
