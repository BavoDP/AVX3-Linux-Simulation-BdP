using HamJet.Models.Support;
using HamJet.Types.HJTypes;
using System;
using System.Collections.Generic;
using System.Linq;

namespace HamJet.Models.SystemModels.InTech
{
    public class SystemLayoutMetrics : BaseMetricProvider
    {
        private readonly LayoutMap _layoutMap;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SystemLayoutMetrics( LayoutMap layoutMap )
        {
            _layoutMap = layoutMap;
            base.InitialiseLookup( new List<Type> { typeof( ElectricalSystemScope ) } );
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Properties
        ////////////////////////////////////////////////////////////////////////
        public override string Name => "InTech";

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        public int VesselWideChargeControllerCount() => _layoutMap.ChargeControllers.Count();

        public int ChargeControllerCount( ElectricalSystemScope electricalSystemScope ) => _layoutMap.ChargeControllers.Count( ccl => ccl.Scope.IsEqualTo( electricalSystemScope ) );
    }
}
