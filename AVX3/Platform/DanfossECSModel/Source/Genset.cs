using System.Collections.ObjectModel;
using System.Xml.Serialization;
using System.Linq;
using HamJet.Models.Support;
using HamJet.Types.DanfossECSTypes;
using HoldingRegisterAddress = HamJet.Types.HJTypes.HoldingRegisterAddress;


namespace HamJet.Models.SystemModels.DanfossECS
{
    public class Genset : BindingModbusSystemFunction
    {
        private ModbusSystemFunctionCollection<GensetInverter> _inverters = new ModbusSystemFunctionCollection<GensetInverter>();
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public GensetBinding Binding
        {
            get
            {
                return new GensetBinding
                {
                    GlobalIndex = this.GlobalIndex,
                    PowerFeedback = this.PowerFeedbackAddress.NumericValue,
                    ModuleManualStatus = this.ModuleManualStatusAddress.NumericValue,
                    ModuleState = this.ModuleStateAddress.NumericValue,
                    Torque = this.TorqueAddress.NumericValue,
                    TorquePercent = this.TorquePercentAddress.NumericValue,
                    EngineStatus = this.EngineStatusAddress.NumericValue,
                    EngineFaults = this.EngineFaultsAddress.NumericValue,
                    EngineWarnings = this.EngineWarningsAddress.NumericValue,
                    EngineSpeed = this.EngineSpeedAddress.NumericValue,
                    GeneratorFaults = this.GeneratorFaultsAddress.NumericValue,
                    GeneratorWarnings = this.GeneratorWarningsAddress.NumericValue,
                    ResetCommand = this.ModuleResetCommandAddress.NumericValue
                };
            }
        }
        [XmlIgnore]
        public GensetBinding2 Binding2
        {
            get
            {
                return new GensetBinding2
                {
                    GlobalIndex = this.GlobalIndex,
                    PowerFeedback = this.PowerFeedbackAddress.NumericValue,
                    ModuleManualStatus = this.ModuleManualStatusAddress.NumericValue,
                    ModuleState = this.ModuleStateAddress.NumericValue,
                    Torque = this.TorqueAddress.NumericValue,
                    TorquePercent = this.TorquePercentAddress.NumericValue,
                    EngineStatus = this.EngineStatusAddress.NumericValue,
                    EngineFaults = this.EngineFaultsAddress.NumericValue,
                    EngineWarnings = this.EngineWarningsAddress.NumericValue,
                    EngineSpeed = this.EngineSpeedAddress.NumericValue,
                    GeneratorFaults = this.GeneratorFaultsAddress.NumericValue,
                    GeneratorWarnings = this.GeneratorWarningsAddress.NumericValue,
                    ModuleResetCommand = this.ModuleResetCommandAddress.NumericValue,
                    ModuleManualCommand = this.ModuleManualCommandAddress.NumericValue
                };
            }
        }

        [XmlIgnore]
        public override string Name => $"Genset [{Index}]";

        [XmlIgnore]
        public override string AbbreviatedName => $"Genset{Index}";

        [XmlIgnore]
        public InverterLayout InverterLayout { get; set; }

        [XmlIgnore]
        public InverterLayout2 InverterLayout2 { get; set; }

        [XmlElement( "PowerFeedbackAddress" )]
        [ModbusRegister( typeof( Power ) )]
        public HoldingRegisterAddressDataValue PowerFeedbackAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "ModuleManualStatusAddress" )]
        [ModbusRegister( typeof( ModuleManualStatusFlagID ) )]
        public HoldingRegisterAddressDataValue ModuleManualStatusAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "ModuleStateAddress" )]
        [ModbusRegister( typeof( GensetModuleState ) )]
        public HoldingRegisterAddressDataValue ModuleStateAddress { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "TorqueAddress" )]
        [ModbusRegister( typeof( Torque ) )]
        public HoldingRegisterAddressDataValue TorqueAddress { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "TorquePercentAddress" )]
        [ModbusRegister( typeof( Percentage ) )]
        public HoldingRegisterAddressDataValue TorquePercentAddress { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "EngineStatusAddress" )]
        [ModbusRegister( typeof( EngineStatusFlagID ) )]
        public HoldingRegisterAddressDataValue EngineStatusAddress { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "EngineFaultsAddress" )]
        [ModbusRegister( typeof( EngineFaultFlagID ) )]
        public HoldingRegisterAddressDataValue EngineFaultsAddress { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "EngineWarningsAddress" )]
        [ModbusRegister( typeof( EngineWarningFlagID ) )]
        public HoldingRegisterAddressDataValue EngineWarningsAddress { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "EngineSpeedAddress" )]
        [ModbusRegister( typeof( RPM ) )]
        public HoldingRegisterAddressDataValue EngineSpeedAddress { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "GeneratorFaultsAddress" )]
        [ModbusRegister( typeof( GensetFaultFlagID ) )]
        public HoldingRegisterAddressDataValue GeneratorFaultsAddress { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "GeneratorWarningsAddress" )]
        [ModbusRegister( typeof( GensetWarningFlagID ) )]
        public HoldingRegisterAddressDataValue GeneratorWarningsAddress { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement("ModuleResetCommandAddress")]
        [ModbusRegister( typeof( ModuleResetCommandFlagID ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue ModuleResetCommandAddress { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement("ModuleManualCommandAddress")]
        [ModbusRegister( typeof( ModuleManualCommandFlagID ), ModbusRegisterAccess.ReadWrite )]
        public HoldingRegisterAddressDataValue ModuleManualCommandAddress { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "ElectricMachine" )]
        public ElectricMachine ElectricMachine { get; set; } = new ElectricMachine();

        [XmlArray( "Inverters" )]
        [XmlArrayItem( "Inverter" )]
        public Collection<GensetInverter> Inverters
        {
            get
            {
                _inverters.SetIndices();
                _inverters.ToList().ForEach(
                    inverter =>
                    {
                        inverter.Layout = InverterLayout?.AsGensetInverterLayout;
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
