using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Diagnostics.System;
using HamJet.Models.Support;

using HJTypes = HamJet.Types.HJTypes;


namespace HamJet.Models.SystemModels.AVX3
{
    public class BIUConsoleFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public BIUConsoleFaults()
            : base()
        {
            _node = new BIUConsoleNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }
        public BIUConsoleFaults( BIUConsoleNode node )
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

        [XmlElement( "PowerInternal5VExternalFault" )]
        public NodeFault PowerInternal5VExternalFault { get; set; }

        [XmlElement( "PowerInternal3V3Fault" )]
        public NodeFault PowerInternal3V3Fault { get; set; }

        [XmlElement( "LeaderCommunicationFault" )]
        public NodeFault LeaderCommunicationFault { get; set; }

        [XmlElement( "CANBackupBusFault" )]
        public NodeFault CANBackupBusFault { get; set; }

        [XmlElement( "OnOffButtonFault" )]
        public NodeFault OnOffButtonFault { get; set; }

        [XmlElement( "RPMPlusButtonFault" )]
        public NodeFault RPMPlusButtonFault { get; set; }

        [XmlElement( "RPMMinusButtonFault" )]
        public NodeFault RPMMinusButtonFault { get; set; }

        [XmlElement( "GearboxButtonFault" )]
        public NodeFault GearboxButtonFault { get; set; }

        [XmlElement( "SteeringPlusButtonFault" )]
        public NodeFault SteeringPlusButtonFault { get; set; }

        [XmlElement( "SteeringMinusButtonFault" )]
        public NodeFault SteeringMinusButtonFault { get; set; }

        [XmlElement( "ReversePlusButtonFault" )]
        public NodeFault ReversePlusButtonFault { get; set; }

        [XmlElement( "ReverseMinusButtonFault" )]
        public NodeFault ReverseMinusButtonFault { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private BIUConsoleNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32) BIUConsoleFaultFlagID.Number; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Initialise()
        {
            this.PowerInput48VFault = base.CreatePowerInput48VFault();
            this.PowerInternal5VFault = base.CreatePowerInternal5VFault();
            this.PowerInternal5VExternalFault = this.CreatePowerInternal5VExternalFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();

            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.CANBackupBusFault = this.CreateCANBackupBusFault();
            this.OnOffButtonFault = this.CreateOnOffButtonFault();
            this.RPMPlusButtonFault = this.CreateRPMPlusButtonFault();
            this.RPMMinusButtonFault = this.CreateRPMMinusButtonFault();
            this.GearboxButtonFault = this.CreateGearboxButtonFault();
            this.SteeringPlusButtonFault = this.CreateSteeringPlusButtonFault();
            this.SteeringMinusButtonFault = this.CreateSteeringMinusButtonFault();
            this.ReversePlusButtonFault = this.CreateReversePlusButtonFault();
            this.ReverseMinusButtonFault = this.CreateReverseMinusButtonFault();

        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( ( BIUConsoleFaultFlagID)faultFlagId )
            {
                case BIUConsoleFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case BIUConsoleFaultFlagID.PowerInput48V:
                {
                    fault = this.PowerInput48VFault;
                    break;
                }

                case BIUConsoleFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case BIUConsoleFaultFlagID.PowerInternal5VExternal:
                {
                    fault = this.PowerInternal5VExternalFault;
                    break;
                }

                case BIUConsoleFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case BIUConsoleFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case BIUConsoleFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case BIUConsoleFaultFlagID.CANBackupBus:
                {
                    fault = this.CANBackupBusFault;
                    break;
                }

                case BIUConsoleFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case BIUConsoleFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case BIUConsoleFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case BIUConsoleFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case BIUConsoleFaultFlagID.OnOffButton:
                {
                    fault = this.OnOffButtonFault;
                    break;
                }

                case BIUConsoleFaultFlagID.RPMPlusButton:
                {
                    fault = this.RPMPlusButtonFault;
                    break;
                }

                case BIUConsoleFaultFlagID.RPMMinusButton:
                {
                    fault = this.RPMMinusButtonFault;
                    break;
                }

                case BIUConsoleFaultFlagID.GearboxButton:
                {
                    fault = this.GearboxButtonFault;
                    break;
                }

                case BIUConsoleFaultFlagID.SteeringPlusButton:
                {
                    fault = this.SteeringPlusButtonFault;
                    break;
                }

                case BIUConsoleFaultFlagID.SteeringMinusButton:
                {
                    fault = this.SteeringMinusButtonFault;
                    break;
                }

                case BIUConsoleFaultFlagID.ReversePlusButton:
                {
                    fault = this.ReversePlusButtonFault;
                    break;
                }

                case BIUConsoleFaultFlagID.ReverseMinusButton:
                {
                    fault = this.ReverseMinusButtonFault;
                    break;
                }

                case BIUConsoleFaultFlagID.NonVolatileFileSystem:
                {
                    fault = this.NonVolatileFileSystemFault;
                    break;
                }

                case BIUConsoleFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case BIUConsoleFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case BIUConsoleFaultFlagID.SystemConstraintsExceeded:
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

        private NodeFault CreatePowerInternal5VExternalFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16) DiagnosticCode.PowerExternal5V)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateCANBackupBusFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16) DiagnosticCode.BackupCANTransmitErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16) DiagnosticCode.BackupCANReceiveOverrunCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16) DiagnosticCode.BackupCANDeviceTransmitErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16) DiagnosticCode.BackupCANDeviceReceiveErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16) DiagnosticCode.BackupCANBusOffCount)));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateOnOffButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<HJTypes.ButtonState>>(_node.OnOffButton));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateRPMPlusButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<HJTypes.ButtonState>>(_node.RPMIncrementButton));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateRPMMinusButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<HJTypes.ButtonState>>(_node.RPMDecrementButton));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateGearboxButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<HJTypes.ButtonState>>(_node.GearboxButton));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateSteeringPlusButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<HJTypes.ButtonState>>(_node.SteeringIncrementButton));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateSteeringMinusButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<HJTypes.ButtonState>>(_node.SteeringDecrementButton));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateReversePlusButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<HJTypes.ButtonState>>(_node.ReverseIncrementButton));

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateReverseMinusButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<EnumDataValue<HJTypes.ButtonState>>(_node.ReverseDecrementButton));

            return new NodeFault( faultReasons );
        }
    }
}
