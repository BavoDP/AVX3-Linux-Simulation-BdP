using HamJet.Models.Support;
using HamJet.Types.HJTypes;
using System.Collections.ObjectModel;
using System.Linq;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.CorvusESS
{
    public class EnergyStorageSystem : ModbusSystemFunction
    {
        private ModbusSystemFunctionCollection<BatteryStringGroup> _stringGroups = new ModbusSystemFunctionCollection<BatteryStringGroup>();
        private ModbusSystemFunctionCollection<BatteryStack> _stacks = new ModbusSystemFunctionCollection<BatteryStack>();

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlIgnore]
        public override string Name => $"ESS [{Scope.Value}]";

        [XmlIgnore]
        public override string AbbreviatedName => $"ESS{Scope.Value}";

        [XmlElement( "Scope" )]
        public EnumDataValue<ElectricalSystemScope> Scope { get; set; } =
            new EnumDataValue<ElectricalSystemScope>( ElectricalSystemScope.Unknown );

        [XmlElement( "SecondaryBatterySystemControllerIsFitted" )]
        public BooleanDataValue SecondaryBatterySystemControllerIsFitted { get; set; } = new BooleanDataValue( false );

        [XmlElement( "BatterySystemControllerLayout" )]
        public BatterySystemControllerLayout BatterySystemControllerLayout { get; set; }

        [XmlElement( "BatterySystemControllerFaultsLayout" )]
        public BatterySystemControllerFaultsLayout BatterySystemControllerFaultsLayout { get; set; }

        [XmlElement( "BatteryStringLayout" )]
        public BatteryStringLayout BatteryStringLayout { get; set; }

        [XmlElement( "BatteryStringFaultsLayout" )]
        public BatteryStringFaultsLayout BatteryStringFaultsLayout { get; set; }

        [XmlElement("BatteryStackLayout")]
        public BatteryStackLayout BatteryStackLayout { get; set; } = new BatteryStackLayout();

        [XmlArray( "BatteryStringGroups" )]
        [XmlArrayItem( "BatteryStringGroup" )]
        public Collection<BatteryStringGroup> BatteryStringGroups
        {
            get
            {
                _stringGroups.SetIndices();

                // Assign the common Layouts to each battery string
                _stringGroups.ToList().ForEach(
                    group => {
                        group.BatterySystemController.Layout = BatterySystemControllerLayout;
                        group.BatterySystemController.FaultsLayout = BatterySystemControllerFaultsLayout;

                        group.BatteryStrings.ToList().ForEach(
                            batteryString =>
                            {
                                batteryString.Layout = BatteryStringLayout;
                                batteryString.FaultsLayout = BatteryStringFaultsLayout;
                            } );
                    } );

                return _stringGroups;
            }
        }

        [XmlArray("BatteryStacks")]
        [XmlArrayItem("BatteryStack")]
        public Collection<BatteryStack> BatteryStacks
        {
            get
            {
                _stacks.SetIndices();
                _stacks.ToList().ForEach(
                    stack =>
                    {
                        stack.Layout = BatteryStackLayout;
                    });
                return _stacks;
            }
        }

        [XmlElement( "Parameters" )]
        public Parameters Parameters { get; set; } = new Parameters();
    }
}
