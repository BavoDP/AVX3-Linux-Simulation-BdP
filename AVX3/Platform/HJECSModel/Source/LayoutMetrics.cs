using HamJet.Models.Support;
using HamJet.Types.HJTypes;
using System;
using System.Collections.Generic;
using System.Linq;

namespace HamJet.Models.SystemModels.HJECS
{
    public class SystemLayoutMetrics : BaseMetricProvider
    {
        private const int BatteryStringGroupCountPerElectricalSystem = 1;

        private readonly LayoutMap _layoutMap;

        public SystemLayoutMetrics( LayoutMap layoutMap )
        {
            _layoutMap = layoutMap;
            base.InitialiseLookup( new List<Type> { typeof( ElectricalSystemScope ), typeof( PropulsionLineLocation ) } );
        }

        public override string Name => "HJECS";

        public bool IsFitted( ElectricalSystemScope electricalSystemScope ) => _layoutMap.FindElectricalControlSystem( electricalSystemScope ) != null;

        public int ECSCount( ElectricalSystemScope electricalSystemScope ) =>
            _layoutMap.ElectricalControlSystems.Count( ecs => ecs.Scope.Value == electricalSystemScope );

        public int BatteryStringGroupCount( ElectricalSystemScope electricalSystemScope ) =>
            IsFitted( electricalSystemScope ) ? BatteryStringGroupCountPerElectricalSystem : 0;

        public int InverterCount( PropulsionLineLocation propulsionLineLocation )
        {
            var electricPropulsionLine = _layoutMap.ElectricalControlSystems
                .SelectMany( ecs => ecs.ElectricPropulsionLines.Where(
                    propulsionLine => propulsionLine.Location.Value == propulsionLineLocation ) )
                .FirstOrDefault();

            if ( electricPropulsionLine == null )
            {
                return 0;
            }

            return electricPropulsionLine.Inverters.Count;
        }
    }
}
