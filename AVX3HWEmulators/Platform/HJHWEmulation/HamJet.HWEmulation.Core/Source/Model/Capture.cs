using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class Capture : HALPort
    {
        private static UInt16 _capturePortCount = 0;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public Capture()
            : base( _capturePortCount++ )
        {
            this.Channels = new Collection<CaptureChannel>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "channel" )]
        public Collection<CaptureChannel> Channels { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public static void ResetPortCount()
        {
            _capturePortCount = 0;
        }
    }
}
