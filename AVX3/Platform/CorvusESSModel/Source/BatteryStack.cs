
using System.Xml.Serialization;

using HamJet.Models.Support;
using HamJet.Types.CorvusESSTypes;
using HoldingRegisterAddress = HamJet.Types.HJTypes.HoldingRegisterAddress;

namespace HamJet.Models.SystemModels.CorvusESS
{
    public class BatteryStack : BindingModbusSystemFunction
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public BatteryStackBinding Binding
        {
            get
            {
                return new BatteryStackBinding
                {
                    GlobalIndex = this.GlobalIndex,
                    BaseAddress = new HoldingRegisterAddress( this.BaseAddress.BaseValue ),
                };
            }
        }

        [XmlIgnore]
        public override string Name => $"Battery Stack [{Index}]";

        [XmlIgnore]
        public override string AbbreviatedName => $"Stack{Index}";

        [XmlElement( "BaseAddress" )]
        public HoldingRegisterAddressDataValue BaseAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlIgnore]
        public BatteryStackLayout Layout { get; set; }

        [XmlIgnore]
        public override BindingSubSection[] SubSections => new BindingSubSection[]
        {
            // Note: The Battery Stack Binding SubSection is currently empty, as the Binding struct only contains the BaseAddress
            new BindingSubSection( new BindingFromSystemFunction( this, Binding ), (int)BatteryStackSubSections.Binding ),
            new BindingSubSection( new BindingFromLayout( Layout, BaseAddress ), (int)BatteryStackSubSections.Layout ),
        };
    }
    public class BatteryStackLayout : IModbusSystemFunctionLayout
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public Gen4BatteryStackLayoutBinding Binding
        {
            get
            {
                return new Gen4BatteryStackLayoutBinding
                {
                    StackOutletTemperatureOffset = this.StackOutletTemperatureOffset.NumericValue,
                    StackInletTemperatureOffset = this.StackInletTemperatureOffset.NumericValue,
                    StackStatusAndMinimumCoolantFlowOffset = this.StackStatusAndMinimumCoolantFlowOffset.NumericValue
                };
            }
        }

        [XmlIgnore]
        public object Offsets => this.Binding;

        [XmlElement]
        [ModbusRegister(typeof(TemperatureCoarse))]
        public HoldingRegisterAddressDataValue StackInletTemperatureOffset { get; set; } =
            new HoldingRegisterAddressDataValue(HoldingRegisterAddress.Values.NotFitted);

        [XmlElement]
        [ModbusRegister(typeof(TemperatureCoarse))]
        public HoldingRegisterAddressDataValue StackOutletTemperatureOffset { get; set; } =
                    new HoldingRegisterAddressDataValue(HoldingRegisterAddress.Values.NotFitted);

        [XmlElement]
        [ModbusRegister(typeof(StackStatusAndMinimumCoolantFlow))]
        public HoldingRegisterAddressDataValue StackStatusAndMinimumCoolantFlowOffset { get; set; } =
                    new HoldingRegisterAddressDataValue(HoldingRegisterAddress.Values.NotFitted);
    }

}
