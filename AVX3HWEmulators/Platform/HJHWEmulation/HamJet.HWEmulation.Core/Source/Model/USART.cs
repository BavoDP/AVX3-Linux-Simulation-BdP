using System;
using System.Collections.Generic;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class USART : CommsPort
    {
        private static UInt16 _usartPortCount = 0;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public USART()
            : base( _usartPortCount++ )
        {
            base.Endianness = CommsEndianness.LSBitFirst;
            // Default DataLength is 8
            base.DataLength = 8;

            this.Type = default( UInt32 );
            this.Mode = USARTMode.Asynchronous;
            this.Baud = default( UInt32 );
            this.StopBits = 1;
            this.Parity = USARTParity.Off;
            this.ClockLastBit = USARTClockLastBit.Disabled;
            this.RXBuffer = new List<Byte>();
            this.TXBuffer = new List<Byte>();
        }

        public event EventHandler DataReceivedEvent;

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "type" )]
        public USARTType Type { get; set; }

        [XmlAttribute( "mode" )]
        public USARTMode Mode { get; set; }

        [XmlAttribute( "baud" )]
        public UInt32 Baud { get; set; }

        [XmlAttribute( "stopbits" )]
        public UInt32 StopBits { get; set; }

        [XmlAttribute( "parity" )]
        public USARTParity Parity { get; set; }

        [XmlAttribute( "clocklastbit" )]
        public USARTClockLastBit ClockLastBit { get; set; }

        [XmlIgnore()]
        public List<Byte> RXBuffer { get; private set; }
        [XmlIgnore()]
        public List<Byte> TXBuffer { get; private set; }
        [XmlIgnore()]
        public const int TXBufferFlushSize = 8;

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void AddBytesToRXBuffer( byte[] bytes)
        {
            // Note - if nothing is set up to handle the DataReceivedEvent, the RXBuffer will never get emptied
            // so don't fill it
            if (this.DataReceivedEvent != null)
            {
                this.RXBuffer.AddRange( bytes );
                this.DataReceivedEvent(this, new EventArgs());
            }
        }

        public void AddBytesToTXBuffer( byte[] bytes )
        {
            this.TXBuffer.AddRange( bytes );
            base.SignalPropertyChanged("TXBuffer");
        }



        public void AddByteToRXBuffer( Byte b )
        {
            // Note - if nothing is set up to handle the DataRecievedEvent, the RXBuffer will never get emptied
            // so don't fill it
            if (this.DataReceivedEvent != null)
            {
                this.RXBuffer.Add(b);
            }
        }

        public void SignalNewRXData()
        {
            if (this.DataReceivedEvent != null)
            {
                this.DataReceivedEvent(this, new EventArgs());
            }
        }

        public void AddByteToTXBuffer(Byte b)
        {
            this.TXBuffer.Add(b);
            if (this.TXBuffer.Count >= TXBufferFlushSize)
            {
                FlushTXBuffer();
            }
        }

        public void FlushTXBuffer()
        {
            base.SignalPropertyChanged("TXBuffer");
        }


        public static void ResetPortCount()
        {
            _usartPortCount = 0;
        }
    }
}
