using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Types.HJTypes;
using HamJet.Models.Support;


namespace HamJet.Models.SystemModels.AVX3
{
    public class CIUConsoleFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public CIUConsoleFaults()
            : base()
        {
            _node = new HWUConsoleNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }

        public CIUConsoleFaults( CIUConsoleNode node )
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

        [XmlElement( "PowerInternal5VSFault" )]
        public NodeFault PowerInternal5VSFault { get; set; }

        [XmlElement( "PowerInternal3V3Fault" )]
        public NodeFault PowerInternal3V3Fault { get; set; }

        [XmlElement( "LeaderCommunicationFault" )]
        public NodeFault LeaderCommunicationFault { get; set; }

        [XmlElement( "CANBusFault" )]
        public NodeFault CANBusFault { get; set; }

        [XmlElement( "Axis0Fault" )]
        public NodeFault Axis0Fault { get; set; }

        [XmlElement( "Axis1Fault" )]
        public NodeFault Axis1Fault { get; set; }

        [XmlElement( "Axis2Fault" )]
        public NodeFault Axis2Fault { get; set; }

        [XmlElement( "TakeControlButtonFault" )]
        public NodeFault TakeControlButtonFault { get; set; }

        [XmlElement( "SourceFunctionalityFault" )]
        public NodeFault SourceFunctionalityFault { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private CIUConsoleNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32)CIUConsoleFaultFlagID.Number; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        public void Initialise()
        {
            this.PowerInput48VFault = base.CreatePowerInput48VFault();
            this.PowerInternal5VFault = base.CreatePowerInternal5VFault();
            this.PowerInternal5VSFault = base.CreatePowerInternal5VSFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();

            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.CANBusFault = base.CreateCANBusFault();
            this.Axis0Fault = this.CreateAxis0Fault();
            this.Axis1Fault = this.CreateAxis1Fault();
            this.Axis2Fault = this.CreateAxis2Fault();
            this.TakeControlButtonFault = this.CreateTakeControlButtonFault();
            this.SourceFunctionalityFault = base.CreateSourceFunctionalityFault();

        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (CIUConsoleFaultFlagID)faultFlagId )
            {
                case CIUConsoleFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case CIUConsoleFaultFlagID.PowerInput48V:
                {
                    fault = this.PowerInput48VFault;
                    break;
                }

                case CIUConsoleFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case CIUConsoleFaultFlagID.PowerInternal5VS:
                {
                    fault = this.PowerInternal5VSFault;
                    break;
                }

                case CIUConsoleFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case CIUConsoleFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case CIUConsoleFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case CIUConsoleFaultFlagID.CANBus:
                {
                    fault = this.CANBusFault;
                    break;
                }

                case CIUConsoleFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case CIUConsoleFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case CIUConsoleFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case CIUConsoleFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case CIUConsoleFaultFlagID.Axis0:
                {
                    fault = this.Axis0Fault;
                    break;
                }

                case CIUConsoleFaultFlagID.Axis1:
                {
                    fault = this.Axis1Fault;
                    break;
                }

                case CIUConsoleFaultFlagID.Axis2:
                {
                    fault = this.Axis2Fault;
                    break;
                }

                case CIUConsoleFaultFlagID.TakeControlButton:
                {
                    fault = this.TakeControlButtonFault;
                    break;
                }

                case CIUConsoleFaultFlagID.NonVolatileFileSystem:
                {
                    fault = this.NonVolatileFileSystemFault;
                    break;
                }

                case CIUConsoleFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case CIUConsoleFaultFlagID.SourceFunctionality:
                {
                    fault = this.SourceFunctionalityFault;
                    break;
                }

                case CIUConsoleFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case CIUConsoleFaultFlagID.SystemConstraintsExceeded:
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

        private NodeFault CreateAxis0Fault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.Axis0 ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateAxis1Fault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.Axis1 ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateAxis2Fault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.Axis2 ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateTakeControlButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if (_node is HIUConsoleNode)
            {
                var node = _node as HIUConsoleNode;
                faultReasons.Add(new FaultReason<EnumDataValue<ButtonState>>(node.TakeControlButton));

            }

            return new NodeFault( faultReasons );
        }
    }
}
