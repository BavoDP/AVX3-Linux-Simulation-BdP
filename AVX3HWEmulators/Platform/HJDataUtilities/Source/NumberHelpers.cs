using System;

namespace HamJet.Data.Utilities
{
    public static class NumberHelpers
    {
        public static bool IsEven( this int value ) => ( value % 2 == 0 );

        public static bool IsEven( this uint value ) => ( value % 2 == 0 );

        public static bool IsEven( this long value ) => ( value % 2 == 0 );

        public static bool IsEven( this ulong value ) => ( value % 2 == 0 );

        public static bool IsWithinTolerance( double value1, double value2, double tolerance )
        {
            return Math.Abs( value1 - value2 ) <= tolerance;
        }
    }
}
