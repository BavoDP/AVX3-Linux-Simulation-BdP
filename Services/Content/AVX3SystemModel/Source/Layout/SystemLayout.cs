using System;
using System.Xml.Serialization;
using System.Linq;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Diagnostics;

using HamJet.Data.Utilities;
using HamJet.Types.AVX3Types;
using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;

namespace HamJet.Models.SystemModels.AVX3
{
    using static HamJet.Models.SystemModels.AVX3.Diagnostics.CCUControlDiagnostics.Sources.Area;
    using static PropulsionLineMap;
    using static StringHelpers;
    using static System.Collections.Specialized.BitVector32;

    public class SystemLayout
    {
        private DesignedSystem _designedSystem;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SystemLayout()
        {
            this.AlarmManagementSystemIsFitted = new BooleanDataValue( false );
            this.AdvancedControllers = new Collection<AdvancedController>();
            this.AutopilotIsFitted = new BooleanDataValue( false );
            this.BowThrusterInterfaces = new Collection<BowThrusterInterface>();
            this.VesselIOExpanders = new Collection<VesselIOExpander>();
            this.IBSIsFitted = new BooleanDataValue( false );
            this.NMEAIsFitted = new BooleanDataValue( false );
            this.VoyageDataRecorderIsFitted = new BooleanDataValue( false );
            this.GPSInterfaces = new Collection<GPSInterface>();
            this.StealthModeIsAllowed = new BooleanDataValue( false );
            this.EmergencyDisengageIsAllowed = new BooleanDataValue( false );
            this.ElectricalSystemInterfaces = new Collection<ElectricalSystemInterface>();
            this.EnergyStorageSystemInterfaces = new Collection<EnergyStorageSystemInterface>();
            this.EHDUInterfaces = new Collection<EHDUInterface>();
            this.ShoreChargingInterfaces = new Collection<ShoreChargingInterface>();
            this.ExternalAHReferenceIsFitted = new BooleanDataValue( false );
            this.ExternalControlInterfaces = new Collection<ExternalControlInterface>();
            this.Loggers = new Collection<SystemLogger>();
            this.RideControllerIsFitted = new BooleanDataValue( false );
            this.RemoteDemandControllers = new Collection<RemoteDemandController>();
            this.ParameterBackupStores = new Collection<ParameterBackupStore>();
            this.RemoteNetworkExtenders = new Collection<RemoteNetworkExtender>();
            this.AdvancedAHReferences = new Collection<AdvancedAHReference>();
            this.AHReferences = new Collection<AHReference>();
            this.IsLockable = new BooleanDataValue( false );
            this.IsExemptFromRegistration = new BooleanDataValue( false );
            this.PropulsionType = new EnumDataValue<VesselPropulsionType>( VesselPropulsionType.InternalCombustion );
            this.HybridGenerationModeIsFitted = new BooleanDataValue( false );
            this.HybridBoostModeIsFitted = new BooleanDataValue( false );
            this.HybridAutomaticModeIsFitted = new BooleanDataValue( false );
            this.HybridPowerModeDependsOnBatterySOC = new BooleanDataValue( false );
            this.HybridBoostModeRequiresButtonHold = new BooleanDataValue( false );
            this.HybridGenerationPowerControlIsFitted = new BooleanDataValue( false );
            this.HybridAllowShaftEngagementControlInGeneration = new BooleanDataValue( false );
            this.HybridAllowTransitionsBetweenGenerationAndElectric = new BooleanDataValue( false );
            this.HybridAllowTransitionsAtSpeed = new BooleanDataValue( false );
            this.HybridAutomaticEngineStartStopIsFitted = new BooleanDataValue( false );
            this.ElectricalSystemFaultClearingIsFitted = new BooleanDataValue( false );
            this.ElectricalSystemSwitchboardStartIsFitted = new BooleanDataValue( false );
            this.ElectricalSystemGensetStartIsFitted = new BooleanDataValue( false );
            this.ElectricalSystemStopIsFitted = new BooleanDataValue( false );
            this.ZeroThrustElectricStopIsFitted = new BooleanDataValue( false );
            this.GensetWarmUpIsFitted = new BooleanDataValue( false );
            this.Areas = new Collection<Area>();
            this.PropulsionLines = new Collection<PropulsionLine>();
            this.LayoutMetrics = new SystemLayoutMetricsCollection( this );

            Debug.Assert( StaticDataAccess.Interface != null );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        // Alarm Management System Interface
        [XmlElement( "AlarmManagementSystemIsFitted" )]
        public BooleanDataValue AlarmManagementSystemIsFitted { get; set; }

        [XmlElement( "AlarmManagementSystemInterface" )]
        public AlarmManagementSystemInterface AlarmManagementSystemInterface { get; set; }

        // Advanced Controllers
        [XmlArray( "AdvancedControllers" )]
        [XmlArrayItem( "AdvancedController" )]
        public Collection<AdvancedController> AdvancedControllers { get; set; }

        // Autopilot Interface
        [XmlElement( "AutopilotIsFitted" )]
        public BooleanDataValue AutopilotIsFitted { get; set; }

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
        public BooleanDataValue IBSIsFitted { get; set; }

        [XmlElement( "IBSInterface" )]
        public IntegratedBridgeSystemInterface IBSInterface { get; set; }

        // NMEA Interface
        [XmlElement( "NMEAIsFitted" )]
        public BooleanDataValue NMEAIsFitted { get; set; }

        [XmlElement( "NMEAInterface" )]
        public NMEAInterface NMEAInterface { get; set; }

        // Voyage Data Recorder Interface
        [XmlElement( "VoyageDataRecorderIsFitted" )]
        public BooleanDataValue VoyageDataRecorderIsFitted { get; set; }

        [XmlElement( "VoyageDataRecorderInterface" )]
        public VoyageDataRecorderInterface VoyageDataRecorderInterface { get; set; }

        // Global Positioning System Interfaces
        [XmlArray( "GPSInterfaces" )]
        [XmlArrayItem( "GPSInterface" )]
        public Collection<GPSInterface> GPSInterfaces { get; set; }

        [XmlElement( "StealthModeIsAllowed" )]
        public BooleanDataValue StealthModeIsAllowed { get; set; }

        [XmlElement( "EmergencyDisengageIsAllowed" )]
        public BooleanDataValue EmergencyDisengageIsAllowed { get; set; }

        // External Attitude and Heading Reference Interface
        [XmlElement( "ExternalAHReferenceIsFitted" )]
        public BooleanDataValue ExternalAHReferenceIsFitted { get; set; }

        [XmlElement( "ExternalAHReferenceInterface" )]
        public ExternalAHReferenceInterface ExternalAHReferenceInterface { get; set; }

        // PENDING:(WLF:-JEThink-:) MAY NOT SURVIVE!!! Certainly won't survive in current form...
        // External Control Interfaces
        [XmlArray( "ExternalControlInterfaces" )]
        [XmlArrayItem( "ExternalControlInterface" )]
        public Collection<ExternalControlInterface> ExternalControlInterfaces { get; set; }

        // External Control Station IsFitted
        [XmlIgnore()]
        public bool ExternalControlStationIsFitted => this.ExternalControlInterfaces.Count > 0 &&
                                                      this.Areas.SelectMany( area => area.ControlStations )
                                                             .SelectMany( controlStation => controlStation.OperatingPositions )
                                                             .Any( operatingPosition => ( operatingPosition.TargetedControlSets.Count > 0 ) ||
                                                                                        ( operatingPosition.NavigationControlSets.Count > 0 ) ||
                                                                                        operatingPosition.StandardControlSets.Any( controlSet => controlSet.Form.Value == ControlSetForm.External ) ||
                                                                                        operatingPosition.ThreeAxisControlSets.Any( controlSet => controlSet.Form.Value == ControlSetForm.External ) );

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
        public BooleanDataValue RideControllerIsFitted { get; set; }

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

        // Three-Axis ControlSet IsFitted - Only counts PHYSICAL Three-Axis Control Sets - not external ones
        [XmlIgnore()]
        public bool ThreeAxisControlSetIsFitted => this.Areas.SelectMany( area => area.ControlStations )
                                                             .SelectMany( controlStation => controlStation.OperatingPositions )
                                                             .SelectMany( operatingPosition => operatingPosition.ThreeAxisControlSets )
                                                             .Any( threeAxisControlSet => threeAxisControlSet.Form.Value != ControlSetForm.External );

        // Is Lockable
        [XmlElement( "IsLockable" )]
        public BooleanDataValue IsLockable { get; set; }

        // Is Exempt From Registration
        [XmlElement( "IsExemptFromRegistration" )]
        public BooleanDataValue IsExemptFromRegistration { get; set; }

        [XmlElement( "PropulsionType" )]
        public EnumDataValue<VesselPropulsionType> PropulsionType { get; set; }

        // For Electric and SeriesHybrid vessels, ShaftEngagementControl is required regardless of
        // whether a Gearbox is Fitted or not
        [XmlIgnore]
        public bool ShaftEngagementControlIsAlwaysFitted => ( this.PropulsionType.Value == VesselPropulsionType.Electric ) ||
                                                            ( this.PropulsionType.Value == VesselPropulsionType.SeriesHybrid );

        [XmlElement( "HybridBoostModeIsFitted" )]
        public BooleanDataValue HybridBoostModeIsFitted { get; set; }

        [XmlElement( "HybridGenerationModeIsFitted" )]
        public BooleanDataValue HybridGenerationModeIsFitted { get; set; }

        [XmlElement( "HybridAutomaticModeIsFitted" )]
        public BooleanDataValue HybridAutomaticModeIsFitted { get; set; }

        [XmlElement( "HybridPowerModeDependsOnBatterySOC" )]
        public BooleanDataValue HybridPowerModeDependsOnBatterySOC { get; set; }

        [XmlElement( "HybridBoostModeRequiresButtonHold" )]
        public BooleanDataValue HybridBoostModeRequiresButtonHold { get; set; }

        [XmlElement( "HybridGenerationPowerControlIsFitted" )]
        public BooleanDataValue HybridGenerationPowerControlIsFitted { get; set; }

        [XmlElement( "HybridAllowShaftEngagementControlInGeneration" )]
        public BooleanDataValue HybridAllowShaftEngagementControlInGeneration { get; set; }

        [XmlElement( "HybridAllowTransitionsBetweenGenerationAndElectric" )]
        public BooleanDataValue HybridAllowTransitionsBetweenGenerationAndElectric { get; set; }

        [XmlElement( "HybridAllowTransitionsAtSpeed" )]
        public BooleanDataValue HybridAllowTransitionsAtSpeed { get; set; }

        [XmlElement( "HybridAutomaticEngineStartStopIsFitted" )]
        public BooleanDataValue HybridAutomaticEngineStartStopIsFitted { get; set; }

        [XmlElement( "ElectricalSystemFaultClearingIsFitted" )]
        public BooleanDataValue ElectricalSystemFaultClearingIsFitted { get; set; }

        [XmlElement( "ElectricalSystemSwitchboardStartIsFitted" )]
        public BooleanDataValue ElectricalSystemSwitchboardStartIsFitted { get; set; }

        [XmlElement( "ElectricalSystemGensetStartIsFitted" )]
        public BooleanDataValue ElectricalSystemGensetStartIsFitted { get; set; }

        [XmlElement( "ElectricalSystemStopIsFitted" )]
        public BooleanDataValue ElectricalSystemStopIsFitted { get; set; }

        [XmlElement( "ZeroThrustElectricStopIsFitted" )]
        public BooleanDataValue ZeroThrustElectricStopIsFitted { get; set; }

        [XmlElement( "GensetWarmUpIsFitted" )]
        public BooleanDataValue GensetWarmUpIsFitted { get; set; }

        [XmlIgnore()]
        public bool IsElectricOnly => this.PropulsionType.Value == VesselPropulsionType.Electric;

        [XmlIgnore()]
        public bool IsParallelHybrid => this.PropulsionType.Value == VesselPropulsionType.ParallelHybrid;

        [XmlIgnore()]
        public bool IsExternalHybrid => this.PropulsionType.Value == VesselPropulsionType.ExternalHybrid;

        [XmlIgnore()]
        public bool IsSeriesHybrid => this.PropulsionType.Value == VesselPropulsionType.SeriesHybrid;

        [XmlIgnore()]
        public IEnumerable<ElectricalSystemScope> ElectricalSystemScopes => this.ElectricalSystemInterfaces.Select( esi => esi.Scope.Value ).Distinct();

        [XmlIgnore()]
        public bool DirectPropulsionControlIsFitted => this.PropulsionLines.Any( p => p.DirectPropulsionControlIsFitted );

        // Areas
        [XmlArray( "Areas" )]
        [XmlArrayItem( "Area" )]
        public Collection<Area> Areas { get; set; }

        // Propulsion-lines
        [XmlArray( "PropulsionLines" )]
        [XmlArrayItem( "PropulsionLine" )]
        public Collection<PropulsionLine> PropulsionLines { get; set; }

        [XmlIgnore()]
        public decimal TargetPackageVersion
        {
            get => this.SystemOptions == null ? field : this.SystemOptions.TargetPackageVersion;
            set
            {
                field = value;
                if ( this.SystemOptions != null )
                {
                    this.SystemOptions.TargetPackageVersion = value;
                }
            }
        }

        // System Parameters
        [XmlIgnore()]
        public SystemParameters Parameters { get; set; }

        // System Options
        [XmlIgnore()]
        public ISystemOptions SystemOptions { get; set; }

        [XmlIgnore()]
        public bool UsesCombinedControl => _designedSystem?.UsesCombinedControl ?? false;

        [XmlIgnore()]
        public SystemLayoutMetricsCollection LayoutMetrics { get; }


        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        public void LinkToDesignedSystem( DesignedSystem designedSystem )
        {
            //  Link layout items with their parents
            //  Link system functions to designed system providers
            //

            _designedSystem = designedSystem;

            // Alarm Management System Interface
            //
            if ( this.AlarmManagementSystemInterface != null )
            {
                this.LinkToProvider( this.AlarmManagementSystemInterface );
            }

            // Autopilot Interface
            //
            if ( this.AutopilotInterface != null )
            {
                this.LinkToProvider( this.AutopilotInterface );
            }

            // Bow Thruster Interface
            //
            foreach ( var bowThrusterInterface in this.BowThrusterInterfaces )
            {
                this.LinkToProvider( bowThrusterInterface );

                if ( bowThrusterInterface.HydraulicOilPumpInterface != null )
                {
                    bowThrusterInterface.HydraulicOilPumpInterface.ParentBowThrusterInterface = bowThrusterInterface;

                    this.LinkToProvider( bowThrusterInterface.HydraulicOilPumpInterface );
                }
            }

            // Vessel IO Expanders
            foreach ( var vesselIOExpander in this.VesselIOExpanders )
            {
                this.LinkToProvider( vesselIOExpander );
            }

            // Integrated Bridge System Interface
            //
            if ( this.IBSInterface != null )
            {
                this.LinkToProvider( this.IBSInterface );
            }

            // NMEA Interface
            if ( this.NMEAInterface != null )
            {
                this.LinkToProvider( this.NMEAInterface );
            }

            // Voyage Data Recorder Interface
            if ( this.VoyageDataRecorderInterface != null )
            {
                this.LinkToProvider( this.VoyageDataRecorderInterface );
            }

            // Global Positioning System Interfaces
            foreach ( var gpsInterface in this.GPSInterfaces )
            {
                this.LinkToProvider( gpsInterface );
            }

            // External Attitude and Heading Reference Interface
            if ( this.ExternalAHReferenceInterface != null )
            {
                this.LinkToProvider( this.ExternalAHReferenceInterface );
            }

            // External Control Interfaces
            foreach ( var externalControlInterface in this.ExternalControlInterfaces )
            {
                this.LinkToProvider( externalControlInterface );
            }

            // Electrical System Interfaces
            foreach ( var electricalSystemInterface in this.ElectricalSystemInterfaces )
            {
                this.LinkToProvider( electricalSystemInterface );
            }

            // ESS Interfaces
            foreach ( var energyStorageSystemInterface in this.EnergyStorageSystemInterfaces )
            {
                this.LinkToProvider( energyStorageSystemInterface );
            }

            // EHDU Interfaces
            foreach ( var ehduInterface in this.EHDUInterfaces )
            {
                this.LinkToProvider( ehduInterface );
            }

            // Shore Charging Interfaces
            foreach ( var shoreChargingInterface in this.ShoreChargingInterfaces )
            {
                this.LinkToProvider( shoreChargingInterface );
            }

            // Loggers
            //
            foreach ( var logger in this.Loggers )
            {
                this.LinkToProvider( logger );
            }

            // Ride Controller
            //
            if ( this.RideController != null )
            {
                this.LinkToProvider( this.RideController );
            }

            // Advanced Controllers
            //
            foreach ( var advancedController in this.AdvancedControllers )
            {
                this.LinkToProvider( advancedController );
            }

            // Remote Demand Controllers
            //
            foreach ( var remoteDemandController in this.RemoteDemandControllers )
            {
                this.LinkToProvider( remoteDemandController );
            }

            // Parameter Backup Stores
            //
            foreach ( var parameterBackupStores in this.ParameterBackupStores )
            {
                this.LinkToProvider( parameterBackupStores );
            }

            // Remote Network Extenders
            //
            foreach ( var remoteNetworkExtender in this.RemoteNetworkExtenders )
            {
                this.LinkToProvider( remoteNetworkExtender );
            }

            // Advanced Attitude and Heading References
            //
            foreach ( var advancedAHReference in this.AdvancedAHReferences )
            {
                this.LinkToProvider( advancedAHReference );
            }

            // Attitude and Heading References
            //
            foreach ( var ahReference in this.AHReferences )
            {
                this.LinkToProvider( ahReference );
            }

            // Areas
            //
            foreach ( Area area in this.Areas )
            {
                if ( area.ExternalIlluminationLevelController != null )
                {
                    area.ExternalIlluminationLevelController.ParentArea = area;

                    this.LinkToProvider( area.ExternalIlluminationLevelController );
                }

                if ( area.IlluminationLevelAdjuster != null )
                {
                    area.IlluminationLevelAdjuster.ParentArea = area;

                    this.LinkToProvider( area.IlluminationLevelAdjuster );
                }

                foreach ( ControlStation controlStation in area.ControlStations )
                {
                    controlStation.ParentArea = area;

                    foreach ( PropulsionLineInput backupGearboxInput in controlStation.BackupGearboxInputs )
                    {
                        backupGearboxInput.ParentControlStation = controlStation;

                        this.LinkToProvider( backupGearboxInput );
                    }

                    foreach ( BackupControlSet backupControlSet in controlStation.BackupControlSets )
                    {
                        backupControlSet.ParentControlStation = controlStation;

                        this.LinkToProvider( backupControlSet );
                    }

                    foreach ( FireFightingControlSet fireFightingControlSet in controlStation.FireFightingControlSets )
                    {
                        fireFightingControlSet.ParentControlStation = controlStation;

                        this.LinkToProvider( fireFightingControlSet );
                    }

                    foreach ( OperatingPosition operatingPosition in controlStation.OperatingPositions )
                    {
                        operatingPosition.ParentControlStation = controlStation;

                        foreach ( OperatorHMI operatorHMI in operatingPosition.OperatorHMIs )
                        {
                            operatorHMI.ParentOperatingPosition = operatingPosition;

                            this.LinkToProvider( operatorHMI );

                            if ( operatorHMI.AssociatedAlarmAckOrSilenceInputIsFitted.Value )
                            {
                                this.LinkToProvider( operatorHMI.AssociatedAlarmAckOrSilenceInput );
                            }
                        }

                        foreach ( PropulsionLineInput gearboxIO in operatingPosition.GearboxInputs )
                        {
                            gearboxIO.ParentOperatingPosition = operatingPosition;
                            gearboxIO.Type = FunctionType.Input;

                            this.LinkToProvider( gearboxIO );
                        }

                        foreach ( PropulsionLineInput function in operatingPosition.GearboxStateDisplays )
                        {
                            function.ParentOperatingPosition = operatingPosition;
                            function.Type = FunctionType.StateDisplay;

                            this.LinkToProvider( function );
                        }

                        foreach ( StandardControlSet standardControlSet in operatingPosition.StandardControlSets )
                        {
                            standardControlSet.ParentOperatingPosition = operatingPosition;

                            if ( standardControlSet.Helm != null )
                            {
                                standardControlSet.Helm.ParentControlSet = standardControlSet;

                                this.LinkToProvider( standardControlSet.Helm );
                            }

                            foreach ( TargetedInput throttleInput in standardControlSet.ThrottleInputs )
                            {
                                throttleInput.ParentControlSet = standardControlSet;
                                throttleInput.Surface.Value = ControlSurface.Throttle;

                                this.LinkToProvider( throttleInput );
                            }

                            foreach ( TargetedInput reverseInput in standardControlSet.ReverseInputs )
                            {
                                reverseInput.ParentControlSet = standardControlSet;
                                reverseInput.Surface.Value = ControlSurface.Reverse;

                                this.LinkToProvider( reverseInput );
                            }

                            foreach ( TargetedInput combinedInput in standardControlSet.CombinedInputs )
                            {
                                combinedInput.ParentControlSet = standardControlSet;
                                combinedInput.Surface.Value = ControlSurface.Combined;

                                this.LinkToProvider( combinedInput );
                            }
                        }

                        foreach ( ThreeAxisControlSet threeAxisControlSet in operatingPosition.ThreeAxisControlSets )
                        {
                            threeAxisControlSet.ParentOperatingPosition = operatingPosition;

                            this.LinkToProvider( threeAxisControlSet );
                        }

                        foreach ( TargetedControlSet controlSet in operatingPosition.TargetedControlSets )
                        {
                            controlSet.ParentOperatingPosition = operatingPosition;

                            this.LinkToProvider( controlSet );
                        }
                        foreach ( NavigationControlSet controlSet in operatingPosition.NavigationControlSets )
                        {
                            controlSet.ParentOperatingPosition = operatingPosition;

                            this.LinkToProvider( controlSet );
                        }

                        // Advanced Control Mode Inputs
                        foreach ( AdvancedControlModeInputs advancedControlModeInputs in operatingPosition.AdvancedControlModeInputsCollection )
                        {
                            this.LinkToProvider( advancedControlModeInputs );
                        }

                        // Associated Input
                        //
                        if ( operatingPosition.AssociatedOperatorHMIIsFitted.Value )
                        {
                            this.LinkToProvider( operatingPosition.AssociatedOperatorHMI );
                        }
                    }

                    // Support Interfaces
                    //
                    foreach ( var supportInterface in controlStation.SupportInterfaces )
                    {
                        this.LinkToProvider( supportInterface );
                    }
                }


                // Engineering Stations
                //
                foreach ( var engineeringStation in area.EngineeringStations )
                {
                    engineeringStation.ParentArea = area;

                    if ( engineeringStation.SupportInterface != null )
                    {
                        this.LinkToProvider( engineeringStation.SupportInterface );
                    }

                    if ( engineeringStation.EngineerHMI != null )
                    {
                        engineeringStation.EngineerHMI.ParentEngineeringStation = engineeringStation;

                        this.LinkToProvider( engineeringStation.EngineerHMI );
                    }
                }
            }

            // Propulsion-lines
            //
            foreach ( PropulsionLine propulsionLine in this.PropulsionLines )
            {
                propulsionLine.PropulsionController.ParentPropulsionLine = propulsionLine;

                propulsionLine.EngineInterface.ParentPropulsionLine = propulsionLine;

                if ( propulsionLine.LocalDemandController != null )
                {
                    propulsionLine.LocalDemandController.ParentPropulsionLine = propulsionLine;

                    this.LinkToProvider( propulsionLine.LocalDemandController );
                }

                if ( propulsionLine.OverrideInterface != null )
                {
                    propulsionLine.OverrideInterface.ParentPropulsionLine = propulsionLine;

                    this.LinkToProvider( propulsionLine.OverrideInterface );
                }

                if ( propulsionLine.IOExpander != null )
                {
                    propulsionLine.IOExpander.ParentPropulsionLine = propulsionLine;

                    this.LinkToProvider( propulsionLine.IOExpander );
                }

                if ( propulsionLine.DynamicPositioningControlInterfaces.Count > 0 )
                {
                    foreach ( var dpci in propulsionLine.DynamicPositioningControlInterfaces )
                    {
                        if ( dpci != null )
                        {
                            dpci.ParentPropulsionLine = propulsionLine;

                            this.LinkToProvider( dpci );
                        }
                    }
                }

                if ( propulsionLine.ElectricMachineInterfaces != null )
                {
                    foreach ( var electricMachineInterface in propulsionLine.ElectricMachineInterfaces )
                    {
                        electricMachineInterface.ParentPropulsionLine = propulsionLine;

                        this.LinkToProvider( electricMachineInterface );
                    }
                }

                if ( propulsionLine.ExternalHybridControlInterface != null )
                {
                    propulsionLine.ExternalHybridControlInterface.ParentPropulsionLine = propulsionLine;

                    this.LinkToProvider( propulsionLine.ExternalHybridControlInterface );
                }


                if ( propulsionLine.PropulsionController != null )
                {
                    propulsionLine.PropulsionController.ParentPropulsionLine = propulsionLine;

                    this.LinkToProvider( propulsionLine.PropulsionController );
                }

                if ( propulsionLine.EngineInterface != null )
                {
                    propulsionLine.EngineInterface.ParentPropulsionLine = propulsionLine;

                    this.LinkToProvider( propulsionLine.EngineInterface );
                }

                if ( propulsionLine.GearboxInterface != null )
                {
                    propulsionLine.GearboxInterface.ParentPropulsionLine = propulsionLine;

                    this.LinkToProvider( propulsionLine.GearboxInterface );
                }

                if ( propulsionLine.ExtendedGearboxInterface != null )
                {
                    propulsionLine.ExtendedGearboxInterface.ParentPropulsionLine = propulsionLine;

                    this.LinkToProvider( propulsionLine.ExtendedGearboxInterface );
                }

                if ( propulsionLine.JetInterface != null )
                {
                    var jetInterface = propulsionLine.JetInterface;

                    jetInterface.ParentPropulsionLine = propulsionLine;

                    this.LinkToProvider( jetInterface );

                    if ( jetInterface.SteeringNozzleInterface != null )
                    {
                        jetInterface.SteeringNozzleInterface.ParentJetInterface = jetInterface;

                        this.LinkToProvider( jetInterface.SteeringNozzleInterface );
                    }

                    if ( jetInterface.ReverseDuctInterface != null )
                    {
                        jetInterface.ReverseDuctInterface.ParentJetInterface = jetInterface;

                        this.LinkToProvider( jetInterface.ReverseDuctInterface );
                    }

                    if ( jetInterface.TrimNozzleInterface != null )
                    {
                        jetInterface.TrimNozzleInterface.ParentJetInterface = jetInterface;

                        this.LinkToProvider( jetInterface.TrimNozzleInterface );
                    }

                    if ( jetInterface.HydraulicOilPumpInterface != null )
                    {
                        jetInterface.HydraulicOilPumpInterface.ParentJetInterface = jetInterface;

                        this.LinkToProvider( jetInterface.HydraulicOilPumpInterface );
                    }

                    if ( jetInterface.AuxiliaryHydraulicOilPumpInterface != null )
                    {
                        jetInterface.AuxiliaryHydraulicOilPumpInterface.ParentJetInterface = jetInterface;

                        this.LinkToProvider( jetInterface.AuxiliaryHydraulicOilPumpInterface );
                    }

                    if ( jetInterface.BearingOilPumpInterface != null )
                    {
                        jetInterface.BearingOilPumpInterface.ParentJetInterface = jetInterface;

                        this.LinkToProvider( jetInterface.BearingOilPumpInterface );
                    }

                    if ( jetInterface.ForcedWaterLubricationPumpInterface != null )
                    {
                        jetInterface.ForcedWaterLubricationPumpInterface.ParentJetInterface = jetInterface;

                        this.LinkToProvider( jetInterface.ForcedWaterLubricationPumpInterface );
                    }
                }

            }
        }


        // Returns null if the unit reference isn't found in the Propulsion Line providers
        public PropulsionLineLocation? FindPropulsionLocation( Unit unit )
        {
            // Test all the provider references on the propulsion line to see if they match the unit we're looking for
            // We don't care if some of the interfaces are not fitted, etc ... they just won't match
            var match = this.PropulsionLines.FirstOrDefault( p => p.ProviderReferences.Any( u => u.Key == unit.ReferenceKey ) );

            return match?.Location;
        }

        // Propulsion line physical Index is numbered from (0) port side to starboard side
        public int? FindPropulsionPhysicalIndex( Unit unit )
        {
            // Test all the provider references on the propulsion line to see if they match the unit we're looking for
            // We don't care if some of the interfaces are not fitted, etc ... they just won't match
            var match = this.PropulsionLines.OrderBy( p => PropulsionLineMap.PhysicalLocationOrder( p.Location ) )
                                            .Select( ( PropulsionLine, Index ) => (PropulsionLine, Index) )
                                            .FirstOrDefault( e => e.PropulsionLine.ProviderReferences.Any( u => u.Key == unit.ReferenceKey ) );

            return ( match == default ) ? (int?)null : match.Index;
        }

        // Returns null if the unit reference isn't found in the operating position providers
        public (uint AreaIndex, uint StationIndex, uint OperatingPositionIndex)? FindOperatingPositionLocation( Unit unit )
        {
            foreach ( var area in this.Areas )
            {
                foreach ( var station in area.ControlStations )
                {
                    foreach ( var operatingPosition in station.OperatingPositions )
                    {
                        // Test all the provider references in operating position to see if they match the unit we're looking for
                        // We don't really care if some of the interfaces are not fitted, etc ... they just won't match
                        if ( operatingPosition.ProviderReferences.Any( u => u.Key == unit.ReferenceKey ) )
                        {
                            return (area.Index, station.Index, operatingPosition.Index);
                        }
                    }
                }
            }

            return null;
        }

        public uint? FindExternalControlInterfaceIndex( Unit unit )
        {
            return this.ExternalControlInterfaces.FirstOrDefault( e => e.ProviderReferences.Any( u => u.Key == unit.ReferenceKey ) )?.Index;
        }

        // Returns null if the unit reference isn't found in the operating position providers
        public uint? FindElectricalSystemInterfaceIndex( Unit unit ) => this.FindElectricalSystemInterface( unit )?.Index;
        public ElectricalSystemScope? FindElectricalSystemInterfaceScope( Unit unit ) => this.FindElectricalSystemInterface( unit )?.Scope.Value;

        public ElectricalSystemInterface FindElectricalSystemInterface( Unit unit )
        {
            return this.ElectricalSystemInterfaces.FirstOrDefault( es => es.ProviderReferences.Any( u => u.Key == unit.ReferenceKey ) );
        }

        public (InputTarget Location, uint Index)? FindBowThrusterInterfaceLocationAndIndex( Unit unit )
        {
            foreach ( var bowThrusterInterface in this.BowThrusterInterfaces )
            {
                if ( bowThrusterInterface.ProviderReferences.Any( u => u.Key == unit.ReferenceKey ) )
                {
                    return (bowThrusterInterface.Location, bowThrusterInterface.Index);
                }
            }

            return null;
        }

        public bool IsControlSetProvider( UnitReference unitReference )
        {
            if ( unitReference == null )
            {
                return false;
            }

            return this.Areas
                           .SelectMany( area => area.ControlStations )
                           .SelectMany( controlStation => controlStation.OperatingPositions )
                           .SelectMany( op => op.ControlSetProviderReferences )
                           .Any( unitRef => unitRef.Key == unitReference.Key );
        }

        public OperatingPosition OperatingPositionOf( UnitReference unitReference )
        {
            if ( unitReference == null )
            {
                return null;
            }

            return this.Areas
                       .SelectMany( area => area.ControlStations )
                       .SelectMany( st => st.OperatingPositions )
                       .FirstOrDefault( op => op.ProviderReferences.Any( unitRef => unitRef.Key == unitReference.Key ) );
        }

        public ControlStation ControlStationOf( UnitReference unitReference )
        {
            if ( unitReference == null )
            {
                return null;
            }

            return this.Areas
                       .SelectMany( area => area.ControlStations )
                       .FirstOrDefault( controlStation => controlStation.ProviderReferences.Any( unitRef => unitRef.Key == unitReference.Key ) );
        }

        /// The following methods generate layout location string(s) for various use-cases. As LayoutLocation is used as a lookup
        /// key (in both internal collections and serialised data), it is important that they are generated consistently - and maintained
        /// across FieldSupport releases.
        /// To help achieve this, the following methods are structured so that the actual LayoutLocation string generation is performed by
        /// one of the overloaded static GenerateLayoutLocation() methods - these are the definitive reference implementations - and we
        /// should strive to not scatter duplicate implementations throughout the code base.
        ///
        /// ParameterScope.Global, which is a vessel-wide/global parameter, will always have a LayoutLocation of null
        /// Other formats are:
        ///    PerPropulsionLine            "PL_ll",
        ///    PerNode                      "PL_ll.nn" where ll is the two-letter PropulsionLine location and nn is the node number
        ///    PerOperatingPosition         "OP_a.s.p", where a is the area number, s is the station number and p is the operating position number (these are 1-based)
        ///    PerStation                   "ST_a.s", a and s as above
        ///    PerStandardControlSet        "SC_a.s.p.cs", a, s and p as above, cs is the StandardControlSet index (1-based)
        ///    PerElectricalSystemInterface "ES_n", where n is the ElectricalSystemInterface index (1-based)
        ///    PerElectricalSystem          "EL_ll", where where ll is the two-letter Electrical System Scope
        ///    PerDPInterface               "DP_ll.n" where ll is the two-letter PropulsionLine location and n is the DP Priority/Index (0..2)
        ///    PerBowThrusterInterface      "BT_ll.n", where ll is the two-letter bow thruster location and n is the index (1-based)
        ///    PerExternalControlInterface  "XC_n", where n is the External Control index (1-based)
        ///                                  NOTE: There can be only one of these per operating position.
        /// future additions might be:
        ///    PerThreeAxisControlSet       "TA_a.s.p.ta", a, s and p as above, ta is the ThreeAxisControlSet index (1-based)
        ///                                 "AC_n" for multiple Advanced controllers
        /// it is important to note that the StandardControlSet and the ThreeAxisControlSet indexes have their own number spaces
        /// and will overlap. (Treat this as a warning, if you are considering a 'ControlSet' or 'RemoteControlSet' numbering scheme)
        ///
        public static string GenerateLayoutLocation( PropulsionLineLocation? propulsionLineLocation )
                                          => $"PL_{propulsionLineLocation?.ToTwoLetterLabel()}";
        public static string GenerateLayoutLocation( uint areaIndex, uint stationIndex )
                                          => $"ST_{areaIndex + 1}.{stationIndex + 1}";
        public static string GenerateLayoutLocation( uint areaIndex, uint stationIndex, uint operatingPositionIndex )
                                          => $"OP_{areaIndex + 1}.{stationIndex + 1}.{operatingPositionIndex + 1}";
        public static string GenerateLayoutLocationExternalControlInterface( uint index )
                                          => $"XC_{index + 1}";
        public static string GenerateLayoutLocationStandard( uint areaIndex, uint stationIndex, uint operatingPositionIndex, uint standardControlSetIndex )
                                          => $"SC_{areaIndex + 1}.{stationIndex + 1}.{operatingPositionIndex + 1}.{standardControlSetIndex + 1}";
        public static string GenerateLayoutLocationElectricalSystemInterface( uint index )
                                          => $"ES_{index + 1}";
        public static string GenerateLayoutLocation( ElectricalSystemScope? scope )
                                          => $"EL_{scope?.ToTwoLetterLabel()}";
        public static string GenerateLayoutLocationECS( int index, string esLayoutLocation )
                                          => $"{esLayoutLocation}.ECS{index + 1}";
        public static string GenerateLayoutLocationBSC( int index, string esLayoutLocation )
                                          => $"{esLayoutLocation}.BSC{index + 1}";
        public static string GenerateLayoutLocationDP( PropulsionLineLocation propulsionLineLocation, uint dpIndex )
                                          => $"DP_{propulsionLineLocation.ToTwoLetterLabel()}.{dpIndex}";
        public static string GenerateLayoutLocationBowThrusterInterface( InputTarget location, uint index ) => $"BT_{location.Abbrieviated()}.{index + 1}";

        public string GenerateLayoutLocation( ParameterScope scope, Unit unit, uint nodeNumber = 0 )
        {
            switch ( scope )
            {
                case ParameterScope.Global:
                    // Vessel parameter
                    return null;

                case ParameterScope.PerNode:
                    {
                        var location = this.FindPropulsionLocation( unit );
                        return location.HasValue ? $"{GenerateLayoutLocation( location.Value )}.{nodeNumber}"
                                                 : null;
                    }

                case ParameterScope.PerPropulsionLine:
                    {
                        var location = this.FindPropulsionLocation( unit );
                        return location.HasValue ? GenerateLayoutLocation( location.Value )
                                                 : null;
                    }

                case ParameterScope.PerOperatingPosition:
                    {
                        var location = this.FindOperatingPositionLocation( unit );
                        return location.HasValue ? GenerateLayoutLocation( location.Value.AreaIndex, location.Value.StationIndex, location.Value.OperatingPositionIndex )
                                                 : null;
                    }

                case ParameterScope.PerElectricalSystemInterface:
                    {
                        var index = this.FindElectricalSystemInterfaceIndex( unit );
                        return index.HasValue ? GenerateLayoutLocationElectricalSystemInterface( index.Value )
                                              : null;
                    }

                case ParameterScope.PerElectricalSystem:
                    {
                        var esScope = this.FindElectricalSystemInterfaceScope( unit );
                        return esScope.HasValue ? GenerateLayoutLocation( esScope.Value )
                                                : null;
                    }

                case ParameterScope.PerDPInterface:
                    {
                        PropulsionLineLocation? location = this.FindPropulsionLocation( unit );
                        return location.HasValue &&
                               unit is DPIU dpiu ? GenerateLayoutLocationDP( location.Value, dpiu.Index )
                                                 : null;
                    }

                case ParameterScope.PerBowThrusterInterface:
                    {
                        var locationAndIndex = this.FindBowThrusterInterfaceLocationAndIndex( unit );
                        return locationAndIndex.HasValue ? GenerateLayoutLocationBowThrusterInterface( locationAndIndex.Value.Location, locationAndIndex.Value.Index )
                                                         : null;
                    }

                case ParameterScope.PerExternalControlInterface:
                    {
                        var index = this.FindExternalControlInterfaceIndex( unit );
                        return index.HasValue ? GenerateLayoutLocationExternalControlInterface( index.Value )
                                              : null;
                    }

                default:
                    throw new NotImplementedException( "Unsupported ParameterScope" );
            }
        }

        public ElectricalSystemScope ExtractElectricalSystemScope( string layoutLocation )
        {
            // An Electrical System Layout Location may look like "EL_PS" or "EL_PS.ECS0"
            if ( layoutLocation != null )
            {
                string esLocation = layoutLocation.Split( '.' ).FirstOrDefault() ?? "";
                var tokens = esLocation.Split( '_' );
                if ( ( tokens.Length >= 2 ) && ( tokens[0] == "EL" ) )
                {
                    return ElectricalSystemScopeHelpers.FromTwoLetterLabel( tokens[1] );
                }
                else
                {
                    int index = ExtractElectricalSystemInterfaceIndex( layoutLocation );
                    if ( index >= 0 )
                    {
                        return this.ElectricalSystemInterfaces[index].Scope.Value;
                    }
                }
            }
            return ElectricalSystemScope.Unknown;
        }

        public int ExtractElectricalSystemInterfaceIndex( string layoutLocation )
        {
            if ( layoutLocation != null )
            {
                var tokens = layoutLocation.Split( '_' );
                if ( ( tokens.Length >= 2 ) && ( tokens[0] == "ES" ) )
                {
                    // There is probably only 1 remaining token, but just in case join and re-insert any _ that were removed by split.
                    var remainder = string.Join( "_", tokens.Skip( 1 ) );
                    if ( int.TryParse( remainder, out int value ) && ( value >= 1 ) )
                    {
                        // The index in the Parameter layoutLocation is 1-based, but the actual indices (including the
                        // ElectricalSystemInterface.Index property) are 0-based.
                        return value - 1;
                    }
                }
            }
            return -1;
        }

        private string ECSCountMetricName( string layoutLocation )
        {
            var electricalSystemScope = this.ExtractElectricalSystemScope( layoutLocation );
            var electricalSystemInterface = this.ElectricalSystemInterfaces.FirstOrDefault(
                esi => esi.Scope.Value == electricalSystemScope );

            return ( electricalSystemInterface?.InterfaceType.Value == ElectricalSystemInterfaceType.HJECS ) ? "HJECS.ECSCount"
                                                                                                             : "DanfossECS.ECSCount";
        }

        /// <summary>
        /// The result set is ordered:
        /// - port to starboard for'PerPropulsionLine' and by
        /// - area/station/operatingPosition for 'PerOperatingPosition', 'PerStation', and 'PerExternalControlInterface'
        /// </summary>
        public IEnumerable<string> GenerateOrderedLayoutLocations( ParameterScope scope, decimal targetPackageVersion, string parentLayoutLocation = null, uint? unitIndex = null )
        {
            // The PropulsionLine and Areas collections should already be ordered in the manner specified here,
            // however, this is dependent on creation order. The ordering operations here are to:
            //      1) make order explicit (it's important for the behaviour of ArrayParameters)
            //      2) ensure we are robust to possible future changes to creation order or file-formats

            switch ( scope )
            {
                case ParameterScope.Global:
                    // Vessel parameter -> one layout location, which is null!
                    return new List<string>()
                           {
                               null
                           };

                case ParameterScope.PerPropulsionLine:
                    return this.PropulsionLines
                               .OrderBy( propulsionLine => PhysicalLocationOrder( propulsionLine.Location ) )
                               .Select( propulsionLine => GenerateLayoutLocation( propulsionLine.Location ) );

                case ParameterScope.PerStation:
                    bool hasExplicitExternalOperatingPositions = StaticDataAccess.Interface.HasExplicitExternalOperatingPositions( targetPackageVersion );
                    return this.Areas.SelectMany( a => a.ControlStations, ( area, station ) => (area, station) )
                               .Where( t => hasExplicitExternalOperatingPositions || !t.station.HasExternalOperatingPosition)
                               .OrderBy( t => t.area.Index )
                               .ThenBy( t => t.station.Index )
                               .Select( t => GenerateLayoutLocation( t.area.Index, t.station.Index ) );

                case ParameterScope.PerOperatingPosition:
                    // `PerOperatingPosition` only counts Operating Positions that have a physical control interface to the vessel systems
                    // I.e. It excludes any that are purely 'External' Role (they are counted in 'PerExternalControlInterface')
                    return this.Areas.SelectMany( a => a.ControlStations, ( area, station ) => (area, station) )
                               .SelectMany( areaStation => areaStation.station.OperatingPositions, ( areaStation, position ) => (areaStation.area, areaStation.station, position) )
                               .Where( t => t.position.OperatorHMIs.Any( hmi => hmi.Role.Value != OperatorHMIRole.External ) )
                               .OrderBy( t => t.area.Index )
                               .ThenBy( t => t.station.Index )
                               .ThenBy( t => t.position.Index )
                               .Select( t => GenerateLayoutLocation( t.area.Index, t.station.Index, t.position.Index ) );

                case ParameterScope.PerStandardControlSet:
                    return this.Areas.SelectMany( a => a.ControlStations, ( area, station ) => (area, station) )
                               .SelectMany( areaStation => areaStation.station.OperatingPositions, ( areaStation, position ) => (areaStation.area, areaStation.station, position) )
                               .SelectMany( areaStationPosition => areaStationPosition.position.StandardControlSets, ( areaStationPosition, set ) => (areaStationPosition.area, areaStationPosition.station, areaStationPosition.position, set) )
                               .OrderBy( t => t.area.Index )
                               .ThenBy( t => t.station.Index )
                               .ThenBy( t => t.position.Index )
                               .ThenBy( t => t.set.Index )
                               .Select( t => GenerateLayoutLocationStandard( t.area.Index, t.station.Index, t.position.Index, t.set.Index ) );

                case ParameterScope.PerElectricalSystemInterface:
                    return this.ElectricalSystemInterfaces
                               .OrderBy( e => e.Index )
                               .Select( e => GenerateLayoutLocationElectricalSystemInterface( e.Index ) );

                case ParameterScope.PerElectricalSystem:
                    return this.ElectricalSystemScopes
                               .OrderBy( PhysicalScopeOrder )
                               .Select( s => GenerateLayoutLocation( s ) );

                case ParameterScope.PerECS:
                    if ( parentLayoutLocation != null )
                    {
                        string ecsCountMetric = this.ECSCountMetricName( parentLayoutLocation );
                        if ( int.TryParse( this.LayoutMetrics.GetMetric( ecsCountMetric, parentLayoutLocation ), out int ecsCount ) )
                        {
                            return Enumerable.Range( 0, ecsCount ).Select( i => GenerateLayoutLocationECS( i, parentLayoutLocation ) );
                        }
                        else
                        {
                            throw new ArgumentException( $"{this.MethodName()}: Unable to determine ECS count for ${parentLayoutLocation}" );
                        }
                    }
                    else
                    {
                        throw new ArgumentException( $"{this.MethodName()}: Must specify layoutLocation for PerECS scope" );
                    }

                case ParameterScope.PerBSC:
                    if ( parentLayoutLocation != null )
                    {
                        if ( int.TryParse( this.LayoutMetrics.GetMetric( "CorvusESS.BSCCount", parentLayoutLocation ), out int bscCount ) )
                        {
                            return Enumerable.Range( 0, bscCount ).Select( i => GenerateLayoutLocationBSC( i, parentLayoutLocation ) );
                        }
                        else
                        {
                            throw new ArgumentException( $"{this.MethodName()}: Unable to determine BSC count for ${parentLayoutLocation}" );
                        }
                    }
                    else
                    {
                        throw new ArgumentException( $"{this.MethodName()}: Must specify layoutLocation for PerBSC scope" );
                    }

                case ParameterScope.PerDPInterface:
                    return this.PropulsionLines
                               .OrderBy( propulsionLine => PhysicalLocationOrder( propulsionLine.Location ) )
                               .Select( propulsionLine => GenerateLayoutLocationDP( propulsionLine.Location, unitIndex.Value ) );


                case ParameterScope.PerBowThrusterInterface:
                    return this.BowThrusterInterfaces
                               .OrderBy( b => b.Location )
                               .ThenBy( b => b.Index )
                               .Select( b => GenerateLayoutLocationBowThrusterInterface( b.Location, b.Index ) );

                case ParameterScope.PerExternalControlInterface:
                    return this.ExternalControlInterfaces
                               .OrderBy( e => e.Index )
                               .Select( e => GenerateLayoutLocationExternalControlInterface( e.Index ) );

                default:
                    // Do nothing?
                    throw new NotImplementedException( $"{this.MethodName()}: Unsupported ParameterScope" );
            }
        }

        /// parentLayoutLocation is only used for scopes that require a parent location to determine the list of locations (e.g. PerECS)
        /// passing null for parentLayoutLocation in these cases will return all possible locations; sometimes this is desirable
        public List<(string LayoutLocation, string LayoutLocationLabel)> GenerateLayoutLocationsWithLabel( ParameterScope scope, string parentLayoutLocation, decimal targetPackageVersion, uint? unitIndex = null )
        {
            var layoutLocations = new List<(string LayoutLocation, string LayoutLocationLabel)>();

            switch ( scope )
            {
                case ParameterScope.Global:
                    // Vessel parameter - Empty!
                    layoutLocations.Add( (string.Empty, string.Empty) );
                    break;

                // PENDING: Multiple Advanced Controller Support
                //case ParameterScope.PerAdvancedController:
                //    foreach ( var advancedController in this.AdvancedControllers )
                //    {
                //        columns.Add( ( $"ADV_{advancedController.Index + 1}", $"{advancedController.Index + 1}" ) );
                //    }
                //    break;

                case ParameterScope.PerNode:
                    foreach ( var propulsionLine in this.PropulsionLines )
                    {
                        layoutLocations.Add( ($"{GenerateLayoutLocation( propulsionLine.Location )}.0", $"{propulsionLine.Location}.0") );
                        layoutLocations.Add( ($"{GenerateLayoutLocation( propulsionLine.Location )}.1", $"{propulsionLine.Location}.1") );
                    }
                    break;

                case ParameterScope.PerPropulsionLine:
                    layoutLocations = this.PropulsionLines
                                          .Select( propulsionLine => (GenerateLayoutLocation( propulsionLine.Location ),
                                                                      $"{propulsionLine.Location.ToExtendedLocationLabel( propulsionLine.JetRole.Value )} - {propulsionLine.JetModel.Value}") ).ToList();
                    break;

                case ParameterScope.PerOperatingPosition:
                    foreach ( var area in this.Areas )
                    {
                        foreach ( var station in area.ControlStations )
                        {
                            bool useIndex = station.OperatingPositions.Count > 1;
                            // `PerOperatingPosition` only counts Operating Positions that have a direct control interface to the vessel systems
                            // I.e. It excludes any that are purely 'External' Role
                            var positions = station.OperatingPositions.Where( t => t.OperatorHMIs.Any( hmi => hmi.Role.Value != OperatorHMIRole.External ) );

                            foreach ( var position in positions )
                            {
                                string label = station.Name.ValueText + ( useIndex ? $".{position.Index}" : string.Empty );
                                layoutLocations.Add( (GenerateLayoutLocation( area.Index, station.Index, position.Index ), label) );
                            }
                        }
                    }
                    break;

                case ParameterScope.PerStation:
                    bool hasExplicitExternalOperatingPositions = StaticDataAccess.Interface.HasExplicitExternalOperatingPositions( targetPackageVersion );
                    foreach ( var area in this.Areas )
                    {
                        foreach ( var station in area.ControlStations.Where( s => hasExplicitExternalOperatingPositions || !s.HasExternalOperatingPosition ) )
                        {
                            layoutLocations.Add( (GenerateLayoutLocation( area.Index, station.Index ), station.Name.ValueText) );
                        }
                    }
                    break;

                case ParameterScope.PerElectricalSystemInterface:
                    foreach ( var electricalSystemInterface in this.ElectricalSystemInterfaces )
                    {
                        layoutLocations.Add( (GenerateLayoutLocationElectricalSystemInterface( electricalSystemInterface.Index ), electricalSystemInterface.Label) );
                    }
                    break;

                case ParameterScope.PerElectricalSystem:
                    layoutLocations = this.ElectricalSystemScopes
                                          .Select( esScope => ( GenerateLayoutLocation( esScope ), esScope.ToString() ) ).ToList();
                    break;

                case ParameterScope.PerECS:
                    {
                        int ecsCount = (int)LayoutMapConstraints.MaxElectricalControlSystemsPerElectricalSystem;
                        if ( parentLayoutLocation != null )
                        {
                            try
                            {
                                string ecsCountMetric = this.ECSCountMetricName( parentLayoutLocation );
                                ecsCount = int.Parse( this.LayoutMetrics.GetMetric( ecsCountMetric, parentLayoutLocation ) );
                            }
                            catch
                            {
                                throw new ArgumentException( $"{this.MethodName()}: Unable to determine ECS count for ${parentLayoutLocation}" );
                            }
                        }
                        layoutLocations = Enumerable.Range( 0, ecsCount ).Select( i => (GenerateLayoutLocationECS( i, parentLayoutLocation ), $"ECS {i + 1}") ).ToList();
                        break;
                    }

                case ParameterScope.PerBSC:
                    {
                        int bscCount = (int)LayoutMapConstraints.MaxBatterySystemControllersPerEnergyStorageSystem;
                        if ( parentLayoutLocation != null )
                        {
                            try
                            {
                                bscCount = int.Parse( this.LayoutMetrics.GetMetric( "CorvusESS.BSCCount", parentLayoutLocation ) );
                            }
                            catch
                            {
                                throw new ArgumentException( $"{this.MethodName()}: Unable to determine BSC count for ${parentLayoutLocation}" );
                            }
                        }
                        layoutLocations = Enumerable.Range( 0, bscCount ).Select( i => (GenerateLayoutLocationBSC( i, parentLayoutLocation ), $"BSC {i + 1}") ).ToList();
                        break;
                    }

                case ParameterScope.PerDPInterface:
                    layoutLocations = this.PropulsionLines
                                          .Select( propulsionLine => (GenerateLayoutLocationDP( propulsionLine.Location, unitIndex.Value ),
                                                                      $"{propulsionLine.Location.ToExtendedLocationLabel( propulsionLine.JetRole.Value )}") ).ToList();
                    break;

                case ParameterScope.PerBowThrusterInterface:
                    foreach ( var bowThrusterInterface in this.BowThrusterInterfaces )
                    {
                        layoutLocations.Add( (GenerateLayoutLocationBowThrusterInterface( bowThrusterInterface.Location, bowThrusterInterface.Index ),
                                               bowThrusterInterface.Label) );
                    }
                    break;

                case ParameterScope.PerExternalControlInterface:
                    foreach ( var externalInterface in this.ExternalControlInterfaces )
                    {
                        // For XCIUs we generate a label that is:
                        //  "External Interface" or
                        //  "External Interface {index+1}" when the XCIU is not providing any control sets,
                        //                                 (this will typically occur when it is used by an EHDU),
                        //  {stationName}                  when the XCIU is the sole operating position for that station, or
                        //  {stationName}.{index+1}        otherwise
                        OperatingPosition position = this.OperatingPositionOf( externalInterface.ProviderReference );
                        bool useStation = this.IsControlSetProvider( externalInterface.ProviderReference );
                        bool useIndex = useStation ? position?.ParentControlStation.OperatingPositions.Count > 1
                                                   : this.ExternalControlInterfaces.Count > 1;
                        string label = useStation ? useIndex ? $"{position.ParentControlStation.Name.ValueText}.{position.Index + 1}"
                                                             : position.ParentControlStation.Name.ValueText
                                                  : useIndex ? $"External Interface {externalInterface.Index + 1}"
                                                             : "External Interface";
                        layoutLocations.Add( (GenerateLayoutLocationExternalControlInterface( externalInterface.Index ), label ) );
                    }
                    break;

                default:
                    throw new NotImplementedException( $"{this.MethodName()}: Unsupported ParameterScope" );
            }

            return layoutLocations;
        }

        public bool EngineIsFitted( PropulsionLineLocation location )
        {
            return PropulsionLines.FirstOrDefault( pLine => pLine.Location == location )?.EngineIsFitted.Value ?? false;
        }

        public bool GearboxIsFitted( PropulsionLineLocation location )
        {
            return PropulsionLines.FirstOrDefault( pLine => pLine.Location == location )?.GearboxIsFitted.Value ?? false;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void PopulateReference( UnitReference reference )
        {
            if ( ( _designedSystem != null ) &&
                 ( reference != null ) &&
                 ( reference.Key != null ) )
            {
                if ( reference.Key.StartsWith( "ACU" ) )
                {
                    reference.Item = _designedSystem.FindACU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "BIU" ) )
                {
                    reference.Item = _designedSystem.FindBIU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "BTCU" ) )
                {
                    reference.Item = _designedSystem.FindBTCU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "CCU" ) )
                {
                    reference.Item = _designedSystem.FindCCU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "DLU" ) )
                {
                    reference.Item = _designedSystem.FindDLU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "DMIU" ) )
                {
                    reference.Item = _designedSystem.FindDMIU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "DPIU" ) )
                {
                    reference.Item = _designedSystem.FindDPIU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "ESIU" ) )
                {
                    reference.Item = _designedSystem.FindESIU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "FFCU" ) )
                {
                    reference.Item = _designedSystem.FindFFCU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "HJU" ) )
                {
                    reference.Item = _designedSystem.FindHJU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "HRIU" ) )
                {
                    reference.Item = _designedSystem.FindHRIU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "HTU" ) )
                {
                    reference.Item = _designedSystem.FindHTU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "HWU" ) )
                {
                    reference.Item = _designedSystem.FindHWU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "JCU" ) )
                {
                    reference.Item = _designedSystem.FindJCU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "LCU" ) )
                {
                    reference.Item = _designedSystem.FindLCU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "MBU" ) )
                {
                    reference.Item = _designedSystem.FindMBU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "MJU" ) )
                {
                    reference.Item = _designedSystem.FindMJU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "SMJU" ) )
                {
                    reference.Item = _designedSystem.FindSMJU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "NTU" ) )
                {
                    reference.Item = _designedSystem.FindNTU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "PCU" ) )
                {
                    reference.Item = _designedSystem.FindPCU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "PCXU" ) )
                {
                    reference.Item = _designedSystem.FindPCXU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "SDU" ) )
                {
                    reference.Item = _designedSystem.FindSDU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "SJU" ) )
                {
                    reference.Item = _designedSystem.FindSJU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "VCU" ) )
                {
                    reference.Item = _designedSystem.FindVCU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "VDRIU" ) )
                {
                    reference.Item = _designedSystem.FindVDRIU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "XCIU" ) )
                {
                    reference.Item = _designedSystem.FindXCIU( reference.Key );
                }
                else if ( reference.Key.StartsWith( "XIU" ) )
                {
                    reference.Item = _designedSystem.FindXIU( reference.Key );
                }
                else
                {
                    // Unknown unit type
                    Record.Error( $"Unknown Unit Type in SystemLayout: {StringHelpers.MethodName()} - probably because a new unit type is being added and needs to be added here", "SystemLayout", outputToDebug: true );
                }
            }
        }

        private void LinkToProvider( SystemFunction systemFunction )
        {
            if ( ( systemFunction != null ) &&
                 ( systemFunction.ProviderReference != null ) )
            {
                this.PopulateReference( systemFunction.ProviderReference );

                systemFunction.ProviderReference.Item?.LinkSystemFunction( systemFunction );
            }
        }
    }
}
