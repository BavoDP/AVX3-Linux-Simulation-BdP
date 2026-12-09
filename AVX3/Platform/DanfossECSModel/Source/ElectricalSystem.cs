using System.Collections;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Linq;
using System.Xml.Serialization;
using HamJet.Models.Support;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.DanfossECS
{
    public class ElectricalSystem : ModbusSystemFunction
    {
        private ModbusSystemFunctionCollection<EditronControlSystem> _editronControlSystems = new ModbusSystemFunctionCollection<EditronControlSystem>();
        private ModbusSystemFunctionCollection<EnergyStorageSystem> _energyStorageSystems = new ModbusSystemFunctionCollection<EnergyStorageSystem>();
        private ModbusSystemFunctionCollection<ACHouseLoad> _acHouseLoads = new ModbusSystemFunctionCollection<ACHouseLoad>();
        private ModbusSystemFunctionCollection<Genset> _gensets = new ModbusSystemFunctionCollection<Genset>();
        private ModbusSystemFunctionCollection<DCLinkMonitor> _dcLinkMonitors = new ModbusSystemFunctionCollection<DCLinkMonitor>();
        private ModbusSystemFunctionCollection<SystemController> _systemControllers = new ModbusSystemFunctionCollection<SystemController>();
        private Collection<ElectricPropulsionLine> _electricPropulsionLines = new Collection<ElectricPropulsionLine>();

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public override string Name => $"{Scope.Value} Electrical System";
        [XmlIgnore]
        public override string AbbreviatedName => $"{Scope.Value}";

        [XmlElement]
        public EnumDataValue<ElectricalSystemScope> Scope { get; set; } =
            new EnumDataValue<ElectricalSystemScope>( ElectricalSystemScope.Unknown );

        [XmlElement]
        public BatteryStringGroupLayout BatteryStringGroupLayout { get; set; }

        [XmlElement]
        public DCDCConverterLayout DCDCConverterLayout { get; set; }

        [XmlElement]
        public InverterLayout InverterLayout { get; set; }

        [XmlElement]
        public InverterLayout2 InverterLayout2 { get; set; }

        [XmlElement]
        public InverterLayout HouseInverterLayout { get; set; }


        [XmlArray( "EditronControlSystems" )]
        [XmlArrayItem( "EditronControlSystem" )]
        public Collection<EditronControlSystem> EditronControlSystems
        {
            get
            {
                _editronControlSystems.SetIndices();
                return _editronControlSystems;
            }
        }

        // Note this one looks different because Propulsion-Lines have an explicit Location instead of an Index
        [XmlArray( "ElectricPropulsionLines" )]
        [XmlArrayItem( "ElectricPropulsionLine" )]
        public Collection<ElectricPropulsionLine> ElectricPropulsionLines
        {
            get
            {
                _electricPropulsionLines.ToList().ForEach(
                    electricPropulsionLine =>
                    {
                        electricPropulsionLine.InverterLayout = InverterLayout;
                        electricPropulsionLine.InverterLayout2 = InverterLayout2;
                    } );
                return _electricPropulsionLines;
            }
        }

        [XmlArray( "EnergyStorageSystems" )]
        [XmlArrayItem( "EnergyStorageSystem" )]
        public Collection<EnergyStorageSystem> EnergyStorageSystems
        {
            get
            {
                _energyStorageSystems.SetIndices();
                _energyStorageSystems.ToList().ForEach(
                   energyStorageSystem =>
                   {
                       energyStorageSystem.DCDCConverterLayout = DCDCConverterLayout;
                       energyStorageSystem.BatteryStringGroupLayout = BatteryStringGroupLayout;
                   } );
                return _energyStorageSystems;
            }
        }

        [XmlArray( "ACHouseLoads" )]
        [XmlArrayItem( "ACHouseLoad" )]
        public Collection<ACHouseLoad> ACHouseLoads
        {
            get
            {
                _acHouseLoads.SetIndices();
                _acHouseLoads.ToList().ForEach(
                    acHouseLoad =>
                    {
                        acHouseLoad.InverterLayout = HouseInverterLayout;
                        acHouseLoad.InverterLayout2 = InverterLayout2;
                    } );
                return _acHouseLoads;
            }
        }

        [XmlArray( "Gensets" )]
        [XmlArrayItem( "Genset" )]
        public Collection<Genset> Gensets
        {
            get
            {
                _gensets.SetIndices();
                _gensets.ToList().ForEach(
                    genset =>
                    {
                        genset.InverterLayout = InverterLayout;
                        genset.InverterLayout2 = InverterLayout2;
                    } );
                return _gensets;
            }
        }

        [XmlElement]
        public Parameters Parameters { get; set; } = new Parameters();

        [XmlArray( "DCLinkMonitors" )]
        [XmlArrayItem( "DCLinkMonitor" )]
        public Collection<DCLinkMonitor> DCLinks
        {
            get
            {
                _dcLinkMonitors.SetIndices();
                return _dcLinkMonitors;
            }
        }

        [XmlArray( "SystemControllers" )]
        [XmlArrayItem( "SystemController" )]
        public Collection<SystemController> SystemControls
        {
            get
            {
                _systemControllers.SetIndices();
                return _systemControllers;
            }
        }

        public IEnumerable<BatteryStringGroup> AllBatteryStringGroups => this.EnergyStorageSystems.SelectMany( ess => ess.BatteryStringGroups ).ToList();
    }
}
