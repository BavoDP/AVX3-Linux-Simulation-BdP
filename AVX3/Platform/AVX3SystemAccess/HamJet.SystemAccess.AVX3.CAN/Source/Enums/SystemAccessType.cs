using System;
using System.ComponentModel;
using HamJet.Data.Utilities;

namespace HamJet.SystemAccess.AVX3
{
    public enum SystemAccessType
    {
        //SystecCAN Adapter
        [Description( "Direct CAN" )]
        Direct = 0,

        // WiFi
        [Description( "Wi-Fi" )]
        Wifi,

        // UDP
        [Description( "Simulation" )]
        Simulation
    }

    public static class SystemAccessTypeHelper
    {
        public static string Description( this SystemAccessType value, bool simulationIsBlank = false )
        {
            if ( simulationIsBlank && ( value == SystemAccessType.Simulation ) )
            {
                return string.Empty;
            }
            else
            {
                return EnumHelpers.GetEnumDescriptionText( value );
            }
        }
    }
}
