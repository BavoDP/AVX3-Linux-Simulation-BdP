using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Types.HJTypes;
using HamJet.Models.Support;


namespace HamJet.Models.SystemModels.AVX3
{
    public class SDUConsoleFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SDUConsoleFaults( )
            : base( )
        {
            _node = new SDUConsoleNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }

        public SDUConsoleFaults( SDUConsoleNode node )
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

        [XmlElement( "SDUAPILinkFault" )]
        public NodeFault SDUAPILinkFault { get; set; }

        [XmlElement( "SDUCOMLinkFault" )]
        public NodeFault SDUCOMLinkFault { get; set; }

        [XmlElement( "SoftButton0Fault" )]
        public NodeFault SoftButton0Fault { get; set; }

        [XmlElement( "SoftButton1Fault" )]
        public NodeFault SoftButton1Fault { get; set; }

        [XmlElement( "SoftButton2Fault" )]
        public NodeFault SoftButton2Fault { get; set; }

        [XmlElement( "SoftButton3Fault" )]
        public NodeFault SoftButton3Fault { get; set; }

        [XmlElement( "SoftButton4Fault" )]
        public NodeFault SoftButton4Fault { get; set; }

        [XmlElement( "UpButtonFault" )]
        public NodeFault UpButtonFault { get; set; }

        [XmlElement( "SelectButtonFault" )]
        public NodeFault SelectButtonFault { get; set; }

        [XmlElement( "DownButtonFault" )]
        public NodeFault DownButtonFault { get; set; }

        [XmlElement( "AlarmAckOrSilenceButtonFault" )]
        public NodeFault AlarmAckOrSilenceButtonFault { get; set; }

        [XmlElement( "SourceFunctionalityFault" )]
        public NodeFault SourceFunctionalityFault { get; set; }

        [XmlElement( "DisplayLostFault" )]
        public NodeFault DisplayLostFault { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private SDUConsoleNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32)SDUConsoleFaultFlagID.Number; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Initialise()
        {
            this.PowerInput48VFault = base.CreatePowerInput48VFault();
            this.PowerInternal5VFault = base.CreatePowerInternal5VFault();
            this.PowerInternal5VSFault = base.CreatePowerInternal5VSFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();

            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.CANBusFault = base.CreateCANBusFault();
            this.SDUAPILinkFault = this.CreateSDUAPILinkFault();
            this.SDUCOMLinkFault = this.CreateSDUCOMLinkFault();
            this.SoftButton0Fault = this.CreateSoftButton0Fault();
            this.SoftButton1Fault = this.CreateSoftButton1Fault();
            this.SoftButton2Fault = this.CreateSoftButton2Fault();
            this.SoftButton3Fault = this.CreateSoftButton3Fault();
            this.SoftButton4Fault = this.CreateSoftButton4Fault();
            this.UpButtonFault = this.CreateUpButtonFault();
            this.SelectButtonFault = this.CreateSelectButtonFault();
            this.DownButtonFault = this.CreateDownButtonFault();
            this.AlarmAckOrSilenceButtonFault = this.CreateAlarmAckOrSilenceButtonFault();
            this.SourceFunctionalityFault = base.CreateSourceFunctionalityFault();

            this.DisplayLostFault = base.CreateDefaultFault();
        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (SDUConsoleFaultFlagID)faultFlagId )
            {
                case SDUConsoleFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case SDUConsoleFaultFlagID.PowerInput48V:
                {
                    fault = this.PowerInput48VFault;
                    break;
                }

                case SDUConsoleFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case SDUConsoleFaultFlagID.PowerInternal5VS:
                {
                    fault = this.PowerInternal5VSFault;
                    break;
                }

                case SDUConsoleFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case SDUConsoleFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case SDUConsoleFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case SDUConsoleFaultFlagID.CANBus:
                {
                    fault = this.CANBusFault;
                    break;
                }

                case SDUConsoleFaultFlagID.SDUAPILink:
                {
                    fault = this.SDUAPILinkFault;
                    break;
                }

                case SDUConsoleFaultFlagID.SDUCOMLink:
                {
                    fault = this.SDUCOMLinkFault;
                    break;
                }

                case SDUConsoleFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case SDUConsoleFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case SDUConsoleFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case SDUConsoleFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case SDUConsoleFaultFlagID.SoftButton0:
                {
                    fault = this.SoftButton0Fault;
                    break;
                }

                case SDUConsoleFaultFlagID.SoftButton1:
                {
                    fault = this.SoftButton1Fault;
                    break;
                }

                case SDUConsoleFaultFlagID.SoftButton2:
                {
                    fault = this.SoftButton2Fault;
                    break;
                }

                case SDUConsoleFaultFlagID.SoftButton3:
                {
                    fault = this.SoftButton3Fault;
                    break;
                }

                case SDUConsoleFaultFlagID.SoftButton4:
                {
                    fault = this.SoftButton4Fault;
                    break;
                }

                case SDUConsoleFaultFlagID.UpButton:
                {
                    fault = this.UpButtonFault;
                    break;
                }

                case SDUConsoleFaultFlagID.SelectButton:
                {
                    fault = this.SelectButtonFault;
                    break;
                }

                case SDUConsoleFaultFlagID.DownButton:
                {
                    fault = this.DownButtonFault;
                    break;
                }

                case SDUConsoleFaultFlagID.AlarmAckOrSilenceButton:
                {
                    fault = this.AlarmAckOrSilenceButtonFault;
                    break;
                }

                case SDUConsoleFaultFlagID.NonVolatileFileSystem:
                {
                    fault = this.NonVolatileFileSystemFault;
                    break;
                }

                case SDUConsoleFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case SDUConsoleFaultFlagID.SourceFunctionality:
                {
                    fault = this.SourceFunctionalityFault;
                    break;
                }

                case SDUConsoleFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case SDUConsoleFaultFlagID.SystemConstraintsExceeded:
                {
                    fault = base.SystemConstraintsExceededFault;
                    break;
                }

                case SDUConsoleFaultFlagID.DisplayLost:
                {
                    fault = this.DisplayLostFault;
                    break;
                }

                default:
                {
                    break;
                }
            }

            return fault;
        }

        private NodeFault CreateSDUAPILinkFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInternal5VExternal ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateSDUCOMLinkFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInternal5VExternal ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateSoftButton0Fault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<ButtonState>>(_node.SoftButton0));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateSoftButton1Fault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<ButtonState>>(_node.SoftButton1));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateSoftButton2Fault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<ButtonState>>(_node.SoftButton2));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateSoftButton3Fault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<ButtonState>>(_node.SoftButton3));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateSoftButton4Fault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<ButtonState>>(_node.SoftButton4));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateUpButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<ButtonState>>(_node.UpButton));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateSelectButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<ButtonState>>(_node.SelectButton));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateDownButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<ButtonState>>(_node.DownButton));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateAlarmAckOrSilenceButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<ButtonState>>(_node.AlarmAckOrSilenceButton));

            return new NodeFault( faultReasons );
        }
    }
}
