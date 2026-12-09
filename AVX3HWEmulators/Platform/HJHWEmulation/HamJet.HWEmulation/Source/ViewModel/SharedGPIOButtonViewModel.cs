using System;
using System.ComponentModel;
using System.Threading;
using System.Threading.Tasks;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class SharedGPIOButtonViewModel : BaseButtonViewModel
    {
        private GPIOChannel _gpioAChannel;
        private GPIOChannel _gpioBChannel;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SharedGPIOButtonViewModel( GPIOChannel gpioAChannel, GPIOChannel gpioBChannel,
                                      string label, double fullScaleVoltage = 3.3, double resolution = ADC.FSD )
            : base( label, fullScaleVoltage, resolution )
        {
            _gpioAChannel = gpioAChannel;
            _gpioBChannel = gpioBChannel;

            // Force it to send the value out on startup
            this.SetReleasedValue();
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected override void SetPressedValue()
        {
            if ( _gpioAChannel != null )
            {
                _gpioAChannel.Level = ( _gpioAChannel.Sense == GPIOPinSense.Normal ) ? GPIOPinLevel.Hi : GPIOPinLevel.Lo;
            }
            if ( _gpioBChannel != null )
            {
                _gpioBChannel.Level = ( _gpioBChannel.Sense == GPIOPinSense.Normal ) ? GPIOPinLevel.Hi : GPIOPinLevel.Lo;
            }
        }

        protected override void SetReleasedValue()
        {
            if ( _gpioAChannel != null )
            {
                _gpioAChannel.Level = ( _gpioAChannel.Sense == GPIOPinSense.Normal ) ? GPIOPinLevel.Lo : GPIOPinLevel.Hi;
            }
            if ( _gpioBChannel != null )
            {
                _gpioBChannel.Level = ( _gpioBChannel.Sense == GPIOPinSense.Normal ) ? GPIOPinLevel.Lo : GPIOPinLevel.Hi;
            }
        }

        protected override void SetValue( UInt32 value )
        {
            GPIOPinLevel level = GPIOPinLevel.Lo;
            if ( value >= _fullScaleVoltage / 2 )
            {
                level = GPIOPinLevel.Hi;
            }
            else
            {
                level = GPIOPinLevel.Lo;
            }
            if ( _gpioAChannel != null )
            {
                _gpioAChannel.Level = level;
            }
            if ( _gpioBChannel != null )
            {
                _gpioBChannel.Level = level;
            }
        }
    }
}
