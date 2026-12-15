using System;

namespace HamJet.Data.Utilities
{
    // Extensions to create a unified interface for using IPackers and IUnpackers to Serialise and Deserialise values,
    // Code-Gen Enums, Types and Structs.
    // Value types are implemented here, and require a width (in bits) to be specified.
    // BaseNumericTypes, Enums, and Structs implement their own member functions.
    public static class SerialisationExtensions
    {
        // Packing:
        // We need to manually specify an overload set here, this cannot be done with Generics:
        public static void PackInto( this bool value, uint width, IPacker packer )
        {
            packer.Add( value ? 1u : 0u, (int)width );
        }

        public static void PackInto( this sbyte value, uint width, IPacker packer )
        {
            BitArithmetic.TwosComplementUInt32( value ).PackInto( width, packer );
        }

        public static void PackInto( this byte value, uint width, IPacker packer )
        {
            packer.Add( value, (int)width );
        }

        public static void PackInto( this short value, uint width, IPacker packer )
        {
            BitArithmetic.TwosComplementUInt32( value ).PackInto( width, packer );
        }

        public static void PackInto( this ushort value, uint width, IPacker packer )
        {
            packer.Add( value, (int)width );
        }

        public static void PackInto( this int value, uint width, IPacker packer )
        {
            BitArithmetic.TwosComplementUInt32( value ).PackInto( width, packer );
        }

        public static void PackInto( this uint value, uint width, IPacker packer )
        {
            packer.Add( value, (int)width );
        }

        public static void PackInto( this long value, uint width, IPacker packer )
        {
            BitArithmetic.TwosComplementUInt64( value ).PackInto( width, packer );
        }

        public static void PackInto( this ulong value, uint width, IPacker packer )
        {
            packer.AddULong( value, (int)width );
        }

        // And again, for big endian values. Note anything less than and including a byte is equivalent.
        public static void PackIntoBigEndian( this bool value, uint width, IPacker packer )
        {
            packer.AddBigEndian( value ? 1u : 0u, (int)width );
        }

        public static void PackIntoBigEndian( this sbyte value, uint width, IPacker packer )
        {
            BitArithmetic.TwosComplementUInt32( value ).PackIntoBigEndian( width, packer );
        }

        public static void PackIntoBigEndian( this byte value, uint width, IPacker packer )
        {
            packer.AddBigEndian( value, (int)width );
        }

        public static void PackIntoBigEndian( this short value, uint width, IPacker packer )
        {
            BitArithmetic.TwosComplementUInt32( value ).PackIntoBigEndian( width, packer );
        }

        public static void PackIntoBigEndian( this ushort value, uint width, IPacker packer )
        {
            packer.AddBigEndian( value, (int)width );
        }

        public static void PackIntoBigEndian( this int value, uint width, IPacker packer )
        {
            BitArithmetic.TwosComplementUInt32( value ).PackIntoBigEndian( width, packer );
        }

        public static void PackIntoBigEndian( this uint value, uint width, IPacker packer )
        {
            packer.AddBigEndian( value, (int)width );
        }

        public static void PackIntoBigEndian( this long value, uint width, IPacker packer )
        {
            BitArithmetic.TwosComplementUInt64( value ).PackIntoBigEndian( width, packer );
        }

        public static void PackIntoBigEndian( this ulong value, uint width, IPacker packer )
        {
            packer.AddULongBigEndian( value, (int)width );
        }

        // Unpacking:
        // We need to manually specify an overload set here, this cannot be done with Generics:
        public static void UnpackFrom( this ref bool value, uint width, IUnpacker unpacker )
        {
            value = UnpackFromUnsigned( width, unpacker ) != 0;
        }

        public static void UnpackFrom( this ref sbyte value, uint width, IUnpacker unpacker )
        {
            value = (sbyte)UnpackFromSigned( width, unpacker );
        }

        public static void UnpackFrom( this ref byte value, uint width, IUnpacker unpacker )
        {
            value = (byte)UnpackFromUnsigned( width, unpacker );
        }

