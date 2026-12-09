using System;
using System.ComponentModel;
using System.Threading;
using System.Threading.Tasks;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class GPIOInputViewModel : BaseViewModel
    {
        private GPIOChannel _gpioChannel;

        private GPIOPinLevel _gpioLevel;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public GPIOInputViewModel( string name,
                                   GPIOChannel gpioChannel)
        {
            this.DisplayName = name;
            _gpioChannel = gpioChannel;

            if (_gpioChannel != null)
            {
                this.PinLevel = _gpioChannel.DefaultLevel;
            }
            else
            {
                this.PinLevel = GPIOPinLevel.Lo;
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public GPIOPinLevel PinLevel
        {
            get { return _gpioLevel; }
            set
            {
                _gpioLevel = value;

                if ( _gpioChannel != null )
                {
                    _gpioChannel.Level = _gpioLevel;
                }

                base.SignalPropertyChanged( nameof( this.PinLevel ) );
                base.SignalPropertyChanged( nameof( this.PinState ) );
            }
        }

        public GPIOPinState PinState
        {
            get { return _gpioChannel?.State ?? GPIOPinState.Inactive; }
            set
            {
                if ( _gpioChannel != null )
                {
                    _gpioChannel.State = value;
                    _gpioLevel = _gpioChannel.Level;
                }
                base.SignalPropertyChanged( nameof( this.PinLevel ) );
                base.SignalPropertyChanged( nameof( this.PinState ) );
            }
        }
    }
}

