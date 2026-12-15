using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Reflection;
using System.Text;

using HamJet.Types.HJTypes;

using static HamJet.Models.SystemModels.AVX3.Debugging.ParameterStateFormatter;

namespace HamJet.Models.SystemModels.AVX3.Debugging
{
    public enum ReportDetail
    {
        // The complete state of every match
        Full,
        // A single summary line per match
        Summary
    }

    // Dumps the state of a Parameter/System Option or Property in a readable form to the
    // Debug console
    public static class ParameterStateReporter
    {
        private const int _IndentWidth = 4;

        ////////////////////////////////////////////////////////////////////////
        // Public Methods
        ////////////////////////////////////////////////////////////////////////

        /// <summary>
        /// Finds the matching Parameter (or Property, when pg is null/empty) and outputs state to the Debug console
        /// The output is also returned so that it can be inspected directly if required
        /// </summary>
        /// <param name="systemOptions"></param>
        /// <param name="pg"></param>
        /// <param name="field"></param>
        /// <param name="layoutLocation"></param>
        /// <param name="instance"></param>
        /// <param name="detail">Whether to output the complete state of each match, or a single summary line per match</param>
        /// <returns>The resulting output of gathered state</returns>
        public static string Dump( ISystemOptions systemOptions,
                                   string pg,
                                   string field,
                                   string layoutLocation = null,
                                   ParameterInstance instance = ParameterInstance.None,
                                   ReportDetail detail = ReportDetail.Full )
        {
            var builder = new StringBuilder();

            if ( systemOptions == null )
            {
                return DoOutput( builder.AppendLine( "ParameterStateReporter: systemOptions is NULL" ) );
            }

            var matches = FindMatches( systemOptions, pg, field, layoutLocation, instance ).ToList();

            builder.AppendLine( $"===== Parameter State: PG='{pg}' Field='{field}' Location='{layoutLocation ?? "<any>"}' Instance={instance} =====" );

            if ( matches.Count == 0 )
            {
                builder.AppendLine( "  No matching Parameter or Property found" );
                return DoOutput( builder );
            }

            if ( detail == ReportDetail.Summary )
            {
                foreach ( var match in matches )
                {
                    builder.AppendLine( $"  {Summarise( match )}" );
                }

                return DoOutput( builder );
            }

            if ( matches.Count > 1 )
            {
                // Lead with the summary list so that it is clear what is about to be dumped
                builder.AppendLine( $"  {matches.Count} matches found:" );
                foreach ( var match in matches )
                {
                    builder.AppendLine( $"    {Summarise( match )}" );
                }
                builder.AppendLine();
            }

            foreach ( var match in matches )
            {
                AppendParameter( builder, match, 1 );
            }

            return DoOutput( builder );
        }

        /// <summary>
        /// Outputs the state of a Parameter to the Debug console
        /// </summary>
        /// <param name="parameter"></param>
        /// <returns>The resulting output</returns>
        public static string Dump( IParameter parameter )
        {
            var builder = new StringBuilder();

            builder.AppendLine( $"===== Parameter State: {SafelyFetchPropertyValue( () => parameter.Identifier )} =====" );
            AppendParameter( builder, parameter, 1 );

            return DoOutput( builder );
        }

        /// <summary>
        /// Outputs one line per matching Parameter
        /// A convenience entry point for <see cref="Dump( ISystemOptions, string, string, string, ParameterInstance, ReportDetail )"/>
        /// </summary>
        /// <param name="systemOptions"></param>
        /// <param name="pg"></param>
        /// <param name="field"></param>
        /// <returns>The resulting output</returns>
        public static string DumpMatching( ISystemOptions systemOptions, string pg, string field )
        {
            return Dump( systemOptions, pg, field, detail: ReportDetail.Summary );
        }

