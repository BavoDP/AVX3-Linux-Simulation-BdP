using HamJet.Models.Support;
using System.Xml.Serialization;

using AVX3Types = HamJet.Types.AVX3Types;
using HJTypes = HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredESIU : DiscoveredUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredESIU()
            : base()
        {
        }

        public DiscoveredESIU( HJTypes.GUID28 unitGUID, HJTypes.NodeNumber nodeNumber, NetworkIdentifier network )
            : base( AVX3Types.UnitType.ESIU, unitGUID )
        {
            // Create ESIU nodes.
            this.BusGuardianNodeA = base.CreateSingleNetworkNode<ESIUBusGuardianNode>( AVX3Types.AppType.ESIUBusGuardianNode,
                                                                                       (byte)ESIUNodeNumber.BusGuardianA );

            this.BusGuardianNodeB = base.CreateSingleNetworkNode<ESIUBusGuardianNode>( AVX3Types.AppType.ESIUBusGuardianNode,
                                                                                       (byte)ESIUNodeNumber.BusGuardianB );

            this.ControlInterfaceNode = base.CreateDualNetworkNode<ESIUControlInterfaceNode>( AVX3Types.AppType.ESIUControlInterfaceNode,
                                                                                              (byte)ESIUNodeNumber.ControlInterface );

            // Link nodes to this unit
            this.BusGuardianNodeA.Unit = this;
            this.BusGuardianNodeB.Unit = this;
            this.ControlInterfaceNode.Unit = this;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "BusGuardianNodeA" )]
        public ESIUBusGuardianNode BusGuardianNodeA { get; set; }

        [XmlElement( "BusGuardianNodeB" )]
        public ESIUBusGuardianNode BusGuardianNodeB { get; set; }

        [XmlElement( "ControlInterfaceNode" )]
        public ESIUControlInterfaceNode ControlInterfaceNode { get; set; }

        [XmlIgnore()]
        public override int FaultCount => ( this.BusGuardianNodeA.Faults.Count +
                                            this.BusGuardianNodeB.Faults.Count +
                                            this.ControlInterfaceNode.Faults.Count );

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
    }
}
