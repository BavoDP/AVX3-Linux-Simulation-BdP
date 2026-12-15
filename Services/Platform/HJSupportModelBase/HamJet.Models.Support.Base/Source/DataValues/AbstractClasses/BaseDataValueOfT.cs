using System.Xml.Serialization;

namespace HamJet.Models.Support
{
    public abstract class BaseDataValue<T> : BaseDataValue
    {
        protected T _value;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public BaseDataValue()
            : base()
        {
            _value = default( T );
        }

        public BaseDataValue( T initialValue )
            : base()
        {
            _value = initialValue;
        }

        /// <summary>
        /// Deep copy constructor, with optional isOwnedByPLSRepo and isRetrieved overrides
        /// </summary>
        public BaseDataValue( BaseDataValue<T> source, bool? isOwnedByPLSRepo = null, bool ? isRetrieved = null )
            : base( source, isOwnedByPLSRepo, isRetrieved )
        {
            this.Value = source.Value;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlAttribute( "Value" )]
        public string SerialisedValue
        {
            get => $"{_value}";

            set => this.AssignSerialisedValue( value );
        }

        [XmlIgnore()]
        public virtual T Value
        {
            get => _value;

            set
            {
                this.AssignValue( value );

                this.IsDefault = false;
            }
        }

        [XmlIgnore()]
        public override string ValueText => $"{this.Value}";

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public virtual void AssignDefaultValue( T defaultValue )
        {
            this.AssignValue( defaultValue );
            this.IsDefault = true;
        }

        public virtual void AssignRetrievedValue( T retrievedValue )
        {
            this.Value = retrievedValue;

            base.IsRetrieved = true;
        }

        public bool IsEqualTo( T value ) => ( this.Matches( _value, value ) );

        ///////////////////////////////////////////////////////////////////////
        // Protected Routines
        ///////////////////////////////////////////////////////////////////////
        protected virtual void AssignValue( T newValue )
        {
            if ( ( ( _value == null ) && ( newValue != null ) ) ||
                 ( ( _value != null ) && ( !_value.Equals( newValue ) ) ) )
            {
                _value = newValue;

                base.SignalPropertyChanged( nameof( this.Value ) );
                base.SignalPropertyChanged( nameof( this.ValueText ) );
                base.SignalPropertyChanged( nameof( this.SerialisedValue ) );
                base.SignalPropertyChanged( nameof( this.IsValid ) );
                base.SignalPropertyChanged( nameof( this.IsInRange ) );
            }
        }

        protected abstract bool Matches( T value1, T value2 );
    }
}
