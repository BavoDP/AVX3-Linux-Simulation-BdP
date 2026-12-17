using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public class BackupControlSet : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public BackupControlSet()
        {
            this.PropulsionLine = "Unknown";
            this.IsAftFacing = string.Empty;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "PropulsionLine" )]
        public String PropulsionLine { get; set; }

        [XmlElement( "IsAftFacing" )]
        public string IsAftFacing { get; set; }

        [XmlIgnore()]
        public ControlStation ParentControlStation { get; set; }
    }
}