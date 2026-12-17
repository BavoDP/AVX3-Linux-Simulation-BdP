using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;

namespace HamJet.Models.SystemModels.AVX3
{
    public class RingBus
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

    }
}