        /// <summary>
        /// A compact single line description of a Parameter's state
        /// </summary>
        /// <param name="parameter"></param>
        /// <returns>The resulting output</returns>
        public static string Summarise( IParameter parameter )
        {
            if ( parameter == null )
            {
                return "<null parameter>";
            }

            var intendedValue = SafelyFetchPropertyValue( () => parameter.SerialisedIntendedValue );
            var location = SafelyFetchPropertyValue( () => parameter.LayoutLocation );
            var instance = SafelyFetchPropertyValue( () => parameter.Instance );
            var disabled = SafelyFetchPropertyValue( () => parameter.IsDisabled );
            var hidden = SafelyFetchPropertyValue( () => parameter.IsHidden );
            var valid = ( parameter is IValidatableParameter validatable ) ? SafelyFetchPropertyValue( () => validatable.IsValid ) : "n/a";
            var state = ( parameter is IRetrievalState retrievalState ) ? SafelyFetchPropertyValue( () => retrievalState.ParameterState ) : "n/a";

            return $"{SafelyFetchPropertyValue( () => parameter.Identifier )} [{parameter.GetType().Name}] Location={location} Instance={instance} " +
                   $"Value={intendedValue} Valid={valid} Disabled={disabled} Hidden={hidden} RetrievalState={state}";
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Methods
        ////////////////////////////////////////////////////////////////////////

        private static IEnumerable<IParameter> FindMatches( ISystemOptions systemOptions,
                                                            string pg,
                                                            string field,
                                                            string layoutLocation,
                                                            ParameterInstance instance )
        {
            // Preferred route - this understands array element proxies and the Property list.
            // It relies on the protocol map, so it is not guaranteed to succeed.
            IParameter directMatch = null;
            try
            {
                directMatch = systemOptions.GetParameter( pg, field, layoutLocation, instance );
            }
            catch ( Exception )
            {
                directMatch = null;
            }

            if ( directMatch != null )
            {
                return new[] { directMatch };
            }

            // Fallback - scan by name. Tolerates an unresolvable PG name and finds every
            // instance/location when the caller did not narrow the search.
            var candidates = new List<IParameter>();
            candidates.AddRange( SafeList( () => systemOptions.ParametersList?.Cast<IParameter>() ) );
            candidates.AddRange( SafeList( () => systemOptions.PropertyList ) );

            return candidates.Where( candidate => Matches( candidate, pg, field, layoutLocation, instance ) );
        }

        private static bool Matches( IParameter parameter,
                                     string pg,
                                     string field,
                                     string layoutLocation,
                                     ParameterInstance instance )
        {
            if ( !NamesMatch( SafeName( () => parameter.FieldName ), field ) )
            {
                return false;
            }

            if ( !string.IsNullOrEmpty( pg ) &&
                 !NamesMatch( SafeName( () => parameter.PGName ), pg ) )
            {
                return false;
            }

            if ( !string.IsNullOrEmpty( layoutLocation ) &&
                 !NamesMatch( SafeName( () => parameter.LayoutLocation ), layoutLocation ) )
            {
                return false;
            }

            if ( ( instance != ParameterInstance.None ) &&
                 ( SafeName( () => parameter.Instance.ToString() ) != instance.ToString() ) )
            {
                return false;
            }

            return true;
        }

        private static bool NamesMatch( string left, string right )
        {
            return string.Equals( Normalise( left ), Normalise( right ), StringComparison.OrdinalIgnoreCase );
        }

        private static string Normalise( string value )
        {
            if ( string.IsNullOrEmpty( value ) )
            {
                return string.Empty;
            }

            return new string( value.Where( char.IsLetterOrDigit ).ToArray() );
        }

        private static string SafeName( Func<string> getter )
        {
            try
            {
                return getter() ?? string.Empty;
            }
            catch ( Exception )
            {
                return string.Empty;
            }
        }

        private static IEnumerable<IParameter> SafeList( Func<IEnumerable<IParameter>> getter )
        {
            try
            {
                return getter() ?? Enumerable.Empty<IParameter>();
            }
            catch ( Exception )
            {
                return Enumerable.Empty<IParameter>();
            }
        }
        private static void AppendParameter( StringBuilder builder, IParameter parameter, int depth )
        {
            var pad = Indent( depth );

            builder.AppendLine( $"{pad}Type                     : {parameter.GetType().FullName}" );
            builder.AppendLine( $"{pad}Identifier               : {SafelyFetchPropertyValue( () => parameter.Identifier )}" );
            builder.AppendLine( $"{pad}PGName                   : {SafelyFetchPropertyValue( () => parameter.PGName )}" );
            builder.AppendLine( $"{pad}FieldName                : {SafelyFetchPropertyValue( () => parameter.FieldName )}" );
            builder.AppendLine( $"{pad}Instance                 : {SafelyFetchPropertyValue( () => parameter.Instance )}" );
            builder.AppendLine( $"{pad}LayoutLocation           : {SafelyFetchPropertyValue( () => parameter.LayoutLocation )}" );
            builder.AppendLine( $"{pad}Location                 : {SafelyFetchPropertyValue( () => parameter.Location )}" );

            AppendBaseParameterIdentity( builder, parameter, depth );

            builder.AppendLine( $"{pad}--- Value ---" );
            builder.AppendLine( $"{pad}SerialisedIntendedValue  : {SafelyFetchPropertyValue( () => parameter.SerialisedIntendedValue )}" );
            AppendParameterValue( builder, parameter, depth );

            builder.AppendLine( $"{pad}--- State ---" );
            builder.AppendLine( $"{pad}Maturity                 : {SafelyFetchPropertyValue( () => parameter.Maturity )}" );
            builder.AppendLine( $"{pad}IsDisabled               : {SafelyFetchPropertyValue( () => parameter.IsDisabled )}" );
            builder.AppendLine( $"{pad}IsHidden                 : {SafelyFetchPropertyValue( () => parameter.IsHidden )}" );
            AppendHiddenBreakdown( builder, parameter, depth );
            builder.AppendLine( $"{pad}Ignore                   : {SafelyFetchPropertyValue( () => parameter.Ignore )}" );
            builder.AppendLine( $"{pad}IsLocked                 : {SafelyFetchPropertyValue( () => parameter.IsLocked )}" );
            builder.AppendLine( $"{pad}LockedReason             : {SafelyFetchPropertyValue( () => parameter.LockedReason )}" );
            builder.AppendLine( $"{pad}IsLinkable               : {SafelyFetchPropertyValue( () => parameter.IsLinkable )}" );

            if ( parameter is IValidatableParameter validatable )
            {
                builder.AppendLine( $"{pad}IsValid                  : {SafelyFetchPropertyValue( () => validatable.IsValid )}" );
                builder.AppendLine( $"{pad}IntendedValueIsValid     : {SafelyFetchPropertyValue( () => validatable.IntendedValueIsValid )}" );
                builder.AppendLine( $"{pad}ValidationMethod         : {SafelyFetchPropertyValue( () => validatable.ValidationMethod )}" );
            }

            AppendBaseParameterConfiguration( builder, parameter, depth );
            AppendEnableConditions( builder, parameter, depth );
            AppendValidations( builder, parameter, depth );
            AppendRetrievalState( builder, parameter, depth );
            AppendArrayElements( builder, parameter, depth );
        }

        private static void AppendBaseParameterIdentity( StringBuilder builder, IParameter parameter, int depth )
        {
            var pad = Indent( depth );

            // PGN/FieldNum/Scope live on the concrete types rather than IParameter, and the
            // array element proxy is not a BaseParameter, so reach them reflectively.
            AppendMemberIfPresent( builder, parameter, "PGN", "PGN", pad );
            AppendMemberIfPresent( builder, parameter, "FieldNum", "FieldNum", pad );
            AppendMemberIfPresent( builder, parameter, "Scope", "Scope", pad );
            AppendMemberIfPresent( builder, parameter, "Key", "Key", pad );
            AppendMemberIfPresent( builder, parameter, "Index", "ArrayIndex", pad );
            AppendMemberIfPresent( builder, parameter, "ParentIdentifier", "ParentIdentifier", pad );
        }

        private static void AppendBaseParameterConfiguration( StringBuilder builder, IParameter parameter, int depth )
        {
            var pad = Indent( depth );

            builder.AppendLine( $"{pad}--- Configuration ---" );
            AppendMemberIfPresent( builder, parameter, "Default", "Default", pad );
            AppendMemberIfPresent( builder, parameter, "DisabledDefault", "DisabledDefault", pad );
            AppendMemberIfPresent( builder, parameter, "AutoCapture", "AutoCapture", pad );
        }

        private static void AppendHiddenBreakdown( StringBuilder builder, IParameter parameter, int depth )
        {
            var pad = Indent( depth );

            // IsHidden is derived from three private fields - report each
            // so that it is clear *why* a Parameter is hidden
            var isApplicable = GetPrivateMemberValue( parameter, "_isApplicable" );
            var isRelevant = GetPrivateMemberValue( parameter, "_isRelevant" );
            var hidden = GetPrivateMemberValue( parameter, "_hidden" );

            if ( ( isApplicable != null ) || ( isRelevant != null ) || ( hidden != null ) )
            {
                builder.AppendLine( $"{pad}  (IsApplicable={GetFormattedPropertyValue( isApplicable )}, IsRelevant={GetFormattedPropertyValue( isRelevant )}, ExplicitlyHidden={GetFormattedPropertyValue( hidden )})" );
            }
        }

        private static void AppendParameterValue( StringBuilder builder, IParameter parameter, int depth )
        {
            var pad = Indent( depth );

            if ( !( parameter is IEditableParameter editable ) )
            {
                builder.AppendLine( $"{pad}IntendedValue            : <parameter is not IEditableParameter>" );
                return;
            }

            IParameterValue value;
            try
            {
                value = editable.IntendedValue;
            }
            catch ( Exception ex )
            {
                builder.AppendLine( $"{pad}IntendedValue            : <error: {ex.GetType().Name}: {ex.Message}>" );
                return;
            }

            if ( value == null )
            {
                builder.AppendLine( $"{pad}IntendedValue            : <null>" );
                return;
            }

            builder.AppendLine( $"{pad}IntendedValue Type       : {value.GetType().FullName}" );
            builder.AppendLine( $"{pad}SerialisedValue          : {SafelyFetchPropertyValue( () => value.SerialisedValue )}" );
            builder.AppendLine( $"{pad}ValueIsValid             : {SafelyFetchPropertyValue( () => value.ValueIsValid )}" );
            builder.AppendLine( $"{pad}Units                    : {SafelyFetchPropertyValue( () => value.Units )}" );
            builder.AppendLine( $"{pad}FreeFormInputIsSupported : {SafelyFetchPropertyValue( () => value.FreeFormInputIsSupported )}" );
            builder.AppendLine( $"{pad}InputChoices             : {SafelyFetchPropertyValue( () => value.InputChoices )}" );

            if ( value is IScalarParameterValue scalar )
            {
                builder.AppendLine( $"{pad}Scalar Type              : {SafelyFetchPropertyValue( () => scalar.Type )}" );
                builder.AppendLine( $"{pad}Base Value               : {SafelyFetchPropertyValue( () => DescribeBaseValue( scalar ) )}" );
            }

            if ( value is ISingleFieldParameterValue singleField )
            {
                builder.AppendLine( $"{pad}IntendedPGFieldValue     : {SafelyFetchPropertyValue( () => singleField.IntendedPGFieldValue() )}" );
            }

            // Catch anything specific to the concrete value type that the interfaces do not expose
            AppendDeclaredProperties( builder, value, depth + 1 );
        }

        private static object DescribeBaseValue( IScalarParameterValue scalar )
        {
            var type = scalar.Type;
            if ( type == null )
            {
                return "<no Type>";
            }

            return scalar.TryGetBaseValue( type, out long baseValue ) ? (object) baseValue : "<TryGetBaseValue failed>";
        }

        private static void AppendDeclaredProperties( StringBuilder builder, object instance, int depth )
        {
            var pad = Indent( depth );
            var type = instance.GetType();

            var properties = type.GetProperties( BindingFlags.Public | BindingFlags.Instance | BindingFlags.DeclaredOnly )
                                 .Where( property => property.CanRead && ( property.GetIndexParameters().Length == 0 ) )
                                 .ToList();

            if ( properties.Count == 0 )
            {
                return;
            }

            builder.AppendLine( $"{pad}Declared on {type.Name}:" );
            foreach ( var property in properties )
            {
                builder.AppendLine( $"{pad}  {property.Name} = {SafelyFetchPropertyValue( () => property.GetValue( instance ) )}" );
            }
        }

        private static void AppendEnableConditions( StringBuilder builder, IParameter parameter, int depth )
        {
            var pad = Indent( depth );

            List<EnableCondition> conditions;
            try
            {
                conditions = parameter.EnableConditions;
            }
            catch ( Exception ex )
            {
                builder.AppendLine( $"{pad}EnableConditions         : <error: {ex.GetType().Name}: {ex.Message}>" );
                return;
            }

            if ( ( conditions == null ) || ( conditions.Count == 0 ) )
            {
                builder.AppendLine( $"{pad}EnableConditions         : <none>" );
                return;
            }

            builder.AppendLine( $"{pad}EnableConditions         : {conditions.Count}" );
            foreach ( var condition in conditions )
            {
                builder.AppendLine( $"{pad}  Method={SafelyFetchPropertyValue( () => condition.Method )} PG={SafelyFetchPropertyValue( () => condition.PG )} " +
                                    $"Field={SafelyFetchPropertyValue( () => condition.Field )} LayoutMetric={SafelyFetchPropertyValue( () => condition.LayoutMetric )} " +
                                    $"Values={SafelyFetchPropertyValue( () => condition.EnablingValues )} IsNecessary={SafelyFetchPropertyValue( () => condition.IsNecessary )} " +
                                    $"Override={SafelyFetchPropertyValue( () => condition.Override )} OverrideReason={SafelyFetchPropertyValue( () => condition.OverrideReason )} " +
                                    $"=> {SafelyFetchPropertyValue( () => condition.EvaluateCondition( parameter ) )}" );
            }
        }

        private static void AppendValidations( StringBuilder builder, IParameter parameter, int depth )
        {
            var pad = Indent( depth );

            if ( parameter is not IValidatableParameter validatable )
            {
                return;
            }

            List<ParameterValidation> validations;
            try
            {
                validations = validatable.ParameterValidations;
            }
            catch ( Exception ex )
            {
                builder.AppendLine( $"{pad}ParameterValidations     : <error: {ex.GetType().Name}: {ex.Message}>" );
                return;
            }

            if ( ( validations == null ) || ( validations.Count == 0 ) )
            {
                builder.AppendLine( $"{pad}ParameterValidations     : <none>" );
                return;
            }

            builder.AppendLine( $"{pad}ParameterValidations     : {validations.Count}" );
            foreach ( var validation in validations )
            {
                builder.AppendLine( $"{pad}  Method={SafelyFetchPropertyValue( () => validation.MethodName )} PG={SafelyFetchPropertyValue( () => validation.PG )} " +
                                    $"Field={SafelyFetchPropertyValue( () => validation.Field )} TargetValue={SafelyFetchPropertyValue( () => validation.TargetValue )} " +
                                    $"AllowOutOfRange={SafelyFetchPropertyValue( () => validation.AllowOutOfRange )}" );
            }
        }

        private static void AppendRetrievalState( StringBuilder builder, IParameter parameter, int depth )
        {
            if ( parameter is not IRetrievalState retrievalState )
            {
                return;
            }

            var pad = Indent( depth );
            builder.AppendLine( $"{pad}--- Retrieval ---" );
            builder.AppendLine( $"{pad}ParameterState           : {SafelyFetchPropertyValue( () => retrievalState.ParameterState )}" );

            IEnumerable<IPlacement> placements;
            try
            {
                placements = retrievalState.Placements?.ToList();
            }
            catch ( Exception ex )
            {
                builder.AppendLine( $"{pad}Placements               : <error: {ex.GetType().Name}: {ex.Message}>" );
                return;
            }

            if ( ( placements == null ) || !placements.Any() )
            {
                builder.AppendLine( $"{pad}Placements               : <none>" );
                return;
            }

            builder.AppendLine( $"{pad}Placements               : {placements.Count()}" );
            foreach ( var placement in placements )
            {
                builder.AppendLine( $"{pad}  Unit={SafelyFetchPropertyValue( () => placement.UnitLabel )} " +
                                    $"DesignReference={SafelyFetchPropertyValue( () => placement.DesignReference )} " +
                                    $"NodeNumber={SafelyFetchPropertyValue( () => placement.NodeNumber )} " +
                                    $"RetrievedValue={SafelyFetchPropertyValue( () => placement.RetrievedValue )}" );
            }
        }

        private static void AppendArrayElements( StringBuilder builder, IParameter parameter, int depth )
        {
            if ( parameter is not ArrayParameter arrayParameter )
            {
                return;
            }

            var pad = Indent( depth );
            var count = arrayParameter.Count;

            builder.AppendLine( $"{pad}--- Array Elements ---" );
            builder.AppendLine( $"{pad}Count                    : {count}" );
            builder.AppendLine( $"{pad}EncodedElementCount      : {SafelyFetchPropertyValue( () => arrayParameter.EncodedElementCount )}" );
            builder.AppendLine( $"{pad}Index Scope              : {SafelyFetchPropertyValue( () => arrayParameter.Index )}" );

            for ( int elementIndex = 0; elementIndex < count; elementIndex++ )
            {
                builder.AppendLine( $"{pad}  [{elementIndex}]" );

                ArrayParameter.ArrayElementProxy element;
                try
                {
                    element = arrayParameter.GetElementProxy( elementIndex );
                }
                catch ( Exception ex )
                {
                    builder.AppendLine( $"{pad}    <error: {ex.GetType().Name}: {ex.Message}>" );
                    continue;
                }

                if ( element == null )
                {
                    builder.AppendLine( $"{pad}    <null element proxy>" );
                    continue;
                }

                // Element proxies are never themselves arrays, so this does not recurse further.
                AppendParameter( builder, element, depth + 2 );
            }
        }

        private static void AppendMemberIfPresent( StringBuilder builder, object instance, string memberName, string label, string pad )
        {
            var property = instance.GetType().GetProperty( memberName, BindingFlags.Public | BindingFlags.Instance );
            if ( ( property == null ) || !property.CanRead || ( property.GetIndexParameters().Length != 0 ) )
            {
                return;
            }

            builder.AppendLine( $"{pad}{label.PadRight( 25 )}: {SafelyFetchPropertyValue( () => property.GetValue( instance ) )}" );
        }

        private static object GetPrivateMemberValue( object instance, string fieldName )
        {
            var type = instance.GetType();

            while ( type != null )
            {
                var field = type.GetField( fieldName, BindingFlags.Instance | BindingFlags.Public | BindingFlags.NonPublic | BindingFlags.DeclaredOnly );
                if ( field != null )
                {
                    try
                    {
                        return field.GetValue( instance );
                    }
                    catch ( Exception )
                    {
                        return null;
                    }
                }

                type = type.BaseType;
            }

            return null;
        }

        private static string Indent( int depth )
        {
            return new string( ' ', depth * _IndentWidth );
        }

        private static string DoOutput( StringBuilder builder )
        {
            var report = builder.ToString();
            Debug.WriteLine( report );
            return report;
        }
    }
}
