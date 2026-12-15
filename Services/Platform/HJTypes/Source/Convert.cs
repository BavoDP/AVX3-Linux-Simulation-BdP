using System;

namespace HamJet.Types.HJTypes
{
    public static class Convert
    {
        /// Form a GUID32 from a GUID28 and a NodeNumber
        public static GUID32 ToNodeGUID( GUID28 unitGUID, NodeNumber nodeNumber )
        {
            long unitGUIDValue = ( unitGUID == null ) ? ( long )GUID28.Values.Invalid : unitGUID.BaseValue;
            long nodeNumberValue = ( nodeNumber == null ) ? ( long )NodeNumber.Values.Invalid : nodeNumber.BaseValue;

            return ( GUID32 )( ( unitGUIDValue << 4 ) | nodeNumberValue );
        }


        /// Convert from a SignalBipolar value (-120 to 120) to a Signal value (-20 to 120)
        public static Signal ToSignal( SignalBipolar value )
        {
            if ( value.IsInRange() )
            {
                return new Signal( ( value.Value + 100 ) / 2 );
            }
            // Not In-Range - return the exact value (Signal and Signal Bipolar share the EXACT same special Values)
            return new Signal( (Signal.Values)value.BaseValue );
        }

        /// Convert from a Signal value (-20 to 120) to a SignalBipolar value (-120 to 120)
        public static SignalBipolar ToSignalBipolar( Signal value )
        {
            if ( value.IsInRange() )
            {
                double result = ( value.Value * 2 ) - 100;
                // Need to clamp the result as -20% Signal would end up as -140% Signal Bipolar (the range is not quite double...)
                return new SignalBipolar( Math.Max( -120, Math.Min( result, 120 ) ) );
            }
            // Not In-Range - return the exact value (Signal and Signal Bipolar share the EXACT same special Values)
            return new SignalBipolar( (SignalBipolar.Values)value.BaseValue );
        }

        /// Convert from a PercentageBipolar value (-100 to 100) to a PercentageUnipolar value (0 to 100)
        public static PercentageUnipolar ToPercentageUnipolar( PercentageBipolar value )
        {
            if ( value.IsInRange() )
            {
                return new PercentageUnipolar( ( value.Value + 100 ) / 2 );
            }
            // Not In-Range - return the exact value (Percentage Unipolar and Bipolar share the EXACT same special Values)
            return new PercentageUnipolar( (PercentageUnipolar.Values)value.BaseValue );
        }

        /// Convert from a PercentageUnipolar value (0 to 100) to a PercentageBipolar value (-100 to 100)
        public static PercentageBipolar ToPercentageBipolar( PercentageUnipolar value )
        {
            if ( value.IsInRange() )
            {
                return new PercentageBipolar( ( value.Value * 2 ) - 100 );
            }
            // Not In-Range - return the exact value (Percentage Unipolar and Bipolar share the EXACT same special Values)
            return new PercentageBipolar( (PercentageBipolar.Values)value.BaseValue );
        }


        /// Convert from NEW (extended) Control Set Type to OLD DEPRECATED Type
        public static DEPRECATEDControlSetType ToDEPRECATEDControlSetType( ControlSetType value )
        {
            switch ( value )
            {
                case ControlSetType.Standard:
                    return DEPRECATEDControlSetType.Standard;
                case ControlSetType.ThreeAxis:
                    return DEPRECATEDControlSetType.ThreeAxis;
                case ControlSetType.Targeted:
                    return DEPRECATEDControlSetType.Targeted;
                case ControlSetType.Navigation:
                case ControlSetType.None:
                default:
                    break;
            }
            return DEPRECATEDControlSetType.None;
        }

        /// Convert from OLD DEPRECATED Control Set Type to NEW (extended) Type
        public static ControlSetType ToControlSetType( DEPRECATEDControlSetType value )
        {
            switch ( value )
            {
                case DEPRECATEDControlSetType.Standard:
                    return ControlSetType.Standard;
                case DEPRECATEDControlSetType.ThreeAxis:
                    return ControlSetType.ThreeAxis;
                case DEPRECATEDControlSetType.Targeted:
                    return ControlSetType.Targeted;
                case DEPRECATEDControlSetType.None:
                default:
                    break;
            }
            return ControlSetType.None;
        }

        public static GainSuperHighLong ToGainSuperHighLong( GainTremendouslyHighLonger value )
        {
            if ( !value.IsValid() )
            {
                // Error => Error (there are no other defined invalid values)
                return new GainSuperHighLong( GainSuperHighLong.Values.Error );
            }
            else if ( !value.IsInRange() )
            {
                // NotFitted => NotFitted (there are no other defined OOR values)
                return new GainSuperHighLong( GainSuperHighLong.Values.NotFitted );
            }
            else if ( value.Value < GainSuperHighLong.MinimumValue ||
                      value.Value > GainSuperHighLong.MaximumValue )
            {
                // The value was InRange for the source type, but won't fit in the destination.
                // Conversion failure => Error
                return new GainSuperHighLong( GainSuperHighLong.Values.Error );
            }
            else
            {
                // Successful conversion:
                return new GainSuperHighLong( value.Value );
            }
        }

