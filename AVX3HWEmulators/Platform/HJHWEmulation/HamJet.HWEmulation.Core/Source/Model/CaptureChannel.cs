using System;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class CaptureChannel : HALChannel
    {
        // Intervals (in Timer Counts) between pulses
        private ChangeDetector<UInt16[]> _counts;

        public const Int32 Frequency = 100000;
        // Matches the IPCProtocol Message Capacity...
        public const uint MaxCounts = 8;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public CaptureChannel()
        {
            _counts = new ChangeDetector<UInt16[]>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public UInt16[] Counts
        {
            get => _counts;

            set
            {
                if ( _counts.Update( value ) )
                {
                    base.SignalPropertyChanged();
                }
            }

        }
    }
}
