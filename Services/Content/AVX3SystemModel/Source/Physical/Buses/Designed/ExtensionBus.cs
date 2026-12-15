using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ExtensionBus : Bus
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ExtensionBus()
        {
            this.NTUs = new Collection<NTU>();
        }

        public ExtensionBus( NetworkIdentifier network )
        {
            this.Network = network;
            this.NTUs = new Collection<NTU>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Network" )]
        public NetworkIdentifier Network { get; set; }

        [XmlArray( "NTUs" )]
        [XmlArrayItem( "NTU" )]
        public Collection<NTU> NTUs { get; set; }

        [XmlElement( "VCU" )]
        public UnitReference VCU { get; set; }
    }
}