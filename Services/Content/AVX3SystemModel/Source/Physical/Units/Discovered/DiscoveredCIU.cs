using System.Xml.Serialization;

using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class DiscoveredCIU<T> : DiscoveredUnit
        where T : CIUConsoleNode, new()
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredCIU()
            : base()
        {
        }

        public DiscoveredCIU( HJTypes.GUID28 unitGUID, HJTypes.NodeNumber nodeNumber, NetworkIdentifier network )
            : base( AVX3Types.UnitType.Unknown, unitGUID )
        {
            // Create CIU nodes.
            this.ConsoleNodeA = base.CreateSingleNetworkNode<T>( AVX3Types.AppType.CIUConsoleNode,
                                                                 (byte)CIUNodeNumber.ConsoleA );

            this.ConsoleNodeB = base.CreateSingleNetworkNode<T>( AVX3Types.AppType.CIUConsoleNode,
                                                                 (byte)CIUNodeNumber.ConsoleB );


            // Set unit type
            if (typeof(T) == typeof(HWUConsoleNode))
            {
                this.UnitType = AVX3Types.UnitType.HWU;
            }
            else if (typeof(T) == typeof(HTUConsoleNode))
            {
                this.UnitType = AVX3Types.UnitType.HTU;
            }
            else if (typeof(T) == typeof(HJUConsoleNode))
            {
                this.UnitType = AVX3Types.UnitType.HJU;
            }
            else if (typeof(T) == typeof(DLUConsoleNode))
            {
                this.UnitType = AVX3Types.UnitType.DLU;
            }
            else
            {
                // Should never happen
            }

            // Link nodes to this unit
            this.ConsoleNodeA.Unit = this;
            this.ConsoleNodeB.Unit = this;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "ConsoleNodeA" )]
        public T ConsoleNodeA { get; set; }

        [XmlElement( "ConsoleNodeB" )]
        public T ConsoleNodeB { get; set; }

        [XmlIgnore()]
        public override int FaultCount
        {
            get
            {
                return (this.ConsoleNodeA.Faults.Count +
                        this.ConsoleNodeB.Faults.Count);
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
    }
}

