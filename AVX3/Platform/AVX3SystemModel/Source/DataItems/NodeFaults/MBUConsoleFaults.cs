using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Types.HJTypes;
using HamJet.Models.Support;


namespace HamJet.Models.SystemModels.AVX3
{
    public class MBUConsoleFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public MBUConsoleFaults()
            : base()
        {
            _node = new MBUConsoleNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }
        public MBUConsoleFaults( MBUConsoleNode node )
            : base( node.Diagnostics )
        {
            _node = node;
            this.Initialise();
        }
        private void Initialise()
        {
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();
            this.PowerInput48VFault = base.CreatePowerInput48VFault();
            this.PowerInternal5VFault = base.CreatePowerInternal5VFault();
            this.PowerInternal5VHandleFault = base.CreatePowerInternal5VHandleFault();
            this.PowerInternal5VSensorFault = base.CreatePowerInternal5VSensorFault();
            this.PowerInternal5VBaseFault = base.CreatePowerInternal5VBaseFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();
            this.MBUConsolePeerLinkFault = this.CreateMBUConsolePeerLinkFault();
            this.HandleLEDI2CBusFault = this.CreateHandleLEDI2CBusFault();


            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.CANBusFault = base.CreateCANBusFault();
            this.Axis0Fault = this.CreateAxis0Fault();
            this.Axis1Fault = this.CreateAxis1Fault();
            this.Axis2Fault = this.CreateAxis2Fault();
            this.TakeControlButtonFault = this.CreateTakeControlButtonFault();
            this.VirtualAnchorButtonFault = this.CreateVirtualAnchorButtonFault();
            this.StationKeepingFault = this.CreateStationKeepingButtonFault();
            this.HoldButtonFault = this.CreateHoldButtonFault();
            this.GainMinusButtonFault = this.CreateGainMinusButtonFault();
            this.GainPlusButtonFault = this.CreateGainPlusButtonFault();
            this.SourceFunctionalityFault = base.CreateSourceFunctionalityFault();

        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElementAttribute( "PowerInput48VFault" )]
        public NodeFault PowerInput48VFault { get; set; }

        [XmlElementAttribute( "PowerInternalVFault" )]
        public NodeFault PowerInternal5VFault { get; set; }

        [XmlElementAttribute( "PowerInternal5VHandleFault")]
        public NodeFault PowerInternal5VHandleFault { get; set; }

        [XmlElementAttribute( "PowerInternal5VSensorFault" )]
        public NodeFault PowerInternal5VSensorFault { get; set; }

        [XmlElementAttribute( "PowerInternal5VBaseFault") ]
        public NodeFault PowerInternal5VBaseFault { get; set; }

        [XmlElement( "PowerInternal3V3Fault" )]
        public NodeFault PowerInternal3V3Fault { get; set; }

        [XmlElement( "LeaderCommunicationFault" )]
        public NodeFault LeaderCommunicationFault { get; set; }

        [XmlElement( "CANBusFault" )]
        public NodeFault CANBusFault { get; set; }

        [XmlElementAttribute( "MBUConsolePeerLinkFault") ]
        public NodeFault MBUConsolePeerLinkFault { get; set; }

        [XmlElement( "Axis0Fault" )]
        public NodeFault Axis0Fault { get; set; }

        [XmlElement( "Axis1Fault" )]
        public NodeFault Axis1Fault { get; set; }

        [XmlElement( "Axis2Fault" )]
        public NodeFault Axis2Fault { get; set; }

        [XmlElement("TakeControlButtonFault")]
        public NodeFault TakeControlButtonFault { get; set; }

        [XmlElement("VirtualAnchorButtonFault")]
        public NodeFault VirtualAnchorButtonFault { get; set; }

        [XmlElement("StationKeepingFault")]
        public NodeFault StationKeepingFault { get; set; }

        [XmlElement("HoldButtonFault")]
        public NodeFault HoldButtonFault { get; set; }

        [XmlElement("GainMinusButtonFault")]
        public NodeFault GainMinusButtonFault { get; set; }

        [XmlElement("GainPlusButtonFault")]
        public NodeFault GainPlusButtonFault { get; set; }

        [XmlElementAttribute( "HandleLEDI2CBusFault") ]
        public NodeFault HandleLEDI2CBusFault { get; set; }

