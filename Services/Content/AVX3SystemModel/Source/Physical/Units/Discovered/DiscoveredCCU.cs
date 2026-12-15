using System.Xml.Serialization;
using HamJet.Models.Support;
using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredCCU : DiscoveredUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredCCU()
            : base()
        {
        }

        public DiscoveredCCU( HJTypes.GUID28 unitGUID, HJTypes.NodeNumber nodeNumber, NetworkIdentifier network )
            : base( AVX3Types.UnitType.CCU, unitGUID )
        {
            // Both nodes are connected to both networks
            this.ControlNodeA = base.CreateDualNetworkNode<CCUControlNode>( AVX3Types.AppType.CCUControlNode,
                                                                            (byte)CCUNodeNumber.ControlNodeA );

            this.ControlNodeB = base.CreateDualNetworkNode<CCUControlNode>( AVX3Types.AppType.CCUControlNode,
                                                                            (byte)CCUNodeNumber.ControlNodeB );

            // Link nodes to this unit
            this.ControlNodeA.Unit = this;
            this.ControlNodeB.Unit = this;

            this.CrossBus0 = new DiscoveredCrossBus();
            this.CrossBus1 = new DiscoveredCrossBus();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "ControlNodeA" )]
        public CCUControlNode ControlNodeA { get; set; }

        [XmlElement( "ControlNodeB" )]
        public CCUControlNode ControlNodeB { get; set; }

        [XmlIgnore()]
        public CCUControlNode ActiveControlNode
        {
            get
            {
                CCUControlNode activeControlNode = null;

                if (this.ControlNodeA?.LeadershipState.Value == AVX3Types.LeadershipState.Active )
                {
                    activeControlNode = ControlNodeA;
                }
                else if ( this.ControlNodeB?.LeadershipState.Value == AVX3Types.LeadershipState.Active )
                {
                    activeControlNode = ControlNodeB;
                }

                return activeControlNode;
            }
        }

        [XmlElement( "CrossBus0" )]
        public DiscoveredCrossBus CrossBus0 { get; set; }

        [XmlElement( "CrossBus1" )]
        public DiscoveredCrossBus CrossBus1 { get; set; }

        [XmlIgnore()]
        public override int FaultCount => ( this.ControlNodeA.Faults.Count + this.ControlNodeB.Faults.Count );

        [XmlIgnore()]
        public HJTypes.PropulsionLineLocation PropulsionLineLocation
        {
            get
            {
                var location = HJTypes.PropulsionLineLocation.Unknown;

                if ( ( this.ControlNodeA.PropulsionLineLocation.Value != HJTypes.PropulsionLineLocation.Unknown ) &&
                     ( this.ControlNodeB.PropulsionLineLocation.Value != HJTypes.PropulsionLineLocation.Unknown ) )
                {
                    // Both are known, but they must be the same!
                    if ( this.ControlNodeA.PropulsionLineLocation.Value == this.ControlNodeB.PropulsionLineLocation.Value )
                    {
                        // Use either, they are equal
                        location = this.ControlNodeA.PropulsionLineLocation.Value;
                    }
                    else
                    {
                        // Do nothing, leave as Unknown
                    }
                }
                else if ( this.ControlNodeA.PropulsionLineLocation.Value != HJTypes.PropulsionLineLocation.Unknown )
                {
                    location = this.ControlNodeA.PropulsionLineLocation.Value;
                }
                else if ( this.ControlNodeB.PropulsionLineLocation.Value != HJTypes.PropulsionLineLocation.Unknown )
                {
                    location = this.ControlNodeB.PropulsionLineLocation.Value;
                }
                else
                {
                    // Do nothing, leave as Unknown
                }

                return location;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
    }
}
