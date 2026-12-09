using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class PWM : HALPort
    {
        private static UInt16 _pwmPortCount = 0;

        private ChangeDetector<UInt16> _frequency;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public PWM()
            : base( _pwmPortCount++ )
        {
            _frequency = new ChangeDetector<UInt16>( 0 );
            this.Channels = new Collection<PWMChannel>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public UInt16 Frequency
        {
            get => _frequency;

            set
            {
                if ( _frequency.Update( value ) )
                {
                    // Setting same frequency to all channels
                    foreach ( var channel in this.Channels )
                    {
                        if ( channel != null )
                        {
                            channel.Frequency = _frequency;
                        }
                    }

                    base.SignalPropertyChanged( nameof( this.Frequency ) );
                }
            }
        }

        [XmlElement( "channel" )]
        public Collection<PWMChannel> Channels { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public static void ResetPortCount()
        {
            _pwmPortCount = 0;
        }
    }
}
