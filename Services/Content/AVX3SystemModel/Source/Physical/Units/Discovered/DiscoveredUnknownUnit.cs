using System;
using System.Xml.Serialization;
using HamJet.Models.Support;
using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredUnknownUnit : DiscoveredUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredUnknownUnit()
            : base()
        {
        }

        public DiscoveredUnknownUnit( HJTypes.GUID28 unitGUID, HJTypes.NodeNumber nodeNumber, NetworkIdentifier network )
            : base( AVX3Types.UnitType.Unknown, unitGUID )
        {
            // PENDING: Need to guess what the structure of future units may be and add nodes for them here so that
            // when heartbeats come in we don't get the case where a node is not in the node table but there is a
            // corresponding unit in the unit table.
            UnknownNode node = base.CreateSingleNetworkNode<UnknownNode>( AVX3Types.AppType.Unknown, nodeNumber );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public override int FaultCount
        {
            get
            {
                return ( 0 );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
    }
}
