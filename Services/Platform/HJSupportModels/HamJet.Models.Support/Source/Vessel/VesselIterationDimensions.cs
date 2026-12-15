using System;
using System.Xml.Serialization;

namespace HamJet.Models.Support.Vessels
{
    public class VesselIterationDimensions : ModelItem
    {
        public VesselIterationDimensions()
        {
            this.Length = 0;
        }

        [XmlElement( "Length" )]
        public double Length { get; set; }
    }
}
