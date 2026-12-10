/// Protocol level IPCTypes formats definition, version 0.0,
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.cs.tmpl -o ./Interface/IPCTypes/Types.cs -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

using System;
using System.ComponentModel;

using HamJet.Data.Utilities;

namespace HamJet.Types.IPCTypes
{
    // Type Helpers
    public static class TypeHelpers
    {
        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public static bool IsValid( object value )
        {
            bool isValid = true;

            if ( value is HamJet.Types.IPCTypes.FrameType myFrameType )
            {
                isValid = HamJet.Types.IPCTypes.TypeHelpers.IsValid( myFrameType );
            }

            return isValid;
        }

        public static bool IsInRange( object value )
        {
            bool isInRange = true;

            if ( value is HamJet.Types.IPCTypes.FrameType myFrameType )
            {
                isInRange = HamJet.Types.IPCTypes.TypeHelpers.IsInRange( myFrameType );
            }
            return isInRange;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private static bool IsValid( HamJet.Types.IPCTypes.FrameType myFrameType )
        {
            switch ( myFrameType )
            {
                case FrameType.DataFrame:
                case FrameType.Break:
                case FrameType.Idle:
                case FrameType.RTS:
                case FrameType.CTS:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.IPCTypes.FrameType myFrameType )
        {
            switch ( myFrameType )
            {
                case FrameType.DataFrame:
                case FrameType.Break:
                case FrameType.Idle:
                case FrameType.RTS:
                case FrameType.CTS:
                    return true;
                default:
                    return false;
            }
        }

    }

    // Enums

    // The UART-specific type of the message. Allows line and modem control messages to be sent.
    public enum FrameType : uint
    {
        [Description("DataFrame")]
        // 0x0
        DataFrame = 0,
        [Description("Break")]
        Break = 1,
        [Description("Idle")]
        Idle = 2,
        [Description("RTS")]
        RTS = 3,
        [Description("CTS")]
        CTS = 4,
    };

    public static class FrameTypeExtensions
    {
        public static string ToString(this FrameType entry)
        {
            switch (entry)
            {
                case FrameType.DataFrame:
                    return "DataFrame";
                case FrameType.Break:
                    return "Break";
                case FrameType.Idle:
                    return "Idle";
                case FrameType.RTS:
                    return "RTS";
                case FrameType.CTS:
                    return "CTS";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }



// Structs


    // Type Metadata:
    public static class FrameTypeMetadata
    {
        public const uint Width = 8;
    }

}

// Serialisation (Pack and Unpack) Extensions:
namespace HamJet.Data.Utilities
{
    public static class IPCTypesSerialisationExtensions
    {
        public static void PackInto( this HamJet.Types.IPCTypes.FrameType value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.IPCTypes.FrameType value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.IPCTypes.FrameType)( newValue );
        }

     }
}

