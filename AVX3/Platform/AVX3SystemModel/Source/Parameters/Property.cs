using System;
using System.Xml;
using System.Linq;
using System.Diagnostics;
using System.Collections.Generic;

using HamJet.Data.Utilities;
using HamJet.Types.HJTypes;
using System.ComponentModel;

namespace HamJet.Models.SystemModels.AVX3
{
    public abstract class BaseProperty : Support.ObservableModelItem, IEditableParameter
    {
        protected const bool _Trace = false;

        private bool _isDisabled = false;
        private bool _isLocked = false;
        private string _lockedReason = string.Empty;
        private bool _isApplicable = true;

        public event EventHandler EditCompletedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public BaseProperty( string fieldName, string layoutLocation, XmlElement definition, ParameterScope scope )
        {
            this.FieldName = fieldName;
            this.LayoutLocation = layoutLocation;

            this.DisabledDefault = definition.GetAttribute( "DisabledDefault" );
            this.Default = definition.GetAttribute( "Default" );

            this.Location = Parameter.ConvertToPropulsionLineLocation( layoutLocation, preferUnknownOverNull: false );

            EnableCondition.PopulateConditions( this.EnableConditions, definition, scope, this.Instance );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string PGName => string.Empty;

        public string FieldName { get; }

        public string LayoutLocation { get; }

        public string Identifier => $"{this.PGName}_{this.FieldName}_{this.Instance}";

        public ParameterMaturity Maturity { get; set; } = ParameterMaturity.Default;

        // Instance not (currently) supported by properties
        public ParameterInstance Instance => ParameterInstance.None;

        public IParameterValue IntendedValue { get; protected set; }

        public string SerialisedIntendedValue
        {
            get => this.IntendedValue.SerialisedValue;
            set => this.IntendedValue.SerialisedValue = value;
        }

        public bool IsLocked
        {
            get => _isLocked;
            set
            {
                _isLocked = value;
                this.SignalPropertyChanged();
                this.SignalPropertyChanged( nameof( this.LockedReason ) );
            }
        }

        public string LockedReason
        {
            get
            {
                if ( string.IsNullOrEmpty( _lockedReason ) )
                {
                    return this.IsLocked ? "Locked" : "Unlocked";
                }
                else
                {
                    return _lockedReason;
                }
            }
            set
            {
                _lockedReason = value;
                base.SignalPropertyChanged();
            }
        }

        public bool IsHidden => !_isApplicable;

        public bool Ignore => false;

        public string Units => this.IntendedValue.Units;

        public IEnumerable<InputChoice> InputChoices => this.IntendedValue.InputChoices;

        public bool IsDisabled
        {
            get => _isDisabled;
            set
            {
                if ( _isDisabled != value )
                {
                    _isDisabled = value;
                    if ( _isDisabled )
                    {
                        // The property has just become disabled - use the DisabledDefault, or Default .. whatever we can really :-)
                        if ( !string.IsNullOrEmpty( this.DisabledDefault ) )
                        {
                            this.SerialisedIntendedValue = this.DisabledDefault;
                        }
                        else if ( !string.IsNullOrEmpty( this.Default ) )
                        {
                            this.SerialisedIntendedValue = this.Default;
                        }
                    }
                    else
                    {
                        // This property has just become enabled - use the Default, if we have one
                        if ( !string.IsNullOrEmpty( this.Default ) )
                        {
                            this.SerialisedIntendedValue = this.Default;
                        }
                    }
                    this.SignalPropertyChanged();
                }
            }
        }

        public List<EnableCondition> EnableConditions { get; } = new List<EnableCondition>();

        public string Default { get; set; } = string.Empty;

        public string DisabledDefault { get; } = string.Empty;

        public PropulsionLineLocation? Location { get; }

        public bool IsLinkable => this.Location.IsValid();

        ///////////////////////////////////////////////////////////////////////
        // Public Methods
        ///////////////////////////////////////////////////////////////////////
        public void SetApplicable( bool applicable )
        {
            if ( _isApplicable != applicable )
            {
                if ( !applicable )
                {
                    // Parameter is being made non-applicable - apply the disabled default, if there is one
                    if ( !string.IsNullOrWhiteSpace( this.DisabledDefault ) )
                    {
                        this.SerialisedIntendedValue = this.DisabledDefault;
                    }
                }
                _isApplicable = applicable;
            }
        }

        public void SignalEditCompleted()
        {
            this.EditCompletedHandler?.Invoke( this, EventArgs.Empty );
        }

        ///////////////////////////////////////////////////////////////////////
        // Protected Methods
        ///////////////////////////////////////////////////////////////////////
        protected void HandleValuePropertyChanged( object sender, PropertyChangedEventArgs e )
        {
            if ( e.PropertyName == nameof( IParameterValue.SerialisedValue ) )
            {
                this.SignalPropertyChanged( nameof( this.SerialisedIntendedValue ) );
            }
        }
    }

