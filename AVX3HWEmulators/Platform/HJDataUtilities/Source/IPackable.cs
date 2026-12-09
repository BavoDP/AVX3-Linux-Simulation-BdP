
using System;

namespace HamJet.Data.Utilities
{
    // Note that this has the same name but is a different interface to the 'old' IPackables (both of them!)
    // Take care when mixing and matching released .dlls
    public interface IPackable
    {
        /// @return  The total encoded size of this object in bytes.
        uint EncodedSize();

        /// Decode the object using the IUnpacker implementation provided.
        ///
        /// @param unpacker The IUnpacker instance to use to deserialise
        /// @return whether the unpack succeeded. In the case where it does not succeed the object will not be modified.
        ///
        bool Unpack( IUnpacker unpacker );

        /// Pack the fields into bytes, using the IPacker implementation provided.
        ///
        /// @param packer The IPacker instance to use to serialise
        ///
        /// @return  The number of bytes encoded into the buffer.
        ///
        uint Pack( IPacker packer );
    }

    public static class IPackableExtensions
    {
        public static byte[] ToBytes<T>( this T message ) where T : IPackable
        {
            byte[] buffer = new byte[message.EncodedSize()];
            message.Pack( new Packer( buffer ) );
            return buffer;
        }
    }
}
