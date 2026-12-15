
using System;

namespace HamJet.Models.Support.Vessels
{
    public enum UnitsOfLength
    {
        Metre = 0,
        Foot = 1
    }

    public static class UnitsOfLengthHelper
    {
        /// <summary>
        /// Returns the short units description
        /// </summary>
        public static string Abreviation( this UnitsOfLength length )
        {
            switch ( length )
            {
                case UnitsOfLength.Metre:   return "m";
                case UnitsOfLength.Foot:    return "ft";
            }

            throw new NotImplementedException();
        }
    }
}
