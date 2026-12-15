using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;
using System.Linq;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Models.Support;
using HamJet.Models.SystemModels.AVX3.Diagnostics;
using HamJet.Types.HJTypes;
using HamJet.Diagnostics.App;

using AVX3Types = HamJet.Types.AVX3Types;
using HJTypes = HamJet.Types.HJTypes;
using HamJet.Types.AVX3Types;

namespace HamJet.Models.SystemModels.AVX3
{

    public class CCUControlNode : DualNetworkNode
    {
        private VesselIdentity _vesselIdentity;


        ////////////////////////////////////////////////////////////////////////
        // Events
        ////////////////////////////////////////////////////////////////////////

        public event EventHandler<PropulsionLineIndexedNodeSourcesUpdatedArgs> PropulsionLineLocationUpdatedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> JetFeedbackReceivedHandler;
        public event EventHandler<JetAxisUpdatedArgs> JetSetupReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> PropulsionControlFeedbackReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> PropulsionVectorControlFeedbackReceivedHandler;
        public event EventHandler<PropulsionLineIndexedNodeSourcesUpdatedArgs> RemotePropulsionVectorDemandReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> VesselVectorFeedbackReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> ControlSyncReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> ThrustScalingFactorUpdatedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> PropulsionLineOutputReceivedHandler;
        public event EventHandler<PropulsionLineIndexedNodeSourcesUpdatedArgs> RemotePropulsionDemandReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> PropulsionIndicationFeedbackReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> PropulsionLineStatusReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> BowThrusterDemandReceived;
        public event EventHandler<NodeSourcesUpdatedArgs> ThrottleControllerDetailsReceivedHandler;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public CCUControlNode()
            : base()
        {
            this.InitialiseProperties();
        }

