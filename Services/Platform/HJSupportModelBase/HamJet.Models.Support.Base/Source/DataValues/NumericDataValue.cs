using System;
using System.Xml.Serialization;
using System.Diagnostics;

using HamJet.Data.Utilities;

namespace HamJet.Models.Support
{
    public abstract class NumericDataValue : BaseDataValue
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public NumericDataValue()
            : base()
        {
        }

        /// <summary>
        /// Deep copy constructor, with optional isOwnedByPLSRepo and isRetrieved overrides
        /// </summary>
        public NumericDataValue( NumericDataValue source, bool? isOwnedByPLSRepo = null, bool? isRetrieved = null )
            : base( source, isOwnedByPLSRepo, isRetrieved )
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlAttribute( "Value" )]
        public abstract string SerialisedValue { get; set; }

        [XmlIgnore()]
        public abstract double Value { get; set; }

        [XmlIgnore()]
        public abstract string State { get; }

        [XmlIgnore()]
        public abstract string Units { get; }

        [XmlIgnore()]
        public abstract double Minimum { get; }

        [XmlIgnore()]
        public abstract double Maximum { get; }

        [XmlIgnore()]
        public abstract double NominalMinimum { get; }

        [XmlIgnore()]
        public abstract double NominalMaximum { get; }

        [XmlIgnore()]
        public abstract double Resolution { get; }

        [XmlIgnore()]
        public abstract bool IsSigned { get; }

        [XmlIgnore()]
        public abstract uint BaseWidth { get; }

        [XmlIgnore()]
        public abstract long BaseValue { get; set; }

        [XmlIgnore()]
        public double MinimumOverride { get; set; } = double.MinValue;

        [XmlIgnore()]
        public double MaximumOverride { get; set; } = double.MaxValue;

        ///////////////////////////////////////////////////////////////////////
        // Protected Routines
        ///////////////////////////////////////////////////////////////////////

        // This is protected to ensure that a NumericDataValue<T, StateEnumT> cannot be accidentally assigned a retrieved value from a
        // NumericDataValue<U, StateEnumU>. If you need to do that, you'll have to create a new NumericDataValue of the correct type first.
        protected void AssignRetrievedValue( BaseNumericType retrievedValue )
        {
            this.SerialisedValue = retrievedValue.SerialisedValue;
            this.IsDefault = false;
            this.IsRetrieved = true;
        }
    }

    public class NumericDataValue<T, StateEnumT> : NumericDataValue
        where T : BaseNumericType, new()
        where StateEnumT : struct, IConvertible, IFormattable
    {
        private T _numericValue;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public NumericDataValue()
            : base()
        {
            _numericValue = new T();
        }

        public NumericDataValue( T initialValue )
            : base()
        {
            if ( initialValue == null )
            {
                throw new ArgumentNullException();
            }

            _numericValue = initialValue;
        }

        public NumericDataValue( double initialValue )
            : base()
        {
            _numericValue = new T();

            _numericValue.Value = initialValue;
        }

        public NumericDataValue( StateEnumT initialState )
            : base()
        {
            _numericValue = new T();

            string enumValueName = System.Enum.GetName( typeof( StateEnumT ), initialState );

            _numericValue.SerialisedValue = enumValueName;
        }

        /// <summary>
        /// Deep copy constructor, with optional isOwnedByPLSRepo and isRetrieved overrides
        /// </summary>
        public NumericDataValue( NumericDataValue<T, StateEnumT> source, bool? isOwnedByPLSRepo = null, bool? isRetrieved = null )
            : base( source, isOwnedByPLSRepo, isRetrieved )
        {
            _numericValue = new T();

            _numericValue.SerialisedValue = source.SerialisedValue;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlAttribute( "Value" )]
        public override string SerialisedValue
        {
            get => _numericValue.SerialisedValue;

            set
            {
                if ( _numericValue.SerialisedValue != value )
                {
                    _numericValue.SerialisedValue = value;

                    this.SignalPropertyChanged( nameof( this.SerialisedValue ) );
                    this.SignalPropertyChanged( nameof( this.Value ) );
                    this.SignalPropertyChanged( nameof( this.State ) );
                    this.SignalPropertyChanged( nameof( this.IsInRange ) );
                    this.SignalPropertyChanged( nameof( this.IsValid ) );
                    this.SignalPropertyChanged( nameof( this.BaseValue ) );
                    this.SignalPropertyChanged( nameof( this.IsNumericTypeDefault ) );
                }
            }
        }

        [XmlIgnore()]
        public override double Value
        {
            get => _numericValue.Value;

            set
            {
                if ( _numericValue.Value != value  &&
                     !(Double.IsNaN(_numericValue.Value) && Double.IsNaN( value ) ) )
                {
                    var oldValue = _numericValue.Value;
                    _numericValue.Value = value;

                    // This extra check is because even though value (which is a double)
                    // may not be equal to _numericValue.Value, _numericValue.Value may not
                    // have actually changed once value has been rounded the precision of the type
                    if ( _numericValue.Value != oldValue )
                    {
                        this.SignalPropertyChanged( nameof( this.Value ) );
                        this.SignalPropertyChanged( nameof( this.SerialisedValue ) );
                        this.SignalPropertyChanged( nameof( this.State ) );
                        this.SignalPropertyChanged( nameof( this.IsInRange ) );
                        this.SignalPropertyChanged( nameof( this.IsValid ) );
                        this.SignalPropertyChanged( nameof( this.BaseValue ) );
                        this.SignalPropertyChanged( nameof( this.IsNumericTypeDefault ) );
                    }

                }

                this.IsDefault = false;
            }
        }

        [XmlIgnore()]
        public T NumericValue => _numericValue;

        [XmlIgnore()]
        public override string ValueText => this.SerialisedValue;

        [XmlIgnore()]
        public override string State => _numericValue.State;

        [XmlIgnore()]
        public override bool IsInRange => _numericValue.IsInRange();

        [XmlIgnore()]
        public override bool IsValid
        {
            get
            {
                bool isValid;
                if ( _numericValue.IsInRange() && _numericValue.State == null )
                {
                    // This might seem like an odd thing to do here, but we need to re-check as this class has Mimimum and Maximum
                    // overrides, so IsInRange() is not sufficient ... we are really just using it here to determine we are dealing
                    // with a numeric value...
                    isValid = (this.Minimum <= _numericValue.Value) && (_numericValue.Value <= this.Maximum);
                }
                else
                {
                    isValid = _numericValue.IsValid();
                }
                return isValid;
            }
        }

        [XmlIgnore()]
        public override string Units => _numericValue.Units;

        [XmlIgnore()]
        public override double Minimum => Math.Max( _numericValue.Minimum, this.MinimumOverride );

        [XmlIgnore()]
        public override double Maximum => Math.Min( _numericValue.Maximum, this.MaximumOverride );

        [XmlIgnore()]
        public override double NominalMinimum => _numericValue.NominalMinimum;

        [XmlIgnore()]
        public override double NominalMaximum => _numericValue.NominalMaximum;

        [XmlIgnore()]
        public override double Resolution => _numericValue.Resolution;

        [XmlIgnore()]
        public override bool IsSigned => _numericValue.IsSigned;

        public override uint BaseWidth => _numericValue.BaseWidth;

        [XmlIgnore()]
        public override long BaseValue
        {
            get => _numericValue.BaseValue;

            set
            {
                if ( !_numericValue.BaseValue.Equals( value ) )
                {
                    _numericValue.BaseValue = value;

                    this.SignalPropertyChanged( nameof( this.BaseValue ) );
                    this.SignalPropertyChanged( nameof( this.SerialisedValue ) );
                    this.SignalPropertyChanged( nameof( this.Value ) );
                    this.SignalPropertyChanged( nameof( this.State ) );
                    this.SignalPropertyChanged( nameof( this.IsInRange ) );
                    this.SignalPropertyChanged( nameof( this.IsValid ) );
                    this.SignalPropertyChanged( nameof( this.IsNumericTypeDefault ) );
                }

                this.IsDefault = false;
            }
        }

        [XmlIgnore()]
        public bool IsNumericTypeDefault => ( ( this.IsDefault ) &&
                                              ( _numericValue.BaseValue == _numericValue.DefaultBaseValue ) );

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void AssignDefaultValue( StateEnumT defaultValue )
        {
            if ( _numericValue.SerialisedValue != defaultValue.ToString() )
            {
                _numericValue.SerialisedValue = defaultValue.ToString();

                this.IsDefault = true;

                this.SignalPropertyChanged( nameof( this.BaseValue ) );
                this.SignalPropertyChanged( nameof( this.SerialisedValue ) );
                this.SignalPropertyChanged( nameof( this.Value ) );
                this.SignalPropertyChanged( nameof( this.State ) );
            }
        }

        public void AssignDefaultValue( double defaultValue )
        {
            if ( _numericValue.Value != defaultValue )
            {
                _numericValue.Value = defaultValue;

                this.IsDefault = true;

                this.SignalPropertyChanged( nameof( this.BaseValue ) );
                this.SignalPropertyChanged( nameof( this.SerialisedValue ) );
                this.SignalPropertyChanged( nameof( this.Value ) );
                this.SignalPropertyChanged( nameof( this.State ) );
            }
        }

        public void AssignDefaultValue( T defaultValue )
        {
            if ( _numericValue.SerialisedValue != defaultValue.SerialisedValue )
            {
                _numericValue.SerialisedValue = defaultValue.SerialisedValue;

                this.IsDefault = true;

                this.SignalPropertyChanged( nameof( this.BaseValue ) );
                this.SignalPropertyChanged( nameof( this.SerialisedValue ) );
                this.SignalPropertyChanged( nameof( this.Value ) );
                this.SignalPropertyChanged( nameof( this.State ) );
            }

        }

        public void AssignRetrievedValue( T retrievedValue )
        {
            base.AssignRetrievedValue( retrievedValue );
        }

        public void AssignValue( string serialisedValue )
        {
            this.SerialisedValue = serialisedValue;
            this.IsDefault = false;
        }

        public bool IsEqualTo( T numericValue )
        {
            return ( this.SerialisedValue == numericValue.SerialisedValue );
        }

        public bool IsEqualTo( NumericDataValue<T, StateEnumT> dataValue )
        {
            return ( this.SerialisedValue == dataValue.SerialisedValue );
        }

        public override void AssignSerialisedValue( string serialisedValue )
        {
            this.AssignValue( serialisedValue );
        }
    }
}
