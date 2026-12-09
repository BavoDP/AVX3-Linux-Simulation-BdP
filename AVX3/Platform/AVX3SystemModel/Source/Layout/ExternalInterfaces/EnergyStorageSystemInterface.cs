using HamJet.Models.Support;
using HamJet.Types.HJTypes;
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
            this.InterfaceType = new EnumDataValue<EnergyStorageSystemInterfaceType>( EnergyStorageSystemInterfaceType.NotFitted );
            this.Scope = new EnumDataValue<ElectricalSystemScope>( ElectricalSystemScope.Unknown );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Index" )]
        public uint Index { get; set; }

        [XmlElement( "InterfaceType" )]
        public EnumDataValue<EnergyStorageSystemInterfaceType> InterfaceType { get; set; }

        [XmlElement( "Scope" )]
        public EnumDataValue<ElectricalSystemScope> Scope { get; set; }
    }
}
