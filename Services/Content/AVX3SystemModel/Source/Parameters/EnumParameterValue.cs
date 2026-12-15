using System;
using System.Xml;
using System.Linq;
using System.Diagnostics;
using System.Collections.Generic;

using HamJet.Data.Utilities;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class EnumParameterValue : ObservableModelItem, IParameterValue, IScalarParameterValue, ISingleFieldParameterValue
    {
        private Enum _intendedValue;
        private readonly List<(Enum EnumValue, string TextValue)> _allInputChoices;
        private readonly List<(Enum EnumValue, string TextValue)> _allowedInputChoices;
        private readonly Type _enumType;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public EnumParameterValue( Type enumType, XmlElement definition )
        {
            _intendedValue = Activator.CreateInstance( enumType ) as Enum;

            string disallowEnums = definition?.GetAttribute( "Disallow" );
            var disallowedSet = new HashSet<string>( disallowEnums.Split( ',' ) )
            {
                "Invalid"
            };

            var optionsSet = Enum.GetValues( enumType );

            _allInputChoices = optionsSet.Cast<Enum>()
                                         .Select( option => (option, option.ToString()) )
                                         .ToList();
            _allowedInputChoices = _allInputChoices.Where( option => !disallowedSet.Contains( option.TextValue ) )
                                                   .ToList();
            _enumType = enumType;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string SerialisedValue
        {
            get => _intendedValue.ToString();
            set
            {
                if ( string.IsNullOrEmpty( value ) )
                {
                    throw new ArgumentNullException( nameof( this.SerialisedValue ) );
                }

                var sanitisedValue = value.RemoveWhitespaceAndPunctuation();
                // When setting the intended value, we have to consider all choices, not just the allowed ones,
                // as the "disabled default" may legitimately be a disallowed value.
                var selectedChoice = _allInputChoices.FirstOrDefault( o => o.TextValue.RemoveWhitespaceAndPunctuation() == sanitisedValue );
                if ( selectedChoice != default && ( _intendedValue != selectedChoice.EnumValue ) )
                {
                    _intendedValue = selectedChoice.EnumValue;
                    this.SignalPropertyChanged();
                    this.SignalPropertyChanged( nameof( this.Value ) );
                    this.SignalPropertyChanged( nameof( this.BaseValue ) );
                }

                Debug.WriteLineIf( BaseParameter.Trace, $"EnumParameter set IntendedValue={_intendedValue}" );
            }
        }

        public Enum Value => _intendedValue;

        // InputChoices are generated from [Description()] attributes
        // They exclude any 'Disallow' values specified by the parameter definitions
        public IEnumerable<InputChoice> InputChoices => _allowedInputChoices.Select( e => new InputChoice( e.TextValue, "" ) );

        public long BaseValue => System.Convert.ToInt64( _intendedValue );

        public string Units => "";

        public bool ValueIsValid => true;

        public object IntendedPGFieldValue() => _intendedValue;

        public bool EqualsRetrievedValue( string retrievedValue ) => this.SerialisedValue == retrievedValue;

        public bool FreeFormInputIsSupported => false;

        public Type Type => _enumType;

        public bool TryGetBaseValue( Type type, out long baseValue )
        {
            baseValue = this.BaseValue;
            return ( type == _enumType );
        }
    }
}
