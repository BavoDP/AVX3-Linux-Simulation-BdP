using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Linq;
using System.Xml;

using HamJet.Data.Utilities;
using HamJet.Types.HJTypes;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    // Properties only exist as local data, they do not make it to the boat, and do not need or have PGs
    public class SetterProperty : ObservableModelItem, IEditableParameter
    {
        public class SetterPropertyValue : ObservableModelItem, IParameterValue
        {
            private string _serialisedValue = "NotFitted";

            public SetterPropertyValue( IEnumerable<InputChoice> inputChoices )
            {
                this.InputChoices = inputChoices.ToList();
            }

            public string SerialisedValue
            {
                get => _serialisedValue;

                set
                {
                    _serialisedValue = value;
                    this.SignalPropertyChanged();
                }
            }

            // Properties are always valid (which is to say invalid is not supported ... yet)
            public bool ValueIsValid => true;

            public IEnumerable<InputChoice> InputChoices { get; }

            public string Units => null;

            public bool FreeFormInputIsSupported => false;

            public bool EqualsRetrievedValue( string retrievedValue )
            {
                throw new NotImplementedException();
            }
        }

        private bool _isDisabled = false;
        private bool _isLocked = false;
        private string _lockedReason = string.Empty;

        public event EventHandler EditCompletedHandler;

        public SetterProperty( string fieldName, string layoutLocation, IEnumerable<InputChoice> inputChoices, XmlElement definition, ParameterScope scope,
                               string setterCategory = "", ParameterInstance instance = ParameterInstance.None )
        {
            this.FieldName = fieldName;
            this.LayoutLocation = layoutLocation;
            this.SetterCategory = EnumHelpers.DeserialiseValueName<SetterCategory>( setterCategory );
            this.Instance = instance;
            this.IntendedValue = new SetterPropertyValue( inputChoices );
            this.DisabledDefault = definition.GetAttribute( "DisabledDefault" );
            this.Default = definition.GetAttribute( "Default" );

            this.IntendedValue.PropertyChanged += this.HandleValuePropertyChanged;

            this.Location = Parameter.ConvertToPropulsionLineLocation( layoutLocation, preferUnknownOverNull: false );

            EnableCondition.PopulateConditions( this.EnableConditions, definition, scope, this.Instance );
        }

        public IParameterValue IntendedValue { get; }

        public string PGName => string.Empty;

        public string FieldName { get; }

        public string LayoutLocation { get; }

        public string Identifier => $"{this.PGName}_{this.FieldName}_{this.Instance}";

        public SetterCategory SetterCategory { get; }

        public string SerialisedIntendedValue
        {
            get => this.IntendedValue.SerialisedValue;
            set => this.IntendedValue.SerialisedValue = value;
        }

        public ParameterMaturity Maturity { get; set; } = ParameterMaturity.Default;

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
        public bool IsHidden => false;

        public bool Ignore => false;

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
                        // The parameter has just become disabled - use the DisabledDefault, or Default .. whatever we can really :-)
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
                        // This parameter has just become enabled - use the Default, if we have one
                        if ( !string.IsNullOrEmpty( this.Default ) )
                        {
                            this.SerialisedIntendedValue = this.Default;
                        }
                    }
                    this.SignalPropertyChanged();
                }
            }
        }

        public ParameterInstance Instance { get; }

        public List<EnableCondition> EnableConditions { get; } = new List<EnableCondition>();

        public string Default { get; set; } = string.Empty;

        public string DisabledDefault { get; set; } = string.Empty;

        public PropulsionLineLocation? Location { get; }

        public bool IsLinkable => this.Location.IsValid();

        public void SignalEditCompleted()
        {
            this.EditCompletedHandler?.Invoke( this, EventArgs.Empty );
        }

        private void HandleValuePropertyChanged( object sender, PropertyChangedEventArgs e )
        {
            if ( e.PropertyName == nameof( IParameterValue.SerialisedValue ) )
            {
                this.SignalPropertyChanged( nameof( this.SerialisedIntendedValue ) );
            }
        }
    }
}
