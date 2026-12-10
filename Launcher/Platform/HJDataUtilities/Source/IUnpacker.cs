using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace HamJet.Data.Utilities
{
    // `Get...` methods without `BigEndian` unpack values from a byte buffer in a little endian byte order.
    // The `BigEndian` methods instead pack values in a big endian byte order format.
    // The ordering of individual bits within each byte is always the same.
    // It is assumed that this code is always running on a little endian platform.
    public interface IUnpacker
    {
        uint Get( int nbits );
        uint GetBigEndian( int nbits );
        ulong GetULong( int nbits );
        ulong GetULongBigEndian( int nbits );
        int Remaining();
        void Rewind();
        void Skip( int nbits );
        void SkipToBoundary();
    }
}
