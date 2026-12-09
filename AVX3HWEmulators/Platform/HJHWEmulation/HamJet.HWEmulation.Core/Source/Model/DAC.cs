using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class DAC : HALPort
    {
        private static UInt16 _dacPortCount;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public DAC()
            : base( _dacPortCount++ )
        {
            this.Channels = new Collection<DACChannel>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "type" )]
        public DACType Type { get; set; }

        [XmlElement( "channel" )]
        public Collection<DACChannel> Channels { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public static void ResetPortCount()
        {
            _dacPortCount = 0;
        }
    }
}
