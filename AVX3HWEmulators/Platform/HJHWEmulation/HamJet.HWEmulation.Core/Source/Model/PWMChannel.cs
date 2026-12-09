using System;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class PWMChannel : HALChannel
    {
        private ChangeDetector<bool> _enabled;
        private ChangeDetector<UInt16> _duty;
        private ChangeDetector<UInt16> _frequency;


        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public PWMChannel()
        {
            _enabled = new ChangeDetector<bool>( false );
            _duty = new ChangeDetector<UInt16>( 0 );
            _frequency = new ChangeDetector<UInt16>( 0 );
        }


        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public bool Enabled
        {
            get => _enabled;

            set
            {
                if ( _enabled.Update( value ) )
                {
                    base.SignalPropertyChanged( nameof( this.Enabled ) );
                }
            }
        }

        [XmlIgnore()]
        public UInt16 DutyCycle
        {
            get => _duty;

            set
            {
                if ( _duty.Update( value ) )
                {
                    base.SignalPropertyChanged( nameof( this.DutyCycle ) );
                }
            }
        }


        [XmlIgnore()]
        public UInt16 Frequency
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
