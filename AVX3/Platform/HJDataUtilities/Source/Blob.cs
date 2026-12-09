using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace HamJet.Data.Utilities
{
    public class Blob
    {
        private byte[] _data = null;

        public Blob() { }

        public Blob( byte[] bytes )
        {
            _data = bytes;
        }

        public void Allocate( uint size )
        {
            _data = new byte[size];
        }

        public void SetByte( uint index, byte value )
        {
            _data[index] = value;
        }

        public byte Byte( uint index ) => _data.ElementAt( (int)index );

        public byte[] Data() => _data;

        public uint Count() => (uint)(_data?.Count() ?? 0);

        public bool IsEmpty() => this.Count() == 0u;
    }
}
