using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;

namespace HamJet.Models.SystemModels.AVX3
{
    public class PropulsionSegment
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public PropulsionSegment()
        {
            this.PCUs = new Collection<PCU>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlArray( "PCUs" )]
        [XmlArrayItem( "PCU" )]
        public Collection<PCU> PCUs { get; set; }
    }
}


