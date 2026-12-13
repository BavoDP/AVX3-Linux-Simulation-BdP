using System;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class RatiometricSensorViewModel : SensorViewModel
    {
        private ADCChannel _referenceVoltageChannel;

        private double _referenceVoltage;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public RatiometricSensorViewModel( String label, ADCChannel voltageChannel, ADCChannel referenceVoltageChannel,
                                           UInt32 voltageDividerHigh = 0, UInt32 voltageDividerLow = 1 ) :
            base( label, voltageChannel, voltageDividerHigh, voltageDividerLow )
        {
            _referenceVoltageChannel = referenceVoltageChannel;

            if ( _referenceVoltageChannel == null )
            {
                this.ReferenceVoltage = base.MaximumVoltage;
            }

            base.SignalPropertyChanged( nameof( this.ReferenceVoltage ) );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public double ReferenceVoltage
        {
            get => ( _referenceVoltageChannel != null ) ? Math.Round( base.ConvertFromADCValue( _referenceVoltageChannel.Value ), 2 ) : _referenceVoltage;

            set
            {
                _referenceVoltage = value;

                if ( _referenceVoltageChannel != null )
                {
                    _referenceVoltageChannel.Value = base.ConvertToADCValue( _referenceVoltage );
                }

                base.SignalPropertyChanged();
            }
        }

        public override double ShortCircuitVoltage => this.ReferenceVoltage;

    }
}
