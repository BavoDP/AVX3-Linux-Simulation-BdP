using System;
using System.ComponentModel;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class DualLEDSinkViewModel : BaseViewModel
    {
        private LEDColour _colour;

        SinkMultiplexerViewModel _sinkMultiplexer;

        GPIOChannel[] _gpioChannels;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DualLEDSinkViewModel( LEDColour colour, 
                                     SinkMultiplexerViewModel sinkMultiplexer,
                                     GPIOChannel gpioAChannel,
                                     GPIOChannel gpioBChannel )
        {
            this.Colour = colour;

            _sinkMultiplexer = sinkMultiplexer;

            _gpioChannels = new GPIOChannel[2];
            _gpioChannels[0] = gpioAChannel;
            _gpioChannels[1] = gpioBChannel;

            if ( _gpioChannels[0] != null )
            {
                _gpioChannels[0].PropertyChanged += OnPropertyChanged;
            }

            if ( _gpioChannels[1] != null )
            {
                _gpioChannels[1].PropertyChanged += OnPropertyChanged;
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

                GPIOChannel gpioChannel = _gpioChannels[_sinkMultiplexer.NodeInControl];

                if ( gpioChannel != null )
                {
                    if ( ( ( gpioChannel.Sense == GPIOPinSense.Normal ) &&
                           ( gpioChannel.Level == GPIOPinLevel.Hi ) ) ||
                         ( ( gpioChannel.Sense == GPIOPinSense.Inverted ) &&
                           ( gpioChannel.Level == GPIOPinLevel.Lo ) ) )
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
