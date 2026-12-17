using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;
using System.Linq;


namespace HamJet.Models.SystemModels.AVX3
{
    public class Area
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public Area()
        {
            this.Index = UInt32.MaxValue;
            this.ExternalIlluminationLevelControlIsFitted = string.Empty;
            this.IlluminationLevelAdjuster = new IlluminationLevelAdjuster();
            this.ControlStations = new Collection<ControlStation>();
            this.EngineeringStations = new Collection<EngineeringStation>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Index" )]
        public UInt32 Index { get; set; }

        [XmlElement( "ExternalIlluminationLevelControlIsFitted" )]
        public string ExternalIlluminationLevelControlIsFitted { get; set; }

        [XmlElement( "ExternalIlluminationLevelController" )]
        public ExternalIlluminationLevelControlInterface ExternalIlluminationLevelController { get; set; }

        [XmlElement( "IlluminationLevelAdjuster" )]
        public IlluminationLevelAdjuster IlluminationLevelAdjuster { get; set; }

        [XmlArray( "ControlStations" )]
        [XmlArrayItem( "ControlStation" )]
        public Collection<ControlStation> ControlStations { get; set; }

        [XmlArray( "EngineeringStations" )]
        [XmlArrayItem( "EngineeringStation" )]
        public Collection<EngineeringStation> EngineeringStations { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
    }
}
