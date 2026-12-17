using System.Xml.Serialization;


namespace HamJet.Models.SystemModels.AVX3
{
    public class Helm : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public Helm()
        {
            this.Type = "Wheel";
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Type" )]
        public string Type { get; set; }

        [XmlIgnore()]
        public StandardControlSet ParentControlSet { get; set; }
    }
}
