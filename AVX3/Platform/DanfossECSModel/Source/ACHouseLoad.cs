using System;
using System.Collections.ObjectModel;
using System.Linq;
using System.Xml.Serialization;
using HamJet.Models.Support;
using HamJet.Types.DanfossECSTypes;

namespace HamJet.Models.SystemModels.DanfossECS
{
    public class ACHouseLoad : BindingModbusSystemFunction
    {
        private ModbusSystemFunctionCollection<HouseInverter> _inverters = new ModbusSystemFunctionCollection<HouseInverter>();

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public ACHouseLoadBinding Binding
        {
            get
            {
                return new ACHouseLoadBinding
                {
                    GlobalIndex = this.GlobalIndex,
                    ModuleState = this.ModuleStateAddress.NumericValue,
                    ModuleManualStatus = this.ModuleManualStatusAddress.NumericValue,
                    TransformerWarnings = this.TransformerWarningsAddress.NumericValue,
                    TransformerFaults = this.TransformerFaultsAddress.NumericValue,
                    Frequency = this.FrequencyAddress.NumericValue,
                    ACVoltage = this.ACVoltageAddress.NumericValue,
                    DCVoltage = this.DCVoltageAddress.NumericValue,
                    Current = this.CurrentAddress.NumericValue,
                    Power = this.PowerAddress.NumericValue,
                    TransformerUWindingTemperature = this.TransformerUWindingTemperatureAddress.NumericValue,
                    TransformerVWindingTemperature = this.TransformerVWindingTemperatureAddress.NumericValue,
                    TransformerWWindingTemperature =  this.TransformerWWindingTemperatureAddress.NumericValue,
                    FilterTemperature = this.FilterTemperatureAddress.NumericValue,
                    ResetCommand = this.ModuleResetCommandAddress.NumericValue
                };
            }
        }

        [XmlIgnore()]
        public ACHouseLoadBinding2 Binding2
        {
            get
            {
                return new ACHouseLoadBinding2
                {
                    GlobalIndex = this.GlobalIndex,
                    ModuleState = this.ModuleStateAddress.NumericValue,
                    ModuleManualStatus = this.ModuleManualStatusAddress.NumericValue,
                    TransformerWarnings = this.TransformerWarningsAddress.NumericValue,
                    TransformerFaults = this.TransformerFaultsAddress.NumericValue,
                    Frequency = this.FrequencyAddress.NumericValue,
                    ACVoltage = this.ACVoltageAddress.NumericValue,
                    DCVoltage = this.DCVoltageAddress.NumericValue,
                    Current = this.CurrentAddress.NumericValue,
                    Power = this.PowerAddress.NumericValue,
                    TransformerUWindingTemperature = this.TransformerUWindingTemperatureAddress.NumericValue,
                    TransformerVWindingTemperature = this.TransformerVWindingTemperatureAddress.NumericValue,
                    TransformerWWindingTemperature =  this.TransformerWWindingTemperatureAddress.NumericValue,
                    FilterTemperature =  this.FilterTemperatureAddress.NumericValue,
                    ModuleResetCommand = this.ModuleResetCommandAddress.NumericValue,
                    ModuleManualCommand = this.ModuleManualCommandAddress.NumericValue
                };
            }
        }

        [XmlIgnore]
        public override string Name => $"AC House Load [{Index}]";

        [XmlIgnore]
        public override string AbbreviatedName => $"ACHouseLoad{Index}";

        [XmlIgnore]
        public InverterLayout InverterLayout { get; set; }

        [XmlIgnore]
        public InverterLayout2 InverterLayout2 { get; set; }

        [XmlElement]
        [ModbusRegister( typeof( HotelModuleState ) )]
        public HoldingRegisterAddressDataValue ModuleStateAddress { get; set; } =
        new HoldingRegisterAddressDataValue( Types.HJTypes.HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( ModuleManualStatusFlagID ) )]
        public HoldingRegisterAddressDataValue ModuleManualStatusAddress { get; set; } =
        new HoldingRegisterAddressDataValue( Types.HJTypes.HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( TransformerWarningFlagID ) )]
        public HoldingRegisterAddressDataValue TransformerWarningsAddress { get; set; } =
        new HoldingRegisterAddressDataValue( Types.HJTypes.HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( TransformerFaultFlagID ) )]
        public HoldingRegisterAddressDataValue TransformerFaultsAddress { get; set; } =
        new HoldingRegisterAddressDataValue( Types.HJTypes.HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Frequency ) )]
        public HoldingRegisterAddressDataValue FrequencyAddress { get; set; } =
          new HoldingRegisterAddressDataValue( Types.HJTypes.HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Voltage ) )]
        public HoldingRegisterAddressDataValue ACVoltageAddress { get; set; } =
        new HoldingRegisterAddressDataValue( Types.HJTypes.HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Voltage ) )]
        public HoldingRegisterAddressDataValue DCVoltageAddress { get; set; } =
        new HoldingRegisterAddressDataValue( Types.HJTypes.HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Current ) )]
        public HoldingRegisterAddressDataValue CurrentAddress { get; set; } =
        new HoldingRegisterAddressDataValue( Types.HJTypes.HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Power ) )]
        public HoldingRegisterAddressDataValue PowerAddress { get; set; } =
        new HoldingRegisterAddressDataValue( Types.HJTypes.HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue TransformerUWindingTemperatureAddress { get; set; } =
        new HoldingRegisterAddressDataValue( Types.HJTypes.HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue TransformerVWindingTemperatureAddress { get; set; } =
        new HoldingRegisterAddressDataValue( Types.HJTypes.HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue TransformerWWindingTemperatureAddress { get; set; } =
        new HoldingRegisterAddressDataValue( Types.HJTypes.HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue FilterTemperatureAddress { get; set; } =
        new HoldingRegisterAddressDataValue( Types.HJTypes.HoldingRegisterAddress.Values.NotFitted );

        [XmlElement]
        [ModbusRegister( typeof( ModuleResetCommandFlagID ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue ModuleResetCommandAddress { get; set; } =
        new HoldingRegisterAddressDataValue( Types.HJTypes.HoldingRegisterAddress.Values.NotFitted  );

        [XmlElement]
        [ModbusRegister( typeof( ModuleManualCommandFlagID ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue ModuleManualCommandAddress { get; set; } =
        new HoldingRegisterAddressDataValue( Types.HJTypes.HoldingRegisterAddress.Values.NotFitted  );

        [XmlArray( "Inverters" )]
        [XmlArrayItem( "Inverter" )]
        public Collection<HouseInverter> Inverters
        {
            get
            {
                _inverters.SetIndices();
                _inverters.ToList().ForEach(
                    inverter =>
                    {
                        inverter.Layout = InverterLayout?.AsHouseInverterLayout;
                        inverter.Layout2 = InverterLayout2;
                    } );
                return _inverters;
            }
        }

        // PENDING: Binding 1 Support based on Package Version?
        [XmlIgnore]
        public override BindingSubSection[] SubSections => base.SingleSubSection( this.Binding2 );
    }
}
