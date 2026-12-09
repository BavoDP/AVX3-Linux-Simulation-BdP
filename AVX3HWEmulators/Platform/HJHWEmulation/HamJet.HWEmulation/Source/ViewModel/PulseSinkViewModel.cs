using System;
using HamJet.MVVM.ViewModel;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class PulseSinkViewModel : BaseViewModel
    {
        private PulseOut _pulseOut;
        private PWMChannel _pwmChannel;
        Func<double, double> _frequencyToRPM;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public PulseSinkViewModel( string shaftName, PulseOut pulseOut, Func<double, double> frequencyToRPM ) :
            base( shaftName )
        {
            _pulseOut = pulseOut;
            _frequencyToRPM = frequencyToRPM;

            if ( _pulseOut != null )
            {
                _pulseOut.PropertyChanged += this.OnPulsePropertyChanged;
            }
        }

        public PulseSinkViewModel( string shaftName, PWMChannel pwmChannel, Func<double, double> frequencyToRPM ) :
            base( shaftName )
        {
            _pwmChannel = pwmChannel;
            _frequencyToRPM = frequencyToRPM;

            _pwmChannel?.PropertyChanged += this.OnPulsePropertyChanged;
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnPulsePropertyChanged( object sender, System.ComponentModel.PropertyChangedEventArgs e )
        {
            base.SignalPropertyChanged( nameof( this.Frequency ) );
            base.SignalPropertyChanged( nameof( this.RPM ) );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        // PENDING: This is very basic right now - it ignores the Pulse Sequence entirely.
        // However, this is sufficient for RPM emulation.
        // NOTE: Frequency is in mHz for PulseOut / Hz for PWMChannel (see HJHAL Drivers).
        //       PWM has Duty Cycle set to '0' for '0' RPM (can't set '0' Frequency).
        public double Frequency => ( _pulseOut?.Frequency / 1000.0 ) ??
                                   ( ( _pwmChannel?.DutyCycle == 0 ) ? 0.0
                                                                     : _pwmChannel?.Frequency ?? 0.0 );

        public double RPM => _frequencyToRPM( this.Frequency );
    }
}
