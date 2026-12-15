using System;
using System.Xml;
using System.Linq;
using System.Diagnostics;
using System.Collections.Generic;

using HamJet.Data.Utilities;
using HamJet.Types.HJTypes;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    using static EnumHelpers;

    public class NumericParameterValue : ObservableModelItem, IParameterValue, IScalarParameterValue, ISingleFieldParameterValue
    {
        private readonly BaseNumericType _intendedValue;
        private readonly Type _type;
        private bool _isValid = false;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public NumericParameterValue( Type type, byte typeWidth, XmlElement definition )
        {
            _type = type;
            _intendedValue = type.IsPrimitive ? new PrimitiveNumericType( type, typeWidth )
                                              : Activator.CreateInstance( type ) as BaseNumericType;

            // Handle Min/Max attributes
            string minString = definition?.GetAttribute( "Min" );
            string maxString = definition?.GetAttribute( "Max" );
            double minimumOverride = double.MinValue;
            double maximumOverride = double.MaxValue;

            if ( !string.IsNullOrEmpty( minString ) )
            {
                if ( double.TryParse( minString, out double min ) )
                {
                    minimumOverride = min;
                }
            }
            this.Minimum = Math.Max( _intendedValue.Minimum, minimumOverride );
            if ( !string.IsNullOrEmpty( maxString ) )
            {
                if ( double.TryParse( maxString, out double max ) )
                {
                    maximumOverride = max;
                }
            }
            this.Maximum = Math.Min( _intendedValue.Maximum, maximumOverride );

            // Handle AllowEnums & AllowValues attributes
            string allowEnums = definition?.GetAttribute( "AllowEnums" );
            string allowValues = definition?.GetAttribute( "AllowValues" );
            Type enumType = type.GetNestedType( "Values" );

            if ( !string.IsNullOrEmpty( allowEnums ) && enumType != null )
            {
                this.AllowedEnums = allowEnums.Split( ',' )
                                              .Select( s => s.RemoveWhitespace() )
                                              .Where( s => IsEnumValueName( s, enumType ) )
                                              .Select( s => EnumValue( s, enumType ) )
                                              .Select( e => (System.Convert.ToInt64( e ), e, GetEnumDescriptionText( enumType, e )) );
            }
            if ( !string.IsNullOrEmpty( allowValues ) )
            {
                this.AllowedValues = allowValues.Split( ',' )
                                                .Select( s => s.RemoveWhitespace() )
                                                .Where( s => int.TryParse( s, out int result ) );
            }
        }

        public IEnumerable<InputChoice> InputChoices => ( this.AllowedEnums.Select( e => e.Description )
                                                                           .Union( this.AllowedValues ?? Enumerable.Empty<string>() ) )
                                                              .Select( value => new InputChoice( value, "" ) );

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string SerialisedValue
        {
            get => _intendedValue.SerialisedValue;
            set
            {
                if ( string.IsNullOrEmpty( value ) )
                {
                    throw new ArgumentNullException( nameof( this.SerialisedValue ) );
                }

                var normalisedValue = this.NormaliseEnumName( value );

                if ( _intendedValue.SerialisedValue != normalisedValue )
                {
                    _intendedValue.SerialisedValue = normalisedValue;
                    this.SignalPropertyChanged();
                }
                Debug.WriteLineIf( BaseParameter.Trace, $"NumericParameter set IntendedValue={normalisedValue}" );
            }
        }

        public string Units => _intendedValue.Units;

        public long BaseValue => _intendedValue.BaseValue;

        public double Value
        {
            get => _intendedValue.Value;
            set
            {
                _intendedValue.Value = value;
                this.SignalPropertyChanged();
                this.SignalPropertyChanged( nameof( this.SerialisedValue ) );
                this.SignalPropertyChanged( nameof( this.BaseValue ) );
                this.SignalPropertyChanged( nameof( this.ValueIsValid ) );
            }
        }

        public bool IsInRange => ( _intendedValue.Value <= this.Maximum &&
                                   _intendedValue.Value >= this.Minimum );

        public double Minimum { get; }

        public double NominalMinimum => _intendedValue.NominalMinimum;

        public double Maximum { get; }

        public double NominalMaximum => _intendedValue.NominalMaximum;

        public bool AtMax => ( this.Value >= this.Maximum );

        public bool AtMin => ( this.Value <= this.Minimum );

        public double Resolution => _intendedValue.Resolution;

        public IEnumerable<(long BaseValue, Enum EnumValue, string Description)> AllowedEnums { get; } = Enumerable.Empty<(long, Enum, string)>();

        // this AllowedValues property may return null, indicating the Numeric Minimum and Maximum
        // are in play (this is the most usual case)
        // If not null, then the _only_ allowable selections are AllowedEnums + AllowedValues
        public IEnumerable<string> AllowedValues { get; } = null;

        public bool IsValid
        {
            get => _isValid;
            set
            {
                _isValid = value;
                this.SignalPropertyChanged();
            }
        }

        public bool ValueIsValid
        {
            get
            {
                bool valueIsValid = false;


                if ( this.AllowedEnums.Select( a => a.BaseValue )
                                      .Contains( _intendedValue.BaseValue ) )
                {
                    // It's one of our allowed Enums
                    valueIsValid = true;
                }
                else if ( this.AllowedValues is null )
                {
                    // Min and Max are at play, check them
                    valueIsValid = ( ( this.Minimum <= _intendedValue.Value ) &&
                                     ( _intendedValue.Value <= this.Maximum ) );

                    // invalidate if the value isn't a multiple of the resolution,
                    // even if it's inside the min<->max range
                    if ( valueIsValid &&
                         ( this.IntendedPGFieldValue() is BaseNumericType numericType ) &&
                         !numericType.ValueIsResolute() )
                    {
                        valueIsValid = false;
                    }
                }
                else
                {
                    valueIsValid = this.AllowedValues.Contains( _intendedValue.SerialisedValue );
                }

                return valueIsValid;
            }
        }

        public bool FreeFormInputIsSupported => this.AllowedValues == null;

        public Type Type => _type;

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public object IntendedPGFieldValue()
        {
            // Return a copy of _intendedValue because callers shouldn't be using this method to change the parameter value
            if ( _type.IsPrimitive )
            {
                var value = System.Convert.ChangeType( _intendedValue.BaseValue, _type );
                return value;
            }
            else
            {
                var value = Activator.CreateInstance( _type ) as BaseNumericType;
                value.SerialisedValue = _intendedValue.SerialisedValue;
                return value;
            }
        }

        public bool EqualsRetrievedValue( string retrievedValue )
        {
            bool isEqual = false;

            if ( long.TryParse( retrievedValue, out long retrievedInt ) &&
                 this.AllowedEnums.Any( option => ( option.BaseValue == retrievedInt ) && ( this.SerialisedValue == option.EnumValue.ToString() ) ) )
            {
                // If there's any AllowedEnums that our retrievedValue matches, that is a match
                isEqual = true;
            }
            else if ( double.TryParse( retrievedValue, out double retrievedDouble ) &&
                      double.TryParse( this.SerialisedValue, out double intendedDouble )
)
            {
                // If both values are equal numerically, this is a match
                // Cast to decimal to eliminate float precision issues, see http://hamctl/trac/ticket/10866:
                isEqual = ( (decimal)retrievedDouble == (decimal)intendedDouble );
            }
            else
            {
                // No match yet - just try and match the string
                isEqual = ( this.SerialisedValue == retrievedValue );
            }

            return isEqual;
        }

        public bool TryGetBaseValue( Type type, out long baseValue )
        {
            baseValue = this.BaseValue;
            if ( type == _type )
            {
                return true;
            }
            else
            {
                // Special handling: We need to allow GainTremendouslyHighLonger Parameters to be converted to GainSuperHighLong,
                // for backwards compatibility where we have changed the type of the NumericParameterValue, but haven't changed
                // (because we can't) the type of the Legacy Measurement.
                // Same with ThrustTremendouslyHighLonger - ThrustLong and TorqueTremendouslyHighLonger - ThrustLong below.
                if ( ( type == typeof( GainSuperHighLong ) ) &&
                     ( _type == typeof( GainTremendouslyHighLonger ) ) )
                {
                    baseValue = Types.HJTypes.Convert.ToGainSuperHighLong( (GainTremendouslyHighLonger)IntendedPGFieldValue() ).BaseValue;
                    return true;
                }
                else if ( ( type == typeof( ThrustLong ) ) &&
                          ( _type == typeof( ThrustTremendouslyHighLonger ) ) )
                {
                    baseValue = Types.HJTypes.Convert.ToThrustLong( (ThrustTremendouslyHighLonger)IntendedPGFieldValue() ).BaseValue;
                    return true;
                }
                else if ( ( type == typeof( ThrustLong ) ) &&
                          ( _type == typeof( TorqueTremendouslyHighLonger ) ) )
                {
                    baseValue = Types.HJTypes.Convert.ToThrustLong( (TorqueTremendouslyHighLonger)IntendedPGFieldValue() ).BaseValue;
                    return true;
                }
                return false;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////

        // Enum entries may contain spaces in the Types definitions (eg "XCI 1")
        // We need to normalise for spacing differences betwee Types, Parameter Definitions,
        // and existing values in SystemOptions files.
        // eg "XCI 1" vs "XCI1" : gets interpreted as 1 instead of 208 by BaseNumericType.BaseValue
        // See: http://hamctl/trac/ticket/10823
        private string NormaliseEnumName( string value )
        {
            var strippedValue = value.RemoveWhitespace();

            // Find a matching enum value that matches the value with no spaces
            return this.AllowedEnums.Any( e => e.EnumValue.ToString() == strippedValue ) ? strippedValue : value;
        }
    }
}