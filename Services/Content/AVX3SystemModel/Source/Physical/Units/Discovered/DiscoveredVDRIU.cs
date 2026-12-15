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
    public class DiscoveredVDRIU : DiscoveredUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredVDRIU()
            : base()
        {
        }

        public DiscoveredVDRIU( HJTypes.GUID28 unitGUID, HJTypes.NodeNumber nodeNumber, NetworkIdentifier network )
            : base( AVX3Types.UnitType.VDRIU, unitGUID )
        {
            // Create VDRIU nodes.
            this.BusGuardianNodeA = base.CreateSingleNetworkNode<VDRIUBusGuardianNode>( AVX3Types.AppType.VDRIUBusGuardianNode,
                                                                                        (byte)VDRIUNodeNumber.BusGuardianA );

            this.BusGuardianNodeB = base.CreateSingleNetworkNode<VDRIUBusGuardianNode>( AVX3Types.AppType.VDRIUBusGuardianNode,
                                                                                        (byte)VDRIUNodeNumber.BusGuardianB );

            this.ExternalInterfaceNode = base.CreateDualNetworkNode<VDRIUExternalInterfaceNode>( AVX3Types.AppType.VDRIUExternalInterfaceNode,
                                                                                                 (byte)VDRIUNodeNumber.ExternalInterface );

            // Link nodes to this unit
            this.BusGuardianNodeA.Unit = this;
            this.BusGuardianNodeB.Unit = this;
            this.ExternalInterfaceNode.Unit = this;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "BusGuardianNodeA" )]
        public VDRIUBusGuardianNode BusGuardianNodeA { get; set; }

        [XmlElement( "BusGuardianNodeB" )]
        public VDRIUBusGuardianNode BusGuardianNodeB { get; set; }

        [XmlElement( "ExternalInterfaceNode" )]
        public VDRIUExternalInterfaceNode ExternalInterfaceNode { get; set; }

        [XmlIgnore()]
        public override int FaultCount => ( this.BusGuardianNodeA.Faults.Count +
                                            this.BusGuardianNodeB.Faults.Count +
                                            this.ExternalInterfaceNode.Faults.Count );

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
    }
}
