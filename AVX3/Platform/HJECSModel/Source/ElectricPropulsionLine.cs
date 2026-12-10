using HamJet.Models.Support;
using HamJet.Types.HJTypes;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.HJECS
{
    public class ElectricPropulsionLine : ObservableModelItem
    {
        [XmlElement( "Location" )]
        public EnumDataValue<PropulsionLineLocation> Location { get; set; } =
            new EnumDataValue<PropulsionLineLocation>( PropulsionLineLocation.Unknown );

        [XmlArray( "Inverters" )]
        [XmlArrayItem( "Inverter" )]
        public Collection<PropulsionInverter> Inverters { get; set; } = new Collection<PropulsionInverter>();
    }
}
