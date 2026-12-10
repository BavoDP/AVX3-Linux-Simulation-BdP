/// A simple little-endian stream packer.
/// Based on the C++ version
///
/// NOTE: Check the C++ and Python implementations when there is a functional change or a bug fix.
///

using System.Diagnostics;
using System;

namespace HamJet.Data.Utilities
{
    public class Packer : IPacker
    {
        private byte[] _into;
        private int _index;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public Packer( byte[] into )
        {
            _into = into;
            _index = 0;
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void Add( uint data, int nbits )
        {
            Debug.Assert( nbits > 0 && nbits <= 32 );

            byte mask = (byte)( 1 << ( _index % 8 ) );

            while ( nbits != 0 )
            {
                if ( ( _index % 8 ) == 0 )
                {
                    // take the opportunity to fast pack any full bytes we have (byte at a time instead of bit)
                    while ( nbits >= 8 )
                    {
                        _into[_index / 8] = (byte)( data & 0xFF );
                        data >>= 8;
                        nbits -= 8;
                        _index += 8;
                    }
                    // don't keep going if we're done
                    if ( nbits == 0 )
                    {
                        break;
                    }
                    // initialise the byte and mask for packing the rest
                    _into[_index / 8] = 0;
                    mask = 1;
                }

                if ( ( data & 1 ) != 0 )
                {
                    _into[_index / 8] |= mask;
                }

                nbits--;
                _index++;

                mask <<= 1;
                data >>= 1;
            }
        }

        public void AddBigEndian( uint data, int nbits )
        {
            // The only difference with the ULong implementation is the difference in integer type width.
            // We are not performing any optimisations so the approaches are identical.
            // In C++ we may do something different for performance reasons, but here we can re-use the ULong one.
            Debug.Assert( nbits > 0 && nbits <= 32 );
            AddULongBigEndian( data, nbits );
        }

        public void AddRange( byte[] data, int count )
        {
            this.AddRange( data.AsSpan( 0, count ) );
        }

        public void AddRange( Span<byte> data )
        {
            Debug.Assert( _index % 8 == 0 );
            if ( data.Length > 0 )
            {
                Debug.Assert( !data.IsEmpty );
                for ( var i = 0; i < data.Length; i++ )
                {
                    _into[_index / 8] = data[i];
                    _index += 8;
                }
            }
        }

        public void AddULong( ulong data, int nbits )
        {
            Debug.Assert( nbits > 0 && nbits <= 64 );

            if ( nbits <= 32 )
            {
                Add( Convert.ToUInt32( data ), nbits );
            }
            else
            {
                Add( Convert.ToUInt32( data & 0xFFFFFFFF ), 32 );
                Add( Convert.ToUInt32( data >> 32 ), nbits - 32 );
            }
        }

        public void AddULongBigEndian( ulong data, int nbits )
        {
            Debug.Assert( nbits > 0 && nbits <= 64 );
            // Due to Big Endian values needing discontinuous bit indices (except in certain scenarios),
            // byte at a time optimisation is not performed. Instead simply take 1 bit at a time.
            var offset = BitArithmetic.FirstBigEndianBitIndex( nbits );
            for ( int i = 0; i < nbits; i++ )
            {
                int bitIndexInByte = _index % 8;
                _into[_index++ / 8] |= ( ( data & ( 1ul << offset ) ) != 0 ) ?
                                       (byte)( 0b1 << bitIndexInByte ) :
                                       (byte)0b0;
                offset = BitArithmetic.NextBigEndianBitIndex( offset, nbits );
            }
        }

        public void AddFloat( float data )
        {
            this.Add( BitConverter.ToUInt32( BitConverter.GetBytes( data ), 0 ), 32 );
        }

        public void AddDouble( double data )
        {
            this.AddULong( BitConverter.ToUInt64( BitConverter.GetBytes( data ), 0 ), 64 );
        }

        public void Skip( int nbits )
        {
            while ( nbits > 32 )
            {
                Add( uint.MaxValue, 32 );
                nbits -= 32;
            }
            Add( uint.MaxValue, nbits );
        }

        public void SkipToBoundary()
        {
            if ( ( _index % 8 ) == 0 )
            {
                // Already aligned
            }
            else
            {
                Add( uint.MaxValue, 8 - ( _index % 8 ) );
            }
        }

        public uint Size()
        {
            return (uint)( ( _index + 7 ) / 8 );
        }

        public uint Capacity()
        {
            return (uint)_into.Length;
        }

        public void Rewind()
        {
            _index = 0;
        }
    }
}