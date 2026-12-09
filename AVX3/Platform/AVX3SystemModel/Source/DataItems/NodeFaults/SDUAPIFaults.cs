using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;


namespace HamJet.Models.SystemModels.AVX3
{
    public class SDUAPIFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SDUAPIFaults( )
            : base( )
        {
            _node = new SDUAPINode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }
        public SDUAPIFaults( SDUAPINode node )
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

        [XmlElement( "SDUConsole0LinkFault" )]
        public NodeFault SDUConsole0LinkFault { get; set; }

        [XmlElement( "SDUConsole1LinkFault" )]
        public NodeFault SDUConsole1LinkFault { get; set; }

        [XmlElement( "SourceRedundancyFault" )]
        public NodeFault SourceRedundancyFault { get; set; }

        [XmlElement( "SourceFunctionalityFault" )]
        public NodeFault SourceFunctionalityFault { get; set; }

        [XmlElement( "AutopilotInterfaceFault" )]
        public NodeFault AutopilotInterfaceFault { get; set; }

        [XmlElement( "AutopilotFeedbackOutputFault" )]
        public NodeFault AutopilotFeedbackOutputFault { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private SDUAPINode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32)SDUAPIFaultFlagID.Number; }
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
            this.SDUConsole0LinkFault = base.CreateSDUConsole0LinkFault();
            this.SDUConsole1LinkFault = base.CreateSDUConsole1LinkFault();
            this.SourceRedundancyFault = base.CreateSourceRedundancyFault();
            this.SourceFunctionalityFault = base.CreateSourceFunctionalityFault();
            this.AutopilotInterfaceFault = this.CreateAutopilotInterfaceFault();
            this.AutopilotFeedbackOutputFault = this.CreateAutopilotFeedbackOutputFault();

        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (SDUAPIFaultFlagID)faultFlagId )
            {
                case SDUAPIFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case SDUAPIFaultFlagID.PowerInput48V:
                {
                    fault = this.PowerInput48VFault;
                    break;
                }

                case SDUAPIFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case SDUAPIFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case SDUAPIFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case SDUAPIFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case SDUAPIFaultFlagID.SDUConsole0Link:
                {
                    fault = this.SDUConsole0LinkFault;
                    break;
                }

                case SDUAPIFaultFlagID.SDUConsole1Link:
                {
                    fault = this.SDUConsole1LinkFault;
                    break;
                }

                case SDUAPIFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case SDUAPIFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case SDUAPIFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case SDUAPIFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case SDUAPIFaultFlagID.SourceRedundancy:
                {
                    fault = this.SourceRedundancyFault;
                    break;
                }

                case SDUAPIFaultFlagID.SourceFunctionality:
                {
                    fault = this.SourceFunctionalityFault;
                    break;
                }

                case SDUAPIFaultFlagID.AutopilotInterface:
                {
                    fault = this.AutopilotInterfaceFault;
                    break;
                }

                case SDUAPIFaultFlagID.AutopilotFeedbackOutput:
                {
                    fault = this.AutopilotFeedbackOutputFault;
                    break;
                }

                case SDUAPIFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case SDUAPIFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case SDUAPIFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case SDUAPIFaultFlagID.SystemConstraintsExceeded:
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

        private NodeFault CreateAutopilotInterfaceFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<string>("Autopilot not allowed"));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateAutopilotFeedbackOutputFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }
    }
}
