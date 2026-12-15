using System;
using System.ComponentModel;

namespace HamJet.Models.Support.Vessels
{
    public enum UnitsOfPower
    {
        Kilowatt = 0,

        [Description( "HP (Imperial)" )]
        ImperialHorsePower = 1,

        [Description( "HP (Metric)" )]
        MetricHorsePower = 2
    }

    public static class UnitsOfPowerHelper
    {
        /// <summary>
        /// Returns the short units description
        /// </summary>
        public static string Abreviation( this UnitsOfPower power )
        {
            switch ( power )
            {
                case UnitsOfPower.Kilowatt:             return "kW";
                case UnitsOfPower.ImperialHorsePower:   return "hp (I)";
                case UnitsOfPower.MetricHorsePower:     return "hp (M)";
            }

            throw new NotImplementedException();
        }
    }
}
