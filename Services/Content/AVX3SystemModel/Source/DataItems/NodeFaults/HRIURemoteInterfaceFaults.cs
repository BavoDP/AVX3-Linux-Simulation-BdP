using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.System;

namespace HamJet.Models.SystemModels.AVX3
{
    public class HRIURemoteInterfaceFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public HRIURemoteInterfaceFaults()
            : base()
        {
            _node = new HRIURemoteInterfaceNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }

        public HRIURemoteInterfaceFaults( HRIURemoteInterfaceNode node )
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

        [XmlElement( "CANCrossBusFault" )]
        public NodeFault CANCrossBusFault { get; set; }

        [XmlElement( "CANExternalBusFault" )]
        public NodeFault CANHandheldBusRemoteBusFault { get; set; }

        [XmlElement( "Axis0Fault" )]
        public NodeFault Axis0Fault { get; set; }

        [XmlElement( "Axis1Fault" )]
        public NodeFault Axis1Fault { get; set; }

        [XmlElement( "Axis2Fault" )]
        public NodeFault Axis2Fault { get; set; }

        [XmlElement( "TakeControlButtonFault" )]
        public NodeFault TakeControlButtonFault { get; set; }

        [XmlElement( "VirtualAnchorButtonFault" )]
        public NodeFault VirtualAnchorButtonFault { get; set; }

        [XmlElement( "StationKeepingFault" )]
        public NodeFault StationKeepingFault { get; set; }

        [XmlElement( "FailsafeDisconnectedFault" )]
        public NodeFault FailsafeDisconnectedFault { get; set; }

        [XmlElement( "InControlFailsafeDisconnectedFault" )]
        public NodeFault InControlFailsafeDisconnectedFault { get; set; }

        [XmlElement( "RemoteJoystickCommsFault" )]
        public NodeFault RemoteJoystickCommsFault { get; set; }

        [XmlElement( "InControlRemoteJoystickFault" )]
        public NodeFault InControlRemoteJoystickFault { get; set; }

        [XmlElement( "SourceFunctionalityFault" )]
        public NodeFault SourceFunctionalityFault { get; set; }



        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private HRIURemoteInterfaceNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32)HRIURemoteInterfaceFaultFlagID.Number; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void Initialise()
        {
            this.PowerInput48VFault = base.CreatePowerInput48VFault();
            this.PowerInternal5VFault = base.CreatePowerInternal5VFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();

            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.CANCrossBusFault = this.CreateCANCrossBusFault();
            this.CANHandheldBusRemoteBusFault = this.CreateCANHandheldRemoteBusFault();
            this.Axis0Fault = base.CreateDefaultFault();
            this.Axis1Fault = base.CreateDefaultFault();
            this.Axis2Fault = base.CreateDefaultFault();
            this.TakeControlButtonFault = this.CreateTakeControlButtonFault();
            this.VirtualAnchorButtonFault = this.CreateVirtualAnchorButtonFault();
            this.StationKeepingFault = this.CreateStationKeepingButtonFault();
            this.FailsafeDisconnectedFault = base.CreateDefaultFault();
            this.InControlFailsafeDisconnectedFault = base.CreateDefaultFault();
            this.RemoteJoystickCommsFault = base.CreateDefaultFault();
            this.InControlRemoteJoystickFault = base.CreateDefaultFault();
            this.SourceFunctionalityFault = base.CreateSourceFunctionalityFault();

        }

        ///////////////////////////////////////////////////////////////////////
        // Private and Protected Routines
        ///////////////////////////////////////////////////////////////////////
        ///
        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (HRIURemoteInterfaceFaultFlagID)faultFlagId )
            {
                case HRIURemoteInterfaceFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.PowerInput48V:
                {
                    fault = this.PowerInput48VFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.CANCrossBus:
                {
                    fault = this.CANCrossBusFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.CANHandheldRemoteBus:
                {
                    fault = this.CANHandheldBusRemoteBusFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.Axis0:
                {
                    fault = this.Axis0Fault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.Axis1:
                {
                    fault = this.Axis1Fault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.Axis2:
                {
                    fault = this.Axis2Fault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.TakeControlButton:
                {
                    fault = this.TakeControlButtonFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.VirtualAnchorButton:
                {
                    fault = this.VirtualAnchorButtonFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.StationKeepingButton:
                {
                    fault = this.StationKeepingFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.FailsafeDisconnected:
                {
                    fault = this.FailsafeDisconnectedFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.InControlFailsafeDisconnected:
                {
                    fault = this.InControlFailsafeDisconnectedFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.RemoteJoystickComms:
                {
                    fault = this.RemoteJoystickCommsFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.InControlRemoteJoystick:
                {
                    fault = this.InControlRemoteJoystickFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.SourceFunctionality:
                {
                    fault = this.SourceFunctionalityFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case HRIURemoteInterfaceFaultFlagID.SystemConstraintsExceeded:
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

        private NodeFault CreateCANCrossBusFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)Types.AVX3Types.DiagnosticCode.CrossCANTransmitErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)Types.AVX3Types.DiagnosticCode.CrossCANReceiveOverrunCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)Types.AVX3Types.DiagnosticCode.CrossCANDeviceTransmitErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)Types.AVX3Types.DiagnosticCode.CrossCANDeviceReceiveErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)Types.AVX3Types.DiagnosticCode.CrossCANBusOffCount ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateCANHandheldRemoteBusFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)Types.AVX3Types.DiagnosticCode.HandheldRemoteBusFetchedFrames ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)Types.AVX3Types.DiagnosticCode.HandheldRemoteBusSentFrames ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)Types.AVX3Types.DiagnosticCode.HandheldRemoteBusUnfetchedFrames ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)Types.AVX3Types.DiagnosticCode.HandheldRemoteBusUnsentFrames ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)Types.AVX3Types.DiagnosticCode.HandheldRemoteBusSendQueueCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)Types.AVX3Types.DiagnosticCode.HandheldRemoteBusSendQueueMax ) ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateTakeControlButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<EnumDataValue<ButtonState>>( _node.ThreeAxisNodeInputs.TakeControlButton ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateVirtualAnchorButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<EnumDataValue<ButtonState>>( _node.ThreeAxisNodeInputs.VirtualAnchorButton ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateStationKeepingButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<EnumDataValue<ButtonState>>( _node.ThreeAxisNodeInputs.StationKeepingButton ) );

            return new NodeFault( faultReasons );
        }
    }
}