        public static ThrustTremendouslyHighLonger ToThrustTremendouslyHighLonger( ThrustLong value )
        {
            if ( !value.IsValid() )
            {
                // Error => Error (there are no other defined invalid values)
                return new ThrustTremendouslyHighLonger( ThrustTremendouslyHighLonger.Values.Error );
            }
            else if ( !value.IsInRange() )
            {
                // NotFitted => NotFitted (there are no other defined OOR values)
                return new ThrustTremendouslyHighLonger( ThrustTremendouslyHighLonger.Values.NotFitted );
            }
            else
            {
                // Successful conversion:
                return new ThrustTremendouslyHighLonger( value.Value );
            }
        }

        public static ThrustLong ToThrustLong( ThrustTremendouslyHighLonger value )
        {
            if ( !value.IsValid() )
            {
                // Error => Error (there are no other defined invalid values)
                return new ThrustLong( ThrustLong.Values.Error );
            }
            else if ( !value.IsInRange() )
            {
                // NotFitted => NotFitted (there are no other defined OOR values)
                return new ThrustLong( ThrustLong.Values.NotFitted );
            }
            else if ( value.Value < ThrustLong.MinimumValue ||
                      value.Value > ThrustLong.MaximumValue )
            {
                // The value was InRange for the source type, but won't fit in the destination.
                // Conversion failure => Error
                return new ThrustLong( ThrustLong.Values.Error );
            }
            else
            {
                // Successful conversion:
                return new ThrustLong( value.Value );
            }
        }

        // NOTE: This is NOT a thrust-to-torque conversion.
        // Historically, yaw in the Vessel Thrust Envelope was treated as thrust (N),
        // but it actually represents torque and should be interpreted as N·m.
        // http://hamctl/trac/ticket/10525
        public static TorqueTremendouslyHighLonger ToTorqueTremendouslyHighLonger( ThrustLong value )
        {
            if ( !value.IsValid() )
            {
                // Error => Error (there are no other defined invalid values)
                return new TorqueTremendouslyHighLonger( TorqueTremendouslyHighLonger.Values.Error );
            }
            else if ( !value.IsInRange() )
            {
                // NotFitted => NotFitted (there are no other defined OOR values)
                return new TorqueTremendouslyHighLonger( TorqueTremendouslyHighLonger.Values.NotFitted );
            }
            else
            {
                // Successful conversion:
                return new TorqueTremendouslyHighLonger( value.Value );
            }
        }

        // NOTE: This is NOT a thrust-to-torque conversion.
        // Historically, yaw in the Vessel Thrust Envelope was treated as thrust (N),
        // but it actually represents torque and should be interpreted as N·m.
        // http://hamctl/trac/ticket/10525
        public static ThrustLong ToThrustLong( TorqueTremendouslyHighLonger value )
        {
            if ( !value.IsValid() )
            {
                // Error => Error (there are no other defined invalid values)
                return new ThrustLong( ThrustLong.Values.Error );
            }
            else if ( !value.IsInRange() )
            {
                // NotFitted => NotFitted (there are no other defined OOR values)
                return new ThrustLong( ThrustLong.Values.NotFitted );
            }
            else if ( value.Value < ThrustLong.MinimumValue ||
                      value.Value > ThrustLong.MaximumValue )
            {
                // The value was InRange for the source type, but won't fit in the destination.
                // Conversion failure => Error
                return new ThrustLong( ThrustLong.Values.Error );
            }
            else
            {
                // Successful conversion:
                return new ThrustLong( value.Value );
            }
        }

        public static ElectricalSystemScope ToElectricalSystemScope( this PropulsionLineLocation location )
        {
            switch ( location )
            {
                case PropulsionLineLocation.PortOuter:
                    return ElectricalSystemScope.PortOuter;
                case PropulsionLineLocation.StarboardOuter:
                    return ElectricalSystemScope.StarboardOuter;
                case PropulsionLineLocation.PortInner:
                    return ElectricalSystemScope.PortInner;
                case PropulsionLineLocation.StarboardInner:
                    return ElectricalSystemScope.StarboardInner;
                case PropulsionLineLocation.CentrePort:
                    return ElectricalSystemScope.CentrePort;
                case PropulsionLineLocation.Centre:
                    return ElectricalSystemScope.Centre;
                case PropulsionLineLocation.CentreStarboard:
                    return ElectricalSystemScope.CentreStarboard;
                case PropulsionLineLocation.Unknown:
                default:
                    return ElectricalSystemScope.Unknown;
            }
        }

        public static PropulsionLineLocation ToPropulsionLineLocation( this ElectricalSystemScope scope )
        {
            switch ( scope )
            {
                case ElectricalSystemScope.PortOuter:
                    return PropulsionLineLocation.PortOuter;
                case ElectricalSystemScope.StarboardOuter:
                    return PropulsionLineLocation.StarboardOuter;
                case ElectricalSystemScope.PortInner:
                    return PropulsionLineLocation.PortInner;
                case ElectricalSystemScope.StarboardInner:
                    return PropulsionLineLocation.StarboardInner;
                case ElectricalSystemScope.Centre:
                    return PropulsionLineLocation.Centre;
                case ElectricalSystemScope.CentrePort:
                    return PropulsionLineLocation.CentrePort;
                case ElectricalSystemScope.CentreStarboard:
                    return PropulsionLineLocation.CentreStarboard;
                default:
                    return PropulsionLineLocation.Unknown;
            }
        }
    }

}