using System;
using System.Xml;
using System.Linq;
using System.Diagnostics;
using System.ComponentModel;
using System.Net;

using HamJet.Types.HJTypes;
using HamJet.Types.AVX3Types;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;

namespace HamJet.Models.SystemModels.AVX3
{
    public abstract class Parameter : BaseParameter, IEditableParameter
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Parameter( IParameterValue value, PGNumber pgn, FieldMetadata field, ParameterInstance instance,
                          ParameterScope scope, string layoutLocation, XmlElement definition,
                          bool isApplicable, bool isRelevant )
            : base( pgn, field, instance, scope, layoutLocation, definition, isApplicable, isRelevant )
        {
            this.IntendedValue = value;
            this.IntendedValue.PropertyChanged += HandleValuePropertyChanged;

            this.Location = Parameter.ConvertToPropulsionLineLocation( layoutLocation, preferUnknownOverNull: false );

            var defaultValue = definition.GetAttribute( "Default" );
            if ( !string.IsNullOrWhiteSpace( defaultValue ) ||
                 ( value is TextParameter ) )
            {
                value.SerialisedValue = defaultValue;
            }
            if ( !isApplicable || !isRelevant || IsHidden )
            {
                // The parameter is either not 'relevant', explicitly hidden, or outside the applicable package range,
                // set the disabled default, if there is one
                var disabledDefault = definition.GetAttribute( "DisabledDefault" );
                if ( !string.IsNullOrWhiteSpace( disabledDefault ) )
                {
                    this.SerialisedIntendedValue = disabledDefault;
                }
            }
        }

