using System;
using System.Linq;
using System.Collections.ObjectModel;
using System.Xml.Serialization;
using HamJet.Types.AVX3Types;

namespace HamJet.Models.SystemModels.AVX3
{
    public class CrossBus : Bus
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public CrossBus()
        {
            this.InitialiseProperties( -1 );
        }

        public CrossBus( int instance )
        {
            this.InitialiseProperties( instance );
        }

        private void InitialiseProperties( int instance )
        {
            this.Instance = instance;
            this.CrossSegment = new CrossSegment();
            this.NTUs = new Collection<UnitReference>();
            this.CCUs = new Collection<UnitReference>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement("Instance")]
        public int Instance { get; set; }

        [XmlElement( "CrossSegment" )]
        public CrossSegment CrossSegment { get; set; }

        [XmlArray( "NTUs" )]
        [XmlArrayItem( "NTU" )]
        public Collection<UnitReference> NTUs { get; set; }

        [XmlIgnore()]
        public NTU NTU0
        {
            get
            {
                NTU designedNTU0 = null;

                if ( this.NTUs.Count > 0 )
                {
                    designedNTU0 = this.NTUs.ElementAt( 0 ).Item as NTU;
                }

                return designedNTU0;
            }
        }

        [XmlIgnore()]
        public NTU NTU1
        {
            get
            {
                NTU designedNTU1 = null;

                if ( this.NTUs.Count > 1 )
                {
                    designedNTU1 = this.NTUs.ElementAt( 1 ).Item as NTU;
                }

                return designedNTU1;
            }
        }

        [XmlArray( "CCUs" )]
        [XmlArrayItem( "CCU" )]
        public Collection<UnitReference> CCUs { get; set; }

        [XmlIgnore()]
        public CCU CCU0
        {
            get
            {
                CCU designedCCU0 = null;

                if ( this.CCUs.Count > 0 )
                {
                    designedCCU0 = this.CCUs.ElementAt( 0 ).Item as CCU;
                }

                return designedCCU0;
            }
        }

        [XmlIgnore()]
        public CCU CCU1
        {
            get
            {
                CCU designedCCU1 = null;

                if ( this.CCUs.Count > 1 )
                {
                    designedCCU1 = this.CCUs.ElementAt( 1 ).Item as CCU;
                }

                return designedCCU1;
            }
        }

        [XmlIgnore()]
        public NetworkContext NetworkContext
        {
            get
            {
                switch ( this.Instance )
                {
                    case 0:
                        return NetworkContext.Cross0;
                    case 1:
                        return NetworkContext.Cross1;
                    case 2:
                        return NetworkContext.Cross2;
                    case 3:
                        return NetworkContext.Cross3;
                    case 4:
                        return NetworkContext.Cross4;
                    default:
                        return NetworkContext.Error;
                }
            }
        }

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
    }
}
