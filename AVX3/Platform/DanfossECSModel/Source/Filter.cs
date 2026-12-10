using System.Xml.Serialization;
using HamJet.Models.Support;
using HamJet.Types.DanfossECSTypes;
using HoldingRegisterAddress = HamJet.Types.HJTypes.HoldingRegisterAddress;


namespace HamJet.Models.SystemModels.DanfossECS
{
    public class Filter : StructuredModbusSystemFunction
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public override string Name => $"Filter [{Index}]";

        public FilterBinding Binding
        {
            get
            {
                return new FilterBinding
                {
                    GlobalIndex = this.GlobalIndex,
                    BaseAddress = this.BaseAddress.NumericValue,
                };
            }
        }

        [XmlElement( "BaseAddress" )]
        public HoldingRegisterAddressDataValue BaseAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlIgnore]
        public FilterLayout Layout { get; set; }

        [XmlIgnore]
        public override StructuredRegisterGroup[] RegisterGroups =>
            new StructuredRegisterGroup[]
        {
            new StructuredRegisterGroup( Layout, BaseAddress, (int)FilterSubSections.Layout ),
        };
    }

    [XmlInclude( typeof( V1FilterLayout ) ), XmlInclude( typeof( V2FilterLayout ) )]
    public class FilterLayout : ModbusSystemFunctionLayout
    {

    }

    public class V1FilterLayout : FilterLayout
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public V1FilterLayoutBinding Binding
        {
            get
            {

                return new V1FilterLayoutBinding
                {
                    CoilPackTempOffset = new HoldingRegisterAddress( this.CoilPackTempOffset.BaseValue ),
                };
            }
        }
        [XmlElement( "CoilPackTempOffset" )]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue CoilPackTempOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );
    }
    public class V2FilterLayout : FilterLayout
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public V2FilterLayoutBinding Binding
        {
            get
            {

                return new V2FilterLayoutBinding
                {
                    UTemperatureOffset = new HoldingRegisterAddress( this.UTemperatureOffset.BaseValue ),
                    VTemperatureOffset = new HoldingRegisterAddress( this.VTemperatureOffset.BaseValue ),
                    WTemperatureOffset = new HoldingRegisterAddress( this.WTemperatureOffset.BaseValue ),
                };
            }
        }
        [XmlElement( "UTemperatureOffset" )]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue UTemperatureOffset { get; set; } =
    new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "VTemperatureOffset" )]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue VTemperatureOffset { get; set; } =
    new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "WTemperatureOffset" )]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue WTemperatureOffset { get; set; } =
    new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

    }
}
