using System;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class ConstantCurrentChannel : HALChannel
    {
        private ChangeDetector<UInt16> _current;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ConstantCurrentChannel()
        {
            this._current = new ChangeDetector<UInt16>(UInt16.MaxValue);
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public UInt16 Current
        {
            get => _current;

            set
            {
                _current.Update( value );
                // PENDING:(WLF:): As a temporary fix we ALWAYS Signal this change - so the Hydraulic Axis Simulation works properly...
                base.SignalPropertyChanged( "Current" );
            }
        }
    }
}
