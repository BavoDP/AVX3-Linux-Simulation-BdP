using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;
using HamJet.Models.Support.VesselProjects;

namespace HamJet.Models.Support.Vessels
{
    public class GPSAntennaCharacteristics : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public GPSAntennaCharacteristics()
        {
            this.AllowedSoftwareVersions = new Collection<TextDataValue>();
        }
        
        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlArray("AllowedSoftwareVersions")]
        [XmlArrayItem("Text")]
        public Collection<TextDataValue> AllowedSoftwareVersions { get; set; }

    }
}
