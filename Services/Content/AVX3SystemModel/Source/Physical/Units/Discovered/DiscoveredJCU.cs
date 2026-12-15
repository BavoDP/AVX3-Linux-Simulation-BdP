using System.Xml.Serialization;

using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;
using HamJet.Models.Support;
using HamJet.Types.HJTypes;
using HamJet.Data.Utilities;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredJCU : DiscoveredUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredJCU()
            : base()
        {
        }

        public DiscoveredJCU( HJTypes.GUID28 unitGUID, HJTypes.NodeNumber nodeNumber, NetworkIdentifier network )
            : base( AVX3Types.UnitType.JCU, unitGUID )
        {
            // Create JCU nodes
            this.ControlNodeA = base.CreateSingleNetworkNode<JCUControlNode>( AVX3Types.AppType.JCUControlNode,
                                                                              (byte)JCUNodeNumber.ControlA );

            this.ControlNodeB = base.CreateSingleNetworkNode<JCUControlNode>( AVX3Types.AppType.JCUControlNode,
                                                                              (byte)JCUNodeNumber.ControlB );

            // Link nodes to this unit
            this.ControlNodeA.Unit = this;
            this.ControlNodeB.Unit = this;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "ControlNodeA" )]
        public JCUControlNode ControlNodeA { get; set; }

        [XmlElement( "ControlNodeB" )]
        public JCUControlNode ControlNodeB { get; set; }

        [XmlIgnore()]
        public new HJTypes.PropulsionLineLocation Location
        {
            get
            {
                var location = HJTypes.PropulsionLineLocation.Unknown;

                if ( ( this.ControlNodeA.Location.Value != HJTypes.PropulsionLineLocation.Unknown) &&
                     ( this.ControlNodeB.Location.Value != HJTypes.PropulsionLineLocation.Unknown ) )
                {
                    //Both are known, but they must be the same!
                    if ( this.ControlNodeA.Location.Value == this.ControlNodeB.Location.Value )
                    {
                        // Use either, they are equal
                        location = this.ControlNodeA.Location.Value;
                    }
                    else
                    {
                        // Do nothing, leave as Unknown
                    }
                }
                else if ( this.ControlNodeA.Location.Value != HJTypes.PropulsionLineLocation.Unknown )
                {
                    location = this.ControlNodeA.Location.Value;
                }
                else if ( this.ControlNodeB.Location.Value != HJTypes.PropulsionLineLocation.Unknown )
                {
                    location = this.ControlNodeB.Location.Value;
                }
                else
                {
                    // Do nothing, leave as Unknown
                }

                return location;
            }
        }

        private static bool OutOfRangeLowAndHigh( SignalBipolar signalA, SignalBipolar signalB )
        {
            return ( ( signalA.BaseValue == (long) SignalBipolar.Values.OutOfRangeLow ) &&
                     ( signalB.BaseValue == (long) SignalBipolar.Values.OutOfRangeHigh ) ) ||
                   ( ( signalA.BaseValue == (long) SignalBipolar.Values.OutOfRangeHigh ) &&
                     ( signalB.BaseValue == (long) SignalBipolar.Values.OutOfRangeLow ) );
        }

        private static bool OutOfRangeLowAndHigh( Signal signalA, Signal signalB )
        {
            return ( ( signalA.BaseValue == (long) Signal.Values.OutOfRangeLow ) &&
                     ( signalB.BaseValue == (long) Signal.Values.OutOfRangeHigh ) ) ||
                   ( ( signalA.BaseValue == (long) Signal.Values.OutOfRangeHigh ) &&
                     ( signalB.BaseValue == (long) Signal.Values.OutOfRangeLow ) );
        }

        // Only ONE Node needs to have an In-Range Feedback for this JCU to be considered as "Has Steering Feedback"
        [XmlIgnore()]
        public bool HasSteeringFeedback => this.ControlNodeA.Steering.IsInRange || this.ControlNodeB.Steering.IsInRange ||
                                           this.ControlNodeA.LinearSteering.IsInRange || this.ControlNodeB.LinearSteering.IsInRange;

        // Sensor is disabled in the loom by tying one leg high and one leg low - this indicates the Not Fitted and not intended to be fitted condition
        [XmlIgnore()]
        public bool HasSteeringDisabled => OutOfRangeLowAndHigh( this.ControlNodeA.Steering.NumericValue, this.ControlNodeB.Steering.NumericValue ) ||
                                           OutOfRangeLowAndHigh( this.ControlNodeA.LinearSteering.NumericValue, this.ControlNodeB.LinearSteering.NumericValue );

        // Only ONE Node needs to have an In-Range Feedback for this JCU to be considered as "Has Reverse Feedback"
        [XmlIgnore()]
        public bool HasReverseFeedback => this.ControlNodeA.Reverse.IsInRange || this.ControlNodeB.Reverse.IsInRange ||
                                          this.ControlNodeA.LinearReverse.IsInRange || this.ControlNodeB.LinearReverse.IsInRange;

        // Sensor is disabled in the loom by tying one leg high and one leg low - this indicates the Not Fitted and not intended to be fitted condition
        [XmlIgnore()]
        public bool HasReverseDisabled => OutOfRangeLowAndHigh( this.ControlNodeA.Reverse.NumericValue, this.ControlNodeB.Reverse.NumericValue ) ||
                                          OutOfRangeLowAndHigh( this.ControlNodeA.LinearReverse.NumericValue, this.ControlNodeB.LinearReverse.NumericValue );


        [XmlIgnore()]
        public override int FaultCount
        {
            get
            {
                return ( this.ControlNodeA.Faults.Count +
                         this.ControlNodeB.Faults.Count );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////

    }
}

