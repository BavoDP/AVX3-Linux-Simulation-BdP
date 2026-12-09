using System;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public abstract class CommsPort : HALPort
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public CommsPort( UInt16 portNumber )
            : base( portNumber )
        {
            this.Method = CommsMethod.Interrupt;
            this.TransferMode = CommsTransferMode.FullDuplex;
            this.DataLength = default( UInt32 );
            this.Endianness = CommsEndianness.LSBitFirst;
            this.ClockMode = default( UInt32 );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "method" )]
        public CommsMethod Method { get; set; }

        [XmlAttribute( "transfermode" )]
        public CommsTransferMode TransferMode { get; set; }

        [XmlAttribute( "datalength" )]
        public UInt32 DataLength { get; set; }

        [XmlAttribute( "endianness" )]
        public CommsEndianness Endianness { get; set; }

        [XmlAttribute( "clockmode" )]
        public UInt32 ClockMode { get; set; }
    }
}
