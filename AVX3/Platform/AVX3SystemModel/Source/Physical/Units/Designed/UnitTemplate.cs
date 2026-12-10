using System;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;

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
            this.UnitType = UnitType.Invalid;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "reference" )]
        public int ReferenceNumber { get; set; }

        [XmlAttribute( "unitType" )]
        public UnitType UnitType { get; set; }

        [XmlIgnore()]
        public string ReferenceKey => Reference.FormatKey( this.UnitType, this.ReferenceNumber );
    }
}