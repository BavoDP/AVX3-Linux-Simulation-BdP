using System;
using System.Collections.Generic;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class SPI : CommsPort
    {
        // Count of how many ports we have
        private static UInt16 _spiPortCount = 0;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SPI()
            : base( _spiPortCount++ )
        {
            base.Endianness = CommsEndianness.MSBitFirst;

            this.Type = default( UInt32 );
            this.Form = BusForm.Master;
            this.BitRate = default( UInt32 );
            this.CRCMode = SPICRCMode.Disabled;
            this.CRCPolynomial = default( UInt32 );

            this.RXBuffer = new List<Byte>();
            this.RXLengthBuffer = new List<int>();
            this.TXBuffer = new List<Byte>();
        }

        public event EventHandler DataReceivedEvent;

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "type" )]
        public SPIType Type { get; set; }

        [XmlAttribute( "form" )]
        public BusForm Form { get; set; }

        [XmlAttribute( "bitrate" )]
        public UInt32 BitRate { get; set; }

        [XmlAttribute( "crcmode" )]
        public SPICRCMode CRCMode { get; set; }

        [XmlAttribute( "crcpoly" )]
        public UInt32 CRCPolynomial { get; set; }

        [XmlIgnore()]
        public List<Byte> RXBuffer { get; private set; }
        [XmlIgnore()]
        public List<int> RXLengthBuffer { get; private set; }
        [XmlIgnore()]
        public List<Byte> TXBuffer { get; private set; }
        [XmlIgnore()]
        public const int TXBufferFlushSize = 8;

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void AddBytesToRXBuffer( byte[] bytes )
        {
            // Note - if nothing is set up to handle the DataReceivedEvent, the RXBuffer will never get emptied
            // so don't fill it
            if ( this.DataReceivedEvent != null )
            {
                // Records the message
                this.RXBuffer.AddRange( bytes );
                // Records the length of this message
                this.RXLengthBuffer.Add( bytes.Length );


                this.DataReceivedEvent( this, new EventArgs() );
            }
        }

        public void AddBytesToTXBuffer( byte[] bytes )
        {
            this.TXBuffer.AddRange( bytes );
            base.SignalPropertyChanged( "TXBuffer" );
        }

        public void AddByteToRXBuffer( Byte b )
        {
            // Note - if nothing is set up to handle the DataRecievedEvent, the RXBuffer will never get emptied
            // so don't fill it
            if ( this.DataReceivedEvent != null )
            {
                this.RXBuffer.Add( b );
            }
        }

        public void SignalNewRXData()
        {
            if ( this.DataReceivedEvent != null )
            {
                this.DataReceivedEvent( this, new EventArgs() );
            }
        }

        public void AddByteToTXBuffer( Byte b )
        {
            this.TXBuffer.Add( b );
            if ( this.TXBuffer.Count >= TXBufferFlushSize )
            {
                FlushTXBuffer();
            }
        }

        public void FlushTXBuffer()
        {
            base.SignalPropertyChanged( "TXBuffer" );
        }

        public static void ResetPortCount()
        {
            _spiPortCount = 0;
        }
    }
}
