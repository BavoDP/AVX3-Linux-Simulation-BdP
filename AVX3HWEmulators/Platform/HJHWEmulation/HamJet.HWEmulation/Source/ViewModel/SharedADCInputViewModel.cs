using System;

using HamJet.MVVM.ViewModel;

using HamJet.HWEmulation.Model;

namespace HamJet.HWEmulation.ViewModel
{
    public class SharedADCInputViewModel : BaseViewModel
    {
        private ADCChannel _channelA;
        private ADCChannel _channelB;
        private bool _isInverted;

        private ChangeDetector<uint> _value;


        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SharedADCInputViewModel( string name,
                                        ADCChannel channelA, ADCChannel channelB,
                                        bool isInverted = false ) :
            base( name )
        {
            _value = new ChangeDetector<uint>();

            _channelA = channelA;
            _channelB = channelB;
            _isInverted = isInverted;

            if ( _channelA != null )
            {
                this.Input = channelA.DefaultValue;
            }
            else
            {
                // Default to 'Inactive'
                this.Input = isInverted ? ADC.FSD : 0u;
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        public uint Input
        {
            get => _value;
            set
            {
                if ( _value.Update( value ) )
                {
                    if ( _channelA != null )
                    {
                        _channelA.Value = _value;
                    }
                    if ( _channelB != null )
                    {
                        _channelB.Value = _value;
                    }
                    base.SignalPropertyChanged( nameof( this.Input ) );
                }
            }
        }

        public uint MinimumInput => 0;

        public uint MaximumInput => ADC.FSD;

        // PENDING - This doesn't really belong here - most ADC's don't have GPIO pins associated with them.
        //           Should be in a specialist derived class
        public GPIOPinState State
        {
            get
            {
                if ( this.Input < ( ADC.FSD / 2 ) )
                {
                    return _isInverted ? GPIOPinState.Active : GPIOPinState.Inactive;
                }
                else
                {
                    return _isInverted ? GPIOPinState.Inactive : GPIOPinState.Active;
                }
            }
            set
            {
                if ( value == GPIOPinState.Active )
                {
                    this.Input = _isInverted ? 0u : ADC.FSD;
                }
                else
                {
                    this.Input = _isInverted ? ADC.FSD : 0u;
                }
                base.SignalPropertyChanged( nameof( this.State ) );
            }
        }
    }
}

