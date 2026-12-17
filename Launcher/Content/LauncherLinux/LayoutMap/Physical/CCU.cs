using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;


namespace HamJet.Models.SystemModels.AVX3
{
    public class CCU : Unit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public CCU()
        {
            this.Battery1Cables = new Collection<Cable>();
            this.Battery2Cables = new Collection<Cable>();
            this.EngineCables = new Collection<Cable>();
            this.GearboxCables = new Collection<Cable>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "PropulsionLineLocation" )]
        public string PropulsionLineLocation { get; set; }

        [XmlElement( "CrossBus0" )]
        public string CrossBus0 { get; set; }

        [XmlElement( "CrossBus1" )]
        public string CrossBus1 { get; set; }

        [XmlArray( "Battery1Cables" )]
        [XmlArrayItem( "Cable" )]
        public Collection<Cable> Battery1Cables { get; set; }

        [XmlArray( "Battery2Cables" )]
        [XmlArrayItem( "Cable" )]
        public Collection<Cable> Battery2Cables { get; set; }

        [XmlArray( "EngineCables" )]
        [XmlArrayItem( "Cable" )]
        public Collection<Cable> EngineCables { get; set; }

        [XmlArray( "GearboxCables" )]
        [XmlArrayItem( "Cable" )]
        public Collection<Cable> GearboxCables { get; set; }


        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
    }
}
