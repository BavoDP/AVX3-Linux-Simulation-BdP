using System.Xml.Serialization;

using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredBTCU : DiscoveredUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredBTCU()
        {
        }

        public DiscoveredBTCU( HJTypes.GUID28 unitGUID )
            : base( AVX3Types.UnitType.BTCU, unitGUID )
        {
            // Create BTCU nodes.
            this.ControlNodeA = base.CreateSingleNetworkNode<BTCUControlNode>( AVX3Types.AppType.BTCUControlNode,
                                                                              (byte)BTCUNodeNumber.ControlA );

            this.ControlNodeB = base.CreateSingleNetworkNode<BTCUControlNode>( AVX3Types.AppType.BTCUControlNode,
                                                                              (byte)BTCUNodeNumber.ControlB );

            // Link nodes to this unit
            this.ControlNodeA.Unit = this;
            this.ControlNodeB.Unit = this;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "ControlNodeA" )]
        public BTCUControlNode ControlNodeA { get; set; }

        [XmlElement( "ControlNodeB" )]
        public BTCUControlNode ControlNodeB { get; set; }

        [XmlIgnore()]
        public override int FaultCount => ( this.ControlNodeA.Faults.Count + this.ControlNodeB.Faults.Count );

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
    }
}
