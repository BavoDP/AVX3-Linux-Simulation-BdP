using System.Xml.Serialization;

using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredMBU : DiscoveredUnit, ICentreableThreeAxisUnit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredMBU()
            : base()
        {
        }

        public DiscoveredMBU( HJTypes.GUID28 unitGUID, HJTypes.NodeNumber nodeNumber, NetworkIdentifier network )
            : base( AVX3Types.UnitType.MBU, unitGUID )
        {
            // Create MBU nodes.
            this.ConsoleNodeA = base.CreateSingleNetworkNode<MBUConsoleNode>( AVX3Types.AppType.MBUConsoleNode,
                                                                              (byte)MBUNodeNumber.ConsoleA );

            this.ConsoleNodeB = base.CreateSingleNetworkNode<MBUConsoleNode>( AVX3Types.AppType.MBUConsoleNode,
                                                                              (byte)MBUNodeNumber.ConsoleB );

            // Link nodes to this unit
            this.ConsoleNodeA.Unit = this;
            this.ConsoleNodeB.Unit = this;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "ConsoleNodeA" )]
        public MBUConsoleNode ConsoleNodeA { get; set; }

        [XmlElement( "ConsoleNodeB" )]
        public MBUConsoleNode ConsoleNodeB { get; set; }

        [XmlIgnore()]
        public override int FaultCount => ( this.ConsoleNodeA.Faults.Count + this.ConsoleNodeB.Faults.Count );

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public bool IsCentred( double threeAxisDeadbandPercent )
        {
            return ThreeAxisNodeInputs.AreCentred( this.ConsoleNodeA.ThreeAxisNodeInputs,
                                                   this.ConsoleNodeB.ThreeAxisNodeInputs,
                                                   threeAxisDeadbandPercent );
        }
    }
}