        public static void UnpackFrom( this ref short value, uint width, IUnpacker unpacker )
        {
            value = (short)UnpackFromSigned( width, unpacker );
        }

        public static void UnpackFrom( this ref ushort value, uint width, IUnpacker unpacker )
        {
            value = (ushort)UnpackFromUnsigned( width, unpacker );
        }

        public static void UnpackFrom( this ref int value, uint width, IUnpacker unpacker )
        {
            value = (int)UnpackFromSigned( width, unpacker );
        }

        public static void UnpackFrom( this ref uint value, uint width, IUnpacker unpacker )
        {
            value = (uint)UnpackFromUnsigned( width, unpacker );
        }

        public static void UnpackFrom( this ref long value, uint width, IUnpacker unpacker )
        {
            value = UnpackFromSigned( width, unpacker );
        }

        public static void UnpackFrom( this ref ulong value, uint width, IUnpacker unpacker )
        {
            value = UnpackFromUnsigned( width, unpacker );
        }

        // And again, for big endian values:
        public static void UnpackFromBigEndian( this ref bool value, uint width, IUnpacker unpacker )
        {
            value = UnpackFromUnsignedBigEndian( width, unpacker ) != 0;
        }

        public static void UnpackFromBigEndian( this ref sbyte value, uint width, IUnpacker unpacker )
        {
            value = (sbyte)UnpackFromSignedBigEndian( width, unpacker );
        }

        public static void UnpackFromBigEndian( this ref byte value, uint width, IUnpacker unpacker )
        {
            value = (byte)UnpackFromUnsignedBigEndian( width, unpacker );
        }

        public static void UnpackFromBigEndian( this ref short value, uint width, IUnpacker unpacker )
        {
            value = (short)UnpackFromSignedBigEndian( width, unpacker );
        }

        public static void UnpackFromBigEndian( this ref ushort value, uint width, IUnpacker unpacker )
        {
            value = (ushort)UnpackFromUnsignedBigEndian( width, unpacker );
        }

        public static void UnpackFromBigEndian( this ref int value, uint width, IUnpacker unpacker )
        {
            value = (int)UnpackFromSignedBigEndian( width, unpacker );
        }

        public static void UnpackFromBigEndian( this ref uint value, uint width, IUnpacker unpacker )
        {
            value = (uint)UnpackFromUnsignedBigEndian( width, unpacker );
        }

        public static void UnpackFromBigEndian( this ref long value, uint width, IUnpacker unpacker )
        {
            value = UnpackFromSignedBigEndian( width, unpacker );
        }

        public static void UnpackFromBigEndian( this ref ulong value, uint width, IUnpacker unpacker )
        {
            value = UnpackFromUnsignedBigEndian( width, unpacker );
        }

        private static long UnpackFromSigned( uint width, IUnpacker unpacker )
        {
            if ( width > 32 )
            {
                return BitArithmetic.SignExtendUInt64( unpacker.GetULong( (int)width ), (ushort)width );
            }
            else
            {
                return BitArithmetic.SignExtendUInt32( unpacker.Get( (int)width ), (ushort)width );
            }
        }

        private static ulong UnpackFromUnsigned( uint width, IUnpacker unpacker )
        {
            if ( width > 32 )
            {
                return unpacker.GetULong( (int)width );
            }
            else
            {
                return unpacker.Get( (int)width );
            }
        }

        private static long UnpackFromSignedBigEndian( uint width, IUnpacker unpacker )
        {
            if ( width > 32 )
            {
                return BitArithmetic.SignExtendUInt64( unpacker.GetULongBigEndian( (int)width ), (ushort)width );
            }
            else
            {
                return BitArithmetic.SignExtendUInt32( unpacker.GetBigEndian( (int)width ), (ushort)width );
            }
        }

        private static ulong UnpackFromUnsignedBigEndian( uint width, IUnpacker unpacker )
        {
            if ( width > 32 )
            {
                return unpacker.GetULongBigEndian( (int)width );
            }
            else
            {
                return unpacker.GetBigEndian( (int)width );
            }
        }
    }
}
