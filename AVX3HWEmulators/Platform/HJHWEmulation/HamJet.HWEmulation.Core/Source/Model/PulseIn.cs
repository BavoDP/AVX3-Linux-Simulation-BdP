using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class PulseIn : HALPort
    {
        private static UInt16 _PulseInPortCount = 0;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public PulseIn()
            : base( _PulseInPortCount++ )
        {
            this.Channels = new Collection<PulseInChannel>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "channel" )]
        public Collection<PulseInChannel> Channels { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public static void ResetPortCount()
        {
            _PulseInPortCount = 0;
        }
    }
}
