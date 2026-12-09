using HamJet.Models.Support;
using HamJet.Types.DanfossECSTypes;
using System.Collections.ObjectModel;
using System.Xml.Serialization;
using System.Linq;
using HoldingRegisterAddress = HamJet.Types.HJTypes.HoldingRegisterAddress;


namespace HamJet.Models.SystemModels.DanfossECS
{
    public class EnergyStorageSystem : IndexedModbusSystemFunction
    {
        private ModbusSystemFunctionCollection<BatteryStringGroup> _batteryStringGroups = new ModbusSystemFunctionCollection<BatteryStringGroup>();

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public EnergyStorageSystemBinding Binding
        {
            get
            {
                return new EnergyStorageSystemBinding
                {
                    GlobalIndex = this.GlobalIndex,
                };
            }
        }

        [XmlIgnore]
        public override string Name => $"ESS [{Index}]";

        [XmlIgnore]
        public override string AbbreviatedName => $"ESS{Index}";

        [XmlIgnore]
        public BatteryStringGroupLayout BatteryStringGroupLayout { get; set; }

        [XmlIgnore]
        public DCDCConverterLayout DCDCConverterLayout { get; set; }

        [XmlArray( "BatteryStringGroups" )]
        [XmlArrayItem( "BatteryStringGroup" )]
        public Collection<BatteryStringGroup> BatteryStringGroups
        {
            get
            {
                _batteryStringGroups.SetIndices();
                _batteryStringGroups.ToList().ForEach(
                    group =>
                    {
                        group.Layout = BatteryStringGroupLayout;
                        group.DCDCConverter.Layout = DCDCConverterLayout;
                    } );
                return _batteryStringGroups;
            }
        }
    }
}
