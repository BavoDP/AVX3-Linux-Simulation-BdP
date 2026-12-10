using System;
using System.ComponentModel;
using System.Threading;
using System.Threading.Tasks;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class GPIOButtonViewModel : BaseButtonViewModel
    {
        private GPIOChannel _channel;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public GPIOButtonViewModel( GPIOChannel channel,
                                string label, double fullScaleVoltage = 3.3, double resolution = ADC.FSD )
            : base( label, fullScaleVoltage, resolution )
        {
            _channel = channel;

            // Force it to send the value out on startup
            this.SetReleasedValue();
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected override void SetPressedValue()
        {
            if ( _channel != null )
            {
                _channel.Level = ( _channel.Sense == GPIOPinSense.Normal ) ? GPIOPinLevel.Hi : GPIOPinLevel.Lo;
            }
        }

        protected override void SetReleasedValue()
        {
            if ( _channel != null )
            {
                _channel.Level = ( _channel.Sense == GPIOPinSense.Normal ) ? GPIOPinLevel.Lo : GPIOPinLevel.Hi;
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
            if ( _channel != null )
            {
                _channel.Level = level;
            }
        }

    }

}
