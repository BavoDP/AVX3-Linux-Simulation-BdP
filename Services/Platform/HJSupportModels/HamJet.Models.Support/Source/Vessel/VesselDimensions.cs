using System;
using System.Xml.Serialization;

namespace HamJet.Services.Models.Support.Vessels
{
    public class VesselDimensions
    {
        public VesselDimensions()
        {
            this.Length = 0;
        }

        [XmlElement( "Length" )]
        public double Length { get; set; }
    }
}
