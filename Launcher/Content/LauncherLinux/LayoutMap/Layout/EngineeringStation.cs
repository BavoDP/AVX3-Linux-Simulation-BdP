using System;
using System.Xml.Serialization;


namespace HamJet.Models.SystemModels.AVX3
{
    public class EngineeringStation
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public EngineeringStation()
        {
            this.Index = UInt32.MaxValue;
            this.Role = "Unknown";
            this.SupportInterface = String.Empty;
            this.EngineerHMI = String.Empty;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Index" )]
        public UInt32 Index { get; set; }

        [XmlElement( "Role" )]
        public String Role { get; set; }

        [XmlElement( "SupportInterface" )]
        public String SupportInterface { get; set; }

        [XmlElement( "EngineerHMI" )]
        public String EngineerHMI { get; set; }

    }
}