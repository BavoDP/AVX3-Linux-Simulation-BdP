using System.Xml.Serialization;

using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredFFCU : DiscoveredUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredFFCU()
        {
        }

        public DiscoveredFFCU( HJTypes.GUID28 unitGUID, HJTypes.NodeNumber nodeNumber, NetworkIdentifier network )
            : base( AVX3Types.UnitType.FFCU, unitGUID )
        {
            this.ConsoleNodeA = base.CreateSingleNetworkNode<FFCUConsoleNode>( AVX3Types.AppType.FFCUConsoleNode,
                                                                               (byte)FFCUNodeNumber.ConsoleA );

            this.ConsoleNodeB = base.CreateSingleNetworkNode<FFCUConsoleNode>( AVX3Types.AppType.FFCUConsoleNode,
                                                                               (byte)FFCUNodeNumber.ConsoleB );

            // Link nodes to this unit
            this.ConsoleNodeA.Unit = this;
            this.ConsoleNodeB.Unit = this;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "ConsoleNodeA" )]
        public FFCUConsoleNode ConsoleNodeA { get; set; }

        [XmlElement( "ConsoleNodeB" )]
        public FFCUConsoleNode ConsoleNodeB { get; set; }

        [XmlIgnore()]
        public override int FaultCount => ( this.ConsoleNodeA.Faults.Count + this.ConsoleNodeB.Faults.Count );

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
    }
}
