using System.Xml.Serialization;
using HamJet.Models.Support;
using HamJet.Types.DanfossECSTypes;
using HamJet.Types.HJTypes;


namespace HamJet.Models.SystemModels.DanfossECS
{

    public class ElectricMachine : ModbusSystemFunction
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public ElectricMachineBinding Binding
        {
            get
            {
                return new ElectricMachineBinding
                {
                    GlobalIndex = this.GlobalIndex,
                    WindingTemperature = this.WindingTemperatureAddress.NumericValue,
                    UWindingTemperature = this.UWindingTemperatureAddress.NumericValue,
                    VWindingTemperature = this.VWindingTemperatureAddress.NumericValue,
                    WWindingTemperature = this.WWindingTemperatureAddress.NumericValue,
                    DEndBearingTemperature = this.DEndBearingTemperatureAddress.NumericValue,
                    NEndBearingTemperature = this.NEndBearingTemperatureAddress.NumericValue,
                };
            }
        }

        [XmlIgnore]
        public override string Name => $"Electric Machine";

        [XmlIgnore]
        public override string AbbreviatedName => $"EM";

        [XmlElement]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue WindingTemperatureAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue UWindingTemperatureAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue VWindingTemperatureAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue WWindingTemperatureAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue DEndBearingTemperatureAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue NEndBearingTemperatureAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );
    }
}