        private void HandleValuePropertyChanged( object sender, PropertyChangedEventArgs e )
        {
            if ( e.PropertyName == nameof( IParameterValue.SerialisedValue ) )
            {
                this.SignalPropertyChanged( nameof( this.SerialisedIntendedValue ) );
                this.SignalPropertyChanged( nameof( this.ParameterState ) );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public IParameterValue IntendedValue { get; }

        public override bool IsDisabled
        {
            get => _isDisabled;
            set
            {
                if ( _isDisabled != value )
                {
                    _isDisabled = value;
                    if ( _isDisabled )
                    {
                        // The parameter has just become disabled - use the DisabledDefault, or Default .. whatever we can really :-)
                        if ( !string.IsNullOrEmpty( this.DisabledDefault ) )
                        {
                            this.IntendedValue.SerialisedValue = this.DisabledDefault;
                        }
                        else if ( !string.IsNullOrEmpty( this.Default ) )
                        {
                            this.IntendedValue.SerialisedValue = this.Default;
                        }
                        Debug.WriteLine( $"Disabling {FieldName} {SerialisedIntendedValue} {DisabledDefault}" );
                    }
                    else
                    {
                        // This parameter has just become enabled - use the Default, if we have one
                        if ( !string.IsNullOrEmpty( this.Default ) )
                        {
                            this.IntendedValue.SerialisedValue = this.Default;
                        }
                    }
                    this.SignalPropertyChanged();
                }
            }
        }

        public override string SerialisedIntendedValue
        {
            get => this.IntendedValue.SerialisedValue;
            set => this.IntendedValue.SerialisedValue = value;
        }
        public override bool IntendedValueIsValid => this.IntendedValue.ValueIsValid;

        public PropulsionLineLocation? Location { get; }

        public bool IsLinkable => this.Location.IsValid();

        ///////////////////////////////////////////////////////////////////////
        // Private methods
        ///////////////////////////////////////////////////////////////////////
        protected override bool EqualsRetrievedValue( string retrievedValue ) => this.IntendedValue.EqualsRetrievedValue( retrievedValue );

    }

    public class NumericParameter : Parameter
    {
        private NumericParameterValue _numericValue;

        public NumericParameter( PGNumber pgn, FieldMetadata field, ParameterInstance instance,
                             ParameterScope scope, string layoutLocation, XmlElement definition,
                             bool isApplicable, bool isRelevant )
            : base( new NumericParameterValue( field.Type, field.Width, definition ), pgn, field, instance, scope, layoutLocation, definition, isApplicable, isRelevant )
        {
            _numericValue = this.IntendedValue as NumericParameterValue;
        }

        public double Value
        {
            get => ( this.IntendedValue as NumericParameterValue ).Value;
            set => ( this.IntendedValue as NumericParameterValue ).Value = value;
        }

        public bool IsInRange => _numericValue.IsInRange;

        public double Minimum => _numericValue.Minimum;

        public double NominalMinimum => _numericValue.NominalMinimum;

        public double Maximum => _numericValue.Maximum;

        public double NominalMaximum => _numericValue.NominalMaximum;

        public bool AtMax => _numericValue.AtMax;

        public bool AtMin => _numericValue.AtMin;

        public double Resolution => _numericValue.Resolution;

        public string Units => _numericValue.Units ?? string.Empty;

    }

    public class EnumParameter : Parameter
    {
        public EnumParameter( PGNumber pgn, FieldMetadata field, ParameterInstance instance,
                             ParameterScope scope, string layoutLocation, XmlElement definition,
                             bool isApplicable, bool isRelevant )
            : base( new EnumParameterValue( field.Type, definition ), pgn, field, instance, scope, layoutLocation, definition, isApplicable, isRelevant )
        {
        }

        public Enum Value
        {
            get => ( this.IntendedValue as EnumParameterValue ).Value;
        }
    }

    public class BoolParameter : Parameter
    {
        public BoolParameter( PGNumber pgn, FieldMetadata field, ParameterInstance instance,
                              ParameterScope scope, string layoutLocation, XmlElement definition,
                              bool isApplicable, bool isRelevant )
            : base( new BoolParameterValue( definition ), pgn, field, instance, scope, layoutLocation, definition, isApplicable, isRelevant )
        {
        }

        public bool Value
        {
            get => ( this.IntendedValue as BoolParameterValue ).Value;
            set => ( this.IntendedValue as BoolParameterValue ).Value = value;
        }
    }

    public class IPAddressParameter : Parameter
    {
        public IPAddressParameter( PGNumber pgn, FieldMetadata field, ParameterInstance instance,
                              ParameterScope scope, string layoutLocation, XmlElement definition,
                              bool isApplicable, bool isRelevant )
            : base( new IPAddressParameterValue( definition ), pgn, field, instance, scope, layoutLocation, definition, isApplicable, isRelevant )
        {
            if ( ( field.Count != 4 ) && ( field.Count != 1 ) )
            {
                throw new InvalidOperationException( $"{nameof( IPAddressParameter )}: Assigned to Field with an incorrect count" );
            }
        }

        // Legacy support for IP Addresses sent as byte arrays
        public bool AssignRetrievedValue( DesignReference designReference, uint nodeNumber, int index, string retrievedValue )
        {
            if ( index >= 4 || !byte.TryParse( retrievedValue, out byte value ) )
            {
                return false;
            }

            var key = PlacedParameter.CreateKey( designReference, nodeNumber );
            if ( _placements.TryGetValue( key, out var placedParameter ) )
            {
                // We need to preserve any existing valid values (as this will be updated one byte at a time),
                // but also need to handle the case where we're starting from an invalid value, and being updated with a valid one.
                // Fortunately, all well-formed IPv4 Addresses are valid, so as long as the result of this function is always well-formed,
                // we can safely throw away whatever we have if it is not well formed.
                // It should not be possible for ANY call that passes the validation above to make a valid IP Address invalid.
                var bytes = new byte[] { 0, 0, 0, 0 };
                if ( IPAddress.TryParse( placedParameter.RetrievedValue, out IPAddress address ) )
                {
                    bytes = address.GetAddressBytes();
                }
                // else leave at 0.0.0.0 to then be filled in
                if ( value != bytes[index] )
                {
                    bytes[index] = value;
                    placedParameter.RetrievedValue = new IPAddress( bytes ).ToString();
                    this.SignalPropertyChanged( nameof( this.ParameterState ) );
                }
                return true;
            }
            else
            {
                return false;
            }
        }
    }

    public class TextParameter : Parameter
    {
        public TextParameter( PGNumber pgn, FieldMetadata field, ParameterInstance instance,
                             ParameterScope scope, string layoutLocation, XmlElement definition,
                             bool isApplicable, bool isRelevant )
            : base( new TextParameterValue( field ), pgn, field, instance, scope, layoutLocation, definition, isApplicable, isRelevant )
        {
        }

        public string Value
        {
            get => ( this.IntendedValue as TextParameterValue ).SerialisedValue;
            set => ( this.IntendedValue as TextParameterValue ).SerialisedValue = value;
        }
    }

}
