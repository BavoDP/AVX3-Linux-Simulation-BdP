using System;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class ADCChannel : HALChannel
    {
        private ChangeDetector<UInt32> _defaultValue;
        private ChangeDetector<UInt32> _value;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ADCChannel()
        {
            _defaultValue = new ChangeDetector<UInt32>();
            _value = new ChangeDetector<UInt32>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "simdefault" )]
        public UInt32 DefaultValue
        {
            get { return _defaultValue; }

            set
            {
                if ( _defaultValue.Update( value ) )
                {
                    this.Value = value;
                }
            }
        }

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
