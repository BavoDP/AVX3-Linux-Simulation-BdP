using System;
using System.Collections.ObjectModel;
using System.Linq;
using System.Xml.Serialization;
using HamJet.Models.Support;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.InTech
{
    [XmlType( "LayoutMap" )]
    public class LayoutMap : ObservableModelItem
    {
        public LayoutMap()
        {
            this.ChargeControllers = new Collection<ChargeController>();
        }

        [XmlArray( "ChargeControllers" )]
        [XmlArrayItem( "ChargeController" )]
        public Collection<ChargeController> ChargeControllers { get; set; }

        public bool ChargeControllerIsFitted( ElectricalSystemScope scope ) =>
            this.ChargeControllers.Any( controller => controller.Scope.IsEqualTo( scope ) );

    }
}
