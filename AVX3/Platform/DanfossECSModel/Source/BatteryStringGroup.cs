using HamJet.Models.Support;
using System.Xml.Serialization;
using System.Collections.Generic;
using HamJet.Types.DanfossECSTypes;
using HoldingRegisterAddress = HamJet.Types.HJTypes.HoldingRegisterAddress;
using System;

namespace HamJet.Models.SystemModels.DanfossECS
{
    [XmlInclude( typeof( V1BatteryStringGroupLayout ) )]
    [XmlInclude( typeof( V2BatteryStringGroupLayout ) )]
    public abstract class BatteryStringGroupLayout : IModbusSystemFunctionLayout
    {
        [XmlElement]
        [ModbusRegister( typeof( Power ) )]
        public HoldingRegisterAddressDataValue PowerOffset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [ModbusRegister( typeof( Voltage ) )]
        public HoldingRegisterAddressDataValue VoltageOffset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [ModbusRegister( typeof( UInt16 ) )]
        public HoldingRegisterAddressDataValue ConnectedStringCountOffset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Percentage ) )]
        public HoldingRegisterAddressDataValue StateOfChargeOffset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlIgnore]
        public abstract object Offsets { get; }
    }

    public class V1BatteryStringGroupLayout : BatteryStringGroupLayout
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public V1BatteryStringGroupLayoutBinding Binding
        {
            get
            {
                return new V1BatteryStringGroupLayoutBinding
                {
                    ModuleStateOffset = this.ModuleStateOffset.NumericValue,
                    WarningsOffset = this.WarningsOffset.NumericValue,
                    FaultsOffset = this.FaultsOffset.NumericValue,
                    PowerOffset = this.PowerOffset.NumericValue,
                    VoltageOffset = this.VoltageOffset.NumericValue,
                    CoilPackTemperatureOffset = this.CoilPackTemperatureOffset.NumericValue,
                    ConnectedStringCountOffset = this.ConnectedStringCountOffset.NumericValue,
                    StateOfChargeOffset = this.StateOfChargeOffset.NumericValue,
                };
            }
        }

        [XmlIgnore]
        public override object Offsets => this.Binding;

        [XmlElement]
        [ModbusRegister( typeof( V1ModuleState ) )]
        public HoldingRegisterAddressDataValue ModuleStateOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( BatteryStringGroupWarningFlagID ) )]
        public HoldingRegisterAddressDataValue WarningsOffset { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( BatteryStringGroupFaultFlagID ) )]
        public HoldingRegisterAddressDataValue FaultsOffset { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue CoilPackTemperatureOffset { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );
    }

    public class V2BatteryStringGroupLayout : BatteryStringGroupLayout
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public V2BatteryStringGroupLayoutBinding Binding
        {
            get
            {
                return new V2BatteryStringGroupLayoutBinding
                {
                    StatusOffset = this.StatusOffset.NumericValue,
                    ModuleStateOffset = this.ModuleStateOffset.NumericValue,
                    ModuleManualStatusOffset = this.ManualStatusOffset.NumericValue,
                    WarningsOffset = this.WarningsOffset.NumericValue,
                    FaultsOffset = this.FaultsOffset.NumericValue,
                    PowerOffset = this.PowerOffset.NumericValue,
                    VoltageOffset = this.VoltageOffset.NumericValue,
                    BatteryBusVoltageOffset = this.BatteryBusVoltageOffset.NumericValue,
                    InductorUTemperatureOffset = this.InductorUTemperatureOffset.NumericValue,
                    InductorVTemperatureOffset = this.InductorVTemperatureOffset.NumericValue,
                    InductorWTemperatureOffset = this.InductorWTemperatureOffset.NumericValue,
                    ConnectedStringCountOffset = this.ConnectedStringCountOffset.NumericValue,
                    StateOfChargeOffset = this.StateOfChargeOffset.NumericValue,
                    EstimatedRemainingBatteryTimeOffset = this.EstimatedRemainingBatteryTimeOffset.NumericValue,
                };
            }
        }

        [XmlIgnore]
        public override object Offsets => this.Binding;

        [XmlElement]
        [ModbusRegister( typeof( BatteryStringGroupStatusFlagID ) )]
        public HoldingRegisterAddressDataValue StatusOffset { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( V2StoreModuleState ) )]
        public HoldingRegisterAddressDataValue ModuleStateOffset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( ModuleManualStatusFlagID ) )]
        public HoldingRegisterAddressDataValue ManualStatusOffset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( BatteryStringGroupWarningFlagID ) )]
        public HoldingRegisterAddressDataValue WarningsOffset { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( BatteryStringGroupFaultFlagID ) )]
        public HoldingRegisterAddressDataValue FaultsOffset { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue InductorUTemperatureOffset { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue InductorVTemperatureOffset { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue InductorWTemperatureOffset { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [ModbusRegister( typeof( Voltage ) )]
        public HoldingRegisterAddressDataValue BatteryBusVoltageOffset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Time ) )]
        public HoldingRegisterAddressDataValue EstimatedRemainingBatteryTimeOffset { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

    }

    public class BatteryStringGroup : BindingModbusSystemFunction
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public BatteryStringGroupBinding Binding
        {
            get
            {
                return new BatteryStringGroupBinding
                {
                    GlobalIndex = this.GlobalIndex,
                    BaseAddress = this.BaseAddress.NumericValue,
                    ResetCommand = this.ModuleResetCommandAddress.NumericValue
                };
            }
        }

        [XmlIgnore]
        public BatteryStringGroupBinding2 Binding2
        {
            get
            {
                return new BatteryStringGroupBinding2
                {
                    GlobalIndex = this.GlobalIndex,
                    BaseAddress = this.BaseAddress.NumericValue,
                    ModuleResetCommand = this.ModuleResetCommandAddress.NumericValue,
                    ModuleManualCommand = this.ModuleManualCommandAddress.NumericValue
                };
            }
        }
        [XmlIgnore]
        public override string Name => $"Battery String Group [{Index}]";

        [XmlIgnore]
        public override string AbbreviatedName => $"StringGroup{Index}";

        [XmlElement]
        public HoldingRegisterAddressDataValue BaseAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( ModuleResetCommandFlagID ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue ModuleResetCommandAddress { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( ModuleManualCommandFlagID ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue ModuleManualCommandAddress { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlIgnore]
        public BatteryStringGroupLayout Layout { get; set; }

        [XmlElement]
        public DCDCConverter DCDCConverter { get; set; } = new DCDCConverter();

        [XmlIgnore]
        public override BindingSubSection[] SubSections => new BindingSubSection[]
        {
            // PENDING: Binding 1 Support based on Package Version?
            new BindingSubSection( new BindingFromSystemFunction( this, Binding2 ), (int)BatteryStringGroupSubSections.Binding ),
            new BindingSubSection( new BindingFromLayout( Layout, BaseAddress ), (int)BatteryStringGroupSubSections.Layout ),
        };

    }
}
