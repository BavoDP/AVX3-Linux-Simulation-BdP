using System;
using System.Xml.Serialization;

using HamJet.Types.HJTypes;

namespace HamJet.Services.Models.Support.Vessels
{
    public class JetSerialNumber : ModelItem
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public JetSerialNumber()
        {
            this.JetLocation = PropulsionLineLocation.Unknown;
            this.SerialNumber = String.Empty;
        }

        public JetSerialNumber( PropulsionLineLocation jetLocation )
        {
            this.JetLocation = jetLocation;
            this.SerialNumber = String.Empty;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "JetLocation" )]
        public PropulsionLineLocation JetLocation { get; set; }

        [XmlElement( "SerialNumber" )]
        public string SerialNumber { get; set; }
    }
}
