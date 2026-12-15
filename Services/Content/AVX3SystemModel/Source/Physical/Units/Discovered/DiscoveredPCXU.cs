using System.Xml.Serialization;

using HamJet.Models.Support;
using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredPCXU : DiscoveredUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredPCXU()
        {
        }

        public DiscoveredPCXU( HJTypes.GUID28 unitGUID, HJTypes.NodeNumber nodeNumber, NetworkIdentifier network )
            : base( AVX3Types.UnitType.PCXU, unitGUID )
        {
            this.InputOutputNodeA = base.CreateSingleNetworkNode<PCXUInputOutputNode>( AVX3Types.AppType.PCXUInputOutputNode,
                                                                                        (byte)PCXUNodeNumber.InputOutputA );

            this.InputOutputNodeB = base.CreateSingleNetworkNode<PCXUInputOutputNode>( AVX3Types.AppType.PCXUInputOutputNode,
                                                                                        (byte)PCXUNodeNumber.InputOutputB );

            // Link nodes to this unit
            this.InputOutputNodeA.Unit = this;
            this.InputOutputNodeB.Unit = this;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "InputOutputNodeA" )]
        public PCXUInputOutputNode InputOutputNodeA { get; set; }

        [XmlElement( "InputOutputNodeB" )]
        public PCXUInputOutputNode InputOutputNodeB { get; set; }

        [XmlIgnore()]
        public override int FaultCount => ( this.InputOutputNodeA.Faults.Count + this.InputOutputNodeB.Faults.Count );

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
    }
}
