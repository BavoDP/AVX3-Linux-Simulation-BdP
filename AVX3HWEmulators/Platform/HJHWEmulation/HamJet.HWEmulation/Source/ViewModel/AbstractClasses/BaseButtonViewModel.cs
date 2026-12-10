using System;
using System.ComponentModel;
using System.Threading;
using System.Threading.Tasks;
using System.Diagnostics;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public abstract class BaseButtonViewModel : BaseViewModel
    {
        protected double _fullScaleVoltage;

        private double _resolution;

        private double _input;

        private UInt32 _lastPressedCountdown;

        private UInt32 _ticksBeforeRelease = 8;
        private int _tickTime = 10;
        private int _reassertTime = 100;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public BaseButtonViewModel( string label, double fullScaleVoltage, double resolution )
        {
            _fullScaleVoltage = fullScaleVoltage;

            _resolution = resolution;

            this.PressCommand = new CommandViewModel( label, new RelayCommand( param => this.PressCommandHandler() ) );
            this.KeyboardPressCommand = new CommandViewModel( label, new RelayCommand( param => this.KeyboardPressCommandHandler() ) );

            Task pressTask = Task.Run( () =>
            {
                this.HoldReleased();
            } );
        }

        private void HoldReleased()
        {
            // Reassert the button as released when it hasn't been pressed for ticksBeforeRelease * tickTime ms
            // This time must be such that it releases soon enough for fast clicking, but not so soon as to release the button
            // when it is being held
            for ( ; ; )
            {
                if ( _lastPressedCountdown == 0 )
                {
                    this.SetReleasedValue();

                    base.SignalPropertyChanged( "Input" );
                    Thread.Sleep( _reassertTime );
                }
                else
                {
                    _lastPressedCountdown--;
                    Thread.Sleep( _tickTime );
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////
        public CommandViewModel PressCommand { get; private set; }
        public CommandViewModel KeyboardPressCommand { get; private set; }

        private void PressCommandHandler()
        {
            Task pressTask = Task.Run( () =>
            {
                this.DoPress( _ticksBeforeRelease );
            } );
        }

        private void KeyboardPressCommandHandler()
        {
            Task pressTask = Task.Run( () =>
            {
                // Windows has a delay before repeating the keyboard press.
                // Here we need more ticks before release, otherwise the button will be released
                // before keyboard press is repeated.
                // If this doesn't work for you? Either increase this number or lower your windows keyboard
                // delay in control panel.
                // Side effect: A bigger number means the longer wait between button presses.
                // i.e. Can't do quick button presses using keyboard!
                this.DoPress( _ticksBeforeRelease + 10 );
            } );
        }

        private void DoPress(uint ticksBeforeRelease)
        {
            this.SetPressedValue();

            base.SignalPropertyChanged( nameof(this.Input) );

            _lastPressedCountdown = ticksBeforeRelease;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public double Input
        {
            get { return _input; }
            set
            {
                _input = value;

                this.SetValue( this.ConvertToADCValue( _input ) );

                base.SignalPropertyChanged( "Input" );
            }
        }

        public double MaximumInput
        {
            get { return _fullScaleVoltage; }
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        /// Press for the specified number of milliseconds. Will be interrupted by
        /// any subsequent presses from any source
        public void Press( uint milliseconds )
        {
            this.DoPress( (uint) (milliseconds / _tickTime) );
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected abstract void SetReleasedValue();

        protected abstract void SetPressedValue();

        protected abstract void SetValue( UInt32 value );

        protected UInt32 ConvertToADCValue( double voltage )
        {
            double result = ( ( _resolution / _fullScaleVoltage ) * voltage );

            return Convert.ToUInt32( result );
        }

        protected double ConvertFromADCValue( UInt32 adcValue )
        {
            double value = Convert.ToDouble( adcValue );

            double result = ( ( _fullScaleVoltage / _resolution ) * value );

            return result;
        }
    }
}

