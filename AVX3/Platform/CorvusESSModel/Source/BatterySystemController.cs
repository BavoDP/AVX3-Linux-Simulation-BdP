using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.CorvusESSTypes;
using HamJet.Models.Support;
using HJTypes = HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.CorvusESS
{
    public class BatterySystemController : BindingModbusSystemFunction
    {
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public override string Name => $"Battery System Controller [{Index}]";

        [XmlIgnore]
        public override string AbbreviatedName => $"BSC{Index}";

        [XmlIgnore]
        public HJTypes.StringGroupID StringGroup { get; set; } = new HJTypes.StringGroupID();

        [XmlIgnore]
        public BatterySystemControllerBinding Binding
        {
            get
            {
                return new BatterySystemControllerBinding()
                {
                    GlobalIndex = this.GlobalIndex,
                    BaseAddress = new HJTypes.HoldingRegisterAddress( this.BaseAddress.BaseValue ),
                    FaultsAddress = new HJTypes.HoldingRegisterAddress( this.FaultsAddress.BaseValue ),
                };
            }
        }

        [XmlElement( "BaseAddress" )]
        public HoldingRegisterAddressDataValue BaseAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HJTypes.HoldingRegisterAddress.Values.NotFitted );

        [XmlElement( "FaultsAddress" )]
        public HoldingRegisterAddressDataValue FaultsAddress { get; set; } =
            new HoldingRegisterAddressDataValue( HJTypes.HoldingRegisterAddress.Values.NotFitted );

        [XmlIgnore]
        public BatterySystemControllerLayout Layout { get; set; }

        [XmlIgnore]
        public BatterySystemControllerFaultsLayout FaultsLayout { get; set; }

        [XmlIgnore]
        public override BindingSubSection[] SubSections
        {
            get
            {
                List<BindingSubSection> subSections =
                [
                    new( new BindingFromLayout( Layout, BaseAddress ), (int)BatterySystemControllerSubSections.Layout )
                ];
                if ( FaultsLayout != null )
                {
                    subSections.Add( new( new BindingFromLayout( FaultsLayout, FaultsAddress ), (int)BatterySystemControllerSubSections.Faults ) );
                }
                return subSections.ToArray();
            }
        }
    }
}
