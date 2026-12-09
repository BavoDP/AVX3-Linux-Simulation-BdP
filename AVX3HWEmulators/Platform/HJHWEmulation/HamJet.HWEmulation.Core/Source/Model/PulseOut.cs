using System;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class PulseOut : HALPort
    {
        private static UInt16 _PulseOutPortCount = 0;

        private ChangeDetector<int> _milliHertz;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public PulseOut() :
            base( _PulseOutPortCount++ )
        {
            _milliHertz = new ChangeDetector<int>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public int Frequency
        {
            get => _milliHertz;

            set
            {
                if ( _milliHertz.Update( value ) )
                {
                    this.SignalPropertyChanged( nameof( this.Frequency ) );
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public static void ResetPortCount()
        {
            _PulseOutPortCount = 0;
        }
    }
}

