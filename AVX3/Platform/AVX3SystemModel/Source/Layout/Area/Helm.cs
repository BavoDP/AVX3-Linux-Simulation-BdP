using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class Helm : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public Helm()
        {
            this.Type = new EnumDataValue<HelmType>( HelmType.Wheel );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Type" )]
        public EnumDataValue<HelmType> Type { get; set; }

        [XmlIgnore()]
        public StandardControlSet ParentControlSet { get; set; }
    }
}
