using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;

using HamJet.Diagnostics.System;
using HamJet.Models.SystemModels.AVX3.Diagnostics;

namespace HamJet.Models.SystemModels.AVX3
{
    public class SDUDisplayFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SDUDisplayFaults( )
            : base( )
        {
            _node = new SDUDisplayNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }
        public SDUDisplayFaults( SDUDisplayNode node )
            : base( node.Diagnostics )
        {
            _node = node;
            this.Initialise();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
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

        [XmlElement( "PowerInput48VFault" )]
        public NodeFault PowerInput48VFault { get; set; }

        [XmlElement( "PowerBacklight24VFault" )]
        public NodeFault PowerBacklight24VFault { get; set; }

        [XmlElement( "PowerInternal3V3Fault" )]
        public NodeFault PowerInternal3V3Fault { get; set; }

        [XmlElement( "TimeNotSetFault" )]
        public NodeFault TimeNotSetFault { get; set; }

        [XmlElement( "InvalidUnitReplacementData" )]
        public NodeFault InvalidUnitReplacementData { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private SDUDisplayNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32)SDUDisplayFaultFlagID.Number; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Initialise()
        {
            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.SDUConsole0LinkFault = base.CreateSDUConsole0LinkFault();
            this.SDUConsole1LinkFault = base.CreateSDUConsole1LinkFault();
            this.SourceRedundancyFault = base.CreateSourceRedundancyFault();
            this.SourceFunctionalityFault = base.CreateSourceFunctionalityFault();
            this.PowerInput48VFault = base.CreatePowerInput48VFault();
            this.PowerBacklight24VFault = this.CreatePowerBacklight24VFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();
            this.TimeNotSetFault = base.CreateDefaultFault();
            this.InvalidUnitReplacementData = base.CreateDefaultFault();
        }

        private NodeFault CreatePowerBacklight24VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerBacklight24V ) ) );

            return new NodeFault( faultReasons );
        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (SDUDisplayFaultFlagID)faultFlagId )
            {
                case SDUDisplayFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case SDUDisplayFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case SDUDisplayFaultFlagID.SDUConsole0Link:
                {
                    fault = this.SDUConsole0LinkFault;
                    break;
                }

                case SDUDisplayFaultFlagID.SDUConsole1Link:
                {
                    fault = this.SDUConsole1LinkFault;
                    break;
                }

                case SDUDisplayFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case SDUDisplayFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case SDUDisplayFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case SDUDisplayFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case SDUDisplayFaultFlagID.SourceRedundancy:
                {
                    fault = this.SourceRedundancyFault;
                    break;
                }

                case SDUDisplayFaultFlagID.SourceFunctionality:
                {
                    fault = this.SourceFunctionalityFault;
                    break;
                }

                case SDUDisplayFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case SDUDisplayFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case SDUDisplayFaultFlagID.PowerInput48V:
                {
                    fault = this.PowerInput48VFault;
                    break;
                }

                case SDUDisplayFaultFlagID.PowerBacklight24V:
                {
                    fault = this.PowerBacklight24VFault;
                    break;
                }

                case SDUDisplayFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case SDUDisplayFaultFlagID.TimeNotSet:
                {
                    fault = this.TimeNotSetFault;
                    break;
                }

                case SDUDisplayFaultFlagID.SystemConstraintsExceeded:
                {
                    fault = base.SystemConstraintsExceededFault;
                    break;
                }

                case SDUDisplayFaultFlagID.InvalidUnitReplacementData:
                {
                        fault = this.InvalidUnitReplacementData;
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
