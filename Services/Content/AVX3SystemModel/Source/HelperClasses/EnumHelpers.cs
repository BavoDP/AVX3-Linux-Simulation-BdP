using System;

using HamJet.Types.HJTypes;
using System.Linq;

namespace HamJet.Models.SystemModels.AVX3
{
    using static Data.Utilities.StringHelpers;

    public static class PropulsionLineLocationHelpers
    {
        public static string ToTwoLetterLabel( this PropulsionLineLocation location )
        {
            switch ( location )
            {
                case PropulsionLineLocation.PortOuter:
                    return "PO";
                case PropulsionLineLocation.StarboardOuter:
                    return "SO";
                case PropulsionLineLocation.PortInner:
                    return "PI";
                case PropulsionLineLocation.StarboardInner:
                    return "SI";
                case PropulsionLineLocation.Centre:
                    return "CT";
                case PropulsionLineLocation.CentrePort:
                    return "CP";
                case PropulsionLineLocation.CentreStarboard:
                    return "CS";
                case PropulsionLineLocation.Unknown:
                    return "??";
                default:
                    // Should never happen
                    return "";
            }
        }

        public static string ToTwoLetterLabel( this PropulsionLineLocation? location )
        {
            if ( location.HasValue )
            {
                return location.Value.ToTwoLetterLabel();
            }
            else
            {
                // Should never happen
                return "";
            }
        }

        public static string ToTwoLineLabel( this PropulsionLineLocation location )
        {
            switch ( location )
            {
                case PropulsionLineLocation.PortOuter:
                    return "Port\nOuter";

                case PropulsionLineLocation.StarboardOuter:
                    return "Stbd\nOuter";

                case PropulsionLineLocation.Centre:
                    return "Centre\n";

                case PropulsionLineLocation.PortInner:
                    return "Port\nInner";

                case PropulsionLineLocation.StarboardInner:
                    return "Stbd\nInner";

                case PropulsionLineLocation.CentrePort:
                    return "Centre\nPort";

                case PropulsionLineLocation.CentreStarboard:
                    return "Centre\nStbd";

                default:
                    return "Unknown";
            }
        }

        public static string ToSingleLineLabel( this PropulsionLineLocation location )
        {
            // This is included for symmetry with ToTwoLineLabel() - it's correctly handled by the CodeGen'd ToString() extension
            return location.ToString();
        }

        public static bool IsValid( this PropulsionLineLocation? propulsionLineLocation ) => ( propulsionLineLocation != null ) &&
                                                                                             ( propulsionLineLocation != PropulsionLineLocation.Unknown );
    }

    public static class ElectricalSystemScopeHelpers
    {
        public static string ToTwoLetterLabel( this ElectricalSystemScope location )
        {
            switch ( location )
            {
                case ElectricalSystemScope.Vessel:
                    return "VE";
                case ElectricalSystemScope.Port:
                    return "PS";
                case ElectricalSystemScope.Starboard:
                    return "SB";
                case ElectricalSystemScope.PortOuter:
                    return "PO";
                case ElectricalSystemScope.StarboardOuter:
                    return "SO";
                case ElectricalSystemScope.PortInner:
                    return "PI";
                case ElectricalSystemScope.StarboardInner:
                    return "SI";
                case ElectricalSystemScope.Centre:
                    return "CT";
                case ElectricalSystemScope.CentrePort:
                    return "CP";
                case ElectricalSystemScope.CentreStarboard:
                    return "CS";
                case ElectricalSystemScope.Unknown:
                    return "??";
                case ElectricalSystemScope.Count:
                    return "!!";
                default:
                    // Should never happen
                    return "";
            }
        }

        // Full, human-readable, grammatically-correct, PropulsionLineLocation, with possible addition for Jet Role
        public static string ToExtendedLocationLabel( this PropulsionLineLocation location, JetRole jetRole )
        {
            string labelText = string.Empty;

            switch ( location )
            {
                case PropulsionLineLocation.PortOuter:
                    labelText = "Port Outer";
                    break;

                case PropulsionLineLocation.StarboardOuter:
                    labelText = "Starboard Outer";
                    break;

                case PropulsionLineLocation.Centre:
                    labelText = "Centre";
                    break;

                case PropulsionLineLocation.PortInner:
                    labelText = "Port Inner";
                    break;

                case PropulsionLineLocation.StarboardInner:
                    labelText = "Starboard Inner";
                    break;

                case PropulsionLineLocation.CentrePort:
                    labelText = "Centre Port";
                    break;

                case PropulsionLineLocation.CentreStarboard:
                    labelText = "Centre Starboard";
                    break;

                case PropulsionLineLocation.Unknown:
                default:
                    labelText = "Unknown";
                    break;
            }

            if ( ( JetRole.Boost == jetRole ) || ( JetRole.SteeringBoost == jetRole ) )
            {
                labelText += " Boost";
            }

            return labelText;
        }

        public static ElectricalSystemScope FromTwoLetterLabel( string abbreviatedScope )
        {
            var entries = Enum.GetValues( typeof( ElectricalSystemScope ) ) as ElectricalSystemScope[];
            return entries.Where( scope => ToTwoLetterLabel( scope ) == abbreviatedScope )
                   .DefaultIfEmpty( ElectricalSystemScope.Unknown ).First();
        }
    }

    public static class InputTargetHelpers
    {
        public static string Abbrieviated( this InputTarget location )
        {
            switch ( location )
            {
                case InputTarget.Centre:
                    return "CT";
                case InputTarget.Port:
                    return "PT";
                case InputTarget.Starboard:
                    return "SB";
                case InputTarget.All:
                case InputTarget.None:
                default:
                    // Should never happen
                    return "??";
            }
        }
    }


