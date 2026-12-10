using System.Collections.Generic;
using System.Xml.Serialization;
using HamJet.Models.Support;
using HamJet.Types.DanfossECSTypes;
using HoldingRegisterAddress = HamJet.Types.HJTypes.HoldingRegisterAddress;


namespace HamJet.Models.SystemModels.DanfossECS
{
    public class EditronControlSystem : BindingModbusSystemFunction
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public EditronControlSystemBinding Binding
        {
            get
            {
                return new EditronControlSystemBinding
                {
                    GlobalIndex = this.GlobalIndex,
                    LiveCounter = this.LiveCounterAddress.NumericValue,
                    VersionMajor = this.VersionMajorAddress.NumericValue,
                    VersionMinor = this.VersionMinorAddress.NumericValue,
                    VersionInternal = this.VersionInternalAddress.NumericValue,
                    IOWarningWord1 = this.IOWarningWord1Address.NumericValue,
                    ConnectionToOtherECSOK = this.ConnectionToOtherECSOKAddress.NumericValue,
                    ConnectionLostWarningWord1 = this.ConnectionLostWarningWord1Address.NumericValue,
                    ConnectionLostWarningWord2 = this.ConnectionLostWarningWord2Address.NumericValue,
                    ECSStatusWord = this.ECSStatusWordAddress.NumericValue,
                    ECSWarningWord = this.ECSWarningWord1Address.NumericValue,
                    ECSFaultWord = this.ECSFaultWordAddress.NumericValue,
                };
            }
        }

        [XmlIgnore]
        public EditronControlSystemBinding2 Binding2
        {
            get
            {
                return new EditronControlSystemBinding2
                {
                    GlobalIndex = this.GlobalIndex,
                    LiveCounter = this.LiveCounterAddress.NumericValue,
                    IOWarningWord1 = this.IOWarningWord1Address.NumericValue,
                    IOWarningWord2 = this.IOWarningWord2Address.NumericValue,
                    ECSStatusWord = this.ECSStatusWordAddress.NumericValue,
                    ECSWarningWord1 = this.ECSWarningWord1Address.NumericValue,
                    ECSWarningWord2 = this.ECSWarningWord2Address.NumericValue,
                    ECSFaultWord = this.ECSFaultWordAddress.NumericValue,
                };
            }
        }

        [XmlIgnore]
        public override string Name => $"ECS [{Index}]";

        [XmlIgnore]
        public override string AbbreviatedName => $"ECS{Index}";

        [XmlElement( "LiveCounterAddress" )]
        [ModbusRegister( typeof( ushort ) )]
        public HoldingRegisterAddressDataValue LiveCounterAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "VersionMajorAddress" )]
        [ModbusRegister( typeof( ushort ) )]
        public HoldingRegisterAddressDataValue VersionMajorAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "VersionMinorAddress" )]
        [ModbusRegister( typeof( ushort ) )]
        public HoldingRegisterAddressDataValue VersionMinorAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "VersionInternalAddress" )]
        [ModbusRegister( typeof( ushort ) )]
        public HoldingRegisterAddressDataValue VersionInternalAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "IOWarningWord1Address" )]
        [ModbusRegister( typeof( IOWarningWord1FlagID ) )]
        public HoldingRegisterAddressDataValue IOWarningWord1Address { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "IOWarningWord2Address" )]
        [ModbusRegister( typeof( IOWarningWord2FlagID ) )]
        public HoldingRegisterAddressDataValue IOWarningWord2Address { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "ConnectionToOtherECSOKAddress" )]
        [ModbusRegister( typeof( ushort ) )]
        public HoldingRegisterAddressDataValue ConnectionToOtherECSOKAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "ConnectionLostWarningWord1Address" )]
        [ModbusRegister( typeof( ConnectionLostWarningWordFlagID ) )]
        public HoldingRegisterAddressDataValue ConnectionLostWarningWord1Address { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "ConnectionLostWarningWord2Address" )]
        [ModbusRegister( typeof( ConnectionLostWarningWordFlagID ) )]
        public HoldingRegisterAddressDataValue ConnectionLostWarningWord2Address { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "ECSStatusWordAddress" )]
        [ModbusRegister( typeof( ECSStatusFlagID ) )]
        public HoldingRegisterAddressDataValue ECSStatusWordAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "ECSWarningWord1Address" )]
        [ModbusRegister( typeof( ECSWarningWord1FlagID ) )]
        public HoldingRegisterAddressDataValue ECSWarningWord1Address { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "ECSWarningWord2Address" )]
        [ModbusRegister( typeof( ECSWarningWord2FlagID ) )]
        public HoldingRegisterAddressDataValue ECSWarningWord2Address { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "ECSFaultWordAddress" )]
        [ModbusRegister( typeof( ECSFaultFlagID ) )]
        public HoldingRegisterAddressDataValue ECSFaultWordAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        // PENDING: Binding 1 Support based on Package Version?
        [XmlIgnore]
        public override BindingSubSection[] SubSections => base.SingleSubSection( this.Binding2 );
    }
}
