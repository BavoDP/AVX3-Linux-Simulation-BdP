using System;
using System.Collections.ObjectModel;
using System.Linq;
using System.Xml.Serialization;
using HamJet.Models.Support;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.DanfossECS
{
    [XmlType( "LayoutMap" )]
    public class LayoutMap : ModbusLayoutMap
    {
        public override string Name => "Danfoss ECS Layout Map";

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlArray( "ElectricalSystems" )]
        [XmlArrayItem( "ElectricalSystem" )]
        public Collection<ElectricalSystem> ElectricalSystems { get; set; } = new Collection<ElectricalSystem>();

        [XmlElement( "UseHoldingRegistersForReadOnly" )]
        public BooleanDataValue UseHoldingRegistersForReadOnly { get; set; } = new BooleanDataValue( false );

        public ElectricalSystem FindElectricalSystem( ElectricalSystemScope scope ) =>
            this.ElectricalSystems.FirstOrDefault( ess => ess.Scope.Value == scope );
    }
}