using System.Xml.Serialization;

using HJTypes = HamJet.Types.HJTypes;
using AVX3Types = HamJet.Types.AVX3Types;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public abstract class DiscoveredxJU<T> : DiscoveredUnit
        where T : xJUConsoleNode, new()
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DiscoveredxJU()
            : base()
        {
        }

        public DiscoveredxJU( HJTypes.GUID28 unitGUID, HJTypes.NodeNumber nodeNumber, NetworkIdentifier network )
            : base( AVX3Types.UnitType.Unknown, unitGUID )
        {
            // Add nodes to xJU
            this.ConsoleNodeA = base.CreateSingleNetworkNode<T>( AVX3Types.AppType.xJUConsoleNode,
                                                                 ( (byte)xJUNodeNumber.ConsoleA ) );

            this.ConsoleNodeB = base.CreateSingleNetworkNode<T>( AVX3Types.AppType.xJUConsoleNode,
                                                                 ( (byte)xJUNodeNumber.ConsoleB ) );

            // Set unit type
            if ( typeof( T ) == typeof( SJUConsoleNode ) )
            {
                this.UnitType = AVX3Types.UnitType.SJU;
            }
            else if ( typeof( T ) == typeof( MJUConsoleNode ) )
            {
                this.UnitType = AVX3Types.UnitType.MJU;
            }
            else if ( typeof( T ) == typeof( SMJUConsoleNode ) )
            {
                this.UnitType = AVX3Types.UnitType.SMJU;
            }
            else if ( typeof( T ) == typeof( HRJUConsoleNode ) )
            {
                this.UnitType = AVX3Types.UnitType.HRJU;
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
                return ( this.ConsoleNodeA.Faults.Count +
                         this.ConsoleNodeB.Faults.Count );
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

