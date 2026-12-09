using System;
using System.ComponentModel;
using System.Threading;
using System.Threading.Tasks;

using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class ButtonViewModel : BaseButtonViewModel
    {
        private ADCChannel _adcChannel;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ButtonViewModel( ADCChannel adcChannel,
                                string label, double fullScaleVoltage = 3.3, double resolution = ADC.FSD )
            : base( label, fullScaleVoltage, resolution )
        {
            _adcChannel = adcChannel;

            if ( _adcChannel != null )
            {
                this.Input = this.ConvertFromADCValue( _adcChannel.DefaultValue );
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        protected override void SetPressedValue()
        {
            if ( _adcChannel != null )
            {
                _adcChannel.Value = 0;
            }
        }

        protected override void SetReleasedValue()
        {
            if ( _adcChannel != null )
            {
                _adcChannel.Value = _adcChannel.DefaultValue;
            }
        }

        protected override void SetValue( UInt32 value )
        {
            if ( _adcChannel != null )
            {
                _adcChannel.Value = value;
            }
        }
    }
}
