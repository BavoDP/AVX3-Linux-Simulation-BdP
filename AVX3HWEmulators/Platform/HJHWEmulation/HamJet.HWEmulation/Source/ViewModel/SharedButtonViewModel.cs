using System;
using System.ComponentModel;
using System.Threading;
using System.Threading.Tasks;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class SharedButtonViewModel : BaseButtonViewModel
    {
        private ADCChannel _adcAChannel;
        private ADCChannel _adcBChannel;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SharedButtonViewModel( ADCChannel adcAChannel, ADCChannel adcBChannel,
                                      string label, double fullScaleVoltage = 3.3, double resolution = ADC.FSD )
            : base( label, fullScaleVoltage, resolution )
        {
            _adcAChannel = adcAChannel;
            _adcBChannel = adcBChannel;

            this.Input = this.ConvertFromADCValue( _adcAChannel.DefaultValue );
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected override void SetPressedValue()
        {
            if ( _adcAChannel != null )
            {
                _adcAChannel.Value = 0;
            }
            if ( _adcBChannel != null )
            {
                _adcBChannel.Value = 0;
            }
        }

        protected override void SetReleasedValue()
        {
            if ( _adcAChannel != null )
            {
                _adcAChannel.Value = _adcAChannel.DefaultValue;
            }
            if ( _adcBChannel != null )
            {
                _adcBChannel.Value = _adcBChannel.DefaultValue;
            }
        }

        protected override void SetValue( UInt32 value )
        {
            if ( _adcAChannel != null )
            {
                _adcAChannel.Value = value;
            }
            if ( _adcBChannel != null )
            {
                _adcBChannel.Value = value;
            }
        }
    }
}
