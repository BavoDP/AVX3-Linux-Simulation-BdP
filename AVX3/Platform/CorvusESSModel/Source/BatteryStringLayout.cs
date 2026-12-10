
using HamJet.Models.Support;
using HamJet.Types.CorvusESSTypes;
using System.Xml.Serialization;

using HoldingRegisterAddress = HamJet.Types.HJTypes.HoldingRegisterAddress;

namespace HamJet.Models.SystemModels.CorvusESS
{
    [XmlInclude( typeof( DolphinGen1BatteryStringLayout ) ), XmlInclude( typeof( DolphinGen4BatteryStringLayout ) )]
    public abstract class BatteryStringLayout : IModbusSystemFunctionLayout
    {
        [XmlIgnore]
        public abstract object Offsets { get; }
    }

    public class DolphinGen1BatteryStringLayout : BatteryStringLayout
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public Gen1BatteryStringLayoutBinding Binding
        {
            get
            {
                return new Gen1BatteryStringLayoutBinding
                {
                    StatusOffset = new HoldingRegisterAddress( this.StatusOffset.BaseValue ),
                    StateOfChargeOffset = new HoldingRegisterAddress( this.StateOfChargeOffset.BaseValue ),
                    AverageStateOfChargeOffset = new HoldingRegisterAddress( this.AverageStateOfChargeOffset.BaseValue ),
                    StateOfHealthOffset = new HoldingRegisterAddress( this.StateOfHealthOffset.BaseValue ),
                    TotalVoltageOffset = new HoldingRegisterAddress( this.TotalVoltageOffset.BaseValue ),
                    CurrentOffset = new HoldingRegisterAddress( this.CurrentOffset.BaseValue ),
                    CellMinimumVoltageOffset = new HoldingRegisterAddress( this.CellMinimumVoltageOffset.BaseValue ),
                    CellMaximumVoltageOffset = new HoldingRegisterAddress( this.CellMaximumVoltageOffset.BaseValue ),
                    CellAverageVoltageOffset = new HoldingRegisterAddress( this.CellAverageVoltageOffset.BaseValue ),
                    CellMinimumTemperatureOffset = new HoldingRegisterAddress( this.CellMinimumTemperatureOffset.BaseValue ),
                    CellMaximumTemperatureOffset = new HoldingRegisterAddress( this.CellMaximumTemperatureOffset.BaseValue ),
                    CellAverageTemperatureOffset = new HoldingRegisterAddress( this.CellAverageTemperatureOffset.BaseValue ),
                    CellMinimumBalanceOffset = new HoldingRegisterAddress( this.CellMinimumBalanceOffset.BaseValue ),
                    CellMaximumBalanceOffset = new HoldingRegisterAddress( this.CellMaximumBalanceOffset.BaseValue ),
                    CellAverageBalanceOffset = new HoldingRegisterAddress( this.CellAverageBalanceOffset.BaseValue )
                };
            }
        }

        [XmlIgnore]
        public override object Offsets => Binding;

