using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Diagnostics.System;
using HamJet.Models.Support;
using HamJet.Types.AVX3Types;

using HJTypes = HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public class PCUPropulsionLineFaults : Faults
    {
        private Dictionary<PCUPropulsionLineFaultFlagID, NodeFault> _faults = new Dictionary<PCUPropulsionLineFaultFlagID, NodeFault>();

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PCUPropulsionLineFaults()
            : base()
        {
            _node = new PCUPropulsionLineNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }

        public PCUPropulsionLineFaults( PCUPropulsionLineNode node )
            : base( node.Diagnostics )
        {
            _node = node;
            this.Initialise();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement]
        public NodeFault PowerInputA24VFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerInputA24V );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerInputA24V] = value;
        }

        [XmlElement]
        public NodeFault PowerInputB24VFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerInputB24V );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerInputB24V] = value;
        }

        [XmlElement]
        public NodeFault PowerOutputPropulsionLineBusA24VFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerOutputPropulsionLineBusA24V );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerOutputPropulsionLineBusA24V] = value;
        }

        [XmlElement]
        public NodeFault PowerOutputPropulsionLineBusB24VFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerOutputPropulsionLineBusB24V );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerOutputPropulsionLineBusB24V] = value;
        }

        [XmlElement]
        public NodeFault PowerOutputPropulsionLineBusA48VFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerOutputPropulsionLineBusA48V );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerOutputPropulsionLineBusA48V] = value;
        }

        [XmlElement]
        public NodeFault PowerOutputPropulsionLineBusB48VFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerOutputPropulsionLineBusB48V );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerOutputPropulsionLineBusB48V] = value;
        }

        [XmlElement]
        public NodeFault PowerOutputSystemRingBus24VFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerOutputSystemRingBus24V );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerOutputSystemRingBus24V] = value;
        }

        [XmlElement]
        public NodeFault PowerOutputSystemRingBus48VFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerOutputSystemRingBus48V );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerOutputSystemRingBus48V] = value;
        }

        [XmlElement]
        public NodeFault PowerOutputGearboxExternal24VFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerOutputGearboxExternal24V );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerOutputGearboxExternal24V] = value;
        }

        [XmlElement]
        public NodeFault PowerOutputGearboxInternal24VFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerOutputGearboxInternal24V );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerOutputGearboxInternal24V] = value;
        }

        [XmlElement]
        public NodeFault PowerInternal5VFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerInternal5V );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerInternal5V] = value;
        }

        [XmlElement]
        public NodeFault PowerInternal5VSFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerInternal5VS );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerInternal5VS] = value;
        }

        [XmlElement]
        public NodeFault PowerInternal5VIAFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerInternal5VIA );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerInternal5VIA] = value;
        }

        [XmlElement]
        public NodeFault PowerInternal5VIBFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerInternal5VIB );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerInternal5VIB] = value;
        }

        [XmlElement]
        public NodeFault PowerInternal5VMFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerInternal5VM );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerInternal5VM] = value;
        }

        [XmlElement]
        public NodeFault PowerInternal3V3MFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerInternal3V3M );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerInternal3V3M] = value;
        }

        [XmlElement]
        public NodeFault PowerInternal3V3Fault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerInternal3V3 );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerInternal3V3] = value;
        }

        [XmlElement]
        public NodeFault LeaderCommunicationFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.LeaderCommunication );
            set => _faults[PCUPropulsionLineFaultFlagID.LeaderCommunication] = value;
        }

        [XmlElement]
        public NodeFault PropulsionControllerPeerFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PropulsionControllerPeer );
            set => _faults[PCUPropulsionLineFaultFlagID.PropulsionControllerPeer] = value;
        }

        [XmlElement]
        public NodeFault CANPropulsionBusFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.CANPropulsionBus );
            set => _faults[PCUPropulsionLineFaultFlagID.CANPropulsionBus] = value;
        }

        [XmlElement]
        public NodeFault CANSystemRingBusFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.CANSystemRingBus );
            set => _faults[PCUPropulsionLineFaultFlagID.CANSystemRingBus] = value;
        }

        [XmlElement]
        public NodeFault PCUPropulsionLinePeerLinkFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PCUPropulsionLinePeerLink );
            set => _faults[PCUPropulsionLineFaultFlagID.PCUPropulsionLinePeerLink] = value;
        }

        [XmlElement]
        public NodeFault PCUBackupLinkFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PCUBackupLink );
            set => _faults[PCUPropulsionLineFaultFlagID.PCUBackupLink] = value;
        }

        [XmlElement]
        public NodeFault LCULocalControlLinkFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.LCULocalControlLink );
            set => _faults[PCUPropulsionLineFaultFlagID.LCULocalControlLink] = value;
        }

        [XmlElement]
        public NodeFault SourceRedundancyFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.SourceRedundancy );
            set => _faults[PCUPropulsionLineFaultFlagID.SourceRedundancy] = value;
        }

        [XmlElement]
        public NodeFault SourceFunctionalityFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.SourceFunctionality );
            set => _faults[PCUPropulsionLineFaultFlagID.SourceFunctionality] = value;
        }

        [XmlElement]
        public NodeFault PowerInputAVoltageDeviceFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerInputAVoltageDevice );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerInputAVoltageDevice] = value;
        }

        [XmlElement]
        public NodeFault PowerInputBVoltageDeviceFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerInputBVoltageDevice );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerInputBVoltageDevice] = value;
        }

        [XmlElement]
        public NodeFault SystemRingBusVoltageDeviceFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.SystemRingBusVoltageDevice );
            set => _faults[PCUPropulsionLineFaultFlagID.SystemRingBusVoltageDevice] = value;
        }

        [XmlElement]
        public NodeFault PropulsionLineBusAVoltageDeviceFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PropulsionLineBusAVoltageDevice );
            set => _faults[PCUPropulsionLineFaultFlagID.PropulsionLineBusAVoltageDevice] = value;
        }

        [XmlElement]
        public NodeFault PropulsionLineBusBVoltageDeviceFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PropulsionLineBusBVoltageDevice );
            set => _faults[PCUPropulsionLineFaultFlagID.PropulsionLineBusBVoltageDevice] = value;
        }

        [XmlElement]
        public NodeFault GearboxOutputVoltageDeviceFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.GearboxOutputVoltageDevice );
            set => _faults[PCUPropulsionLineFaultFlagID.GearboxOutputVoltageDevice] = value;
        }

        [XmlElement]
        public NodeFault DriveOutputVoltageDeviceFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.DriveOutputVoltageDevice );
            set => _faults[PCUPropulsionLineFaultFlagID.DriveOutputVoltageDevice] = value;
        }

        [XmlElement]
        public NodeFault NeutralOutputVoltageDeviceFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.NeutralOutputVoltageDevice );
            set => _faults[PCUPropulsionLineFaultFlagID.NeutralOutputVoltageDevice] = value;
        }

        [XmlElement]
        public NodeFault BackflushOutputVoltageDeviceFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.BackflushOutputVoltageDevice );
            set => _faults[PCUPropulsionLineFaultFlagID.BackflushOutputVoltageDevice] = value;
        }

        [XmlElement]
        public NodeFault ExpectedNodeMissingFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.ExpectedNodeMissing );
            set => _faults[PCUPropulsionLineFaultFlagID.ExpectedNodeMissing] = value;
        }

        [XmlElement]
        public NodeFault PropulsionLineLocationFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PropulsionLineLocation );
            set => _faults[PCUPropulsionLineFaultFlagID.PropulsionLineLocation] = value;
        }

        [XmlElement]
        public NodeFault PrimaryThrottleActuatorFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PrimaryThrottleActuator );
            set => _faults[PCUPropulsionLineFaultFlagID.PrimaryThrottleActuator] = value;
        }

        [XmlElement]
        public NodeFault SecondaryThrottleActuatorFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.SecondaryThrottleActuator );
            set => _faults[PCUPropulsionLineFaultFlagID.SecondaryThrottleActuator] = value;
        }

        [XmlElement]
        public NodeFault GearboxActuatorFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.GearboxActuator );
            set => _faults[PCUPropulsionLineFaultFlagID.GearboxActuator] = value;
        }

        [XmlElement]
        public NodeFault UnexpectedUnitSeenFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.UnexpectedUnitSeen );
            set => _faults[PCUPropulsionLineFaultFlagID.UnexpectedUnitSeen] = value;
        }

        [XmlElement]
        public NodeFault ShaftNotRotatingFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.ShaftNotRotating );
            set => _faults[PCUPropulsionLineFaultFlagID.ShaftNotRotating] = value;
        }

        [XmlElement]
        public NodeFault ThrustVectorControlFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.ThrustVectorControl );
            set => _faults[PCUPropulsionLineFaultFlagID.ThrustVectorControl] = value;
        }

        [XmlElement]
        public NodeFault ThrottleControlFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.ThrottleControl );
            set => _faults[PCUPropulsionLineFaultFlagID.ThrottleControl] = value;
        }

        [XmlElement]
        public NodeFault EngineStartInhibitFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.EngineStartInhibit );
            set => _faults[PCUPropulsionLineFaultFlagID.EngineStartInhibit] = value;
        }

        [XmlElement]
        public NodeFault PowerCommonThrottle3V3Fault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerCommonThrottle3V3 );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerCommonThrottle3V3] = value;
        }

        [XmlElement]
        public NodeFault PowerGearboxControl5VFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerGearboxControl5V );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerGearboxControl5V] = value;
        }

        [XmlElement]
        public NodeFault PowerGearboxControl3V3Fault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerGearboxControl3V3 );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerGearboxControl3V3] = value;
        }

        [XmlElement]
        public NodeFault PowerGearboxInputDrive3V8Fault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerGearboxInputDrive3V8 );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerGearboxInputDrive3V8] = value;
        }

        [XmlElement]
        public NodeFault PowerGearboxInputNeutral3V8Fault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerGearboxInputNeutral3V8 );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerGearboxInputNeutral3V8] = value;
        }

        [XmlElement]
        public NodeFault PowerGearboxInputBackflush3V8Fault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerGearboxInputBackflush3V8 );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerGearboxInputBackflush3V8] = value;
        }

        [XmlElement]
        public NodeFault PowerOutputPropulsionLineBusA5VFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerOutputPropulsionLineBusA5V );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerOutputPropulsionLineBusA5V] = value;
        }

        [XmlElement]
        public NodeFault PowerOutputPropulsionLineBusB5VFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerOutputPropulsionLineBusB5V );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerOutputPropulsionLineBusB5V] = value;
        }

        [XmlElement]
        public NodeFault PowerInputA3V8Fault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerInputA3V8 );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerInputA3V8] = value;
        }

        [XmlElement]
        public NodeFault PowerInputB3V8Fault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PowerInputB3V8 );
            set => _faults[PCUPropulsionLineFaultFlagID.PowerInputB3V8] = value;
        }

        [XmlElement]
        public NodeFault PrimaryThrottleBiasFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.PrimaryThrottleBias );
            set => _faults[PCUPropulsionLineFaultFlagID.PrimaryThrottleBias] = value;
        }

        [XmlElement]
        public NodeFault SecondaryThrottleBiasFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.SecondaryThrottleBias );
            set => _faults[PCUPropulsionLineFaultFlagID.SecondaryThrottleBias] = value;
        }

        [XmlElement]
        public NodeFault ParameterKeyFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.ParameterKey );
            set => _faults[PCUPropulsionLineFaultFlagID.ParameterKey] = value;
        }


        [XmlElement]
        public NodeFault GearboxFeedbackFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.GearboxFeedback );
            set => _faults[PCUPropulsionLineFaultFlagID.GearboxFeedback] = value;
        }

        [XmlElement]
        public NodeFault AuxiliaryClutchFeedbackFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.AuxiliaryClutchFeedback );
            set => _faults[PCUPropulsionLineFaultFlagID.AuxiliaryClutchFeedback] = value;
        }

        [XmlElement]
        public NodeFault HighRatioFeedbackFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.HighRatioFeedback );
            set => _faults[PCUPropulsionLineFaultFlagID.HighRatioFeedback] = value;
        }

        [XmlElement]
        public NodeFault ShaftBrakeOutputFault
        {
            get => this.GetFaultFromId( PCUPropulsionLineFaultFlagID.ShaftBrakeOutput );
            set => _faults[PCUPropulsionLineFaultFlagID.ShaftBrakeOutput] = value;
        }


        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private PCUPropulsionLineNode _node;

        protected override UInt32 FaultFlagIdCount => (UInt32)PCUPropulsionLineFaultFlagID.Number;

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override NodeFault GetFaultFromId( UInt32 faultFlagId ) => this.GetFaultFromId( (PCUPropulsionLineFaultFlagID)faultFlagId );

        protected NodeFault GetFaultFromId( PCUPropulsionLineFaultFlagID faultFlagId )
        {
            NodeFault fault = null;
            _faults.TryGetValue( faultFlagId, out fault );
            return fault;
        }

        private void Initialise()
        {
            _faults[PCUPropulsionLineFaultFlagID.UnitMaturity] = base.UnitMaturityFault;
            _faults[PCUPropulsionLineFaultFlagID.PowerInputA24V] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInputA24V ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerInputB24V] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInputB24V ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerOutputPropulsionLineBusA24V] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerOutputPropulsionLineBusA24V ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerOutputPropulsionLineBusB24V] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerOutputPropulsionLineBusB24V ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerOutputPropulsionLineBusA48V] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerOutputPropulsionLineBusA48V ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerOutputPropulsionLineBusB48V] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerOutputPropulsionLineBusB48V ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerOutputSystemRingBus24V] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerOutputSystemRingBus24V ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerOutputSystemRingBus48V] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerOutputSystemRingBus48V ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerOutputGearboxExternal24V] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerOutputGearboxExternal24V ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerOutputGearboxInternal24V] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerOutputGearboxInternal24V ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerInternal5V] = base.CreatePowerInternal5VFault();

            _faults[PCUPropulsionLineFaultFlagID.PowerInternal5VS] = base.CreatePowerInternal5VFault();

            _faults[PCUPropulsionLineFaultFlagID.PowerInternal5VIA] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInternal5VIA ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerInternal5VIB] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInternal5VIB ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerInternal5VM] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInternal5VM ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerInternal3V3M] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInternal3V3M ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerInternal3V3] = base.CreatePowerInternal3V3Fault();

            _faults[PCUPropulsionLineFaultFlagID.PowerMonitorCalibration] = base.PowerMonitorCalibrationFault;

            _faults[PCUPropulsionLineFaultFlagID.LeaderCommunication] = base.CreateLeaderCommunicationFault();

            _faults[PCUPropulsionLineFaultFlagID.PropulsionControllerPeer] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.CANPropulsionBus] = new NodeFault( new Collection<FaultReason>
                {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PropulsionLineCANTransmitErrorCount ) ),
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PropulsionLineCANReceiveOverrunCount ) ),
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PropulsionLineCANDeviceTransmitErrorCount ) ),
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PropulsionLineCANDeviceReceiveErrorCount ) ),
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PropulsionLineCANBusOffCount ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.CANSystemRingBus] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.SystemRingCANTransmitErrorCount ) ),
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.SystemRingCANReceiveOverrunCount ) ),
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.SystemRingCANDeviceTransmitErrorCount ) ),
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.SystemRingCANDeviceReceiveErrorCount ) ),
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.SystemRingCANBusOffCount ) ),
            } );

            _faults[PCUPropulsionLineFaultFlagID.PCUPropulsionLinePeerLink] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PCUBackupLink] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.ApplicationEnvironment] = base.ApplicationEnvironmentFault;
            _faults[PCUPropulsionLineFaultFlagID.LoadedApplication] = base.LoadedApplicationFault;
            _faults[PCUPropulsionLineFaultFlagID.NodeRecordVersion] = base.NodeRecordVersionFault;
            _faults[PCUPropulsionLineFaultFlagID.NodeRecordContent] = base.NodeRecordContentFault;
            _faults[PCUPropulsionLineFaultFlagID.SourceRedundancy] = base.CreateSourceRedundancyFault();
            _faults[PCUPropulsionLineFaultFlagID.SourceFunctionality] = base.CreateSourceFunctionalityFault();

            _faults[PCUPropulsionLineFaultFlagID.PowerInputAVoltageDevice] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerInputBVoltageDevice] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.SystemRingBusVoltageDevice] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PropulsionLineBusAVoltageDevice] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PropulsionLineBusBVoltageDevice] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.GearboxOutputVoltageDevice] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.DriveOutputVoltageDevice] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.NeutralOutputVoltageDevice] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.BackflushOutputVoltageDevice] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.ExpectedNodeMissing] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.MissingExpectedPropulsionLineBusUnitGUID ) ),
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.MissingExpectedLocalBusUnitGUID ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PropulsionLineLocation] = new NodeFault( new Collection<FaultReason>
            {
                // PENDING: The fault doesn't tell us what two units have the same propulsion-line location
                // nor does it tell us what location it is.
                // Need more diagnostic information from the node application.
                new FaultReason<string>( "Duplicate Location" )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PrimaryThrottleActuator] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.SecondaryThrottleActuator] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.InvalidHardwareTable] = base.InvalidHardwareTableFault;

            _faults[PCUPropulsionLineFaultFlagID.GearboxActuator] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.GearboxDriveOutputCurrent ) ),
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.GearboxNeutralOutputCurrent ) ),
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.GearboxBackflushOutputCurrent ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.SystemConstraintsExceeded] = base.SystemConstraintsExceededFault;

            _faults[PCUPropulsionLineFaultFlagID.UnexpectedUnitSeen] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.UnexpectedPropulsionLineBusUnitGUID ) ),
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.UnexpectedLocalBusUnitGUID ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.NonVolatileFileSystem] = base.NonVolatileFileSystemFault;

            _faults[PCUPropulsionLineFaultFlagID.ShaftNotRotating] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<NumericDataValue<HJTypes.RPM, HJTypes.RPM.Values>>( _node.ShaftSpeed )
            } );

            _faults[PCUPropulsionLineFaultFlagID.ThrustVectorControl] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.ThrottleControl] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.EngineStartInhibit] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.LCULocalControlLink] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerCommonThrottle3V3] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerCommonThrottle3V3 ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerGearboxControl5V] = new NodeFault( new Collection<FaultReason>
            {
               new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerGearboxControl5V ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerGearboxControl3V3] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerGearboxControl3V3 ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerGearboxInputDrive3V8] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerGearboxInputDrive3V8 ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerGearboxInputNeutral3V8] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerGearboxInputNeutral3V8 ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerGearboxInputBackflush3V8] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerGearboxInputBackflush3V8 ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerOutputPropulsionLineBusA5V] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerOutputPropulsionLineBusA5V ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerOutputPropulsionLineBusB5V] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerOutputPropulsionLineBusB5V ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerInputA3V8] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInputA3V8 ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PowerInputB3V8] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInputB3V8 ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.PrimaryThrottleBias] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.SecondaryThrottleBias] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.ParameterKey] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.GearboxFeedback] = new NodeFault( new Collection<FaultReason>
            {
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.GearboxFeedback ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.AuxiliaryClutchFeedback] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.HighRatioFeedback] = new NodeFault( new Collection<FaultReason>
            {
                //new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.?? ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.ShaftBrakeOutput] = new NodeFault( new Collection<FaultReason>
            {
                // This fault is only reported if the Shaft-Brake Output is on the drive or Backflush output
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.GearboxDriveOutputCurrent ) ),
                new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.GearboxBackflushOutputCurrent ) )
            } );

            _faults[PCUPropulsionLineFaultFlagID.NonVolatileStorageDevice] = base.NonVolatileStorageDeviceFault;
        }
    }
}
