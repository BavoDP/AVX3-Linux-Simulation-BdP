
using System;
using System.Xml.Serialization;
using HamJet.Models.Support;
using HamJet.Types.CorvusESSTypes;

using HoldingRegisterAddress = HamJet.Types.HJTypes.HoldingRegisterAddress;

namespace HamJet.Models.SystemModels.CorvusESS
{
    [XmlInclude( typeof( DolphinGen4BatterySystemControllerLayout ) ), XmlInclude( typeof( DolphinGen1BatterySystemControllerLayout ) )]
    public abstract class BatterySystemControllerLayout : IModbusSystemFunctionLayout
    {
        [XmlIgnore]
        public abstract object Offsets { get; }
    }

    public class DolphinGen1BatterySystemControllerLayout : BatterySystemControllerLayout
    {
        [XmlIgnore]
        public Gen1BatterySystemControllerLayoutBinding Binding
        {
            get
            {
                return new Gen1BatterySystemControllerLayoutBinding
                {
                    Faults1Offset = new HoldingRegisterAddress( Faults1Offset.BaseValue ),
                    Faults2Offset = new HoldingRegisterAddress( Faults2Offset.BaseValue ),
                    Faults3Offset = new HoldingRegisterAddress( Faults3Offset.BaseValue ),
                    MinStateOfChargeConnectedStringsOffset = new HoldingRegisterAddress( MinStateOfChargeConnectedStringsOffset.BaseValue ),
                    MinStateOfChargeVisibleStringsOffset = new HoldingRegisterAddress( MinStateOfChargeVisibleStringsOffset.BaseValue ),
                    StateOfHealthOffset = new HoldingRegisterAddress( StateOfHealthOffset.BaseValue ),
                    AverageConnectedStringVoltageOffset = new HoldingRegisterAddress( AverageConnectedStringVoltageOffset.BaseValue ),
                    TotalPowerOffset = new HoldingRegisterAddress( TotalPowerOffset.BaseValue ),
                    TotalCurrentOffset = new HoldingRegisterAddress( TotalCurrentOffset.BaseValue ),
                    MaximumCellTemperatureOffset = new HoldingRegisterAddress( MaximumCellTemperatureOffset.BaseValue ),
                    MinimumCellTemperatureOffset = new HoldingRegisterAddress( MinimumCellTemperatureOffset.BaseValue ),
                    AmbientBatteryTemperature1Offset = new HoldingRegisterAddress( AmbientBatteryTemperature1Offset.BaseValue ),
                    AmbientBatteryTemperature2Offset = new HoldingRegisterAddress( AmbientBatteryTemperature2Offset.BaseValue ),
                    AvailableChargeEnergyOffset = new HoldingRegisterAddress( AvailableChargeEnergyOffset.BaseValue ),
                    AvailableDischargeEnergyOffset = new HoldingRegisterAddress( AvailableDischargeEnergyOffset.BaseValue ),
                    AvailableChargePowerOffset = new HoldingRegisterAddress( AvailableChargePowerOffset.BaseValue ),
                    AvailableDischargePowerOffset = new HoldingRegisterAddress( AvailableDischargePowerOffset.BaseValue ),
                    NumberConnectedStringsOffset = new HoldingRegisterAddress( NumberConnectedStringsOffset.BaseValue ),
                    BusVoltageOffset = new HoldingRegisterAddress( BusVoltageOffset.Value ),
                    HeartbeatOffset = new HoldingRegisterAddress( this.HeartbeatOffset.BaseValue ),
                };
            }
        }

        [XmlIgnore]
        public override object Offsets => this.Binding;