        [XmlElement( "StatusOffset" )]
        [ModbusRegister( typeof( StringStatus ) )]
        public HoldingRegisterAddressDataValue StatusOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "StateOfChargeOffset" )]
        [ModbusRegister( typeof( Percentage ) )]
        public HoldingRegisterAddressDataValue StateOfChargeOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "AverageStateOfChargeOffset" )]
        [ModbusRegister( typeof( Percentage ) )]
        public HoldingRegisterAddressDataValue AverageStateOfChargeOffset { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "StateOfHealthOffset" )]
        [ModbusRegister( typeof( PercentageFine ) )]
        public HoldingRegisterAddressDataValue StateOfHealthOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "TotalVoltageOffset" )]
        [ModbusRegister( typeof( Voltage ) )]
        public HoldingRegisterAddressDataValue TotalVoltageOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "CurrentOffset" )]
        [ModbusRegister( typeof( Current ) )]
        public HoldingRegisterAddressDataValue CurrentOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "CellMinimumVoltageOffset" )]
        [ModbusRegister( typeof( VoltageLow ) )]
        public HoldingRegisterAddressDataValue CellMinimumVoltageOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "CellMaximumVoltageOffset" )]
        [ModbusRegister( typeof( VoltageLow ) )]
        public HoldingRegisterAddressDataValue CellMaximumVoltageOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "CellAverageVoltageOffset" )]
        [ModbusRegister( typeof( VoltageLow ) )]
        public HoldingRegisterAddressDataValue CellAverageVoltageOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "CellMinimumTemperatureOffset" )]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue CellMinimumTemperatureOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "CellMaximumTemperatureOffset" )]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue CellMaximumTemperatureOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "CellAverageTemperatureOffset" )]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue CellAverageTemperatureOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "CellMinimumBalanceOffset" )]
        [ModbusRegister( typeof( Percentage ) )]
        public HoldingRegisterAddressDataValue CellMinimumBalanceOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "CellMaximumBalanceOffset" )]
        [ModbusRegister( typeof( Percentage ) )]
        public HoldingRegisterAddressDataValue CellMaximumBalanceOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "CellAverageBalanceOffset" )]
        [ModbusRegister( typeof( Percentage ) )]
        public HoldingRegisterAddressDataValue CellAverageBalanceOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );
    }

    public class DolphinGen4BatteryStringLayout : BatteryStringLayout
    {
        [XmlIgnore]
        public Gen4BatteryStringLayoutBinding Binding
        {
            get
            {
                return new Gen4BatteryStringLayoutBinding
                {
                    DetailedStatusOffset = new HoldingRegisterAddress( DetailedStatusOffset.BaseValue ),
                    StringVoltageOffset = new HoldingRegisterAddress( StringVoltageOffset.BaseValue ),
                    StringBusVoltageOffset = new HoldingRegisterAddress( StringBusVoltageOffset.BaseValue ),
                    StateOfChargeOffset = new HoldingRegisterAddress( this.StateOfChargeOffset.BaseValue ),
                    StateOfHealthOffset = new HoldingRegisterAddress( this.StateOfHealthOffset.BaseValue ),
                    CurrentOffset = new HoldingRegisterAddress( this.CurrentOffset.BaseValue ),
                    CellMinimumVoltageOffset = new HoldingRegisterAddress( this.CellMinimumVoltageOffset.BaseValue ),
                    CellMaximumVoltageOffset = new HoldingRegisterAddress( this.CellMaximumVoltageOffset.BaseValue ),
                    CellAverageVoltageOffset = new HoldingRegisterAddress( this.CellAverageVoltageOffset.BaseValue ),
                    CellMinimumTemperatureOffset = new HoldingRegisterAddress( this.CellMinimumTemperatureOffset.BaseValue ),
                    CellMaximumTemperatureOffset = new HoldingRegisterAddress( this.CellMaximumTemperatureOffset.BaseValue ),
                    CellAverageTemperatureOffset = new HoldingRegisterAddress( this.CellAverageTemperatureOffset.BaseValue ),
                    RedundancyLostOffset = new HoldingRegisterAddress( this.RedundancyLostOffset.BaseValue ),
                    AverageStateOfChargeOffset = new HoldingRegisterAddress( this.AverageStateOfChargeOffset.BaseValue ),
                };
            }
        }

        [XmlIgnore]
        public override object Offsets => this.Binding;

        [XmlElement( "DetailedStatusOffset" )]
        [ModbusRegister( typeof( Gen4BatteryStringDetailedStatus ) )]
        public HoldingRegisterAddressDataValue DetailedStatusOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "StringVoltageOffset" )]
        [ModbusRegister( typeof( Voltage ) )]
        public HoldingRegisterAddressDataValue StringVoltageOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "StringBusVoltageOffset" )]
        [ModbusRegister( typeof( Voltage ) )]
        public HoldingRegisterAddressDataValue StringBusVoltageOffset { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "StateOfChargeOffset" )]
        [ModbusRegister( typeof( Percentage ) )]
        public HoldingRegisterAddressDataValue StateOfChargeOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "AverageStateOfChargeOffset" )]
        [ModbusRegister( typeof( Percentage ) )]
        public HoldingRegisterAddressDataValue AverageStateOfChargeOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "StateOfHealthOffset" )]
        [ModbusRegister( typeof( Percentage ) )]
        public HoldingRegisterAddressDataValue StateOfHealthOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "CurrentOffset" )]
        [ModbusRegister( typeof( Current ) )]
        public HoldingRegisterAddressDataValue CurrentOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "ChargeCurrentLimitOffset" )]
        [ModbusRegister( typeof( Current ) )]
        public HoldingRegisterAddressDataValue ChargeCurrentLimitOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "DischargeCurrentLimitOffset" )]
        [ModbusRegister( typeof( Current ) )]
        public HoldingRegisterAddressDataValue DischargeCurrentLimitOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "CellMinimumVoltageOffset" )]
        [ModbusRegister( typeof( VoltageFine ) )]
        public HoldingRegisterAddressDataValue CellMinimumVoltageOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "CellMaximumVoltageOffset" )]
        [ModbusRegister( typeof( VoltageFine ) )]
        public HoldingRegisterAddressDataValue CellMaximumVoltageOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "CellAverageVoltageOffset" )]
        [ModbusRegister( typeof( VoltageFine ) )]
        public HoldingRegisterAddressDataValue CellAverageVoltageOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "CellMinimumTemperatureOffset" )]
        [ModbusRegister( typeof( TemperatureCoarse ) )]
        public HoldingRegisterAddressDataValue CellMinimumTemperatureOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "CellMaximumTemperatureOffset" )]
        [ModbusRegister( typeof( TemperatureCoarse ) )]
        public HoldingRegisterAddressDataValue CellMaximumTemperatureOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "CellAverageTemperatureOffset" )]
        [ModbusRegister( typeof( TemperatureCoarse ) )]
        public HoldingRegisterAddressDataValue CellAverageTemperatureOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "RedundancyLostOffset" )]
        [ModbusRegister( typeof( StringRedundancyStatusFlagID ) )]
        public HoldingRegisterAddressDataValue RedundancyLostOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );
    }

    [XmlInclude( typeof( DolphinGen4BatteryStringFaultsLayout ) )]
    public abstract class BatteryStringFaultsLayout : IModbusSystemFunctionLayout
    {
        [XmlIgnore]
        public abstract object Offsets { get; }
    }

    public class DolphinGen4BatteryStringFaultsLayout : BatteryStringFaultsLayout
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public Gen4BatteryStringFaultsLayoutBinding Binding
        {
            get
            {
                return new Gen4BatteryStringFaultsLayoutBinding
                {
                    StringFaultFlagsOffset = new HoldingRegisterAddress( this.StringFaultFlagsOffset.BaseValue ),
                    StringWarningFlagsOffset = new HoldingRegisterAddress( this.StringWarningFlagsOffset.BaseValue ),
                };
            }
        }

        [XmlIgnore]
        public override object Offsets => this.Binding;

        [XmlElement( "StringFaultFlagsOffset" )]
        [ModbusRegister( typeof( Gen4StringFaultsFlagID ) )]
        public HoldingRegisterAddressDataValue StringFaultFlagsOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "StringWarningFlagsOffset" )]
        [ModbusRegister( typeof( Gen4StringWarningsFlagID ) )]
        public HoldingRegisterAddressDataValue StringWarningFlagsOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );
    }
}
