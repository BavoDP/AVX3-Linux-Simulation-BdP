using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Types.DanfossECSTypes;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.DanfossECS
{
    public abstract class Inverter : BindingModbusSystemFunction
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public InverterBinding InverterBinding
        {
            get
            {
                return new InverterBinding
                {
                    BaseAddress1 = this.BaseAddress1.NumericValue,
                    BaseAddress2 = this.BaseAddress2.NumericValue,
                };
            }
        }

        [XmlIgnore]
        public override string Name => $"Inverter [{Index}]";

        [XmlIgnore]
        public override string AbbreviatedName => $"Inverter{Index}";

        [XmlElement( "BaseAddress1" )]
        public HoldingRegisterAddressDataValue BaseAddress1 { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "BaseAddress2" )]
        public HoldingRegisterAddressDataValue BaseAddress2 { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlIgnore]
        public InverterLayout Layout { get; set; }

        [XmlIgnore]
        public InverterLayout2 Layout2 { get; set; }
    }

    [XmlInclude( typeof( V1InverterLayout ) ), XmlInclude( typeof( V2InverterLayout1 ) )]
    public abstract class InverterLayout : IModbusSystemFunctionLayout
    {
        [XmlIgnore]
        public abstract object Offsets { get; }

        [XmlIgnore]
        public InverterLayout AsPropulsionInverterLayout
        {
            get
            {
                if ( this is V2InverterLayout1 v2Layout )
                {
                    // V2 has a specific Propulsion Inverter Layout type, even though the data is the same:
                    return new V2PropulsionInverterLayout1 ( v2Layout );
                }
                else
                {
                    // No specialised Layout type
                    return this;
                }
            }
        }

        [XmlIgnore]
        public InverterLayout AsGensetInverterLayout
        {
            get
            {
                if ( this is V2InverterLayout1 v2Layout )
                {
                    // V2 has a specific Genset Inverter Layout type, even though the data is the same:
                    return new V2GensetInverterLayout1( v2Layout );
                }
                else
                {
                    // No specialised Layout type
                    return this;
                }
            }
        }

        [XmlIgnore]
        public InverterLayout AsHouseInverterLayout
        {
            get
            {
                if ( this is V2InverterLayout1 v2Layout )
                {
                    // V2 has a specific House Inverter Layout type, even though the data is the same:
                    return new V2HouseInverterLayout1( v2Layout );
                }
                else
                {
                    // No specialised Layout type
                    return this;
                }
            }
        }
    }

    [XmlInclude( typeof( V2InverterLayout2 ) )]
    public abstract class InverterLayout2 : IModbusSystemFunctionLayout
    {
        [XmlIgnore]
        public abstract object Offsets { get; }
    }


    public class V1InverterLayout : InverterLayout
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public V1InverterLayoutBinding Binding
        {
            get
            {
                return new V1InverterLayoutBinding
                {
                    StatusOffset = new HoldingRegisterAddress( this.StatusOffset.BaseValue ),
                    HighestTemperatureOffset = new HoldingRegisterAddress( this.HighestTemperatureOffset.BaseValue ),
                    Faults1Offset = new HoldingRegisterAddress( this.Faults1Offset.BaseValue ),
                    Faults2Offset = new HoldingRegisterAddress( this.Faults2Offset.BaseValue ),
                    WarningOffset = new HoldingRegisterAddress( this.WarningsOffset.BaseValue ),
                };
            }
        }

        [XmlIgnore]
        public override object Offsets => this.Binding;

        [XmlElement( "StatusOffset" )]
        [ModbusRegister( typeof( V1ConverterStatusFlagID ) )]
        public HoldingRegisterAddressDataValue StatusOffset { get; set; } =
          new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "HighestTemperatureOffset" )]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue HighestTemperatureOffset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "Faults1Offset" )]
        [ModbusRegister( typeof( InverterFault1FlagID ) )]
        public HoldingRegisterAddressDataValue Faults1Offset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "Faults2Offset" )]
        [ModbusRegister( typeof( InverterFault2FlagID ) )]
        public HoldingRegisterAddressDataValue Faults2Offset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "WarningsOffset" )]
        [ModbusRegister( typeof( V1InverterWarningFlagID ) )]
        public HoldingRegisterAddressDataValue WarningsOffset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );
    }
    public class V2InverterLayout1 : InverterLayout
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        // We need a default constructor for XML serialisation
        public V2InverterLayout1() { }

        // An additional "copy constructor" helps the implementation of inverter type specific inheriting classes
        protected V2InverterLayout1( V2InverterLayout1 source )
        {
            this.StatusOffset = source.StatusOffset;
            this.Warnings1Offset = source.Warnings1Offset;
            this.JunctionTemperatureOffset = source.JunctionTemperatureOffset;
            this.BasePlateTemperatureOffset = source.BasePlateTemperatureOffset;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public V2InverterLayout1Binding Binding
        {
            get
            {
                return new V2InverterLayout1Binding
                {
                    StatusOffset = new HoldingRegisterAddress( this.StatusOffset.BaseValue ),
                    Warning1Offset = new HoldingRegisterAddress( this.Warnings1Offset.BaseValue ),
                    JunctionTemperatureOffset = new HoldingRegisterAddress( this.JunctionTemperatureOffset.BaseValue ),
                    BasePlateTemperatureOffset = new HoldingRegisterAddress( this.BasePlateTemperatureOffset.BaseValue ),
                };
            }
        }

        [XmlIgnore]
        public override object Offsets => this.Binding;

        // The FlagID type for this Register depends on the specific type of Inverter, so this doesn't have a Modbus Register Attribute.
        // This means it will be deserialised but skipped for Diagnostics.
        // The inheriting class copies this into a mirrored HoldingRegisterAddressDataValue and adds the correct Modbus Register Attribute.
        // The Diagnostics machinery will see that Property as the one to use, and as it has the same Address as the Binding, it will all work out.
        [XmlElement( "StatusOffset" )]
        public HoldingRegisterAddressDataValue StatusOffset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "JunctionTemperatureOffset" )]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue JunctionTemperatureOffset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "BasePlateTemperatureOffset" )]
        [ModbusRegister( typeof( Temperature ) )]
        public HoldingRegisterAddressDataValue BasePlateTemperatureOffset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "Warnings1Offset" )]
        [ModbusRegister( typeof( V2InverterWarning1FlagID ) )]
        public HoldingRegisterAddressDataValue Warnings1Offset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );
    }

    public class V2PropulsionInverterLayout1 : V2InverterLayout1
    {
        // Wrap the base:
        public V2PropulsionInverterLayout1( V2InverterLayout1 source ) : base( source ) { }

        // Here we specify the Modbus Register type for Diagnostics:
        [XmlIgnore()]
        [ModbusRegister( typeof( PropulsionInverterStatusFlagID ) )]
        public HoldingRegisterAddressDataValue PropulsionInverterStatusOffset => base.StatusOffset;
    }

    public class V2GensetInverterLayout1 : V2InverterLayout1
    {
        // Wrap the base:
        public V2GensetInverterLayout1( V2InverterLayout1 source ) : base( source ) { }

        // Here we specify the Modbus Register type for Diagnostics:
        [XmlIgnore()]
        [ModbusRegister( typeof( GensetInverterStatusFlagID ) )]
        public HoldingRegisterAddressDataValue GensetInverterStatusOffset => base.StatusOffset;
    }

    public class V2HouseInverterLayout1 : V2InverterLayout1
    {
        // Wrap the base:
        public V2HouseInverterLayout1( V2InverterLayout1 source ) : base( source ) { }

        // Here we specify the Modbus Register type for Diagnostics:
        [XmlIgnore()]
        [ModbusRegister( typeof( HouseInverterStatusFlagID ) )]
        public HoldingRegisterAddressDataValue HouseInverterStatusOffset => base.StatusOffset;
    }

    public class V2InverterLayout2 : InverterLayout2
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlIgnore]
        public V2InverterLayout2Binding Binding
        {
            get
            {
                return new V2InverterLayout2Binding
                {
                    StateOffset = new HoldingRegisterAddress( this.StateOffset.BaseValue ),
                    Warning2Offset = new HoldingRegisterAddress( this.Warnings2Offset.BaseValue ),
                };
            }
        }

        [XmlIgnore]
        public override object Offsets => this.Binding;

        [XmlElement( "StateOffset" )]
        [ModbusRegister( typeof( V2ConverterState ) )]
        public HoldingRegisterAddressDataValue StateOffset { get; set; } =
          new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "Warnings2Offset" )]
        [ModbusRegister( typeof( V2InverterWarning2FlagID ) )]
        public HoldingRegisterAddressDataValue Warnings2Offset { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );
    }

    public class PropulsionInverter : Inverter
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public PropulsionInverterBinding PropulsionInverterBinding
        {
            get
            {
                return new PropulsionInverterBinding
                {
                    GlobalIndex = this.GlobalIndex,
                    Status = this.StatusAddress.NumericValue,
                    Faults = this.FaultsAddress.NumericValue,
                };
            }
        }

        [XmlElement( "StatusAddress" )]
        [ModbusRegister( typeof( V2InverterStatus1FlagID ) )]
        public HoldingRegisterAddressDataValue StatusAddress { get; set; } =
          new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "FaultsAddress" )]
        [ModbusRegister( typeof( V2ElectricMachineInverterFaultFlagID ) )]
        public HoldingRegisterAddressDataValue FaultsAddress { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlIgnore]
        public override BindingSubSection[] SubSections
        {
            get
            {
                List<BindingSubSection> subSections =
                [
                    new( new BindingFromSystemFunction( this, PropulsionInverterBinding ), (int)PropulsionInverterSubSections.Binding ),
                    new( new BindingFromLayout( Layout, BaseAddress1 ), (int)PropulsionInverterSubSections.InverterLayout1 )
                ];
                if ( Layout2 != null )
                {
                    subSections.Add( new ( new BindingFromLayout( Layout2, BaseAddress2 ), (int)PropulsionInverterSubSections.InverterLayout2 ) );
                }
                return subSections.ToArray();
            }
        }

    }

    public class GensetInverter : Inverter
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public GensetInverterBinding GensetInverterBinding
        {
            get
            {
                return new GensetInverterBinding
                {
                    GlobalIndex = this.GlobalIndex,
                    Status = this.StatusAddress.NumericValue,
                    Faults = this.FaultsAddress.NumericValue,
                };
            }

        }
        [XmlElement( "StatusAddress" )]
        [ModbusRegister( typeof( V2InverterStatus1FlagID ) )]
        public HoldingRegisterAddressDataValue StatusAddress { get; set; } =
          new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "FaultsAddress" )]
        [ModbusRegister( typeof( V2ElectricMachineInverterFaultFlagID ) )]
        public HoldingRegisterAddressDataValue FaultsAddress { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlIgnore]
        public override BindingSubSection[] SubSections
        {
            get
            {
                List<BindingSubSection> subSections =
                [
                    new( new BindingFromSystemFunction( this, GensetInverterBinding ), (int)GensetInverterSubSections.Binding ),
                    new( new BindingFromLayout(Layout, BaseAddress1 ), (int)GensetInverterSubSections.InverterLayout1 )
                ];
                if ( Layout2 != null )
                {
                    subSections.Add( new( new BindingFromLayout( Layout2, BaseAddress2 ), (int)GensetInverterSubSections.InverterLayout2 ) );
                }
                return subSections.ToArray();
            }
        }

    }

    public class HouseInverter : Inverter
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public HouseInverterBinding HouseInverterBinding
        {
            get
            {
                return new HouseInverterBinding
                {
                    GlobalIndex = this.GlobalIndex,
                    Status = this.StatusAddress.NumericValue,
                    Faults1 = this.Faults1Address.NumericValue,
                    Faults2 = this.Faults2Address.NumericValue,
                };
            }
        }

        [XmlElement( "StatusAddress" )]
        [ModbusRegister( typeof( V2InverterStatus1FlagID ) )]
        public HoldingRegisterAddressDataValue StatusAddress { get; set; } =
          new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "Faults1Address" )]
        [ModbusRegister( typeof( V2HouseLoadInverterFault1FlagID ) )]
        public HoldingRegisterAddressDataValue Faults1Address { get; set; } =
           new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "Faults2Address" )]
        [ModbusRegister( typeof( V2HouseLoadInverterFault2FlagID ) )]
        public HoldingRegisterAddressDataValue Faults2Address { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlIgnore]
        public override BindingSubSection[] SubSections
        {
            get
            {
                List<BindingSubSection> subSections =
                [
                    new( new BindingFromSystemFunction( this, HouseInverterBinding ), (int)HouseInverterSubSections.Binding ),
                    new( new BindingFromLayout( Layout, BaseAddress1 ), (int)HouseInverterSubSections.InverterLayout1 )
                ];
                if ( Layout2 != null )
                {
                    subSections.Add( new BindingSubSection( new BindingFromLayout( this.Layout2, BaseAddress2 ), (int)HouseInverterSubSections.InverterLayout2 ) );
                }
                return subSections.ToArray();
            }
        }
    }
}
