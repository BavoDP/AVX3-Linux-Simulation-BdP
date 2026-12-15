/// Base functions and constants used by all NIL (NIL isn't LIN) protocol
/// implementations.
///

using System;

namespace HamJet.Protocols.BaseProtocol
{
    // Called NILMessage so at not to name-conflict with the swigged, cpp version, NILFrame
    public class NILMessage
    {
        /// Create a new NIL frame
        ///
        public NILMessage()
        {
            this.Tunnel = TunnelType.TunnelAll;
        }

        public enum TunnelType
        {
            TunnelNone = 0x00,
            TunnelA = 0x10,
            TunnelB = 0x20,
            TunnelAll = 0x30,
        };

        public TunnelType Tunnel;
        /// The sequence number of the frame.
        public short SequenceNumber;
        /// The time stamp in ms.
        public uint TimeStamp;
        /// The four byte arbitrator with any other special bits set
        public uint Arbitrator;
        /// Up to 11 bytes of data.  Usually up to 8 bytes due to
        /// carrying CAN frames.
        public Memory<byte> Data;

        // NIL Frame is as follows (with variable Data length):
        // Sync(1) + Ident(1) + SequenceNumber(2) + TimeStamp(4) + Arbitrator[4] + Data[11] + Checksum(1)
        // Synx = 0xAA
        // Ident encodes:
        //     TunnelType - IdentTypeMask,
        //     Length - IdentLengthMask (the number of bytes counted is length of Arbitrator+Data i.e. 4..15), and
        //     Parity - IdentParityMask
        public const int SyncLength = 1;
        public const int IdentLength = 1;
        public const int SequenceLength = 2;
        public const int TimeStampLength = 4;
        public const int ArbitratorLength = 4;
        public const int MaxDataLength = 11;
        public const int ChecksumLength = 1;
        public const int MaxFrameSize = SyncLength + IdentLength + SequenceLength + TimeStampLength + ArbitratorLength + MaxDataLength + ChecksumLength;
        public const int MinFrameSize = SyncLength + IdentLength + SequenceLength + TimeStampLength + ArbitratorLength + ChecksumLength;


        /// The synchronisation byte at the start of each frame
        /// This is the bit-inverted Sync byte from actual LIN as LIN uses a
        /// Sync that is also a valid Ident byte - and that's just silly.
        public const byte SyncByte = 0xAA;
        /// Mask for the parity bits from the identifier byte
        public const byte IdentParityMask = 0xC0;
        /// Mask for the identifier value (excluding parity bits) from the identifier byte
        //public const byte IdentValueMask = 0x3F;
        /// Masks for the length bits from the identifier byte
        /// Note that the SDU event log encoding uses the full identifier value for the length
        public const byte IdentLengthMask = 0x0F;
        /// Masks for the tunnel type bits from the identifier byte
        public const byte IdentTypeMask = 0x30;

        // Maps data bits to data bits with parity
        private static readonly byte[] IdentParityTable = new byte[]
        {
        //  0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
            0x80, 0xC1, 0x42, 0x03, 0xC4, 0x85, 0x06, 0x47,
        //  0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
            0x08, 0x49, 0xCA, 0x8B, 0x4C, 0x0D, 0x8E, 0xCF,
        //  0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
            0x50, 0x11, 0x92, 0xD3, 0x14, 0x55, 0xD6, 0x97,
        //  0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
            0xD8, 0x99, 0x1A, 0x5B, 0x9C, 0xDD, 0x5E, 0x1F,
        //  0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
            0x20, 0x61, 0xE2, 0xA3, 0x64, 0x25, 0xA6, 0xE7,
        //  0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F,
            0xA8, 0xE9, 0x6A, 0x2B, 0xEC, 0xAD, 0x2E, 0x6F,
        //  0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
            0xF0, 0xB1, 0x32, 0x73, 0xB4, 0xF5, 0x76, 0x37,
        //  0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F
            0x78, 0x39, 0xBA, 0xFB, 0x3C, 0x7D, 0xFE, 0xBF
        };

