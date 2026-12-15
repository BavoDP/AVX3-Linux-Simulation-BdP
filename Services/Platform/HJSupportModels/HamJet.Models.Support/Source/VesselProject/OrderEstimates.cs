using System;
using System.Xml.Serialization;

namespace HamJet.Models.Support.VesselProjects
{
    public class OrderEstimates : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public OrderEstimates()
        {
            this.VesselCount = new IntegerDataValue();
            this.VesselsPerYear = new IntegerDataValue();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        [XmlElement("VesselCount")]
        public IntegerDataValue VesselCount { get; set; }

        [XmlElement("VesselsPerYear")]
        public IntegerDataValue VesselsPerYear { get; set; }
    }
}
