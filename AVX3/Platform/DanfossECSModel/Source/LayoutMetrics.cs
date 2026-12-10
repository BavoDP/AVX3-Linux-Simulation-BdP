using System;
using System.Linq;
using System.Reflection;
using System.Collections.Generic;

using HamJet.Data.Utilities;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.DanfossECS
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
        public override string Name => "DanfossECS";

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public bool IsFitted( ElectricalSystemScope electricalSystemScope ) => _layoutMap.FindElectricalSystem( electricalSystemScope ) != null;

        public bool DCLinkVoltageMonitoringIsSupported( ElectricalSystemScope electricalSystemScope )
        {
            var electricalSystem = _layoutMap.FindElectricalSystem( electricalSystemScope );
            if ( electricalSystem == null )
            {
                return false;
            }

            return electricalSystem.DCLinks
                .Any( dclink => dclink.VoltageAddress.IsInRange );
        }

        public bool BatterySOCMonitoringIsSupported( ElectricalSystemScope electricalSystemScope )
        {
            var electricalSystem = _layoutMap.FindElectricalSystem( electricalSystemScope );
            if ( electricalSystem == null )
            {
                return false;
            }

            return electricalSystem.BatteryStringGroupLayout.StateOfChargeOffset.IsInRange;
        }

        public bool SOCFullLimitIsSupported( ElectricalSystemScope electricalSystemScope )
        {
            var electricalSystem = _layoutMap.FindElectricalSystem( electricalSystemScope );
            if ( electricalSystem == null )
            {
                return false;
            }

            // PENDING: Assumes if multiple ECS's that these Command Addresses are on the same ECS
            return electricalSystem.SystemControls
                .Any( systemControl => ( systemControl.SOCHighLimitCommandAddress.IsInRange && systemControl.SOCHighLimitAddress.IsInRange ) );
        }

        public bool SOCLowLimitIsSupported( ElectricalSystemScope electricalSystemScope )
        {
            var electricalSystem = _layoutMap.FindElectricalSystem( electricalSystemScope );
            if ( electricalSystem == null )
            {
                return false;
            }

            // PENDING: Assumes if multiple ECS's that these Command Addresses are on the same ECS
            return electricalSystem.SystemControls
                .Any( systemControl => ( systemControl.SOCLowLimitCommandAddress.IsInRange && systemControl.SOCLowLimitAddress.IsInRange ) );
        }

        public bool SOCLowLowLimitIsSupported( ElectricalSystemScope electricalSystemScope )
        {
            var electricalSystem = _layoutMap.FindElectricalSystem( electricalSystemScope );
            if ( electricalSystem == null )
            {
                return false;
            }

            // PENDING: Assumes if multiple ECS's that these Command Addresses are on the same ECS
            return electricalSystem.SystemControls
                .Any( systemControl => ( systemControl.SOCLowLowLimitCommandAddress.IsInRange && systemControl.SOCLowLowLimitAddress.IsInRange ) );
        }

        public bool TotalChargePowerLimitIsSupported( ElectricalSystemScope electricalSystemScope )
        {
            var electricalSystem = _layoutMap.FindElectricalSystem( electricalSystemScope );
            if ( electricalSystem == null )
            {
                return false;
            }

            return electricalSystem.SystemControls
                .Any( systemControl => systemControl.TotalESSChargePowerLimit.IsInRange );
        }

        public bool BatteryConnectionModeIsSupported( ElectricalSystemScope electricalSystemScope )
        {
            var electricalSystem = _layoutMap.FindElectricalSystem( electricalSystemScope );
            if ( electricalSystem == null )
            {
                return false;
            }

            // PENDING: Assumes if multiple ECS's that these Addresses are on the same ECS
            return electricalSystem.SystemControls
                .Any( systemControl => ( systemControl.BatteryConnectionModeCommandAddress.IsInRange && systemControl.BatteryConnectionModeAddress.IsInRange ) );
        }

        public bool PotentiallySharedRegistersAreFitted( ElectricalSystemScope electricalSystemScope )
        {
            var electricalSystem = _layoutMap.FindElectricalSystem( electricalSystemScope );
            if ( electricalSystem == null )
            {
                return false;
            }

            return electricalSystem.SystemControls
                .SelectMany( ecs => ecs.PotentiallySharedRegisters )
                .Any( hr => hr.IsInRange );
        }

        public int ECSCount( ElectricalSystemScope electricalSystemScope )
        {
            var electricalSystem = _layoutMap.FindElectricalSystem( electricalSystemScope );
            if ( electricalSystem == null )
            {
                return 0;
            }

            return electricalSystem.EditronControlSystems.Count;
        }

        public int InverterCount( PropulsionLineLocation location )
        {
            var matchingElectricPropulsionLine = _layoutMap.ElectricalSystems
                                                 .SelectMany(
                                                        es => es.ElectricPropulsionLines.Where(
                                                            pline => pline.Location.Value == location )
                                                  ).FirstOrDefault();

            if ( matchingElectricPropulsionLine == null )
            {
                // No electric propulsion-line = no inverters!
                return 0;
            }
            return matchingElectricPropulsionLine.Inverters.Count;
        }

    }
}
