using System.Xml.Serialization;

using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredLCU : DiscoveredUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredLCU()
        {
        }

        public DiscoveredLCU( HJTypes.GUID28 unitGUID  )
            : base( AVX3Types.UnitType.LCU, unitGUID )
        {
            this.LocalControlNode = base.CreateDualNetworkNode<LCULocalControlNode>( AVX3Types.AppType.LCULocalControlNode,
                                                                                     (byte)LCUNodeNumber.LocalControl );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "LocalControlNode" )]
        public LCULocalControlNode LocalControlNode { get; set; }

        [XmlIgnore()]
        public override int FaultCount
        {
            get
            {
                return this.LocalControlNode.Faults.Count;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
    }
}
