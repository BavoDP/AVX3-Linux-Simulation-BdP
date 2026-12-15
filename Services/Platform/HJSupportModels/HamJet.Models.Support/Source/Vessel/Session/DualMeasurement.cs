using System;
using System.Xml.Serialization;

namespace HamJet.Models.Support
{
    public class DualMeasurement : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public DualMeasurement()
        {
            Reset();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "IsCaptured" )]
        public bool IsCaptured { get; set; }

        [XmlElement( "Value0" )]
        public double Value0 { get; set; }

        [XmlElement( "Value1" )]
        public double Value1 { get; set; }

        [XmlElement( "Adjustment0" )]
        public double Adjustment0 { get; set; }

        [XmlElement( "Adjustment1" )]
        public double Adjustment1 { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void Reset()
        {
            this.IsCaptured = false;
            this.Value0 = default( double );
            this.Value1 = default( double );
            this.Adjustment0 = default( double );
            this.Adjustment1 = default( double );
        }
    }
}
