using System.Collections.Generic;
using System.Xml.Serialization;
using HamJet.Models.Support;
using HamJet.Types.DanfossECSTypes;
using HoldingRegisterAddress = HamJet.Types.HJTypes.HoldingRegisterAddress;


namespace HamJet.Models.SystemModels.DanfossECS
{
    public class DCLinkMonitor : BindingModbusSystemFunction
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public DCLinkMonitorBinding Binding
        {
            get
            {
                return new DCLinkMonitorBinding
                {
                    GlobalIndex = this.GlobalIndex,
                    Voltage = this.VoltageAddress.NumericValue,
                    Status = this.StatusAddress.NumericValue,
                    Warnings = this.WarningsAddress.NumericValue,

                };
            }
        }

        [XmlIgnore]
        public override string Name => $"DC-Link Monitor [{Index}]";

        [XmlIgnore]
        public override string AbbreviatedName => $"DCLinkMonitor{Index}";

        [XmlElement( "VoltageAddress" )]
        [ModbusRegister( typeof( Voltage ) )]
        public HoldingRegisterAddressDataValue VoltageAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "StatusAddress" )]
        [ModbusRegister( typeof( DCLinkStatusFlagID ) )]
        public HoldingRegisterAddressDataValue StatusAddress { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "WarningsAddress" )]
        [ModbusRegister( typeof( DCLinkWarningFlagID ) )]
        public HoldingRegisterAddressDataValue WarningsAddress { get; set; } =
        new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlIgnore]
        public override BindingSubSection[] SubSections => base.SingleSubSection( this.Binding );
    }
}

