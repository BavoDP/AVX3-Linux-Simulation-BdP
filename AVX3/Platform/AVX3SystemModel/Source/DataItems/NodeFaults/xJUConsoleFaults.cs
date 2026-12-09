using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.System;

namespace HamJet.Models.SystemModels.AVX3
{
    public class xJUConsoleFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////

        // Parameterless constructor is needed for xml serialisation.
        public xJUConsoleFaults()
            : base()
        {
            _node = new MJUConsoleNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }

        public xJUConsoleFaults( DiscoveredNode node )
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

        [XmlElement( "FailsafeDisconnectedFault" )]
        public NodeFault FailsafeDisconnectedFault { get; set; }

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

        [XmlElement( "StationKeepingButtonFault" )]
        public NodeFault StationKeepingButtonFault { get; set; }

        [XmlElement( "SourceFunctionalityFault" )]
        public NodeFault SourceFunctionalityFault { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private DiscoveredNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32)xJUConsoleFaultFlagID.Number; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        public void Initialise()
        {
            this.PowerInput48VFault = base.CreatePowerInput48VFault();
            this.PowerInternal5VFault = base.CreatePowerInternal5VFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();

            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.CANCrossBusFault = this.CreateCANCrossBusFault();
            this.TakeControlButtonFault = this.CreateTakeControlButtonFault();
            this.Axis0Fault = base.CreateDefaultFault();
            this.Axis1Fault = base.CreateDefaultFault();
            this.Axis2Fault = base.CreateDefaultFault();
            this.VirtualAnchorButtonFault = this.CreateVirtualAnchorButtonFault();
            this.StationKeepingButtonFault = this.CreateStationKeepingButtonFault();
            this.FailsafeDisconnectedFault = base.CreateDefaultFault();
            this.SourceFunctionalityFault = base.CreateSourceFunctionalityFault();

        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (xJUConsoleFaultFlagID)faultFlagId )
            {
                case xJUConsoleFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case xJUConsoleFaultFlagID.PowerInput48V:
                {
                    fault = this.PowerInput48VFault;
                    break;
                }

                case xJUConsoleFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case xJUConsoleFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case xJUConsoleFaultFlagID.PowerMonitorCalibration:
                {
                    fault = this.PowerMonitorCalibrationFault;
                    break;
                }

                case xJUConsoleFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case xJUConsoleFaultFlagID.CANCrossBus:
                {
                    fault = this.CANCrossBusFault;
                    break;
                }

                case xJUConsoleFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case xJUConsoleFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case xJUConsoleFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case xJUConsoleFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case xJUConsoleFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case xJUConsoleFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case xJUConsoleFaultFlagID.TakeControlButton:
                {
                    fault = this.TakeControlButtonFault;
                    break;
                }

                case xJUConsoleFaultFlagID.FailsafeDisconnected:
                {
                    fault = this.FailsafeDisconnectedFault;
                    break;
                }

                case xJUConsoleFaultFlagID.Axis0:
                {
                    fault = this.Axis0Fault;
                    break;
                }

                case xJUConsoleFaultFlagID.Axis1:
                {
                    fault = this.Axis1Fault;
                    break;
                }

                case xJUConsoleFaultFlagID.Axis2:
                {
                    fault = this.Axis2Fault;
                    break;
                }

                case xJUConsoleFaultFlagID.VirtualAnchorButton:
                {
                    fault = this.VirtualAnchorButtonFault;
                    break;
                }

                case xJUConsoleFaultFlagID.StationKeepingButton:
                {
                    fault = this.StationKeepingButtonFault;
                    break;
                }

                case xJUConsoleFaultFlagID.SourceFunctionality:
                {
                    fault = this.SourceFunctionalityFault;
                    break;
                }

                case xJUConsoleFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case xJUConsoleFaultFlagID.SystemConstraintsExceeded:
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

        private NodeFault CreateTakeControlButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _node is MJUConsoleNode mjuNode )
            {
                faultReasons.Add( new FaultReason<EnumDataValue<ButtonState>>( mjuNode.ThreeAxisNodeInputs.TakeControlButton ) );
            }
            else if ( _node is SMJUConsoleNode smjuNode )
            {
                faultReasons.Add( new FaultReason<EnumDataValue<ButtonState>>( smjuNode.ThreeAxisNodeInputs.TakeControlButton ) );
            }
            else if ( _node is SJUConsoleNode sjuNode )
            {
                faultReasons.Add( new FaultReason<EnumDataValue<ButtonState>>( sjuNode.TakeControlButton ) );
            }
            else
            {
                // The HRJU's TakeControlButton fault should be exposed by the HRIU
            }

            return new NodeFault( faultReasons );
        }


        private NodeFault CreateVirtualAnchorButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _node is MJUConsoleNode mjuNode )
            {
                faultReasons.Add( new FaultReason<EnumDataValue<ButtonState>>( mjuNode.ThreeAxisNodeInputs.VirtualAnchorButton ) );
            }
            else if ( _node is SMJUConsoleNode smjuNode )
            {
                faultReasons.Add( new FaultReason<EnumDataValue<ButtonState>>( smjuNode.ThreeAxisNodeInputs.VirtualAnchorButton ) );
            }
            else
            {
                // The SJU does not have Advanced Control Inputs
                // The HRJU's VirtualAnchorButton should be exposed by the HRIU
            }

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateStationKeepingButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _node is MJUConsoleNode mjuNode )
            {
                faultReasons.Add( new FaultReason<EnumDataValue<ButtonState>>( mjuNode.ThreeAxisNodeInputs.StationKeepingButton ) );
            }
            else if ( _node is SMJUConsoleNode smjuNode )
            {
                faultReasons.Add( new FaultReason<EnumDataValue<ButtonState>>( smjuNode.ThreeAxisNodeInputs.StationKeepingButton ) );
            }
            else
            {
                // The SJU does not have Advanced Control Inputs
                // The HRJU's StationKeepingButton should be exposed by the HRIU
            }

            return new NodeFault( faultReasons );
        }
    }
}
