using System;
using System.Xml.Serialization;
using System.Linq;
using System.Collections.ObjectModel;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Diagnostics.App;
using HamJet.Types.AVX3Types;
using HJTypes = HamJet.Types.HJTypes;
using HamJet.Types.HJTypes;
using HamJet.Models.SystemModels.AVX3.Diagnostics;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class VCUControlNode : DualNetworkNode
    {
        private VesselIdentity _vesselIdentity;

        ////////////////////////////////////////////////////////////////////////
        // Events
        ////////////////////////////////////////////////////////////////////////
        public event EventHandler<PropulsionLineIndexedNodeSourcesUpdatedArgs> RemotePropulsionDemandReceivedHandler;
        public event EventHandler<PropulsionLineIndexedNodeSourcesUpdatedArgs> RemotePropulsionVectorDemandReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> VesselVectorFeedbackReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> ThrustScalingFactorUpdatedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> ControlSyncReceivedHandler;
        public event EventHandler<NodeSourcesUpdatedArgs> BowThrusterDemandReceived;

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public VCUControlNode()
            : base()
        {
            this.InitialiseProperties();
        }

        private void InitialiseProperties()
        {
            this.VesselIdentity = new VesselIdentity( this, (uint)PGNumber.PGNVesselIdentity );

            this.ActiveParameterKey = new IntegerDataValue();
            this.RegistrationStatus = new EnumDataValue<Types.AVX3Types.RegistrationStatus>( Types.AVX3Types.RegistrationStatus.Unknown );
            this.ThrustScalingFactor = new NumericDataValue<UnityScalar, UnityScalar.Values>( UnityScalar.Values.NotFitted );

            // Diagnostics
            this.Diagnostics = new VCUControlDiagnostics();

            // Sources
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

            this.InControlSetType = new EnumDataValue<ControlSetType>();
            this.ControlMode = new EnumDataValue<ControlMode>();
            this.ControlAction = new EnumDataValue<ControlAction>();
            this.ControlMethod = new EnumDataValue<ControlMethod>();
            this.AutopilotInControl = new BooleanDataValue();
            this.ControlSyncCount = new UnsignedIntegerDataValue();
            this.VesselVectorFeedbackSurge = new NumericDataValue<SignalBipolarLongish, SignalBipolarLongish.Values>();
            this.VesselVectorFeedbackSway = new NumericDataValue<SignalBipolarLongish, SignalBipolarLongish.Values>();
            this.VesselVectorFeedbackYaw = new NumericDataValue<SignalBipolarLongish, SignalBipolarLongish.Values>();

            // Measurements
            this.StoredJetThrustEnvelopes = new Collection<JetThrustEnvelope>();
            this.ThreeAxisControlSwayMeasurements = new ThreeAxisControlSwayMeasurements( this, (uint) PGNumber.PGNThreeAxisControlSwayMeasurements );
            this.ThreeAxisControlThrottleMeasurements = new ThreeAxisControlThrottleMeasurements( this, ( uint )PGNumber.PGNThreeAxisControlThrottleMeasurements );
            this.VesselThrottleMeasurements = new VesselThrottleMeasurements( this, (uint) PGNumber.PGNVesselThrottleMeasurements );

            this.Measurements.Add( this.ThreeAxisControlSwayMeasurements );
            this.Measurements.Add( this.ThreeAxisControlThrottleMeasurements );
            this.Measurements.Add( this.VesselThrottleMeasurements );

            // Calculated Thrust Envelopes
            this.VesselThrustEnvelopes = new Collection<VesselThrustAllocationEnvelope>();

            // Faults
            base.Faults = new VCUControlFaults( this );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "VesselIdentity" )]
        public VesselIdentity VesselIdentity
        {
            get { return _vesselIdentity; }
            set
            {
                Record.Detail( "Setting Vessel Identity", "VCUControlNode" );
                _vesselIdentity = value;
            }
        }

        [XmlElement( "LayoutIdentifier" )]
        public uint LayoutIdentifier { get; set; }

        [XmlIgnore()]
        public IntegerDataValue ActiveParameterKey { get; set; }

        [XmlElement( "RegistrationStatus")]
        public EnumDataValue<RegistrationStatus> RegistrationStatus { get; set; }

        // Sources
        [XmlIgnore()]
        public NumericDataValue<PercentageBipolar, PercentageBipolar.Values>[] SteeringDemands { get; set; }

        [XmlIgnore()]
        public NumericDataValue<PercentageBipolar, PercentageBipolar.Values>[] ReverseDemands { get; set; }

        [XmlIgnore()]
        public NumericDataValue<PercentageUnipolar, PercentageUnipolar.Values>[] ThrottleDemands { get; set; }


        [XmlIgnore()]
        public NumericDataValue<PercentageBipolar, PercentageBipolar.Values>[][] RemoteVectorDemands { get; set; }


        [XmlIgnore()]
        public NumericDataValue<SignalBipolarLongish, SignalBipolarLongish.Values> VesselVectorFeedbackSurge { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolarLongish, SignalBipolarLongish.Values> VesselVectorFeedbackSway { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolarLongish, SignalBipolarLongish.Values> VesselVectorFeedbackYaw { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<UnityScalar, UnityScalar.Values> ThrustScalingFactor { get; private set; }

        [XmlIgnore()]
        public EnumDataValue<ControlSetType> InControlSetType { get; private set; }

        [XmlIgnore()]
        public EnumDataValue<ControlMode> ControlMode { get; private set; }

        [XmlIgnore()]
        public EnumDataValue<ControlAction> ControlAction { get; private set; }

        [XmlIgnore()]
        public EnumDataValue<ControlMethod> ControlMethod { get; private set; }

        [XmlIgnore()]
        public BooleanDataValue AutopilotInControl { get; private set; }

        [XmlIgnore()]
        public UnsignedIntegerDataValue ControlSyncCount { get; private set; }

        // Stored Jet Thrust Envelopes (per P-Line)
        [XmlArray( "JetThrustEnvelopes" )]
        [XmlArrayItem( "JetThrustEnvelope" )]
        public Collection<JetThrustEnvelope> StoredJetThrustEnvelopes { get; set; }

        [XmlArray( "VesselThrustEnvelopes" )]
        [XmlArrayItem( "VesselThrustEnvelope" )]
        public Collection<VesselThrustAllocationEnvelope> VesselThrustEnvelopes { get; set; }

        [XmlIgnore()]
        public ThreeAxisControlSwayMeasurements ThreeAxisControlSwayMeasurements { get; private set; }

        [XmlIgnore()]
        public VesselThrottleMeasurements VesselThrottleMeasurements { get; private set; }

        [XmlIgnore()]
        public ThreeAxisControlThrottleMeasurements ThreeAxisControlThrottleMeasurements { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<PercentageBipolar, PercentageBipolar.Values> BowThrusterDemandThrustX { get; set; } = new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>( PercentageBipolar.Values.NotFitted );

        [XmlIgnore()]
        public NumericDataValue<PercentageBipolar, PercentageBipolar.Values> BowThrusterDemandThrustY { get; set; } = new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>( PercentageBipolar.Values.NotFitted );

        [XmlIgnore()]
        public bool BowThrusterDemandActivate { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        /// <summary>
        /// Called when NetworkNode.NetworkAddress property is set
        /// </summary>
        public override void LinkToDataItems()
        {
            base.LinkToDataItems();

            // Jet Thrust Envelopes
            foreach ( JetThrustEnvelope envelope in this.StoredJetThrustEnvelopes )
            {
                envelope.Parent = this;
            }

            // Vessel Thrust Allocation Envelopes
            foreach ( VesselThrustAllocationEnvelope envelope in this.VesselThrustEnvelopes )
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

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected override void ProcessMonitoredPG( NodeAddress sourceAddress, IParameterGroup parameterGroup )
        {
            if ( parameterGroup is RemotePropulsionDemand remotePropulsionDemand )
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
                        new PropulsionLineIndexedNodeSourcesUpdatedArgs( (int) remotePropulsionDemand.TimeStamp, remotePropulsionDemand.Location ) );
                }
            }
            else if ( parameterGroup is VesselVectorFeedback vectorFeedback  )
            {
                this.VesselVectorFeedbackSurge.AssignRetrievedValue( vectorFeedback.Surge );
                this.VesselVectorFeedbackSway.AssignRetrievedValue( vectorFeedback.Sway );
                this.VesselVectorFeedbackYaw.AssignRetrievedValue( vectorFeedback.Yaw );

                this.SignalPropertyChanged( nameof( this.VesselVectorFeedbackSurge ) );
                this.SignalPropertyChanged( nameof( this.VesselVectorFeedbackSway ) );
                this.SignalPropertyChanged( nameof( this.VesselVectorFeedbackYaw ) );

                this.VesselVectorFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int) vectorFeedback.TimeStamp ) );
            }
            else if ( parameterGroup is DEPRECATEDControlSync deprecatedControlSync )
            {
                this.InControlSetType.AssignRetrievedValue( HJTypes.Convert.ToControlSetType( deprecatedControlSync.InControlSetType ) );
                this.ControlMode.AssignRetrievedValue( deprecatedControlSync.ControlMode );
                this.ControlAction.AssignRetrievedValue( deprecatedControlSync.ControlAction );
                this.ControlMethod.AssignRetrievedValue( deprecatedControlSync.ControlMethod );
                this.AutopilotInControl.AssignRetrievedValue( deprecatedControlSync.AutopilotInControl );
                this.ControlSyncCount.AssignRetrievedValue( deprecatedControlSync.Count );

                this.SignalPropertyChanged( nameof( this.InControlSetType ) );
                this.SignalPropertyChanged( nameof( this.ControlMode ) );
                this.SignalPropertyChanged( nameof( this.ControlAction ) );
                this.SignalPropertyChanged( nameof( this.ControlMethod ) );
                this.SignalPropertyChanged( nameof( this.AutopilotInControl ) );
                this.SignalPropertyChanged( nameof( this.ControlSyncCount ) );

                this.ControlSyncReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)deprecatedControlSync.TimeStamp ) );
            }
            else if ( parameterGroup is ControlSync controlSync )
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
                        new PropulsionLineIndexedNodeSourcesUpdatedArgs( (int) remoteDemand.TimeStamp, remoteDemand.Location ) );
                }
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
                this.ThrustScalingFactorUpdatedHandler?.Invoke(this, new NodeSourcesUpdatedArgs((int)vesselVectorControlCapability.TimeStamp));
            }
            else if ( parameterGroup is BowThrusterDemand bowThrusterDemand )
            {
                this.BowThrusterDemandThrustX.AssignRetrievedValue( bowThrusterDemand.ThrustX );
                this.BowThrusterDemandThrustY.AssignRetrievedValue( bowThrusterDemand.ThrustY );
                this.BowThrusterDemandActivate = bowThrusterDemand.Activate;
                this.BowThrusterDemandReceived?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else
            {
                base.ProcessMonitoredPG( sourceAddress, parameterGroup );
            }
        }
    }
}