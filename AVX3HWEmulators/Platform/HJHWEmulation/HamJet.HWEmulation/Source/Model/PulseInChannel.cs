using System;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class PulseInChannel : HALChannel
    {
        private ChangeDetector<UInt16> _dutyCycle;
        private ChangeDetector<UInt32> _frequency;


        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public PulseInChannel()
        {
            _dutyCycle = new ChangeDetector<UInt16>( 0 );
            _frequency = new ChangeDetector<UInt32>( 0 );
        }


        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        [XmlIgnore()]
        public UInt16 DutyCycle
        {
            get => _dutyCycle;

            set
            {
                if ( _dutyCycle.Update( value ) )
                {
                    base.SignalPropertyChanged( nameof( this.DutyCycle ) );
                }
            }
        }


        [XmlIgnore()]
        public UInt32 Frequency
        {
            get => _frequency;

            set
            {
                if ( _frequency.Update( value ) )
                {
                    base.SignalPropertyChanged( nameof( this.Frequency ) );
                }
            }
        }

    }
}
