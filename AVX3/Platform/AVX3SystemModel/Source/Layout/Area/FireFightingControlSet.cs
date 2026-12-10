using System.Xml.Serialization;

using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public class FireFightingControlSet : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public FireFightingControlSet()
        {
            this.PropulsionLine = PropulsionLineLocation.Unknown;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "PropulsionLine" )]
        public PropulsionLineLocation PropulsionLine { get; set; }

        [XmlIgnore()]
        public ControlStation ParentControlStation { get; set; }
    }
}