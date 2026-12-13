using System;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class PotentiometerChannel : HALChannel
    {
        private ChangeDetector<UInt32> _value;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public PotentiometerChannel()
        {
            _value = new ChangeDetector<UInt32>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public UInt32 Value
        {
            get => _value;

            set
            {
                if ( _value.Update( value ) )
                {
                    base.SignalPropertyChanged( nameof(this.Value) );
                }
            }
        }
    }
}
