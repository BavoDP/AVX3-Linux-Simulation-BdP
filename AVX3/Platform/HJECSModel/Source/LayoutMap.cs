using HamJet.Models.Support;
using HamJet.Types.HJTypes;
using System.Collections.ObjectModel;
using System.Linq;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.HJECS
{
    [XmlType( "LayoutMap" )]
    public class LayoutMap : ModbusLayoutMap
    {
        public override string Name => "HJECS Layout Map";

        [XmlArray( "ElectricalControlSystems" )]
        [XmlArrayItem( "ElectricalControlSystem" )]
        public Collection<ElectricalControlSystem> ElectricalControlSystems { get; set; } = new Collection<ElectricalControlSystem>();

        public ElectricalControlSystem FindElectricalControlSystem( ElectricalSystemScope scope ) =>
            this.ElectricalControlSystems.FirstOrDefault( ecs => ecs.Scope.Value == scope );
    }
}
