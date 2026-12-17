using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ExtensionBus
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ExtensionBus()
        {
            this.NTUs = new Collection<NTU>();
        }

        public ExtensionBus( String network )
        {
            this.Network = network;
            this.NTUs = new Collection<NTU>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Network" )]
        public String Network { get; set; }

        [XmlArray( "NTUs" )]
        [XmlArrayItem( "NTU" )]
        public Collection<NTU> NTUs { get; set; }

        [XmlElement( "VCU" )]
        public String VCU { get; set; }
    }
}