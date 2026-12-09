using System.ComponentModel;

using HamJet.MVVM.ViewModel;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class DualGPIOSinkViewModel : BaseViewModel
    {
        SinkMultiplexerViewModel _sinkMultiplexer;

        GPIOChannel[] _gpioChannels;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DualGPIOSinkViewModel( string name,
                                      SinkMultiplexerViewModel sinkMultiplexer,
                                      GPIOChannel gpioAChannel,
                                      GPIOChannel gpioBChannel )
        {
            this.DisplayName = name;

            _sinkMultiplexer = sinkMultiplexer;

            if (_sinkMultiplexer != null)
            {
                _sinkMultiplexer.PropertyChanged += this.OnPropertyChanged;
            }

            _gpioChannels = new GPIOChannel[2];
            _gpioChannels[0] = gpioAChannel;
            _gpioChannels[1] = gpioBChannel;

            if (_gpioChannels[0] != null)
            {
                _gpioChannels[0].PropertyChanged += OnPropertyChanged;
            }
            if (_gpioChannels[1] != null)
            {
                _gpioChannels[1].PropertyChanged += OnPropertyChanged;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public GPIOPinLevel LevelA => _gpioChannels[0].Level;

        public GPIOPinLevel LevelB => _gpioChannels[1].Level;

        public GPIOPinLevel Level => _gpioChannels[_sinkMultiplexer.NodeInControl].Level;

        public GPIOPinState StateA => this.PinState( _gpioChannels[0] );
        public GPIOPinState StateB => this.PinState( _gpioChannels[1] );
        public GPIOPinState State => this.PinState( _gpioChannels[_sinkMultiplexer.NodeInControl] );

        public bool IsActive => ( this.State == GPIOPinState.Active );

        private GPIOPinState PinState( GPIOChannel pin )
        {
            if ( pin.Sense == GPIOPinSense.Inverted )
            {
                return ( pin.Level == GPIOPinLevel.Lo ) ? GPIOPinState.Active : GPIOPinState.Inactive;
            }
            else
            {
                return ( pin.Level == GPIOPinLevel.Hi ) ? GPIOPinState.Active : GPIOPinState.Inactive;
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
            if ( ( arguments.PropertyName == nameof( GPIOChannel.Level ) ) ||
                 ( arguments.PropertyName == nameof( _sinkMultiplexer.NodeInControl ) ) )
            {
                base.SignalPropertyChanged( nameof( this.Level ) );
                base.SignalPropertyChanged( nameof( this.State ) );
                base.SignalPropertyChanged( nameof( this.IsActive ) );
            }
        }
    }
}
