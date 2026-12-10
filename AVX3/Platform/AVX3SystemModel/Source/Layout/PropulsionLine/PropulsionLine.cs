using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using System.Collections.ObjectModel;
using System.Collections.Generic;
using System.Linq;

namespace HamJet.Models.SystemModels.AVX3
{
    public class PropulsionLine : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public PropulsionLine()
        {
            this.Location = PropulsionLineLocation.Unknown;
            this.PropulsionController = new PropulsionController();
            this.EngineIsFitted = new BooleanDataValue( true );
            this.EngineInterface = new EngineInterface();
            this.ElectricMachineInterfaces = new Collection<ElectricMachineInterface>();
            this.ElectricMachineCoupling = new EnumDataValue<ElectricMachineCoupling>( Types.HJTypes.ElectricMachineCoupling.NotFitted );
            this.ShaftBrakeConfiguration = new EnumDataValue<ShaftBrakeConfiguration>( Types.HJTypes.ShaftBrakeConfiguration.NotFitted );
            this.LocalControlIsFitted = new BooleanDataValue( false );
            this.OverrideIsFitted = new BooleanDataValue( false );
            this.GearboxIsFitted = new BooleanDataValue( false );
            this.GearboxInputsAreShared = new BooleanDataValue( false );
            this.ExtendedGearboxIsFitted = new BooleanDataValue( false );
            this.FireFightingSystemIsFitted = new BooleanDataValue( false );
            this.IOExpanderIsFitted = new BooleanDataValue( false );
            this.ExternalHybridControlInterfaceIsFitted = new BooleanDataValue( false );
            this.AuxiliaryPowerOutput1IsFitted = new BooleanDataValue( false );
            this.AuxiliaryPowerOutput2IsFitted = new BooleanDataValue( false );
            this.JetModel = new EnumDataValue<JetModel>( HamJet.Models.Support.JetModel.None );
            this.JetRole = new EnumDataValue<JetRole>( HamJet.Types.HJTypes.JetRole.Normal );
            this.JetInterfaceIsFitted = new BooleanDataValue( false );
            this.JetInterface = new JetInterface();
            this.DynamicPositioningControlInterfaces = new Collection<DynamicPositioningControlInterface>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Location" )]
        public PropulsionLineLocation Location { get; set; }

        [XmlElement( "PropulsionController" )]
        public PropulsionController PropulsionController { get; set; }

        [XmlElement( "EngineIsFitted" )]
        public BooleanDataValue EngineIsFitted { get; set; }

        [XmlElement( "EngineInterface" )]
        public EngineInterface EngineInterface { get; set; }

        [XmlArray( "ElectricMachineInterfaces" )]
        [XmlArrayItem( "ElectricMachineInterface" )]
        public Collection<ElectricMachineInterface> ElectricMachineInterfaces { get; set; }

        [XmlElement( "ElectricMachineCoupling" )]
        public EnumDataValue<ElectricMachineCoupling> ElectricMachineCoupling { get; set; }

        [XmlElement( "ShaftBrakeConfiguration" )]
        public EnumDataValue<ShaftBrakeConfiguration> ShaftBrakeConfiguration { get; set; }

        [XmlElement( "LocalControlIsFitted" )]
        public BooleanDataValue LocalControlIsFitted { get; set; }

        [XmlElement( "LocalDemandController" )]
        public LocalDemandController LocalDemandController { get; set; }

        [XmlElement( "OverrideIsFitted" )]
        public BooleanDataValue OverrideIsFitted { get; set; }

        [XmlElement( "OverrideInterface" )]
        public OverrideInterface OverrideInterface { get; set; }

        [XmlArray( "DynamicPositioningControlInterfaces" )]
        [XmlArrayItem( "DynamicPositioningControlInterface" )]
        public Collection<DynamicPositioningControlInterface> DynamicPositioningControlInterfaces { get; set; }

        [XmlIgnore()]
        public bool DirectPropulsionControlIsFitted => this.DynamicPositioningControlInterfaces.Any();

        [XmlElement( "GearboxIsFitted" )]
        public BooleanDataValue GearboxIsFitted { get; set; }

        [XmlElement( "GearboxInterface" )]
        public GearboxInterface GearboxInterface { get; set; }

        [XmlElement( "ExtendedGearboxIsFitted" )]
        public BooleanDataValue ExtendedGearboxIsFitted { get; set; }

        [XmlElement( "ExtendedGearboxInterface" )]
        public ExtendedGearboxInterface ExtendedGearboxInterface { get; set; }

        [XmlElement( "GearboxInputsAreShared" )]
        public BooleanDataValue GearboxInputsAreShared { get; set; }

        [XmlElement( "FireFightingSystemIsFitted" )]
        public BooleanDataValue FireFightingSystemIsFitted { get; set; }

        [XmlElement( "IOExpanderIsFitted" )]
        public BooleanDataValue IOExpanderIsFitted { get; set; }

        [XmlElement( "IOExpander" )]
        public IOExpander IOExpander { get; set; }

        // External Hybrid Control Interface
        [XmlElement( "ExternalHybridControlInterfaceIsFitted" )]
        public BooleanDataValue ExternalHybridControlInterfaceIsFitted { get; set; }

        [XmlElement( "ExternalHybridControlInterface" )]
        public ExternalHybridControlInterface ExternalHybridControlInterface { get; set; }

        [XmlElement( "AuxiliaryPowerOutput1IsFitted" )]
        public BooleanDataValue AuxiliaryPowerOutput1IsFitted { get; set; }

        [XmlElement( "AuxiliaryPowerOutput2IsFitted" )]
        public BooleanDataValue AuxiliaryPowerOutput2IsFitted { get; set; }

        [XmlElement( "JetModel" )]
        public EnumDataValue<JetModel> JetModel { get; set; }

        [XmlElement( "JetRole" )]
        public EnumDataValue<JetRole> JetRole { get; set; }

        [XmlElement( "JetInterfaceIsFitted" )]
        public BooleanDataValue JetInterfaceIsFitted { get; set; }

        [XmlElement( "JetInterface" )]
        public JetInterface JetInterface { get; set; }

        [XmlIgnore()]
        public PropulsionLineParameters Parameters { get; set; }

        [XmlIgnore]
        public virtual IEnumerable<UnitReference> ProviderReferences
        {
            get => this.PropulsionController.ProviderReferences.CollateReferences( this.EngineInterface )
                                                               .CollateReferences( this.GearboxInterface )
                                                               .CollateReferences( this.JetInterface )
                                                               .CollateReferences( this.IOExpander )
                                                               .CollateReferences( this.DynamicPositioningControlInterfaces );
        }

        [XmlIgnore()]
        // This property exists because we used to just use EngineInterface as a way to link from the Propulsion-Line
        // to the Propulsion Controller, but this doesn't work for electric and series hybrid vessels that don't have
        // an engine. We expect new vessels to all have a Propulsion Controller in their Layout Map, but to avoid
        // forcing a migration for all existing vessels we still support vessels that don't have a PropulsionController
        // in their Layout Map by falling back to the old method.
        public Unit PropulsionControllerProvider => this.PropulsionController.ProviderReference?.Item ??
                                                    this.EngineInterface.ProviderReference?.Item;


    }
}
