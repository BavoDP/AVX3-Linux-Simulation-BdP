using System;
using System.Xml.Serialization;
using System.Collections.Concurrent;
using System.Collections.ObjectModel;
using System.Collections.Generic;

using HamJet.Diagnostics.App;
using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredXCIU : DiscoveredUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredXCIU()
            : base()
        {
        }

        public DiscoveredXCIU( HJTypes.GUID28 unitGUID, HJTypes.NodeNumber nodeNumber, NetworkIdentifier network )
            : base( AVX3Types.UnitType.XCIU, unitGUID )
        {
            // Create XCIU nodes.
            this.BusGuardianNodeA = base.CreateSingleNetworkNode<XCIUBusGuardianNode>( AVX3Types.AppType.XCIUBusGuardianNode,
                                                                                       (byte)XCIUNodeNumber.BusGuardianA );

            this.BusGuardianNodeB = base.CreateSingleNetworkNode<XCIUBusGuardianNode>( AVX3Types.AppType.XCIUBusGuardianNode,
                                                                                       (byte)XCIUNodeNumber.BusGuardianB );

            this.ControlInterfaceNode = base.CreateDualNetworkNode<XCIUControlInterfaceNode>( AVX3Types.AppType.XCIUControlInterfaceNode,
                                                                                              (byte)XCIUNodeNumber.ControlInterface );

            // Link nodes to this unit
            this.BusGuardianNodeA.Unit = this;
            this.BusGuardianNodeB.Unit = this;
            this.ControlInterfaceNode.Unit = this;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "BusGuardianNodeA" )]
        public XCIUBusGuardianNode BusGuardianNodeA { get; set; }

        [XmlElement( "BusGuardianNodeB" )]
        public XCIUBusGuardianNode BusGuardianNodeB { get; set; }

        [XmlElement( "ControlInterfaceNode" )]
        public XCIUControlInterfaceNode ControlInterfaceNode { get; set; }

        [XmlIgnore()]
        public override int FaultCount => ( this.BusGuardianNodeA.Faults.Count +
                                            this.BusGuardianNodeB.Faults.Count +
                                            this.ControlInterfaceNode.Faults.Count );

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
    }
}
