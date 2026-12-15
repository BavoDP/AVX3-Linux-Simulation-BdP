using System;
using System.Linq;
using System.Diagnostics;


namespace HamJet.Data.Utilities
{
    // ========== NOTE: Ported directly from the C++!!! ==========


    /// Computes the CRC-32 (ST) CRC.
    ///
    /// As used in the STM32 built-in CRC unit.
    /// The polynomial is 0x04C11DB7 with an initial value of 0xFFFFFFFF.
    ///
    /// Note that this is not the CRC-32 used in PPP/Ethernet - the polynomial is the same but the algorithm is not.
    ///
    public class CRC32
    {
        public const UInt32 Seed = 0xFFFFFFFF;
        private const UInt32 _Polynomial = 0x04C11DB7;

        private static readonly Internal.CRCLookupTable _lookupTable = new Internal.CRCLookupTable( _Polynomial, true );

        private UInt32 _hash = Seed;


        /// Create a new CRC instance.
        /// Update later using ComputeHash().
        ///
        public CRC32()
        { }

        /// Create a new CRC instance and update using the given data.
        ///
        public CRC32( byte[] data, uint length, uint skip = 0 )
        {
            ComputeHash( data, length, skip );
        }

        /// Update the CRC with new data.
        ///
        public void ComputeHash( byte[] data, uint length, uint skip = 0 )
        {
            Debug.Assert( skip <= length );
            if ( skip <= length )
            {
                foreach ( byte value in data.Skip( (int)skip ).Take( (int)( length - skip ) ) )
                {
                    _hash = _lookupTable.UpdateHash( _hash, value );
                }
            }
        }

        /// Clear the accumulated CRC.
        ///
        public void Clear()
        {
            _hash = Seed;
        }

        /// The current computed CRC value.
        ///
        public UInt32 Hash()
        {
            return _hash;
        }
        public UInt16 Hash16()
        {
            return (UInt16)_hash;
        }
        public Byte Hash8()
        {
            return (Byte)_hash;
        }

        /// Update the CRC with a 64-bit value.
        /// Use of this function means smaller data types are 0-padded to match the size of a UInt64.
        /// Designed to be SWIG-friendly (???).
        ///
        public void Add( UInt64 value )
        {
            var asBytes = BitConverter.GetBytes( value );
            ComputeHash( asBytes, (uint)asBytes.Length );
        }

        /// Update the CRC with a 32-bit value.
        /// Use of this function means smaller data types are 0-padded to match the size of a UInt32.
        /// Designed to be SWIG-friendly (???).
        ///
        public void Add( UInt32 value )
        {
            var asBytes = BitConverter.GetBytes( value );
            ComputeHash( asBytes, (uint)asBytes.Length );
        }

    }
}
