/// A simple little-endian stream unpacker.
///
/// Follows the same logic as the C++ version
/// Very basic and quite slow. "To be replaced."
///
/// NOTE: Check the C++ and Python implementations when there is a functional change or a bug fix.

using System;
using System.Diagnostics;

namespace HamJet.Data.Utilities
{
    public class Unpacker : IUnpacker
    {
        readonly byte[] _data;
        // Length in bytes
        readonly int _length;
        // Bit index
        int _index;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public Unpacker( byte[] data )
        {
            _data = data;
            _length = data.Length;
            _index = 0;
        }

        public Unpacker( byte[] data, int length )
        {
            _data = data;
            _length = Math.Min( data.Length, length );
            _index = 0;
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        /// Unpack the specified number of bits as an unsigned 32-bit integer.
        /// Throws IndexOutOfRangeException if you try and read past the
        /// end of the available data.
        ///
        public uint Get( int nbits )
        {
            Debug.Assert( nbits > 0 && nbits <= 32 );

            uint ret = 0;
            int offset = 0;

            // A very simple implementation. Will do byte at a time (or part thereof) unpacking when possible,
            // otherwise it will do bit at a time until it hits a new byte.
            while ( nbits != 0 )
            {
                if ( _index % 8 == 0 )
                {
                    // Byte at a time optimised path:
                    while ( nbits >= 8 )
                    {
                        // We want at least this whole byte
                        ret |= (uint)( _data[_index / 8] << ( offset ) );
                        _index += 8;
                        offset += 8;
                        nbits -= 8;
                    }
                    // At this point we are either at the start of another byte with less than 8 bits to go or we have all the bits we want
                    if ( nbits != 0 )
                    {
                        // Expecting there to be less than 8 (but not zero) bits to go
                        Debug.Assert( nbits < 8 );
                        ret |= ( (uint)( _data[_index / 8] & ( ( 1 << nbits ) - 1 ) ) << offset );
                        _index += nbits;
                        nbits = 0;
                    }
                }
                else
                {
                    // If we're here this means we haven't hit a byte boundary yet. Set a single bit and move on.
                    byte b = _data[_index / 8];

                    if ( ( b & ( 1 << ( _index % 8 ) ) ) != 0 )
                    {
                        ret |= ( (uint)1 << offset );
                    }

                    offset++;
                    _index++;
                    nbits--;
                }
            }
            return ret;
        }

        public uint GetBigEndian( int nbits )
        {
            // The only difference with the ULong implementation is the difference in integer type width.
            // We are not performing any optimisations so the approaches are identical.
            // In C++ we may do something different for performance reasons, but here we can re-use the ULong one.
            Debug.Assert( nbits > 0 && nbits <= 32 );
            return (uint)GetULongBigEndian( nbits );
        }

        /// Unpack the specified number of bits as an unsigned 32-bit integer.
        /// Throws IndexOutOfRangeException if you try and read past the
        /// end of the available data.
        ///
        public ulong GetULong( int nbits )
        {
            Debug.Assert( nbits > 0 && nbits <= 64 );

            ulong ret = 0;
            int mod = _index % 8;
            int at = _index / 8;

            // Optimise for the nicely-presented data - i.e. when we're on a byte
            // boundary and extracting a whole number of bytes.
            // Note that (x & 7) is a quick way of saying (x % 8)
            if ( mod == 0 && ( nbits & 7 ) == 0 )
            {
                _index += nbits;
                for ( int i = 0; i < ( nbits / 8 ); i++ )
                {
                    ret |= (ulong)_data[at++] << ( i * 8 );
                }
            }
            else if ( nbits <= 32 )
            {
                ret = (ulong)Get( nbits );
            }
            else
            {
                ret = (ulong)Get( 32 );
                ret |= (ulong)Get( nbits - 32 ) << 32;
            }

            return ret;
        }

        public ulong GetULongBigEndian( int nbits )
        {
            Debug.Assert( nbits > 0 && nbits <= 64 );
            // Due to Big Endian values needing discontinuous bit indices (except in certain scenarios),
            // byte at a time optimisation is not performed. Instead simply take 1 bit at a time.
            ulong ret = 0;
            int offset = BitArithmetic.FirstBigEndianBitIndex( nbits );
            int remaining = nbits;
            while ( remaining != 0 )
            {
                byte b = _data[_index / 8];

                if ( ( b & ( 1 << ( _index % 8 ) ) ) != 0 )
                {
                    ret |= ( (ulong)1 << offset );
                }

                offset = BitArithmetic.NextBigEndianBitIndex( offset, nbits );
                _index++;
                remaining--;
            }
            return ret;
        }

        /// Skip the next bits, up to the specified number.
        ///
        public void Skip( int nbits )
        {
            _index += nbits;
        }

        /// Advances to a byte boundary. Doesn't move if already byte-aligned.
        ///
        public void SkipToBoundary()
        {
            _index = ( ( _index + 7 ) / 8 ) * 8;
        }

        /// Return to the start of the stream.
        //
        public void Rewind()
        {
            _index = 0;
        }

        /// The number of BYTES remaining in the stream (rounded UP - so 3 bits remaining returns as 1 byte).
        //
        public int Remaining()
        {
            return _length - _index / 8;
        }

        /// The number of BITS remaining in the stream.
        //
        public int RemainingBits()
        {
            return _length * 8 - _index;
        }

        /// Returns the current position in the stream.
        ///
        public byte Peek()
        {
            return _data[_index / 8];
        }
    }
}
