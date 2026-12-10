using System;
using System.ComponentModel;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class DualGPIOSwitchSinkViewModel : BaseViewModel
    {
        DualGPIOSinkViewModel _controlGPIO;
        GPIOPinLevel[] _closedGPIOLevels;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public DualGPIOSwitchSinkViewModel( string name,
                                            DualGPIOSinkViewModel controlGPIO,
                                            GPIOPinLevel[] closedGPIOLevels )
        {
            _controlGPIO = controlGPIO;

            if (_controlGPIO != null)
            {
                _controlGPIO.PropertyChanged += OnPropertyChanged;
            }

            _closedGPIOLevels = closedGPIOLevels;
        }

        public DualGPIOSwitchSinkViewModel( string name,
                                            DualGPIOSinkViewModel controlGPIO,
                                            GPIOPinLevel closedGPIOLevel ) :
            this( name, controlGPIO, new[] { closedGPIOLevel } )
        {
            // Helper constructor when there is only one GPIO level that signals the closed state.
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public SwitchState State
        {
            get { return Array.Exists<GPIOPinLevel>( _closedGPIOLevels, closedGPIOLevel => closedGPIOLevel == _controlGPIO.Level ) ? SwitchState.Closed : SwitchState.Open; }
        }

        public bool IsClosed => this.State == SwitchState.Closed;

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private void OnPropertyChanged( object sender, PropertyChangedEventArgs arguments )
        {
            base.SignalPropertyChanged( nameof( State ) );
            base.SignalPropertyChanged( nameof( IsClosed ) );
        }
    }
}
