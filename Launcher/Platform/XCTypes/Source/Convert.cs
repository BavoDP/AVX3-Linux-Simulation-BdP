using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace HamJet.Types.XCTypes
{
    public static class Convert
    {
        public static OperationalStatus ToOperationalStatus(this GensetStatus status)
        {
            switch (status)
            {
                case GensetStatus.Tripped:
                case GensetStatus.Offline:
                case GensetStatus.ReadyToStart:
                    return OperationalStatus.Offline;
                case GensetStatus.StartingDiesel:
                case GensetStatus.StartingInverter:
                    return OperationalStatus.PendingOnline;
                case GensetStatus.Online:
                    return OperationalStatus.Online;
                case GensetStatus.StoppingDiesel:
                case GensetStatus.StoppingInverter:
                case GensetStatus.RampingDownDiesel:
                    return OperationalStatus.PendingOffline;
                case GensetStatus.NotFitted:
                    return OperationalStatus.NotFitted;
                case GensetStatus.Invalid:
                default:
                    return OperationalStatus.Invalid;
            }
        }

        public static OperationalStatus ToOperationalStatus(this ElectricPropulsionStatus status)
        {
            switch (status)
            {
                case ElectricPropulsionStatus.Offline:
                case ElectricPropulsionStatus.ReadyToStart:
                case ElectricPropulsionStatus.Tripped:
                    return OperationalStatus.Offline;
                case ElectricPropulsionStatus.PendingOnline:
                    return OperationalStatus.PendingOnline;
                case ElectricPropulsionStatus.Running:
                    return OperationalStatus.Online;
                case ElectricPropulsionStatus.PendingOffline:
                    return OperationalStatus.PendingOffline;
                case ElectricPropulsionStatus.NotFitted:
                    return OperationalStatus.NotFitted;
                case ElectricPropulsionStatus.Invalid:
                default:
                    return OperationalStatus.Invalid;
            }
        }

        public static OperationalStatus ToOperationalStatus(this HouseLoadStatus status)
        {
            switch (status)
            {
                case HouseLoadStatus.Offline:
                case HouseLoadStatus.ReadyToStart:
                case HouseLoadStatus.Tripped:
                    return OperationalStatus.Offline;
                case HouseLoadStatus.StartingInGridMode:
                case HouseLoadStatus.StartingInShoreMode:
                    return OperationalStatus.PendingOnline;
                case HouseLoadStatus.OnlineInGridMode:
                case HouseLoadStatus.OnlineInShoreMode:
                    return OperationalStatus.Online;
                case HouseLoadStatus.StoppingInGridMode:
                case HouseLoadStatus.StoppingInShoreMode:
                    return OperationalStatus.PendingOffline;
                case HouseLoadStatus.NotFitted:
                    return OperationalStatus.NotFitted;
                case HouseLoadStatus.Invalid:
                default:
                    return OperationalStatus.Invalid;
            }
        }

        public static OperationalStatus ToOperationalStatus(this BatteryStringGroupStatus status)
        {
            switch (status)
            {
                case BatteryStringGroupStatus.Offline:
                case BatteryStringGroupStatus.ReadyToStart:
                case BatteryStringGroupStatus.Tripped:
                case BatteryStringGroupStatus.Standby:
                    return OperationalStatus.Offline;
                case BatteryStringGroupStatus.ConverterStarting:
                case BatteryStringGroupStatus.ESSStarting:
                    return OperationalStatus.PendingOnline;
                case BatteryStringGroupStatus.Online:
                    return OperationalStatus.Online;
                case BatteryStringGroupStatus.ConverterStopping:
                case BatteryStringGroupStatus.ESSStopping:
                case BatteryStringGroupStatus.RampingDownCurrent:
                    return OperationalStatus.PendingOffline;
                case BatteryStringGroupStatus.NotFitted:
                    return OperationalStatus.NotFitted;
                case BatteryStringGroupStatus.Invalid:
                default:
                    return OperationalStatus.Invalid;
            }
        }
    }
}
