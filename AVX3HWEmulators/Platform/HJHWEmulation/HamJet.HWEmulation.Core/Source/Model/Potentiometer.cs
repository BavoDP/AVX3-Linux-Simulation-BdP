using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class Potentiometer : HALPort
    {
        private static UInt16 _potPortCount;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public Potentiometer()
            : base( _potPortCount++ )
        {
            this.Channels = new Collection<PotentiometerChannel>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "type" )]
        public PotentiometerType Type { get; set; }

        [XmlElement( "channel" )]
        public Collection<PotentiometerChannel> Channels { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public static void ResetPortCount()
        {
            _potPortCount = 0;
        }
    }
}
