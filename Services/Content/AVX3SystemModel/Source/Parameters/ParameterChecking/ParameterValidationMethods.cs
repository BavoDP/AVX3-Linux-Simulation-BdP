
using System;
using System.Collections.Generic;
using System.Linq;
using HamJet.Data.Utilities;
using HamJet.Diagnostics.App;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public static class ParameterValidationMethods
    {

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public static ParameterValidityLevel CheckAuxiliaryRelayConfiguration( IValidatableParameter parameter, ISystemOptions systemOptions )
        {
            var validityLevels = new List<ParameterValidityLevel>();

            var (relay1PG, relay1FieldNo) = AVX3ProtocolMap.GetPGAndFieldNo( "PropulsionLineRelay", "AuxiliaryRelay1Function" );
            var (relay2PG, relay2FieldNo) = AVX3ProtocolMap.GetPGAndFieldNo( "PropulsionLineRelay", "AuxiliaryRelay2Function" );

            var relay1Function = systemOptions.FindParameter( relay1PG, relay1FieldNo, parameter.LayoutLocation );
            var relay2Function = systemOptions.FindParameter( relay2PG, relay2FieldNo, parameter.LayoutLocation );

            // PENDING: What about Idle Switches being set to Start Interlock?

            if ( ( relay1Function != null ) && ( relay2Function != null ) )
            {
                bool eitherRelayFunctionIsStartInterlock = ( relay1Function.SerialisedIntendedValue == "StartInterlock" ) || ( relay2Function.SerialisedIntendedValue == "StartInterlock" );

                // Start Inhibit must be fitted for relay functions to be set to Start Interlock
                if ( eitherRelayFunctionIsStartInterlock )
                {
                    var (startInPG, startInFieldNo) = AVX3ProtocolMap.GetPGAndFieldNo( "EngineInterface", "StartInhibitOutputIsFitted" );
                    var startInhibitIsFitted = systemOptions.FindParameter( startInPG, startInFieldNo, parameter.LayoutLocation );

                    if ( startInhibitIsFitted != null )
                    {
                        validityLevels.Add( ParameterValidationMethods.IsTrue( startInhibitIsFitted ) );
                    }
                }

                // If a relay function is Fitted, it must have an active state, but this is done in the xml now

            }

            var parameterValidityLevel = ParameterValidityLevel.Invalid;
            // If everything validated, we're good to go
            var validCount = validityLevels.Where( level => ( level == ParameterValidityLevel.Valid ) ).Count();
            if ( validCount == validityLevels.Count() )
            {
                parameterValidityLevel = ParameterValidityLevel.Valid;
            }

            return parameterValidityLevel;
        }


        public static ParameterValidityLevel CheckGearboxFeedbackConfiguration( IValidatableParameter parameter, ISystemOptions systemOptions )
        {
            ParameterValidityLevel validityLevel = ParameterValidityLevel.None;

            var (fb1PGN, fb1FieldNo) = AVX3ProtocolMap.GetPGAndFieldNo( "GearboxInterface", "Feedback1" );
            var (fb2PGN, fb2FieldNo) = AVX3ProtocolMap.GetPGAndFieldNo( "GearboxInterface", "Feedback2" );

            var feedback1 = systemOptions.FindParameter( fb1PGN, fb1FieldNo, parameter.LayoutLocation );
            var feedback2 = systemOptions.FindParameter( fb2PGN, fb2FieldNo, parameter.LayoutLocation );

            if ( ( feedback1 != null ) && ( feedback2 != null ) )
            {
                var feedback1OK = ( feedback1.SerialisedIntendedValue == "NotFitted" ) || ( feedback1.SerialisedIntendedValue != feedback2.SerialisedIntendedValue );
                var feedback2OK = ( feedback2.SerialisedIntendedValue == "NotFitted" ) || ( feedback1.SerialisedIntendedValue != feedback2.SerialisedIntendedValue );

                validityLevel = ( feedback1OK && feedback2OK ) ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
            }
            else
            {
                Record.Error( "Failed to fetch GearboxInterface Feedback1 & Feedback2", "Parameter Validation", outputToDebug: true );
            }

            return validityLevel;
        }
        public static ParameterValidityLevel CheckBatteryChargeLevelConfiguration(IValidatableParameter parameter, ISystemOptions systemOptions)
        {
            var (deadFlatPGN, deadFlatFieldNo) = AVX3ProtocolMap.GetPGAndFieldNo( "BatteryChargeLevel", "DeadFlatIfBelowReportedSOC" );
            var (flatPGN, flatFieldNo) = AVX3ProtocolMap.GetPGAndFieldNo( "BatteryChargeLevel", "FlatIfBelowReportedSOC" );
            var (fullPGN, fullFieldNo) = AVX3ProtocolMap.GetPGAndFieldNo( "BatteryChargeLevel", "FullIfBelowReportedSOC" );
            var (mediumUserPGN, mediumFieldNo) = AVX3ProtocolMap.GetPGAndFieldNo( "BatteryChargeLevel", "MediumIfBelowUserSOC" );
            var (lowUserPGN, lowFieldNo) = AVX3ProtocolMap.GetPGAndFieldNo( "BatteryChargeLevel", "LowIfBelowUserSOC" );

            var deadFlat = systemOptions.FindParameter( deadFlatPGN, deadFlatFieldNo, parameter.LayoutLocation ) as NumericParameter;
            var full =systemOptions.FindParameter( fullPGN, fullFieldNo, parameter.LayoutLocation ) as NumericParameter;

            var flat = systemOptions.FindParameter( flatPGN, flatFieldNo, parameter.LayoutLocation ) as NumericParameter;
            var mediumUser = systemOptions.FindParameter( mediumUserPGN, mediumFieldNo, parameter.LayoutLocation ) as NumericParameter;
            var lowUser = systemOptions.FindParameter( lowUserPGN, lowFieldNo, parameter.LayoutLocation ) as NumericParameter;

            List<NumericParameter> deadFlatParams;
            List<NumericParameter> fullParams;

            if ( deadFlat != null && deadFlat.IsDisabled &&
                 full != null && full.IsDisabled )
            {
                // The BatteryChargeLevel parameters for DeadFlat/Full are only enabled for Parallel and ExternalHybrid vessels, otherwise we fall back
                // to the ElectricalControlSystem SoCLowLow/Full Limits.
                var (socLowLowPGN, socLowLowFieldNo) = AVX3ProtocolMap.GetPGAndFieldNo( "ElectricalControlSystem", "SOCLowLowLimit" );
                var (socFullPGN, socFullFieldNo) = AVX3ProtocolMap.GetPGAndFieldNo( "ElectricalControlSystem", "SOCFullLimit" );

                // The BatteryChargeLevel parameters don't have a LayoutLocation, but the ElectricalControlSystem parameters are per-Scope,
                // so we find all the deadFlat and full params here.
                deadFlatParams = systemOptions.FindParameters( socLowLowPGN, socLowLowFieldNo ).Cast<NumericParameter>().ToList();
                fullParams = systemOptions.FindParameters( socFullPGN, socFullFieldNo ).Cast<NumericParameter>().ToList();
            }
            else
            {
                deadFlatParams = new List<NumericParameter>() { deadFlat };
                fullParams = new List<NumericParameter>() { full };
            }

            if ( deadFlatParams.Any( p => p == null || !p.IsInRange ) ||
                 fullParams.Any( p => p == null || !p.IsInRange ) ||
                 ( deadFlatParams.Count == 0 ) ||
                 ( fullParams.Count == 0 ) ||
                 ( deadFlatParams.Count != fullParams.Count ) ||
                 lowUser == null || !lowUser.IsInRange ||
                 mediumUser == null || !mediumUser.IsInRange )
            {
                return ParameterValidityLevel.Invalid;
            }

            double userToReported(double value, double deadFlatValue, double fullValue)
            {
                // For user lowPoint = 0, HighPoint = 100
                return deadFlatValue + ( value / 100 ) * ( fullValue - deadFlatValue );
            }

            // Check validity for each (deadFlat, full) pair.
            foreach ( var (deadFlatParam, fullParam) in deadFlatParams.Zip( fullParams, (flat, full) => (flat, full) ) )
            {
                var medium = userToReported( ( mediumUser != null ) ? mediumUser.Value : 0, deadFlatParam.Value, fullParam.Value );
                var low = userToReported( ( lowUser !=null ) ? lowUser.Value : 0, deadFlatParam.Value, fullParam.Value );

                if( deadFlatParam.Value >= flat.Value ||
                    flat.Value >= low ||
                    low >= medium ||
                    medium >= fullParam.Value )
                {
                    return ParameterValidityLevel.Invalid;
                }
            }

            // None were Invalid, must be Valid
            return ParameterValidityLevel.Valid;
        }

        public static List<OutputFunction> OverrideCompatibleOutputFunctions => new List<OutputFunction>
        {
            OutputFunction.EngineStartInterlock,
            // PENDING: Any new "Interlock" style Outputs that are OK with being overridden should be added here
            // NotFitted/NotFitted is always OK
            OutputFunction.NotFitted
        };

        public static ParameterValidityLevel OutputFunctionIsCompatibleIfOverrideIsFitted( IValidatableParameter parameter, bool interlockOverrideIsFitted )
        {
            if ( !interlockOverrideIsFitted )
            {
                // CCU or LCU-less PCU: Anything goes
                return ParameterValidityLevel.Valid;
            }

            // A hardwired interlock override switch will cause the switch to be Closed with no SW involvement when activated.
            // This means that only functions that you would expect to be overridden by the Override switch should be used here.
            // Note that pins with this check should also have their ActiveState set to the *opposite* of that the interlock
            // override switch would set them to (as the interlock override forces them to be *inactive*).
            if ( Enum.TryParse( parameter.SerialisedIntendedValue, out OutputFunction function ) )
            {
                return OverrideCompatibleOutputFunctions.Contains( function ) ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
            }
            else
            {
                // Couldn't parse... must be an error
                return ParameterValidityLevel.Invalid;
            }
        }

        public static ParameterValidityLevel ActiveStateIsOpenIfOverrideIsFitted( IValidatableParameter parameter, bool interlockOverrideIsFitted )
        {
            if ( !interlockOverrideIsFitted )
            {
                // CCU or LCU-less PCU: Anything goes
                return ParameterValidityLevel.Valid;
            }

            // A hardwired interlock override switch will cause the switch to be Closed with no SW involvement when activated.
            // These Outputs should only have an Active State of Open, if they're enabled, otherwise the interaction with the
            // override switch will be counter-intuitive and likely incorrect.
            if ( Enum.TryParse( parameter.SerialisedIntendedValue, out SwitchState state ) )
            {
                return state == SwitchState.Open ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
            }
            else
            {
                // Couldn't parse... must be an error
                return ParameterValidityLevel.Invalid;
            }
        }

        public static ParameterValidityLevel ThreeAxisGatedGainMustUseSlewedThrottle( ISystemOptions systemOptions )
        {
            ParameterValidityLevel validityLevel = ParameterValidityLevel.Invalid;

            var (threeAxisPGN, gatedGainFieldNo) = AVX3ProtocolMap.GetPGAndFieldNo( "ThreeAxisControl", "UseGatedGain" );
            var (_, throttleSlewFieldNo) = AVX3ProtocolMap.GetPGAndFieldNo( "ThreeAxisControl", "ThrottleSlew" );

            var useGatedGainParameter = systemOptions.FindParameter( threeAxisPGN, gatedGainFieldNo, null );
            var throttleSlewParameter = systemOptions.FindParameter( threeAxisPGN, throttleSlewFieldNo, null );

            if ( ( useGatedGainParameter != null ) && ( throttleSlewParameter != null ) )
            {
                var useGatedGain = (useGatedGainParameter.SerialisedIntendedValue == "True");
                var useSlewedThrottle = (throttleSlewParameter.SerialisedIntendedValue != "NotFitted");

                if ( useGatedGain )
                {
                    validityLevel = useSlewedThrottle ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
                }
                else
                {
                    validityLevel = ParameterValidityLevel.Valid;
                }
            }
            else
            {
                Record.Error( "Failed to fetch ThreeAxisControl UseGatedGain & ThrottleSlew", "Parameter Validation", outputToDebug: true );
            }

            return validityLevel;
        }

        public static ParameterValidityLevel LessThan( IValidatableParameter thisParameterLessThan, IParameter thisParameter, bool orEqualTo )
        {
            var result = ParameterValidityLevel.None;

            if ( ( thisParameterLessThan is NumericParameter numericParameterA ) &&
                 ( thisParameter is NumericParameter numericParameterB ) )
            {
                var isValid = orEqualTo ? ( numericParameterA.Value <= numericParameterB.Value ) : ( numericParameterA.Value < numericParameterB.Value );

                result = isValid ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
            }

            return result;
        }


        public static ParameterValidityLevel LessThan( string value, IParameter parameter, bool orEqualTo )
        {
            var result = ParameterValidityLevel.None;

            if ( ( double.TryParse( value, out double valueDouble ) &&
                 ( parameter is NumericParameter numericParameter ) ) )
            {
                var isValid = orEqualTo ? ( valueDouble <= numericParameter.Value ) : ( valueDouble < numericParameter.Value );

                result = isValid ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
            }

            return result;
        }


        public static ParameterValidityLevel LessThan( string value, string targetValue, bool orEqualTo, bool orOutOfRange )
        {
            var result = ParameterValidityLevel.None;

            if ( double.TryParse( value, out double numericValue ) && double.TryParse( targetValue, out double numericTargetValue ) )
            {
                var isValid = orEqualTo ? ( numericValue <= numericTargetValue ) : ( numericValue < numericTargetValue );

                result = isValid ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
            }
            else if ( orOutOfRange )
            {
                // One or both failed to parse as a double so must be out of range
                result = ParameterValidityLevel.Valid;
            }

            return result;
        }


        public static ParameterValidityLevel GreaterThan( IValidatableParameter thisParameterGreaterThan, IParameter thisParameter, bool orEqualTo )
        {
            var result = ParameterValidityLevel.None;

            if ( ( thisParameterGreaterThan is NumericParameter numericParameterA ) &&
                 ( thisParameter is NumericParameter numericParameterB ) )
            {
                var isValid = orEqualTo ? ( numericParameterA.Value >= numericParameterB.Value ) : ( numericParameterA.Value > numericParameterB.Value );

                result = isValid ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
            }

            return result;
        }


        public static ParameterValidityLevel GreaterThan( string value, IParameter parameter, bool orEqualTo )
        {
            var result = ParameterValidityLevel.None;

            if ( ( double.TryParse( value, out double valueDouble ) &&
                 ( parameter is NumericParameter numericParameter ) ) )
            {
                var isValid = orEqualTo ? ( valueDouble >= numericParameter.Value ) : ( valueDouble > numericParameter.Value );

                result = isValid ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
            }

            return result;
        }


        public static ParameterValidityLevel GreaterThan( string value, string targetValue, bool orEqualTo, bool orOutOfRange )
        {
            var result = ParameterValidityLevel.None;

            if ( double.TryParse( value, out double numericValue ) && double.TryParse( targetValue, out double numericTargetValue ) )
            {
                var isValid = orEqualTo ? ( numericValue >= numericTargetValue ) : ( numericValue > numericTargetValue );

                result = isValid ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
            }
            else if ( orOutOfRange )
            {
                // One or both failed to parse as a double so must be out of range
                result = ParameterValidityLevel.Valid;
            }

            return result;
        }


        public static ParameterValidityLevel IsFitted( IParameter targetParameter )
        {
            return ( targetParameter.SerialisedIntendedValue != "NotFitted" ) ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
        }

        public static ParameterValidityLevel IsFitted( IValidatableParameter parameter )
        {
            return ( parameter.SerialisedIntendedValue != "NotFitted" ) ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
        }


        public static ParameterValidityLevel IsNotFitted( IParameter targetParameter )
        {
            return ( targetParameter.SerialisedIntendedValue == "NotFitted" ) ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
        }

        public static ParameterValidityLevel IsNotFitted( IValidatableParameter parameter )
        {
            return ( parameter.SerialisedIntendedValue == "NotFitted" ) ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
        }


        public static ParameterValidityLevel Equals( string value, string targetValue )
        {
            var result = ParameterValidityLevel.None;

            if ( double.TryParse( value, out double numericValue ) && double.TryParse( targetValue, out double numericTargetValue ) )
            {
                // Match as number
                result = ( numericValue == numericTargetValue ) ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
            }
            else
            {
                // Match as string (case insensitive, whitespace insensitive)
                result = ( string.Compare( targetValue.RemoveWhitespace(), value.RemoveWhitespace(), true ) == 0 ) ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
            }

            return result;
        }


        public static ParameterValidityLevel NotEquals( string value, string targetValue )
        {
            var result = ParameterValidityLevel.None;

            if ( double.TryParse( value, out double numericValue ) && double.TryParse( targetValue, out double numericTargetValue ) )
            {
                // Match as number
                result = ( numericValue != numericTargetValue ) ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
            }
            else
            {
                // Match as string (case insensitive, whitespace insensitive)
                result = ( string.Compare( targetValue.RemoveWhitespace(), value.RemoveWhitespace(), true ) != 0 ) ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
            }

            return result;
        }


        public static ParameterValidityLevel IsTrue( IParameter targetParameter )
        {
            var result = ParameterValidityLevel.None;

            if ( targetParameter is BoolParameterValue boolParameter )
            {
                result = boolParameter.Value ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
            }

            return result;
        }

        public static ParameterValidityLevel IsTrue( IValidatableParameter parameter )
        {
            var result = ParameterValidityLevel.None;

            if ( parameter is BoolParameterValue boolParameter )
            {
                result = boolParameter.Value ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
            }

            return result;
        }


        public static ParameterValidityLevel IsFalse( IParameter targetParameter )
        {
            var result = ParameterValidityLevel.None;

            if ( targetParameter is BoolParameterValue boolParameter )
            {
                result = !boolParameter.Value ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
            }

            return result;
        }

        public static ParameterValidityLevel IsFalse( IValidatableParameter parameter )
        {
            var result = ParameterValidityLevel.None;

            if ( parameter is BoolParameterValue boolParameter )
            {
                result = !boolParameter.Value ? ParameterValidityLevel.Valid : ParameterValidityLevel.Invalid;
            }

            return result;
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////

    }
}
