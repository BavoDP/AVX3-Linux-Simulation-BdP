using System;
using System.Xml.Serialization;


namespace HamJet.Models.SystemModels.AVX3
{
    public class UnitTemplate
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public UnitTemplate()
        {
            this.ReferenceNumber = -1;
            this.UnitType = "Invalid";
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "reference" )]
        public int ReferenceNumber { get; set; }

        [XmlAttribute( "unitType" )]
        public String UnitType { get; set; }

    }
}