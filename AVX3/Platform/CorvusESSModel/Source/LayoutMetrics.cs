using System;
using System.Linq;
using System.Reflection;
using System.Collections.Generic;

using HamJet.Data.Utilities;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.CorvusESS
{
    public class SystemLayoutMetrics : BaseMetricProvider
    {
        // Suitable public methods in this class are exposed (via GetMetric()) to the parameters 'IsEnabled' infrastructure.
        // This is extensible - simply add a new public method, with the desired name and it will just work™
        // should you require extra context parameters, add them to the GetLookup call and update the ObjectDictionary
        // passed in by the user to match.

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
        public override string Name => "CorvusESS";

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public bool IsFitted( ElectricalSystemScope electricalSystemScope ) =>
            _layoutMap.EnergyStorageSystems.Any( ess => ess.Scope.Value == electricalSystemScope );

        public int StringGroupCount( ElectricalSystemScope electricalSystemScope )
        {
            if ( !IsFitted( electricalSystemScope) )
            {
                return 0;
            }
            var ess = _layoutMap.EnergyStorageSystems.First( e => e.Scope.Value == electricalSystemScope );
            return ess.BatteryStringGroups.Count;
        }

        public int StringCount( ElectricalSystemScope electricalSystemScope )
        {
            if ( !IsFitted( electricalSystemScope) )
            {
                return 0;
            }
            var ess = _layoutMap.EnergyStorageSystems.First( e => e.Scope.Value == electricalSystemScope );
            return ess.BatteryStringGroups.Aggregate( 0, ( stringCount, group ) => stringCount + group.BatteryStrings.Count );
        }

        public int MaximumStringsPerGroup( ElectricalSystemScope electricalSystemScope )
        {
            if ( !IsFitted( electricalSystemScope) )
            {
                return 0;
            }
            var ess = _layoutMap.EnergyStorageSystems.First( e => e.Scope.Value == electricalSystemScope );
            return ess.BatteryStringGroups.Select( group => group.BatteryStrings.Count ).Max();
        }

        public int BSCCount( ElectricalSystemScope electricalSystemScope )
        {
            if ( !IsFitted( electricalSystemScope) )
            {
                return 0;
            }
            var ess = _layoutMap.EnergyStorageSystems.First( e => e.Scope.Value == electricalSystemScope );
            // The Corvus system uses a separate BSC per BatteryStringGroup.
            return ess?.BatteryStringGroups?.Count ?? 0;
        }

        public bool SecondaryBSCIsFitted( ElectricalSystemScope electricalSystemScope )
        {
            if ( !IsFitted( electricalSystemScope ) )
            {
                return false;
            }
            var ess = _layoutMap.EnergyStorageSystems.First( e => e.Scope.Value == electricalSystemScope );
            // Only Gen4 (and all Gen4) Corvus ESS systems have a redundant, secondary Battery System Controller (per String Group).
            // Rather than having a new DataValue in the xml, we infer this from the type of Battery System Controller.
            return ess?.BatterySystemControllerLayout.GetType() == typeof( DolphinGen4BatterySystemControllerLayout );
        }

        public bool BatteryStackIsFitted( ElectricalSystemScope electricalSystemScope )
        {
            if ( !IsFitted( electricalSystemScope ) )
            {
                return false;
            }
            var ess = _layoutMap.EnergyStorageSystems.First( e => e.Scope.Value == electricalSystemScope );
            // Only Gen4 Corvus ESS systems have Battery Stack
            var count = ess?.BatteryStacks?.Count ?? 0;
            return ( count > 0 ) ;
        }


    }
}
