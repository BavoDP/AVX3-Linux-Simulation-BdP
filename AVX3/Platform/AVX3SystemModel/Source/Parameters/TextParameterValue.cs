using System;
using System.Linq;
using System.Diagnostics;
using System.Collections.Generic;

using HamJet.Data.Utilities;
using HamJet.Protocols.BaseProtocol;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class TextParameterValue : ObservableModelItem, IParameterValue
    {
        private string _intendedValue;
        private readonly int _maxLength;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public TextParameterValue( FieldMetadata field )
        {
            _maxLength = field.Count;
            _intendedValue = string.Empty;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string SerialisedValue
        {
            get => _intendedValue;
            set
            {
                if ( value is null )
                {
                    throw new ArgumentNullException( nameof( this.SerialisedValue ) );
                }
                Debug.Assert( !value.Contains( '\0' ) );

                string updateValue = value.Truncate( _maxLength );

                if ( _intendedValue != updateValue )
                {
                    _intendedValue = updateValue;
                    this.SignalPropertyChanged();
                }

                Debug.WriteLineIf( BaseParameter.Trace, $"TextParameter set IntendedValue='{_intendedValue}'" );
            }
        }

        public IEnumerable<InputChoice> InputChoices => Enumerable.Empty<InputChoice>();

        public bool ValueIsValid => true;

        public string Units => null;

        public bool FreeFormInputIsSupported => true;

        public bool EqualsRetrievedValue( string retrievedValue ) => this.SerialisedValue == retrievedValue;
    }
}
