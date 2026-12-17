using System;
using System.Xml.Serialization;
using System.Linq;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Diagnostics;

namespace HamJet.Models.SystemModels.AVX3
{
    using static System.Collections.Specialized.BitVector32;

    public class SystemLayout
    {
        private DesignedSystem _designedSystem;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SystemLayout()
        {
            this.AlarmManagementSystemIsFitted = string.Empty;
            this.AdvancedControllers = new Collection<AdvancedController>();
            this.AutopilotIsFitted = string.Empty;
            this.BowThrusterInterfaces = new Collection<BowThrusterInterface>();
            this.VesselIOExpanders = new Collection<VesselIOExpander>();
            this.IBSIsFitted = string.Empty;
            this.NMEAIsFitted = string.Empty;
            this.VoyageDataRecorderIsFitted = string.Empty;
            this.GPSInterfaces = new Collection<GPSInterface>();
            this.StealthModeIsAllowed = string.Empty;
            this.EmergencyDisengageIsAllowed = string.Empty;
            this.ElectricalSystemInterfaces = new Collection<ElectricalSystemInterface>();
            this.EnergyStorageSystemInterfaces = new Collection<EnergyStorageSystemInterface>();
            this.EHDUInterfaces = new Collection<EHDUInterface>();
            this.ShoreChargingInterfaces = new Collection<ShoreChargingInterface>();
            this.ExternalAHReferenceIsFitted = string.Empty;
            this.ExternalControlInterfaces = new Collection<ExternalControlInterface>();
            this.Loggers = new Collection<SystemLogger>();
            this.RideControllerIsFitted = string.Empty;
            this.RemoteDemandControllers = new Collection<RemoteDemandController>();
            this.ParameterBackupStores = new Collection<ParameterBackupStore>();
            this.RemoteNetworkExtenders = new Collection<RemoteNetworkExtender>();
            this.AdvancedAHReferences = new Collection<AdvancedAHReference>();
            this.AHReferences = new Collection<AHReference>();
            this.IsLockable = string.Empty;
            this.IsExemptFromRegistration = string.Empty;
            //this.PropulsionType = new EnumDataValue<VesselPropulsionType>( VesselPropulsionType.InternalCombustion );
            this.HybridGenerationModeIsFitted = string.Empty;
            this.HybridBoostModeIsFitted = string.Empty;
            this.HybridAutomaticModeIsFitted = string.Empty;
            this.HybridPowerModeDependsOnBatterySOC = string.Empty;
            this.HybridBoostModeRequiresButtonHold = string.Empty;
            this.HybridGenerationPowerControlIsFitted = string.Empty;
            this.HybridAllowShaftEngagementControlInGeneration = string.Empty;
            this.HybridAllowTransitionsBetweenGenerationAndElectric = string.Empty;
            this.HybridAllowTransitionsAtSpeed = string.Empty;
            this.HybridAutomaticEngineStartStopIsFitted = string.Empty;
            this.ElectricalSystemFaultClearingIsFitted = string.Empty;
            this.ElectricalSystemSwitchboardStartIsFitted = string.Empty;
            this.ElectricalSystemGensetStartIsFitted = string.Empty;
            this.ElectricalSystemStopIsFitted = string.Empty;
            this.ZeroThrustElectricStopIsFitted = string.Empty;
            this.GensetWarmUpIsFitted = string.Empty;
            this.Areas = new Collection<Area>();
            this.PropulsionLines = new Collection<PropulsionLine>();
            //this.LayoutMetrics = new SystemLayoutMetricsCollection( this );

            //Debug.Assert( StaticDataAccess.Interface != null );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        // Alarm Management System Interface
        [XmlElement( "AlarmManagementSystemIsFitted" )]
        public string AlarmManagementSystemIsFitted { get; set; }

        [XmlElement( "AlarmManagementSystemInterface" )]
        public AlarmManagementSystemInterface AlarmManagementSystemInterface { get; set; }

        // Advanced Controllers
        [XmlArray( "AdvancedControllers" )]
        [XmlArrayItem( "AdvancedController" )]
        public Collection<AdvancedController> AdvancedControllers { get; set; }

        // Autopilot Interface
        [XmlElement( "AutopilotIsFitted" )]
        public string AutopilotIsFitted { get; set; }

        [XmlElement( "AutopilotInterface" )]
        public AutopilotInterface AutopilotInterface { get; set; }

        [XmlArray( "BowThrusterInterfaces" )]
        [XmlArrayItem( "BowThrusterInterface" )]
        public Collection<BowThrusterInterface> BowThrusterInterfaces { get; set; }

        // Vessel IO Expanders
        [XmlArray( "VesselIOExpanders" )]
        [XmlArrayItem( "VesselIOExpander" )]
        public Collection<VesselIOExpander> VesselIOExpanders { get; set; }

        // Integrated Bridge System Interface
        [XmlElement( "IBSIsFitted" )]
        public string IBSIsFitted { get; set; }

        [XmlElement( "IBSInterface" )]
        public IntegratedBridgeSystemInterface IBSInterface { get; set; }

        // NMEA Interface
        [XmlElement( "NMEAIsFitted" )]
        public string NMEAIsFitted { get; set; }

        [XmlElement( "NMEAInterface" )]
        public NMEAInterface NMEAInterface { get; set; }

        // Voyage Data Recorder Interface
        [XmlElement( "VoyageDataRecorderIsFitted" )]
        public string VoyageDataRecorderIsFitted { get; set; }

        [XmlElement( "VoyageDataRecorderInterface" )]
        public VoyageDataRecorderInterface VoyageDataRecorderInterface { get; set; }

        // Global Positioning System Interfaces
        [XmlArray( "GPSInterfaces" )]
        [XmlArrayItem( "GPSInterface" )]
        public Collection<GPSInterface> GPSInterfaces { get; set; }

        [XmlElement( "StealthModeIsAllowed" )]
        public string StealthModeIsAllowed { get; set; }

        [XmlElement( "EmergencyDisengageIsAllowed" )]
        public string EmergencyDisengageIsAllowed { get; set; }

        // External Attitude and Heading Reference Interface
        [XmlElement( "ExternalAHReferenceIsFitted" )]
        public string ExternalAHReferenceIsFitted { get; set; }

        [XmlElement( "ExternalAHReferenceInterface" )]
        public ExternalAHReferenceInterface ExternalAHReferenceInterface { get; set; }

        // PENDING:(WLF:-JEThink-:) MAY NOT SURVIVE!!! Certainly won't survive in current form...
        // External Control Interfaces
        [XmlArray( "ExternalControlInterfaces" )]
        [XmlArrayItem( "ExternalControlInterface" )]
        public Collection<ExternalControlInterface> ExternalControlInterfaces { get; set; }


        // Electrical System Interfaces
        [XmlArray( "ElectricalSystemInterfaces" )]
        [XmlArrayItem( "ElectricalSystemInterface" )]
        public Collection<ElectricalSystemInterface> ElectricalSystemInterfaces { get; set; }

        // Energy Storage System Interfaces
        [XmlArray( "EnergyStorageSystemInterfaces" )]
        [XmlArrayItem( "EnergyStorageSystemInterface" )]
        public Collection<EnergyStorageSystemInterface> EnergyStorageSystemInterfaces { get; set; }

        // EHDU Interfaces
        [XmlArray( "EHDUInterfaces" )]
        [XmlArrayItem( "EHDUInterface" )]
        public Collection<EHDUInterface> EHDUInterfaces { get; set; }

        // Shore Charging Interfaces
        [XmlArray( "ShoreChargingInterfaces" )]
        [XmlArrayItem( "ShoreChargingInterface" )]
        public Collection<ShoreChargingInterface> ShoreChargingInterfaces { get; set; }


        // Loggers
        [XmlArray( "Loggers" )]
        [XmlArrayItem( "Logger" )]
        public Collection<SystemLogger> Loggers { get; set; }

        // Ride Controller
        [XmlElement( "RideControllerIsFitted" )]
        public string RideControllerIsFitted { get; set; }

        [XmlElement( "RideController" )]
        public RideController RideController { get; set; }

        // Remote Demand Controllers
        [XmlArray( "RemoteDemandControllers" )]
        [XmlArrayItem( "RemoteDemandController" )]
        public Collection<RemoteDemandController> RemoteDemandControllers { get; set; }

        // Parameter Backup Stores
        [XmlArray( "ParameterBackupStores" )]
        [XmlArrayItem( "ParameterBackupStore" )]
        public Collection<ParameterBackupStore> ParameterBackupStores { get; set; }

        // Remote Network Extenders
        [XmlArray( "RemoteNetworkExtenders" )]
        [XmlArrayItem( "RemoteNetworkExtender" )]
        public Collection<RemoteNetworkExtender> RemoteNetworkExtenders { get; set; }

        // Advanced Attitude and Heading References
        [XmlArray( "AdvancedAHReferences" )]
        [XmlArrayItem( "AdvancedAHReference" )]
        public Collection<AdvancedAHReference> AdvancedAHReferences { get; set; }

        // Attitude and Heading References
        [XmlArray( "AHReferences" )]
        [XmlArrayItem( "AHReference" )]
        public Collection<AHReference> AHReferences { get; set; }


        // Is Lockable
        [XmlElement( "IsLockable" )]
        public string IsLockable { get; set; }

        // Is Exempt From Registration
        [XmlElement( "IsExemptFromRegistration" )]
        public string IsExemptFromRegistration { get; set; }

        [XmlElement( "PropulsionType" )]
        public String PropulsionType { get; set; }

        // For Electric and SeriesHybrid vessels, ShaftEngagementControl is required regardless of
        // whether a Gearbox is Fitted or not

        [XmlElement( "HybridBoostModeIsFitted" )]
        public string HybridBoostModeIsFitted { get; set; }

        [XmlElement( "HybridGenerationModeIsFitted" )]
        public string HybridGenerationModeIsFitted { get; set; }

        [XmlElement( "HybridAutomaticModeIsFitted" )]
        public string HybridAutomaticModeIsFitted { get; set; }

        [XmlElement( "HybridPowerModeDependsOnBatterySOC" )]
        public string HybridPowerModeDependsOnBatterySOC { get; set; }

        [XmlElement( "HybridBoostModeRequiresButtonHold" )]
        public string HybridBoostModeRequiresButtonHold { get; set; }

        [XmlElement( "HybridGenerationPowerControlIsFitted" )]
        public string HybridGenerationPowerControlIsFitted { get; set; }

        [XmlElement( "HybridAllowShaftEngagementControlInGeneration" )]
        public string HybridAllowShaftEngagementControlInGeneration { get; set; }

        [XmlElement( "HybridAllowTransitionsBetweenGenerationAndElectric" )]
        public string HybridAllowTransitionsBetweenGenerationAndElectric { get; set; }

        [XmlElement( "HybridAllowTransitionsAtSpeed" )]
        public string HybridAllowTransitionsAtSpeed { get; set; }

        [XmlElement( "HybridAutomaticEngineStartStopIsFitted" )]
        public string HybridAutomaticEngineStartStopIsFitted { get; set; }

        [XmlElement( "ElectricalSystemFaultClearingIsFitted" )]
        public string ElectricalSystemFaultClearingIsFitted { get; set; }

        [XmlElement( "ElectricalSystemSwitchboardStartIsFitted" )]
        public string ElectricalSystemSwitchboardStartIsFitted { get; set; }

        [XmlElement( "ElectricalSystemGensetStartIsFitted" )]
        public string ElectricalSystemGensetStartIsFitted { get; set; }

        [XmlElement( "ElectricalSystemStopIsFitted" )]
        public string ElectricalSystemStopIsFitted { get; set; }

        [XmlElement( "ZeroThrustElectricStopIsFitted" )]
        public string ZeroThrustElectricStopIsFitted { get; set; }

        [XmlElement( "GensetWarmUpIsFitted" )]
        public string GensetWarmUpIsFitted { get; set; }

        // Areas
        [XmlArray( "Areas" )]
        [XmlArrayItem( "Area" )]
        public Collection<Area> Areas { get; set; }

        // Propulsion-lines
        [XmlArray( "PropulsionLines" )]
        [XmlArrayItem( "PropulsionLine" )]
        public Collection<PropulsionLine> PropulsionLines { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

    }
}
