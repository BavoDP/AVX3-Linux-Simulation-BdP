using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace HamJet.Data.Utilities
{
    // `Add...` methods without `BigEndian` pack values to a byte buffer in a little endian byte order.
    // The `BigEndian` methods instead  pack values in a big endian byte order format.
    // The ordering of individual bits within each byte is always the same.
    // It is assumed that this code is always running on a little endian platform.
    public interface IPacker
    {
        void Add( uint data, int nbits );
        void AddBigEndian( uint data, int nbits );
        void AddDouble( double data );
        void AddFloat( float data );
        void AddULong( ulong data, int nbits );
        void AddULongBigEndian( ulong data, int nbits );
        uint Size();
        uint Capacity();
        void Skip( int nbits );
        void SkipToBoundary();
        void Rewind();
    }
}
