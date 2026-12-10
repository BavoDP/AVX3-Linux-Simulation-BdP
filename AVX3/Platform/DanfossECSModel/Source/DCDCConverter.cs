using System.Xml.Serialization;
using HamJet.Models.Support;
using HamJet.Types.DanfossECSTypes;
using HamJet.Types.HJTypes;


namespace HamJet.Models.SystemModels.DanfossECS
{
    public class DCDCConverter : BindingModbusSystemFunction
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public DCDCConverterBinding Binding
        {
            get
            {
                return new DCDCConverterBinding
                {
                    GlobalIndex = this.GlobalIndex,
                    BaseAddress = this.BaseAddress.NumericValue
                };
            }
        }

        [XmlIgnore]
        public override string Name => $"DC-DC Converter [{Index}]";

        [XmlIgnore]
        public override string AbbreviatedName => $"Converter{Index}";


        [XmlElement]
        public HoldingRegisterAddressDataValue BaseAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlIgnore]
        public DCDCConverterLayout Layout { get; set; }

        [XmlIgnore]
        public override BindingSubSection[] SubSections => new BindingSubSection[]
        {
            // Note: The DC-DC Converter Binding SubSection is currently empty, as the Binding struct only contains the BaseAddress
            new BindingSubSection( new BindingFromSystemFunction( this, Binding ), (int)DCDCConverterSubSections.Binding ),
            new BindingSubSection( new BindingFromLayout( Layout, BaseAddress ), (int)DCDCConverterSubSections.Layout ),
        };
    }

    [XmlInclude( typeof( V1DCDCConverterLayout ) ), XmlInclude( typeof( V2DCDCConverterLayout ) )]
    public abstract class DCDCConverterLayout : IModbusSystemFunctionLayout
    {
        [XmlIgnore]
        public abstract object Offsets { get; }
    }

    public class V1DCDCConverterLayout : DCDCConverterLayout
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public V1DCDCConverterLayoutBinding Binding
        {
            get
            {
                return new V1DCDCConverterLayoutBinding
                {
                    StatusOffset = this.StatusOffset.NumericValue,
                    HighestTemperatureOffset = this.HighestTemperatureOffset.NumericValue,
                    FaultsOffset = this.FaultsOffset.NumericValue
                };
            }
        }

        [XmlIgnore]
        public override object Offsets => this.Binding;

        [XmlElement]
        [ModbusRegister( typeof( V1ConverterStatusFlagID ) )]
        public HoldingRegisterAddressDataValue StatusOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue HighestTemperatureOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( V1ConverterFaultFlagID ) )]
        public HoldingRegisterAddressDataValue FaultsOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( HamJet.Types.DanfossECSTypes.Power ) )]
        public HoldingRegisterAddressDataValue PowerOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );
    }

    public class V2DCDCConverterLayout : DCDCConverterLayout
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public V2DCDCConverterLayoutBinding Binding
        {
            get
            {
                return new V2DCDCConverterLayoutBinding
                {
                    StatusOffset = this.StatusOffset.NumericValue,
                    StateOffset = this.StateOffset.NumericValue,
                    WarningsOffset = this.WarningsOffset.NumericValue,
                    FaultsOffset = this.FaultsOffset.NumericValue,
                    JunctionTemperatureOffset = this.JunctionTemperatureOffset.NumericValue,
                    BasePlateTemperatureOffset = this.BasePlateTemperatureOffset.NumericValue
                };
            }
        }

        [XmlIgnore]
        public override object Offsets => this.Binding;

        [XmlElement]
        [ModbusRegister( typeof( V2DCDCConverterStatusFlagID ) )]
        public HoldingRegisterAddressDataValue StatusOffset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( V2ConverterState ) )]
        public HoldingRegisterAddressDataValue StateOffset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( V2DCDCConverterWarningFlagID ) )]
        public HoldingRegisterAddressDataValue WarningsOffset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( V2DCDCConverterFaultFlagID ) )]
        public HoldingRegisterAddressDataValue FaultsOffset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue JunctionTemperatureOffset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue BasePlateTemperatureOffset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );
    }

}
