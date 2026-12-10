using HamJet.Models.Support;
using HamJet.Types.HJTypes;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.HJECS
{
    public class ElectricalControlSystem : ObservableModelItem
    {
        public ElectricalControlSystem()
        {
            this.Scope = new EnumDataValue<ElectricalSystemScope>( ElectricalSystemScope.Unknown );
        }

        [XmlElement( "Scope" )]
        public EnumDataValue<ElectricalSystemScope> Scope { get; set; }

        [XmlArray( "ElectricPropulsionLines" )]
        [XmlArrayItem( "ElectricPropulsionLine" )]
        public Collection<ElectricPropulsionLine> ElectricPropulsionLines { get; set; } = new Collection<ElectricPropulsionLine>();
    }
}
