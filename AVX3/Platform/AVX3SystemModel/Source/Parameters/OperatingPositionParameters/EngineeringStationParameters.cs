using System;
using System.Xml.Serialization;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class EngineeringStationParameters
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public EngineeringStationParameters()
        {
            this.AreaIndex = UInt32.MaxValue;
            this.EngineeringStationIndex = UInt32.MaxValue;
            this.SounderParameters = new SounderParameters();
            this.AnalogOutputParameters = new AnalogOutputParameters();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "AreaIndex" )]
        public UInt32 AreaIndex { get; set; }

        [XmlElement( "EngineeringStationIndex" )]
        public UInt32 EngineeringStationIndex { get; set; }

        [XmlElement( "SounderParameters" )]
        public SounderParameters SounderParameters { get; set; }

        [XmlElement( "AnalogOutputParameters" )]
        public AnalogOutputParameters AnalogOutputParameters { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            this.SounderParameters.UpdateDefaultedParameters();
            this.AnalogOutputParameters.UpdateDefaultedParameters();
        }
    }
}
