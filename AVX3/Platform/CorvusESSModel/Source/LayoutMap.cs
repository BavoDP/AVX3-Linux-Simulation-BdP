using System.Collections.ObjectModel;
using System.Xml.Serialization;
using HamJet.Models.Support;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.CorvusESS
{
    [XmlType( "LayoutMap" )]
    public class LayoutMap : ModbusLayoutMap
    {
        public override string Name => "Corvus ESS Layout Map";

        [XmlArray( "EnergyStorageSystems" )]
        [XmlArrayItem( "EnergyStorageSystem" )]
        public Collection<EnergyStorageSystem> EnergyStorageSystems { get; set; } = new Collection<EnergyStorageSystem>();
    }
}