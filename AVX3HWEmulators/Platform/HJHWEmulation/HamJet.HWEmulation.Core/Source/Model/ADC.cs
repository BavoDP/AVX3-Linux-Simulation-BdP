using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

namespace HamJet.HWEmulation.Model
{
    public class ADC : HALPort
    {
        private static UInt16 _adcPortCount;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ADC()
            : base( _adcPortCount++ )
        {
            this.Channels = new Collection<ADCChannel>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlAttribute( "type" )]
        public ADCType Type { get; set; }

        [XmlAttribute( "form" )]
        public ADCForm Form { get; set; }

        [XmlAttribute( "sampletime" )]
        public UInt32 SampleTime { get; set; }

        [XmlElement( "channel" )]
        public Collection<ADCChannel> Channels { get; set; }

        // This is the FSD for *UNSIGNED* ADCs or those that operate natively in 16-bit.
        // For *SIGNED* ADCs with less than 16-bit resolution (e.g. AD7327), use FSD / 2.
        public const UInt16 FSD = 65535;
        public const UInt16 BipolarFSD = FSD / 2;

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public static void ResetPortCount()
        {
            _adcPortCount = 0;
        }
    }
}
