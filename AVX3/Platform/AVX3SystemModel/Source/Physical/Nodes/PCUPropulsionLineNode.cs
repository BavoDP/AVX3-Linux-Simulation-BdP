using System;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Types.HJTypes;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Models.SystemModels.AVX3.Diagnostics;
using HamJet.Models.Support;
using HamJet.Data.Utilities;

namespace HamJet.Models.SystemModels.AVX3
{
    public class PCUPropulsionLineNode : DualNetworkNode
    {
        public event EventHandler<NodeSourcesUpdatedArgs> PropulsionLineOutputReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> PropulsionControlFeedbackReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> PropulsionVectorControlFeedbackReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> PropulsionIndicationFeedbackReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> PropulsionLineStatusReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> ThrottleControllerDetailsReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> DirectPropulsionControlInputStatusHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> DirectPropulsionControlOutputStatusHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PCUPropulsionLineNode()
            : base()
        {
            // Sources
            this.Location = new EnumDataValue<PropulsionLineLocation>( PropulsionLineLocation.Unknown );
            this.Mode = new EnumDataValue<PropulsionLineMode>( PropulsionLineMode.Unknown );
            this.PowerMode = new EnumDataValue<PropulsionLinePowerMode>( PropulsionLinePowerMode.Invalid );
            // NOTE: Steering/Reverse and Linear Steering/Reverse are NOT interchangeable - they represent different things.
            // Only ONE of them will be supported by the system we connect to...
            this.SteeringOutput = new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>( PercentageBipolar.Values.NotFitted );
            this.ReverseOutput = new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>( PercentageBipolar.Values.NotFitted );
            this.LinearSteeringOutput = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( PercentageUnipolar.Values.NotFitted );
            this.LinearReverseOutput = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( PercentageUnipolar.Values.NotFitted );
            this.ThrottleOutput = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>();
            this.GearboxOutput = new EnumDataValue<GearboxState>( GearboxState.Unknown );
            this.ShaftEngagementOutput = new EnumDataValue<GearboxState>( GearboxState.Unknown );
            this.SteeringFeedback = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();
            this.ReverseFeedback = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();
            this.ThrottleFeedback = new NumericDataValue<Signal, Signal.Values>();
            this.XFeedback = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();
            this.YFeedback = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();
            this.GearboxFeedback = new EnumDataValue<GearboxState>( GearboxState.Unknown );
            this.ShaftEngagementFeedback = new EnumDataValue<GearboxState>( GearboxState.Unknown );
            this.GearShiftInhibited = new BooleanDataValue();
            this.ShaftSpeed = new NumericDataValue<RPM, RPM.Values>();
            this.LastOutputTime = new NumericDataValue<ValidatedUInt32, ValidatedUInt32.Values>();
            this.JetSetupInProgress = false;
            this.ElectricMachineModeOutput = new EnumDataValue<ElectricMachineMode>( ElectricMachineMode.Unknown );
            this.ElectricMachineRPMOutput = new NumericDataValue<RPMBipolar, RPMBipolar.Values>();
            this.ElectricMachinePowerOutput = new NumericDataValue<PowerUltraHighBipolar, PowerUltraHighBipolar.Values>();
            this.ElectricMachineTorqueOutput = new NumericDataValue<TorqueBipolar, TorqueBipolar.Values>();
            this.PropulsionLineRPMFeedback = new NumericDataValue<RPM, RPM.Values>();
            this.ThrottleControllerTotalContribution = new NumericDataValue<RPMBipolarCoarse, RPMBipolarCoarse.Values>();
            this.EngineRPMDemand = new NumericDataValue<RPMUnipolarCoarse, RPMUnipolarCoarse.Values>();
            this.ThrottleControllerError = new NumericDataValue<RPMBipolarCoarse, RPMBipolarCoarse.Values>();
            this.ThrottleControllerProportionalTerm = new NumericDataValue<RPMBipolarCoarse, RPMBipolarCoarse.Values>();
            this.ThrottleControllerIntegralTerm = new NumericDataValue<RPMBipolarCoarse, RPMBipolarCoarse.Values>();

            this.DPIEnableInput = new EnumDataValue<Discrete>[3] { new EnumDataValue<Discrete>(), new EnumDataValue<Discrete>(), new EnumDataValue<Discrete>() };
            this.DPIAzimuthDemand = new NumericDataValue<AngleDegreesBipolarShortisher, AngleDegreesBipolarShortisher.Values>[3]
                                    {
                                        new NumericDataValue<AngleDegreesBipolarShortisher, AngleDegreesBipolarShortisher.Values>(),
                                        new NumericDataValue<AngleDegreesBipolarShortisher, AngleDegreesBipolarShortisher.Values>(),
                                        new NumericDataValue<AngleDegreesBipolarShortisher, AngleDegreesBipolarShortisher.Values>()
                                    };
            this.DPIMagnitudeDemand = new NumericDataValue<PercentageShortFine, PercentageShortFine.Values>[3]
                                      {
                                          new NumericDataValue<PercentageShortFine, PercentageShortFine.Values>(),
                                          new NumericDataValue<PercentageShortFine, PercentageShortFine.Values>(),
                                          new NumericDataValue<PercentageShortFine, PercentageShortFine.Values>()
                                      };
            this.DPIAvailableOutput = new EnumDataValue<Discrete>[3] { new EnumDataValue<Discrete>(), new EnumDataValue<Discrete>(), new EnumDataValue<Discrete>() };
            this.DPIReadyOutput = new EnumDataValue<Discrete>[3] { new EnumDataValue<Discrete>(), new EnumDataValue<Discrete>(), new EnumDataValue<Discrete>() };
            this.DPIAllowedOutput = new EnumDataValue<Discrete>[3] { new EnumDataValue<Discrete>(), new EnumDataValue<Discrete>(), new EnumDataValue<Discrete>() };
            this.DPIAzimuthFeedback = new NumericDataValue<AngleDegreesBipolarShortisher, AngleDegreesBipolarShortisher.Values>();
            this.DPIMagnitudeFeedback = new NumericDataValue<PercentageShortFine, PercentageShortFine.Values>();

            // Diagnostics
            this.Diagnostics = new PCUPropulsionLineDiagnostics();

            // Faults
            base.Faults = new PCUPropulsionLineFaults( this );

            // Measurements
            this.StoredThrottleResponse = new ThrottleResponseMeasurements( this, (uint)PGNumber.PGNEngineSetupThrottleResponseMeasurements, ThrottleSurface.Primary );
            this.ThrottleMeasurements = new PropulsionLineThrottleMeasurements( this, (uint)PGNumber.PGNPropulsionLineThrottleMeasurements );
            this.StoredThrottleControllerCoefficients = new ThrottleControllerMeasurements( this, (uint)PGNumber.PGNEngineSetupThrottleControllerCoefficients );
            this.SteeringAxisSetupMeasurements = new PropulsionLineAxisMeasurements( this, (uint)PGNumber.PGNPropulsionLineSetupAxisMeasurements, JetAxis.Steering );
            this.ReverseAxisSetupMeasurements = new PropulsionLineAxisMeasurements( this, (uint)PGNumber.PGNPropulsionLineSetupAxisMeasurements, JetAxis.Reverse );

            this.Measurements.Add( this.StoredThrottleResponse );
            this.Measurements.Add( this.ThrottleMeasurements );
            this.Measurements.Add( this.StoredThrottleControllerCoefficients );
            this.Measurements.Add( this.SteeringAxisSetupMeasurements );
            this.Measurements.Add( this.ReverseAxisSetupMeasurements );

            // Calculated Thrust Envelope
            this.JetThrustEnvelope = new JetThrustEnvelope( this, (uint)PGNumber.PGNJetThrustEnvelope );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        // Stored measurement values
        [XmlElement( "StoredJetShaftSpeedMeasurementValues" )]
        public ThrottleResponseMeasurements StoredThrottleResponse { get; set; }

        [XmlElement( "ThrottleMeasurements" )]
        public PropulsionLineThrottleMeasurements ThrottleMeasurements { get; set; }

        [XmlElement( "StoredThrottleControllerCoefficients" )]
        public ThrottleControllerMeasurements StoredThrottleControllerCoefficients { get; set; }

        [XmlElement( "SteeringAxisSetupMeasurements" )]
        public PropulsionLineAxisMeasurements SteeringAxisSetupMeasurements { get; set; }

        [XmlElement( "ReverseAxisSetupMeasurements" )]
        public PropulsionLineAxisMeasurements ReverseAxisSetupMeasurements { get; set; }

        [XmlElement( "JetThrustEnvelope" )]
        public JetThrustEnvelope JetThrustEnvelope { get; set; }

        // Sources
        [XmlIgnore()]
        public EnumDataValue<PropulsionLineLocation> Location { get; set; }

        [XmlIgnore()]
        public EnumDataValue<PropulsionLineMode> Mode { get; set; }

        [XmlIgnore()]
        public EnumDataValue<PropulsionLinePowerMode> PowerMode { get; set; }

        [XmlIgnore()]
        public NumericDataValue<PercentageBipolar, PercentageBipolar.Values> SteeringOutput { get; set; }

        [XmlIgnore()]
        public NumericDataValue<PercentageBipolar, PercentageBipolar.Values> ReverseOutput { get; set; }

        [XmlIgnore()]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> LinearSteeringOutput { get; set; }

        [XmlIgnore()]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> LinearReverseOutput { get; set; }

        [XmlIgnore()]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values> ThrottleOutput { get; set; }

        [XmlIgnore()]
        public EnumDataValue<GearboxState> GearboxOutput { get; set; }

        [XmlIgnore()]
        public EnumDataValue<GearboxState> ShaftEngagementOutput { get; set; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> SteeringFeedback { get; set; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> ReverseFeedback { get; set; }

        [XmlIgnore()]
        public NumericDataValue<Signal, Signal.Values> ThrottleFeedback { get; set; }

        [XmlIgnore()]
        public EnumDataValue<GearboxState> GearboxFeedback { get; set; }

        [XmlIgnore()]
        public EnumDataValue<GearboxState> ShaftEngagementFeedback { get; set; }

        [XmlIgnore()]
        public BooleanDataValue GearShiftInhibited { get; set; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> XFeedback { get; set; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> YFeedback { get; set; }

        [XmlIgnore()]
        public NumericDataValue<RPM, RPM.Values> ShaftSpeed { get; set; }

        [XmlIgnore()]
        public NumericDataValue<ValidatedUInt32, ValidatedUInt32.Values> LastOutputTime { get; set; }

        [XmlIgnore()]
        public bool JetSetupInProgress { get; set; }

        [XmlIgnore()]
        public EnumDataValue<ElectricMachineMode> ElectricMachineModeOutput { get; set; }

        [XmlIgnore()]
        public NumericDataValue<RPMBipolar, RPMBipolar.Values> ElectricMachineRPMOutput { get; set; }

        [XmlIgnore()]
        public NumericDataValue<PowerUltraHighBipolar, PowerUltraHighBipolar.Values> ElectricMachinePowerOutput { get; set; }

        [XmlIgnore()]
        public NumericDataValue<TorqueBipolar, TorqueBipolar.Values> ElectricMachineTorqueOutput { get; set; }

        [XmlIgnore()]
        public NumericDataValue<RPM, RPM.Values> PropulsionLineRPMFeedback { get; set; }

        [XmlIgnore()]
        public NumericDataValue<RPMBipolarCoarse, RPMBipolarCoarse.Values> ThrottleControllerTotalContribution { get; set; }

        [XmlIgnore()]
        public NumericDataValue<RPMUnipolarCoarse, RPMUnipolarCoarse.Values> EngineRPMDemand { get; set; }

        [XmlIgnore()]
        public NumericDataValue<RPMBipolarCoarse, RPMBipolarCoarse.Values> ThrottleControllerError { get; set; }

        [XmlIgnore()]
        public NumericDataValue<RPMBipolarCoarse, RPMBipolarCoarse.Values> ThrottleControllerProportionalTerm { get; set; }

        [XmlIgnore()]
        public NumericDataValue<RPMBipolarCoarse, RPMBipolarCoarse.Values> ThrottleControllerIntegralTerm { get; set; }

        // The following values are operational DirectPropulsionControlInterface (DPI) info which has been summerised by the PCU into the
        // DirectPropulsionControlInputStatus and DirectPropulsionControlOutputStatus PGs
        // In Stopped/Setup, you'll probably want the values derived from the DirectPropulsionControlSetup PG (see DPIUExternalInterfaceNode)
        [XmlIgnore()]
        public EnumDataValue<Discrete>[] DPIEnableInput { get; set; }

        [XmlIgnore()]
        public NumericDataValue<AngleDegreesBipolarShortisher, AngleDegreesBipolarShortisher.Values>[] DPIAzimuthDemand { get; set; }

        [XmlIgnore()]
        public NumericDataValue<PercentageShortFine, PercentageShortFine.Values>[] DPIMagnitudeDemand { get; set; }


        [XmlIgnore()]
        public EnumDataValue<Discrete>[] DPIAvailableOutput { get; set; }

        [XmlIgnore()]
        public EnumDataValue<Discrete>[] DPIReadyOutput { get; set; }

        [XmlIgnore()]
        public EnumDataValue<Discrete>[] DPIAllowedOutput { get; set; }

        [XmlIgnore()]
        public NumericDataValue<AngleDegreesBipolarShortisher, AngleDegreesBipolarShortisher.Values> DPIAzimuthFeedback { get; set; }

        [XmlIgnore()]
        public NumericDataValue<PercentageShortFine, PercentageShortFine.Values> DPIMagnitudeFeedback { get; set; }

        // Properties

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void LinkToDataItems()
        {
            base.LinkToDataItems();

            // Measurements
            this.StoredThrottleResponse.Parent = this;
            this.ThrottleMeasurements.Parent = this;
            this.SteeringAxisSetupMeasurements.Parent = this;
            this.ReverseAxisSetupMeasurements.Parent = this;
            this.StoredThrottleControllerCoefficients.Parent = this;

            // Active Parameters
            this.JetThrustEnvelope.Parent = this;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override void ProcessMonitoredPG( NodeAddress sourceAddress, IParameterGroup parameterGroup )
        {
            switch ( parameterGroup )
            {
                case DEPRECATEDPropulsionLineOutput deprecatedPropulsionLineOutput:
                    // PENDING: NCF: Getting location from the PropulsionLineOutput is only of any use from a
                    //               previously bound and operational system, but until the system is bound
                    //               there is no way of identifying the propulsion-line location in AVX3
                    this.Location.AssignRetrievedValue( deprecatedPropulsionLineOutput.Location );
                    this.SteeringOutput.AssignRetrievedValue( deprecatedPropulsionLineOutput.Steering );
                    this.ReverseOutput.AssignRetrievedValue( deprecatedPropulsionLineOutput.Reverse );
                    this.ThrottleOutput.AssignRetrievedValue( deprecatedPropulsionLineOutput.Throttle );
                    this.GearboxOutput.AssignRetrievedValue( deprecatedPropulsionLineOutput.Gearbox );
                    this.ShaftEngagementOutput.AssignRetrievedValue( GearboxState.NotFitted );
                    this.LastOutputTime.BaseValue = deprecatedPropulsionLineOutput.TimeStamp;

                    this.PropulsionLineOutputReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
                    break;

                case DEPRECATEDLinearPropulsionLineOutput deprecatedLinearPropulsionLineOutput:
                    this.LinearSteeringOutput.AssignRetrievedValue( deprecatedLinearPropulsionLineOutput.Steering );
                    this.LinearReverseOutput.AssignRetrievedValue( deprecatedLinearPropulsionLineOutput.Reverse );
                    this.ThrottleOutput.AssignRetrievedValue( deprecatedLinearPropulsionLineOutput.Throttle );
                    this.GearboxOutput.AssignRetrievedValue( deprecatedLinearPropulsionLineOutput.PhysicalGearbox );
                    this.ShaftEngagementOutput.AssignRetrievedValue( deprecatedLinearPropulsionLineOutput.ShaftEngagement );
                    this.LastOutputTime.BaseValue = deprecatedLinearPropulsionLineOutput.TimeStamp;

                    this.PropulsionLineOutputReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
                    break;

                case LinearPropulsionLineOutput linearPropulsionLineOutput:
                    this.LinearSteeringOutput.AssignRetrievedValue( linearPropulsionLineOutput.Steering );
                    this.LinearReverseOutput.AssignRetrievedValue( linearPropulsionLineOutput.Reverse );
                    this.ThrottleOutput.AssignRetrievedValue( linearPropulsionLineOutput.Throttle );
                    this.LastOutputTime.BaseValue = linearPropulsionLineOutput.TimeStamp;

                    this.PropulsionLineOutputReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
                    break;

                case PowertrainOutput powertrainOutput:
                    this.GearboxOutput.AssignRetrievedValue( powertrainOutput.PhysicalGearbox );
                    this.ShaftEngagementOutput.AssignRetrievedValue( powertrainOutput.ShaftEngagement );
                    break;

                case DEPRECATEDPropulsionControlFeedback deprecatedPropulsionControlFeedback:
                    this.SteeringFeedback.AssignRetrievedValue( deprecatedPropulsionControlFeedback.Steering );
                    this.ReverseFeedback.AssignRetrievedValue( deprecatedPropulsionControlFeedback.Reverse );
                    this.ThrottleFeedback.AssignRetrievedValue( deprecatedPropulsionControlFeedback.Throttle );
                    this.GearboxFeedback.AssignRetrievedValue( deprecatedPropulsionControlFeedback.Gearbox );
                    this.ShaftEngagementFeedback.AssignRetrievedValue( GearboxState.NotFitted );
                    this.GearShiftInhibited.AssignRetrievedValue( deprecatedPropulsionControlFeedback.GearShiftInhibited );

                    this.PropulsionControlFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
                    break;

                case PropulsionControlFeedback propulsionControlFeedback:
                    // We can convert straight from PercentageBipolar to SignalBipolar as the former has a smaller range
                    this.SteeringFeedback.AssignRetrievedValue( new SignalBipolar( propulsionControlFeedback.Steering.Value ) );
                    this.ReverseFeedback.AssignRetrievedValue( new SignalBipolar( propulsionControlFeedback.Reverse.Value ) );
                    this.ThrottleFeedback.AssignRetrievedValue( propulsionControlFeedback.Throttle );
                    this.GearboxFeedback.AssignRetrievedValue( propulsionControlFeedback.PhysicalGearbox );
                    this.ShaftEngagementFeedback.AssignRetrievedValue( propulsionControlFeedback.ShaftEngagement );
                    this.GearShiftInhibited.AssignRetrievedValue( propulsionControlFeedback.GearShiftInhibited );

                    this.PropulsionControlFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
                    break;

                case DEPRECATEDPropulsionVectorControlFeedback deprecatedPropulsionVectorControlFeedback:
                    this.XFeedback.AssignRetrievedValue( deprecatedPropulsionVectorControlFeedback.X );
                    this.YFeedback.AssignRetrievedValue( deprecatedPropulsionVectorControlFeedback.Y );
                    this.GearboxFeedback.AssignRetrievedValue( deprecatedPropulsionVectorControlFeedback.Gearbox );
                    this.ShaftEngagementFeedback.AssignRetrievedValue( GearboxState.NotFitted );
                    this.GearShiftInhibited.AssignRetrievedValue( deprecatedPropulsionVectorControlFeedback.GearShiftInhibited );

                    this.PropulsionVectorControlFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
                    break;

                case PropulsionVectorControlFeedback propulsionVectorControlFeedback:
                    this.XFeedback.AssignRetrievedValue( propulsionVectorControlFeedback.X );
                    this.YFeedback.AssignRetrievedValue( propulsionVectorControlFeedback.Y );
                    this.GearboxFeedback.AssignRetrievedValue( propulsionVectorControlFeedback.PhysicalGearbox );
                    this.GearShiftInhibited.AssignRetrievedValue( propulsionVectorControlFeedback.GearShiftInhibited );
                    this.ShaftEngagementFeedback.AssignRetrievedValue( propulsionVectorControlFeedback.ShaftEngagement );

                    this.PropulsionVectorControlFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
                    break;

                case DEPRECATEDPropulsionIndicationFeedback deprecatedPropulsionIndicationFeedback:
                    this.ShaftSpeed.AssignRetrievedValue( deprecatedPropulsionIndicationFeedback.ShaftSpeed );

                    this.PropulsionIndicationFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
                    break;
                case PropulsionIndicationFeedback propulsionIndicationFeedback:
                    this.ShaftSpeed.AssignRetrievedValue( propulsionIndicationFeedback.JetShaftSpeed );
                    this.PropulsionLineRPMFeedback.AssignRetrievedValue( propulsionIndicationFeedback.PropulsionLineRPM );

                    this.PropulsionIndicationFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
                    break;

                case PropulsionLineStatus propulsionLineStatus:
                    this.JetSetupInProgress = propulsionLineStatus.JetSetupInProgress;
                    this.SignalPropertyChanged( nameof( this.JetSetupInProgress ) );

                    this.Mode.AssignRetrievedValue( propulsionLineStatus.Mode );
                    this.PowerMode.AssignRetrievedValue( propulsionLineStatus.PowerMode );

                    // Older versions of the protocol didn't include this field, so it
                    // will be unpacked as 0x7 = "Unknown". In these versions of
                    // the protocol we use the field from DEPRECATEDPropulsionLineOutput
                    // instead, so only update on valid values here to avoid overwriting that
                    // The Propulsion-Line status message is only sent when the node is Operational
                    // so the node should never send Location Unknown anyway.
                    if ( propulsionLineStatus.Location != PropulsionLineLocation.Unknown )
                    {
                        this.Location.AssignRetrievedValue( propulsionLineStatus.Location );
                    }

                    this.PropulsionLineStatusReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
                    break;

                case ElectricMachineOutput electricMachineOutput:
                    this.ElectricMachineModeOutput.AssignRetrievedValue( electricMachineOutput.Mode );
                    this.ElectricMachineRPMOutput.AssignRetrievedValue( electricMachineOutput.RPM );
                    this.ElectricMachinePowerOutput.AssignRetrievedValue( electricMachineOutput.Power );
                    this.ElectricMachineTorqueOutput.AssignRetrievedValue( electricMachineOutput.Torque );
                    break;

                case PROVISIONALThrottleControllerDetails throttleControllerDetails:
                    this.ThrottleControllerTotalContribution.AssignRetrievedValue( throttleControllerDetails.TotalContribution );
                    this.EngineRPMDemand.AssignRetrievedValue( throttleControllerDetails.Demand );
                    this.ThrottleControllerError.AssignRetrievedValue( throttleControllerDetails.Error );
                    this.ThrottleControllerProportionalTerm.AssignRetrievedValue( throttleControllerDetails.ProportionalTerm );
                    this.ThrottleControllerIntegralTerm.AssignRetrievedValue( throttleControllerDetails.IntegralTerm );

                    this.ThrottleControllerDetailsReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
                    break;

                case DirectPropulsionControlInputStatus directPropulsionControlInputStatus:
                    foreach ( var (enable, index) in directPropulsionControlInputStatus.EnableInput.WithIndex() )
                    {
                        this.DPIEnableInput[index].AssignRetrievedValue( enable );
                    }
                    foreach ( var (demand, index) in directPropulsionControlInputStatus.AzimuthDemand.WithIndex() )
                    {
                        this.DPIAzimuthDemand[index].AssignRetrievedValue( demand );
                    }
                    foreach ( var (demand, index) in directPropulsionControlInputStatus.MagnitudeDemand.WithIndex() )
                    {
                        this.DPIMagnitudeDemand[index].AssignRetrievedValue( demand );
                    }

                    this.DirectPropulsionControlInputStatusHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
                    break;

                case DirectPropulsionControlOutputStatus directPropulsionControlOutputStatus:
                    foreach ( var (demand, index) in directPropulsionControlOutputStatus.AvailableOutput.WithIndex() )
                    {
                        this.DPIAvailableOutput[index].AssignRetrievedValue( demand );
                    }
                    foreach ( var (demand, index) in directPropulsionControlOutputStatus.ReadyOutput.WithIndex() )
                    {
                        this.DPIReadyOutput[index].AssignRetrievedValue( demand );
                    }
                    foreach ( var (demand, index) in directPropulsionControlOutputStatus.AllowedOutput.WithIndex() )
                    {
                        this.DPIAllowedOutput[index].AssignRetrievedValue( demand );
                    }
                    this.DPIAzimuthFeedback.AssignRetrievedValue( directPropulsionControlOutputStatus.AzimuthFeedback );
                    this.DPIMagnitudeFeedback.AssignRetrievedValue( directPropulsionControlOutputStatus.MagnitudeFeedback );

                    this.DirectPropulsionControlOutputStatusHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
                    break;

                default:
                    base.ProcessMonitoredPG( sourceAddress, parameterGroup );
                    break;
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
    }
}
