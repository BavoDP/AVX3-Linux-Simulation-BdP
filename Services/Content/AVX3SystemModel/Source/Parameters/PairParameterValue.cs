using System;
using System.Xml;
using System.Linq;
using System.Collections.Generic;

using HamJet.Data.Utilities;
using HamJet.Types.HJTypes;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    using static EnumHelpers;

    public class PairParameterValue : ObservableModelItem, IParameterValue, ISingleFieldParameterValue
    {
        private NumericParameterValue[] _intendedValues;
        private readonly Type _type;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PairParameterValue( Type type, byte width, XmlElement definition )
        {
            _type = type;
            var fields = type.GetFields();
            if ( fields.Length != 2 )
            {
                throw new InvalidOperationException( $"A Pair must be made up of a Type with exactly 2 fields. {type.Name} has {fields.Length} fields." );
            }
            _intendedValues = fields.Select( f => new NumericParameterValue( f.FieldType, width, definition ) ).ToArray();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string SerialisedValue
        {
            // Requires the Pair Type to implement the SerialisedValue extension method:
            get => StructExtensions.SerialisedValue( this.IntendedPGFieldValue() as dynamic );
            set
            {
                // Guaranteed to get 2 tokens out if TryParse returns true, so Zip will always work.
                if ( TryParseSerialisedValue( value, out var tokens ) )
                {
                    foreach ( var (intendedValue, token) in Enumerable.Zip( _intendedValues, tokens, (i, t ) => (i, t) ) )
                    {
                        intendedValue.SerialisedValue = token;
                    }
                }
                else
                {
                    // 0, 1, or more than 2 Tokens, set to Error behind the scenes so that the user knows to finish entering
                    // a valid Pair. Assumes "Error" is a possible Serialised Value for both Types in the Pair.
                    foreach ( var intendedValue in _intendedValues )
                    {
                        intendedValue.SerialisedValue = "Error";
                    }
                }
            }
        }

        public bool ValueIsValid => _intendedValues.All( i => i.ValueIsValid );

        // We pass the same Allowed Enums to both, so 1) the Allowed Enums must be common to both Types in a Pair,
        // and 2) we can just use the first set as they should be identical. Enums are applied as a single value, applying to both
        // points. This is to avoid needing "NotFitted:NotFitted" when a simple "Not Fitted" will do.
        public IEnumerable<InputChoice> InputChoices => _intendedValues[0].InputChoices;

        // Spacing results in " A / B" as Units are usually space-prefixed
        public string Units => string.Join( " /", _intendedValues.Select( i => i.Units ) );

        public bool FreeFormInputIsSupported => true;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public bool EqualsRetrievedValue( string retrievedValue )
        {
            return TryParseSerialisedValue( retrievedValue, out var result ) &&
                Enumerable.Zip( _intendedValues, result, ( i, r ) => i.EqualsRetrievedValue( r ) )
                .All( x => x );
        }

        public object IntendedPGFieldValue()
        {
            var result = Activator.CreateInstance( _type );
            var intendedValues = _intendedValues.Select( i => i.IntendedPGFieldValue() );
            var fields = _type.GetFields();
            // The number of intendedValues always matches the Type's Fields:
            foreach ( var (intendedValue, field) in Enumerable.Zip( intendedValues, fields, ( a, b ) => (a, b) ) )
            {
                field.SetValue( result, intendedValue );
            }
            return result;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private bool TryParseSerialisedValue( string value, out IEnumerable<string> result )
        {
            // This must be consistent with the SerialisedValue extension method.
            result = SplitTokens( value );
            if ( result.Count() == 2 )
            {
                return true;
            }
            else if ( ( result.Count() == 1 ) && !double.TryParse( result.First(), out var _ ) )
            {
                // A single, non-numeric value is treated internally as applying to both it may have been created via SerialisedValue consolidation.
                result = result.Append( result.First() );
                return true;
            }
            else
            {
                return false;
            }
        }

        private bool IsAllowedEnumValue( string value ) => _intendedValues[0].AllowedEnums.Any( option => value == option.EnumValue.ToString() );

        private static IEnumerable<string> SplitTokens( string value ) =>
            value.Split( ':' )
            .Select( s => s.RemoveWhitespaceAndPunctuationExcept( '.' ) )
            .Where( s => !string.IsNullOrEmpty( s ) );
    }
}

