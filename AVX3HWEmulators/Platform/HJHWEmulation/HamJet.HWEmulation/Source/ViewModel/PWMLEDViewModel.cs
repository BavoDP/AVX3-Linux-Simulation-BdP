using System;
using System.ComponentModel;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class PWMLEDViewModel : BaseViewModel
    {
        private LEDColour _colour;
        private PWMChannel _pwm;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public PWMLEDViewModel(LEDColour colour, PWMChannel pwm)
        {
            this.Colour = colour;

            _pwm = pwm;

            if (_pwm != null)
            {
                _pwm.PropertyChanged += OnPropertyChanged;
            }

            base.SignalPropertyChanged( nameof(this.State) );
            base.SignalPropertyChanged( nameof(this.Luminosity) );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public LEDColour Colour
        {
            get { return _colour; }
            set
            {
                _colour = value;

                base.SignalPropertyChanged( nameof(this.Colour) );
            }
        }

        public virtual LEDState State
        {
            get
            {
                LEDState state;
                state = LEDState.Off;

                if (_pwm != null)
                {
                    if (_pwm.Enabled == true)
                    {
                        state = LEDState.On;
                    }
                }

                return state;
            }
        }

        public virtual UInt16 Luminosity
        {
            get
            {
                UInt16 lum = 0;
                if (_pwm != null)
                {
                    lum = _pwm.DutyCycle;
                }
                return lum;
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnPropertyChanged(object sender, PropertyChangedEventArgs arguments)
        {
            if (arguments.PropertyName ==  nameof( PWMChannel.Enabled ) )
            {
                base.SignalPropertyChanged( nameof(this.State) );
            }
            else if (arguments.PropertyName ==  nameof( PWMChannel.DutyCycle ) )
            {
                base.SignalPropertyChanged( nameof(this.Luminosity) );
            }
        }
    }
}
