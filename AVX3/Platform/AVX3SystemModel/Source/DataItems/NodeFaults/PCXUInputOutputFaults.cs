using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Diagnostics.System;


namespace HamJet.Models.SystemModels.AVX3
{
    public class PCXUInputOutputFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PCXUInputOutputFaults( )
            : base( )
        {
            _node = new PCXUInputOutputNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }
        public PCXUInputOutputFaults( PCXUInputOutputNode node )
            : base( node.Diagnostics )
        {
            _node = node;
            this.Initialise();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "SourceFunctionalityFault" )]
        public NodeFault SourceFunctionalityFault { get; set; }

        [XmlElement( "LeaderCommunicationFault" )]
        public NodeFault LeaderCommunicationFault { get; set; }

        [XmlElement( "PowerInput48VFault" )]
        public NodeFault PowerInput48VFault { get; set; }

        [XmlElement( "PowerInternal5VFault" )]
        public NodeFault PowerInternal5VFault { get; set; }

        [XmlElement( "PowerInternal3V3Fault" )]
        public NodeFault PowerInternal3V3Fault { get; set; }

        [XmlElement( "PowerInternal3V3MFault" )]
        public NodeFault PowerInternal3V3MFault { get; set; }

        [XmlElement("PowerAnalogue5VAFault")]
        public NodeFault PowerAnalogue5VAFault { get; set; }

        [XmlElement("PowerAnalogue14V7AFault")]
        public NodeFault PowerAnalogue14V7AFault { get; set; }

        [XmlElement("PowerAnalogueVREFAFault")]
        public NodeFault PowerAnalogueVREFAFault { get; set; }

        [XmlElement( "PowerAnalogue5VBFault" )]
        public NodeFault PowerAnalogue5VBFault { get; set; }

        [XmlElement( "PowerAnalogue14V7BFault" )]
        public NodeFault PowerAnalogue14V7BFault { get; set; }

        [XmlElement( "PowerAnalogueVREFBFault" )]
        public NodeFault PowerAnalogueVREFBFault { get; set; }

        [XmlElement( "CANPropulsionLineBusFault" )]
        public NodeFault CANPropulsionLineBusFault { get; set; }

        [XmlElement( "DigitalOutputDeviceFault" )]
        public NodeFault DigitalOutputDeviceFault { get; set; }

        [XmlElement( "DigitalInputDeviceFault" )]
        public NodeFault DigitalInputDeviceFault { get; set; }

        [XmlElement( "AnalogIOControlAFault" )]
        public NodeFault AnalogIOControlAFault { get; set; }

        [XmlElement( "AnalogDeviceAFault" )]
        public NodeFault AnalogDeviceAFault { get; set; }

        [XmlElement( "AnalogIOControlBFault" )]
        public NodeFault AnalogIOControlBFault { get; set; }

        [XmlElement( "AnalogDeviceBFault" )]
        public NodeFault AnalogDeviceBFault { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private PCXUInputOutputNode _node;

        protected override UInt32 FaultFlagIdCount
        {
            get { return (UInt32)PCXUInputOutputFaultFlagID.Number; }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Initialise()
        {
            this.LeaderCommunicationFault = base.CreateLeaderCommunicationFault();
            this.SourceFunctionalityFault = base.CreateSourceFunctionalityFault();
            this.PowerInput48VFault = base.CreatePowerInput48VFault();
            this.PowerInternal5VFault = base.CreatePowerInternal5VFault();
            this.PowerInternal3V3Fault = base.CreatePowerInternal3V3Fault();
            this.PowerInternal3V3MFault = this.CreatePowerInternal3V3MFault();
            this.PowerAnalogue5VAFault = this.CreatePowerAnalogue5VAFault();
            this.PowerAnalogue14V7AFault = this.CreatePowerAnalogue14V7AFault();
            this.PowerAnalogueVREFAFault = this.CreatePowerAnalogueVREFAFault();
            this.PowerAnalogue5VBFault = this.CreatePowerAnalogue5VBFault();
            this.PowerAnalogue14V7BFault = this.CreatePowerAnalogue14V7BFault();
            this.PowerAnalogueVREFBFault = this.CreatePowerAnalogueVREFBFault();
            this.CANPropulsionLineBusFault = this.CreateCANPropulsionLineBusFault();

            this.DigitalOutputDeviceFault = this.CreateNodeFault();
            this.DigitalInputDeviceFault = this.CreateNodeFault();
            this.AnalogIOControlAFault = this.CreateNodeFault();
            this.AnalogDeviceAFault = this.CreateNodeFault();
            this.AnalogIOControlBFault = this.CreateNodeFault();
            this.AnalogDeviceBFault = this.CreateNodeFault();
        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (PCXUInputOutputFaultFlagID)faultFlagId )
            {
                case PCXUInputOutputFaultFlagID.UnitMaturity:
                {
                    fault = base.UnitMaturityFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.ApplicationEnvironment:
                {
                    fault = base.ApplicationEnvironmentFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.LoadedApplication:
                {
                    fault = base.LoadedApplicationFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.InvalidHardwareTable:
                {
                    fault = base.InvalidHardwareTableFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.NodeRecordVersion:
                {
                    fault = base.NodeRecordVersionFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.NodeRecordContent:
                {
                    fault = base.NodeRecordContentFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.NonVolatileFileSystem:
                {
                    fault = base.NonVolatileFileSystemFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.NonVolatileStorageDevice:
                {
                    fault = base.NonVolatileStorageDeviceFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.SystemConstraintsExceeded:
                {
                    fault = base.SystemConstraintsExceededFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.SourceFunctionality:
                {
                    fault = this.SourceFunctionalityFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.LeaderCommunication:
                {
                    fault = this.LeaderCommunicationFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.PowerInput48V:
                {
                    fault = this.PowerInput48VFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.PowerInternal5V:
                {
                    fault = this.PowerInternal5VFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.PowerInternal3V3:
                {
                    fault = this.PowerInternal3V3Fault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.PowerInternal3V3M:
                {
                    fault = this.PowerInternal3V3MFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.PowerAnalogue5VA:
                {
                    fault = this.PowerAnalogue5VAFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.PowerAnalogue14V7A:
                {
                    fault = this.PowerAnalogue14V7AFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.PowerAnalogueVREFA:
                {
                    fault = this.PowerAnalogueVREFAFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.PowerAnalogue5VB:
                {
                    fault = this.PowerAnalogue5VBFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.PowerAnalogue14V7B:
                {
                    fault = this.PowerAnalogue14V7BFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.PowerAnalogueVREFB:
                {
                    fault = this.PowerAnalogueVREFBFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.PowerMonitorCalibration:
                {
                    fault = base.PowerMonitorCalibrationFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.CANPropulsionLineBus:
                {
                    fault = this.CANPropulsionLineBusFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.DigitalOutputDevice:
                {
                    fault = this.DigitalOutputDeviceFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.DigitalInputDevice:
                {
                    fault = this.DigitalInputDeviceFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.AnalogIOControlA:
                {
                    fault = this.AnalogIOControlAFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.AnalogDeviceA:
                {
                    fault = this.AnalogDeviceAFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.AnalogIOControlB:
                {
                    fault = this.AnalogIOControlBFault;
                    break;
                }
                case PCXUInputOutputFaultFlagID.AnalogDeviceB:
                {
                    fault = this.AnalogDeviceBFault;
                    break;
                }
                default:
                {
                    break;
                }
            }

            return fault;
        }

        protected NodeFault CreatePowerInternal3V3MFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInternal3V3M ) ) );
            }

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreatePowerAnalogue5VAFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerAnalogue5VA ) ) );
            }

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreatePowerAnalogue14V7AFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerAnalogue14V7A ) ) );
            }

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreatePowerAnalogueVREFAFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerAnalogueVREFA ) ) );
            }

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreatePowerAnalogue5VBFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerAnalogue5VB ) ) );
            }

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreatePowerAnalogue14V7BFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerAnalogue14V7B ) ) );
            }

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreatePowerAnalogueVREFBFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerAnalogueVREFB ) ) );
            }

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateCANPropulsionLineBusFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PropulsionLineCANTransmitErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PropulsionLineCANReceiveOverrunCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PropulsionLineCANDeviceTransmitErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PropulsionLineCANDeviceReceiveErrorCount)));
            faultReasons.Add(new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.PropulsionLineCANBusOffCount)));

            return new NodeFault( faultReasons );
        }
    }
}
