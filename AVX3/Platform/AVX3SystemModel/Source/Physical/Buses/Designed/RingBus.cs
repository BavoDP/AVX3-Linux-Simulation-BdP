using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;

namespace HamJet.Models.SystemModels.AVX3
{
    public class RingBus : Bus
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public RingBus()
        {
            this.VCUs = new Collection<VCU>();

            this.CrossSegment = new CrossSegment();

            this.PropulsionSegment = new PropulsionSegment();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlArray( "VCUs" )]
        [XmlArrayItem( "VCU" )]
        public Collection<VCU> VCUs { get; set; }

        [XmlElement( "CrossSegment" )]
        public CrossSegment CrossSegment { get; set; }

        [XmlElement( "PropulsionSegment" )]
        public PropulsionSegment PropulsionSegment { get; set; }

        [XmlIgnore()]
        public int OperatingPositionUnitCount => this.CrossSegment.OperatingPositionUnitCount;

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void Add( CrossSegment crossSegment )
        {
            foreach ( Unit unit in crossSegment.Units )
            {
                this.CrossSegment.AddUnit( unit );
                unit.BusReference = new BusReference( this );
                this.Cables.Add( new EightCoreCable( DesignedSystem.CrossSegmentCableIdentifier ) );
            }
        }

        public void RemoveCable( string identifier )
        {
            Cable cableToRemove = null;

            // Remove the first cable that matches the identifier
            foreach ( Cable cable in this.Cables )
            {
                if ( cable.Identifier == identifier )
                {
                    cableToRemove = cable;
                    break;
                }
            }

            if ( cableToRemove != null )
            {
                this.Cables.Remove( cableToRemove );
            }
        }
    }
}
