using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;


namespace HamJet.Models.SystemModels.AVX3
{
    public class XIUBusGuardianFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public XIUBusGuardianFaults( )
            : base( )
        {
            _node = new XIUBusGuardianNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }

        public XIUBusGuardianFaults( XIUBusGuardianNode node )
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

        [XmlElement( "PowerInternal5VXFault" )]
        public NodeFault PowerInternal5VXFault { get; set; }

        [XmlElement( "PowerInternal3V3Fault" )]
        public NodeFault PowerInternal3V3Fault { get; set; }

        [XmlElement( "LeaderCommunicationFault" )]
        public NodeFault LeaderCommunicationFault { get; set; }

        [XmlElement( "CANBusFault" )]
        public NodeFault CANBusFault { get; set; }

        [XmlElement( "XIUExternalInterfaceLinkFault" )]
        public NodeFault XIUExternalInterfaceLinkFault { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private XIUBusGuardianNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32)XIUBusGuardianFaultFlagID.Number; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Initialise()
        {
            this.PowerInput48VFault = base.CreatePowerInput48VFault();
            this.PowerInternal5VFault = base.CreatePowerInternal5VFault();
            this.PowerInternal5VXFault = this.CreatePowerInternal5VXFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();

            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.CANBusFault = base.CreateCANBusFault();
            this.XIUExternalInterfaceLinkFault = this.CreateXIUExternalInterfaceLinkFault();

        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (XIUBusGuardianFaultFlagID)faultFlagId )
            {
                case XIUBusGuardianFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case XIUBusGuardianFaultFlagID.PowerInput48V:
                {
                    fault = this.PowerInput48VFault;
                    break;
                }

                case XIUBusGuardianFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case XIUBusGuardianFaultFlagID.PowerInternal5VX:
                {
                    fault = this.PowerInternal5VXFault;
                    break;
                }

                case XIUBusGuardianFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case XIUBusGuardianFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case XIUBusGuardianFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case XIUBusGuardianFaultFlagID.CANBus:
                {
                    fault = this.CANBusFault;
                    break;
                }

                case XIUBusGuardianFaultFlagID.XIUExternalInterfaceLink:
                {
                    fault = this.XIUExternalInterfaceLinkFault;
                    break;
                }

                case XIUBusGuardianFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case XIUBusGuardianFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case XIUBusGuardianFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case XIUBusGuardianFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case XIUBusGuardianFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case XIUBusGuardianFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case XIUBusGuardianFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case XIUBusGuardianFaultFlagID.SystemConstraintsExceeded:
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

        private NodeFault CreateXIUExternalInterfaceLinkFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }
    }
}
