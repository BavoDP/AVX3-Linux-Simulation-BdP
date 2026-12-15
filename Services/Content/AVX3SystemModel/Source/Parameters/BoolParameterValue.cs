using System;
using System.Xml;
using System.Linq;
using System.Diagnostics;
using System.Collections.Generic;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class BoolParameterValue : ObservableModelItem, IParameterValue, IScalarParameterValue, ISingleFieldParameterValue
    {
        // 0 for False/FalseAlias, 1 for True/TrueAlias. This value is also an index into _inputChoices
        private int _intendedValue = 0;
        private readonly string[] _inputChoices;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public BoolParameterValue( XmlElement definition )
        {
            var falseAlias = definition?.GetAttribute( "FalseAlias" );
            var falseDescription = string.IsNullOrEmpty( falseAlias ) ? "False" : falseAlias;

            var trueAlias = definition?.GetAttribute( "TrueAlias" );
            var trueDescription = string.IsNullOrEmpty( trueAlias ) ? "True" : trueAlias;

            _inputChoices = new string[2]
            {
                falseDescription,
                trueDescription
            };
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string SerialisedValue
        {
            get => _inputChoices[_intendedValue];
            set
            {
                // Accept True/False always
                if ( bool.TryParse( value, out bool boolValue ) )
                {
                    _intendedValue = boolValue ? 1 : 0;
                    this.SignalPropertyChanged();
                }
                else
                {   // Otherwise lookup our aliases
                    var proposedOption = Array.IndexOf( _inputChoices, value );
                    if ( proposedOption != -1 )
                    {
                        _intendedValue = proposedOption;
                        this.SignalPropertyChanged();
                    }
                }

                Debug.WriteLineIf( BaseParameter.Trace, $"BoolParameter set IntendedValue={_intendedValue}" );
            }
        }

        public IEnumerable<InputChoice> InputChoices => _inputChoices.Select( value => new InputChoice( value, "" ) );

        public long BaseValue => _intendedValue;

        public bool Value
        {
            get => _intendedValue != 0;

            set
            {
                _intendedValue = value ? 1 : 0;
                this.SignalPropertyChanged();
                this.SignalPropertyChanged( nameof( this.SerialisedValue ) );
                this.SignalPropertyChanged( nameof( this.BaseValue ) );
            }
        }

        public bool ValueIsValid => true;

        public string Units => "";

        public bool FreeFormInputIsSupported => false;

        public Type Type => typeof( bool );

        public object IntendedPGFieldValue() => (bool)( _intendedValue != 0 );

        public bool EqualsRetrievedValue( string retrievedValue )
        {
            return this.SerialisedValue == retrievedValue;
        }

        public bool TryGetBaseValue( Type type, out long baseValue )
        {
            baseValue = this.BaseValue;
            return ( type == typeof( bool ) );
        }
    }
}
