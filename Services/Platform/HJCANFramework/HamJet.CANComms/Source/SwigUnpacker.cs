using HamJet.Data.Utilities;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace HamJet.Comms
{
    public class SwigUnpacker : IUnpacker
    {
        NativeUnpacker _implementation;

        public SwigUnpacker( SWIGTYPE_p_unsigned_char pdata, uint dataLength )
        {
            _implementation = new NativeUnpacker( pdata, dataLength );
        }

        public uint Get( int nbits )
        {
            return _implementation.Get( (byte)nbits );
        }

        public uint GetBigEndian( int nbits )
        {
            // PENDING: http://hamctl/trac/ticket/9495
            // Implement when needed or when made available in the underlying NativeUnpacker.
            // Big Endian support is not yet available in C++.
            throw new NotImplementedException();
        }

        public ulong GetULong( int nbits )
        {
            return _implementation.GetULong( (byte)nbits );
        }

        public ulong GetULongBigEndian( int nbits )
        {
            // PENDING: http://hamctl/trac/ticket/9495
            // Implement when needed or when made available in the underlying NativeUnpacker.
            // Big Endian support is not yet available in C++.
            throw new NotImplementedException();
        }

        public int Remaining()
        {
            return (int)_implementation.Remaining();
        }

        public void Rewind()
        {
            _implementation.Rewind();
        }

        public void Skip( int nbits )
        {
            _implementation.Skip( (uint)nbits );
        }

        public void SkipToBoundary()
        {
            _implementation.SkipToBoundary();
        }
    }
}
