/// Protocol level NMEA0183Types formats definition, version 1.0,
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.cs.tmpl -o ./Interface/NMEA0183Types/Types.cs -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

using System;
using System.ComponentModel;

using HamJet.Data.Utilities;

namespace HamJet.Types.NMEA0183Types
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

            if ( value is HamJet.Types.NMEA0183Types.TalkerID myTalkerID )
            {
                isValid = HamJet.Types.NMEA0183Types.TypeHelpers.IsValid( myTalkerID );
            }
            else if ( value is HamJet.Types.NMEA0183Types.HemisphereProprietaryID myHemisphereProprietaryID )
            {
                isValid = HamJet.Types.NMEA0183Types.TypeHelpers.IsValid( myHemisphereProprietaryID );
            }
            else if ( value is HamJet.Types.NMEA0183Types.HeadingMode myHeadingMode )
            {
                isValid = HamJet.Types.NMEA0183Types.TypeHelpers.IsValid( myHeadingMode );
            }
            else if ( value is HamJet.Types.NMEA0183Types.SystemType mySystemType )
            {
                isValid = HamJet.Types.NMEA0183Types.TypeHelpers.IsValid( mySystemType );
            }
            else if ( value is HamJet.Types.NMEA0183Types.ControlStationName myControlStationName )
            {
                isValid = HamJet.Types.NMEA0183Types.TypeHelpers.IsValid( myControlStationName );
            }
            else if ( value is HamJet.Types.NMEA0183Types.ShaftSpeedSource myShaftSpeedSource )
            {
                isValid = HamJet.Types.NMEA0183Types.TypeHelpers.IsValid( myShaftSpeedSource );
            }
            else if ( value is HamJet.Types.NMEA0183Types.TransducerSwitchState myTransducerSwitchState )
            {
                isValid = HamJet.Types.NMEA0183Types.TypeHelpers.IsValid( myTransducerSwitchState );
            }
            else if ( value is HamJet.Types.NMEA0183Types.SwitchState mySwitchState )
            {
                isValid = HamJet.Types.NMEA0183Types.TypeHelpers.IsValid( mySwitchState );
            }
            else if ( value is HamJet.Types.NMEA0183Types.ValidState myValidState )
            {
                isValid = HamJet.Types.NMEA0183Types.TypeHelpers.IsValid( myValidState );
            }
            else if ( value is HamJet.Types.NMEA0183Types.RPMValidState myRPMValidState )
            {
                isValid = HamJet.Types.NMEA0183Types.TypeHelpers.IsValid( myRPMValidState );
            }
            else if ( value is HamJet.Types.NMEA0183Types.PercentageValidState myPercentageValidState )
            {
                isValid = HamJet.Types.NMEA0183Types.TypeHelpers.IsValid( myPercentageValidState );
            }
            else if ( value is HamJet.Types.NMEA0183Types.CardinalDirection myCardinalDirection )
            {
                isValid = HamJet.Types.NMEA0183Types.TypeHelpers.IsValid( myCardinalDirection );
            }
            else if ( value is HamJet.Types.NMEA0183Types.SatelliteMode mySatelliteMode )
            {
                isValid = HamJet.Types.NMEA0183Types.TypeHelpers.IsValid( mySatelliteMode );
            }
            else if ( value is HamJet.Types.NMEA0183Types.NavigationalStatus myNavigationalStatus )
            {
                isValid = HamJet.Types.NMEA0183Types.TypeHelpers.IsValid( myNavigationalStatus );
            }
            else if ( value is HamJet.Types.NMEA0183Types.GPSQuality myGPSQuality )
            {
                isValid = HamJet.Types.NMEA0183Types.TypeHelpers.IsValid( myGPSQuality );
            }
            else if ( value is HamJet.Types.NMEA0183Types.GearboxState myGearboxState )
            {
                isValid = HamJet.Types.NMEA0183Types.TypeHelpers.IsValid( myGearboxState );
            }
            else if ( value is HamJet.Types.NMEA0183Types.GearboxRatio myGearboxRatio )
            {
                isValid = HamJet.Types.NMEA0183Types.TypeHelpers.IsValid( myGearboxRatio );
            }
            else if ( value is HamJet.Types.NMEA0183Types.JETfighterState myJETfighterState )
            {
                isValid = HamJet.Types.NMEA0183Types.TypeHelpers.IsValid( myJETfighterState );
            }

            return isValid;
        }

        public static bool IsInRange( object value )
        {
            bool isInRange = true;

            if ( value is HamJet.Types.NMEA0183Types.TalkerID myTalkerID )
            {
                isInRange = HamJet.Types.NMEA0183Types.TypeHelpers.IsInRange( myTalkerID );
            }
            else if ( value is HamJet.Types.NMEA0183Types.HemisphereProprietaryID myHemisphereProprietaryID )
            {
                isInRange = HamJet.Types.NMEA0183Types.TypeHelpers.IsInRange( myHemisphereProprietaryID );
            }
            else if ( value is HamJet.Types.NMEA0183Types.HeadingMode myHeadingMode )
            {
                isInRange = HamJet.Types.NMEA0183Types.TypeHelpers.IsInRange( myHeadingMode );
            }
            else if ( value is HamJet.Types.NMEA0183Types.SystemType mySystemType )
            {
                isInRange = HamJet.Types.NMEA0183Types.TypeHelpers.IsInRange( mySystemType );
            }
            else if ( value is HamJet.Types.NMEA0183Types.ControlStationName myControlStationName )
            {
                isInRange = HamJet.Types.NMEA0183Types.TypeHelpers.IsInRange( myControlStationName );
            }
            else if ( value is HamJet.Types.NMEA0183Types.ShaftSpeedSource myShaftSpeedSource )
            {
                isInRange = HamJet.Types.NMEA0183Types.TypeHelpers.IsInRange( myShaftSpeedSource );
            }
            else if ( value is HamJet.Types.NMEA0183Types.TransducerSwitchState myTransducerSwitchState )
            {
                isInRange = HamJet.Types.NMEA0183Types.TypeHelpers.IsInRange( myTransducerSwitchState );
            }
            else if ( value is HamJet.Types.NMEA0183Types.SwitchState mySwitchState )
            {
                isInRange = HamJet.Types.NMEA0183Types.TypeHelpers.IsInRange( mySwitchState );
            }
            else if ( value is HamJet.Types.NMEA0183Types.ValidState myValidState )
            {
                isInRange = HamJet.Types.NMEA0183Types.TypeHelpers.IsInRange( myValidState );
            }
            else if ( value is HamJet.Types.NMEA0183Types.RPMValidState myRPMValidState )
            {
                isInRange = HamJet.Types.NMEA0183Types.TypeHelpers.IsInRange( myRPMValidState );
            }
            else if ( value is HamJet.Types.NMEA0183Types.PercentageValidState myPercentageValidState )
            {
                isInRange = HamJet.Types.NMEA0183Types.TypeHelpers.IsInRange( myPercentageValidState );
            }
            else if ( value is HamJet.Types.NMEA0183Types.CardinalDirection myCardinalDirection )
            {
                isInRange = HamJet.Types.NMEA0183Types.TypeHelpers.IsInRange( myCardinalDirection );
            }
            else if ( value is HamJet.Types.NMEA0183Types.SatelliteMode mySatelliteMode )
            {
                isInRange = HamJet.Types.NMEA0183Types.TypeHelpers.IsInRange( mySatelliteMode );
            }
            else if ( value is HamJet.Types.NMEA0183Types.NavigationalStatus myNavigationalStatus )
            {
                isInRange = HamJet.Types.NMEA0183Types.TypeHelpers.IsInRange( myNavigationalStatus );
            }
            else if ( value is HamJet.Types.NMEA0183Types.GPSQuality myGPSQuality )
            {
                isInRange = HamJet.Types.NMEA0183Types.TypeHelpers.IsInRange( myGPSQuality );
            }
            else if ( value is HamJet.Types.NMEA0183Types.GearboxState myGearboxState )
            {
                isInRange = HamJet.Types.NMEA0183Types.TypeHelpers.IsInRange( myGearboxState );
            }
            else if ( value is HamJet.Types.NMEA0183Types.GearboxRatio myGearboxRatio )
            {
                isInRange = HamJet.Types.NMEA0183Types.TypeHelpers.IsInRange( myGearboxRatio );
            }
            else if ( value is HamJet.Types.NMEA0183Types.JETfighterState myJETfighterState )
            {
                isInRange = HamJet.Types.NMEA0183Types.TypeHelpers.IsInRange( myJETfighterState );
            }
            return isInRange;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private static bool IsValid( HamJet.Types.NMEA0183Types.TalkerID myTalkerID )
        {
            switch ( myTalkerID )
            {
                case TalkerID.GPS:
                case TalkerID.Proprietary:
                case TalkerID.ProprietaryVShip:
                case TalkerID.ReceiverResponse:
                case TalkerID.PropulsionMachineryIncludingRemoteControlSystem:
                case TalkerID.SteeringGear:
                case TalkerID.CWFHamiltonCoSpecific:
                case TalkerID.GNSS:
                case TalkerID.Gyro:
                case TalkerID.TurnIndicator:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA0183Types.TalkerID myTalkerID )
        {
            switch ( myTalkerID )
            {
                case TalkerID.GPS:
                case TalkerID.Proprietary:
                case TalkerID.ProprietaryVShip:
                case TalkerID.ReceiverResponse:
                case TalkerID.PropulsionMachineryIncludingRemoteControlSystem:
                case TalkerID.SteeringGear:
                case TalkerID.CWFHamiltonCoSpecific:
                case TalkerID.GNSS:
                case TalkerID.Gyro:
                case TalkerID.TurnIndicator:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA0183Types.HemisphereProprietaryID myHemisphereProprietaryID )
        {
            switch ( myHemisphereProprietaryID )
            {
                case HemisphereProprietaryID.GBS:
                case HemisphereProprietaryID.HPR:
                case HemisphereProprietaryID.INTLT:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA0183Types.HemisphereProprietaryID myHemisphereProprietaryID )
        {
            switch ( myHemisphereProprietaryID )
            {
                case HemisphereProprietaryID.GBS:
                case HemisphereProprietaryID.HPR:
                case HemisphereProprietaryID.INTLT:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA0183Types.HeadingMode myHeadingMode )
        {
            switch ( myHeadingMode )
            {
                case HeadingMode.Unknown:
                case HeadingMode.Gyro:
                case HeadingMode.GPS:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA0183Types.HeadingMode myHeadingMode )
        {
            switch ( myHeadingMode )
            {
                case HeadingMode.Unknown:
                case HeadingMode.Gyro:
                case HeadingMode.GPS:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA0183Types.SystemType mySystemType )
        {
            switch ( mySystemType )
            {
                case SystemType.AVX:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA0183Types.SystemType mySystemType )
        {
            switch ( mySystemType )
            {
                case SystemType.AVX:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA0183Types.ControlStationName myControlStationName )
        {
            switch ( myControlStationName )
            {
                case ControlStationName.Bridge:
                case ControlStationName.PortWing:
                case ControlStationName.StarboardWing:
                case ControlStationName.EngineControlRoom:
                case ControlStationName.EngineSide:
                case ControlStationName.Wing:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA0183Types.ControlStationName myControlStationName )
        {
            switch ( myControlStationName )
            {
                case ControlStationName.Bridge:
                case ControlStationName.PortWing:
                case ControlStationName.StarboardWing:
                case ControlStationName.EngineControlRoom:
                case ControlStationName.EngineSide:
                case ControlStationName.Wing:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA0183Types.ShaftSpeedSource myShaftSpeedSource )
        {
            switch ( myShaftSpeedSource )
            {
                case ShaftSpeedSource.Engine:
                case ShaftSpeedSource.JetShaft:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA0183Types.ShaftSpeedSource myShaftSpeedSource )
        {
            switch ( myShaftSpeedSource )
            {
                case ShaftSpeedSource.Engine:
                case ShaftSpeedSource.JetShaft:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA0183Types.TransducerSwitchState myTransducerSwitchState )
        {
            switch ( myTransducerSwitchState )
            {
                case TransducerSwitchState.Normal:
                case TransducerSwitchState.NotNormal:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA0183Types.TransducerSwitchState myTransducerSwitchState )
        {
            switch ( myTransducerSwitchState )
            {
                case TransducerSwitchState.Normal:
                case TransducerSwitchState.NotNormal:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA0183Types.SwitchState mySwitchState )
        {
            switch ( mySwitchState )
            {
                case SwitchState.Off:
                case SwitchState.On:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA0183Types.SwitchState mySwitchState )
        {
            switch ( mySwitchState )
            {
                case SwitchState.Off:
                case SwitchState.On:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA0183Types.ValidState myValidState )
        {
            switch ( myValidState )
            {
                case ValidState.True:
                case ValidState.False:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA0183Types.ValidState myValidState )
        {
            switch ( myValidState )
            {
                case ValidState.True:
                case ValidState.False:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA0183Types.RPMValidState myRPMValidState )
        {
            switch ( myRPMValidState )
            {
                case RPMValidState.True:
                case RPMValidState.False:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA0183Types.RPMValidState myRPMValidState )
        {
            switch ( myRPMValidState )
            {
                case RPMValidState.True:
                case RPMValidState.False:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA0183Types.PercentageValidState myPercentageValidState )
        {
            switch ( myPercentageValidState )
            {
                case PercentageValidState.True:
                case PercentageValidState.False:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA0183Types.PercentageValidState myPercentageValidState )
        {
            switch ( myPercentageValidState )
            {
                case PercentageValidState.True:
                case PercentageValidState.False:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA0183Types.CardinalDirection myCardinalDirection )
        {
            switch ( myCardinalDirection )
            {
                case CardinalDirection.North:
                case CardinalDirection.South:
                case CardinalDirection.East:
                case CardinalDirection.West:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA0183Types.CardinalDirection myCardinalDirection )
        {
            switch ( myCardinalDirection )
            {
                case CardinalDirection.North:
                case CardinalDirection.South:
                case CardinalDirection.East:
                case CardinalDirection.West:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA0183Types.SatelliteMode mySatelliteMode )
        {
            switch ( mySatelliteMode )
            {
                case SatelliteMode.NotUsed:
                case SatelliteMode.NoFix:
                case SatelliteMode.Autonomous:
                case SatelliteMode.Differential:
                case SatelliteMode.Precise:
                case SatelliteMode.RTK:
                case SatelliteMode.FloatRTK:
                case SatelliteMode.Estimated:
                case SatelliteMode.ManualInput:
                case SatelliteMode.Simulator:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA0183Types.SatelliteMode mySatelliteMode )
        {
            switch ( mySatelliteMode )
            {
                case SatelliteMode.NotUsed:
                case SatelliteMode.NoFix:
                case SatelliteMode.Autonomous:
                case SatelliteMode.Differential:
                case SatelliteMode.Precise:
                case SatelliteMode.RTK:
                case SatelliteMode.FloatRTK:
                case SatelliteMode.Estimated:
                case SatelliteMode.ManualInput:
                case SatelliteMode.Simulator:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA0183Types.NavigationalStatus myNavigationalStatus )
        {
            switch ( myNavigationalStatus )
            {
                case NavigationalStatus.Safe:
                case NavigationalStatus.Caution:
                case NavigationalStatus.Unsafe:
                case NavigationalStatus.NotValidForNavigation:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA0183Types.NavigationalStatus myNavigationalStatus )
        {
            switch ( myNavigationalStatus )
            {
                case NavigationalStatus.Safe:
                case NavigationalStatus.Caution:
                case NavigationalStatus.Unsafe:
                case NavigationalStatus.NotValidForNavigation:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA0183Types.GPSQuality myGPSQuality )
        {
            switch ( myGPSQuality )
            {
                case GPSQuality.NoGPS:
                case GPSQuality.GPSFix:
                case GPSQuality.DGPSFix:
                case GPSQuality.PreciseGPS:
                case GPSQuality.RTKFixedInteger:
                case GPSQuality.RTKFloat:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA0183Types.GPSQuality myGPSQuality )
        {
            switch ( myGPSQuality )
            {
                case GPSQuality.NoGPS:
                case GPSQuality.GPSFix:
                case GPSQuality.DGPSFix:
                case GPSQuality.PreciseGPS:
                case GPSQuality.RTKFixedInteger:
                case GPSQuality.RTKFloat:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA0183Types.GearboxState myGearboxState )
        {
            switch ( myGearboxState )
            {
                case GearboxState.Drive:
                case GearboxState.Neutral:
                case GearboxState.Backflush:
                case GearboxState.DriveAuto:
                case GearboxState.NeutralAuto:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA0183Types.GearboxState myGearboxState )
        {
            switch ( myGearboxState )
            {
                case GearboxState.Drive:
                case GearboxState.Neutral:
                case GearboxState.Backflush:
                case GearboxState.DriveAuto:
                case GearboxState.NeutralAuto:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA0183Types.GearboxRatio myGearboxRatio )
        {
            switch ( myGearboxRatio )
            {
                case GearboxRatio.LowRatio:
                case GearboxRatio.HighRatio:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA0183Types.GearboxRatio myGearboxRatio )
        {
            switch ( myGearboxRatio )
            {
                case GearboxRatio.LowRatio:
                case GearboxRatio.HighRatio:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsValid( HamJet.Types.NMEA0183Types.JETfighterState myJETfighterState )
        {
            switch ( myJETfighterState )
            {
                case JETfighterState.Inactive:
                case JETfighterState.Priming:
                case JETfighterState.Active:
                case JETfighterState.PumpStationMode:
                    return true;
                default:
                    return false;
            }
        }

        private static bool IsInRange( HamJet.Types.NMEA0183Types.JETfighterState myJETfighterState )
        {
            switch ( myJETfighterState )
            {
                case JETfighterState.Inactive:
                case JETfighterState.Priming:
                case JETfighterState.Active:
                case JETfighterState.PumpStationMode:
                    return true;
                default:
                    return false;
            }
        }

    }

    // Enums

    // Identifying who's talking.
    public enum TalkerID : uint
    {
        [Description("GPS - GP")]
        // 0x0
        GPS = 0,
        [Description("Proprietary - P")]
        Proprietary = 1,
        [Description("Proprietary VShip - PR")]
        ProprietaryVShip = 2,
        [Description("Receiver Response - >")]
        ReceiverResponse = 3,
        [Description("Propulsion Machinery Including Remote Control System - RC")]
        PropulsionMachineryIncludingRemoteControlSystem = 4,
        [Description("Steering Gear - SG")]
        SteeringGear = 5,
        [Description("CWFHamiltonCo Specific - PCWF")]
        CWFHamiltonCoSpecific = 6,
        [Description("GNSS - GN")]
        GNSS = 7,
        [Description("Gyro - HE")]
        Gyro = 8,
        [Description("Turn Indicator - TI")]
        TurnIndicator = 9,
        [Description("Count")]
        Count = 10,
        [Description("Unknown")]
        // 0xff
        Unknown = 255,
    };

    public static class TalkerIDExtensions
    {
        public static string ToString(this TalkerID entry)
        {
            switch (entry)
            {
                case TalkerID.GPS:
                    return "GPS";
                case TalkerID.Proprietary:
                    return "Proprietary";
                case TalkerID.ProprietaryVShip:
                    return "Proprietary VShip";
                case TalkerID.ReceiverResponse:
                    return "Receiver Response";
                case TalkerID.PropulsionMachineryIncludingRemoteControlSystem:
                    return "Propulsion Machinery Including Remote Control System";
                case TalkerID.SteeringGear:
                    return "Steering Gear";
                case TalkerID.CWFHamiltonCoSpecific:
                    return "CWFHamiltonCo Specific";
                case TalkerID.GNSS:
                    return "GNSS";
                case TalkerID.Gyro:
                    return "Gyro";
                case TalkerID.TurnIndicator:
                    return "Turn Indicator";
                case TalkerID.Count:
                    return "Count";
                case TalkerID.Unknown:
                    return "Unknown";
                default:
                    // Should never happen
                    return  "";
            }
        }

        public static string ToAbbreviatedString(this TalkerID entry)
        {
            switch (entry)
            {
                case TalkerID.GPS:
                              return "GP";
                case TalkerID.Proprietary:
                              return "P";
                case TalkerID.ProprietaryVShip:
                              return "PR";
                case TalkerID.ReceiverResponse:
                              return ">";
                case TalkerID.PropulsionMachineryIncludingRemoteControlSystem:
                              return "RC";
                case TalkerID.SteeringGear:
                              return "SG";
                case TalkerID.CWFHamiltonCoSpecific:
                              return "PCWF";
                case TalkerID.GNSS:
                              return "GN";
                case TalkerID.Gyro:
                              return "HE";
                case TalkerID.TurnIndicator:
                              return "TI";
                case TalkerID.Count:
                              return "Count";
                case TalkerID.Unknown:
                              return "Unknown";
                default:
                    // Should never happen
                    return  "";
            }
        }
    }

    // The Proprietary sub-sentence IDs for the PSAT Sentence
    public enum HemisphereProprietaryID : uint
    {
        [Description("Unknown")]
        Unknown = 0,
        [Description("GBS")]
        GBS = 1,
        [Description("HPR")]
        HPR = 2,
        [Description("INTLT")]
        INTLT = 3,
    };

    public static class HemisphereProprietaryIDExtensions
    {
        public static string ToString(this HemisphereProprietaryID entry)
        {
            switch (entry)
            {
                case HemisphereProprietaryID.Unknown:
                    return "Unknown";
                case HemisphereProprietaryID.GBS:
                    return "GBS";
                case HemisphereProprietaryID.HPR:
                    return "HPR";
                case HemisphereProprietaryID.INTLT:
                    return "INTLT";
                default:
                    // Should never happen
                    return  "";
            }
        }

        public static string ToAbbreviatedString(this HemisphereProprietaryID entry)
        {
            switch (entry)
            {
                case HemisphereProprietaryID.Unknown:
                              return "Unknown";
                case HemisphereProprietaryID.GBS:
                              return "GBS";
                case HemisphereProprietaryID.HPR:
                              return "HPR";
                case HemisphereProprietaryID.INTLT:
                              return "INTLT";
                default:
                    // Should never happen
                    return  "";
            }
        }
    }

    // The Mode of the Heading measurement
    public enum HeadingMode : uint
    {
        [Description("Unknown")]
        Unknown = 0,
        [Description("Gyro")]
        Gyro = 1,
        [Description("GPS")]
        GPS = 2,
        [Description("Invalid")]
        Invalid = 3,
    };

    public static class HeadingModeExtensions
    {
        public static string ToString(this HeadingMode entry)
        {
            switch (entry)
            {
                case HeadingMode.Unknown:
                    return "Unknown";
                case HeadingMode.Gyro:
                    return "Gyro";
                case HeadingMode.GPS:
                    return "GPS";
                case HeadingMode.Invalid:
                    return "Invalid";
                default:
                    // Should never happen
                    return  "";
            }
        }

        public static string ToAbbreviatedString(this HeadingMode entry)
        {
            switch (entry)
            {
                case HeadingMode.Unknown:
                              return "\0";
                case HeadingMode.Gyro:
                              return "G";
                case HeadingMode.GPS:
                              return "N";
                case HeadingMode.Invalid:
                              return "Invalid";
                default:
                    // Should never happen
                    return  "";
            }
        }
    }

    // System Type
    public enum SystemType : uint
    {
        [Description("Unknown")]
        Unknown = 0,
        [Description("AVX")]
        AVX = 1,
    };

    public static class SystemTypeExtensions
    {
        public static string ToString(this SystemType entry)
        {
            switch (entry)
            {
                case SystemType.Unknown:
                    return "Unknown";
                case SystemType.AVX:
                    return "AVX";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // NMEA0183 Standard Control Station Name.
    // Enum values are chosen to match the valid range for Control Station ID.
    public enum ControlStationName : uint
    {
        [Description("Bridge")]
        // 0x0
        Bridge = 0,
        [Description("Port Wing")]
        // 0x1
        PortWing = 1,
        [Description("Starboard Wing")]
        // 0x2
        StarboardWing = 2,
        [Description("Engine Control Room")]
        // 0x3
        EngineControlRoom = 3,
        [Description("Engine Side")]
        // 0x4
        EngineSide = 4,
        [Description("Wing")]
        // 0x5
        Wing = 5,
        [Description("None")]
        // 0x7
        None = 7,
    };

    public static class ControlStationNameExtensions
    {
        public static string ToString(this ControlStationName entry)
        {
            switch (entry)
            {
                case ControlStationName.Bridge:
                    return "Bridge";
                case ControlStationName.PortWing:
                    return "Port Wing";
                case ControlStationName.StarboardWing:
                    return "Starboard Wing";
                case ControlStationName.EngineControlRoom:
                    return "Engine Control Room";
                case ControlStationName.EngineSide:
                    return "Engine Side";
                case ControlStationName.Wing:
                    return "Wing";
                case ControlStationName.None:
                    return "None";
                default:
                    // Should never happen
                    return  "";
            }
        }

        public static string ToAbbreviatedString(this ControlStationName entry)
        {
            switch (entry)
            {
                case ControlStationName.Bridge:
                              return "B";
                case ControlStationName.PortWing:
                              return "P";
                case ControlStationName.StarboardWing:
                              return "S";
                case ControlStationName.EngineControlRoom:
                              return "C";
                case ControlStationName.EngineSide:
                              return "E";
                case ControlStationName.Wing:
                              return "W";
                case ControlStationName.None:
                              return "\0";
                default:
                    // Should never happen
                    return  "";
            }
        }
    }

    // Shaft Speed Source
    public enum ShaftSpeedSource : uint
    {
        [Description("Not Fitted")]
        NotFitted = 0,
        [Description("Engine")]
        Engine = 1,
        [Description("Jet Shaft")]
        JetShaft = 2,
    };

    public static class ShaftSpeedSourceExtensions
    {
        public static string ToString(this ShaftSpeedSource entry)
        {
            switch (entry)
            {
                case ShaftSpeedSource.NotFitted:
                    return "Not Fitted";
                case ShaftSpeedSource.Engine:
                    return "Engine";
                case ShaftSpeedSource.JetShaft:
                    return "Jet Shaft";
                default:
                    // Should never happen
                    return  "";
            }
        }

        public static string ToAbbreviatedString(this ShaftSpeedSource entry)
        {
            switch (entry)
            {
                case ShaftSpeedSource.NotFitted:
                              return "Not Fitted";
                case ShaftSpeedSource.Engine:
                              return "E";
                case ShaftSpeedSource.JetShaft:
                              return "S";
                default:
                    // Should never happen
                    return  "";
            }
        }
    }

    // bool
    public enum TransducerSwitchState : uint
    {
        [Description("Normal")]
        // 0x0
        Normal = 0,
        [Description("Not Normal")]
        // 0x1
        NotNormal = 1,
        [Description("Unknown")]
        // 0x3
        Unknown = 3,
    };

    public static class TransducerSwitchStateExtensions
    {
        public static string ToString(this TransducerSwitchState entry)
        {
            switch (entry)
            {
                case TransducerSwitchState.Normal:
                    return "Normal";
                case TransducerSwitchState.NotNormal:
                    return "Not Normal";
                case TransducerSwitchState.Unknown:
                    return "Unknown";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // General Switch State
    public enum SwitchState : uint
    {
        [Description("Off")]
        // 0x0
        Off = 0,
        [Description("On")]
        // 0x1
        On = 1,
        [Description("Unknown")]
        // 0x3
        Unknown = 3,
    };

    public static class SwitchStateExtensions
    {
        public static string ToString(this SwitchState entry)
        {
            switch (entry)
            {
                case SwitchState.Off:
                    return "Off";
                case SwitchState.On:
                    return "On";
                case SwitchState.Unknown:
                    return "Unknown";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // bool
    public enum ValidState : uint
    {
        [Description("Unknown")]
        Unknown = 0,
        [Description("True")]
        True = 1,
        [Description("False")]
        False = 2,
    };

    public static class ValidStateExtensions
    {
        public static string ToString(this ValidState entry)
        {
            switch (entry)
            {
                case ValidState.Unknown:
                    return "Unknown";
                case ValidState.True:
                    return "True";
                case ValidState.False:
                    return "False";
                default:
                    // Should never happen
                    return  "";
            }
        }

        public static string ToAbbreviatedString(this ValidState entry)
        {
            switch (entry)
            {
                case ValidState.Unknown:
                              return "Unknown";
                case ValidState.True:
                              return "A";
                case ValidState.False:
                              return "V";
                default:
                    // Should never happen
                    return  "";
            }
        }
    }

    // bool
    public enum RPMValidState : uint
    {
        [Description("Unknown")]
        Unknown = 0,
        [Description("True")]
        True = 1,
        [Description("False")]
        False = 2,
    };

    public static class RPMValidStateExtensions
    {
        public static string ToString(this RPMValidState entry)
        {
            switch (entry)
            {
                case RPMValidState.Unknown:
                    return "Unknown";
                case RPMValidState.True:
                    return "True";
                case RPMValidState.False:
                    return "False";
                default:
                    // Should never happen
                    return  "";
            }
        }

        public static string ToAbbreviatedString(this RPMValidState entry)
        {
            switch (entry)
            {
                case RPMValidState.Unknown:
                              return "Unknown";
                case RPMValidState.True:
                              return "R";
                case RPMValidState.False:
                              return "V";
                default:
                    // Should never happen
                    return  "";
            }
        }
    }

    // bool
    public enum PercentageValidState : uint
    {
        [Description("Unknown")]
        Unknown = 0,
        [Description("True")]
        True = 1,
        [Description("False")]
        False = 2,
    };

    public static class PercentageValidStateExtensions
    {
        public static string ToString(this PercentageValidState entry)
        {
            switch (entry)
            {
                case PercentageValidState.Unknown:
                    return "Unknown";
                case PercentageValidState.True:
                    return "True";
                case PercentageValidState.False:
                    return "False";
                default:
                    // Should never happen
                    return  "";
            }
        }

        public static string ToAbbreviatedString(this PercentageValidState entry)
        {
            switch (entry)
            {
                case PercentageValidState.Unknown:
                              return "Unknown";
                case PercentageValidState.True:
                              return "P";
                case PercentageValidState.False:
                              return "V";
                default:
                    // Should never happen
                    return  "";
            }
        }
    }

    // Cardinal Direction
    public enum CardinalDirection : uint
    {
        [Description("Unknown")]
        Unknown = 0,
        [Description("North")]
        North = 1,
        [Description("South")]
        South = 2,
        [Description("East")]
        East = 3,
        [Description("West")]
        West = 4,
    };

    public static class CardinalDirectionExtensions
    {
        public static string ToString(this CardinalDirection entry)
        {
            switch (entry)
            {
                case CardinalDirection.Unknown:
                    return "Unknown";
                case CardinalDirection.North:
                    return "North";
                case CardinalDirection.South:
                    return "South";
                case CardinalDirection.East:
                    return "East";
                case CardinalDirection.West:
                    return "West";
                default:
                    // Should never happen
                    return  "";
            }
        }

        public static string ToAbbreviatedString(this CardinalDirection entry)
        {
            switch (entry)
            {
                case CardinalDirection.Unknown:
                              return "Unknown";
                case CardinalDirection.North:
                              return "N";
                case CardinalDirection.South:
                              return "S";
                case CardinalDirection.East:
                              return "E";
                case CardinalDirection.West:
                              return "W";
                default:
                    // Should never happen
                    return  "";
            }
        }
    }

    // Satellite Mode
    public enum SatelliteMode : uint
    {
        [Description("Unknown")]
        Unknown = 0,
        [Description("Not Used")]
        NotUsed = 1,
        [Description("No Fix")]
        NoFix = 2,
        [Description("Autonomous")]
        Autonomous = 3,
        [Description("Differential")]
        Differential = 4,
        [Description("Precise")]
        Precise = 5,
        [Description("RTK")]
        RTK = 6,
        [Description("Float RTK")]
        FloatRTK = 7,
        [Description("Estimated")]
        Estimated = 8,
        [Description("Manual Input")]
        ManualInput = 9,
        [Description("Simulator")]
        Simulator = 10,
    };

    public static class SatelliteModeExtensions
    {
        public static string ToString(this SatelliteMode entry)
        {
            switch (entry)
            {
                case SatelliteMode.Unknown:
                    return "Unknown";
                case SatelliteMode.NotUsed:
                    return "Not Used";
                case SatelliteMode.NoFix:
                    return "No Fix";
                case SatelliteMode.Autonomous:
                    return "Autonomous";
                case SatelliteMode.Differential:
                    return "Differential";
                case SatelliteMode.Precise:
                    return "Precise";
                case SatelliteMode.RTK:
                    return "RTK";
                case SatelliteMode.FloatRTK:
                    return "Float RTK";
                case SatelliteMode.Estimated:
                    return "Estimated";
                case SatelliteMode.ManualInput:
                    return "Manual Input";
                case SatelliteMode.Simulator:
                    return "Simulator";
                default:
                    // Should never happen
                    return  "";
            }
        }

        public static string ToAbbreviatedString(this SatelliteMode entry)
        {
            switch (entry)
            {
                case SatelliteMode.Unknown:
                              return "Unknown";
                case SatelliteMode.NotUsed:
                              return "\0";
                case SatelliteMode.NoFix:
                              return "N";
                case SatelliteMode.Autonomous:
                              return "A";
                case SatelliteMode.Differential:
                              return "D";
                case SatelliteMode.Precise:
                              return "P";
                case SatelliteMode.RTK:
                              return "R";
                case SatelliteMode.FloatRTK:
                              return "F";
                case SatelliteMode.Estimated:
                              return "E";
                case SatelliteMode.ManualInput:
                              return "M";
                case SatelliteMode.Simulator:
                              return "S";
                default:
                    // Should never happen
                    return  "";
            }
        }
    }

    // Navigational Status
    public enum NavigationalStatus : uint
    {
        [Description("Unknown")]
        Unknown = 0,
        [Description("Safe")]
        Safe = 1,
        [Description("Caution")]
        Caution = 2,
        [Description("Unsafe")]
        Unsafe = 3,
        [Description("Not Valid For Navigation")]
        NotValidForNavigation = 4,
    };

    public static class NavigationalStatusExtensions
    {
        public static string ToString(this NavigationalStatus entry)
        {
            switch (entry)
            {
                case NavigationalStatus.Unknown:
                    return "Unknown";
                case NavigationalStatus.Safe:
                    return "Safe";
                case NavigationalStatus.Caution:
                    return "Caution";
                case NavigationalStatus.Unsafe:
                    return "Unsafe";
                case NavigationalStatus.NotValidForNavigation:
                    return "Not Valid For Navigation";
                default:
                    // Should never happen
                    return  "";
            }
        }

        public static string ToAbbreviatedString(this NavigationalStatus entry)
        {
            switch (entry)
            {
                case NavigationalStatus.Unknown:
                              return "Unknown";
                case NavigationalStatus.Safe:
                              return "S";
                case NavigationalStatus.Caution:
                              return "C";
                case NavigationalStatus.Unsafe:
                              return "U";
                case NavigationalStatus.NotValidForNavigation:
                              return "V";
                default:
                    // Should never happen
                    return  "";
            }
        }
    }

    public enum GPSQuality : uint
    {
        [Description("No GPS")]
        // 0x0
        NoGPS = 0,
        [Description("GPS Fix")]
        // 0x1
        GPSFix = 1,
        [Description("DGPS Fix")]
        // 0x2
        DGPSFix = 2,
        [Description("Precise GPS")]
        // 0x3
        PreciseGPS = 3,
        [Description("RTK Fixed Integer")]
        // 0x4
        RTKFixedInteger = 4,
        [Description("RTK Float")]
        // 0x5
        RTKFloat = 5,
        [Description("Error")]
        // 0xe
        Error = 14,
        [Description("Unknown")]
        // 0xf
        Unknown = 15,
    };

    public static class GPSQualityExtensions
    {
        public static string ToString(this GPSQuality entry)
        {
            switch (entry)
            {
                case GPSQuality.NoGPS:
                    return "No GPS";
                case GPSQuality.GPSFix:
                    return "GPS Fix";
                case GPSQuality.DGPSFix:
                    return "DGPS Fix";
                case GPSQuality.PreciseGPS:
                    return "Precise GPS";
                case GPSQuality.RTKFixedInteger:
                    return "RTK Fixed Integer";
                case GPSQuality.RTKFloat:
                    return "RTK Float";
                case GPSQuality.Error:
                    return "Error";
                case GPSQuality.Unknown:
                    return "Unknown";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum GearboxState : uint
    {
        [Description("Drive")]
        // 0x1
        Drive = 1,
        [Description("Neutral")]
        // 0x2
        Neutral = 2,
        [Description("Backflush")]
        // 0x4
        Backflush = 4,
        [Description("Drive Auto")]
        // 0x9
        DriveAuto = 9,
        [Description("Neutral Auto")]
        // 0xa
        NeutralAuto = 10,
        [Description("Unknown")]
        // 0xf
        Unknown = 15,
    };

    public static class GearboxStateExtensions
    {
        public static string ToString(this GearboxState entry)
        {
            switch (entry)
            {
                case GearboxState.Drive:
                    return "Drive";
                case GearboxState.Neutral:
                    return "Neutral";
                case GearboxState.Backflush:
                    return "Backflush";
                case GearboxState.DriveAuto:
                    return "Drive Auto";
                case GearboxState.NeutralAuto:
                    return "Neutral Auto";
                case GearboxState.Unknown:
                    return "Unknown";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    public enum GearboxRatio : uint
    {
        [Description("Low Ratio")]
        // 0x1
        LowRatio = 1,
        [Description("High Ratio")]
        // 0x2
        HighRatio = 2,
        [Description("Unknown")]
        // 0xf
        Unknown = 15,
    };

    public static class GearboxRatioExtensions
    {
        public static string ToString(this GearboxRatio entry)
        {
            switch (entry)
            {
                case GearboxRatio.LowRatio:
                    return "Low Ratio";
                case GearboxRatio.HighRatio:
                    return "High Ratio";
                case GearboxRatio.Unknown:
                    return "Unknown";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }

    // JETfighter State of a single Propulsion-Line.
    public enum JETfighterState : uint
    {
        [Description("Inactive")]
        // 0x0
        Inactive = 0,
        [Description("Priming")]
        // 0x1
        Priming = 1,
        [Description("Active")]
        // 0x2
        Active = 2,
        [Description("Pump Station Mode")]
        // 0x3
        PumpStationMode = 3,
        [Description("Unknown")]
        // 0xf
        Unknown = 15,
    };

    public static class JETfighterStateExtensions
    {
        public static string ToString(this JETfighterState entry)
        {
            switch (entry)
            {
                case JETfighterState.Inactive:
                    return "Inactive";
                case JETfighterState.Priming:
                    return "Priming";
                case JETfighterState.Active:
                    return "Active";
                case JETfighterState.PumpStationMode:
                    return "Pump Station Mode";
                case JETfighterState.Unknown:
                    return "Unknown";
                default:
                    // Should never happen
                    return  "";
            }
        }

    }


    //////////////////////////////////////////////////////////////////////////
    // JET ID
    //////////////////////////////////////////////////////////////////////////
    public class JetID : BaseNumericType
    {
        public enum Values : byte
        {
            // 0xff
            Invalid = 255,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)6 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 6;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public JetID()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public JetID( double initialValue )
        {
            this.Value = initialValue;
        }

        public JetID( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)6 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (byte)Values.Invalid:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.Invalid:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            JetID t = obj as JetID;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( JetID t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( JetID myJetID )
        {
            return ( ( _BaseMinimum <= (byte)myJetID.BaseValue ) &&
                     ( (byte)myJetID.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( JetID myJetID )
        {
            // return true for any type entries marked as valid
            switch ((byte)myJetID.BaseValue)
            {
            case (byte)Values.Invalid:
                return true;
            default:
                break;
            }

            return JetID.IsInRange( myJetID );
        }

        public static implicit operator JetID( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"JetID instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new JetID();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator JetID( byte baseValue )
        {
            var instance = new JetID();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class JetID

    //////////////////////////////////////////////////////////////////////////
    // FAULT FLAGS
    //////////////////////////////////////////////////////////////////////////
    public class FaultFlags : BaseNumericType
    {
        /* This is a Type rather than an Enum as it is not an enumeration of FlagIDs,
but rather the result of the union of all present Fault Flag IDs ( 1 lsh 0 ) | ... | (1 lsh 32 ).
There are no special values defined as all combinations are Valid and InRange.
Note that this is uint32_t as a full-range uint64_t is not supported by all code-gens */
        public enum Values : uint
        {
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)4294967295 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const uint _BaseMinimum = 0;
        private const uint _BaseMaximum = 4294967295;
        public const uint _DefaultBaseValue = 4294967295;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public FaultFlags()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public FaultFlags( double initialValue )
        {
            this.Value = initialValue;
        }

        public FaultFlags( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)4294967295 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 32;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                uint baseValue = _DefaultBaseValue;

                bool isState = false;

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (uint)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (uint)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                uint baseValue = (uint)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (uint)this.BaseValue ) &&
                     ( (uint)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = false;

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            FaultFlags t = obj as FaultFlags;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( FaultFlags t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( FaultFlags myFaultFlags )
        {
            return ( ( _BaseMinimum <= (uint)myFaultFlags.BaseValue ) &&
                     ( (uint)myFaultFlags.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( FaultFlags myFaultFlags )
        {
            return FaultFlags.IsInRange( myFaultFlags );
        }

        public static implicit operator FaultFlags( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"FaultFlags instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new FaultFlags();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator FaultFlags( uint baseValue )
        {
            var instance = new FaultFlags();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class FaultFlags

    //////////////////////////////////////////////////////////////////////////
    // DEPRECATED NOTIFICATION ID
    //////////////////////////////////////////////////////////////////////////
    public class DEPRECATEDNotificationID : BaseNumericType
    {
        /* The Identity Number of a Notification. The actual ID definition is defined
in the specific system type. e.g. AVX3 notification ID definition is in AVX3Types. */
        public enum Values : byte
        {
            // 0x0
            Error = 0,
        };

        public const double MinimumValue = ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)255 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 1;
        private const byte _BaseMaximum = 255;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DEPRECATEDNotificationID()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public DEPRECATEDNotificationID( double initialValue )
        {
            this.Value = initialValue;
        }

        public DEPRECATEDNotificationID( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)255 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (byte)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            DEPRECATEDNotificationID t = obj as DEPRECATEDNotificationID;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( DEPRECATEDNotificationID t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( DEPRECATEDNotificationID myDEPRECATEDNotificationID )
        {
            return ( ( _BaseMinimum <= (byte)myDEPRECATEDNotificationID.BaseValue ) &&
                     ( (byte)myDEPRECATEDNotificationID.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( DEPRECATEDNotificationID myDEPRECATEDNotificationID )
        {
            return DEPRECATEDNotificationID.IsInRange( myDEPRECATEDNotificationID );
        }

        public static implicit operator DEPRECATEDNotificationID( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"DEPRECATEDNotificationID instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new DEPRECATEDNotificationID();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator DEPRECATEDNotificationID( byte baseValue )
        {
            var instance = new DEPRECATEDNotificationID();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class DEPRECATEDNotificationID

    //////////////////////////////////////////////////////////////////////////
    // NOTIFICATION ID
    //////////////////////////////////////////////////////////////////////////
    public class NotificationID : BaseNumericType
    {
        /* The Identity Number of a Notification. The actual ID definition is defined
in the specific system type. e.g. AVX3 notification ID definition is in AVX3Types. */
        public enum Values : ushort
        {
            // 0x0
            Error = 0,
        };

        public const double MinimumValue = ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)999 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 1;
        private const ushort _BaseMaximum = 999;
        public const ushort _DefaultBaseValue = 4095;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public NotificationID()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public NotificationID( double initialValue )
        {
            this.Value = initialValue;
        }

        public NotificationID( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)999 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 12;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                ushort baseValue = (ushort)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (ushort)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            NotificationID t = obj as NotificationID;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( NotificationID t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( NotificationID myNotificationID )
        {
            return ( ( _BaseMinimum <= (ushort)myNotificationID.BaseValue ) &&
                     ( (ushort)myNotificationID.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( NotificationID myNotificationID )
        {
            return NotificationID.IsInRange( myNotificationID );
        }

        public static implicit operator NotificationID( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"NotificationID instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new NotificationID();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator NotificationID( ushort baseValue )
        {
            var instance = new NotificationID();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class NotificationID

    //////////////////////////////////////////////////////////////////////////
    // UNIT TYPE
    //////////////////////////////////////////////////////////////////////////
    public class UnitType : BaseNumericType
    {
        /* Associates a Unit Type name with an ID for the AVX3 Product Family. */
        public enum Values : byte
        {
            // 0x0: An invalid value
            Error = 0,
            // 0xff: Probably unprogrammed Flash
            Unknown = 255,
        };

        public const double MinimumValue = ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)254 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 1;
        private const byte _BaseMaximum = 254;
        public const byte _DefaultBaseValue = 255;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public UnitType()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public UnitType( double initialValue )
        {
            this.Value = initialValue;
        }

        public UnitType( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)254 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (byte)Values.Error:
                        case (byte)Values.Unknown:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            UnitType t = obj as UnitType;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( UnitType t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( UnitType myUnitType )
        {
            return ( ( _BaseMinimum <= (byte)myUnitType.BaseValue ) &&
                     ( (byte)myUnitType.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( UnitType myUnitType )
        {
            // return true for any type entries marked as valid
            switch ((byte)myUnitType.BaseValue)
            {
            case (byte)Values.Unknown:
                return true;
            default:
                break;
            }

            return UnitType.IsInRange( myUnitType );
        }

        public static implicit operator UnitType( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"UnitType instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new UnitType();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator UnitType( byte baseValue )
        {
            var instance = new UnitType();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class UnitType

    //////////////////////////////////////////////////////////////////////////
    // RPM, BIPOLAR
    //////////////////////////////////////////////////////////////////////////
    public class RPMBipolar : BaseNumericType
    {
        /* Revolutions Per Minute from 0 to 8100 with single resolution */
        public enum Values : short
        {
            // 0x1fff
            NotFitted = 8191,
            // 0x1ffe
            Error = 8190,
        };

        public const double MinimumValue = ( ( (double)-8100 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)8100 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -8100;
        private const short _BaseMaximum = 8100;
        private const short _DefaultBaseValue = (short)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public RPMBipolar()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public RPMBipolar( double initialValue )
        {
            this.Value = initialValue;
        }

        public RPMBipolar( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-8100 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)8100 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => " RPM";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 14;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (short)( Values.Error );
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (short)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (short)Values.Error:
                        case (short)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (short)this.BaseValue )
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            RPMBipolar t = obj as RPMBipolar;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( RPMBipolar t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( RPMBipolar myRPMBipolar )
        {
            return ( ( _BaseMinimum <= (short)myRPMBipolar.BaseValue ) &&
                     ( (short)myRPMBipolar.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( RPMBipolar myRPMBipolar )
        {
            // return true for any type entries marked as valid
            switch ((short)myRPMBipolar.BaseValue)
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            return RPMBipolar.IsInRange( myRPMBipolar );
        }

        public static implicit operator RPMBipolar( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"RPMBipolar instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"RPMBipolar instantiated with baseValue ({baseValue}) < RPMBipolar.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new RPMBipolar();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator RPMBipolar( short baseValue )
        {
            var instance = new RPMBipolar();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class RPMBipolar

    //////////////////////////////////////////////////////////////////////////
    // PERCENTAGE, BIPOLAR
    //////////////////////////////////////////////////////////////////////////
    public class PercentageBipolar : BaseNumericType
    {
        /* Percentage from -100 to 100 % with 5-milli-% resolution. Replaces, yet is bit compatible with, the now deprecated Demand, Bipolar type. */
        public enum Values : short
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        public const double MinimumValue = ( ( (double)-20000 * (double)1 ) / (double)200 ) + 0.0;
        public const double MaximumValue = ( ( (double)20000 * (double)1 ) / (double)200 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -20000;
        private const short _BaseMaximum = 20000;
        private const short _DefaultBaseValue = (short)Values.NotFitted;

        private const long _ScaleMultiplier = 200;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PercentageBipolar()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public PercentageBipolar( double initialValue )
        {
            this.Value = initialValue;
        }

        public PercentageBipolar( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-20000 * (double)1 ) / (double)200 ) + 0.0;

        public override double NominalMaximum => ( ( (double)20000 * (double)1 ) / (double)200 ) + 0.0;

        public override string Units => "%";

        public override double Resolution => ( (double)1 / (double)200 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (short)( Values.Error );
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (short)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (short)Values.Error:
                        case (short)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (short)this.BaseValue )
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            PercentageBipolar t = obj as PercentageBipolar;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( PercentageBipolar t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( PercentageBipolar myPercentageBipolar )
        {
            return ( ( _BaseMinimum <= (short)myPercentageBipolar.BaseValue ) &&
                     ( (short)myPercentageBipolar.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PercentageBipolar myPercentageBipolar )
        {
            // return true for any type entries marked as valid
            switch ((short)myPercentageBipolar.BaseValue)
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            return PercentageBipolar.IsInRange( myPercentageBipolar );
        }

        public static implicit operator PercentageBipolar( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"PercentageBipolar instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"PercentageBipolar instantiated with baseValue ({baseValue}) < PercentageBipolar.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new PercentageBipolar();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator PercentageBipolar( short baseValue )
        {
            var instance = new PercentageBipolar();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PercentageBipolar

    //////////////////////////////////////////////////////////////////////////
    // PERCENTAGE, UNIPOLAR
    //////////////////////////////////////////////////////////////////////////
    public class PercentageUnipolar : BaseNumericType
    {
        /* Percentage from 0 to 100 % with 5-milli-% resolution. Replaces, yet is bit compatible with, the now deprecated Demand type. */
        public enum Values : ushort
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)200 ) + 0.0;
        public const double MaximumValue = ( ( (double)20000 * (double)1 ) / (double)200 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 20000;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 200;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PercentageUnipolar()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public PercentageUnipolar( double initialValue )
        {
            this.Value = initialValue;
        }

        public PercentageUnipolar( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)200 ) + 0.0;

        public override double NominalMaximum => ( ( (double)20000 * (double)1 ) / (double)200 ) + 0.0;

        public override string Units => "%";

        public override double Resolution => ( (double)1 / (double)200 );

        public override uint BaseWidth => 15;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                ushort baseValue = (ushort)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            PercentageUnipolar t = obj as PercentageUnipolar;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( PercentageUnipolar t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( PercentageUnipolar myPercentageUnipolar )
        {
            return ( ( _BaseMinimum <= (ushort)myPercentageUnipolar.BaseValue ) &&
                     ( (ushort)myPercentageUnipolar.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PercentageUnipolar myPercentageUnipolar )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myPercentageUnipolar.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return PercentageUnipolar.IsInRange( myPercentageUnipolar );
        }

        public static implicit operator PercentageUnipolar( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"PercentageUnipolar instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new PercentageUnipolar();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator PercentageUnipolar( ushort baseValue )
        {
            var instance = new PercentageUnipolar();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PercentageUnipolar

    //////////////////////////////////////////////////////////////////////////
    // PERCENTAGE, SHORTER
    //////////////////////////////////////////////////////////////////////////
    public class PercentageShorter : BaseNumericType
    {
        /* Percentage from 0 to 100 percent with single percent resolution */
        public enum Values : byte
        {
            // 0x7f
            NotFitted = 127,
            // 0x7e
            Error = 126,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)100 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 100;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PercentageShorter()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public PercentageShorter( double initialValue )
        {
            this.Value = initialValue;
        }

        public PercentageShorter( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)100 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "%";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 7;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            PercentageShorter t = obj as PercentageShorter;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( PercentageShorter t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( PercentageShorter myPercentageShorter )
        {
            return ( ( _BaseMinimum <= (byte)myPercentageShorter.BaseValue ) &&
                     ( (byte)myPercentageShorter.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PercentageShorter myPercentageShorter )
        {
            // return true for any type entries marked as valid
            switch ((byte)myPercentageShorter.BaseValue)
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return PercentageShorter.IsInRange( myPercentageShorter );
        }

        public static implicit operator PercentageShorter( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"PercentageShorter instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new PercentageShorter();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator PercentageShorter( byte baseValue )
        {
            var instance = new PercentageShorter();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PercentageShorter

    //////////////////////////////////////////////////////////////////////////
    // SIGNAL
    //////////////////////////////////////////////////////////////////////////
    public class Signal : BaseNumericType
    {
        /* Signal from -20 to 120 % with 5-milli-% resolution */
        public enum Values : short
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        public const double MinimumValue = ( ( (double)-4000 * (double)1 ) / (double)200 ) + 0.0;
        public const double MaximumValue = ( ( (double)24000 * (double)1 ) / (double)200 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -4000;
        private const short _BaseMaximum = 24000;
        private const short _DefaultBaseValue = (short)Values.NotFitted;

        private const long _ScaleMultiplier = 200;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Signal()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Signal( double initialValue )
        {
            this.Value = initialValue;
        }

        public Signal( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)200 ) + 0.0;

        public override double NominalMaximum => ( ( (double)20000 * (double)1 ) / (double)200 ) + 0.0;

        public override string Units => "%";

        public override double Resolution => ( (double)1 / (double)200 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (short)( Values.Error );
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (short)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (short)Values.Error:
                        case (short)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (short)this.BaseValue )
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Signal t = obj as Signal;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Signal t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Signal mySignal )
        {
            return ( ( _BaseMinimum <= (short)mySignal.BaseValue ) &&
                     ( (short)mySignal.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Signal mySignal )
        {
            // return true for any type entries marked as valid
            switch ((short)mySignal.BaseValue)
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            return Signal.IsInRange( mySignal );
        }

        public static implicit operator Signal( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"Signal instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"Signal instantiated with baseValue ({baseValue}) < Signal.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new Signal();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator Signal( short baseValue )
        {
            var instance = new Signal();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Signal

    //////////////////////////////////////////////////////////////////////////
    // CONTROL STATION ID
    //////////////////////////////////////////////////////////////////////////
    public class ControlStationID : BaseNumericType
    {
        /* Control Station Identifier within the Vessel (maximum of 6 Control Stations per Vessel) */
        public enum Values : byte
        {
            // 0x7
            None = 7,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)5 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 5;
        public const byte _DefaultBaseValue = 15;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ControlStationID()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public ControlStationID( double initialValue )
        {
            this.Value = initialValue;
        }

        public ControlStationID( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)5 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 4;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = _DefaultBaseValue;
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (byte)Values.None:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = String.Empty;
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return this.DefaultBaseValue.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            ControlStationID t = obj as ControlStationID;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( ControlStationID t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( ControlStationID myControlStationID )
        {
            return ( ( _BaseMinimum <= (byte)myControlStationID.BaseValue ) &&
                     ( (byte)myControlStationID.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( ControlStationID myControlStationID )
        {
            return ControlStationID.IsInRange( myControlStationID );
        }

        public static implicit operator ControlStationID( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"ControlStationID instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new ControlStationID();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator ControlStationID( byte baseValue )
        {
            var instance = new ControlStationID();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class ControlStationID

    //////////////////////////////////////////////////////////////////////////
    // TEMPERATURE, BIPOLAR, SHORTISH
    //////////////////////////////////////////////////////////////////////////
    public class TemperatureBipolarShortish : BaseNumericType
    {
        /* Temperature from -256 to 250 degrees-Celsius with single degree-Celsius resolution */
        public enum Values : short
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
            // 0xfd
            OK = 253,
            // 0xfc
            OutOfLimit = 252,
        };

        public const double MinimumValue = ( ( (double)-256 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)250 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -256;
        private const short _BaseMaximum = 250;
        private const short _DefaultBaseValue = (short)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TemperatureBipolarShortish()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public TemperatureBipolarShortish( double initialValue )
        {
            this.Value = initialValue;
        }

        public TemperatureBipolarShortish( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-256 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)250 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "°C";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 9;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (short)( Values.Error );
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (short)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (short)Values.OutOfLimit:
                        case (short)Values.OK:
                        case (short)Values.Error:
                        case (short)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (short)this.BaseValue )
            {
            case (short)Values.OutOfLimit:
            case (short)Values.OK:
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            TemperatureBipolarShortish t = obj as TemperatureBipolarShortish;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( TemperatureBipolarShortish t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( TemperatureBipolarShortish myTemperatureBipolarShortish )
        {
            return ( ( _BaseMinimum <= (short)myTemperatureBipolarShortish.BaseValue ) &&
                     ( (short)myTemperatureBipolarShortish.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( TemperatureBipolarShortish myTemperatureBipolarShortish )
        {
            // return true for any type entries marked as valid
            switch ((short)myTemperatureBipolarShortish.BaseValue)
            {
            case (short)Values.OutOfLimit:
            case (short)Values.OK:
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            return TemperatureBipolarShortish.IsInRange( myTemperatureBipolarShortish );
        }

        public static implicit operator TemperatureBipolarShortish( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"TemperatureBipolarShortish instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"TemperatureBipolarShortish instantiated with baseValue ({baseValue}) < TemperatureBipolarShortish.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new TemperatureBipolarShortish();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator TemperatureBipolarShortish( short baseValue )
        {
            var instance = new TemperatureBipolarShortish();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class TemperatureBipolarShortish

    //////////////////////////////////////////////////////////////////////////
    // PRESSURE, SHORT
    //////////////////////////////////////////////////////////////////////////
    public class PressureShort : BaseNumericType
    {
        /* Pressure from 0 to 25000 kilo-Pascal with hecto-kilo-Pascal resolution (0 to 250 bar with bar resolution) */
        public enum Values : byte
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
            // 0xfd
            OK = 253,
            // 0xfc
            OutOfLimit = 252,
        };

        public const double MinimumValue = ( ( (double)0 * (double)100 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)250 * (double)100 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 250;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 100;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PressureShort()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public PressureShort( double initialValue )
        {
            this.Value = initialValue;
        }

        public PressureShort( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)100 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)250 * (double)100 ) / (double)1 ) + 0.0;

        public override string Units => " kPa";

        public override double Resolution => ( (double)100 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (byte)Values.OutOfLimit:
                        case (byte)Values.OK:
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.OutOfLimit:
            case (byte)Values.OK:
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            PressureShort t = obj as PressureShort;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( PressureShort t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( PressureShort myPressureShort )
        {
            return ( ( _BaseMinimum <= (byte)myPressureShort.BaseValue ) &&
                     ( (byte)myPressureShort.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( PressureShort myPressureShort )
        {
            // return true for any type entries marked as valid
            switch ((byte)myPressureShort.BaseValue)
            {
            case (byte)Values.OutOfLimit:
            case (byte)Values.OK:
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return PressureShort.IsInRange( myPressureShort );
        }

        public static implicit operator PressureShort( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"PressureShort instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new PressureShort();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator PressureShort( byte baseValue )
        {
            var instance = new PressureShort();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class PressureShort

    //////////////////////////////////////////////////////////////////////////
    // ANGLE DEGREES, LONG
    //////////////////////////////////////////////////////////////////////////
    public class AngleDegreesLong : BaseNumericType
    {
        /* Angle from 0 to 360 degrees with extremely fine resolution. */
        public enum Values : uint
        {
            // 0xffffffff
            NotFitted = 4294967295,
            // 0xfffffffe
            Error = 4294967294,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)10000000 ) + 0.0;
        public const double MaximumValue = ( ( (double)3600000000 * (double)1 ) / (double)10000000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const uint _BaseMinimum = 0;
        private const uint _BaseMaximum = 3600000000;
        private const uint _DefaultBaseValue = (uint)Values.NotFitted;

        private const long _ScaleMultiplier = 10000000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public AngleDegreesLong()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public AngleDegreesLong( double initialValue )
        {
            this.Value = initialValue;
        }

        public AngleDegreesLong( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)10000000 ) + 0.0;

        public override double NominalMaximum => ( ( (double)3600000000 * (double)1 ) / (double)10000000 ) + 0.0;

        public override string Units => "°";

        public override double Resolution => ( (double)1 / (double)10000000 );

        public override uint BaseWidth => 32;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                uint baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (uint)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (uint)( Values.Error );
                    }
                    else
                    {
                        baseValue = (uint)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (uint)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                uint baseValue = (uint)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (uint)Values.Error:
                        case (uint)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (uint)this.BaseValue ) &&
                     ( (uint)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (uint)this.BaseValue )
            {
            case (uint)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            AngleDegreesLong t = obj as AngleDegreesLong;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( AngleDegreesLong t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( AngleDegreesLong myAngleDegreesLong )
        {
            return ( ( _BaseMinimum <= (uint)myAngleDegreesLong.BaseValue ) &&
                     ( (uint)myAngleDegreesLong.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( AngleDegreesLong myAngleDegreesLong )
        {
            // return true for any type entries marked as valid
            switch ((uint)myAngleDegreesLong.BaseValue)
            {
            case (uint)Values.NotFitted:
                return true;
            default:
                break;
            }

            return AngleDegreesLong.IsInRange( myAngleDegreesLong );
        }

        public static implicit operator AngleDegreesLong( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"AngleDegreesLong instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new AngleDegreesLong();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator AngleDegreesLong( uint baseValue )
        {
            var instance = new AngleDegreesLong();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class AngleDegreesLong

    //////////////////////////////////////////////////////////////////////////
    // ANGLE DEGREES, BIPOLAR, LONG
    //////////////////////////////////////////////////////////////////////////
    public class AngleDegreesBipolarLong : BaseNumericType
    {
        /* Angle from -180 to 180 degrees with extremely fine resolution (7 DP). Suitable for Lat/Long.
Google Maps works to 6 DP. E.g. -43.539036, 172.582886 is the location of my favourite table at my favourite cafe.
In UTM this is Easting 627885.74, Northing 5178106.32 (Zone = 59G). */
        public enum Values : int
        {
            // 0x7fffffff
            NotFitted = 2147483647,
            // 0x7ffffffe
            Error = 2147483646,
        };

        public const double MinimumValue = ( ( (double)-1800000000 * (double)1 ) / (double)10000000 ) + 0.0;
        public const double MaximumValue = ( ( (double)1800000000 * (double)1 ) / (double)10000000 ) + 0.0;

        private const int _BaseOffset = 0;
        private const int _BaseMinimum = -1800000000;
        private const int _BaseMaximum = 1800000000;
        private const int _DefaultBaseValue = (int)Values.NotFitted;

        private const long _ScaleMultiplier = 10000000;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public AngleDegreesBipolarLong()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public AngleDegreesBipolarLong( double initialValue )
        {
            this.Value = initialValue;
        }

        public AngleDegreesBipolarLong( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-1800000000 * (double)1 ) / (double)10000000 ) + 0.0;

        public override double NominalMaximum => ( ( (double)1800000000 * (double)1 ) / (double)10000000 ) + 0.0;

        public override string Units => "°";

        public override double Resolution => ( (double)1 / (double)10000000 );

        public override uint BaseWidth => 32;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                int baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (int)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (int)( Values.Error );
                    }
                    else
                    {
                        baseValue = (int)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (int)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                int baseValue = (int)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (int)Values.Error:
                        case (int)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (int)this.BaseValue ) &&
                     ( (int)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (int)this.BaseValue )
            {
            case (int)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            AngleDegreesBipolarLong t = obj as AngleDegreesBipolarLong;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( AngleDegreesBipolarLong t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( AngleDegreesBipolarLong myAngleDegreesBipolarLong )
        {
            return ( ( _BaseMinimum <= (int)myAngleDegreesBipolarLong.BaseValue ) &&
                     ( (int)myAngleDegreesBipolarLong.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( AngleDegreesBipolarLong myAngleDegreesBipolarLong )
        {
            // return true for any type entries marked as valid
            switch ((int)myAngleDegreesBipolarLong.BaseValue)
            {
            case (int)Values.NotFitted:
                return true;
            default:
                break;
            }

            return AngleDegreesBipolarLong.IsInRange( myAngleDegreesBipolarLong );
        }

        public static implicit operator AngleDegreesBipolarLong( Int64 baseValue )
        {
            if ( baseValue > int.MaxValue )
            {
                throw new InvalidCastException( $"AngleDegreesBipolarLong instantiated with baseValue ({baseValue}) > int.MaxValue ({int.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"AngleDegreesBipolarLong instantiated with baseValue ({baseValue}) < AngleDegreesBipolarLong.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new AngleDegreesBipolarLong();
                instance.BaseValue = (int)baseValue;
                return instance;
            }
        }

        public static implicit operator AngleDegreesBipolarLong( int baseValue )
        {
            var instance = new AngleDegreesBipolarLong();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class AngleDegreesBipolarLong

    //////////////////////////////////////////////////////////////////////////
    // ANGLE DEGREES, BIPOLAR, HIGH, LONGISH
    //////////////////////////////////////////////////////////////////////////
    public class AngleDegreesBipolarHighLongish : BaseNumericType
    {
        /* Angle from -360.0 to 360.0 degrees with 0.01 degree resolution */
        public enum Values : int
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        public const double MinimumValue = ( ( (double)-36000 * (double)1 ) / (double)100 ) + 0.0;
        public const double MaximumValue = ( ( (double)36000 * (double)1 ) / (double)100 ) + 0.0;

        private const int _BaseOffset = 0;
        private const int _BaseMinimum = -36000;
        private const int _BaseMaximum = 36000;
        private const int _DefaultBaseValue = (int)Values.NotFitted;

        private const long _ScaleMultiplier = 100;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public AngleDegreesBipolarHighLongish()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public AngleDegreesBipolarHighLongish( double initialValue )
        {
            this.Value = initialValue;
        }

        public AngleDegreesBipolarHighLongish( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-36000 * (double)1 ) / (double)100 ) + 0.0;

        public override double NominalMaximum => ( ( (double)36000 * (double)1 ) / (double)100 ) + 0.0;

        public override string Units => "°";

        public override double Resolution => ( (double)1 / (double)100 );

        public override uint BaseWidth => 17;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                int baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (int)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (int)( Values.Error );
                    }
                    else
                    {
                        baseValue = (int)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (int)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                int baseValue = (int)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (int)Values.Error:
                        case (int)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (int)this.BaseValue ) &&
                     ( (int)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (int)this.BaseValue )
            {
            case (int)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            AngleDegreesBipolarHighLongish t = obj as AngleDegreesBipolarHighLongish;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( AngleDegreesBipolarHighLongish t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( AngleDegreesBipolarHighLongish myAngleDegreesBipolarHighLongish )
        {
            return ( ( _BaseMinimum <= (int)myAngleDegreesBipolarHighLongish.BaseValue ) &&
                     ( (int)myAngleDegreesBipolarHighLongish.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( AngleDegreesBipolarHighLongish myAngleDegreesBipolarHighLongish )
        {
            // return true for any type entries marked as valid
            switch ((int)myAngleDegreesBipolarHighLongish.BaseValue)
            {
            case (int)Values.NotFitted:
                return true;
            default:
                break;
            }

            return AngleDegreesBipolarHighLongish.IsInRange( myAngleDegreesBipolarHighLongish );
        }

        public static implicit operator AngleDegreesBipolarHighLongish( Int64 baseValue )
        {
            if ( baseValue > int.MaxValue )
            {
                throw new InvalidCastException( $"AngleDegreesBipolarHighLongish instantiated with baseValue ({baseValue}) > int.MaxValue ({int.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"AngleDegreesBipolarHighLongish instantiated with baseValue ({baseValue}) < AngleDegreesBipolarHighLongish.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new AngleDegreesBipolarHighLongish();
                instance.BaseValue = (int)baseValue;
                return instance;
            }
        }

        public static implicit operator AngleDegreesBipolarHighLongish( int baseValue )
        {
            var instance = new AngleDegreesBipolarHighLongish();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class AngleDegreesBipolarHighLongish

    //////////////////////////////////////////////////////////////////////////
    // ANGLE DEGREES, BIPOLAR, SUPER HIGH, LONGISH
    //////////////////////////////////////////////////////////////////////////
    public class AngleDegreesBipolarSuperHighLongish : BaseNumericType
    {
        /* Angle from -40000.0 to 40000.0 degrees with 0.1 degree resolution */
        public enum Values : int
        {
            // 0x7ffff
            NotFitted = 524287,
            // 0x7fffe
            Error = 524286,
        };

        public const double MinimumValue = ( ( (double)-400000 * (double)1 ) / (double)10 ) + 0.0;
        public const double MaximumValue = ( ( (double)400000 * (double)1 ) / (double)10 ) + 0.0;

        private const int _BaseOffset = 0;
        private const int _BaseMinimum = -400000;
        private const int _BaseMaximum = 400000;
        private const int _DefaultBaseValue = (int)Values.NotFitted;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public AngleDegreesBipolarSuperHighLongish()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public AngleDegreesBipolarSuperHighLongish( double initialValue )
        {
            this.Value = initialValue;
        }

        public AngleDegreesBipolarSuperHighLongish( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-400000 * (double)1 ) / (double)10 ) + 0.0;

        public override double NominalMaximum => ( ( (double)400000 * (double)1 ) / (double)10 ) + 0.0;

        public override string Units => "°";

        public override double Resolution => ( (double)1 / (double)10 );

        public override uint BaseWidth => 20;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                int baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (int)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (int)( Values.Error );
                    }
                    else
                    {
                        baseValue = (int)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (int)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                int baseValue = (int)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (int)Values.Error:
                        case (int)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (int)this.BaseValue ) &&
                     ( (int)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (int)this.BaseValue )
            {
            case (int)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            AngleDegreesBipolarSuperHighLongish t = obj as AngleDegreesBipolarSuperHighLongish;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( AngleDegreesBipolarSuperHighLongish t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( AngleDegreesBipolarSuperHighLongish myAngleDegreesBipolarSuperHighLongish )
        {
            return ( ( _BaseMinimum <= (int)myAngleDegreesBipolarSuperHighLongish.BaseValue ) &&
                     ( (int)myAngleDegreesBipolarSuperHighLongish.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( AngleDegreesBipolarSuperHighLongish myAngleDegreesBipolarSuperHighLongish )
        {
            // return true for any type entries marked as valid
            switch ((int)myAngleDegreesBipolarSuperHighLongish.BaseValue)
            {
            case (int)Values.NotFitted:
                return true;
            default:
                break;
            }

            return AngleDegreesBipolarSuperHighLongish.IsInRange( myAngleDegreesBipolarSuperHighLongish );
        }

        public static implicit operator AngleDegreesBipolarSuperHighLongish( Int64 baseValue )
        {
            if ( baseValue > int.MaxValue )
            {
                throw new InvalidCastException( $"AngleDegreesBipolarSuperHighLongish instantiated with baseValue ({baseValue}) > int.MaxValue ({int.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"AngleDegreesBipolarSuperHighLongish instantiated with baseValue ({baseValue}) < AngleDegreesBipolarSuperHighLongish.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new AngleDegreesBipolarSuperHighLongish();
                instance.BaseValue = (int)baseValue;
                return instance;
            }
        }

        public static implicit operator AngleDegreesBipolarSuperHighLongish( int baseValue )
        {
            var instance = new AngleDegreesBipolarSuperHighLongish();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class AngleDegreesBipolarSuperHighLongish

    //////////////////////////////////////////////////////////////////////////
    // VELOCITY, BIPOLAR
    //////////////////////////////////////////////////////////////////////////
    public class VelocityBipolar : BaseNumericType
    {
        /* Velocity from -65.50 m/s to 65.50 m/s with 0.002 m/s resolution. */
        public enum Values : short
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        public const double MinimumValue = ( ( (double)-32750 * (double)1 ) / (double)500 ) + 0.0;
        public const double MaximumValue = ( ( (double)32750 * (double)1 ) / (double)500 ) + 0.0;

        private const int _BaseOffset = 0;
        private const short _BaseMinimum = -32750;
        private const short _BaseMaximum = 32750;
        private const short _DefaultBaseValue = (short)Values.NotFitted;

        private const long _ScaleMultiplier = 500;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public VelocityBipolar()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public VelocityBipolar( double initialValue )
        {
            this.Value = initialValue;
        }

        public VelocityBipolar( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-32750 * (double)1 ) / (double)500 ) + 0.0;

        public override double NominalMaximum => ( ( (double)32750 * (double)1 ) / (double)500 ) + 0.0;

        public override string Units => " m/s";

        public override double Resolution => ( (double)1 / (double)500 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                short baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (short)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (short)( Values.Error );
                    }
                    else
                    {
                        baseValue = (short)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (short)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                short baseValue = (short)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (short)Values.Error:
                        case (short)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (short)this.BaseValue ) &&
                     ( (short)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (short)this.BaseValue )
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            VelocityBipolar t = obj as VelocityBipolar;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( VelocityBipolar t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( VelocityBipolar myVelocityBipolar )
        {
            return ( ( _BaseMinimum <= (short)myVelocityBipolar.BaseValue ) &&
                     ( (short)myVelocityBipolar.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( VelocityBipolar myVelocityBipolar )
        {
            // return true for any type entries marked as valid
            switch ((short)myVelocityBipolar.BaseValue)
            {
            case (short)Values.NotFitted:
                return true;
            default:
                break;
            }

            return VelocityBipolar.IsInRange( myVelocityBipolar );
        }

        public static implicit operator VelocityBipolar( Int64 baseValue )
        {
            if ( baseValue > short.MaxValue )
            {
                throw new InvalidCastException( $"VelocityBipolar instantiated with baseValue ({baseValue}) > short.MaxValue ({short.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"VelocityBipolar instantiated with baseValue ({baseValue}) < VelocityBipolar.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new VelocityBipolar();
                instance.BaseValue = (short)baseValue;
                return instance;
            }
        }

        public static implicit operator VelocityBipolar( short baseValue )
        {
            var instance = new VelocityBipolar();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class VelocityBipolar

    //////////////////////////////////////////////////////////////////////////
    // DISTANCE, SUPER HIGH, BIPOLAR, LONG
    //////////////////////////////////////////////////////////////////////////
    public class DistanceSuperHighBipolarLong : BaseNumericType
    {
        /* Distance from -214748300.0 to 214748300.0 m with 0.1 m resolution. */
        public enum Values : int
        {
            // 0x7fffffff
            NotFitted = 2147483647,
            // 0x7ffffffe
            Error = 2147483646,
        };

        public const double MinimumValue = ( ( (double)-2147483000 * (double)1 ) / (double)10 ) + 0.0;
        public const double MaximumValue = ( ( (double)2147483000 * (double)1 ) / (double)10 ) + 0.0;

        private const int _BaseOffset = 0;
        private const int _BaseMinimum = -2147483000;
        private const int _BaseMaximum = 2147483000;
        private const int _DefaultBaseValue = (int)Values.NotFitted;

        private const long _ScaleMultiplier = 10;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DistanceSuperHighBipolarLong()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public DistanceSuperHighBipolarLong( double initialValue )
        {
            this.Value = initialValue;
        }

        public DistanceSuperHighBipolarLong( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-2147483000 * (double)1 ) / (double)10 ) + 0.0;

        public override double NominalMaximum => ( ( (double)2147483000 * (double)1 ) / (double)10 ) + 0.0;

        public override string Units => " m";

        public override double Resolution => ( (double)1 / (double)10 );

        public override uint BaseWidth => 32;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                int baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (int)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (int)( Values.Error );
                    }
                    else
                    {
                        baseValue = (int)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (int)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                int baseValue = (int)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (int)Values.Error:
                        case (int)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (int)this.BaseValue ) &&
                     ( (int)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (int)this.BaseValue )
            {
            case (int)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            DistanceSuperHighBipolarLong t = obj as DistanceSuperHighBipolarLong;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( DistanceSuperHighBipolarLong t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( DistanceSuperHighBipolarLong myDistanceSuperHighBipolarLong )
        {
            return ( ( _BaseMinimum <= (int)myDistanceSuperHighBipolarLong.BaseValue ) &&
                     ( (int)myDistanceSuperHighBipolarLong.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( DistanceSuperHighBipolarLong myDistanceSuperHighBipolarLong )
        {
            // return true for any type entries marked as valid
            switch ((int)myDistanceSuperHighBipolarLong.BaseValue)
            {
            case (int)Values.NotFitted:
                return true;
            default:
                break;
            }

            return DistanceSuperHighBipolarLong.IsInRange( myDistanceSuperHighBipolarLong );
        }

        public static implicit operator DistanceSuperHighBipolarLong( Int64 baseValue )
        {
            if ( baseValue > int.MaxValue )
            {
                throw new InvalidCastException( $"DistanceSuperHighBipolarLong instantiated with baseValue ({baseValue}) > int.MaxValue ({int.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"DistanceSuperHighBipolarLong instantiated with baseValue ({baseValue}) < DistanceSuperHighBipolarLong.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new DistanceSuperHighBipolarLong();
                instance.BaseValue = (int)baseValue;
                return instance;
            }
        }

        public static implicit operator DistanceSuperHighBipolarLong( int baseValue )
        {
            var instance = new DistanceSuperHighBipolarLong();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class DistanceSuperHighBipolarLong

    //////////////////////////////////////////////////////////////////////////
    // VALIDATED UINT8
    //////////////////////////////////////////////////////////////////////////
    public class ValidatedUInt8 : BaseNumericType
    {
        /* An 8 bit unsigned integer, slightly truncated to allow for error values. */
        public enum Values : byte
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)253 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 253;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ValidatedUInt8()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public ValidatedUInt8( double initialValue )
        {
            this.Value = initialValue;
        }

        public ValidatedUInt8( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)253 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            ValidatedUInt8 t = obj as ValidatedUInt8;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( ValidatedUInt8 t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( ValidatedUInt8 myValidatedUInt8 )
        {
            return ( ( _BaseMinimum <= (byte)myValidatedUInt8.BaseValue ) &&
                     ( (byte)myValidatedUInt8.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( ValidatedUInt8 myValidatedUInt8 )
        {
            // return true for any type entries marked as valid
            switch ((byte)myValidatedUInt8.BaseValue)
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return ValidatedUInt8.IsInRange( myValidatedUInt8 );
        }

        public static implicit operator ValidatedUInt8( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"ValidatedUInt8 instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new ValidatedUInt8();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator ValidatedUInt8( byte baseValue )
        {
            var instance = new ValidatedUInt8();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class ValidatedUInt8

    //////////////////////////////////////////////////////////////////////////
    // VALIDATED UINT16
    //////////////////////////////////////////////////////////////////////////
    public class ValidatedUInt16 : BaseNumericType
    {
        /* A 16 bit unsigned integer, slightly truncated to allow for error values. */
        public enum Values : ushort
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)65533 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65533;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ValidatedUInt16()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public ValidatedUInt16( double initialValue )
        {
            this.Value = initialValue;
        }

        public ValidatedUInt16( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)65533 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                ushort baseValue = (ushort)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            ValidatedUInt16 t = obj as ValidatedUInt16;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( ValidatedUInt16 t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( ValidatedUInt16 myValidatedUInt16 )
        {
            return ( ( _BaseMinimum <= (ushort)myValidatedUInt16.BaseValue ) &&
                     ( (ushort)myValidatedUInt16.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( ValidatedUInt16 myValidatedUInt16 )
        {
            // return true for any type entries marked as valid
            switch ((ushort)myValidatedUInt16.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return ValidatedUInt16.IsInRange( myValidatedUInt16 );
        }

        public static implicit operator ValidatedUInt16( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"ValidatedUInt16 instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new ValidatedUInt16();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator ValidatedUInt16( ushort baseValue )
        {
            var instance = new ValidatedUInt16();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class ValidatedUInt16

    //////////////////////////////////////////////////////////////////////////
    // VALIDATED INT8
    //////////////////////////////////////////////////////////////////////////
    public class ValidatedInt8 : BaseNumericType
    {
        /* An 8 bit signed integer, slightly truncated to allow for error values. */
        public enum Values : sbyte
        {
            // 0x7f
            NotFitted = 127,
            // 0x7e
            Error = 126,
        };

        public const double MinimumValue = ( ( (double)-128 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)125 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const sbyte _BaseMinimum = -128;
        private const sbyte _BaseMaximum = 125;
        private const sbyte _DefaultBaseValue = (sbyte)Values.NotFitted;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ValidatedInt8()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public ValidatedInt8( double initialValue )
        {
            this.Value = initialValue;
        }

        public ValidatedInt8( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)-128 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)125 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 8;

        public override bool IsSigned => true;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                sbyte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (sbyte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (sbyte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (sbyte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (sbyte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                sbyte baseValue = (sbyte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (sbyte)Values.Error:
                        case (sbyte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (sbyte)this.BaseValue ) &&
                     ( (sbyte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (sbyte)this.BaseValue )
            {
            case (sbyte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            ValidatedInt8 t = obj as ValidatedInt8;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( ValidatedInt8 t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( ValidatedInt8 myValidatedInt8 )
        {
            return ( ( _BaseMinimum <= (sbyte)myValidatedInt8.BaseValue ) &&
                     ( (sbyte)myValidatedInt8.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( ValidatedInt8 myValidatedInt8 )
        {
            // return true for any type entries marked as valid
            switch ((sbyte)myValidatedInt8.BaseValue)
            {
            case (sbyte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return ValidatedInt8.IsInRange( myValidatedInt8 );
        }

        public static implicit operator ValidatedInt8( Int64 baseValue )
        {
            if ( baseValue > sbyte.MaxValue )
            {
                throw new InvalidCastException( $"ValidatedInt8 instantiated with baseValue ({baseValue}) > sbyte.MaxValue ({sbyte.MaxValue})" );
            }
            else if ( baseValue < _BaseMinimum )
            {
                throw new InvalidCastException( $"ValidatedInt8 instantiated with baseValue ({baseValue}) < ValidatedInt8.Minimum ({_BaseMinimum})" );
            }
            else
            {
                var instance = new ValidatedInt8();
                instance.BaseValue = (sbyte)baseValue;
                return instance;
            }
        }

        public static implicit operator ValidatedInt8( sbyte baseValue )
        {
            var instance = new ValidatedInt8();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class ValidatedInt8

    //////////////////////////////////////////////////////////////////////////
    // GUID28
    //////////////////////////////////////////////////////////////////////////
    public class GUID28 : BaseNumericType
    {
        public enum Values : uint
        {
            // 0x0
            None = 0,
            // 0xfffffff
            Error = 268435455,
        };

        public const double MinimumValue = ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)268435454 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const uint _BaseMinimum = 1;
        private const uint _BaseMaximum = 268435454;
        public const uint _DefaultBaseValue = 268435455;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public GUID28()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public GUID28( double initialValue )
        {
            this.Value = initialValue;
        }

        public GUID28( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)268435454 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 28;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                uint baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (uint)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (uint)( Values.Error );
                    }
                    else
                    {
                        baseValue = (uint)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (uint)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                uint baseValue = (uint)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (uint)Values.None:
                        case (uint)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (uint)this.BaseValue ) &&
                     ( (uint)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (uint)this.BaseValue )
            {
            case (uint)Values.None:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            GUID28 t = obj as GUID28;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( GUID28 t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( GUID28 myGUID28 )
        {
            return ( ( _BaseMinimum <= (uint)myGUID28.BaseValue ) &&
                     ( (uint)myGUID28.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( GUID28 myGUID28 )
        {
            // return true for any type entries marked as valid
            switch ((uint)myGUID28.BaseValue)
            {
            case (uint)Values.None:
                return true;
            default:
                break;
            }

            return GUID28.IsInRange( myGUID28 );
        }

        public static implicit operator GUID28( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"GUID28 instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new GUID28();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator GUID28( uint baseValue )
        {
            var instance = new GUID28();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class GUID28

    //////////////////////////////////////////////////////////////////////////
    // KEY32
    //////////////////////////////////////////////////////////////////////////
    public class Key32 : BaseNumericType
    {
        public enum Values : uint
        {
            // 0x0
            Error = 0,
        };

        public const double MinimumValue = ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)4294967295 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const uint _BaseMinimum = 1;
        private const uint _BaseMaximum = 4294967295;
        public const uint _DefaultBaseValue = 4294967295;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Key32()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Key32( double initialValue )
        {
            this.Value = initialValue;
        }

        public Key32( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)1 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)4294967295 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 32;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                uint baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (uint)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (uint)( Values.Error );
                    }
                    else
                    {
                        baseValue = (uint)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (uint)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                uint baseValue = (uint)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (uint)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (uint)this.BaseValue ) &&
                     ( (uint)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Key32 t = obj as Key32;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Key32 t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Key32 myKey32 )
        {
            return ( ( _BaseMinimum <= (uint)myKey32.BaseValue ) &&
                     ( (uint)myKey32.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Key32 myKey32 )
        {
            return Key32.IsInRange( myKey32 );
        }

        public static implicit operator Key32( UInt64 baseValue )
        {
            if ( baseValue > uint.MaxValue )
            {
                throw new InvalidCastException( $"Key32 instantiated with baseValue ({baseValue}) > uint.MaxValue ({uint.MaxValue})" );
            }
            else
            {
                var instance = new Key32();
                instance.BaseValue = (long)(uint)baseValue;
                return instance;
            }
        }

        public static implicit operator Key32( uint baseValue )
        {
            var instance = new Key32();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Key32

    //////////////////////////////////////////////////////////////////////////
    // NODE NUMBER
    //////////////////////////////////////////////////////////////////////////
    public class NodeNumber : BaseNumericType
    {
        public enum Values : byte
        {
            // 0xf
            Error = 15,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;
        public const double MaximumValue = ( ( (double)14 * (double)1 ) / (double)1 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 14;
        public const byte _DefaultBaseValue = 15;

        private const long _ScaleMultiplier = 1;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public NodeNumber()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public NodeNumber( double initialValue )
        {
            this.Value = initialValue;
        }

        public NodeNumber( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)1 ) + 0.0;

        public override double NominalMaximum => ( ( (double)14 * (double)1 ) / (double)1 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)1 );

        public override uint BaseWidth => 4;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (byte)Values.Error:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            NodeNumber t = obj as NodeNumber;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( NodeNumber t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( NodeNumber myNodeNumber )
        {
            return ( ( _BaseMinimum <= (byte)myNodeNumber.BaseValue ) &&
                     ( (byte)myNodeNumber.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( NodeNumber myNodeNumber )
        {
            return NodeNumber.IsInRange( myNodeNumber );
        }

        public static implicit operator NodeNumber( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"NodeNumber instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new NodeNumber();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator NodeNumber( byte baseValue )
        {
            var instance = new NodeNumber();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class NodeNumber

    //////////////////////////////////////////////////////////////////////////
    // CENTI-SECONDS
    //////////////////////////////////////////////////////////////////////////
    public class CentiSeconds : BaseNumericType
    {
        /* Hundredths of a second. This type is not a time-interval because this one is restricted
to represent a proper fraction of a second, rather than any arbitrary time interval. */
        public enum Values : byte
        {
            // 0x7f
            NotFitted = 127,
            // 0x7e
            Error = 126,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)100 ) + 0.0;
        public const double MaximumValue = ( ( (double)99 * (double)1 ) / (double)100 ) + 0.0;

        private const int _BaseOffset = 0;
        private const byte _BaseMinimum = 0;
        private const byte _BaseMaximum = 99;
        private const byte _DefaultBaseValue = (byte)Values.NotFitted;

        private const long _ScaleMultiplier = 100;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public CentiSeconds()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public CentiSeconds( double initialValue )
        {
            this.Value = initialValue;
        }

        public CentiSeconds( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)100 ) + 0.0;

        public override double NominalMaximum => ( ( (double)99 * (double)1 ) / (double)100 ) + 0.0;

        public override string Units => " s";

        public override double Resolution => ( (double)1 / (double)100 );

        public override uint BaseWidth => 7;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                byte baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (byte)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (byte)( Values.Error );
                    }
                    else
                    {
                        baseValue = (byte)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (byte)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                byte baseValue = (byte)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (byte)Values.Error:
                        case (byte)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (byte)this.BaseValue ) &&
                     ( (byte)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (byte)this.BaseValue )
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            CentiSeconds t = obj as CentiSeconds;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( CentiSeconds t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( CentiSeconds myCentiSeconds )
        {
            return ( ( _BaseMinimum <= (byte)myCentiSeconds.BaseValue ) &&
                     ( (byte)myCentiSeconds.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( CentiSeconds myCentiSeconds )
        {
            // return true for any type entries marked as valid
            switch ((byte)myCentiSeconds.BaseValue)
            {
            case (byte)Values.NotFitted:
                return true;
            default:
                break;
            }

            return CentiSeconds.IsInRange( myCentiSeconds );
        }

        public static implicit operator CentiSeconds( UInt64 baseValue )
        {
            if ( baseValue > byte.MaxValue )
            {
                throw new InvalidCastException( $"CentiSeconds instantiated with baseValue ({baseValue}) > byte.MaxValue ({byte.MaxValue})" );
            }
            else
            {
                var instance = new CentiSeconds();
                instance.BaseValue = (long)(byte)baseValue;
                return instance;
            }
        }

        public static implicit operator CentiSeconds( byte baseValue )
        {
            var instance = new CentiSeconds();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class CentiSeconds

    //////////////////////////////////////////////////////////////////////////
    // SPEED, KNOTS
    //////////////////////////////////////////////////////////////////////////
    public class SpeedKnots : BaseNumericType
    {
        /* Speed from 0 to 655 knots with 0.01 knot resolution */
        public enum Values : ushort
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)100 ) + 0.0;
        public const double MaximumValue = ( ( (double)65500 * (double)1 ) / (double)100 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65500;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 100;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public SpeedKnots()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public SpeedKnots( double initialValue )
        {
            this.Value = initialValue;
        }

        public SpeedKnots( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)100 ) + 0.0;

        public override double NominalMaximum => ( ( (double)65500 * (double)1 ) / (double)100 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)100 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                ushort baseValue = (ushort)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            SpeedKnots t = obj as SpeedKnots;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( SpeedKnots t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( SpeedKnots mySpeedKnots )
        {
            return ( ( _BaseMinimum <= (ushort)mySpeedKnots.BaseValue ) &&
                     ( (ushort)mySpeedKnots.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( SpeedKnots mySpeedKnots )
        {
            // return true for any type entries marked as valid
            switch ((ushort)mySpeedKnots.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return SpeedKnots.IsInRange( mySpeedKnots );
        }

        public static implicit operator SpeedKnots( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"SpeedKnots instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new SpeedKnots();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator SpeedKnots( ushort baseValue )
        {
            var instance = new SpeedKnots();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class SpeedKnots

    //////////////////////////////////////////////////////////////////////////
    // SPEED
    //////////////////////////////////////////////////////////////////////////
    public class Speed : BaseNumericType
    {
        /* Speed from 0 to 655 meters per second with 0.01 m/s resolution */
        public enum Values : ushort
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)100 ) + 0.0;
        public const double MaximumValue = ( ( (double)65500 * (double)1 ) / (double)100 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65500;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 100;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Speed()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public Speed( double initialValue )
        {
            this.Value = initialValue;
        }

        public Speed( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)100 ) + 0.0;

        public override double NominalMaximum => ( ( (double)65500 * (double)1 ) / (double)100 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)100 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                ushort baseValue = (ushort)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            Speed t = obj as Speed;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( Speed t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( Speed mySpeed )
        {
            return ( ( _BaseMinimum <= (ushort)mySpeed.BaseValue ) &&
                     ( (ushort)mySpeed.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( Speed mySpeed )
        {
            // return true for any type entries marked as valid
            switch ((ushort)mySpeed.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return Speed.IsInRange( mySpeed );
        }

        public static implicit operator Speed( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"Speed instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new Speed();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator Speed( ushort baseValue )
        {
            var instance = new Speed();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class Speed

    //////////////////////////////////////////////////////////////////////////
    // SPEED, KPH
    //////////////////////////////////////////////////////////////////////////
    public class SpeedKPH : BaseNumericType
    {
        /* Speed from 0 to 655 km per hour with 0.01 km/hr resolution */
        public enum Values : ushort
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        public const double MinimumValue = ( ( (double)0 * (double)1 ) / (double)100 ) + 0.0;
        public const double MaximumValue = ( ( (double)65500 * (double)1 ) / (double)100 ) + 0.0;

        private const int _BaseOffset = 0;
        private const ushort _BaseMinimum = 0;
        private const ushort _BaseMaximum = 65500;
        private const ushort _DefaultBaseValue = (ushort)Values.NotFitted;

        private const long _ScaleMultiplier = 100;
        private const long _ScaleDivisor = 1;

        // PENDING: what should a non-initialised variable be? (controllable by codegen?)
        // Non-initialised types are set to Values.NotFitted if it exists or BaseType.MaxValue

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public SpeedKPH()
        {
            this.BaseValue = (long)_DefaultBaseValue;
        }

        public SpeedKPH( double initialValue )
        {
            this.Value = initialValue;
        }

        public SpeedKPH( Values initialValue )
        {
            this.BaseValue = (long)initialValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string State
        {
            get
            {
                string state = null;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState )
                {
                    state = this.SerialisedValue;
                }
                else
                {
                    bool isValue = this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue );

                    if ( !isValue )
                    {
                        state = Values.Error.ToString();
                    }
                    else
                    {
                        if ( ( numericValue < this.Minimum ) || ( numericValue > this.Maximum ) )
                        {
                            state = Values.Error.ToString();
                        }
                    }
                }

                return state;
            }
        }

        public override double Minimum => MinimumValue;

        public override double Maximum => MaximumValue;

        public override double NominalMinimum => ( ( (double)0 * (double)1 ) / (double)100 ) + 0.0;

        public override double NominalMaximum => ( ( (double)65500 * (double)1 ) / (double)100 ) + 0.0;

        public override string Units => "";

        public override double Resolution => ( (double)1 / (double)100 );

        public override uint BaseWidth => 16;

        public override bool IsSigned => false;


        public override long DefaultBaseValue => (long)_DefaultBaseValue;

        public override long BaseValue
        {
            get
            {
                ushort baseValue = _DefaultBaseValue;

                bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

                if ( isState && Enum.TryParse( this.SerialisedValue, true, out Values stateValue ) )
                {
                    baseValue = (ushort)( stateValue );
                }
                else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
                {
                    double scaledValue = ( ( numericValue * _ScaleMultiplier ) / _ScaleDivisor ) - _BaseOffset;

                    if ( ( scaledValue < _BaseMinimum ) || ( scaledValue > _BaseMaximum ) )
                    {
                        baseValue = (ushort)( Values.Error );
                    }
                    else
                    {
                        baseValue = (ushort)( Math.Round( scaledValue ) );
                    }
                }
                else
                {
                    baseValue = (ushort)Values.Error;
                }

                return (long)baseValue;
            }

            set
            {
                ushort baseValue = (ushort)value;
                if ( ( _BaseMinimum <= baseValue ) &&
                     ( baseValue <= _BaseMaximum ) )
                {
                    // Convert to numeric value
                    double numericValue = ( ( (double)baseValue + _BaseOffset ) * _ScaleDivisor ) / _ScaleMultiplier;

                    this.SerialisedValue = numericValue.ToString();
                }
                else
                {
                    // Convert to state value
                    switch ( baseValue )
                    {
                        case (ushort)Values.Error:
                        case (ushort)Values.NotFitted:
                            Values stateValue = (Values)value;
                            this.SerialisedValue = stateValue.ToString();
                            break;
                        default:
                            this.SerialisedValue = Values.Error.ToString();
                            break;
                    }
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override bool IsInRange()
        {
            return ( ( _BaseMinimum <= (ushort)this.BaseValue ) &&
                     ( (ushort)this.BaseValue <= _BaseMaximum ) );
        }

        public override bool IsValid()
        {
            // Return true for any type entries marked as valid
            switch ( (ushort)this.BaseValue )
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            // Check that value is within range
            return this.IsInRange();
        }

        public override string ToString( bool includeUnits )
        {
             bool isState = EnumHelpers.IsEnumValueName( this.SerialisedValue, typeof( Values ) );

            if ( isState )
            {
                return this.State;
            }
            else if ( this.SerialisedValue.ToDoubleIgnoringAlphas( out double numericValue ) )
            {
                if ( includeUnits && !string.IsNullOrEmpty( this.Units ) )
                {
                    return $"{numericValue.ToString( this.Resolution )}{this.Units}";
                }
                else
                {
                    return numericValue.ToString( this.Resolution );
                }
            }
            else
            {
                return Values.Error.ToString();
            }
        }

        public override bool Equals( System.Object obj )
        {
            if ( obj == null )
            {
                return false;
            }

            SpeedKPH t = obj as SpeedKPH;
            if ( (object)t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public bool Equals( SpeedKPH t )
        {
            if ( t == null )
            {
                return false;
            }

            // Return true if the fields match:
            return ( this.SerialisedValue == t.SerialisedValue );
        }

        public override int GetHashCode()
        {
            return (int) this.BaseValue;
        }

        public static bool IsInRange( SpeedKPH mySpeedKPH )
        {
            return ( ( _BaseMinimum <= (ushort)mySpeedKPH.BaseValue ) &&
                     ( (ushort)mySpeedKPH.BaseValue <= _BaseMaximum ) );
        }

        public static bool IsValid( SpeedKPH mySpeedKPH )
        {
            // return true for any type entries marked as valid
            switch ((ushort)mySpeedKPH.BaseValue)
            {
            case (ushort)Values.NotFitted:
                return true;
            default:
                break;
            }

            return SpeedKPH.IsInRange( mySpeedKPH );
        }

        public static implicit operator SpeedKPH( UInt64 baseValue )
        {
            if ( baseValue > ushort.MaxValue )
            {
                throw new InvalidCastException( $"SpeedKPH instantiated with baseValue ({baseValue}) > ushort.MaxValue ({ushort.MaxValue})" );
            }
            else
            {
                var instance = new SpeedKPH();
                instance.BaseValue = (long)(ushort)baseValue;
                return instance;
            }
        }

        public static implicit operator SpeedKPH( ushort baseValue )
        {
            var instance = new SpeedKPH();
            instance.BaseValue = baseValue;
            return instance;
        }
    } // class SpeedKPH


// Structs

    // FAULT FLAGS, LONG

    public class FaultFlagsLong
    {
        public HamJet.Types.NMEA0183Types.FaultFlags First32Flags = new HamJet.Types.NMEA0183Types.FaultFlags();
        public HamJet.Types.NMEA0183Types.FaultFlags Second32Flags = new HamJet.Types.NMEA0183Types.FaultFlags();
        public HamJet.Types.NMEA0183Types.FaultFlags First32ExtendedFlags = new HamJet.Types.NMEA0183Types.FaultFlags();
        public HamJet.Types.NMEA0183Types.FaultFlags Second32ExtendedFlags = new HamJet.Types.NMEA0183Types.FaultFlags();

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            First32Flags.PackInto( packer );
            Second32Flags.PackInto( packer );
            First32ExtendedFlags.PackInto( packer );
            Second32ExtendedFlags.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            First32Flags.UnpackFrom( unpacker );
            Second32Flags.UnpackFrom( unpacker );
            First32ExtendedFlags.UnpackFrom( unpacker );
            Second32ExtendedFlags.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{First32Flags: {First32Flags}, Second32Flags: {Second32Flags}, First32ExtendedFlags: {First32ExtendedFlags}, Second32ExtendedFlags: {Second32ExtendedFlags}}}";
        }

        public void Deconstruct( out HamJet.Types.NMEA0183Types.FaultFlags First32Flags, out HamJet.Types.NMEA0183Types.FaultFlags Second32Flags, out HamJet.Types.NMEA0183Types.FaultFlags First32ExtendedFlags, out HamJet.Types.NMEA0183Types.FaultFlags Second32ExtendedFlags )
        {
            First32Flags = this.First32Flags;
            Second32Flags = this.Second32Flags;
            First32ExtendedFlags = this.First32ExtendedFlags;
            Second32ExtendedFlags = this.Second32ExtendedFlags;
        }

        public static implicit operator(HamJet.Types.NMEA0183Types.FaultFlags First32Flags, HamJet.Types.NMEA0183Types.FaultFlags Second32Flags, HamJet.Types.NMEA0183Types.FaultFlags First32ExtendedFlags, HamJet.Types.NMEA0183Types.FaultFlags Second32ExtendedFlags)( FaultFlagsLong value ) =>
        (
            value.First32Flags,
            value.Second32Flags,
            value.First32ExtendedFlags,
            value.Second32ExtendedFlags
        );

    };

    // TIME IN DAY

    public class TimeInDay
    {
        public HamJet.Types.NMEA0183Types.ValidatedUInt8 Hour = new HamJet.Types.NMEA0183Types.ValidatedUInt8();
        public HamJet.Types.NMEA0183Types.ValidatedUInt8 Minute = new HamJet.Types.NMEA0183Types.ValidatedUInt8();
        public HamJet.Types.NMEA0183Types.ValidatedUInt8 Second = new HamJet.Types.NMEA0183Types.ValidatedUInt8();
        public HamJet.Types.NMEA0183Types.CentiSeconds CentiSeconds = new HamJet.Types.NMEA0183Types.CentiSeconds();

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            Hour.PackInto( packer );
            Minute.PackInto( packer );
            Second.PackInto( packer );
            CentiSeconds.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            Hour.UnpackFrom( unpacker );
            Minute.UnpackFrom( unpacker );
            Second.UnpackFrom( unpacker );
            CentiSeconds.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{Hour: {Hour}, Minute: {Minute}, Second: {Second}, CentiSeconds: {CentiSeconds}}}";
        }

        public void Deconstruct( out HamJet.Types.NMEA0183Types.ValidatedUInt8 Hour, out HamJet.Types.NMEA0183Types.ValidatedUInt8 Minute, out HamJet.Types.NMEA0183Types.ValidatedUInt8 Second, out HamJet.Types.NMEA0183Types.CentiSeconds CentiSeconds )
        {
            Hour = this.Hour;
            Minute = this.Minute;
            Second = this.Second;
            CentiSeconds = this.CentiSeconds;
        }

        public static implicit operator(HamJet.Types.NMEA0183Types.ValidatedUInt8 Hour, HamJet.Types.NMEA0183Types.ValidatedUInt8 Minute, HamJet.Types.NMEA0183Types.ValidatedUInt8 Second, HamJet.Types.NMEA0183Types.CentiSeconds CentiSeconds)( TimeInDay value ) =>
        (
            value.Hour,
            value.Minute,
            value.Second,
            value.CentiSeconds
        );

    };

    // SATELLITES MODE INDICATOR

    public class SatellitesModeIndicator
    {
        public HamJet.Types.NMEA0183Types.SatelliteMode GPS = new HamJet.Types.NMEA0183Types.SatelliteMode();
        public HamJet.Types.NMEA0183Types.SatelliteMode GLONASS = new HamJet.Types.NMEA0183Types.SatelliteMode();
        public HamJet.Types.NMEA0183Types.SatelliteMode Other = new HamJet.Types.NMEA0183Types.SatelliteMode();

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            GPS.PackInto( packer );
            GLONASS.PackInto( packer );
            Other.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            GPS.UnpackFrom( unpacker );
            GLONASS.UnpackFrom( unpacker );
            Other.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{GPS: {GPS}, GLONASS: {GLONASS}, Other: {Other}}}";
        }

        public void Deconstruct( out HamJet.Types.NMEA0183Types.SatelliteMode GPS, out HamJet.Types.NMEA0183Types.SatelliteMode GLONASS, out HamJet.Types.NMEA0183Types.SatelliteMode Other )
        {
            GPS = this.GPS;
            GLONASS = this.GLONASS;
            Other = this.Other;
        }

        public static implicit operator(HamJet.Types.NMEA0183Types.SatelliteMode GPS, HamJet.Types.NMEA0183Types.SatelliteMode GLONASS, HamJet.Types.NMEA0183Types.SatelliteMode Other)( SatellitesModeIndicator value ) =>
        (
            value.GPS,
            value.GLONASS,
            value.Other
        );

    };

    // DATE

    public class Date
    {
        public HamJet.Types.NMEA0183Types.ValidatedUInt8 Day = new HamJet.Types.NMEA0183Types.ValidatedUInt8();
        public HamJet.Types.NMEA0183Types.ValidatedUInt8 Month = new HamJet.Types.NMEA0183Types.ValidatedUInt8();
        public HamJet.Types.NMEA0183Types.ValidatedUInt16 Year = new HamJet.Types.NMEA0183Types.ValidatedUInt16();

        public void PackInto( HamJet.Data.Utilities.IPacker packer )
        {
            Day.PackInto( packer );
            Month.PackInto( packer );
            Year.PackInto( packer );
        }

        public void UnpackFrom( HamJet.Data.Utilities.IUnpacker unpacker )
        {
            Day.UnpackFrom( unpacker );
            Month.UnpackFrom( unpacker );
            Year.UnpackFrom( unpacker );
        }

        public override string ToString()
        {
            return $"{{Day: {Day}, Month: {Month}, Year: {Year}}}";
        }

        public void Deconstruct( out HamJet.Types.NMEA0183Types.ValidatedUInt8 Day, out HamJet.Types.NMEA0183Types.ValidatedUInt8 Month, out HamJet.Types.NMEA0183Types.ValidatedUInt16 Year )
        {
            Day = this.Day;
            Month = this.Month;
            Year = this.Year;
        }

        public static implicit operator(HamJet.Types.NMEA0183Types.ValidatedUInt8 Day, HamJet.Types.NMEA0183Types.ValidatedUInt8 Month, HamJet.Types.NMEA0183Types.ValidatedUInt16 Year)( Date value ) =>
        (
            value.Day,
            value.Month,
            value.Year
        );

    };


    // Type Metadata:
    public static class TalkerIDMetadata
    {
        public const uint Width = 8;
    }

    public static class HemisphereProprietaryIDMetadata
    {
        public const uint Width = 2;
    }

    public static class HeadingModeMetadata
    {
        public const uint Width = 2;
    }

    public static class SystemTypeMetadata
    {
        public const uint Width = 8;
    }

    public static class ControlStationNameMetadata
    {
        public const uint Width = 8;
    }

    public static class ShaftSpeedSourceMetadata
    {
        public const uint Width = 8;
    }

    public static class TransducerSwitchStateMetadata
    {
        public const uint Width = 2;
    }

    public static class SwitchStateMetadata
    {
        public const uint Width = 2;
    }

    public static class ValidStateMetadata
    {
        public const uint Width = 8;
    }

    public static class RPMValidStateMetadata
    {
        public const uint Width = 8;
    }

    public static class PercentageValidStateMetadata
    {
        public const uint Width = 8;
    }

    public static class CardinalDirectionMetadata
    {
        public const uint Width = 8;
    }

    public static class SatelliteModeMetadata
    {
        public const uint Width = 8;
    }

    public static class NavigationalStatusMetadata
    {
        public const uint Width = 8;
    }

    public static class GPSQualityMetadata
    {
        public const uint Width = 4;
    }

    public static class GearboxStateMetadata
    {
        public const uint Width = 4;
    }

    public static class GearboxRatioMetadata
    {
        public const uint Width = 4;
    }

    public static class JETfighterStateMetadata
    {
        public const uint Width = 4;
    }

    public static class JetIDMetadata
    {
        public const uint Width = 8;
    }

    public static class FaultFlagsMetadata
    {
        public const uint Width = 32;
    }

    public static class DEPRECATEDNotificationIDMetadata
    {
        public const uint Width = 8;
    }

    public static class NotificationIDMetadata
    {
        public const uint Width = 12;
    }

    public static class UnitTypeMetadata
    {
        public const uint Width = 8;
    }

    public static class RPMBipolarMetadata
    {
        public const uint Width = 14;
    }

    public static class PercentageBipolarMetadata
    {
        public const uint Width = 16;
    }

    public static class PercentageUnipolarMetadata
    {
        public const uint Width = 15;
    }

    public static class PercentageShorterMetadata
    {
        public const uint Width = 7;
    }

    public static class SignalMetadata
    {
        public const uint Width = 16;
    }

    public static class ControlStationIDMetadata
    {
        public const uint Width = 4;
    }

    public static class TemperatureBipolarShortishMetadata
    {
        public const uint Width = 9;
    }

    public static class PressureShortMetadata
    {
        public const uint Width = 8;
    }

    public static class AngleDegreesLongMetadata
    {
        public const uint Width = 32;
    }

    public static class AngleDegreesBipolarLongMetadata
    {
        public const uint Width = 32;
    }

    public static class AngleDegreesBipolarHighLongishMetadata
    {
        public const uint Width = 17;
    }

    public static class AngleDegreesBipolarSuperHighLongishMetadata
    {
        public const uint Width = 20;
    }

    public static class VelocityBipolarMetadata
    {
        public const uint Width = 16;
    }

    public static class DistanceSuperHighBipolarLongMetadata
    {
        public const uint Width = 32;
    }

    public static class ValidatedUInt8Metadata
    {
        public const uint Width = 8;
    }

    public static class ValidatedUInt16Metadata
    {
        public const uint Width = 16;
    }

    public static class ValidatedInt8Metadata
    {
        public const uint Width = 8;
    }

    public static class GUID28Metadata
    {
        public const uint Width = 28;
    }

    public static class Key32Metadata
    {
        public const uint Width = 32;
    }

    public static class NodeNumberMetadata
    {
        public const uint Width = 4;
    }

    public static class CentiSecondsMetadata
    {
        public const uint Width = 7;
    }

    public static class SpeedKnotsMetadata
    {
        public const uint Width = 16;
    }

    public static class SpeedMetadata
    {
        public const uint Width = 16;
    }

    public static class SpeedKPHMetadata
    {
        public const uint Width = 16;
    }

    public static class FaultFlagsLongMetadata
    {
        public const uint Width = HamJet.Types.NMEA0183Types.FaultFlagsMetadata.Width +
                                  HamJet.Types.NMEA0183Types.FaultFlagsMetadata.Width +
                                  HamJet.Types.NMEA0183Types.FaultFlagsMetadata.Width +
                                  HamJet.Types.NMEA0183Types.FaultFlagsMetadata.Width;
    }

    public static class TimeInDayMetadata
    {
        public const uint Width = HamJet.Types.NMEA0183Types.ValidatedUInt8Metadata.Width +
                                  HamJet.Types.NMEA0183Types.ValidatedUInt8Metadata.Width +
                                  HamJet.Types.NMEA0183Types.ValidatedUInt8Metadata.Width +
                                  HamJet.Types.NMEA0183Types.CentiSecondsMetadata.Width;
    }

    public static class SatellitesModeIndicatorMetadata
    {
        public const uint Width = HamJet.Types.NMEA0183Types.SatelliteModeMetadata.Width +
                                  HamJet.Types.NMEA0183Types.SatelliteModeMetadata.Width +
                                  HamJet.Types.NMEA0183Types.SatelliteModeMetadata.Width;
    }

    public static class DateMetadata
    {
        public const uint Width = HamJet.Types.NMEA0183Types.ValidatedUInt8Metadata.Width +
                                  HamJet.Types.NMEA0183Types.ValidatedUInt8Metadata.Width +
                                  HamJet.Types.NMEA0183Types.ValidatedUInt16Metadata.Width;
    }

}

// Serialisation (Pack and Unpack) Extensions:
namespace HamJet.Data.Utilities
{
    public static class NMEA0183TypesSerialisationExtensions
    {
        public static void PackInto( this HamJet.Types.NMEA0183Types.TalkerID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA0183Types.TalkerID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.NMEA0183Types.TalkerID)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA0183Types.HemisphereProprietaryID value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA0183Types.HemisphereProprietaryID value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.NMEA0183Types.HemisphereProprietaryID)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA0183Types.HeadingMode value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA0183Types.HeadingMode value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.NMEA0183Types.HeadingMode)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA0183Types.SystemType value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA0183Types.SystemType value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.NMEA0183Types.SystemType)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA0183Types.ControlStationName value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA0183Types.ControlStationName value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.NMEA0183Types.ControlStationName)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA0183Types.ShaftSpeedSource value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA0183Types.ShaftSpeedSource value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.NMEA0183Types.ShaftSpeedSource)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA0183Types.TransducerSwitchState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA0183Types.TransducerSwitchState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.NMEA0183Types.TransducerSwitchState)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA0183Types.SwitchState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 2u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA0183Types.SwitchState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 2u, unpacker );
            value = (HamJet.Types.NMEA0183Types.SwitchState)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA0183Types.ValidState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA0183Types.ValidState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.NMEA0183Types.ValidState)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA0183Types.RPMValidState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA0183Types.RPMValidState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.NMEA0183Types.RPMValidState)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA0183Types.PercentageValidState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA0183Types.PercentageValidState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.NMEA0183Types.PercentageValidState)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA0183Types.CardinalDirection value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA0183Types.CardinalDirection value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.NMEA0183Types.CardinalDirection)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA0183Types.SatelliteMode value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA0183Types.SatelliteMode value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.NMEA0183Types.SatelliteMode)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA0183Types.NavigationalStatus value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 8u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA0183Types.NavigationalStatus value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 8u, unpacker );
            value = (HamJet.Types.NMEA0183Types.NavigationalStatus)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA0183Types.GPSQuality value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA0183Types.GPSQuality value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.NMEA0183Types.GPSQuality)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA0183Types.GearboxState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA0183Types.GearboxState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.NMEA0183Types.GearboxState)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA0183Types.GearboxRatio value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA0183Types.GearboxRatio value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.NMEA0183Types.GearboxRatio)( newValue );
        }

        public static void PackInto( this HamJet.Types.NMEA0183Types.JETfighterState value, HamJet.Data.Utilities.IPacker packer )
        {
            System.Convert.ToUInt32( value ).PackInto( 4u, packer );
        }

        public static void UnpackFrom( this ref HamJet.Types.NMEA0183Types.JETfighterState value, HamJet.Data.Utilities.IUnpacker unpacker )
        {
            // All C# enums are uint, not the BaseT defined in the .xml:
            uint newValue = 0;
            newValue.UnpackFrom( 4u, unpacker );
            value = (HamJet.Types.NMEA0183Types.JETfighterState)( newValue );
        }

     }
}

