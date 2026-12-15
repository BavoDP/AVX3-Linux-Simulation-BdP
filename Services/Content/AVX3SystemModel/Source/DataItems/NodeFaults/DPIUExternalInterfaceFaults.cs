using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Diagnostics.System;


namespace HamJet.Models.SystemModels.AVX3
{
    public class DPIUExternalInterfaceFaults : Faults
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DPIUExternalInterfaceFaults()
            : base()
        {
            _node = new DPIUExternalInterfaceNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }
        public DPIUExternalInterfaceFaults( DPIUExternalInterfaceNode node )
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

        [XmlElement( "PowerAnalogue5VAFault" )]
        public NodeFault PowerAnalogue5VAFault { get; set; }

        [XmlElement( "PowerAnalogue14V7AFault" )]
        public NodeFault PowerAnalogue14V7AFault { get; set; }

        [XmlElement( "PowerAnalogueVREFAFault" )]
        public NodeFault PowerAnalogueVREFAFault { get; set; }

        [XmlElement( "PowerAnalogue5VBFault" )]
        public NodeFault PowerAnalogue5VBFault { get; set; }

        [XmlElement( "PowerAnalogue14V7BFault" )]
        public NodeFault PowerAnalogue14V7BFault { get; set; }

        [XmlElement( "PowerAnalogueVREFBFault" )]
        public NodeFault PowerAnalogueVREFBFault { get; set; }

        [XmlElement( "CANPropulsionLineBusFault" )]
        public NodeFault CANPropulsionLineBusFault { get; set; }


        [XmlElement( "AnalogIOControlAFault" )]
        public NodeFault AnalogIOControlAFault { get; set; }

        [XmlElement( "AnalogDeviceAFault" )]
        public NodeFault AnalogDeviceAFault { get; set; }

        [XmlElement( "AnalogIOControlBFault" )]
        public NodeFault AnalogIOControlBFault { get; set; }

        [XmlElement( "AnalogDeviceBFault" )]
        public NodeFault AnalogDeviceBFault { get; set; }

        [XmlElement( "DigitalOutputDeviceFault" )]
        public NodeFault DigitalOutputDeviceFault { get; set; }

        [XmlElement( "DigitalInputDeviceFault" )]
        public NodeFault DigitalInputDeviceFault { get; set; }

        [XmlElement( "AzimuthDemandInputFault" )]
        public NodeFault AzimuthDemandInputFault { get; set; }

        [XmlElement( "MagnitudeDemandInputFault" )]
        public NodeFault MagnitudeDemandInputFault { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private DPIUExternalInterfaceNode _node;

        protected override UInt32 FaultFlagIdCount => (UInt32)DPIUExternalInterfaceFaultFlagID.Number;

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
            this.PowerAnalogue5VAFault = this.CreateNodeFault( DiagnosticCode.PowerAnalogue5VA );
            this.PowerAnalogue14V7AFault = this.CreateNodeFault( DiagnosticCode.PowerAnalogue14V7A );
            this.PowerAnalogueVREFAFault = this.CreateNodeFault( DiagnosticCode.PowerAnalogueVREFA );
            this.PowerAnalogue5VBFault = this.CreateNodeFault( DiagnosticCode.PowerAnalogue5VB );
            this.PowerAnalogue14V7BFault = this.CreateNodeFault( DiagnosticCode.PowerAnalogue14V7B );
            this.PowerAnalogueVREFBFault = this.CreateNodeFault( DiagnosticCode.PowerAnalogueVREFB );
            this.CANPropulsionLineBusFault = this.CreateCANPropulsionLineBusFault();

            this.AnalogIOControlAFault = this.CreateNodeFault();
            this.AnalogDeviceAFault = this.CreateNodeFault();
            this.AnalogIOControlBFault = this.CreateNodeFault();
            this.AnalogDeviceBFault = this.CreateNodeFault();
            this.DigitalOutputDeviceFault = this.CreateNodeFault();
            this.DigitalInputDeviceFault = this.CreateNodeFault();
            this.AzimuthDemandInputFault = this.CreateNodeFault();
            this.MagnitudeDemandInputFault = this.CreateNodeFault();
        }

