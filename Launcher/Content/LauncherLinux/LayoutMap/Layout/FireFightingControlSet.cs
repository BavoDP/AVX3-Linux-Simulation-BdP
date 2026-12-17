using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class FireFightingControlSet : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public FireFightingControlSet()
        {
            this.PropulsionLine = "Unknown";
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "PropulsionLine" )]
        public string PropulsionLine { get; set; }

        [XmlIgnore()]
        public ControlStation ParentControlStation { get; set; }
    }
}