        // Encode this NILFrame into a byte array
        // On entry, index is the location in the into array to place the frame, and
        // On exit, index is the next byte in the into array that is available
        public void Encode( byte[] into, ref int index )
        {
            byte ident = MakeIdent( Data.Length + ArbitratorLength, Tunnel );

            // Sync + Ident + SequenceNumber + TimeStamp + Arbitrator + Data + Checksum
            into[index++] = SyncByte;
            int identIndex = index;
            into[index++] = ident;
            into[index++] = (byte)SequenceNumber;
            into[index++] = (byte)(SequenceNumber >> 8);
            into[index++] = (byte)TimeStamp;
            into[index++] = (byte)(TimeStamp >>  8);
            into[index++] = (byte)(TimeStamp >> 16);
            into[index++] = (byte)(TimeStamp >> 24);
            into[index++] = (byte)Arbitrator;
            into[index++] = (byte)(Arbitrator >>  8);
            into[index++] = (byte)(Arbitrator >> 16);
            into[index++] = (byte)(Arbitrator >> 24);
            foreach( byte b in Data.Span )
            {
                into[index++] = b;
            }
            into[index++] = ComputeHash(into, identIndex, IdentLength + SequenceLength + TimeStampLength + ArbitratorLength + Data.Length);
        }

        private static byte MakeIdent( int length, TunnelType tunnel )
        {
            return IdentParityTable[(byte)tunnel | (length & NILMessage.IdentLengthMask)];
        }

        private static bool CheckIdent( byte ident, out TunnelType tunnel, out int length )
        {
            tunnel = (TunnelType)(ident & NILMessage.IdentTypeMask);
            length = (ident & NILMessage.IdentLengthMask);

            if ( ident != IdentParityTable[ident & ~NILMessage.IdentParityMask] )
            {
                // Parity is wrong
                return false;
            }

            if ( tunnel == TunnelType.TunnelNone )
            {
                // Invalid frame type
                return false;
            }

            if (length < ArbitratorLength)
            {
                // Too short
                return false;
            }

            // We don't need to check for 'too long' here as the 4 bit length mask can only encode 15 == MaxDataLength + ArbitratorLength
            // Ident byte valid
            return true;
        }

        // Decode a NILFrame from a byte array
        // On entry, index is the location in the from array to fetch the frame from, and
        // On exit, index is the next byte in the from array to be decoded
        // Returns a NILFrame, or null when there are no further NILFrames present in the from array
        public static NILMessage Decode( byte[] from, ref int index )
        {
            while ( from.Length > index + MinFrameSize )
            {
                int startIndex = index;
                if ( from[index++] == SyncByte )
                {
                    // Sync + Ident + SequenceNumber + TimeStamp + Arbitrator + Data + Checksum
                    NILMessage frame = new NILMessage();
                    int identIndex = index;
                    byte ident = from[index++];
                    // Note that 'length' here is Arbitrator + Data
                    if ( CheckIdent( ident, out frame.Tunnel, out int length ) &&
                         from.Length >= index + SequenceLength + TimeStampLength + length + ChecksumLength )
                    {
                        frame.SequenceNumber = (short)(from[index++]);
                        frame.SequenceNumber += (short)(from[index++] << 8);
                        frame.TimeStamp = (uint)(from[index++]);
                        frame.TimeStamp += (uint)(from[index++] << 8);
                        frame.TimeStamp += (uint)(from[index++] << 16);
                        frame.TimeStamp += (uint)(from[index++] << 24);
                        frame.Arbitrator = (uint)(from[index++]);
                        frame.Arbitrator += (uint)(from[index++] << 8);
                        frame.Arbitrator += (uint)(from[index++] << 16);
                        frame.Arbitrator += (uint)(from[index++] << 24);
                        int dataLength = length - ArbitratorLength;
                        frame.Data = new Memory<byte>( new byte[dataLength] );
                        for (int i = 0; i < dataLength; )
                        {
                            frame.Data.Span[i++] = from[index++];
                        }
                        byte checksum = from[index++];
                        if (checksum == ComputeHash( from, identIndex, IdentLength + SequenceLength + TimeStampLength + length ))
                        {
                            // Frame is valid - Receive it!
                            return frame;
                        }
                        else
                        {
                            // Frame is invalid - swallow a byte and start looking for Sync again
                            index = startIndex + 1;
                        }
                    }
                    else
                    {
                        // Invalid Ident means the Frame is invalid - swallow a byte and start looking for Sync again
                        index = startIndex + 1;
                    }
                }
            }
            return null;
        }

        private static byte ComputeHash( byte[] data, int startIndex, int length )
        {
            uint checksum = 0;
            for( int i = 0; i < length ; )
            {
                checksum += data[startIndex + i++];
            }

            // LIN Checksum is: "inverted eight bit sum with carry".
            // "Eight bit sum with carry is equivalent to sum all values
            // and subtract 255 every time the sum is greater or equal
            // to 256 (which is not the same as modulo-255 or modulo-256)."

            // This is where we do the tricky stuff... (i.e. do it ONCE).
            // Rather than check and subtract each time a new data gets
            // added, we leave that information in the running total and do
            // a bulk subtract here.
            return (byte)~(checksum + ((checksum + (checksum >> 8)) >> 8));
        }
    };

}
