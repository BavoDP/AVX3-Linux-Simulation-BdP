using System;
using System.Linq;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class CrossBus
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
            this.CrossSegment = string.Empty;
            this.NTUs = new Collection<string>();
            this.CCUs = new Collection<string>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement("Instance")]
        public int Instance { get; set; }

        [XmlElement( "CrossSegment" )]
        public String CrossSegment { get; set; }

        [XmlArray( "NTUs" )]
        [XmlArrayItem( "NTU" )]
        public Collection<String> NTUs { get; set; }


        [XmlArray( "CCUs" )]
        [XmlArrayItem( "CCU" )]
        public Collection<String> CCUs { get; set; }


        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
    }
}