    public class EnumProperty : BaseProperty
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public EnumProperty( string fieldName, string layoutLocation, XmlElement definition, ParameterScope scope ) :
            base( fieldName, layoutLocation, definition, scope )
        {
            var typeName = definition.GetAttribute( "Type" );
            Type type = null;
            if ( typeName.Contains( "." ) )
            {
                // Assume type is fully qualified and use as-is
                type = Type.GetType( typeName );
            }
            // Try HJ Types
            if ( type is null )
            {
                type = Type.GetType( $"HamJet.Types.HJTypes.{typeName}, HamJet.Types.HJ.v1" );
            }
            // Try AVX3Types Types
            if ( type is null )
            {
                type = Type.GetType( $"HamJet.Types.AVX3Types.{typeName}, HamJet.Types.AVX3.v2" );
            }

            this.IntendedValue = new EnumParameterValue( type, definition );
            this.IntendedValue.PropertyChanged += this.HandleValuePropertyChanged;
        }

        public Enum Value => ( this.IntendedValue as EnumParameterValue ).Value;

    }

    public class BoolProperty : BaseProperty, IParameter
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public BoolProperty( string fieldName, string layoutLocation, XmlElement definition, ParameterScope scope ) :
            base( fieldName, layoutLocation, definition, scope )
        {
            this.IntendedValue = new BoolParameterValue( definition );
            this.IntendedValue.PropertyChanged += this.HandleValuePropertyChanged;
        }

        public bool Value
        {
            get => ( this.IntendedValue as BoolParameterValue ).Value;

            set => ( this.IntendedValue as BoolParameterValue ).Value = value;
        }
    }

    public class NumericProperty : BaseProperty
    {
        private NumericParameterValue _numericValue;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public NumericProperty( string fieldName, string layoutLocation, XmlElement definition, ParameterScope scope ) :
            base( fieldName, layoutLocation, definition, scope )
        {
            var typeName = definition.GetAttribute( "Type" );
            // Assume type is fully qualified and use as-is
            Type type = Type.GetType( typeName );
            // Try HJ Types
            type ??= Type.GetType( $"HamJet.Types.HJTypes.{typeName}, HamJet.Types.HJ.v1" );
            // Try AVX3Types Types
            type ??= Type.GetType( $"HamJet.Types.AVX3Types.{typeName}, HamJet.Types.AVX3.v2" );

            //PENDING: primitive types with width not yet supported for NumericProperty - add as required
            _numericValue = new NumericParameterValue( type, 0, definition );
            this.IntendedValue = _numericValue;
            this.IntendedValue.PropertyChanged += this.HandleValuePropertyChanged;
        }

        public bool IsInRange => _numericValue.IsInRange;

        public double Minimum => _numericValue.Minimum;

        public double NominalMinimum => _numericValue.NominalMinimum;

        public double Maximum => _numericValue.Maximum;

        public double NominalMaximum => _numericValue.NominalMaximum;

    }
}
