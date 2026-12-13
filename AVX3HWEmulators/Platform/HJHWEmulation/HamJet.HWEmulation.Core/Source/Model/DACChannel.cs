using System;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class DACChannel : HALChannel
    {
        private ChangeDetector<UInt32> _value;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public DACChannel()
        {
            _value = new ChangeDetector<uint>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public UInt32 Value
        {
            get { return _value; }

            set
            {
                if ( _value.Update( value ) )
                {
                    base.SignalPropertyChanged( "Value" );
                }
            }
        }
    }
}
