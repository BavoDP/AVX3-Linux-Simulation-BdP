using System;
using System.ComponentModel;

namespace HamJet.Models.Support.Vessels
{
    public enum UnitsOfDisplacement
    {
        Kilogram = 0,

        [Description( "Tonne (metric)" )]
        Tonne = 1,

        Pound = 2,

        [Description("Ton (UK/Short)")]
        UKTon = 3,

        [Description( "Ton (US/Long)" )]
        USTon = 4
    }

    public static class UnitsOfDisplacementHelper
    {
        /// <summary>
        /// Returns the short units description
        /// </summary>
        public static string Abreviation(this UnitsOfDisplacement displacement)
        {
            switch(displacement)
            {
                case UnitsOfDisplacement.Kilogram:  return "kg";
                case UnitsOfDisplacement.Tonne:     return "t";
                case UnitsOfDisplacement.Pound:     return "lb";
                case UnitsOfDisplacement.UKTon:     return "s-ton";
                case UnitsOfDisplacement.USTon:     return "l-ton";
            }

            throw new NotImplementedException();
        }
    }
}
