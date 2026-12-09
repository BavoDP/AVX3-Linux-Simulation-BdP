using System;
using System.Xml.Serialization;
using HamJet.Models.Support;
using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredACU : DiscoveredUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredACU()
            : base()
        {
        }

        public DiscoveredACU( HJTypes.GUID28 unitGUID, HJTypes.NodeNumber nodeNumber, NetworkIdentifier network )
            : base( AVX3Types.UnitType.ACU, unitGUID )
        {
            // Create ACU nodes.
            this.BusGuardianNodeA = base.CreateSingleNetworkNode<ACUBusGuardianNode>( AVX3Types.AppType.ACUBusGuardianNode,
                                                                                      (byte)ACUNodeNumber.BusGuardianA );

            this.BusGuardianNodeB = base.CreateSingleNetworkNode<ACUBusGuardianNode>( AVX3Types.AppType.ACUBusGuardianNode,
                                                                                      (byte)ACUNodeNumber.BusGuardianB );

            this.ControlNode = base.CreateDualNetworkNode<ACUControlNode>( AVX3Types.AppType.ACUControlNode,
                                                                                     (byte)ACUNodeNumber.Control );

            // Link nodes to this unit
            this.BusGuardianNodeA.Unit = this;
            this.BusGuardianNodeB.Unit = this;
            this.ControlNode.Unit = this;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "BusGuardianNodeA" )]
        public ACUBusGuardianNode BusGuardianNodeA { get; set; }

        [XmlElement( "BusGuardianNodeB" )]
        public ACUBusGuardianNode BusGuardianNodeB { get; set; }

        [XmlElement( "ControlNode" )]
        public ACUControlNode ControlNode { get; set; }

        [XmlIgnore()]
        public override int FaultCount => ( this.BusGuardianNodeA.Faults.Count +
                                            this.BusGuardianNodeB.Faults.Count +
                                            this.ControlNode.Faults.Count );


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
    }
}
