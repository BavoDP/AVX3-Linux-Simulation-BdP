using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HJTypes = HamJet.Types.HJTypes;

using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Models.SystemModels.AVX3.Diagnostics;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class JCUControlNode : SingleNetworkNode
    {
        public event EventHandler<NodeSourcesUpdatedArgs> JetFeedbackReceivedHandler;
        public event EventHandler<JetAxisUpdatedArgs> JetSetupReceivedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public JCUControlNode()
            : base()
        {
            // Source
            this.Location = new EnumDataValue<PropulsionLineLocation>(PropulsionLineLocation.Unknown);
            // NOTE: Steering/Reverse and Linear Steering/Reverse are NOT interchangeable - they represent different things.
            // Only ONE of them will be supported by the system we connect to...
            this.Steering = new NumericDataValue<SignalBipolar, SignalBipolar.Values>( SignalBipolar.Values.NotFitted );
            this.Reverse = new NumericDataValue<SignalBipolar, SignalBipolar.Values>( SignalBipolar.Values.NotFitted );
            this.LinearSteering = new NumericDataValue<Signal, Signal.Values>( Signal.Values.NotFitted );
            this.LinearReverse = new NumericDataValue<Signal, Signal.Values>( Signal.Values.NotFitted );
            this.ShaftSpeed = new NumericDataValue<RPM, RPM.Values>();
            this.InControl = false;

            // Diagnostics
            this.Diagnostics = new JCUControlDiagnostics();

            // Faults
            base.Faults = new JCUControlFaults( this );

            // Measurements
            this.SteeringAxisMeasurements = new AxisMeasurements( this, (uint)PGNumber.PGNJetSetupAxisMeasurements, JetAxis.Steering );
            this.ReverseAxisMeasurements = new AxisMeasurements( this, (uint)PGNumber.PGNJetSetupAxisMeasurements, JetAxis.Reverse );

            this.Measurements.Add( this.SteeringAxisMeasurements );
            this.Measurements.Add( this.ReverseAxisMeasurements );

            // Parameters
            this.SteeringAxisControllerPositionParameters = new JetAxisControllerPositionParameters( this,
                                                                                                     (uint)PGNumber.PGNJetAxisControllerPositionParameters,
                                                                                                     JetAxis.Steering );
            this.ReverseAxisControllerPositionParameters = new JetAxisControllerPositionParameters( this,
                                                                                                     (uint)PGNumber.PGNJetAxisControllerPositionParameters,
                                                                                                     JetAxis.Reverse );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        // Properties

        // Sources
        [XmlIgnore()]
        public EnumDataValue<PropulsionLineLocation> Location { get; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> Steering { get; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> Reverse { get; }

        [XmlIgnore()]
        public NumericDataValue<Signal, Signal.Values> LinearSteering { get; }

        [XmlIgnore()]
        public NumericDataValue<Signal, Signal.Values> LinearReverse { get; }

        [XmlIgnore()]
        public NumericDataValue<RPM, RPM.Values> ShaftSpeed { get; }

        [XmlIgnore()]
        public bool InControl { get; set; }

        //// Measurements
        [XmlElement( "SteeringAxisMeasurements" )]
        public AxisMeasurements SteeringAxisMeasurements { get; set; }

        [XmlElement( "ReverseAxisMeasurements" )]
        public AxisMeasurements ReverseAxisMeasurements { get; set; }

        //// Parameters
        [XmlElement( "SteeringAxisControllerPositionParameters" )]
        public JetAxisControllerPositionParameters SteeringAxisControllerPositionParameters { get; set; }

        [XmlElement( "ReverseAxisControllerPositionParameters" )]
        public JetAxisControllerPositionParameters ReverseAxisControllerPositionParameters { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void LinkToDataItems()
        {
            base.LinkToDataItems();

            // Measurements
            this.SteeringAxisMeasurements.Parent = this;
            this.ReverseAxisMeasurements.Parent = this;

            this.SteeringAxisControllerPositionParameters.Parent = this;
            this.ReverseAxisControllerPositionParameters.Parent = this;
        }


        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override void ProcessMonitoredPG( NodeAddress sourceAddress, IParameterGroup parameterGroup )
        {
            if ( parameterGroup is DEPRECATEDJetFeedback jetFeedback )
            {
                // PENDING: NCF: Getting location from the JetFeedback is only of any use from a
                //               previously bound and operational system. This would be improved if it came
                //               from a message that was not dependent.
                this.Location.AssignRetrievedValue(jetFeedback.Location);

                this.Steering.AssignRetrievedValue( jetFeedback.Steering );
                this.Reverse.AssignRetrievedValue( jetFeedback.Reverse );
                this.ShaftSpeed.AssignRetrievedValue(jetFeedback.ShaftSpeed);
                this.InControl = jetFeedback.InControl;

                this.SignalPropertyChanged(nameof(this.InControl));

                this.JetFeedbackReceivedHandler?.Invoke(this, new NodeSourcesUpdatedArgs((int)parameterGroup.TimeStamp));
            }
            else if ( parameterGroup is LinearJetFeedback linearJetFeedback )
            {
                // PENDING: NCF: Getting location from the JetFeedback is only of any use from a
                //               previously bound and operational system. This would be improved if it came
                //               from a message that was not dependent.
                this.Location.AssignRetrievedValue( linearJetFeedback.Location );

                this.LinearSteering.AssignRetrievedValue( linearJetFeedback.Steering );
                this.LinearReverse.AssignRetrievedValue( linearJetFeedback.Reverse );
                this.ShaftSpeed.AssignRetrievedValue( linearJetFeedback.ShaftSpeed );
                this.InControl = linearJetFeedback.InControl;

                this.SignalPropertyChanged( nameof( this.InControl ) );

                this.JetFeedbackReceivedHandler?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else if ( parameterGroup is JetSetup jetSetup )
            {
                // Pull the trigger ONLY when this node is In Control ( owns MUX ).
                if ( this.InControl )
                {
                    this.JetSetupReceivedHandler?.Invoke(this, new JetAxisUpdatedArgs( jetSetup.Axis, jetSetup.Measurement,
                                                                                        jetSetup.Step, jetSetup.Current, jetSetup.Result ) );
                }
            }
            else
            {
                base.ProcessMonitoredPG(sourceAddress, parameterGroup);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
    }
}
