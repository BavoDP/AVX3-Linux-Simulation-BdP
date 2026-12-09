using System.Xml.Serialization;
using HamJet.Models.Support;
using HamJet.Types.DanfossECSTypes;
using HamJet.Types.HJTypes;


namespace HamJet.Models.SystemModels.DanfossECS
{
    public class BatteryManagementSystem : IndexedModbusSystemFunction
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public BatteryManagementSystemBinding Binding
        {
            get
            {
                return new BatteryManagementSystemBinding
                {
                    GlobalIndex = this.GlobalIndex,
                    Status = this.StatusAddress.NumericValue,
                    Faults = this.FaultsAddress.NumericValue,
                    Warnings = this.WarningsAddress.NumericValue,
                };
            }
        }

        [XmlIgnore]
        public override string Name => $"BMS [{Index}]";

        [XmlIgnore]
        public override string AbbreviatedName => $"BMS{Index}";

        [XmlElement( "StatusAddress" )]
        [ModbusRegister(typeof(BatteryManagementSystemStatusFlagID))]
        public HoldingRegisterAddressDataValue StatusAddress { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "FaultsAddress" )]
        [ModbusRegister(typeof(BatteryManagementSystemFaultFlagID))]
        public HoldingRegisterAddressDataValue FaultsAddress { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "WarningsAddress" )]
        [ModbusRegister(typeof(BatteryManagementSystemWarningFlagID))]
        public HoldingRegisterAddressDataValue WarningsAddress { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );
    }
}
