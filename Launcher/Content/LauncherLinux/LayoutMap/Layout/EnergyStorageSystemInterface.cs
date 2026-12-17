using System;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class EnergyStorageSystemInterface : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public EnergyStorageSystemInterface()
        {
            this.Index = UInt32.MaxValue; ;
            this.InterfaceType = "NotFitted";
            this.Scope = "Unknown";
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Index" )]
        public uint Index { get; set; }

        [XmlElement( "InterfaceType" )]
        public string InterfaceType { get; set; }

        [XmlElement( "Scope" )]
        public string Scope { get; set; }
    }
}
