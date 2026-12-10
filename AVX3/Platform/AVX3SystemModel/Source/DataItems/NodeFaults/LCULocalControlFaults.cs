using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Diagnostics.System;


namespace HamJet.Models.SystemModels.AVX3
{
    public class LCULocalControlFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public LCULocalControlFaults( )
            : base( )
        {
            _node = new LCULocalControlNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }
        public LCULocalControlFaults( LCULocalControlNode node )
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

        [XmlElement( "PowerInput24VFault" )]
        public NodeFault PowerInput24VFault { get; set; }

        [XmlElement( "PowerBacklight20VFault" )]
        public NodeFault PowerBacklight20VFault { get; set; }

        [XmlElement( "LeaderCommunicationFault" )]
        public NodeFault LeaderCommunicationFault { get; set; }

        [XmlElement( "SourceFunctionalityFault" )]
        public NodeFault SourceFunctionalityFault { get; set; }

        [XmlElement( "SourceRedundancyFault" )]
        public NodeFault SourceRedundancyFault { get; set; }

        [XmlElement( "PCUPropulsionLine0LinkFault" )]
        public NodeFault PCUPropulsionLine0LinkFault { get; set; }

        [XmlElement( "PCUPropulsionLine1LinkFault" )]
        public NodeFault PCUPropulsionLine1LinkFault { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private LCULocalControlNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32)LCULocalControlFaultFlagID.Number; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Initialise()
        {
            this.PowerInternal5VFault = this.CreatePowerInternal5VFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();
            this.PowerInput24VFault = this.CreatePowerInput24VFault();
            this.PowerBacklight20VFault = this.CreatePowerBacklight20VFault();

            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.SourceFunctionalityFault = this.CreateSourceFunctionalityFault();
            this.SourceRedundancyFault = this.CreateSourceRedundancyFault();
            this.PCUPropulsionLine0LinkFault = this.CreatePCUPropulsionLine0LinkFault();
            this.PCUPropulsionLine1LinkFault = this.CreatePCUPropulsionLine1LinkFault();

        }

        protected NodeFault CreatePowerBacklight20VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( ( UInt16 )DiagnosticCode.PowerBacklight20V ) ) );

            return new NodeFault( faultReasons );
        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (LCULocalControlFaultFlagID)faultFlagId )
            {
                case LCULocalControlFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case LCULocalControlFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case LCULocalControlFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case LCULocalControlFaultFlagID.PowerInput24V:
                {
                    fault = this.PowerInput24VFault;
                    break;
                }

                case LCULocalControlFaultFlagID.PowerBacklight20V:
                {
                    fault = this.PowerBacklight20VFault;
                    break;
                }

                case LCULocalControlFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case LCULocalControlFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case LCULocalControlFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case LCULocalControlFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case LCULocalControlFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case LCULocalControlFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case LCULocalControlFaultFlagID.SourceRedundancy:
                {
                    fault = this.SourceRedundancyFault;
                    break;
                }

                case LCULocalControlFaultFlagID.SourceFunctionality:
                {
                    fault = this.SourceFunctionalityFault;
                    break;
                }

                case LCULocalControlFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case LCULocalControlFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case LCULocalControlFaultFlagID.PCUPropulsionLine0Link:
                {
                    fault = this.PCUPropulsionLine0LinkFault;
                    break;
                }

                case LCULocalControlFaultFlagID.PCUPropulsionLine1Link:
                {
                    fault = this.PCUPropulsionLine1LinkFault;
                    break;
                }

                case LCULocalControlFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case LCULocalControlFaultFlagID.SystemConstraintsExceeded:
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

        private NodeFault CreatePCUPropulsionLine0LinkFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePCUPropulsionLine1LinkFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }
    }
}
