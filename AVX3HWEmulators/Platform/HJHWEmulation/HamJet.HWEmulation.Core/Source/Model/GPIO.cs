using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class GPIO : HALPort
    {
        private static UInt16 _gpioPortCount = 0;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public GPIO()
            : base( _gpioPortCount++ )
        {
            this.Type = GPIOType.Internal;
            this.Channels = new Collection<GPIOChannel>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "type" )]
        public GPIOType Type { get; set; }

        [XmlElement( "channel" )]
        public Collection<GPIOChannel> Channels { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public static void ResetPortCount()
        {
            _gpioPortCount = 0;
        }
    }
}
