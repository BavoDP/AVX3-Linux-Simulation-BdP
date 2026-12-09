using System;
using System.ComponentModel;
using System.Threading;
using System.Threading.Tasks;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class SharedGPIOInputViewModel : BaseViewModel
    {
        private GPIOChannel _gpioAChannel;
        private GPIOChannel _gpioBChannel;

        private GPIOPinLevel _gpioLevel;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SharedGPIOInputViewModel( string name,
                                         GPIOChannel gpioAChannel,
                                         GPIOChannel gpioBChannel )
        {
            this.DisplayName = name;

            _gpioAChannel = gpioAChannel;
            _gpioBChannel = gpioBChannel;

            if (_gpioAChannel != null)
            {
                this.PinLevel = _gpioAChannel.DefaultLevel;
            }
            else
            {
                this.PinLevel = GPIOPinLevel.Lo;
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public void Set( bool active )
        {
            this.PinState = active ? GPIOPinState.Active : GPIOPinState.Inactive;
        }

        public GPIOPinLevel PinLevel
        {
            get => _gpioLevel;
            set
            {
                _gpioLevel = value;

                if ( _gpioAChannel != null )
                {
                    _gpioAChannel.Level = _gpioLevel;
                }

                if ( _gpioBChannel != null )
                {
                    _gpioBChannel.Level = _gpioLevel;
                }

                base.SignalPropertyChanged( "PinLevel" );

            }
        }

        public GPIOPinState PinState
        {
            get
            {
                GPIOPinState state = GPIOPinState.Inactive;
                if ( _gpioAChannel != null )
                {
                    state = this.ConvertToPinState( _gpioAChannel.Sense, _gpioAChannel.Level );
                }
                else if ( _gpioBChannel != null )
                {
                    state = this.ConvertToPinState( _gpioBChannel.Sense, _gpioBChannel.Level );
                }

                return state;
            }
            set
            {
                GPIOPinLevel level = GPIOPinLevel.Lo;
                if ( _gpioAChannel != null )
                {
                    level = this.ConvertToPinLevel( _gpioAChannel.Sense, value );
                }
                else if ( _gpioBChannel != null )
                {
                    level = this.ConvertToPinLevel( _gpioBChannel.Sense, value );
                }

                this.PinLevel = level;
                base.SignalPropertyChanged( "PinState" );
            }
        }

        private GPIOPinState ConvertToPinState( GPIOPinSense sense, GPIOPinLevel level )
        {
            GPIOPinState state;
            if ( sense == GPIOPinSense.Inverted )
            {
                state = ( level == GPIOPinLevel.Lo ) ? GPIOPinState.Active : GPIOPinState.Inactive;
            }
            else
            {
                state = ( level == GPIOPinLevel.Hi ) ? GPIOPinState.Active : GPIOPinState.Inactive;
            }

            return state;
        }

        private GPIOPinLevel ConvertToPinLevel( GPIOPinSense sense, GPIOPinState state )
        {
            GPIOPinLevel level;
            if ( sense == GPIOPinSense.Inverted )
            {
                level = ( state == GPIOPinState.Active ) ? GPIOPinLevel.Lo : GPIOPinLevel.Hi;
            }
            else
            {
                level = ( state == GPIOPinState.Active ) ? GPIOPinLevel.Hi : GPIOPinLevel.Lo;
            }

            return level;
        }
    }
}

