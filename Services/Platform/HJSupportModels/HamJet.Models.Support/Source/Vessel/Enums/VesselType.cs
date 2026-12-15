using System.ComponentModel;
using System.Collections.Generic;
using System;
using System.Reflection;

namespace HamJet.Models.Support.Vessels
{
    // VesselType must be kept in sync with the ProjectLog.tblVesselUse table (values 1..11)
    public enum VesselType
    {
        [Description( "-- Select --" )]
        Invalid = 0,

        [Description( "Crew Boat" )]
        CrewBoat = 1,

        [Description( "Fishing Boat" )]
        FishingBoat = 2,

        [Description( "Passenger Ferry" )]
        PassengerFerry = 3,

        [Description( "Patrol/Military Boat" )]
        PatrolMilitaryBoat = 4,

        [Description( "Pilot Boat" )]
        PilotBoat = 5,

        [Description( "Pleasure Boat" )]
        PleasureBoat = 6,

        [Description( "Rescue/Fire Boat" )]
        RescueFireBoat = 7,

        [Description( "Work Boat" )]
        WorkBoat = 8,

        [Description( "Wind Farm Boat" )]
        WindfarmSupportBoat = 9,

        [Description( "Thrill/Fun Boat" )]
        ThrillFunBoat = 10,

        [Description( "Dive Support" )]
        DiveSupportBoat = 11,

        Other = 100
    }

    public static class VesselTypeHelper
    {
        public static string Description( this VesselType value )
        {
            FieldInfo field = value.GetType().GetField( value.ToString() );
            DescriptionAttribute[] attributes = (DescriptionAttribute[]) field.GetCustomAttributes( typeof( DescriptionAttribute ), false );
            return attributes.Length > 0 ? attributes[0].Description : value.ToString();
        }
    }
}
