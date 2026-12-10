using System;

using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class SensorViewModel : BaseViewModel
    {
        private const double _MinimumVoltage = 0.0;
        private const double _MaximumVoltage = 3.3;
        private const UInt16 _MinimumADCValue = 0;
        private const UInt16 _MaximumADCValue = ADC.FSD;

        private ADCChannel _voltageChannel;
        private UInt32 _voltageDividerHigh;
        private UInt32 _voltageDividerLow;
        private double _voltage;
        private bool _isOpenCircuit;
        private bool _isShortCircuit;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SensorViewModel( String label, ADCChannel voltageChannel,
                                UInt32 voltageDividerHigh = 0, UInt32 voltageDividerLow = 1 ) :
            base( label )
        {
            _voltageChannel = voltageChannel;
            _voltageDividerHigh = voltageDividerHigh;
            _voltageDividerLow = voltageDividerLow;

            this.IsOpenCircuit = false;
            this.IsShortCircuit = false;

            if ( _voltageChannel != null )
            {
                this.Voltage = this.ConvertFromADCValue( _voltageChannel.DefaultValue );
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        /// This is the input voltage to the hardware as seen directly on the external input - i.e. BEFORE any resistor-dividing or amplifying.
        ///
        public double InputVoltage
        {
            get => ToInputVoltage( ( this.IsOpenCircuit ) ? this.OpenCircuitVoltage
                                                          : ( this.IsShortCircuit ) ? this.ShortCircuitVoltage
                                                                                    : _voltage );
            set
            {
                // Set the Voltage even if we're open or short circuit so that when the fault is cleared it will have a voltage to go back to.
                Voltage = ToADCVoltage( value );
            }
        }

        /// This is the ADC voltage as seen directly on the uP ADC input - i.e. AFTER any resistor-dividing or amplifying.
        ///
        public double Voltage
        {
            get => ( this.IsOpenCircuit ) ? this.OpenCircuitVoltage : ( this.IsShortCircuit ) ? this.ShortCircuitVoltage : _voltage;
            set
            {
                // Set the _voltage even if we're open or short circuit so that when the fault is cleared it will have a voltage to go back to.
                _voltage = Math.Min( Math.Max( value, _MinimumVoltage ), _MaximumVoltage );

                this.UpdateADC();

                base.SignalPropertyChanged();
                base.SignalPropertyChanged( nameof( this.InputVoltage ) );
                base.SignalPropertyChanged( nameof( this.SensorValue ) );
            }
        }

        /// This is the raw ADC count.
        ///
        public ushort SensorValue
        {
            get => (ushort)this.ConvertToADCValue( this.Voltage );
            set => this.Voltage = this.ConvertFromADCValue( value );
        }

        public double MinimumVoltage => _MinimumVoltage;

        public double MaximumVoltage => _MaximumVoltage;

        public virtual double OpenCircuitVoltage => this.MinimumVoltage;

        public virtual double ShortCircuitVoltage => this.MaximumVoltage;

        public UInt32 ADCValue => (UInt16)( _voltageChannel.Value );


        public bool IsOpenCircuit
        {
            get => _isOpenCircuit;
            set
            {
                _isOpenCircuit = value;
                this.UpdateADC();
                base.SignalPropertyChanged();
                base.SignalPropertyChanged( nameof( this.Voltage ) );
                base.SignalPropertyChanged( nameof( this.InputVoltage ) );
                base.SignalPropertyChanged( nameof( this.SensorValue ) );
            }
        }

        public bool IsShortCircuit
        {
            get => _isShortCircuit;
            set
            {
                _isShortCircuit = value;
                this.UpdateADC();
                base.SignalPropertyChanged();
                base.SignalPropertyChanged( nameof( this.Voltage ) );
                base.SignalPropertyChanged( nameof( this.InputVoltage ) );
                base.SignalPropertyChanged( nameof( this.SensorValue ) );
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected double ToInputVoltage( double voltageAtADC )
        {
            return voltageAtADC * ( _voltageDividerHigh + _voltageDividerLow ) / _voltageDividerLow;
        }

        protected double ToADCVoltage( double inputVoltage )
        {
            return inputVoltage * _voltageDividerLow / ( _voltageDividerHigh + _voltageDividerLow );
        }

        protected UInt32 ConvertToADCValue( double voltage )
        {
            double result = ( ( _MaximumADCValue / _MaximumVoltage ) * voltage );

            return Convert.ToUInt32( result );
        }

        protected double ConvertFromADCValue( UInt32 adcValue )
        {
            double value = Convert.ToDouble( Math.Min( adcValue, _MaximumADCValue ) );

            double result = ( ( _MaximumVoltage / _MaximumADCValue ) * value );

            return result;
        }

        protected void UpdateADC()
        {
            // Always set the Voltage ADC to this.Voltage so that it will always be
            // correctly set for the Open Circuit condition
            _voltageChannel.Value = this.ConvertToADCValue( this.Voltage );
            base.SignalPropertyChanged( nameof( this.ADCValue ) );
        }
    }
}
