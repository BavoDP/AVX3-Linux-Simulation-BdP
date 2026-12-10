using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.System;

namespace HamJet.Models.SystemModels.AVX3
{
    public class FFCUConsoleFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////

        // Parameterless constructor is needed for xml serialisation.
        public FFCUConsoleFaults()
            : base()
        {
            _node = new FFCUConsoleNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }

        public FFCUConsoleFaults( DiscoveredNode node )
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

        [XmlElement( "SourceFunctionalityFault" )]
        public NodeFault SourceFunctionalityFault { get; set; }

        [XmlElement( "LeaderCommunicationFault" )]
        public NodeFault LeaderCommunicationFault { get; set; }

        [XmlElement( "CANCrossBusFault" )]
        public NodeFault CANCrossBusFault { get; set; }

        [XmlElement( "Axis0Fault" )]
        public NodeFault Axis0Fault { get; set; }

        [XmlElement( "ActivateButtonFault" )]
        public NodeFault ActivateButtonFault { get; set; }

        [XmlElement( "IdleThrottleFault" )]
        public NodeFault IdleThrottleFault { get; set; }



        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private DiscoveredNode _node;

        protected override UInt32 FaultFlagIdCount => (UInt32)FFCUConsoleFaultFlagID.Number;

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        public void Initialise()
        {
            this.PowerInput48VFault = base.CreatePowerInput48VFault();
            this.PowerInternal5VFault = base.CreatePowerInternal5VFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();

            this.SourceFunctionalityFault = base.CreateSourceFunctionalityFault();
            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.CANCrossBusFault = this.CreateCANCrossBusFault();
            this.Axis0Fault = base.CreateDefaultFault();
            this.ActivateButtonFault = this.CreateActivateButtonFault();
            this.IdleThrottleFault = this.CreateIdleButtonFault();
        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (FFCUConsoleFaultFlagID)faultFlagId )
            {
                case FFCUConsoleFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }

                case FFCUConsoleFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }

                case FFCUConsoleFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }

                case FFCUConsoleFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }

                case FFCUConsoleFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }

                case FFCUConsoleFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }

                case FFCUConsoleFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }

                case FFCUConsoleFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }

                case FFCUConsoleFaultFlagID.SystemConstraintsExceeded:
                {
                    fault = base.SystemConstraintsExceededFault;
                    break;
                }

                case FFCUConsoleFaultFlagID.SourceFunctionality:
                {
                    fault = this.SourceFunctionalityFault;
                    break;
                }

                case FFCUConsoleFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }

                case FFCUConsoleFaultFlagID.PowerInput48V:
                {
                    fault = this.PowerInput48VFault;
                    break;
                }

                case FFCUConsoleFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }

                case FFCUConsoleFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }

                case FFCUConsoleFaultFlagID.PowerMonitorCalibration:
                {
                    fault = base.PowerMonitorCalibrationFault;
                    break;
                }

                case FFCUConsoleFaultFlagID.CANCrossBus:
                {
                    fault = this.CANCrossBusFault;
                    break;
                }

                case FFCUConsoleFaultFlagID.Axis0:
                {
                    fault = this.Axis0Fault;
                    break;
                }

                case FFCUConsoleFaultFlagID.ActivateButton:
                {
                    fault = this.ActivateButtonFault;
                    break;
                }

                case FFCUConsoleFaultFlagID.IdleThrottleButton:
                {
                    fault = this.IdleThrottleFault;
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

        private NodeFault CreateActivateButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _node is FFCUConsoleNode consoleNode )
            {
                faultReasons.Add( new FaultReason<EnumDataValue<ButtonState>>( consoleNode.JETfighterActivateButton ) );
            }

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateIdleButtonFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _node is FFCUConsoleNode consoleNode )
            {
                faultReasons.Add( new FaultReason<EnumDataValue<ButtonState>>( consoleNode.JETfighterIdleButton ) );
            }

            return new NodeFault( faultReasons );
        }

    }
}