        [XmlElement( "SourceFunctionalityFault" )]
        public NodeFault SourceFunctionalityFault { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private MBUConsoleNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32)MBUConsoleFaultFlagID.Number; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (MBUConsoleFaultFlagID)faultFlagId )
            {
                case MBUConsoleFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case MBUConsoleFaultFlagID.PowerInput48V:
                {
                    fault = this.PowerInput48VFault;
                    break;
                }

                case MBUConsoleFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case MBUConsoleFaultFlagID.PowerInternal5VHandle:
                {
                    fault  = this.PowerInternal5VHandleFault;
                    break;
                }

                case MBUConsoleFaultFlagID.PowerInternal5VSensor:
                {
                    fault  = this.PowerInternal5VSensorFault;
                    break;
                }

                case MBUConsoleFaultFlagID.PowerInternal5VBase:
                {
                    fault  = this.PowerInternal5VBaseFault;
                    break;
                }

                case MBUConsoleFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case MBUConsoleFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case MBUConsoleFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case MBUConsoleFaultFlagID.CANBus:
                {
                    fault = this.CANBusFault;
                    break;
                }

                case MBUConsoleFaultFlagID.MBUConsolePeerLink:
                {
                    fault  = this.MBUConsolePeerLinkFault;
                    break;
                }

                case MBUConsoleFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case MBUConsoleFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case MBUConsoleFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case MBUConsoleFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case MBUConsoleFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case MBUConsoleFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case MBUConsoleFaultFlagID.Axis0:
                {
                    fault = this.Axis0Fault;
                    break;
                }

                case MBUConsoleFaultFlagID.Axis1:
                {
                    fault = this.Axis1Fault;
                    break;
                }

                case MBUConsoleFaultFlagID.Axis2:
                {
                    fault = this.Axis2Fault;
                    break;
                }

                case MBUConsoleFaultFlagID.TakeControlButton:
                {
                    fault = this.TakeControlButtonFault;
                    break;
                }

                case MBUConsoleFaultFlagID.VirtualAnchorButton:
                {
                    fault = this.VirtualAnchorButtonFault;
                    break;
                }

                case MBUConsoleFaultFlagID.StationKeepingButton:
                {
                    fault = this.StationKeepingFault;
                    break;
                }

                case MBUConsoleFaultFlagID.HoldButton:
                {
                    fault = this.HoldButtonFault;
                    break;
                }

                case MBUConsoleFaultFlagID.GainMinusButton:
                {
                    fault = this.GainMinusButtonFault;
                    break;
                }

                case MBUConsoleFaultFlagID.GainPlusButton:
                {
                    fault = this.GainPlusButtonFault;
                    break;
                }

                case MBUConsoleFaultFlagID.HandleLEDI2CBus:
                {
                    fault  = this.HandleLEDI2CBusFault;
                    break;
                }

                case MBUConsoleFaultFlagID.SourceFunctionality:
                {
                    fault = this.SourceFunctionalityFault;
                    break;
                }

                case MBUConsoleFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case MBUConsoleFaultFlagID.SystemConstraintsExceeded:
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

        private NodeFault CreateMBUConsolePeerLinkFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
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

            faultReasons.Add(new FaultReason<EnumDataValue<ButtonState>>( _node.ThreeAxisNodeInputs.TakeControlButton ) );

            return new NodeFault(faultReasons);
        }

        private NodeFault CreateVirtualAnchorButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<ButtonState>>( _node.ThreeAxisNodeInputs.VirtualAnchorButton ) );

            return new NodeFault(faultReasons);
        }

        private NodeFault CreateStationKeepingButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<ButtonState>>( _node.ThreeAxisNodeInputs.StationKeepingButton ) );

            return new NodeFault(faultReasons);
        }

        private NodeFault CreateHoldButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<ButtonState>>(_node.HoldButton));

            return new NodeFault(faultReasons);
        }

        private NodeFault CreateGainMinusButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<ButtonState>>(_node.GainDecrementButton));

            return new NodeFault(faultReasons);
        }

        private NodeFault CreateGainPlusButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<ButtonState>>(_node.GainIncrementButton));

            return new NodeFault(faultReasons);
        }

        private NodeFault CreateHandleLEDI2CBusFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault(faultReasons);
        }
    }
}
