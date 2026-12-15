using System;
using System.Xml.Serialization;

using HamJet.Models.Support;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public class EngineeringStation : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public EngineeringStation()
        {
            this.Index = UInt32.MaxValue;
            this.Role = new EnumDataValue<EngineeringStationRole>( EngineeringStationRole.Unknown );
            this.SupportInterface = new SupportInterface();
            this.EngineerHMI = new EngineerHMI();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Index" )]
        public UInt32 Index { get; set; }

        [XmlElement( "Role" )]
        public EnumDataValue<EngineeringStationRole> Role { get; set; }

        [XmlElement( "SupportInterface" )]
        public SupportInterface SupportInterface { get; set; }

        [XmlElement( "EngineerHMI" )]
        public EngineerHMI EngineerHMI { get; set; }

        [XmlIgnore()]
        public EngineeringStationParameters Parameters { get; set; }

        [XmlIgnore]
        public Area ParentArea { get; set; }
    }
}