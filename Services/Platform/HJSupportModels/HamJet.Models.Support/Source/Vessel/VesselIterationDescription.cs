using System;
using System.Xml.Serialization;

namespace HamJet.Models.Support.Vessels
{
    public class VesselIterationDescription : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public VesselIterationDescription()
            : base()
        {
            this.InitialiseProperties();
        }

        private void InitialiseProperties()
        {
            this.Dimensions = new VesselIterationDimensions();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Dimensions" )]
        public VesselIterationDimensions Dimensions { get; set; }

        [XmlElement( "Usage" )]
        public string Usage { get; set; }

        [XmlElement( "HullType" )]
        public string HullType { get; set; }
    }
}
