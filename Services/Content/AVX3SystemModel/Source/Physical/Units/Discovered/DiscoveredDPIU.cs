using System.Xml.Serialization;

using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;
using System;
using HamJet.Diagnostics.App;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredDPIU : DiscoveredUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredDPIU()
            : base()
        {
        }

        public DiscoveredDPIU( HJTypes.GUID28 unitGUID, HJTypes.NodeNumber nodeNumber, NetworkIdentifier network )
            : base( AVX3Types.UnitType.DPIU, unitGUID )
        {
            // Create DPIU nodes
            this.ExternalInterfaceNodeA = base.CreateSingleNetworkNode<DPIUExternalInterfaceNode>( AVX3Types.AppType.DPIUExternalInterfaceNode,
                                                                                                   (byte)DPIUNodeNumber.ExternalInterfaceA );

            this.ExternalInterfaceNodeB = base.CreateSingleNetworkNode<DPIUExternalInterfaceNode>( AVX3Types.AppType.DPIUExternalInterfaceNode,
                                                                                                   (byte)DPIUNodeNumber.ExternalInterfaceB );

            // Link nodes to this unit
            this.ExternalInterfaceNodeA.Unit = this;
            this.ExternalInterfaceNodeB.Unit = this;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "ExternalInterfaceNodeA" )]
        public DPIUExternalInterfaceNode ExternalInterfaceNodeA { get; set; }

        [XmlElement( "ExternalInterfaceNodeB" )]
        public DPIUExternalInterfaceNode ExternalInterfaceNodeB { get; set; }

        [XmlIgnore()]
        public override int FaultCount => this.ExternalInterfaceNodeA.Faults.Count +
                                          this.ExternalInterfaceNodeB.Faults.Count;


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
    }
}
