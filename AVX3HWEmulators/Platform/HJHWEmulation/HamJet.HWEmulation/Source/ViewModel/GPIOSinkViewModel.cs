using System;
using System.ComponentModel;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class GPIOSinkViewModel : BaseViewModel
    {
        GPIOChannel _gpioChannel;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public GPIOSinkViewModel( string name, GPIOChannel gpioChannel )
        {
            this.DisplayName = name;
            _gpioChannel = gpioChannel;

            if ( _gpioChannel != null )
            {
                _gpioChannel.PropertyChanged += this.OnPropertyChanged;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public GPIOPinLevel Level => _gpioChannel?.Level ?? GPIOPinLevel.Floating;
        public GPIOPinState State => _gpioChannel?.State ?? GPIOPinState.Inactive;

        public bool IsHigh => this.Level == GPIOPinLevel.Hi;
        public bool IsActive => this.State == GPIOPinState.Active;

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnPropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            if ( arguments.PropertyName == nameof( GPIOChannel.Level ) )
            {
                base.SignalPropertyChanged( nameof( this.Level ) );
                base.SignalPropertyChanged( nameof( this.IsHigh ) );
                base.SignalPropertyChanged( nameof( this.IsActive ) );
                base.SignalPropertyChanged( nameof( this.State ) );
            }
        }
    }
}
