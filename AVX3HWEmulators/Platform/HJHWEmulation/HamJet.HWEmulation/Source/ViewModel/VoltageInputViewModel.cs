using System;
using System.ComponentModel;
using System.Threading;
using System.Threading.Tasks;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class VoltageInputViewModel : BaseViewModel
    {
        private const UInt16 _ADCFSD = ADC.FSD;

        private ADCChannel _adcChannel;

        private double _maximumVoltage;
        private double _referenceVoltage;
        private double _dividerTotal;
        private double _dividerLow;

        private double _voltage;


        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public VoltageInputViewModel( String name, ADCChannel adcChannel, double maximumVoltage, double referenceVoltage, uint dividerHigh, uint dividerLow ) :
            base( name )
        {
            _adcChannel = adcChannel;
            _maximumVoltage = maximumVoltage;
            _referenceVoltage = referenceVoltage;
            _dividerTotal = (double)dividerHigh + dividerLow;
            _dividerLow = (double)dividerLow;

            if (_adcChannel != null)
            {
                this.Voltage = this.ConvertFromADCValue(_adcChannel.DefaultValue);
            }
        }

        public VoltageInputViewModel( String name, ADCChannel adcChannel, double maximumVoltage, double referenceVoltage ) :
            base( name )
        {
            _adcChannel = adcChannel;
            _maximumVoltage = maximumVoltage;
            _referenceVoltage = referenceVoltage;
            _dividerTotal = 1.0;
            _dividerLow = 1.0;

            if (_adcChannel != null)
            {
                this.Voltage = this.ConvertFromADCValue(_adcChannel.DefaultValue);
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public double Voltage
        {
            get { return _voltage; }
            set
            {
                _voltage = Math.Min(value, _maximumVoltage );
                _adcChannel.Value = this.ConvertToADCValue( _voltage );

                base.SignalPropertyChanged( "Voltage" );
                base.SignalPropertyChanged( "ADCValue" );
            }
        }

        public uint ADCValue
        {
            get { return (UInt32)(_adcChannel.Value); }
            set
            {
                _adcChannel.Value = Math.Min(value, _ADCFSD);
                _voltage = this.ConvertFromADCValue(_adcChannel.Value);

                base.SignalPropertyChanged("Voltage");
                base.SignalPropertyChanged("ADCValue");
            }
        }

        public double MaximumVoltage
        {
            get { return _maximumVoltage; }
            private set { }
        }

        public uint MaximumADCValue
        {
            get { return _ADCFSD; }
            private set { }
        }


        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected uint ConvertToADCValue( double voltage )
        {
            voltage = Math.Min(voltage, _maximumVoltage);

            double result = (voltage / _dividerTotal) * _dividerLow;
            result = (result / _referenceVoltage) * (double)_ADCFSD;

            return Convert.ToUInt32( Math.Round(result) );
        }

        protected double ConvertFromADCValue( UInt32 adcValue )
        {
            double value = Convert.ToDouble(Math.Min(adcValue, _ADCFSD));

            double result = (value / _ADCFSD) * _referenceVoltage;
            result = (result / _dividerLow) * _dividerTotal;

            return result;
        }
    }
}