    public static class ParameterInstanceHelpers
    {
        public static JetAxis ToJetAxis( this ParameterInstance instance )
        {
            switch ( instance )
            {
                case ParameterInstance.Steering:
                    return JetAxis.Steering;

                case ParameterInstance.Reverse:
                    return JetAxis.Reverse;

                default:
                    throw new NotImplementedException( $"ERROR - {MethodName()} ParameterInstance {instance} not supported" );
            }
        }

        public static ParameterInstance ToParameterInstance( this JetAxis jetAxis )
        {
            switch ( jetAxis )
            {
                case JetAxis.Steering:
                    return ParameterInstance.Steering;

                case JetAxis.Reverse:
                    return ParameterInstance.Reverse;

                default:
                    throw new NotImplementedException( $"ERROR - {MethodName()} JetAxis {jetAxis} not supported" );
            }
        }

        public static VesselAxis ToVesselAxis( this ParameterInstance instance )
        {
            switch ( instance )
            {
                case ParameterInstance.Surge:
                    return VesselAxis.Surge;

                case ParameterInstance.Sway:
                    return VesselAxis.Sway;

                case ParameterInstance.Yaw:
                    return VesselAxis.Yaw;

                default:
                    throw new NotImplementedException( $"ERROR - {MethodName()} ParameterInstance {instance} not supported" );
            }
        }

        public static ParameterInstance ToParameterInstance( this VesselAxis vesselAxis )
        {
            switch ( vesselAxis )
            {
                case VesselAxis.Surge:
                    return ParameterInstance.Surge;

                case VesselAxis.Sway:
                    return ParameterInstance.Sway;

                case VesselAxis.Yaw:
                    return ParameterInstance.Yaw;

                default:
                    throw new NotImplementedException( $"ERROR - {MethodName()} VesselAxis {vesselAxis} not supported" );
            }
        }

        public static ControlAllocationMethod ToControlAllocationMethod( this ParameterInstance instance )
        {
            switch ( instance )
            {
                case ParameterInstance.YawUsingSteeringSwayUsingJetOnly:
                case ParameterInstance.YawUsingSteeringSwayUsingJetAndBowThruster:
                    return ControlAllocationMethod.Steering;

                case ParameterInstance.YawUsingDifferentialSwayUsingJetOnly:
                case ParameterInstance.YawUsingDifferentialSwayUsingJetAndBowThruster:
                    return ControlAllocationMethod.Reverse;

                case ParameterInstance.YawUsingDifferentialAndSteeringSwayUsingJetOnly:
                case ParameterInstance.YawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster:
                    return ControlAllocationMethod.Both;

                default:
                    throw new NotImplementedException( $"ERROR - {MethodName()} ParameterInstance {instance} not supported" );
            }
        }

        public static SwayAllocationMethod ToSwayAllocationMethod( this ParameterInstance instance )
        {
            switch ( instance )
            {
                case ParameterInstance.YawUsingSteeringSwayUsingJetOnly:
                case ParameterInstance.YawUsingDifferentialSwayUsingJetOnly:
                case ParameterInstance.YawUsingDifferentialAndSteeringSwayUsingJetOnly:
                    return SwayAllocationMethod.JetOnly;

                case ParameterInstance.YawUsingSteeringSwayUsingJetAndBowThruster:
                case ParameterInstance.YawUsingDifferentialSwayUsingJetAndBowThruster:
                case ParameterInstance.YawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster:
                    return SwayAllocationMethod.JetAndBowThruster;

                default:
                    throw new NotImplementedException( $"ERROR - {MethodName()} ParameterInstance {instance} not supported" );
            }
        }

        public static ParameterInstance ToParameterInstance( ControlAllocationMethod controlAllocationMethod, SwayAllocationMethod swayAllocationMethod )
        {
            switch ( controlAllocationMethod )
            {
                case ControlAllocationMethod.Steering:
                    return ( swayAllocationMethod == SwayAllocationMethod.JetOnly )
                           ? ParameterInstance.YawUsingSteeringSwayUsingJetOnly
                           : ParameterInstance.YawUsingSteeringSwayUsingJetAndBowThruster;

                case ControlAllocationMethod.Reverse:
                    return ( swayAllocationMethod == SwayAllocationMethod.JetOnly )
                           ? ParameterInstance.YawUsingDifferentialSwayUsingJetOnly
                           : ParameterInstance.YawUsingDifferentialSwayUsingJetAndBowThruster;

                case ControlAllocationMethod.Both:
                    return ( swayAllocationMethod == SwayAllocationMethod.JetOnly )
                           ? ParameterInstance.YawUsingDifferentialAndSteeringSwayUsingJetOnly
                           : ParameterInstance.YawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster;

                default:
                    throw new NotImplementedException( $"ERROR - {MethodName()} ControlAllocationMethod {controlAllocationMethod} not supported" );
            }
        }
    }

    public static class JetRoleHelpers
    {
        // Returns true if the JetRole has a steering axis (i.e. for Normal and SteeringBoost jets)
        public static bool RoleHasSteering( this JetRole role )
        {
            return (role != JetRole.Boost);
        }

        // Returns true if the JetRole has a reverse axis (i.e. is a normal jet and not one of the boost variants)
        public static bool RoleHasReverse( this JetRole role )
        {
            return !role.IsBoostRole();
        }

        // Returns true if the JetRole is SteeringBoost or Boost
        // Caution - Don't use to check for pure boost (JetRole.Boost)
        public static bool IsBoostRole( this JetRole role )
        {
            switch ( role )
            {
                case JetRole.SteeringBoost:
                case JetRole.Boost:
                    return true;

                case JetRole.Normal:
                default:
                    return false;
            }
        }
    }
}

