using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class IntegratedBridgeSystemInterface : SystemFunction
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public IntegratedBridgeSystemInterface()
        {
            this.Protocol = new EnumDataValue<ExternalProtocolType>( ExternalProtocolType.Invalid );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Protocol" )]
        public EnumDataValue<ExternalProtocolType> Protocol { get; set; }
    }
}
