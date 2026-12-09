using System;
using System.ComponentModel;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class LEDViewModel : BaseViewModel
    {
        private LEDColour _colour;
        private GPIOChannel _ioPin;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public LEDViewModel( LEDColour colour, GPIOChannel ioPin )
        {
            this.Colour = colour;

            _ioPin = ioPin;

            if ( _ioPin != null )
            {
                _ioPin.PropertyChanged += OnPropertyChanged;
            }

            base.SignalPropertyChanged( "State" );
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

                base.SignalPropertyChanged( "Colour" );
            }
        }

        public LEDState State
        {
            get
            {
                LEDState state = LEDState.Off;

                if ( _ioPin != null )
                {
                    if ( ( ( _ioPin.Sense == GPIOPinSense.Normal ) &&
                           ( _ioPin.Level == GPIOPinLevel.Hi ) ) ||
                         ( ( _ioPin.Sense == GPIOPinSense.Inverted ) &&
                           ( _ioPin.Level == GPIOPinLevel.Lo ) ) )
                    {
                        state = LEDState.On;
                    }
                }

                return state;
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnPropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( arguments.PropertyName == "Level" )
            {
                base.SignalPropertyChanged( "State" );
            }
        }
    }
}
