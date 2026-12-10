
using System.Xml.Serialization;
using System.Collections.ObjectModel;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.CorvusESS
{
    public class BatteryStringGroup : IndexedModbusSystemFunction
    {
        private ModbusSystemFunctionCollection<BatteryString> _batteryStrings = new ModbusSystemFunctionCollection<BatteryString>();

        [XmlIgnore]
        public override string Name => $"Battery String Group [{Index}]";

        [XmlIgnore]
        public override string AbbreviatedName => $"StringGroup{Index}";

        /// <summary>
        /// Corvus systems require a BSC to be instantiated for each BatteryStringGroup.
        /// </summary>
        [XmlElement( "BatterySystemController" )]
        public BatterySystemController BatterySystemController { get; set; } = new BatterySystemController();

        [XmlArray( "BatteryStrings" )]
        [XmlArrayItem( "BatteryString" )]
        public Collection<BatteryString> BatteryStrings
        {
            get
            {
                _batteryStrings.SetIndices();
                return _batteryStrings;
            }
        }
    }
}
