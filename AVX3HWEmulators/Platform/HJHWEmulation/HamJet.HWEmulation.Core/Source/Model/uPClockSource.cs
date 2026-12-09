using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class uPClockSource : HALItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public uPClockSource()
        {
            this.Clock = default( UInt32 );
            this.SystemClock = default( UInt32 );
            this.Clocks = new Collection<uPClock>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        [XmlAttribute( "clk" )]
        public UInt32 Clock { get; set; }

        [XmlAttribute( "sysclk" )]
        public UInt32 SystemClock { get; set; }

        [XmlElement( "clock" )]
        public Collection<uPClock> Clocks { get; set; }
    }
}
