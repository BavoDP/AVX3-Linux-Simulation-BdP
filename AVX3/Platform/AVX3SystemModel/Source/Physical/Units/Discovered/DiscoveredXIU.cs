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
    public class DiscoveredXIU : DiscoveredUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredXIU()
            : base()
        {
        }

        public DiscoveredXIU(HJTypes.GUID28 unitGUID, HJTypes.NodeNumber nodeNumber, NetworkIdentifier network )
            : base( AVX3Types.UnitType.XIU, unitGUID )
        {
            // Create XIU nodes.
            this.BusGuardianNodeA = base.CreateSingleNetworkNode<XIUBusGuardianNode>( AVX3Types.AppType.XIUBusGuardianNode,
                                                                                      (byte)XIUNodeNumber.BusGuardianA );

            this.BusGuardianNodeB = base.CreateSingleNetworkNode<XIUBusGuardianNode>( AVX3Types.AppType.XIUBusGuardianNode,
                                                                                      (byte)XIUNodeNumber.BusGuardianB );

            this.ExternalInterfaceNode = base.CreateDualNetworkNode<XIUExternalInterfaceNode>( AVX3Types.AppType.XIUExternalInterfaceNode,
                                                                                               (byte)XIUNodeNumber.ExternalInterface );

            // Link nodes to this unit
            this.BusGuardianNodeA.Unit = this;
            this.BusGuardianNodeB.Unit = this;
            this.ExternalInterfaceNode.Unit = this;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "BusGuardianNodeA" )]
        public XIUBusGuardianNode BusGuardianNodeA { get; set; }

        [XmlElement( "BusGuardianNodeB" )]
        public XIUBusGuardianNode BusGuardianNodeB { get; set; }

        [XmlElement( "ExternalInterfaceNode" )]
        public XIUExternalInterfaceNode ExternalInterfaceNode { get; set; }

        [XmlIgnore()]
        public override int FaultCount => ( this.BusGuardianNodeA.Faults.Count +
                                            this.BusGuardianNodeB.Faults.Count +
                                            this.ExternalInterfaceNode.Faults.Count );


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////


        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////

    }
}
