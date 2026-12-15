using HamJet.Data.Utilities;

namespace HamJet.Comms
{
    public class SwigPacker : IPacker
    {
        private readonly NativePacker _implementation;
        private readonly uint _capacity;

        public SwigPacker( uint capacity )
        {
            this.Data = new uint8_tArray( (int)capacity );
            _implementation = new NativePacker( this.Data.cast(), capacity );
            _capacity = capacity;
        }

        public uint8_tArray Data { get; private set; }

        public void Add( uint data, int nbits )
        {
            _implementation.Add( data, (byte)nbits );
        }

        public void AddBigEndian( uint data, int nbits )
        {
            // PENDING: http://hamctl/trac/ticket/9495
            // Implement when needed or when made available in the underlying NativePacker.
            // Big Endian support is not yet available in C++.
            throw new System.NotImplementedException();
        }

        public void AddDouble( double data )
        {
            _implementation.AddDouble( data );
        }

        public void AddFloat( float data )
        {
            _implementation.AddFloat( data );
        }

        public void AddULong( ulong data, int nbits )
        {
            _implementation.AddULong( data, (byte)nbits );
        }

        public void AddULongBigEndian( ulong data, int nbits )
        {
            // PENDING: http://hamctl/trac/ticket/9495
            // Implement when needed or when made available in the underlying NativePacker.
            // Big Endian support is not yet available in C++.
            throw new System.NotImplementedException();
        }

        public uint Capacity()
        {
            return _capacity;
        }

        public void Rewind()
        {
            _implementation.Rewind();
        }

        public uint Size()
        {
            return _implementation.Size();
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
