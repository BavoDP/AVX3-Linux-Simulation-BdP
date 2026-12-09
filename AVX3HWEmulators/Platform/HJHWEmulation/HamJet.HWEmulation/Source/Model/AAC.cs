using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class AAC : HALPort
    {
        private static UInt16 _aacPortCount;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public AAC()
            : base( _aacPortCount++ )
        {
            this.Channels = new Collection<AACChannel>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "address" )]
        public UInt32 Address { get; set; }

        [XmlElement( "channel" )]
        public Collection<AACChannel> Channels { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public static void ResetPortCount()
        {
            _aacPortCount = 0;
        }
    }
}

