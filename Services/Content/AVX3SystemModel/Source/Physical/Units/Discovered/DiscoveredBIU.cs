using System.Xml.Serialization;

using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredBIU : DiscoveredUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredBIU()
        {
        }

        public DiscoveredBIU( HJTypes.GUID28 unitGUID )
            : base( AVX3Types.UnitType.BIU, unitGUID )
        {
            this.ConsoleNode = base.CreateDualNetworkNode<BIUConsoleNode>( AVX3Types.AppType.BIUConsoleNode,
                                                                           (byte)BIUNodeNumber.Console );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "ConsoleNode" )]
        public BIUConsoleNode ConsoleNode { get; set; }


        [XmlIgnore()]
        public override int FaultCount => this.ConsoleNode.Faults.Count;


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
    }
}
