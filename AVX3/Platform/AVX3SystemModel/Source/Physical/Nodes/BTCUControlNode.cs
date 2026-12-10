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
    public class BTCUControlNode : SingleNetworkNode
    {
        public event EventHandler<NodeSourcesUpdatedArgs> BowThrusterFeedbackReceived;


        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public BTCUControlNode()
            : base()
        {
            // Sources

            // Diagnostics
            this.Diagnostics = new BTCUControlDiagnostics();

            // Faults
            base.Faults = new BTCUControlFaults( this );

            // Measurements
            this.BowThrusterThrustEnvelope = new BowThrusterThrustEnvelope( this );

            // Parameters
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        // Properties

        // Sources

        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> ThrustX { get; set; } = new NumericDataValue<SignalBipolar, SignalBipolar.Values>( SignalBipolar.Values.NotFitted );

        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> ThrustY { get; set; } = new NumericDataValue<SignalBipolar, SignalBipolar.Values>( SignalBipolar.Values.NotFitted );

        [XmlIgnore()]
        public NumericDataValue<RPMBipolar, RPMBipolar.Values> RPM { get; set; } = new NumericDataValue<RPMBipolar, RPMBipolar.Values>( RPMBipolar.Values.NotFitted );

        [XmlIgnore()]
        public bool InControl { get; set; }

        [XmlIgnore()]
        public EnumDataValue<BowThrusterState> State { get; set; } = new EnumDataValue<BowThrusterState>();


        // Measurements
        [XmlElement( "BowThrusterThrustEnvelope" )]
        public BowThrusterThrustEnvelope BowThrusterThrustEnvelope { get; set; }




        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void LinkToDataItems()
        {
            base.LinkToDataItems();

            this.BowThrusterThrustEnvelope.Parent = this;
        }


        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override void ProcessMonitoredPG( NodeAddress sourceAddress, IParameterGroup parameterGroup )
        {
            if ( parameterGroup is BowThrusterFeedback bowThrusterFeedback )
            {
                this.ThrustX.AssignRetrievedValue( bowThrusterFeedback.ThrustX );
                this.ThrustY.AssignRetrievedValue( bowThrusterFeedback.ThrustY );
                this.RPM.AssignRetrievedValue( bowThrusterFeedback.RPM );
                this.InControl = bowThrusterFeedback.InControl;

                this.BowThrusterFeedbackReceived?.Invoke( this, new NodeSourcesUpdatedArgs( (int)parameterGroup.TimeStamp ) );
            }
            else
            {
                base.ProcessMonitoredPG( sourceAddress, parameterGroup );
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
    }
}