        [XmlElement( "Faults1Offset" )]
        [ModbusRegister( typeof( Faults1FlagID ) )]
        public HoldingRegisterAddressDataValue Faults1Offset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "Faults2Offset" )]
        [ModbusRegister( typeof( Faults2FlagID ) )]
        public HoldingRegisterAddressDataValue Faults2Offset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "Faults3Offset" )]
        [ModbusRegister( typeof( Faults3FlagID ) )]
        public HoldingRegisterAddressDataValue Faults3Offset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "MinStateOfChargeConnectedStringsOffset" )]
        [ModbusRegister( typeof( Percentage ) )]
        public HoldingRegisterAddressDataValue MinStateOfChargeConnectedStringsOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "MinStateOfChargeVisibleStringsOffset" )]
        [ModbusRegister( typeof( Percentage ) )]
        public HoldingRegisterAddressDataValue MinStateOfChargeVisibleStringsOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "StateOfHealthOffset" )]
        [ModbusRegister( typeof( Percentage ) )]
        public HoldingRegisterAddressDataValue StateOfHealthOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "AverageConnectedStringVoltageOffset" )]
        [ModbusRegister( typeof( Voltage ) )]
        public HoldingRegisterAddressDataValue AverageConnectedStringVoltageOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "TotalPowerOffset" )]
        [ModbusRegister( typeof( Power ) )]
        public HoldingRegisterAddressDataValue TotalPowerOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "TotalCurrentOffset" )]
        [ModbusRegister( typeof( Current ) )]
        public HoldingRegisterAddressDataValue TotalCurrentOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "MaximumCellTemperatureOffset" )]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue MaximumCellTemperatureOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "MinimumCellTemperatureOffset" )]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue MinimumCellTemperatureOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "AmbientBatteryTemperature1Offset" )]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue AmbientBatteryTemperature1Offset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "AmbientBatteryTemperature2Offset" )]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue AmbientBatteryTemperature2Offset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "AvailableChargeEnergyOffset" )]
        [ModbusRegister( typeof( Energy ) )]
        public HoldingRegisterAddressDataValue AvailableChargeEnergyOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "AvailableDischargeEnergyOffset" )]
        [ModbusRegister( typeof( Energy ) )]
        public HoldingRegisterAddressDataValue AvailableDischargeEnergyOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "AvailableChargePowerOffset" )]
        [ModbusRegister( typeof( Power ) )]
        public HoldingRegisterAddressDataValue AvailableChargePowerOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "AvailableDischargePowerOffset" )]
        [ModbusRegister( typeof( Power ) )]
        public HoldingRegisterAddressDataValue AvailableDischargePowerOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "NumberVisibleStringsOffset" )]
        [ModbusRegister( typeof( UInt16 ) )]
        public HoldingRegisterAddressDataValue NumberVisibleStringsOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "NumberConnectedStringsOffset" )]
        [ModbusRegister( typeof( UInt16 ) )]
        public HoldingRegisterAddressDataValue NumberConnectedStringsOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "BusVoltageOffset" )]
        [ModbusRegister( typeof( Voltage ) )]
        public HoldingRegisterAddressDataValue BusVoltageOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "HeartbeatOffset" )]
        [ModbusRegister( typeof( TimeFine ) )]
        public HoldingRegisterAddressDataValue HeartbeatOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );
    }

    public class DolphinGen4BatterySystemControllerLayout : BatterySystemControllerLayout
    {
        [XmlIgnore]
        public Gen4BatterySystemControllerLayoutBinding Binding
        {
            get
            {
                return new Gen4BatterySystemControllerLayoutBinding
                {
                    NumberConnectedStringsOffset = new HoldingRegisterAddress( NumberConnectedStringsOffset.Value ),
                    BusVoltageOffset = new HoldingRegisterAddress( BusVoltageOffset.Value ),
                    BusCurrentOffset = new HoldingRegisterAddress( BusCurrentOffset.Value ),
                    ChargeCurrentLimitOffset = new HoldingRegisterAddress( ChargeCurrentLimitOffset.Value ),
                    DischargeCurrentLimitOffset = new HoldingRegisterAddress( DischargeCurrentLimitOffset.Value ),
                    AvailableDischargeEnergyOffset = new HoldingRegisterAddress( AvailableDischargeEnergyOffset.Value ),
                    MinStateOfChargeConnectedStringsOffset = new HoldingRegisterAddress( MinStateOfChargeConnectedStringsOffset.Value ),
                    HeartbeatOffset = new HoldingRegisterAddress( this.HeartbeatOffset.BaseValue ),
                    PackControllerStatusOffset = new HoldingRegisterAddress( PackControllerStatusOffset.Value ),
                };
            }
        }

        [XmlIgnore]
        public override object Offsets => this.Binding;

        [XmlElement( "NumberStringsOffset" )]
        [ModbusRegister( typeof( UInt16 ) )]
        public HoldingRegisterAddressDataValue NumberStringsOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "NumberVisibleStringsOffset" )]
        [ModbusRegister( typeof( UInt16 ) )]
        public HoldingRegisterAddressDataValue NumberVisibleStringsOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "NumberConnectedStringsOffset" )]
        [ModbusRegister( typeof( UInt16 ) )]
        public HoldingRegisterAddressDataValue NumberConnectedStringsOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "NumberFaultedStringsOffset" )]
        [ModbusRegister( typeof( UInt16 ) )]
        public HoldingRegisterAddressDataValue NumberFaultedStringsOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "BusVoltageOffset" )]
        [ModbusRegister( typeof( Voltage ) )]
        public HoldingRegisterAddressDataValue BusVoltageOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "BusCurrentOffset" )]
        [ModbusRegister( typeof( Current ) )]
        public HoldingRegisterAddressDataValue BusCurrentOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Percentage ) )]
        public HoldingRegisterAddressDataValue MinStateOfChargeConnectedStringsOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Percentage ) )]
        public HoldingRegisterAddressDataValue MinStateOfHealthConnectedStringsOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "AvailableDischargeEnergyOffset" )]
        [ModbusRegister( typeof( Energy ) )]
        public HoldingRegisterAddressDataValue AvailableDischargeEnergyOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "ChargeCurrentLimitOffset" )]
        [ModbusRegister( typeof( Current ) )]
        public HoldingRegisterAddressDataValue ChargeCurrentLimitOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "DischargeCurrentLimitOffset" )]
        [ModbusRegister( typeof( Current ) )]
        public HoldingRegisterAddressDataValue DischargeCurrentLimitOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "AverageCellTemperatureOffset" )]
        [ModbusRegister( typeof( TemperatureCoarse ) )]
        public HoldingRegisterAddressDataValue AverageCellTemperatureOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "MaximumCellTemperatureOffset" )]
        [ModbusRegister( typeof( TemperatureCoarse ) )]
        public HoldingRegisterAddressDataValue MaximumCellTemperatureOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "MinimumCellTemperatureOffset" )]
        [ModbusRegister( typeof( TemperatureCoarse ) )]
        public HoldingRegisterAddressDataValue MinimumCellTemperatureOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "AverageCellVoltageOffset" )]
        [ModbusRegister( typeof( VoltageFine ) )]
        public HoldingRegisterAddressDataValue AverageCellVoltageOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "MaximumCellVoltageOffset" )]
        [ModbusRegister( typeof( VoltageFine ) )]
        public HoldingRegisterAddressDataValue MaximumCellVoltageOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "MinimumCellVoltageOffset" )]
        [ModbusRegister( typeof( VoltageFine ) )]
        public HoldingRegisterAddressDataValue MinimumCellVoltageOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "HeartbeatOffset" )]
        [ModbusRegister( typeof( TimeLong ) )]
        public HoldingRegisterAddressDataValue HeartbeatOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement("PackControllerStatusOffset")]
        [ModbusRegister(typeof(PackControllerStatusFlagID))]
        public HoldingRegisterAddressDataValue PackControllerStatusOffset { get; set; } =
            new HoldingRegisterAddressDataValue(HoldingRegisterAddress.Values.NotFitted);
    }

    [XmlInclude( typeof( DolphinGen4BatterySystemControllerFaultsLayout ) )]
    public abstract class BatterySystemControllerFaultsLayout : IModbusSystemFunctionLayout
    {
        [XmlIgnore]
        public abstract object Offsets { get; }
    }

    public class DolphinGen4BatterySystemControllerFaultsLayout : BatterySystemControllerFaultsLayout
    {
        [XmlIgnore]
        public Gen4BatterySystemControllerFaultsLayoutBinding Binding =>
            new Gen4BatterySystemControllerFaultsLayoutBinding
            {
                FaultFlagsOffset = new HoldingRegisterAddress( this.FaultFlagsOffset.BaseValue ),
                WarningFlagsOffset = new HoldingRegisterAddress( this.WarningFlagsOffset.BaseValue ),
            };

        [XmlIgnore]
        public override object Offsets => this.Binding;

        [XmlElement( "FaultFlagsOffset" )]
        [ModbusRegister( typeof( Gen4FaultsFlagID ) )]
        public HoldingRegisterAddressDataValue FaultFlagsOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "WarningFlagsOffset" )]
        [ModbusRegister( typeof( Gen4WarningsFlagID ) )]
        public HoldingRegisterAddressDataValue WarningFlagsOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );
    }
}
