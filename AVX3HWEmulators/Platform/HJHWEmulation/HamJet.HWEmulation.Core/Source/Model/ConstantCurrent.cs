using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class ConstantCurrent : HALPort
    {
        private static UInt16 _constantCurrentPortCount = 0;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ConstantCurrent()
            : base( _constantCurrentPortCount++ )
        {
            this.Channels = new Collection<ConstantCurrentChannel>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "channel" )]
        public Collection<ConstantCurrentChannel> Channels { get; set; }

        new public string Port { get { return Name; } }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public static void ResetPortCount()
        {
            _constantCurrentPortCount = 0;
        }
    }
}
