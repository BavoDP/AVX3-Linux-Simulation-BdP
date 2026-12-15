using System.Xml.Serialization;

using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredSDU : DiscoveredUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredSDU()
            : base()
        {
        }

        public DiscoveredSDU( HJTypes.GUID28 unitGUID, HJTypes.NodeNumber nodeNumber, NetworkIdentifier network )
            : base( AVX3Types.UnitType.SDU, unitGUID )
        {
            // Create SDU nodes.
            this.ConsoleNodeA = base.CreateSingleNetworkNode<SDUConsoleNode>( AVX3Types.AppType.SDUConsoleNode,
                                                                              (byte)SDUNodeNumber.ConsoleA );

            this.ConsoleNodeB = base.CreateSingleNetworkNode<SDUConsoleNode>( AVX3Types.AppType.SDUConsoleNode,
                                                                              (byte)SDUNodeNumber.ConsoleB );

            this.DisplayNode = base.CreateDualNetworkNode<SDUDisplayNode>( AVX3Types.AppType.SDUDisplayNode,
                                                                           (byte)SDUNodeNumber.Display );

            this.APINode = base.CreateDualNetworkNode<SDUAPINode>( AVX3Types.AppType.SDUAPINode,
                                                                   (byte)SDUNodeNumber.API );

            // Link nodes to this unit
            this.ConsoleNodeA.Unit = this;
            this.ConsoleNodeB.Unit = this;
            this.DisplayNode.Unit = this;
            this.APINode.Unit = this;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "ConsoleNodeA" )]
        public SDUConsoleNode ConsoleNodeA { get; set; }

        [XmlElement( "ConsoleNodeB" )]
        public SDUConsoleNode ConsoleNodeB { get; set; }

        [XmlElement( "APINode" )]
        public SDUAPINode APINode { get; set; }

        [XmlElement( "DisplayNode" )]
        public SDUDisplayNode DisplayNode { get; set; }

        [XmlIgnore()]
        public override int FaultCount => ( this.ConsoleNodeA.Faults.Count +
                                            this.ConsoleNodeB.Faults.Count +
                                            this.APINode.Faults.Count +
                                            this.DisplayNode.Faults.Count );

    }
}
