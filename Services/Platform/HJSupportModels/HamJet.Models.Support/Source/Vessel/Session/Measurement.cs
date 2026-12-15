using System;
using System.Xml.Serialization;

namespace HamJet.Models.Support
{
    public class Measurement : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public Measurement()
        {
            this.Reset();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "IsCaptured" )]
        public bool IsCaptured { get; set; }

        [XmlElement( "Value" )]
        public double Value { get; set; }

        [XmlElement( "Adjustment" )]
        public double Adjustment { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void Reset()
        {
            this.IsCaptured = false;
            this.Value = Double.NaN;
            this.Adjustment = 0;
        }
    }
}
