using HamJet.Data.Utilities;

namespace HamJet.MVVM.ViewModel
{
    public class NumericTypeViewModel<T> : BaseViewModel
        where T : BaseNumericType
    {
        private T _value;
        private double _scale;
        private string _scaledUnits;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public NumericTypeViewModel( T value, double scale = 1.0, string scaledUnits = "" )
        {
            _value = value;
            _scale = scale;
            _scaledUnits = scaledUnits;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public long BaseValue
        {
            get => _value.BaseValue;

            set
            {
                _value.BaseValue = value;
                this.ValueChanged();
            }
        }

        public double Value
        {
            get => _value.Value;

            set
            {
                _value.Value = value;
                this.ValueChanged();
            }
        }

        public string Text
        {
            get
            {
                string text;
                if ( _value.IsInRange() )
                {
                    text = $"{_value.Value}";
                }
                else
                {
                    text = _value.ToString();
                }
                return text;
            }

            set
            {
                double numericValue;
                if ( ! double.TryParse( value, out numericValue ) )
                {
                    numericValue = double.MaxValue;
                }
                _value.Value = numericValue;
                this.ValueChanged();
            }
        }

        public string Units => _value.Units;

        public string TextWithUnits
        {
            get
            {
                string text;
                if ( _value.IsInRange() )
                {
                    text = $"{_value.Value}";
                    if ( this.Units != "" )
                    {
                        text += $" {this.Units}";
                    }
                }
                else
                {
                    text = _value.ToString();
                }
                return text;
            }
        }

        public string TextWithUnitsScaled
        {
            get
            {
                string text;
                if ( _value.IsInRange() )
                {
                    text = $"{_value.Value*_scale}";
                    if ( _scaledUnits != "" )
                    {
                        text += $" {_scaledUnits}";
                    }
                    else if ( this.Units != "" )
                    {
                        text += $" {this.Units}";
                    }
                }
                else
                {
                    text = _value.ToString();
                }
                return text;
            }
        }

        public bool IsInRange => _value.IsInRange();

        public bool IsValid => _value.IsValid();

        ///////////////////////////////////////////////////////////////////////
        // Private Methods
        ///////////////////////////////////////////////////////////////////////
        private void ValueChanged()
        {
            this.SignalPropertyChanged( nameof( this.Text ) );
            this.SignalPropertyChanged( nameof( this.TextWithUnits ) );
            this.SignalPropertyChanged( nameof( this.TextWithUnitsScaled ) );
            this.SignalPropertyChanged( nameof( this.BaseValue ) );
            this.SignalPropertyChanged( nameof( this.IsValid ) );
            this.SignalPropertyChanged( nameof( this.IsInRange ) );
        }
    }
}