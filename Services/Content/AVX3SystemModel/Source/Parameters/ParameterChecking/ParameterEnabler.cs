using System;
using System.Xml;
using System.Linq;
using System.Collections.Generic;

using HamJet.Data.Utilities;
using HamJet.Types.HJTypes;
using HamJet.Diagnostics.App;

namespace HamJet.Models.SystemModels.AVX3
{
    using static StringHelpers;

    public class EnableCondition
    {
        private static SystemLayout _systemLayout;

        public static void Initialise( SystemLayout systemLayout )
        {
            _systemLayout = systemLayout;
        }

        public static void PopulateConditions( List<EnableCondition> enableConditions, XmlElement definition,
                                               ParameterScope scope, ParameterInstance parameterInstance )
        {
            var isEnabledElements = definition.SelectNodes( "IsEnabled" )?.Cast<XmlElement>();
            foreach ( var isEnabledElement in isEnabledElements )
            {
                var targetScopeAttribute = isEnabledElement.GetAttribute( "TargetScope" ).RemoveWhitespaceAndPunctuation();
                // Default to Global if not specified.
                var targetScope = EnumHelpers.DeserialiseValueName<ParameterScope>( targetScopeAttribute );
                bool inScope = ( targetScope == ParameterScope.Global ) || ( targetScope == scope );

                if ( inScope )
                {
                    var targetInstance = isEnabledElement.GetAttribute( "TargetInstance" ).RemoveWhitespaceAndPunctuation();
                    // Default to None if not specified.
                    var targetInstanceEnum = EnumHelpers.DeserialiseValueName<ParameterInstance>( targetInstance );
                    bool onTarget = ( targetInstanceEnum == ParameterInstance.None ) || ( targetInstanceEnum == parameterInstance );

                    if ( onTarget )
                    {
                        enableConditions.Add( new EnableCondition( isEnabledElement ) );
                    }
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public EnableCondition( XmlElement isEnabledElement )
        {
            this.Method = isEnabledElement.GetAttribute( "Method" );

            // PG, Field, Override, and LayoutMetric are Optional
            // we should have either:
            //   PG and Field      -> for a Parameter
            //   Field only        -> for a Property
            //   LayoutMetric only -> for a LayoutMetric
            //   Override          -> for an action other than enabling/disabling the parameter
            //   OverrideReason    -> For additional text information, for example "Locked by %reason%" used in ToolTips
            //   IsNecessary       -> For any type of condition, but defaults to true
            this.PG = isEnabledElement.GetAttribute( "PG" ).RemoveWhitespaceAndPunctuation().NullIfEmpty();
            this.Field = isEnabledElement.GetAttribute( "Field" ).RemoveWhitespaceAndPunctuation().NullIfEmpty();
            // We need to keep '.' so that the optional provider name specification works
            this.LayoutMetric = isEnabledElement.GetAttribute( "LayoutMetric" )
                                                .RemoveWhitespaceAndPunctuationExcept( SystemLayoutMetricsCollection.ProviderNameDelimiter )
                                                .NullIfEmpty();
            this.Override = isEnabledElement.GetAttribute( "Override" ).RemoveWhitespaceAndPunctuation().NullIfEmpty();
            this.OverrideReason = isEnabledElement.GetAttribute( "OverrideReason" ).RemoveWhitespaceAndPunctuation().NullIfEmpty();
            // The xsd should force this to the lowercase "true" already but do our best to be accepting.
            // The default from the xsd is also true, but won't be applied so we have to default it here if it's null or empty.
            this.IsNecessary = isEnabledElement.GetAttribute( "IsNecessary" )
                                            .RemoveWhitespaceAndPunctuation()
                                            .ToLower()
                                            .NullIfEmpty()
                                            ?.Equals( "true" ) ?? true;

            var enableValues = isEnabledElement.GetAttribute( "Values" );
            this.EnablingValues = enableValues.Split( ',' )
                                              .Select( v => v.Trim() )
                                              .ToList();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public string Method { get; }

        public string PG { get; }

        public string Field { get; }

        public string LayoutMetric { get; }

        public string Override { get; }

        public string OverrideReason { get; }

        public bool IsNecessary { get; }

        public IEnumerable<string> EnablingValues { get; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public bool? EvaluateCondition( IParameter parameter )
        {
            bool? isEnabled = default;

            if ( parameter is ArrayParameter arrayParameter )
            {
                // Need to evaluate each array element separately in order to
                // evaluate conditions for each location.
                // If any element is enabled, the whole array is considered
                // enabled ... and we propagate null
                foreach ( IParameter parameterProxy in arrayParameter.Proxies )
                {
                    bool? proxyIsEnabled = this.EvaluateCondition( parameterProxy );

                    // isEnabled(in) proxyIsEnabled  ls    rs    isEnabled(out)
                    //    null          null         null  -       null
                    //    null          false        null  false   false
                    //    null          true         true  -       true
                    //    false         null         null  false   false
                    //    false         false        null  false   false
                    //    false         true         true  -       true
                    //    true          null         true  -       true
                    //    true          false        true  -       true
                    //    true          true         true  -       true
                    // ls = left side = ( isEnabled | proxyIsEnabled )
                    // rs = right side = !( !isEnabled | !proxyIsEnabled )
                    isEnabled = ( isEnabled | proxyIsEnabled ) ?? !( !isEnabled | !proxyIsEnabled );
                }
            }
            else
            {
                if ( !string.IsNullOrEmpty( this.LayoutMetric ) )
                {
                    isEnabled = this.EvaluateLayoutMetricEnableCondition( parameter );
                }
                else
                {
                    isEnabled = this.EvaluateParameterEnableCondition( parameter );
                }

                if ( !string.IsNullOrEmpty( this.Override ) )
                {
                    // We have an override defined -
                    // leave Parameter enabled and perform the override action instead
                    bool doOverride = isEnabled ?? true;
                    isEnabled = true;

                    this.PerformOverride( doOverride, parameter );
                }
            }

            return isEnabled;
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        private void PerformOverride( bool doOverride, IParameter parameter )
        {
            switch ( this.Override )
            {
                case "Lock":
                    parameter.IsLocked = doOverride;
                    parameter.LockedReason = parameter.IsLocked ? $"Locked by {( string.IsNullOrEmpty( this.OverrideReason ) ? this.Field : this.OverrideReason )}" : string.Empty;
                    break;

                default:
                    Record.Error( $"{this.MethodName()} unsupported Override {this.Override}", nameof( ParameterValidator ), outputToDebug: true );
                    break;
            }
        }

        private bool? EvaluateParameterEnableCondition( IParameter parameter )
        {
            var targetParameter = _systemLayout.SystemOptions.FindParameterWithLocationTolerance( this.PG, this.Field, parameter.LayoutLocation, parameter.Instance );
            if ( targetParameter?.Ignore ?? true )
            {
                // We return null if there is no Parameter or if it should be Ignored.
                // This way the consumer can decide what to do with Ignored Parameters.
                return null;
            }

            // Checking if we are comparing an array proxy with an array using singular method ( Equals, IsFitted, IsNotFitted... ).
            // The index matching element/proxy in the target array parameter is compared.
            // "Any" = "Not All NotEqual" is plural.
            if ( this.Method != "Any" )
            {
                if ( ( parameter is ArrayParameter.ArrayElementProxy arrayParameterProxy ) &&
                     ( targetParameter is ArrayParameter targetArrayParameter ) )
                {
                    targetParameter = targetArrayParameter.GetElementProxy( arrayParameterProxy.Index );
                }
            }

            // As long as the value matches any of the given Enabling values, the parameter is considered enabled
            bool parameterIsEnabled = true;
            switch ( this.Method )
            {
                case "Equals":
                    parameterIsEnabled = ( this.EnablingValues.Any( value => ParameterValidationMethods.Equals( value, targetParameter.SerialisedIntendedValue ) == ParameterValidityLevel.Valid ) );
                    break;

                case "NotEquals":
                    // Not (Equal to Any of the Values) => must be NotEqual to All values.
                    parameterIsEnabled = ( this.EnablingValues.All( value => ParameterValidationMethods.NotEquals( value, targetParameter.SerialisedIntendedValue ) == ParameterValidityLevel.Valid ) );
                    break;

                case "Any":
                    if ( targetParameter is ArrayParameter targetArrayParameter )
                    {
                        // Any proxy value equals to any of the given Enabling values
                        parameterIsEnabled = targetArrayParameter.Proxies.Any( p => ( this.EnablingValues.Any( value => ParameterValidationMethods.Equals( value, p.SerialisedIntendedValue ) == ParameterValidityLevel.Valid ) ) );
                    }
                    else
                    {
                        throw new Exception( "Enable method \"Any\" cannot be used on non-array parameter." );
                    }
                    break;

                case "GreaterThan":
                    parameterIsEnabled = ( this.EnablingValues.Any( value => ParameterValidationMethods.GreaterThan( value, targetParameter, false ) == ParameterValidityLevel.Valid ) );
                    break;

                case "GreaterThanOrEquals":
                    parameterIsEnabled = ( this.EnablingValues.Any( value => ParameterValidationMethods.GreaterThan( value, targetParameter, true ) == ParameterValidityLevel.Valid ) );
                    break;

                case "LessThan":
                    parameterIsEnabled = ( this.EnablingValues.Any( value => ParameterValidationMethods.LessThan( value, targetParameter, false ) == ParameterValidityLevel.Valid ) );
                    break;

                case "LessThanOrEquals":
                    parameterIsEnabled = ( this.EnablingValues.Any( value => ParameterValidationMethods.LessThan( value, targetParameter, true ) == ParameterValidityLevel.Valid ) );
                    break;

                case "IsFitted":
                    parameterIsEnabled = ( ParameterValidationMethods.IsFitted( targetParameter ) == ParameterValidityLevel.Valid );
                    break;

                case "IsNotFitted":
                    parameterIsEnabled = ( ParameterValidationMethods.IsNotFitted( targetParameter ) == ParameterValidityLevel.Valid );
                    break;

                case "IsTrue":
                    parameterIsEnabled = ( ParameterValidationMethods.IsTrue( targetParameter ) == ParameterValidityLevel.Valid );
                    break;

                case "IsFalse":
                    parameterIsEnabled = ( ParameterValidationMethods.IsFalse( targetParameter ) == ParameterValidityLevel.Valid );
                    break;

                default:
                    Record.Error( $"{this.MethodName()} unsupported method {this.Method}", nameof( ParameterValidator ), outputToDebug: true );
                    break;
            }

            return parameterIsEnabled;
        }

        private bool EvaluateLayoutMetricEnableCondition( IParameter parameter )
        {
            bool parameterIsEnabled = false;

            if ( _systemLayout.LayoutMetrics.MetricHasArguments( this.LayoutMetric ) &&
                 string.IsNullOrEmpty(parameter.LayoutLocation) )
            {
                // The LayoutMetric for this EnableCondition takes a PropulsionLineLocation scope argument, or
                // some other argument, but the SystemOption(IParameter) we are evaluating has global scope,
                // so we can skip the evaluation.
                // This catches evaluations of, for example, PropulsionLineShaftEngagementControlIsFitted() for
                // the parent ArrayParameter of "Throttle Output Engage Limit" - we return true here,
                // effectively meaning the <IsEnable> condition is skipped in this case.
                // We do want to evaluate PropulsionLineShaftEngagementControlIsFitted() on the _elements_ of that
                // array (as the array has Index="PerPropulsionLine") and that evaluation is allowed to proceed
                // as those _elements_ will have a LayoutLocation set.
                return true;
            }

            var metric = _systemLayout.LayoutMetrics.GetMetric( this.LayoutMetric, parameter.LayoutLocation );
            if ( metric != null )
            {
                switch ( this.Method )
                {
                    case "Equals":
                        parameterIsEnabled = ( this.EnablingValues.Any( value => ParameterValidationMethods.Equals( metric, value ) == ParameterValidityLevel.Valid ) );
                        break;

                    case "NotEquals":
                        // Not (Equal to Any of the Values) => must be NotEqual to All values.
                        parameterIsEnabled = ( this.EnablingValues.All( value => ParameterValidationMethods.NotEquals( metric, value ) == ParameterValidityLevel.Valid ) );
                        break;

                    case "GreaterThanOrEquals":
                        parameterIsEnabled = ( this.EnablingValues.Any( value => ParameterValidationMethods.GreaterThan( metric, value, true, false ) == ParameterValidityLevel.Valid ) );
                        break;

                    case "LessThanOrEquals":
                        parameterIsEnabled = ( this.EnablingValues.Any( value => ParameterValidationMethods.LessThan( metric, value, true, false ) == ParameterValidityLevel.Valid ) );
                        break;

                    case "GreaterThan":
                        parameterIsEnabled = ( this.EnablingValues.Any( value => ParameterValidationMethods.GreaterThan( metric, value, false, false ) == ParameterValidityLevel.Valid ) );
                        break;

                    case "LessThan":
                        parameterIsEnabled = ( this.EnablingValues.Any( value => ParameterValidationMethods.LessThan( metric, value, false, false ) == ParameterValidityLevel.Valid ) );
                        break;

                    default:
                        Record.Error( $"{this.MethodName()} unsupported method {this.Method}", nameof( ParameterValidator ), outputToDebug: true );
                        break;
                }
            }

            return parameterIsEnabled;
        }


    }

    public static class ParameterEnabler
    {
        private static readonly bool _Trace = false;

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        public static void EvaluateEnableConditions( IEnumerable<IParameter> parameters, bool evaluateArrayProxies = false )
        {
            foreach ( var parameter in parameters )
            {
                try
                {
                    EvaluateEnableConditions( parameter );

                    if ( evaluateArrayProxies && ( parameter is ArrayParameter arrayParameter ) )
                    {
                        foreach ( var proxy in arrayParameter.Proxies )
                        {
                            EvaluateEnableConditions( proxy );
                        }
                    }
                }
                catch ( Exception exception )
                {
                    Record.Exception( exception );
                    Record.Error( $"Unable to Enable/Disable {parameter.FieldName}", "ParameterEnable", outputToDebug: true );
                }
            }
        }

        // Evaluate Parameter EnableConditions
        public static void EvaluateEnableConditions( IParameter parameter )
        {
            // <IsEnabled IsNecessary="true"> (or defaulted) uses AND semantics -> i.e. we require _all_ conditions to evaluate true for
            // the parameter to be enabled. If there are no conditions, .All() will return true, and we'll enable the parameter.
            // If a condition cannot be evaluated (target parameter is not present or Ignored), the result is made true to ignore it.
            bool enable = parameter.EnableConditions.Where( e => e.IsNecessary ).All( e => e.EvaluateCondition( parameter ) ?? true );

            // <IsEnabled IsNecessary="false"> uses OR semantics -> i.e. any condition evaluating true will enable the Parameter.
            // If there are no non-necessary conditions, stick with what we have from the necessary ones above.
            // Note that as per described in the xsd, a combination of necessary and non-necessary conditions will result in needing ALL
            // of the necessary conditions, and AT LEAST one of the non-necessary ones.
            // PENDING: This is just a first cut, and needs justification from actual usage (which does not currently exist).
            var nonNecessary = parameter.EnableConditions.Where( e => !e.IsNecessary );
            if ( nonNecessary.Count() > 0 )
            {
                enable = enable && nonNecessary.Any( e => e.EvaluateCondition( parameter ) ?? false );
            }

            // Check for a change
            if ( parameter.IsDisabled != !enable )
            {
                if ( _Trace )
                {
                    var operation = enable ? "Enabling" : "Disabling";
                    Record.Info( $"{operation} parameter={parameter.PGName}.{parameter.FieldName}", "EnableParameter" );
                }
                parameter.IsDisabled = !enable;
            }
        }
    }
}