using System;

namespace HamJet.Models.Support.VesselProjects
{
    // Enum to describe the salinity of the water.
    public enum WaterSalinity
    {
        Fresh,
        Brackish,
        Saline,
        Brine
    }

    public static class WaterSalinityHelper
    {
        public static double ToWaterDensity( this WaterSalinity waterSalinity )
        {
            switch ( waterSalinity )
            {
                case WaterSalinity.Fresh:       return 1000.0;
                case WaterSalinity.Brackish:    return 1010.0;
                case WaterSalinity.Saline:      return 1024.0;
                case WaterSalinity.Brine:       return 1050.0;
            }

            throw new NotImplementedException();
        }
    }
}