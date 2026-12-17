using System.Xml.Serialization;

using System.Collections.ObjectModel;
using System.Collections.Generic;
using System.Linq;

namespace HamJet.Models.SystemModels.AVX3
{
    public class PropulsionLine
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public PropulsionLine()
        {
            this.Location = "Unknown";
            this.PropulsionController = new PropulsionController();
            this.EngineIsFitted = "True";
            this.EngineInterface = new EngineInterface();
            this.ElectricMachineInterfaces = new Collection<ElectricMachineInterface>();
            this.ElectricMachineCoupling = "NotFitted";
            this.ShaftBrakeConfiguration = "NotFitted";
            this.LocalControlIsFitted = "False";
            this.OverrideIsFitted = string.Empty;
            this.GearboxIsFitted = string.Empty;
            this.GearboxInputsAreShared = string.Empty;
            this.ExtendedGearboxIsFitted = string.Empty;
            this.FireFightingSystemIsFitted = string.Empty;
            this.IOExpanderIsFitted = string.Empty;
            this.ExternalHybridControlInterfaceIsFitted = string.Empty;
            this.AuxiliaryPowerOutput1IsFitted = string.Empty;
            this.AuxiliaryPowerOutput2IsFitted = string.Empty;
            this.JetModel = "None";
            this.JetRole = "Normal";
            this.JetInterfaceIsFitted = string.Empty;
            this.JetInterface = new JetInterface();
            this.DynamicPositioningControlInterfaces = new Collection<DynamicPositioningControlInterface>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Location" )]
        public string Location { get; set; }

        [XmlElement( "PropulsionController" )]
        public PropulsionController PropulsionController { get; set; }

        [XmlElement( "EngineIsFitted" )]
        public string EngineIsFitted { get; set; }

        [XmlElement( "EngineInterface" )]
        public EngineInterface EngineInterface { get; set; }

        [XmlArray( "ElectricMachineInterfaces" )]
        [XmlArrayItem( "ElectricMachineInterface" )]
        public Collection<ElectricMachineInterface> ElectricMachineInterfaces { get; set; }

        [XmlElement( "ElectricMachineCoupling" )]
        public string ElectricMachineCoupling { get; set; }

        [XmlElement( "ShaftBrakeConfiguration" )]
        public string ShaftBrakeConfiguration { get; set; }

        [XmlElement( "LocalControlIsFitted" )]
        public string LocalControlIsFitted { get; set; }

        [XmlElement( "LocalDemandController" )]
        public LocalDemandController LocalDemandController { get; set; }

        [XmlElement( "OverrideIsFitted" )]
        public string OverrideIsFitted { get; set; }

        [XmlElement( "OverrideInterface" )]
        public OverrideInterface OverrideInterface { get; set; }

        [XmlArray( "DynamicPositioningControlInterfaces" )]
        [XmlArrayItem( "DynamicPositioningControlInterface" )]
        public Collection<DynamicPositioningControlInterface> DynamicPositioningControlInterfaces { get; set; }

        [XmlIgnore()]
        public bool DirectPropulsionControlIsFitted => this.DynamicPositioningControlInterfaces.Any();

        [XmlElement( "GearboxIsFitted" )]
        public string GearboxIsFitted { get; set; }

        [XmlElement( "GearboxInterface" )]
        public GearboxInterface GearboxInterface { get; set; }

        [XmlElement( "ExtendedGearboxIsFitted" )]
        public string ExtendedGearboxIsFitted { get; set; }

        [XmlElement( "ExtendedGearboxInterface" )]
        public ExtendedGearboxInterface ExtendedGearboxInterface { get; set; }

        [XmlElement( "GearboxInputsAreShared" )]
        public string GearboxInputsAreShared { get; set; }

        [XmlElement( "FireFightingSystemIsFitted" )]
        public string FireFightingSystemIsFitted { get; set; }

        [XmlElement( "IOExpanderIsFitted" )]
        public string IOExpanderIsFitted { get; set; }

        [XmlElement( "IOExpander" )]
        public IOExpander IOExpander { get; set; }

        // External Hybrid Control Interface
        [XmlElement( "ExternalHybridControlInterfaceIsFitted" )]
        public string ExternalHybridControlInterfaceIsFitted { get; set; }

        [XmlElement( "ExternalHybridControlInterface" )]
        public ExternalHybridControlInterface ExternalHybridControlInterface { get; set; }

        [XmlElement( "AuxiliaryPowerOutput1IsFitted" )]
        public string AuxiliaryPowerOutput1IsFitted { get; set; }

        [XmlElement( "AuxiliaryPowerOutput2IsFitted" )]
        public string AuxiliaryPowerOutput2IsFitted { get; set; }

        [XmlElement( "JetModel" )]
        public string JetModel { get; set; }

        [XmlElement( "JetRole" )]
        public string JetRole { get; set; }

        [XmlElement( "JetInterfaceIsFitted" )]
        public string JetInterfaceIsFitted { get; set; }

        [XmlElement( "JetInterface" )]
        public JetInterface JetInterface { get; set; }

        [XmlIgnore()]
        public PropulsionLineParameters Parameters { get; set; }

    }
}
