using System;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public abstract class HALPort : HALItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public HALPort( UInt16 portNumber )
        {
            this.Port = String.Empty;
            this.Select = "NA";
            this.PortNumber = portNumber;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "port" )]
        public string Port { get; set; }

        [XmlAttribute( "select" )]
        public string Select { get; set; }

        [XmlIgnore()]
        public UInt16 PortNumber { get; set; }
    }
}
