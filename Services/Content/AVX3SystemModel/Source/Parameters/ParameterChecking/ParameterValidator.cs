using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Reflection;

using HamJet.Data.Utilities;
using HamJet.Diagnostics.App;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    using static StringHelpers;

    public class ParameterValidityResponse
    {
        public ParameterValidityResponse( ParameterValidityLevel validityLevel, List<string> validityReasons )
        {
            this.ValidityLevel = validityLevel;
            this.ValidityReasons = validityReasons;
        }

        public ParameterValidityLevel ValidityLevel { get; }

        public List<string> ValidityReasons { get; } = new List<string>();

        public override string ToString()
        {
            var response = $"{this.ValidityLevel}{Environment.NewLine}";

            this.ValidityReasons.ForEach( reason => response += ( reason + Environment.NewLine ) );

            return response;
        }

    }


    public enum ParameterValidityLevel
    {
        None,
        Valid,
        Invalid,
        // PENDING: The future: Warning,
    }


    public static class ParameterValidator
    {
        private static SystemLayout _systemLayout;

        private static string[] _valueTargetedValidationMethodNames = new string[] { "Equals", "NotEquals", "GreaterThan", "GreaterThanOrEquals", "LessThan", "LessThanOrEquals" };

    ////////////////////////////////////////////////////////////////////////
    // Public Routines
    ////////////////////////////////////////////////////////////////////////

    public static void Initialise( SystemLayout systemLayout )
        {
            _systemLayout = systemLayout;
        }

        public static List<string> DoParameterValidation( IEnumerable<IValidatableParameter> parameters )
        {
            List<string> invalidParameterReasons = new List<string>();

            foreach ( var parameter in parameters )
            {
                var response = ParameterValidator.ValidateParameter( parameter );
                if ( response.ValidityLevel == ParameterValidityLevel.Invalid )
                {
                    string instance = parameter.Instance != Types.HJTypes.ParameterInstance.None ? $"{parameter.Instance} " : "";

                    var paramMessage = $"{instance}{parameter.PGName}, {parameter.FieldName}:{Environment.NewLine}";

                    foreach ( var reason in response.ValidityReasons )
                    {
                        paramMessage += ( $"{reason}{Environment.NewLine}" );
                    }

                    invalidParameterReasons.Add( paramMessage );
                }

            }

            return invalidParameterReasons;
        }


        public static ParameterValidityResponse ValidateParameter( IValidatableParameter parameter )
        {
            List<string> validationFailureMessages = new List<string>();

            List<ParameterValidityLevel> allValidityLevels = new List<ParameterValidityLevel>();
            var parameterValidityLevel = ParameterValidityLevel.Valid;

            // All Disabled parameters are Valid
            if ( parameter.IsDisabled )
            {
                parameter.IsValid = true;
                allValidityLevels.Add( ParameterValidityLevel.Valid );
            }
            else if ( _systemLayout != null )
            {
                if ( parameter.IntendedValueIsValid )
                {
                    allValidityLevels.Add( ParameterValidityLevel.Valid );
                }
                else
                {
                    allValidityLevels.Add( ParameterValidityLevel.Invalid );
                    validationFailureMessages.Add( $"{parameter.PGName}, {parameter.FieldName}: " +
                        $"Value ( {parameter.SerialisedIntendedValue } ) is disallowed" );
                }

                // Check custom validation method
                if ( !string.IsNullOrEmpty( parameter.ValidationMethod ) )
                {
                    var validity = ParameterValidityLevel.None;

                    // Save some duplicate code just in case this Parameter has a Propulsion Line Location-based Layout Location
                    var propulsionLineLocation = BaseParameter.ConvertToPropulsionLineLocation( parameter.LayoutLocation );
                    PropulsionLine propulsionLine = _systemLayout.PropulsionLines.FirstOrDefault(
                        ( pline ) => pline.Location == propulsionLineLocation );

                    switch ( parameter.ValidationMethod )
                    {
                        case "CheckAuxiliaryRelayConfiguration":
                            validity = ParameterValidationMethods.CheckAuxiliaryRelayConfiguration( parameter, _systemLayout.SystemOptions );
                            if ( validity == ParameterValidityLevel.Invalid )
                            {
                                validationFailureMessages.Add( $"{parameter.PGName}, {parameter.FieldName}: " +
                                    $"Value ( {parameter.SerialisedIntendedValue } ) invalidated the Aux Relay Configuration" );
                            }
                            allValidityLevels.Add( validity );
                            break;

                        case "CheckGearboxFeedbackConfiguration":
                            validity = ParameterValidationMethods.CheckGearboxFeedbackConfiguration( parameter, _systemLayout.SystemOptions );
                            if ( validity == ParameterValidityLevel.Invalid )
                            {
                                validationFailureMessages.Add( $"{parameter.PGName}, {parameter.FieldName}: " +
                                    $"Value ( {parameter.SerialisedIntendedValue } ) invalidated the Gearbox Configuration" );
                            }
                            allValidityLevels.Add( validity );
                            break;

                        case "OutputFunctionIsCompatibleIfOverrideIsFitted":
                            if ( propulsionLine != null )
                            {
                                // Would like to use "OverrideIsFitted" but it seems to be a dead variable, it's never set by SalesSupport.
                                // LocalControlIsFitted is an appropriate alternative, assuming that nobody wires in their own switch.
                                validity = ParameterValidationMethods.OutputFunctionIsCompatibleIfOverrideIsFitted( parameter,
                                    propulsionLine.LocalControlIsFitted.Value );
                                if ( validity == ParameterValidityLevel.Invalid )
                                {
                                    validationFailureMessages.Add( $"{parameter.PGName}, {parameter.FieldName}: " +
                                        $"Value ( {parameter.SerialisedIntendedValue } ) is not valid when an Interlock Override Is Fitted.\n" +
                                        $"Valid values are: {string.Join( ", ", ParameterValidationMethods.OverrideCompatibleOutputFunctions )}" );
                                }
                                allValidityLevels.Add( validity );
                            }
                            // PENDING: else?
                            break;
                        case "ActiveStateIsOpenIfOverrideIsFitted":
                            if ( propulsionLine != null )
                            {
                                // Would like to use "OverrideIsFitted" but it seems to be a dead variable, it's never set by SalesSupport.
                                // LocalControlIsFitted is an appropriate alternative, assuming that nobody wires in their own switch.
                                validity = ParameterValidationMethods.ActiveStateIsOpenIfOverrideIsFitted( parameter,
                                    propulsionLine.LocalControlIsFitted.Value );
                                if ( validity == ParameterValidityLevel.Invalid )
                                {
                                    validationFailureMessages.Add( $"{parameter.PGName}, {parameter.FieldName}: " +
                                        $"Active State must be Open when an Interlock Override Is Fitted" );
                                }
                                allValidityLevels.Add( validity );
                            }
                            // PENDING: else?
                            break;
                        case "CheckBatteryChargeLevelConfiguration":
                            validity = ParameterValidationMethods.CheckBatteryChargeLevelConfiguration( parameter, _systemLayout.SystemOptions );
                            if ( validity == ParameterValidityLevel.Invalid )
                            {
                                validationFailureMessages.Add($"{parameter.PGName}, {parameter.FieldName}: " +
                                    $"Value ( {parameter.SerialisedIntendedValue} ) invalidated the Battery Charge Level Configuration");
                            }
                            allValidityLevels.Add(validity);
                            break;

                        case "ThreeAxisGatedGainMustUseSlewedThrottle":
                            validity = ParameterValidationMethods.ThreeAxisGatedGainMustUseSlewedThrottle( _systemLayout.SystemOptions );
                            if (validity == ParameterValidityLevel.Invalid)
                            {
                                validationFailureMessages.Add( $"Three Axis Gated Gain must use Throttle Slew" );
                            }
                            allValidityLevels.Add( validity );
                            break;

                        default:
                            Record.Error( $"{nameof( ParameterValidator )}.{MethodBase.GetCurrentMethod()} unsupported method name " +
                                $"{parameter.ValidationMethod}", nameof( ParameterValidator ), outputToDebug: true );
                            break;
                    }
                }

                // Check individual Parameter conditions
                foreach ( var parameterValidation in parameter.ParameterValidations )
                {
                    var (PGN, FieldNo) = AVX3ProtocolMap.GetPGAndFieldNo( parameterValidation.PG.RemoveWhitespaceAndPunctuation(), parameterValidation.Field.RemoveWhitespaceAndPunctuation() );

                    // Note ParameterValidator can't access StaticData/ParameterDefs/NodeParameterPGs if it lives in HamJet.Models.SystemModels.AVX3
                    var targetParameter = _systemLayout.SystemOptions.FindParameterWithLocationTolerance( PGN, FieldNo, parameter.LayoutLocation, parameter.Instance );

                    bool hasTargetValue = ( !string.IsNullOrEmpty( parameterValidation.TargetValue ) );
                    bool needsTargetValue = _valueTargetedValidationMethodNames.Contains( parameterValidation.MethodName );

                    if ( ( targetParameter != null ) || ( hasTargetValue || !needsTargetValue ) )
                    {
                        var validity = ParameterValidityLevel.None;

                        switch ( parameterValidation.MethodName )
                        {
                            case "Equals":
                                validity = ValidateEquality( parameterValidation, parameter, targetParameter,
                                                             validationFailureMessages, ParameterValidationMethods.Equals, "not equal to" );

                                break;

                            case "NotEquals":
                                if ( ( parameter.SerialisedIntendedValue == "NotFitted" ) )
                                {
                                    // If a Parameter isn't fitted it doesn't really matter what it isn't equal to
                                    validity = ParameterValidityLevel.Valid;
                                }
                                else
                                {
                                    validity = ValidateEquality( parameterValidation, parameter, targetParameter,
                                                                 validationFailureMessages, ParameterValidationMethods.NotEquals, "equal to" );
                                }
                                break;

                            case "GreaterThan":
                                validity = ValidateNumeric( parameterValidation, parameter, targetParameter,
                                                            validationFailureMessages, ParameterValidationMethods.GreaterThan,
                                                            "not greater than", false, parameterValidation.AllowOutOfRange );
                                break;

                            case "GreaterThanOrEquals":
                                validity = ValidateNumeric( parameterValidation, parameter, targetParameter,
                                                            validationFailureMessages, ParameterValidationMethods.GreaterThan,
                                                            "less than", true, parameterValidation.AllowOutOfRange );
                                break;

                            case "LessThan":
                                validity = ValidateNumeric( parameterValidation, parameter, targetParameter,
                                                            validationFailureMessages, ParameterValidationMethods.LessThan,
                                                            "not less than", false, parameterValidation.AllowOutOfRange );
                                break;

                            case "LessThanOrEquals":
                                validity = ValidateNumeric( parameterValidation, parameter, targetParameter,
                                                            validationFailureMessages, ParameterValidationMethods.LessThan,
                                                            "greater than", true, parameterValidation.AllowOutOfRange );
                                break;

                            case "IsFitted":
                                if ( targetParameter != null )
                                {
                                    validity = ParameterValidationMethods.IsFitted( targetParameter );
                                }
                                else
                                {
                                    validity = ParameterValidationMethods.IsFitted( parameter );
                                }
                                if ( validity == ParameterValidityLevel.Invalid )
                                {
                                    validationFailureMessages.Add( $"{targetParameter?.PGName ?? parameter.PGName}, {targetParameter?.FieldName ?? parameter.FieldName} is not Fitted" );
                                }
                                break;

                            case "IsNotFitted":
                                if ( targetParameter != null )
                                {
                                    validity = ParameterValidationMethods.IsNotFitted( targetParameter );
                                }
                                else
                                {
                                    validity = ParameterValidationMethods.IsNotFitted( parameter );
                                }
                                if ( validity == ParameterValidityLevel.Invalid )
                                {
                                    validationFailureMessages.Add( $"{targetParameter?.PGName ?? parameter.PGName}, {targetParameter?.FieldName ?? parameter.FieldName} is Fitted" );
                                }
                                break;

                            case "IsTrue":
                                if ( targetParameter != null )
                                {
                                    validity = ParameterValidationMethods.IsTrue( targetParameter );
                                }
                                else
                                {
                                    validity = ParameterValidationMethods.IsTrue( parameter );
                                }
                                if ( validity == ParameterValidityLevel.Invalid )
                                {
                                    validationFailureMessages.Add( $"{targetParameter?.PGName ?? parameter.PGName}, {targetParameter?.FieldName ?? parameter.FieldName} is not True" );
                                }
                                break;

                            case "IsFalse":
                                if ( targetParameter != null )
                                {
                                    validity = ParameterValidationMethods.IsFalse( targetParameter );
                                }
                                else
                                {
                                    validity = ParameterValidationMethods.IsFalse( parameter );
                                }
                                if ( validity == ParameterValidityLevel.Invalid )
                                {
                                    validationFailureMessages.Add( $"{targetParameter?.PGName ?? parameter.PGName}, {targetParameter?.FieldName ?? parameter.FieldName} is not False" );
                                }
                                break;

                            default:
                                Record.Error( $"{nameof( ParameterValidator )}.{MethodBase.GetCurrentMethod()} unsupported method name {parameterValidation.MethodName}",
                                              nameof( ParameterValidator ), outputToDebug: true );
                                break;
                        }

                        allValidityLevels.Add( validity );
                    }
                    else
                    {
                        Record.Error( $"{nameof( ParameterValidator )}.{MethodBase.GetCurrentMethod()} can't fetch parameter {parameterValidation.PG}.{parameterValidation.Field}",
                                      nameof( ParameterValidator ), outputToDebug: true );
                    }
                }

                // If everything validated, we're good to go
                var invalidCount = allValidityLevels.Where( level => ( level == ParameterValidityLevel.Invalid ) ).Count();
                var noneCount = allValidityLevels.Where( level => ( level == ParameterValidityLevel.None ) ).Count();

                // If any Validity checks went Invalid, we are overall Invalid
                if ( invalidCount > 0 )
                {
                    parameterValidityLevel = ParameterValidityLevel.Invalid;
                    parameter.IsValid = false;
                }
                else if ( noneCount > 0 )
                {
                    // This probably means a Method didn't complete correctly
                    Record.Error( $"ParameterValidityLevel.None detected at {MethodBase.GetCurrentMethod()}", "Parameter Validation", outputToDebug: true );
                }
                else
                {
                    // parameterValidityLevel remains as Valid
                    parameter.IsValid = true;
                }
            }
            else
            {
                Record.Error( $"{nameof( ParameterValidator )} is not initialised - SystemLayout is null", nameof( ParameterValidator ), outputToDebug: true );
            }

            return new ParameterValidityResponse( parameterValidityLevel, validationFailureMessages );
        }


        private static ParameterValidityLevel ValidateEquality( ParameterValidation parameterValidation,
                                                                IValidatableParameter parameter, IParameter targetParameter, List<string> validationFailureMessages,
                                                                Func<string, string, ParameterValidityLevel> validator, string comparisonText )
        {
            ParameterValidityLevel validity = ParameterValidityLevel.None;

            bool hasTargetValue = !string.IsNullOrEmpty( parameterValidation.TargetValue );

            if ( targetParameter != null )
            {
                if ( hasTargetValue )
                {
                    // We want to check the target Parameter's Value against the given Value
                    validity = validator( targetParameter.SerialisedIntendedValue, parameterValidation.TargetValue );

                    if ( validity == ParameterValidityLevel.Invalid )
                    {
                        validationFailureMessages.Add( $"{targetParameter.PGName}, {targetParameter.FieldName} {comparisonText} {parameterValidation.TargetValue}" );
                    }
                }
                else
                {
                    // If target Parameter is an array Parameter, check against all Proxy values to make sure none are equal
                    // This should work correctly for both Index-by-Row and Index-by-Column Parameters
                    // NOTE: Currently only supporting NotEquals:
                    if ( ( targetParameter is ArrayParameter arrayParameter ) && ( validator == ParameterValidationMethods.NotEquals ) )
                    {
                        // If this is a ProxyElement, check against all Proxies that aren't this Proxy, and don't worry about NotFitted-es - that's always Valid.
                        var otherSetProxies = ( parameter is ArrayParameter.ArrayElementProxy proxy ) ? arrayParameter.Proxies.Where( p => ( p.Index != proxy.Index ) && ( p.SerialisedIntendedValue != "NotFitted" ) )
                                                                                                      : arrayParameter.Proxies.Where( p => ( !p.SerialisedIntendedValue.Equals( "NotFitted" ) ) );

                        // Only Valid if NO set values in the target array Parameter equal this Parameter
                        validity = otherSetProxies.Any( proxy => validator( parameter.SerialisedIntendedValue, proxy.SerialisedIntendedValue )
                                                  .Equals( ParameterValidityLevel.Invalid ) ) ? ParameterValidityLevel.Invalid : ParameterValidityLevel.Valid;
                    }
                    else
                    {
                        validity = validator( parameter.SerialisedIntendedValue, targetParameter.SerialisedIntendedValue );
                    }

                    if ( validity == ParameterValidityLevel.Invalid )
                    {
                        validationFailureMessages.Add( $"{parameter.PGName}, {parameter.FieldName} {comparisonText} {targetParameter.PGName}, {targetParameter.FieldName} ({targetParameter.SerialisedIntendedValue})" );
                    }
                }
            }
            else if ( hasTargetValue )
            {
                // Validate this Parameter's value against the given Value
                validity = validator( parameter.SerialisedIntendedValue, parameterValidation.TargetValue );

                if ( validity == ParameterValidityLevel.Invalid )
                {
                    validationFailureMessages.Add( $"{parameter.PGName}, {parameter.FieldName} {comparisonText} {parameterValidation.TargetValue}" );
                }
            }

            return validity;
        }


        private static ParameterValidityLevel ValidateNumeric( ParameterValidation parameterValidation,
                                                               IValidatableParameter parameter, IParameter targetParameter, List<string> validationFailureMessages,
                                                               Func<string, string, bool, bool, ParameterValidityLevel> validator, string comparisonText, bool orEquals, bool orOutOfRange )
        {
            ParameterValidityLevel validity = ParameterValidityLevel.None;

            bool hasTargetValue = !string.IsNullOrEmpty( parameterValidation.TargetValue );

            if ( targetParameter != null )
            {
                if ( hasTargetValue )
                {
                    // We want to check the target Parameter's Value is less than/greater than the given Value
                    validity = validator( targetParameter.SerialisedIntendedValue, parameterValidation.TargetValue, orEquals, orOutOfRange );

                    if ( validity == ParameterValidityLevel.Invalid )
                    {
                        validationFailureMessages.Add( $"{targetParameter.PGName}, {targetParameter.FieldName} {comparisonText} {parameterValidation.TargetValue}" );
                    }
                }
                else
                {
                    // We want to check that this Parameter's value is less than/greater than the Target Parameter's value
                    validity = validator( parameter.SerialisedIntendedValue, targetParameter.SerialisedIntendedValue, orEquals, orOutOfRange );

                    if ( validity == ParameterValidityLevel.Invalid )
                    {
                        validationFailureMessages.Add( $"{parameter.PGName}, {parameter.FieldName} {comparisonText} {targetParameter.PGName}, {targetParameter.FieldName} ({targetParameter.SerialisedIntendedValue})" );
                    }
                }
            }
            else if ( hasTargetValue )
            {
                // Validate this Parameter's value against the given Value
                validity = validator( parameter.SerialisedIntendedValue, parameterValidation.TargetValue, orEquals, orOutOfRange );

                if ( validity == ParameterValidityLevel.Invalid )
                {
                    validationFailureMessages.Add( $"{parameter.PGName}, {parameter.FieldName} {comparisonText} {parameterValidation.TargetValue}" );
                }
            }
            else
            {
                // Too much Information or not enough
                Record.Error( $"{MethodBase.GetCurrentMethod()}: can't use {nameof( validator )} - no Target", nameof( ParameterValidator ), outputToDebug: true );
            }

            return validity;
        }
    }
}
