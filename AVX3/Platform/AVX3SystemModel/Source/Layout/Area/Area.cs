using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;
using System.Linq;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class Area : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public Area()
        {
            this.Index = UInt32.MaxValue;
            this.ExternalIlluminationLevelControlIsFitted = new BooleanDataValue( false );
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
        public BooleanDataValue ExternalIlluminationLevelControlIsFitted { get; set; }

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

        [XmlIgnore]
        public bool IsEmpty => !this.ExternalIlluminationLevelControlIsFitted.IsTrue &&
                               !this.ControlStations.Any() &&
                               !this.EngineeringStations.Any();

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
    }
}
