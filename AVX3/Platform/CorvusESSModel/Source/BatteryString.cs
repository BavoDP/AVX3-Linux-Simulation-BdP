using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Models.Support;
using HamJet.Types.CorvusESSTypes;

using HJTypes = HamJet.Types.HJTypes;
using HoldingRegisterAddress = HamJet.Types.HJTypes.HoldingRegisterAddress;

namespace HamJet.Models.SystemModels.CorvusESS
{
    public class BatteryString : BindingModbusSystemFunction
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public BatteryStringBinding Binding
        {
            get
            {
                // NOTE - the order of calls below must remain constant to maintain backwards
                //        compatibility - but feel free to add to the end.
                return new BatteryStringBinding
                {
                    GlobalIndex = this.GlobalIndex,
                    BaseAddress = new HoldingRegisterAddress( this.BaseAddress.BaseValue ),
                    FaultsAddress = new HoldingRegisterAddress( this.FaultsAddress.BaseValue ),
                };
            }
        }

        [XmlIgnore]
        public override string Name => $"Battery String [{Index}]";

        [XmlIgnore]
        public override string AbbreviatedName => $"String{Index}";

        [XmlElement( "BaseAddress" )]
        public HoldingRegisterAddressDataValue BaseAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "FaultsAddress" )]
        public HoldingRegisterAddressDataValue FaultsAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "Capacity" )]
        public NumericDataValue<HJTypes.Energy, HJTypes.Energy.Values> Capacity { get; set; } =
            new NumericDataValue<HJTypes.Energy, HJTypes.Energy.Values>( HJTypes.Energy.Values.NotFitted );

        [XmlIgnore]
        public BatteryStringLayout Layout { get; set; }

        [XmlIgnore]
        public BatteryStringFaultsLayout FaultsLayout { get; set; }

        [XmlIgnore]
        public override BindingSubSection[] SubSections
        {
            get
            {
                List<BindingSubSection> subSections =
                [
                    new( new BindingFromLayout( Layout, BaseAddress ), (int)BatteryStringSubSections.Layout )
                ];
                if ( FaultsLayout != null )
                {
                    subSections.Add( new( new BindingFromLayout( FaultsLayout, FaultsAddress ), (int)BatteryStringSubSections.Faults ) );
                }
                return subSections.ToArray();
            }
        }
    }
}