        protected override NodeFault GetFaultFromId( UInt32 faultFlagId )
        {
            NodeFault fault = null;

            switch ( (DPIUExternalInterfaceFaultFlagID)faultFlagId )
            {
                case DPIUExternalInterfaceFaultFlagID.UnitMaturity:
                    {
                        fault = base.UnitMaturityFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.ApplicationEnvironment:
                    {
                        fault = base.ApplicationEnvironmentFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.LoadedApplication:
                    {
                        fault = base.LoadedApplicationFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.InvalidHardwareTable:
                    {
                        fault = base.InvalidHardwareTableFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.NodeRecordVersion:
                    {
                        fault = base.NodeRecordVersionFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.NodeRecordContent:
                    {
                        fault = base.NodeRecordContentFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.NonVolatileFileSystem:
                    {
                        fault = base.NonVolatileFileSystemFault;
                        break;
                    }

                case DPIUExternalInterfaceFaultFlagID.NonVolatileStorageDevice:
                    {
                        fault = base.NonVolatileStorageDeviceFault;
                        break;
                    }

                case DPIUExternalInterfaceFaultFlagID.SystemConstraintsExceeded:
                    {
                        fault = base.SystemConstraintsExceededFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.SourceFunctionality:
                    {
                        fault = this.SourceFunctionalityFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.LeaderCommunication:
                    {
                        fault = this.LeaderCommunicationFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.PowerInput48V:
                    {
                        fault = this.PowerInput48VFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.PowerInternal5V:
                    {
                        fault = this.PowerInternal5VFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.PowerInternal3V3:
                    {
                        fault = this.PowerInternal3V3Fault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.PowerInternal3V3M:
                    {
                        fault = this.PowerInternal3V3MFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.PowerMonitorCalibration:
                    {
                        fault = base.PowerMonitorCalibrationFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.PowerAnalogue5VA:
                    {
                        fault = this.PowerAnalogue5VAFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.PowerAnalogue14V7A:
                    {
                        fault = this.PowerAnalogue14V7AFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.PowerAnalogueVREFA:
                    {
                        fault = this.PowerAnalogueVREFAFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.PowerAnalogue5VB:
                    {
                        fault = this.PowerAnalogue5VBFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.PowerAnalogue14V7B:
                    {
                        fault = this.PowerAnalogue14V7BFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.PowerAnalogueVREFB:
                    {
                        fault = this.PowerAnalogueVREFBFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.CANPropulsionLineBus:
                    {
                        fault = this.CANPropulsionLineBusFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.AnalogIOControlA:
                    {
                        fault = this.AnalogIOControlAFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.AnalogDeviceA:
                    {
                        fault = this.AnalogDeviceAFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.AnalogIOControlB:
                    {
                        fault = this.AnalogIOControlBFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.AnalogDeviceB:
                    {
                        fault = this.AnalogDeviceBFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.DigitalOutputDevice:
                    {
                        fault = this.DigitalOutputDeviceFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.DigitalInputDevice:
                    {
                        fault = this.DigitalInputDeviceFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.AzimuthDemandInput:
                    {
                        fault = this.AzimuthDemandInputFault;
                        break;
                    }
                case DPIUExternalInterfaceFaultFlagID.MagnitudeDemandInput:
                    {
                        fault = this.MagnitudeDemandInputFault;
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

        private NodeFault CreateCANPropulsionLineBusFault()
        {
            var faultReasons = new Collection<FaultReason>();

            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PropulsionLineCANTransmitErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PropulsionLineCANReceiveOverrunCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PropulsionLineCANDeviceTransmitErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PropulsionLineCANDeviceReceiveErrorCount ) ) );
            faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PropulsionLineCANBusOffCount ) ) );

            return new NodeFault( faultReasons );
        }
    }
}