        private void InitialiseProperties()
        {
            this.LayoutIdentifier = 0;

            this.VesselIdentity = new VesselIdentity( this, (uint)PGNumber.PGNVesselIdentity );

            this.ActiveParameterKey = new IntegerDataValue();
            this.RegistrationStatus = new EnumDataValue<AVX3Types.RegistrationStatus>( AVX3Types.RegistrationStatus.Unknown );

            this.SystemContext = new EnumDataValue<AVX3Types.SystemContext>();

            // Diagnostics
            this.Diagnostics = new CCUControlDiagnostics();

            // Sources
            this.Location = new EnumDataValue<PropulsionLineLocation>( HJTypes.PropulsionLineLocation.Unknown );

            this.PowerMode = new EnumDataValue<PropulsionLinePowerMode>( PropulsionLinePowerMode.Invalid );
            // NOTE: Steering/Reverse and Linear Steering/Reverse are NOT interchangeable - they represent different things.
            // Only ONE of them will be supported by the system we connect to...
            this.Steering = new NumericDataValue<SignalBipolar, SignalBipolar.Values>( SignalBipolar.Values.NotFitted );
            this.Reverse = new NumericDataValue<SignalBipolar, SignalBipolar.Values>( SignalBipolar.Values.NotFitted );
            this.LinearSteering = new NumericDataValue<Signal, Signal.Values>( Signal.Values.NotFitted );
            this.LinearReverse = new NumericDataValue<Signal, Signal.Values>( Signal.Values.NotFitted );
            this.ShaftSpeed = new NumericDataValue<RPM, RPM.Values>();
            this.PropulsionIndicationShaftSpeed = new NumericDataValue<RPM, RPM.Values>();
            this.InControl = false;
            // NOTE: Steering/Reverse and Linear Steering/Reverse are NOT interchangeable - they represent different things.
            // Only ONE of them will be supported by the system we connect to...
            this.SteeringOutput = new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>( PercentageBipolar.Values.NotFitted );
            this.ReverseOutput = new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>( PercentageBipolar.Values.NotFitted );
            this.LinearSteeringOutput = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( PercentageUnipolar.Values.NotFitted );
            this.LinearReverseOutput = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>( PercentageUnipolar.Values.NotFitted );
            this.ThrottleOutput = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>();
            this.GearboxOutput = new EnumDataValue<GearboxState>();
            this.LastOutputTime = new NumericDataValue<ValidatedUInt32, ValidatedUInt32.Values>();

            this.RemoteVectorDemands = new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>[][]
            {
                // For each of the entries below index 0 is X and index 1 is Y
                new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>[]
                {
                    new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>(),
                    new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>()
                },
                new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>[]
                {
                    new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>(),
                    new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>()
                },
                new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>[]
                {
                    new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>(),
                    new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>()
                },
                new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>[]
                {
                    new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>(),
                    new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>()
                },
                new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>[]
                {
                    new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>(),
                    new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>()
                },
                new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>[]
                {
                    new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>(),
                    new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>()
                }
            };

            this.SteeringDemands = new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>[]
            {
                new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>(),
                new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>(),
                new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>(),
                new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>(),
                new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>(),
                new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>()
            };
            this.ReverseDemands = new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>[]
            {
                new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>(),
                new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>(),
                new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>(),
                new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>(),
                new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>(),
                new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>()
            };
            this.ThrottleDemands = new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>[]
            {
                new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>(),
                new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>(),
                new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>(),
                new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>(),
                new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>(),
                new NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>()
            };

            this.InControlSetType = new EnumDataValue<ControlSetType>();
            this.ControlMode = new EnumDataValue<ControlMode>();
            this.ControlAction = new EnumDataValue<ControlAction>();
            this.ControlMethod = new EnumDataValue<ControlMethod>();
            this.AutopilotInControl = new BooleanDataValue();
            this.ControlSyncCount = new UnsignedIntegerDataValue();

            this.VesselVectorFeedbackSurge = new NumericDataValue<SignalBipolarLongish, SignalBipolarLongish.Values>();
            this.VesselVectorFeedbackSway = new NumericDataValue<SignalBipolarLongish, SignalBipolarLongish.Values>();
            this.VesselVectorFeedbackYaw = new NumericDataValue<SignalBipolarLongish, SignalBipolarLongish.Values>();

            this.PropulsionLineRPMFeedback = new NumericDataValue<RPM, RPM.Values>();
            this.ThrottleControllerTotalContribution = new NumericDataValue<RPMBipolarCoarse, RPMBipolarCoarse.Values>();
            this.EngineRPMDemand = new NumericDataValue<RPMUnipolarCoarse, RPMUnipolarCoarse.Values>();
            this.ThrottleControllerError = new NumericDataValue<RPMBipolarCoarse, RPMBipolarCoarse.Values>();
            this.ThrottleControllerProportionalTerm = new NumericDataValue<RPMBipolarCoarse, RPMBipolarCoarse.Values>();
            this.ThrottleControllerIntegralTerm = new NumericDataValue<RPMBipolarCoarse, RPMBipolarCoarse.Values>();

            // Faults
            base.Faults = new CCUControlFaults( this );

            // Measurements
            this.SteeringAxisSetupMeasurements = new PropulsionLineAxisMeasurements( this, (uint)PGNumber.PGNPropulsionLineSetupAxisMeasurements, JetAxis.Steering );
            this.ReverseAxisSetupMeasurements = new PropulsionLineAxisMeasurements( this, (uint)PGNumber.PGNPropulsionLineSetupAxisMeasurements, JetAxis.Reverse );
            this.SteeringAxisMeasurements = new AxisMeasurements( this, (uint)PGNumber.PGNJetSetupAxisMeasurements, JetAxis.Steering );
            this.ReverseAxisMeasurements = new AxisMeasurements( this, (uint)PGNumber.PGNJetSetupAxisMeasurements, JetAxis.Reverse );
            this.StoredThrottleResponse = new ThrottleResponseMeasurements( this, (uint)PGNumber.PGNEngineSetupThrottleResponseMeasurements, ThrottleSurface.Primary );
            this.ThreeAxisControlSwayMeasurements = new ThreeAxisControlSwayMeasurements( this, (uint)PGNumber.PGNThreeAxisControlSwayMeasurements );
            this.ThreeAxisControlThrottleMeasurements = new ThreeAxisControlThrottleMeasurements( this, (uint)PGNumber.PGNThreeAxisControlThrottleMeasurements );
            this.VesselThrottleMeasurements = new VesselThrottleMeasurements( this, (uint)PGNumber.PGNVesselThrottleMeasurements );
            this.StoredJetThrustEnvelopes = new Collection<JetThrustEnvelope>();

            this.Measurements.Add( this.StoredThrottleResponse );
            this.Measurements.Add( this.SteeringAxisSetupMeasurements );
            this.Measurements.Add( this.ReverseAxisSetupMeasurements );
            this.Measurements.Add( this.SteeringAxisMeasurements );
            this.Measurements.Add( this.ReverseAxisMeasurements );
            this.Measurements.Add( this.ThreeAxisControlSwayMeasurements );
            this.Measurements.Add( this.ThreeAxisControlThrottleMeasurements );
            this.Measurements.Add( this.VesselThrottleMeasurements );

            // Calculated Jet Thrust Envelope
            this.JetThrustEnvelope = new JetThrustEnvelope( this, (uint)PGNumber.PGNJetThrustEnvelope );
            // Calculated Vessel Thrust Envelopes
            this.VesselThrustEnvelopes = new Collection<VesselThrustAllocationEnvelope>();

            // Parameters
            this.SteeringAxisControllerPositionParameters = new JetAxisControllerPositionParameters( this,
                                                                                                    (uint)PGNumber.PGNJetAxisControllerPositionParameters,
                                                                                                    JetAxis.Steering );
            this.ReverseAxisControllerPositionParameters = new JetAxisControllerPositionParameters( this,
                                                                                                    (uint)PGNumber.PGNJetAxisControllerPositionParameters,
                                                                                                    JetAxis.Reverse );

            this.SteeringFeedback = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();
            this.ReverseFeedback = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();
            this.ThrottleFeedback = new NumericDataValue<Signal, Signal.Values>();
            this.XFeedback = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();
            this.YFeedback = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();
            this.GearboxFeedback = new EnumDataValue<GearboxState>( GearboxState.Unknown );
            this.ShaftEngagementFeedback = new EnumDataValue<GearboxState>( GearboxState.Unknown );

            this.ThrustScalingFactor = new NumericDataValue<UnityScalar, UnityScalar.Values>( UnityScalar.Values.NotFitted );

            this.UnitSystemContext = new UnitSystemContext( this, (uint)PGNumber.PGNUnitContext );
            this.UnitSystemContext.RetrievalSucceededHandler += this.HandlePropulsionLineLocationUpdated;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        [XmlElement( "VesselIdentity" )]
        public VesselIdentity VesselIdentity
        {
            get => _vesselIdentity;
            set
            {
                Record.Detail( "Setting Vessel Identity", "CCUControlNode" );
                _vesselIdentity = value;
            }
        }

        [XmlElement( "LayoutIdentifier" )]
        public uint LayoutIdentifier { get; set; }

        [XmlIgnore()]
        public IntegerDataValue ActiveParameterKey { get; set; }

        [XmlElement( "RegistrationStatus" )]
        public EnumDataValue<AVX3Types.RegistrationStatus> RegistrationStatus { get; set; }

        // Assigned By UnitSystemContext
        [XmlElement( "PropulsionLineLocation" )]
        public EnumDataValue<HJTypes.PropulsionLineLocation> PropulsionLineLocation => this.UnitSystemContext.PropulsionLineLocation;

        [XmlElement( "SystemContext" )]
        public EnumDataValue<AVX3Types.SystemContext> SystemContext { get; set; }

        [XmlIgnore()]
        public EnumDataValue<HJTypes.ControlSetType> InControlSetType { get; private set; }

        [XmlIgnore()]
        public EnumDataValue<HJTypes.ControlMode> ControlMode { get; private set; }

        [XmlIgnore()]
        public EnumDataValue<HJTypes.ControlAction> ControlAction { get; private set; }

        [XmlIgnore()]
        public EnumDataValue<HJTypes.ControlMethod> ControlMethod { get; private set; }

        [XmlIgnore()]
        public BooleanDataValue AutopilotInControl { get; private set; }

        [XmlIgnore()]
        public UnsignedIntegerDataValue ControlSyncCount { get; private set; }


        // Sources

        // Note: The CCU Retrieves its set PropulsionLineLocation during Discovery
        //       This Location effectively exists to match code to the JCU
        [XmlIgnore()]
        public EnumDataValue<PropulsionLineLocation> Location { get; set; }

        [XmlIgnore()]
        public EnumDataValue<PropulsionLinePowerMode> PowerMode { get; set; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> Steering { get; set; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> Reverse { get; set; }

        [XmlIgnore()]
        public NumericDataValue<Signal, Signal.Values> LinearSteering { get; set; }

        [XmlIgnore()]
        public NumericDataValue<Signal, Signal.Values> LinearReverse { get; set; }

        // SHOULD come from JetFeedback - This matches the JCU model for JCUControlNode.ShaftSpeed
        [XmlIgnore()]
        public NumericDataValue<RPM, RPM.Values> ShaftSpeed { get; set; }

        // SHOULD come from Propulsion Indication Feedback - this matches the PCU model for PCUPropulsionLineNode.ShaftSpeed
        [XmlIgnore()]
        public NumericDataValue<RPM, RPM.Values> PropulsionIndicationShaftSpeed { get; set; }

        [XmlIgnore()]
        public bool InControl { get; set; }

        [XmlIgnore()]
        public NumericDataValue<PercentageBipolar, PercentageBipolar.Values>[][] RemoteVectorDemands { get; set; }


        [XmlIgnore()]
        public NumericDataValue<SignalBipolarLongish, SignalBipolarLongish.Values> VesselVectorFeedbackSurge { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolarLongish, SignalBipolarLongish.Values> VesselVectorFeedbackSway { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolarLongish, SignalBipolarLongish.Values> VesselVectorFeedbackYaw { get; private set; }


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
        public NumericDataValue<ValidatedUInt32, ValidatedUInt32.Values> LastOutputTime { get; set; }

        [XmlIgnore()]
        public EnumDataValue<GearboxState> GearboxOutput { get; set; }


        [XmlIgnore()]
        public NumericDataValue<PercentageBipolar, PercentageBipolar.Values>[] SteeringDemands { get; set; }

        [XmlIgnore()]
        public NumericDataValue<PercentageBipolar, PercentageBipolar.Values>[] ReverseDemands { get; set; }

        [XmlIgnore()]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>[] ThrottleDemands { get; set; }

        [XmlIgnore()]
        public NumericDataValue<PercentageBipolar, PercentageBipolar.Values> BowThrusterDemandThrustX { get; set; } = new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>( PercentageBipolar.Values.NotFitted );

        [XmlIgnore()]
        public NumericDataValue<PercentageBipolar, PercentageBipolar.Values> BowThrusterDemandThrustY { get; set; } = new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>( PercentageBipolar.Values.NotFitted );

        [XmlIgnore()]
        public bool BowThrusterDemandActivate { get; set; }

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


        //// Measurements
        [XmlElement( "SteeringAxisSetupMeasurements" )]
        public PropulsionLineAxisMeasurements SteeringAxisSetupMeasurements { get; set; }

        [XmlElement( "ReverseAxisSetupMeasurements" )]
        public PropulsionLineAxisMeasurements ReverseAxisSetupMeasurements { get; set; }

        [XmlElement( "SteeringAxisMeasurements" )]
        public AxisMeasurements SteeringAxisMeasurements { get; set; }

        [XmlElement( "ReverseAxisMeasurements" )]
        public AxisMeasurements ReverseAxisMeasurements { get; set; }

        //// Parameters
        [XmlElement( "SteeringAxisControllerPositionParameters" )]
        public JetAxisControllerPositionParameters SteeringAxisControllerPositionParameters { get; set; }

        [XmlElement( "ReverseAxisControllerPositionParameters" )]
        public JetAxisControllerPositionParameters ReverseAxisControllerPositionParameters { get; set; }

        // Stored measurement values
        [XmlElement( "StoredThrottleResponse" )]
        public ThrottleResponseMeasurements StoredThrottleResponse { get; set; }

        [XmlElement( "JetThrustEnvelope" )]
        public JetThrustEnvelope JetThrustEnvelope { get; set; }

        [XmlIgnore()]
        public EnumDataValue<GearboxState> GearboxFeedback { get; set; }

        [XmlIgnore()]
        public EnumDataValue<GearboxState> ShaftEngagementFeedback { get; set; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> SteeringFeedback { get; set; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> ReverseFeedback { get; set; }

        [XmlIgnore()]
        public NumericDataValue<Signal, Signal.Values> ThrottleFeedback { get; set; }


        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> XFeedback { get; set; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> YFeedback { get; set; }


        [XmlArray( "VesselThrustEnvelopes" )]
        [XmlArrayItem( "VesselThrustEnvelope" )]
        public Collection<VesselThrustAllocationEnvelope> VesselThrustEnvelopes { get; set; }

        // Stored Jet Thrust Envelopes (per P-Line)
        [XmlArray( "JetThrustEnvelopes" )]
        [XmlArrayItem( "JetThrustEnvelope" )]
        public Collection<JetThrustEnvelope> StoredJetThrustEnvelopes { get; set; }

        [XmlIgnore()]
        public ThreeAxisControlSwayMeasurements ThreeAxisControlSwayMeasurements { get; private set; }

        [XmlIgnore()]
        public VesselThrottleMeasurements VesselThrottleMeasurements { get; private set; }

        [XmlIgnore()]
        public ThreeAxisControlThrottleMeasurements ThreeAxisControlThrottleMeasurements { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<UnityScalar, UnityScalar.Values> ThrustScalingFactor { get; private set; }

        // Context
        [XmlElement( "UnitSystemContext" )]
        public UnitSystemContext UnitSystemContext { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void LinkToDataItems()
        {
            base.LinkToDataItems();

            // Measurements
            this.SteeringAxisSetupMeasurements.Parent = this;
            this.ReverseAxisSetupMeasurements.Parent = this;
            this.SteeringAxisMeasurements.Parent = this;
            this.ReverseAxisMeasurements.Parent = this;
            this.StoredThrottleResponse.Parent = this;

            this.JetThrustEnvelope.Parent = this;
            this.SteeringAxisControllerPositionParameters.Parent = this;
            this.ReverseAxisControllerPositionParameters.Parent = this;

            // Vessel Thrust Allocation Envelopes
            foreach ( VesselThrustAllocationEnvelope envelope in this.VesselThrustEnvelopes )
            {
                envelope.Parent = this;
            }


            // Jet Thrust Envelopes
            foreach ( JetThrustEnvelope envelope in this.StoredJetThrustEnvelopes )
            {
                envelope.Parent = this;
            }
        }

        public JetThrustEnvelope GetJetThrustEnvelope( PropulsionLineLocation location )
        {
            JetThrustEnvelope envelope = this.StoredJetThrustEnvelopes.FirstOrDefault( env => env.PropulsionLineLocation == location );
            if ( envelope == null )
            {
                envelope = new JetThrustEnvelope( this, (uint) PGNumber.PGNJetThrustEnvelope )
                {
                    PropulsionLineLocation = location
                };
                this.StoredJetThrustEnvelopes.Add( envelope );
                this.SignalPropertyChanged( nameof( this.StoredJetThrustEnvelopes ) );
            }

            return envelope;
        }


        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////

        protected override void ProcessMonitoredPG( NodeAddress sourceAddress, IParameterGroup parameterGroup )
        {
            // PENDING BK: We previously handled UnitContext here as a CCU will spam its UnitContext when non-Operational.
            //             SystemDiscoveryManager now requests PropulsionLineLocations from CCUs.
            //             However, we can reinstate this if it's still required in the future.
            //             if ( parameterGroup is UnitContext unitSystemContext )

            if ( parameterGroup is ControlSync controlSync )
            {
                if ( ( controlSync.InControlSetType == ControlSetType.None ) &&
                     ( controlSync.DEPRECATEDInControlSetType == DEPRECATEDControlSetType.None ) )
                {
                    // It's definitely 'None'
                    this.InControlSetType.AssignRetrievedValue( ControlSetType.None );
                }
                else if ( controlSync.InControlSetType == ControlSetType.None )
                {
                    // Use the old one...
                    this.InControlSetType.AssignRetrievedValue( HJTypes.Convert.ToControlSetType( controlSync.DEPRECATEDInControlSetType ) );
                }
                else
                {
                    // Use the NEW one...
                    this.InControlSetType.AssignRetrievedValue( controlSync.InControlSetType );
                }
                this.ControlMode.AssignRetrievedValue( controlSync.ControlMode );
                this.ControlAction.AssignRetrievedValue( controlSync.ControlAction );
                this.ControlMethod.AssignRetrievedValue( controlSync.ControlMethod );
                this.AutopilotInControl.AssignRetrievedValue( controlSync.AutopilotInControl );
                this.ControlSyncCount.AssignRetrievedValue( controlSync.Count );

                this.SignalPropertyChanged( nameof( this.ControlMode ) );
                this.SignalPropertyChanged( nameof( this.ControlAction ) );
                this.SignalPropertyChanged( nameof( this.ControlMethod ) );
                this.SignalPropertyChanged( nameof( this.AutopilotInControl ) );
                this.SignalPropertyChanged( nameof( this.InControlSetType ) );
                this.SignalPropertyChanged( nameof( this.ControlSyncCount ) );

                this.ControlSyncReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)controlSync.TimeStamp ) );
            }
            else if ( parameterGroup is DEPRECATEDJetFeedback jetFeedback )
            {
                // Note: The CCU Retrieves its set PropulsionLineLocation during Discovery
                //       This Location effectively exists to match code to the JCU
                this.Location.AssignRetrievedValue( jetFeedback.Location );

                this.Steering.AssignRetrievedValue( jetFeedback.Steering );
                this.Reverse.AssignRetrievedValue( jetFeedback.Reverse );
                this.ShaftSpeed.AssignRetrievedValue( jetFeedback.ShaftSpeed );
                this.InControl = jetFeedback.InControl;

                this.SignalPropertyChanged( nameof( this.InControl ) );
                this.SignalPropertyChanged( nameof( this.Location ) );
                this.SignalPropertyChanged( nameof( this.Steering ) );
                this.SignalPropertyChanged( nameof( this.Reverse ) );
                this.SignalPropertyChanged( nameof( this.ShaftSpeed ) );

                this.JetFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is LinearJetFeedback linearJetFeedback )
            {
                // Note: The CCU Retrieves its set PropulsionLineLocation during Discovery
                //       This Location effectively exists to match code to the JCU
                this.Location.AssignRetrievedValue( linearJetFeedback.Location );

                this.LinearSteering.AssignRetrievedValue( linearJetFeedback.Steering );
                this.LinearReverse.AssignRetrievedValue( linearJetFeedback.Reverse );
                this.ShaftSpeed.AssignRetrievedValue( linearJetFeedback.ShaftSpeed );
                this.InControl = linearJetFeedback.InControl;

                this.SignalPropertyChanged( nameof( this.InControl ) );
                this.SignalPropertyChanged( nameof( this.Location ) );
                this.SignalPropertyChanged( nameof( this.LinearSteering ) );
                this.SignalPropertyChanged( nameof( this.LinearReverse ) );
                this.SignalPropertyChanged( nameof( this.ShaftSpeed ) );

                this.JetFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is JetSetup jetSetup )
            {
                // Pull the trigger ONLY when this node is In Control ( owns MUX ).
                if ( this.InControl )
                {
                    this.JetSetupReceivedHandler?.Invoke( this, new JetAxisUpdatedArgs( jetSetup.Axis, jetSetup.Measurement,
                                                                                        jetSetup.Step, jetSetup.Current, jetSetup.Result ) );
                }
            }
            else if ( parameterGroup is DEPRECATEDPropulsionControlFeedback deprecatedPropulsionControlFeedback )
            {
                this.SteeringFeedback.AssignRetrievedValue( deprecatedPropulsionControlFeedback.Steering );
                this.ReverseFeedback.AssignRetrievedValue( deprecatedPropulsionControlFeedback.Reverse );
                this.ThrottleFeedback.AssignRetrievedValue( deprecatedPropulsionControlFeedback.Throttle );
                this.GearboxFeedback.AssignRetrievedValue( deprecatedPropulsionControlFeedback.Gearbox );
                this.ShaftEngagementFeedback.AssignRetrievedValue( GearboxState.NotFitted );

                this.PropulsionControlFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is PropulsionControlFeedback propulsionControlFeedback )
            {
                // We can convert straight from PercentageBipolar to SignalBipolar as the former has a smaller range
                this.SteeringFeedback.AssignRetrievedValue( new SignalBipolar( propulsionControlFeedback.Steering.Value ) );
                this.ReverseFeedback.AssignRetrievedValue( new SignalBipolar( propulsionControlFeedback.Reverse.Value ) );
                this.ThrottleFeedback.AssignRetrievedValue( propulsionControlFeedback.Throttle );
                this.GearboxFeedback.AssignRetrievedValue( propulsionControlFeedback.PhysicalGearbox );
                this.ShaftEngagementFeedback.AssignRetrievedValue( propulsionControlFeedback.ShaftEngagement );

                this.PropulsionControlFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is DEPRECATEDPropulsionVectorControlFeedback deprecatedPropulsionVectorControlFeedback )
            {
                this.XFeedback.AssignRetrievedValue( deprecatedPropulsionVectorControlFeedback.X );
                this.YFeedback.AssignRetrievedValue( deprecatedPropulsionVectorControlFeedback.Y );
                this.GearboxFeedback.AssignRetrievedValue( deprecatedPropulsionVectorControlFeedback.Gearbox );
                this.ShaftEngagementFeedback.AssignRetrievedValue( GearboxState.NotFitted );

                this.PropulsionVectorControlFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is PropulsionVectorControlFeedback propulsionVectorControlFeedback )
            {
                this.XFeedback.AssignRetrievedValue( propulsionVectorControlFeedback.X );
                this.YFeedback.AssignRetrievedValue( propulsionVectorControlFeedback.Y );
                this.GearboxFeedback.AssignRetrievedValue( propulsionVectorControlFeedback.PhysicalGearbox );
                this.ShaftEngagementFeedback.AssignRetrievedValue( propulsionVectorControlFeedback.ShaftEngagement );

                this.PropulsionVectorControlFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is DEPRECATEDRemotePropulsionVectorDemand deprecatedRemoteDemand )
            {
                int index = PropulsionLineMap.Index( deprecatedRemoteDemand.Location );
                if ( index != -1 )
                {
                    this.RemoteVectorDemands[index][0].AssignRetrievedValue( deprecatedRemoteDemand.X );
                    this.RemoteVectorDemands[index][1].AssignRetrievedValue( deprecatedRemoteDemand.Y );

                    this.RemotePropulsionVectorDemandReceivedHandler?.Invoke( this,
                        new PropulsionLineIndexedNodeSourcesUpdatedArgs( (int)deprecatedRemoteDemand.TimeStamp, deprecatedRemoteDemand.Location ) );
                }
            }
            else if ( parameterGroup is RemotePropulsionVectorDemand remoteDemand )
            {
                int index = PropulsionLineMap.Index( remoteDemand.Location );
                if ( index != -1 )
                {
                    this.RemoteVectorDemands[index][0].AssignRetrievedValue( remoteDemand.X );
                    this.RemoteVectorDemands[index][1].AssignRetrievedValue( remoteDemand.Y );

                    this.RemotePropulsionVectorDemandReceivedHandler?.Invoke( this,
                        new PropulsionLineIndexedNodeSourcesUpdatedArgs( (int)remoteDemand.TimeStamp, remoteDemand.Location ) );
                }
            }
            else if ( parameterGroup is VesselVectorFeedback vectorFeedback )
            {
                this.VesselVectorFeedbackSurge.AssignRetrievedValue( vectorFeedback.Surge );
                this.VesselVectorFeedbackSway.AssignRetrievedValue( vectorFeedback.Sway );
                this.VesselVectorFeedbackYaw.AssignRetrievedValue( vectorFeedback.Yaw );

                this.SignalPropertyChanged( nameof( this.VesselVectorFeedbackSurge ) );
                this.SignalPropertyChanged( nameof( this.VesselVectorFeedbackSway ) );
                this.SignalPropertyChanged( nameof( this.VesselVectorFeedbackYaw ) );

                this.VesselVectorFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)vectorFeedback.TimeStamp ) );
            }
            else if ( parameterGroup is VesselParameterStatus vesselParameterStatus )
            {
                this.ActiveParameterKey.AssignRetrievedValue( vesselParameterStatus.ActiveParameterKey );
            }
            else if ( parameterGroup is VesselStatus vesselStatus )
            {
                this.RegistrationStatus.AssignRetrievedValue( vesselStatus.RegistrationStatus );
            }
            else if ( parameterGroup is VesselVectorControlCapability vesselVectorControlCapability )
            {
                this.ThrustScalingFactor.AssignRetrievedValue( vesselVectorControlCapability.ThrustScalingFactor );
                this.ThrustScalingFactorUpdatedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)vesselVectorControlCapability.TimeStamp ) );
            }
            else if ( parameterGroup is DEPRECATEDPropulsionLineOutput deprecatedPropulsionLineOutput )
            {
                // Location is already set by JetFeedback in CCUs - omitted on purpose
                // e.g., this.Location.AssignRetrievedValue( deprecatedPropulsionLineOutput.Location );
                this.SteeringOutput.AssignRetrievedValue( deprecatedPropulsionLineOutput.Steering );
                this.ReverseOutput.AssignRetrievedValue( deprecatedPropulsionLineOutput.Reverse );
                this.ThrottleOutput.AssignRetrievedValue( deprecatedPropulsionLineOutput.Throttle );
                this.GearboxOutput.AssignRetrievedValue( deprecatedPropulsionLineOutput.Gearbox );
                this.LastOutputTime.BaseValue = deprecatedPropulsionLineOutput.TimeStamp;

                this.PropulsionLineOutputReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is DEPRECATEDLinearPropulsionLineOutput deprecatedLinearPropulsionLineOutput )
            {
                this.LinearSteeringOutput.AssignRetrievedValue( deprecatedLinearPropulsionLineOutput.Steering );
                this.LinearReverseOutput.AssignRetrievedValue( deprecatedLinearPropulsionLineOutput.Reverse );
                this.ThrottleOutput.AssignRetrievedValue( deprecatedLinearPropulsionLineOutput.Throttle );
                this.GearboxOutput.AssignRetrievedValue( deprecatedLinearPropulsionLineOutput.PhysicalGearbox );
                this.LastOutputTime.BaseValue = deprecatedLinearPropulsionLineOutput.TimeStamp;

                this.PropulsionLineOutputReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is LinearPropulsionLineOutput linearPropulsionLineOutput )
            {
                this.LinearSteeringOutput.AssignRetrievedValue( linearPropulsionLineOutput.Steering );
                this.LinearReverseOutput.AssignRetrievedValue( linearPropulsionLineOutput.Reverse );
                this.ThrottleOutput.AssignRetrievedValue( linearPropulsionLineOutput.Throttle );
                this.LastOutputTime.BaseValue = linearPropulsionLineOutput.TimeStamp;

                this.PropulsionLineOutputReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is PowertrainOutput powertrainOutput )
            {
                this.GearboxOutput.AssignRetrievedValue( powertrainOutput.PhysicalGearbox );
            }
            else if ( parameterGroup is RemotePropulsionDemand remotePropulsionDemand )
            {
                int index = PropulsionLineMap.Index( remotePropulsionDemand.Location );
                if ( index != -1 )
                {
                    this.SteeringDemands[index].AssignRetrievedValue( remotePropulsionDemand.Steering );
                    this.ReverseDemands[index].AssignRetrievedValue( remotePropulsionDemand.Reverse );
                    this.ThrottleDemands[index].AssignRetrievedValue( remotePropulsionDemand.Throttle );

                    this.SignalPropertyChanged( nameof( this.SteeringDemands ) );
                    this.SignalPropertyChanged( nameof( this.ReverseDemands ) );
                    this.SignalPropertyChanged( nameof( this.ThrottleDemands ) );

                    this.RemotePropulsionDemandReceivedHandler?.Invoke( this,
                        new PropulsionLineIndexedNodeSourcesUpdatedArgs( (int)remotePropulsionDemand.TimeStamp, remotePropulsionDemand.Location ) );
                }
            }
            else if ( parameterGroup is DEPRECATEDPropulsionIndicationFeedback deprecatedPropulsionIndicationFeedback )
            {
                this.PropulsionIndicationShaftSpeed.AssignRetrievedValue( deprecatedPropulsionIndicationFeedback.ShaftSpeed );

                this.PropulsionIndicationFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is PropulsionIndicationFeedback propulsionIndicationFeedback )
            {
                this.PropulsionIndicationShaftSpeed.AssignRetrievedValue( propulsionIndicationFeedback.JetShaftSpeed );
                this.PropulsionLineRPMFeedback.AssignRetrievedValue( propulsionIndicationFeedback.PropulsionLineRPM );

                this.PropulsionIndicationFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is PropulsionLineStatus propulsionLineStatus )
            {
                this.PowerMode.AssignRetrievedValue( propulsionLineStatus.PowerMode );

                this.PropulsionLineStatusReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is BowThrusterDemand bowThrusterDemand )
            {
                this.BowThrusterDemandThrustX.AssignRetrievedValue( bowThrusterDemand.ThrustX );
                this.BowThrusterDemandThrustY.AssignRetrievedValue( bowThrusterDemand.ThrustY );
                this.BowThrusterDemandActivate = bowThrusterDemand.Activate;
                this.BowThrusterDemandReceived?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is PROVISIONALThrottleControllerDetails throttleControllerDetails )
            {
                this.ThrottleControllerTotalContribution.AssignRetrievedValue( throttleControllerDetails.TotalContribution );
                this.EngineRPMDemand.AssignRetrievedValue( throttleControllerDetails.Demand );
                this.ThrottleControllerError.AssignRetrievedValue( throttleControllerDetails.Error );
                this.ThrottleControllerProportionalTerm.AssignRetrievedValue( throttleControllerDetails.ProportionalTerm );
                this.ThrottleControllerIntegralTerm.AssignRetrievedValue( throttleControllerDetails.IntegralTerm );

                this.ThrottleControllerDetailsReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else
            {
                base.ProcessMonitoredPG( sourceAddress, parameterGroup );
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////

        private void HandlePropulsionLineLocationUpdated( object sender, EventArgs arguments )
        {
            this.PropulsionLineLocationUpdatedHandler?.Invoke( this, new PropulsionLineIndexedNodeSourcesUpdatedArgs( this.UnitSystemContext.TimeStamp,
                                                                                                                      this.UnitSystemContext.PropulsionLineLocation.Value ) );
        }
    }
}

