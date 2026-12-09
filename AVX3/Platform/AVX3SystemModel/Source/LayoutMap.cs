using System;
using System.IO;
using System.Linq;
using System.Xml.Serialization;
using System.Collections.ObjectModel;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Data.Utilities;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
using HamJet.Models.Support.Vessels;
using HamJet.Types.AVX3Types;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ProjectDesignerPermissions
    {
        public static bool FullLayoutEditingIsAllowed { get; set; } = false;
        public static bool IsApprover { get; set; } = false;
    }

    public class LayoutMapConstraints
    {
        // System Layout Constraints
        public static uint MaxAreaCount => (uint)( ProjectDesignerPermissions.FullLayoutEditingIsAllowed ? 6 : PreApprovedMaxAreaCount );

        public static uint MaxControlStationCount => (uint)( ProjectDesignerPermissions.FullLayoutEditingIsAllowed ? 6 : PreApprovedMaxControlStationCount );

        // PENDING: MinControlStationCount may be 0 when XCIU and EngineeringStation is available
        public static uint MinControlStationCount => (uint)( ProjectDesignerPermissions.FullLayoutEditingIsAllowed ? 1 : PreApprovedMinControlStationCount );

        public static uint MaxOperatingPositionCount => (uint)( ProjectDesignerPermissions.FullLayoutEditingIsAllowed ? 15 : PreApprovedMaxOperatingPositionCount );

        public static uint MaxControlSetCount => (uint)( ProjectDesignerPermissions.FullLayoutEditingIsAllowed ? 15 : PreApprovedMaxControlSetCount );

        public static uint MaxOperatingPositionCountPerControlStation => (uint)( ProjectDesignerPermissions.FullLayoutEditingIsAllowed ? 4 : PreApprovedMaxOperatingPositionCountPerControlStation );

        // Original Design constraint that #StandardControlSets + #3AxisControlSets <= 4 per Operating Position
        // HLDM 572 Change to allow binding EMC AVX-DS rig: allow up to 4 of both StandardControlSets and 3AxisControlSets:
        public static uint MaxControlSetCountPerOperatingPosition => (uint)( ProjectDesignerPermissions.FullLayoutEditingIsAllowed ? ( 4 + MaxThreeAxisControlSetCountPerOperatingPosition ) : PreApprovedMaxControlSetCountPerOperatingPosition );

        public static uint MinControlSetCountPerOperatingPosition => (uint)( ProjectDesignerPermissions.FullLayoutEditingIsAllowed ? 0 : PreApprovedMinControlSetCountPerOperatingPosition );

        public static uint MaxThreeAxisControlSetCountPerOperatingPosition => (uint)( ProjectDesignerPermissions.FullLayoutEditingIsAllowed ? 4 : PreApprovedMaxThreeAxisControlSetCountPerOperatingPosition );


        // Pre-approved System Layout Constraints
        public static uint PreApprovedMaxAreaCount => 4;

        public static uint PreApprovedMaxControlStationCount => 4;

        public static uint PreApprovedMinControlStationCount => 1;

        public static uint PreApprovedMaxOperatingPositionCount => 8;

        public static uint PreApprovedMaxControlSetCount => 15;

        public static uint PreApprovedMaxOperatingPositionCountPerControlStation => 2;

        public static uint PreApprovedMaxControlSetCountPerOperatingPosition => 3;

        public static uint PreApprovedMinControlSetCountPerOperatingPosition => 1;

        public static uint PreApprovedMaxThreeAxisControlSetCountPerOperatingPosition => 1;

        public static uint PreApprovedMaxExternalControlInterfaceCount => 1;

        // Designed System Constraints
        public static uint MaxCrossBusCount => (uint)( ProjectDesignerPermissions.FullLayoutEditingIsAllowed ? 5 : MaxPreApprovedCrossBusCount );

        // Note: This limit aligns with the CCU NodeRecord ExpectedUnit limit of 28
        public static uint CombinedControlMaxUnitCountPerCrossSegment => 28;

        // Note: This limit aligns with the non-CCU NodeRecord ExpectedUnit limit of 15
        public static uint DistributedControlMaxUnitCountPerCrossSegment => 15;

        // Defined by Cross-functional implementation meeting 4/11/2019
        public static uint MaxTotalCrossSegmentUnits => 50;

        public static uint CombinedControlCrossSegmentPowerLimitInWatts => 30;

        public static uint DistributedControlCrossSegmentPowerLimitInWatts => 20;

        public static uint CombinedControlCrossSegementCableLengthLimitInMetres => 90;

        public static uint DistributedControlCrossSegmentCableLengthLimitInMetres => 40;


        // Pre-approved Designed System Constraints
        public static uint MaxPreApprovedCrossBusCount => 3;

        // Electrical System Constraints
        public static uint MaxElectricalControlSystemsPerElectricalSystem => 2;

        public static uint MaxBatterySystemControllersPerEnergyStorageSystem => 12;
    }

    /// <summary>
    /// A LayoutMap maps the system layout to the designed physical system.
    /// The designed physical system is later bound to the discovered
    /// physical system. This allows the discovered physical units to know
    /// what their role in the system is and what the things they need to
    /// interact with are.
    /// </summary>
    [XmlType( "LayoutMap" )]
    public class LayoutMap : ObservableModelItem
    {
        private bool _backupGearboxInputsAreShared;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler LayoutMapUpdatedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public LayoutMap()
        {
            this.VesselProjectIdentifier = Guid.Empty;
            this.Instance = 1;
            this.VesselIdentifier = Guid.Empty;

            this.ValidationErrorMessages = new List<ErrorMessage>();

            this.SystemLayout = new SystemLayout();

            this.DesignedSystem = new DesignedSystem();

            _backupGearboxInputsAreShared = false;

            this.InitialiseRingBus();

            VCU designedVCU0 = this.DesignedSystem.RingBus.VCUs.Where( vcu => ( vcu.Instance == 0 ) ).FirstOrDefault();
            VCU designedVCU1 = this.DesignedSystem.RingBus.VCUs.Where( vcu => ( vcu.Instance == 1 ) ).FirstOrDefault();

            var remoteDemandController0 = new RemoteDemandController();
            remoteDemandController0.ProviderReference = new UnitReference( designedVCU0 );
            this.SystemLayout.RemoteDemandControllers.Add( remoteDemandController0 );

            var remoteDemandController1 = new RemoteDemandController();
            remoteDemandController1.ProviderReference = new UnitReference( designedVCU1 );
            this.SystemLayout.RemoteDemandControllers.Add( remoteDemandController1 );

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlElement( "VesselProjectIdentifier" )]
        public Guid VesselProjectIdentifier { get; set; }

        [XmlElement( "Instance" )]
        public int Instance { get; set; }

        [XmlElement( "VesselIdentifier" )]
        public Guid VesselIdentifier { get; set; }

        // System Layout
        [XmlElement( "SystemLayout" )]
        public SystemLayout SystemLayout { get; set; }

        // Designed System Installation
        [XmlElement( "DesignedSystem" )]
        public DesignedSystem DesignedSystem { get; set; }

        [XmlIgnore]
        public Key32 VesselKey
        {
            get
            {
                uint hashKey = DataHelpers.JenkinsHashKey( this.VesselIdentifier.ToByteArray() );

                // Reserve '0' for use as 'None'
                if ( hashKey == (uint)Key32.Values.None )
                {
                    return new Key32( Key32.MaximumValue );
                }
                return new Key32( (double)hashKey );
            }
        }

        [XmlIgnore]
        public uint LayoutMapSignature
        {
            get
            {
                var hashProvider = new DataHelpers.Jenkins96();

                // Don't include the project or vessel identifier or name in the signature
                // so that all vessels in the same fleet, with the same layout map, have the
                // same signature
                Guid vesselProjectIdentifier = this.VesselProjectIdentifier;
                Guid vesselIdentifier = this.VesselIdentifier;

                this.VesselProjectIdentifier = Guid.Empty;
                this.VesselIdentifier = Guid.Empty;

                byte[] dataBlock = this.GetDataBlock<LayoutMap>( this );

                this.VesselProjectIdentifier = vesselProjectIdentifier;
                this.VesselIdentifier = vesselIdentifier;

                return hashProvider.ComputeHash( dataBlock );
            }
        }

        [XmlIgnore]
        public int ControlStationCount => this.SystemLayout.Areas.Sum( area => area.ControlStations.Count() );

        public bool AdvancedControlsIsOk
        {
            get
            {
                bool advancedControlsIsOk = true;

                if ( this.SystemLayout.AdvancedControllers.Count > 0 )
                {
                    foreach ( Area area in this.SystemLayout.Areas )
                    {
                        foreach ( ControlStation controlStation in area.ControlStations )
                        {
                            foreach ( OperatingPosition operatingPosition in controlStation.OperatingPositions )
                            {
                                if ( operatingPosition.ThreeAxisControlSets.Count > 0 )
                                {
                                    advancedControlsIsOk &= ( operatingPosition.AdvancedControlModeInputsCollection.Count > 0 );
                                }
                            }
                        }
                    }
                }

                return advancedControlsIsOk;
            }
        }

        [XmlIgnore]
        public bool ElectricalSystemControlIsOk
        {
            get
            {
                // "Electrical System Control" here refers to a subset of features that use the Electrical System Operation PG,
                // to directly control the Electrical System itself. You can have an Electrical System integration without these features.
                var systemLayout = this.SystemLayout;
                // These features configure the OperatorHMI...
                bool anyElectricalSystemControlFeaturesAreFitted =
                    systemLayout.ElectricalSystemFaultClearingIsFitted.Value ||
                    systemLayout.ElectricalSystemSwitchboardStartIsFitted.Value ||
                    systemLayout.ElectricalSystemGensetStartIsFitted.Value ||
                    systemLayout.ElectricalSystemStopIsFitted.Value;

                // ... but require control to actually be fitted in the Vessel Controller ...
                var vesselPropulsionType = systemLayout.PropulsionType.Value;
                bool remoteElectricalSystemControllerIsFitted = ( vesselPropulsionType == VesselPropulsionType.Electric ) ||
                                                                ( vesselPropulsionType == VesselPropulsionType.SeriesHybrid ) ||
                                                                ( vesselPropulsionType == VesselPropulsionType.ParallelHybrid );

                 // ... and the Electrical System Interface type to be one that supports it (currently only Danfoss) ...
                var interfaceElectricalSystemControlIsFitted = systemLayout.ElectricalSystemInterfaces
                    .Select( i => i.InterfaceType.Value )
                    .Any( t => ( t == ElectricalSystemInterfaceType.DanfossEditronControlSystem ) ||
                               ( t == ElectricalSystemInterfaceType.HJECS                       ) );

                // NOTE: This check is not 100% thorough, these features may or may not be implemented in different Package versions,
                // and require the fitment of certain registers, etc. That level of detail is a bit much, so this is just a broad check
                // to catch the most obvious violations.

                // So we must either not need any of these features, or we must have support for it fitted.
                // The inverse is not true: It is OK to have support for these features, but not fit them in the HMI.
                return !anyElectricalSystemControlFeaturesAreFitted || ( remoteElectricalSystemControllerIsFitted && interfaceElectricalSystemControlIsFitted );
            }
        }

        [XmlIgnore]
        public List<ErrorMessage> ValidationErrorMessages { get; private set; }

        [XmlIgnore()]
        public bool IsValid
        {
            get
            {
                this.ValidationErrorMessages.Clear();

                if ( this.SystemLayout?.SystemOptions == null )
                {
                    this.ValidationErrorMessages.Add( new ErrorMessage( "LayoutMap", "SystemLayout does not contain any SystemOptions" ) );
                }

                if ( ( this.SystemLayout.Areas == null ) ||
                     ( !this.SystemLayout.Areas.Any() ) )
                {
                    this.ValidationErrorMessages.Add( new ErrorMessage( "LayoutMap", "SystemLayout does not contain any Areas" ) );
                }

                if ( ( this.SystemLayout.PropulsionLines == null ) ||
                     ( !this.SystemLayout.PropulsionLines.Any() ) )
                {
                    this.ValidationErrorMessages.Add( new ErrorMessage( "LayoutMap", "SystemLayout does not contain any PropulsionLines" ) );
                }

                if ( (this.DesignedSystem.HasDuplicateDesignReferences ) )
                {
                    this.ValidationErrorMessages.Add( new ErrorMessage( "LayoutMap", "DesignedSystem contains duplicate references" ) );
                }

                if ( !StaticDataAccess.Interface.HasExplicitExternalOperatingPositions( this.SystemLayout.SystemOptions.TargetPackageVersion ) )
                {
                    // PackageVersions that don't support ExplicitExternalOperatingPositions are required to have Layouts where any
                    // ExternalControlStation is always the _last_ one for an area.
                    foreach ( var area in this.SystemLayout.Areas )
                    {
                        if ( area.ControlStations.SkipWhile( s => !s.HasExternalOperatingPosition )
                                                 .Skip( 1 )
                                                 .Any() )
                        {
                            this.ValidationErrorMessages.Add( new ErrorMessage( "LayoutMap", $"Invalid Area {area.Index} - Package {this.SystemLayout.SystemOptions.TargetPackageVersion} LayoutMaps require external ControlStations to be last" ) );
                        }
                    }

                    // Also, PackageVersions that don't support ExplicitExternalOperatingPositions are required to have Layouts where any
                    // ExternalControlOperationPosition is always the _last_ one for a ControlStation.
                    foreach ( var station in this.SystemLayout.Areas.SelectMany( a => a.ControlStations ) )
                    {
                        if ( station.OperatingPositions.SkipWhile( p => !p.HasExternalControlSet )
                                                       .Skip( 1 )
                                                       .Any() )
                        {
                            this.ValidationErrorMessages.Add( new ErrorMessage( "LayoutMap", $"Invalid Station {station.Name.Value} - Package {this.SystemLayout.SystemOptions.TargetPackageVersion} LayoutMaps require external OperatingPositions to be last" ) );
                        }
                    }
                }


                if ( this.SystemLayout.PropulsionLines != null )
                {
                    foreach ( var pline in this.SystemLayout.PropulsionLines )
                    {
                        var jetInterface = pline.JetInterface;
                        bool reverseAxisIsValid = DataHelpers.AllSame( pline.JetRole.Value.RoleHasReverse(),
                                                                       jetInterface.ReverseDuctIsFitted.Value,
                                                                       jetInterface.ReverseDuctInterface?.ProviderReference?.Item != null );
                        bool steeringAxisIsValid = DataHelpers.AllSame( pline.JetRole.Value.RoleHasSteering(),
                                                                        jetInterface.SteeringNozzleIsFitted.Value,
                                                                        jetInterface.SteeringNozzleInterface?.ProviderReference?.Item != null );
                        if ( !reverseAxisIsValid )
                        {
                            this.ValidationErrorMessages.Add( new ErrorMessage( "LayoutMap",
                                $"Invalid reverse configuration for {pline.Location}, ensure JetRole, ReverseDuctIsFitted and ReverseDuctInterface are consistent" ) );
                        }
                        if ( !steeringAxisIsValid )
                        {
                            this.ValidationErrorMessages.Add( new ErrorMessage( "LayoutMap",
                                $"Invalid steering configuration for {pline.Location}, ensure JetRole, SteeringNozzleIsFitted and SteeringNozzleInterface are consistent" ) );
                        }
                    }
                }

                // PENDING - add more checks here

                return ( this.ValidationErrorMessages.Count == 0 );
            }
        }

        [XmlIgnore]
        public List<LayoutApproval> LayoutApprovals { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private Collection<OperatingPosition> Area0OperatingPositions
        {
            get
            {
                var area0OperatingPositions = new Collection<OperatingPosition>();

                if ( this.SystemLayout.Areas.Count > 0 )
                {
                    Area area0 = this.SystemLayout.Areas.ElementAt( 0 );

                    if ( area0.ControlStations.Count > 0 )
                    {
                        ControlStation controlStation0 = area0.ControlStations.ElementAt( 0 );

                        if ( controlStation0 != null )
                        {
                            area0OperatingPositions = controlStation0.OperatingPositions;
                        }
                    }
                }

                return area0OperatingPositions;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public bool GearboxIsOk()
        {
            var plines = this.SystemLayout.PropulsionLines;

            // Electric and SeriesHybrid vessels may not have physical gearboxes, but DO require shaft engagement HMI
            // controls. The shaft engagement HMI is provided via SDU gearbox buttons, or via shared BIU gearbox buttons
            int shaftEngagementInputCount = this.SystemLayout.ShaftEngagementControlIsAlwaysFitted ? plines.Count()
                                                                                                   : plines.Count( p => p.GearboxIsFitted.Value );

            var stations = this.SystemLayout
                               .Areas
                               .SelectMany( area => area.ControlStations );
            var positions = stations.SelectMany( controlStation => controlStation.OperatingPositions );

            var sharedGearboxValues = plines.Select( p => p.GearboxInputsAreShared.Value );
            bool consistentInputsShared = sharedGearboxValues.AllSame();
            bool gearboxInputsAreShared = sharedGearboxValues.FirstOrDefault();

            bool positionsHaveGearboxControl = positions.All( op => ( op.GearboxInputs.Select( g => g.PropulsionLine ).Distinct().Count() >= shaftEngagementInputCount ) );

            // There is at least ONE Station with backup gearbox inputs configured for ALL gearboxes, and
            // either ALL Stations have the right number of BIUs or have none at all ('cos they're External Control Stations ONLY)
            bool backupConfigurationIsValid = stations.All( s => ( s.BackupControlSets.Count == 0 ) ||
                                                                 ( s.BackupControlSets.Count == shaftEngagementInputCount ) ) &&
                                              stations.Any( s => ( s.BackupControlSets.Count == shaftEngagementInputCount ) );

            // Each P-line gearbox config should be consistent
            // (i.e. if GearboxIsFitted, there should be an Interface ... and if not fitted,
            //       there shouldn't be an interface)
            bool consistentInterfaces = plines.All( p => ( p.GearboxIsFitted.Value == ( p.GearboxInterface != null ) ) );

            bool gearboxIsOk = consistentInputsShared &&
                               consistentInterfaces &&
                               // Each operating position requires gearbox control -> either the op GearboxInputs
                               // (bound to the primary SDU and/or external control via XCIU) provide it (positionsHaveGearboxControl),
                               // or when gearboxInputsAreShared the (parent) control station provides it via shared backup
                               // gearbox inputs (backupConfigurationIsValid) *IF* the station actually has backup at all...
                               // i.e. when:
                               //  - !gearboxInputsAreShared (not shared) we require positionsHaveGearboxControl
                               //      (backupConfigurationIsValid is optional - well, at least for Express systems :-)
                               //  - gearboxInputsAreShared we require backupConfigurationIsValid,
                               //      (positionsHaveGearboxControl becomes optional)
                               ( ( !gearboxInputsAreShared && positionsHaveGearboxControl ) ||
                                 ( gearboxInputsAreShared && backupConfigurationIsValid )              ) &&
                               // From an HMI point-of-view, either all p-lines or no p-lines have gearboxes - we don't
                               // currently support a mix
                               ( ( shaftEngagementInputCount == 0 ) ||
                                 ( shaftEngagementInputCount == this.SystemLayout.PropulsionLines.Count ) );

            return gearboxIsOk;
        }

        public void LinkLayoutToDesign()
        {
            this.DesignedSystem.PopulateReferences();
            this.DesignedSystem.UpdateEightWayCableIdentifiers();

            this.SystemLayout.LinkToDesignedSystem( this.DesignedSystem );
        }

        public void SwitchToCombinedControl( PropulsionLineConfiguration propulsionLineConfiguration,
                                             bool gearboxIsFitted,
                                             JetModel jetModel )
        {
            this.UpdatePropulsionLines( propulsionLineConfiguration, gearboxIsFitted, false, DPICount.None, true, jetModel, null );

            this.SetupCCUCrossBuses( false );

            this.LinkRemoteDemandControllersToCCUs( propulsionLineConfiguration );

            // Remove the Remote Network Extenders
            this.SystemLayout.RemoteNetworkExtenders.Clear();

            // Remove the Power cables.
            this.DesignedSystem.PowerCables.Clear();
        }

        public void SwitchToDistributedControl( PropulsionLineConfiguration propulsionLineConfiguration,
                                                bool gearboxIsFitted,
                                                bool localControlIsFitted,
                                                DPICount dpiCount,
                                                JetModel jetModel,
                                                JetInterfaceProviders jetInterfaceProviders )
        {
            // This RingBus propulsion-segment must be set up before adding P-lines.
            this.InitialiseRingBus();

            this.UpdatePropulsionLines( propulsionLineConfiguration, gearboxIsFitted, localControlIsFitted, dpiCount, false, jetModel, jetInterfaceProviders );

            this.SwitchToRingBusAndNTUCrossBuses();

            this.LinkRemoteDemandControllersToVCUs();
        }

        public void RefreshParameterBackupStore( bool useCombinedControl, SDU masterSDU )
        {
            this.SystemLayout.ParameterBackupStores.Clear();

            if ( useCombinedControl )
            {
                foreach ( var remoteDemandController in this.SystemLayout.RemoteDemandControllers )
                {

                    var providerCCU = this.DesignedSystem.CCUs.Where( ccu => ( ccu.ReferenceKey == remoteDemandController.ProviderReference.Key ) ).FirstOrDefault();
                    if ( providerCCU != null )
                    {
                        this.SystemLayout.ParameterBackupStores.Add(
                            new ParameterBackupStore
                            {
                                ProviderReference = remoteDemandController.ProviderReference,
                                // StarboardOuter gets node 1/B and all other locations get node 0/A.
                                //
                                // Note here Node Number is not used in CCUControl code. We generate
                                // the same node record for all CCUControl nodes in the same unit.
                                // The nodes need to sort themselves out which node is the backup store.
                                NodeNumber = (providerCCU.PropulsionLineLocation == PropulsionLineLocation.StarboardOuter
                                               ? (uint)CCUNodeNumber.ControlNodeB
                                               : (uint)CCUNodeNumber.ControlNodeA)

                            }
                        );
                    }
                }

                if ( ( this.SystemLayout.ParameterBackupStores.Count() < 2 ) && ( masterSDU != null ) )
                {
                    // Not enough store. Get extra.
                    this.SystemLayout.ParameterBackupStores.Add( new ParameterBackupStore
                    {
                        ProviderReference = new UnitReference( masterSDU ),
                        NodeNumber = (uint)SDUNodeNumber.Display
                    }
                    );
                }
            }
            else
            {
                foreach ( var remoteDemandController in this.SystemLayout.RemoteDemandControllers )
                {
                    this.SystemLayout.ParameterBackupStores.Add( new ParameterBackupStore
                    {
                        ProviderReference = remoteDemandController.ProviderReference,
                        NodeNumber = (uint)VCUNodeNumber.Control
                    }
                    );
                }
            }
        }

        public void Update( PropulsionLineConfiguration propulsionLineConfiguration,
                            bool gearboxIsFitted,
                            bool localControlIsFitted,
                            DPICount dpiCount,
                            bool useCombinedControl,
                            JetModel jetModel,
                            JetInterfaceProviders jetInterfaceProviders )
        {
            bool switchingToDistributedControl = ( !useCombinedControl && this.DesignedSystem.UsesCombinedControl );

            if ( !useCombinedControl )
            {
                // Ensure there are VCUs on the RingBus
                this.InitialiseRingBus();
            }

            this.UpdatePropulsionLines( propulsionLineConfiguration, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );

            if ( useCombinedControl )
            {
                // Using Combined Control so updating P-lines has created new CCUs
                // so need to create and populate the CCU cross-buses.
                this.SetupCCUCrossBuses( true );

                // Remote Demand Controllers are provided by the new CCUs
                this.LinkRemoteDemandControllersToCCUs( propulsionLineConfiguration );

                this.AssignTimeSourceOrders();

                // Need to refresh Parameter Backup Store here. Find the masterSDU so that the Parameter Backup Stores can be refreshed based
                // on the updated layout
                SDU masterSDU = this.DesignedSystem.CrossBuses.SelectMany( xBus => xBus.CrossSegment.SDUs )
                                                              .Where( sdu => sdu.TimeSourceOrder == (uint)TimeSourceOrder.Values.HighestLocal )
                                                              .FirstOrDefault();

                this.RefreshParameterBackupStore( true, masterSDU );
            }

            if ( switchingToDistributedControl )
            {
                // Switching to Distributed Control from Combined Control so
                // need to create and populate RingBus and NTU Cross-buses.
                // If we are already using Distributed Control there is no
                // need to setup the RingBus and NTU Cross-buses as they
                // are not disturbed by updating the P-lines.

                this.SwitchToRingBusAndNTUCrossBuses();

                // Remote Demand Controllers are now provided by VCUs
                this.LinkRemoteDemandControllersToVCUs();

                this.AssignTimeSourceOrders();

                // Need to refresh Parameter Backup Store here. Find the masterSDU so that the Parameter Backup Stores can be refreshed based
                // on the updated layout
                var masterSDU = this.DesignedSystem.CrossBuses.SelectMany( xBus => xBus.CrossSegment.SDUs )
                                                              .Where( sdu => sdu.TimeSourceOrder == (uint)TimeSourceOrder.Values.HighestLocal )
                                                              .FirstOrDefault();

                this.RefreshParameterBackupStore( false, masterSDU );
            }

            // Set Three Axis Controllers to the correct type
            {
                var availableThreeAxisTypes = ThreeAxisControlSet.AvailableTypes( propulsionLineConfiguration );
                foreach ( var area in this.SystemLayout.Areas )
                {
                    foreach ( var controlStation in area.ControlStations )
                    {
                        foreach ( var operatingPosition in controlStation.OperatingPositions )
                        {
                            foreach ( var threeAxisControlSet in operatingPosition.ThreeAxisControlSets )
                            {
                                if ( threeAxisControlSet.Form.Value == ControlSetForm.External )
                                {
                                    // All External 3-Axis Controllers are considered to be Manoeuvring Joysticks
                                    SetThreeAxisControlSet( threeAxisControlSet, ThreeAxisControlSetType.ManoeuvringJoystick );
                                }
                                else if ( !availableThreeAxisTypes.Contains( threeAxisControlSet.Type.Value ) )
                                {
                                    // The previously selected type is not available anymore!
                                    // Default to the first one from the available list.
                                    SetThreeAxisControlSet( threeAxisControlSet, availableThreeAxisTypes.FirstOrDefault() );
                                }
                                else
                                {
                                    // All good!
                                }
                            }
                        }
                    }
                }
            }
        }

        private void UpdatePropulsionLines( PropulsionLineConfiguration propulsionLineConfiguration,
                                            bool gearboxIsFitted,
                                            bool localControlIsFitted,
                                            DPICount dpiCount,
                                            bool useCombinedControl,
                                            JetModel jetModel,
                                            JetInterfaceProviders jetInterfaceProviders )
        {
            // Propulsion Configuration has changed clear propulsions-lines are rebuild them
            this.ClearPropulsionLines();
            this.AddPropulsionLines( propulsionLineConfiguration, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
        }

        public CrossBus AddCrossBus( bool signalUpdated = true )
        {
            CrossBus crossBus = null;

            if ( this.DesignedSystem.CrossBuses.Count < LayoutMapConstraints.MaxCrossBusCount )
            {
                // First create NTUs to attach the crossbus to
                //
                NTU designedNTU0 = this.DesignedSystem.AddUnit<NTU>();
                NTU designedNTU1 = this.DesignedSystem.AddUnit<NTU>();

                // Add a remote network extender to the SystemLayout for each new NTU
                var remoteNetworkExtender0 = new RemoteNetworkExtender();
                remoteNetworkExtender0.ProviderReference = new UnitReference( designedNTU0 );
                designedNTU0.LinkSystemFunction( remoteNetworkExtender0 );

                var remoteNetworkExtender1 = new RemoteNetworkExtender();
                remoteNetworkExtender1.ProviderReference = new UnitReference( designedNTU1 );
                designedNTU1.LinkSystemFunction( remoteNetworkExtender1 );

                this.SystemLayout.RemoteNetworkExtenders.Add( remoteNetworkExtender0 );
                this.SystemLayout.RemoteNetworkExtenders.Add( remoteNetworkExtender1 );

                // Add NTUs to the extension buses
                foreach ( VCU designedVCU in this.DesignedSystem.RingBus.VCUs )
                {
                    if ( designedVCU.ExtensionBus == null )
                    {
                        // There is no extension bus for the VCU and we need one for the
                        // NTU to attach the crossbus to, so add an extension bus to the VCU.
                        var newExtensionBus = this.DesignedSystem.AddExtensionBus( ( designedVCU.Instance == 0 ? NetworkIdentifier.Network0 : NetworkIdentifier.Network1 ) );
                        newExtensionBus.VCU = new UnitReference( designedVCU );
                        newExtensionBus.Cables.Add( new SixCoreCable() );

                        designedVCU.ExtensionBus = new BusReference( newExtensionBus );
                    }
                    else
                    {
                        // Add another cable to the bus to connect the new NTU
                        var existingExtensionBus = designedVCU.ExtensionBus.Item as ExtensionBus;
                        if ( existingExtensionBus != null )
                        {
                            existingExtensionBus.Cables.Add( new SixCoreCable() );
                        }
                    }

                    // Add an NTU to the extension bus to attach the crossbus to
                    var extensionBus = designedVCU.ExtensionBus.Item as ExtensionBus;

                    if ( extensionBus != null )
                    {
                        if ( designedVCU.Instance == 0 )
                        {
                            extensionBus.NTUs.Add( designedNTU0 );
                            designedNTU0.BusReference = new BusReference( extensionBus );
                        }
                        else if ( designedVCU.Instance == 1 )
                        {
                            extensionBus.NTUs.Add( designedNTU1 );
                            designedNTU1.BusReference = new BusReference( extensionBus );
                        }
                    }
                }

                // Add a crossbus between the NTUs
                crossBus = this.DesignedSystem.AddCrossBus();
                crossBus.NTUs.Add( new UnitReference( designedNTU0 ) );
                crossBus.NTUs.Add( new UnitReference( designedNTU1 ) );
                crossBus.Cables.Add( new EightCoreCable( DesignedSystem.CrossSegmentCableIdentifier ) );

                designedNTU0.CrossBus = new BusReference( crossBus );
                designedNTU1.CrossBus = new BusReference( crossBus );

                if ( signalUpdated )
                {
                    this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
                }
            }

            return crossBus;
        }

        public void AssignTimeSourceOrders()
        {
            // This is called when EVERYTHING is on its intended Bus - go through and assign Time Source Order to SDUs and ACUs
            SDU masterSDU = null;
            uint count = 0;
            foreach ( var designedSDU in this.DesignedSystem.RingBus.CrossSegment.SDUs )
            {
                designedSDU.TimeSourceOrder = (uint)TimeSourceOrder.Values.HighestLocal + count++;
                // Record the master SDU if we haven't already
                masterSDU ??= designedSDU;
            }
            foreach ( var crossBus in this.DesignedSystem.CrossBuses )
            {
                foreach ( var designedSDU in crossBus.CrossSegment.SDUs )
                {
                    designedSDU.TimeSourceOrder = (uint)TimeSourceOrder.Values.HighestLocal + count++;
                    // Record the master SDU if we haven't already
                    masterSDU ??= designedSDU;
                }
            }

            count = 0;
            foreach ( var designedACU in this.DesignedSystem.RingBus.CrossSegment.ACUs )
            {
                designedACU.TimeSourceOrder = (uint)TimeSourceOrder.Values.HighestGPS + count++;
            }
            foreach ( var crossBus in this.DesignedSystem.CrossBuses )
            {
                foreach ( var designedACU in crossBus.CrossSegment.ACUs )
                {
                    designedACU.TimeSourceOrder = (uint)TimeSourceOrder.Values.HighestGPS + count++;
                }
            }

            // Parameter Backup Store could be in the time master SDU.
            // Now we have assigned all time source order, refresh Parameter Backup Store.
            this.RefreshParameterBackupStore( this.DesignedSystem.UsesCombinedControl, masterSDU );
        }

        public void RemoveCrossBus( CrossBus crossBus, bool signalUpdated = true )
        {
            if ( crossBus?.CrossSegment.UnitCount == 0 )
            {
                // Remove CrossBus and NTUs
                foreach ( UnitReference referencedNTU in crossBus?.NTUs )
                {
                    var designedNTU = referencedNTU.Item as NTU;

                    this.DesignedSystem.RemoveUnitFromBus( designedNTU );

                    // Remove RemoteNetworkExtener provided by the NTU
                    this.SystemLayout.RemoteNetworkExtenders.Remove( designedNTU.RemoteNetworkExtender );
                }

                this.DesignedSystem.CrossBuses.Remove( crossBus );

                if ( signalUpdated )
                {
                    this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
                }
            }
        }

        public void MoveCrossSegmentUnitUp( Unit selectedUnit )
        {
            int newCrossBusInstance = -1;

            if ( selectedUnit.BusReference.Item is RingBus )
            {
                newCrossBusInstance = 0;
            }
            else if ( selectedUnit.BusReference.Item is CrossBus crossBus )
            {
                if ( crossBus.Instance < ( LayoutMapConstraints.MaxCrossBusCount - 1 ) )
                {
                    newCrossBusInstance = crossBus.Instance + 1;
                }
            }

            if ( newCrossBusInstance != -1 )
            {
                this.DesignedSystem.RemoveUnitFromBus( selectedUnit, false );

                this.DesignedSystem.AddUnitToCrossBus( selectedUnit, newCrossBusInstance );
            }

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

        public void MoveCrossSegmentUnitDown( Unit selectedUnit )
        {
            if ( selectedUnit.BusReference.Item is CrossBus crossBus )
            {
                if ( crossBus.Instance == 0 )
                {
                    this.DesignedSystem.RemoveUnitFromBus( selectedUnit, false );

                    this.DesignedSystem.AddUnitToRingBus( selectedUnit );
                }
                else
                {
                    this.DesignedSystem.RemoveUnitFromBus( selectedUnit, false );

                    this.DesignedSystem.AddUnitToCrossBus( selectedUnit, crossBus.Instance - 1 );
                }
            }

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

        public Area AddArea()
        {
            var area = new Area();
            area.Index = (uint)this.SystemLayout.Areas.Count;

            this.SystemLayout.Areas.Add( area );

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );

            return area;
        }

        public void RemoveEmptyAreas()
        {
            var areasToRemove = new Collection<Area>();

            // Determine set of empty areas
            foreach ( Area area in this.SystemLayout.Areas )
            {
                if ( area.IsEmpty )
                {
                    areasToRemove.Add( area );
                }
            }

            // Remove empty areas
            foreach ( Area area in areasToRemove )
            {
                this.SystemLayout.Areas.Remove( area );
            }

            // Re-index remaining areas
            uint areaIndex = 0;

            foreach ( Area area in this.SystemLayout.Areas )
            {
                // Update the AreaIndex in the OperatingPosition parameters corresponding to each Area
                area.Index = areaIndex++;

                foreach ( ControlStation controlStation in area.ControlStations )
                {
                    foreach ( OperatingPosition operatingPosition in controlStation.OperatingPositions )
                    {
                        // Make sure the Operating Position Parameters have the correct indexes
                        operatingPosition.Parameters.AreaIndex = area.Index;
                        operatingPosition.Parameters.ControlStationIndex = controlStation.Index;
                        operatingPosition.Parameters.OperatingPositionIndex = operatingPosition.Index;
                    }
                }

                foreach ( EngineeringStation engineeringStation in area.EngineeringStations )
                {
                    engineeringStation.Parameters.AreaIndex = area.Index;
                    engineeringStation.Parameters.EngineeringStationIndex = engineeringStation.Index;
                }
            }

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

        public ControlStation AddControlStation( uint areaIndex, bool isExternal = false )
        {
            // Add an area and a control station to the layout map. The first
            // units for the first control station will be on the Ring Bus for standard
            // layouts
            var controlStation = new ControlStation();
            controlStation.Index = 0;

            if ( this.DesignedSystem.UsesCombinedControl || isExternal )
            {
                // This layout uses combined control or is for external control so there is no Backup Control
            }
            else
            {
                // Add Backup Control Sets and corresponding BIUs for the new ControlStation
                // for each PropulsionLine
                foreach ( PropulsionLine propulsionLine in this.SystemLayout.PropulsionLines )
                {
                    if ( propulsionLine.PropulsionControllerProvider is PCU designedPCU )
                    {
                        this.AddBackupControlSet( controlStation, propulsionLine.Location, designedPCU.BackupBus.Item as BackupBus );
                    }
                }
            }

            // Create a new Area for each new Control Station
            var area = new Area();
            area.Index = areaIndex;
            area.ControlStations.Add( controlStation );

            controlStation.ParentArea = area;

            this.SystemLayout.Areas.Add( area );

            // The first Control Station added will have an Area with index 0.
            // The units for this control station will be initially added to either the RingBus
            // for a full AVX layout or the Cross0 for a combined control layout, so no need to create
            // a CrossBus for them.

            // If this is a full AVX layout and not the first control station then we will create
            // a new CrossBus to hold the units unless we have reached our CrossBus limit.
            if ( ( !this.DesignedSystem.UsesCombinedControl ) &&
                 ( areaIndex > 0 ) &&
                 ( this.DesignedSystem.CrossBuses.Count < LayoutMapConstraints.MaxCrossBusCount ) )
            {
                // Add a crossbus for the control station units
                this.AddCrossBus( false );
            }

            // If there is an external control interface present then add an extra station address for it
            if ( isExternal )
            {
                var externalControlInterface = this.SystemLayout.Parameters.ExternalInterfaceParameters.ExternalControlInterfaceParameters;
                externalControlInterface.StationAddressCollection.Add( new StationAddressParameters() );
                externalControlInterface.StationAddressCollection.Last().Index = (uint)externalControlInterface.StationAddressCollection.Count - 1;
            }

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );

            return controlStation;
        }

        public void RemoveControlStation( ControlStation controlStation )
        {
            IEnumerable<Bus> removalCandidateBusCollection = new Collection<Bus>();

            // Remove Autopilot Interface
            // Remove Support Interface

            // Remove External Control Interface Parameters
            var externalControlInterfaceParameters = this.SystemLayout.Parameters.ExternalInterfaceParameters.ExternalControlInterfaceParameters;
            if ( externalControlInterfaceParameters.StationAddressCollection.Count() > 0 )
            {
                externalControlInterfaceParameters.StationAddressCollection.RemoveAt( externalControlInterfaceParameters.StationAddressCollection.Count() - 1 );
            }

            // Remove Operating Positions
            var operatingPositionsToRemove = new Collection<OperatingPosition>();

            foreach ( OperatingPosition operatingPosition in controlStation.OperatingPositions )
            {
                operatingPositionsToRemove.Add( operatingPosition );
            }

            foreach ( OperatingPosition operatingPosition in operatingPositionsToRemove )
            {
                if ( operatingPosition.TargetedControlSets.Count > 0 )
                {
                    var targetedControlSet = operatingPosition.TargetedControlSets.First();

                    // Remove the External Control Interface providing the External Operating Position
                    var externalControlInterfaceToRemove = this.SystemLayout.ExternalControlInterfaces.Where( xci => xci.ProviderReference.Key == targetedControlSet.ProviderReference.Key ).FirstOrDefault();

                    this.SystemLayout.ExternalControlInterfaces.Remove( externalControlInterfaceToRemove );

                    // Reset the indexes of the remaining External Control Interfaces
                    uint i = 0;
                    foreach ( var xci in this.SystemLayout.ExternalControlInterfaces )
                    {
                        xci.Index = i++;
                    }
                }

                IEnumerable<Bus> removedUnitBusCollection = this.RemoveOperatingPosition( operatingPosition );

                removalCandidateBusCollection = removalCandidateBusCollection.Concat( removedUnitBusCollection );
            }

            // Remove Backup Control Sets
            var backupControlSetsToRemove = new Collection<BackupControlSet>();

            foreach ( BackupControlSet backupControlSet in controlStation.BackupControlSets )
            {
                backupControlSetsToRemove.Add( backupControlSet );
            }

            foreach ( BackupControlSet backupControlSet in backupControlSetsToRemove )
            {
                this.RemoveBackupControlSet( backupControlSet );
            }

            // Remove the ControlStation from the parent Area but keep the Area
            controlStation.ParentArea.ControlStations.Remove( controlStation );

            // Remove any empty Areas - this will re-index the remaining Areas
            this.RemoveEmptyAreas();

            // If the RingBus does not contain any OperatingPosition units then move any Area0
            // OperatingPosition units to the RingBus. We will always try to keep the RingBus
            // populated when manipulating control stations.

            int crossBusCount = this.DesignedSystem.CrossBuses.Count;
            int areaCount = this.SystemLayout.Areas.Count;
            if ( !this.DesignedSystem.UsesCombinedControl && ( this.DesignedSystem.RingBus.OperatingPositionUnitCount == 0 ) )
            {
                Collection<OperatingPosition> area0OperatingPositions = this.Area0OperatingPositions;

                foreach ( OperatingPosition operatingPosition in area0OperatingPositions )
                {
                    IEnumerable<Bus> movedUnitBusCollection = this.MoveOperatingPositionUnitsToRingBus( operatingPosition );

                    removalCandidateBusCollection = removalCandidateBusCollection.Concat( movedUnitBusCollection );
                }
            }

            // Look for extra empty CrossBuses - empty CrossBuses are expected on CombinedControl Systems
            if ( !this.DesignedSystem.UsesCombinedControl )
            {
                foreach ( var crossBus in this.DesignedSystem.CrossBuses )
                {
                    if ( ( crossBus.CrossSegment.UnitCount == 0 ) && ( crossBusCount >= areaCount ) )
                    {
                        removalCandidateBusCollection = removalCandidateBusCollection.Append( crossBus );
                    }
                }
            }

            // Remove any empty CrossBuses that previously contained a unit for the
            // operating position being removed. The Number of Cross buses should be
            // the number of areas minus 1,
            // Empty CrossBuses are expected on CombinedControl Systems
            if ( !this.DesignedSystem.UsesCombinedControl )
            {
                foreach ( Bus bus in removalCandidateBusCollection.Distinct() )
                {
                    if ( bus is CrossBus crossBus )
                    {
                        if ( ( crossBus.CrossSegment.UnitCount == 0 ) &&
                             ( areaCount <= crossBusCount ) )
                        {
                            this.RemoveCrossBus( crossBus, false );
                            crossBusCount--;
                        }
                    }
                }
            }

            // Re-index the remaining Control Stations
            uint controlStationIndex = 0;

            foreach ( ControlStation controlStationToUpdate in controlStation.ParentArea.ControlStations )
            {
                controlStationToUpdate.Index = controlStationIndex++;

                foreach ( OperatingPosition operatingPosition in controlStationToUpdate.OperatingPositions )
                {
                    // Make sure the Operating Position Parameters have the correct indexes
                    operatingPosition.Parameters.ControlStationIndex = controlStationToUpdate.Index;
                    operatingPosition.Parameters.OperatingPositionIndex = operatingPosition.Index;
                }
            }

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

        public void MoveTo( Area area, ControlStation controlStation )
        {
            controlStation.ParentArea.ControlStations.Remove( controlStation );

            // Re-index remaining ParentArea ControlStations
            uint controlStationIndex = 0;

            foreach ( ControlStation remainingControlStation in controlStation.ParentArea.ControlStations )
            {
                remainingControlStation.Index = controlStationIndex++;

                foreach ( OperatingPosition operatingPosition in remainingControlStation.OperatingPositions )
                {
                    // Make sure the Operating Position Parameters have the correct indexes
                    operatingPosition.Parameters.AreaIndex = controlStation.ParentArea.Index;
                    operatingPosition.Parameters.ControlStationIndex = remainingControlStation.Index;
                    operatingPosition.Parameters.OperatingPositionIndex = operatingPosition.Index;
                }
            }

            controlStation.ParentArea = area;
            controlStation.Index = (uint)area.ControlStations.Count;

            foreach ( OperatingPosition operatingPosition in controlStation.OperatingPositions )
            {
                // Make sure the Operating Position Parameters have the correct indexes
                operatingPosition.Parameters.AreaIndex = area.Index;
                operatingPosition.Parameters.ControlStationIndex = controlStation.Index;
                operatingPosition.Parameters.OperatingPositionIndex = operatingPosition.Index;
            }

            area.ControlStations.Add( controlStation );

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

        public void AddOperatingPosition( PropulsionLineConfiguration propulsionLineConfiguration,
                                          bool gearboxIsFitted,
                                          ControlStation controlStation,
                                          LeverType leverType,
                                          MixedLeverOrientation mixedLeverOrientation,
                                          bool headingAndSpeedIsFitted,
                                          OperatingPosition operatingPosition,
                                          Collection<UnitTemplate> unitTemplates )
        {
            // Set the operating position index
            operatingPosition.Index = (uint)controlStation.OperatingPositions.Count;

            controlStation.OperatingPositions.Add( operatingPosition );

            // Add units to Ring or CrossBus cross-segment
            Bus bus = null;
            CrossSegment crossSegment = null;

            if ( this.DesignedSystem.UsesCombinedControl &&
                 controlStation.HasExternalOperatingPosition )
            {
                // External stations are always added to the first CrossBus (to match the AVXexpress schemas)
                bus = this.DesignedSystem.CrossBuses.ElementAt( 0 );
                crossSegment = this.DesignedSystem.CrossBuses.ElementAt( 0 )?.CrossSegment;
            }
            else if ( ( controlStation.ParentArea.Index == 0 ) &&
                 ( !this.DesignedSystem.UsesCombinedControl ) )
            {
                // Add to RingBus
                bus = this.DesignedSystem.RingBus;
                crossSegment = this.DesignedSystem.RingBus.CrossSegment;
            }
            else
            {
                // Determine CrossBus to add units for this operating position to
                int crossBusCount = this.DesignedSystem.CrossBuses.Count;
                int controlStationAreaIndex = (int)controlStation.ParentArea.Index;

                int busIndex = 0;

                if ( controlStationAreaIndex >= crossBusCount )
                {
                    busIndex = crossBusCount - 1;
                }
                else
                {
                    busIndex = ( this.DesignedSystem.UsesCombinedControl ) ? controlStationAreaIndex : ( controlStationAreaIndex - 1 );
                }

                if ( busIndex < 0 )
                {
                    busIndex = 0;
                }

                if ( !this.DesignedSystem.CrossBuses.Any() )
                {
                    // There are no CrossBuses - add to RingBus
                    bus = this.DesignedSystem.RingBus;
                    crossSegment = this.DesignedSystem.RingBus.CrossSegment;
                }
                else
                {
                    bus = this.DesignedSystem.CrossBuses.ElementAt( busIndex );
                    crossSegment = this.DesignedSystem.CrossBuses.ElementAt( busIndex )?.CrossSegment;
                }
            }

            if ( ( bus != null ) &&
                 ( crossSegment != null ) )
            {
                foreach ( UnitTemplate unitTemplate in unitTemplates )
                {
                    Unit designedUnit = this.DesignedSystem.AddUnit( unitTemplate.UnitType, bus );

                    operatingPosition.UpdateOperatingPositionReferenceKey( designedUnit, unitTemplate.ReferenceNumber );

                    if ( ( unitTemplate.UnitType == HamJet.Types.AVX3Types.UnitType.SDU ) ||
                         ( unitTemplate.UnitType == Types.AVX3Types.UnitType.XCIU ) )
                    {
                        // A SDU or XCIU has been added so add gearbox inputs (if fitted)
                        if ( gearboxIsFitted )
                        {
                            operatingPosition.AddGearboxInputs( propulsionLineConfiguration, designedUnit );
                        }

                        if ( unitTemplate.UnitType == Types.AVX3Types.UnitType.SDU )
                        {
                            // A SDU has been added so add a Logger and a SupportInterface to the Layout
                            var logger = new SystemLogger();
                            logger.ProviderReference = new UnitReference( designedUnit );

                            this.SystemLayout.Loggers.Add( logger );

                            var supportInterface = new SupportInterface();
                            supportInterface.ProviderReference = new UnitReference( designedUnit );

                            controlStation.SupportInterfaces.Add( supportInterface );
                        }
                    }

                    if ( ( unitTemplate.UnitType == HamJet.Types.AVX3Types.UnitType.MBU ) ||
                         ( unitTemplate.UnitType == HamJet.Types.AVX3Types.UnitType.MJU ) ||
                         ( unitTemplate.UnitType == HamJet.Types.AVX3Types.UnitType.SMJU ) ||
                         ( unitTemplate.UnitType == HamJet.Types.AVX3Types.UnitType.HRIU ) ||
                         ( unitTemplate.UnitType == HamJet.Types.AVX3Types.UnitType.XCIU ) )
                    {
                        // A Three-Axis unit has been added so add Advanced Control inputs if JETAnchor is enabled
                        if ( this.SystemLayout.AdvancedControllers.Count > 0 )
                        {
                            if ( ( designedUnit is MBU ) ||
                                 ( designedUnit is MJU ) ||
                                 ( designedUnit is SMJU ) ||
                                 ( designedUnit is HRIU ) ||
                                 ( designedUnit is XCIU ) )
                            {
                                var designedUnitReference = new UnitReference( designedUnit );

                                if ( designedUnitReference != null )
                                {
                                    var advancedControlModeInputs = new AdvancedControlModeInputs();
                                    advancedControlModeInputs.SetActiveProviderUnitReference( designedUnitReference );
                                    operatingPosition.AdvancedControlModeInputsCollection.Add( advancedControlModeInputs );

                                    designedUnit.LinkSystemFunction( advancedControlModeInputs );
                                }

                                if ( ( designedUnit is XCIU ) &&
                                     headingAndSpeedIsFitted )
                                {
                                    // Heading and Speed functionality is fitted so we require the Operating Position
                                    // to have a Navigation Control Set - so add one.
                                    var navigationControlSet = new NavigationControlSet();
                                    navigationControlSet.ProviderReference = new UnitReference( designedUnit );
                                    navigationControlSet.Index = (uint)operatingPosition.NavigationControlSets.Count;

                                    operatingPosition.NavigationControlSets.Add( navigationControlSet );
                                }
                            }
                        }
                    }
                }
            }

            // Apply Mixed Lever Orientation if needed
            if ( leverType == HamJet.Models.Support.Vessels.LeverType.Mixed )
            {
                // By default Mixed Lever Operating Position Templates for single Jets have
                // an orientation of Throttle Left and for multiple Jets have an orientation
                // of Throttle Inner
                if ( ( mixedLeverOrientation == MixedLeverOrientation.ThrottleRight ) ||
                     ( mixedLeverOrientation == MixedLeverOrientation.ThrottleOuter ) )
                {
                    // Need to swap orientation of the template to match the selected orientation
                    foreach ( var standardControlSet in operatingPosition.StandardControlSets )
                    {
                        standardControlSet.SwapMixedInputOrientation();
                    }
                }
            }

            // Add Operating Position Parameters
            var operatingPositionParameters = new OperatingPositionParameters();
            operatingPositionParameters.AreaIndex = controlStation.ParentArea.Index;
            operatingPositionParameters.ControlStationIndex = controlStation.Index;
            operatingPositionParameters.OperatingPositionIndex = operatingPosition.Index;

            operatingPosition.Parameters = operatingPositionParameters;

            this.SystemLayout.Parameters.OperatingPositionParametersCollection.Add( operatingPositionParameters );

            foreach ( StandardControlSet standardControlSet in operatingPosition.StandardControlSets )
            {
                // Add Standard ControlSet Parameters
                var standardControlSetParameters = new StandardControlSetParameters();
                standardControlSetParameters.StandardControlSetIndex = standardControlSet.Index;

                standardControlSet.Parameters = standardControlSetParameters;

                operatingPosition.Parameters.StandardControlSetParametersCollection.Add( standardControlSetParameters );
            }
        }

        public IEnumerable<Bus> RemoveOperatingPosition( OperatingPosition operatingPosition )
        {
            var unitBusCollection = new Collection<Bus>();

            if ( operatingPosition.ParentControlStation != null )
            {
                operatingPosition.ParentControlStation.OperatingPositions.Remove( operatingPosition );

                // Remove the units and cables providing the operating position from the designed system

                var designedSDUs = operatingPosition.OperatorHMIs.Select( ( hmi ) => hmi.ProviderReference.Item )
                                                                 .OfType<SDU>();
                foreach ( var designedSDU in designedSDUs )
                {
                    if ( designedSDU != null )
                    {
                        // Record the bus that the SDU is on so that it can be returned
                        unitBusCollection.Add( designedSDU.BusReference.Item );

                        // Remove the operating position SDU
                        this.DesignedSystem.RemoveUnitFromBus( designedSDU );

                        // Remove the Logger provided by the SDU
                        this.RemoveLogger( designedSDU );

                        // Remove the Support Interface provided by the SDU
                        this.RemoveSupportInterface( designedSDU, operatingPosition.ParentControlStation );

                        // Set Autopilot to NotFitted if the SDU associated with the removed operating position was providing the
                        // Autopilot interface
                        if ( ( this.SystemLayout.AutopilotIsFitted.Value == true ) &&
                             ( this.SystemLayout.AutopilotInterface.ProviderReference.Key == designedSDU.ReferenceKey ) )
                        {
                            this.SystemLayout.AutopilotIsFitted.Value = false;
                            this.SystemLayout.AutopilotInterface = null;

                            operatingPosition.ParentControlStation.AutopilotIsAllowed.Value = false;
                        }
                    }
                }

                // Remove the operating position standard control-set units from the designed system
                foreach ( StandardControlSet standardControlSet in operatingPosition.StandardControlSets )
                {
                    // Reverse/Throttle Inputs
                    foreach ( TargetedInput input in standardControlSet.ThrottleInputs
                                                             .Concat( standardControlSet.ReverseInputs )
                                                             .Concat( standardControlSet.CombinedInputs ) )
                    {
                        var designedUnit = input.ProviderReference.Item;

                        if ( designedUnit.BusReference != null )
                        {
                            unitBusCollection.Add( designedUnit.BusReference.Item );
                        }

                        this.DesignedSystem.RemoveUnitFromBus( designedUnit );
                    }

                    // Steering Input
                    {
                        var designedSteeringInputUnit = standardControlSet.Helm.ProviderReference.Item;

                        if ( designedSteeringInputUnit.BusReference != null )
                        {
                            unitBusCollection.Add( designedSteeringInputUnit.BusReference.Item );
                        }

                        this.DesignedSystem.RemoveUnitFromBus( designedSteeringInputUnit );
                    }
                }

                // Remove the operating position three-axis control-set units from the designed system
                foreach ( ThreeAxisControlSet threeAxisControlSet in operatingPosition.ThreeAxisControlSets )
                {
                    var designedUnit = threeAxisControlSet.ProviderReference.Item;

                    if ( designedUnit.BusReference != null )
                    {
                        unitBusCollection.Add( designedUnit.BusReference.Item );
                    }
                    this.DesignedSystem.RemoveUnitFromBus( designedUnit );
                }

                // Note: The Targeted Control Set XCIU has already been removed as it is the
                // unit that also provides the ThreeAxisControlSet.

                this.UpdateAdvancedControlModeInputs();

                OperatingPositionParameters parametersToRemove = null;

                // Remove the parameters for the Operating Position
                foreach ( OperatingPositionParameters operatingPositionParameters in this.SystemLayout.Parameters.OperatingPositionParametersCollection )
                {
                    if ( ( operatingPosition.ParentControlStation.ParentArea.Index == operatingPositionParameters.AreaIndex ) &&
                         ( operatingPosition.ParentControlStation.Index == operatingPositionParameters.ControlStationIndex ) &&
                         ( operatingPosition.Index == operatingPositionParameters.OperatingPositionIndex ) )
                    {
                        parametersToRemove = operatingPositionParameters;
                    }
                }

                if ( parametersToRemove != null )
                {
                    this.SystemLayout.Parameters.OperatingPositionParametersCollection.Remove( parametersToRemove );
                }

                // Re-index the remaining Operating Positions
                uint operatingPositionIndex = 0;

                foreach ( OperatingPosition operatingPositionToUpdate in operatingPosition.ParentControlStation.OperatingPositions )
                {
                    operatingPositionToUpdate.Index = operatingPositionIndex++;

                    // Make sure the Operating Position Parameters have the same index as the Operating Position
                    operatingPositionToUpdate.Parameters.OperatingPositionIndex = operatingPositionToUpdate.Index;
                }

                this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
            }

            // Return the Bus associated with the SDU of the removed OperatingPosition
            return unitBusCollection.Distinct();
        }

        public void AddStandardControlSets( OperatingPosition operatingPosition,
                                            Collection<StandardControlSet> standardControlSets,
                                            Collection<UnitTemplate> unitTemplates,
                                            LeverType leverType,
                                            MixedLeverOrientation mixedLeverOrientation,
                                            Bus defaultOperatingPositionBus )
        {
            var addedStandardControlSets = new Collection<StandardControlSet>();

            uint controlSetIndex = (uint)operatingPosition.StandardControlSets.Count;

            foreach ( StandardControlSet standardControlSet in standardControlSets )
            {
                var standardControlSetCopy = standardControlSet.Copy() as StandardControlSet;
                standardControlSetCopy.Index = controlSetIndex++;

                operatingPosition.StandardControlSets.Add( standardControlSetCopy );

                addedStandardControlSets.Add( standardControlSetCopy );

                // Apply Mixed Lever Orientation if needed
                if ( leverType == LeverType.Mixed )
                {
                    // By default Mixed Lever Control Set Templates for single Jets have
                    // an orientation of Throttle Left and for multiple Jets have an orientation
                    // of Throttle Inner
                    if ( ( mixedLeverOrientation == MixedLeverOrientation.ThrottleRight ) ||
                         ( mixedLeverOrientation == MixedLeverOrientation.ThrottleOuter ) )
                    {
                        // Need to swap orientation of the template to match the selected orientation
                        standardControlSetCopy.SwapMixedInputOrientation();
                    }
                }

                // Apply Aft-facing if needed
                if ( operatingPosition.IsAftFacing.Value == true )
                {
                    // By default Control Set Templates are not Aft-facing so need
                    // to set them to be Aft-facing
                    standardControlSetCopy.SwapInputTargets();
                }

                // Add Standard ControlSet Parameters
                var standardControlSetParameters = new StandardControlSetParameters();
                standardControlSetParameters.StandardControlSetIndex = standardControlSetCopy.Index;

                standardControlSetCopy.Parameters = standardControlSetParameters;

                operatingPosition.Parameters.StandardControlSetParametersCollection.Add( standardControlSetParameters );
            }

            foreach ( UnitTemplate unitTemplate in unitTemplates )
            {
                // Add the unit - this will add it to the default Operating Position bus
                Unit designedUnit = this.DesignedSystem.AddUnit( unitTemplate.UnitType, defaultOperatingPositionBus );

                // Update the added StandardControl Sets with the reference number from the newly added unit.
                foreach ( StandardControlSet standardControlSet in addedStandardControlSets )
                {
                    standardControlSet.UpdateStandardControlSetReferenceKey( designedUnit, unitTemplate.ReferenceNumber );
                }
            }

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

        public ThreeAxisControlSet AddThreeAxisControlSet( OperatingPosition operatingPosition,
                                                           PropulsionLineConfiguration propulsionLineConfiguration,
                                                           Bus defaultOperatingPositionBus )
        {
            // By default a new Three-Axis ControlSet will be provided by an MBU
            var designedMBU = this.DesignedSystem.AddUnit<MBU>();
            var designedMBUReference = new UnitReference( designedMBU );

            // Add Three-Axis Control Set
            var threeAxisControlSet = new ThreeAxisControlSet();
            threeAxisControlSet.ProviderReference = designedMBUReference;
            threeAxisControlSet.Index = (uint)operatingPosition.ThreeAxisControlSets.Count;
            threeAxisControlSet.ParentOperatingPosition = operatingPosition;

            // Setup Gain Inputs as an MBU always provides Gain Inputs.
            threeAxisControlSet.GainInputsAreFitted.Value = true;
            threeAxisControlSet.GainInputs = new GainInputs();
            threeAxisControlSet.GainInputs.ProviderReference = designedMBUReference;
            threeAxisControlSet.GainInputs.ParentControlSet = threeAxisControlSet;

            // Setup Thrust Hold Input as an MBU always provides a Thrust Hold Input.
            threeAxisControlSet.ThrustHoldModeInputIsFitted.Value = true;
            threeAxisControlSet.ThrustHoldModeInput = new Input();
            threeAxisControlSet.ThrustHoldModeInput.ProviderReference = designedMBUReference;
            threeAxisControlSet.ThrustHoldModeInput.ParentOperatingPosition = operatingPosition;

            operatingPosition.ThreeAxisControlSets.Add( threeAxisControlSet );

            designedMBU.LinkSystemFunction( threeAxisControlSet );

            // If JetAnchor is enabled an MBU provides Advanced Control Inputs.
            if ( this.SystemLayout.AdvancedControllers.Count > 0 )
            {
                var advancedControlModeInputs = new AdvancedControlModeInputs();
                advancedControlModeInputs.SetActiveProviderUnitReference( designedMBUReference );

                operatingPosition.AdvancedControlModeInputsCollection.Add( advancedControlModeInputs );
                designedMBU.LinkSystemFunction( advancedControlModeInputs );
            }

            // Add MBU to the default operating position bus
            if ( defaultOperatingPositionBus is RingBus ringBus )
            {
                this.DesignedSystem.AddUnitToRingBus( designedMBU );
            }
            else if ( defaultOperatingPositionBus is CrossBus crossBus )
            {
                this.DesignedSystem.AddUnitToCrossBus( designedMBU, crossBus.Instance );
            }

            // For single jet system, we can have the SMJU only. So change it now!
            if ( ( propulsionLineConfiguration == PropulsionLineConfiguration.Single ) &&
                 ( threeAxisControlSet.Form.Value != ControlSetForm.External ) )
            {
                this.SetThreeAxisControlSet( threeAxisControlSet, ThreeAxisControlSetType.TwoAxisManoeuvringJoystick );
            }

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );

            return threeAxisControlSet;
        }

        public bool RemoveThreeAxisControlSet( ThreeAxisControlSet threeAxisControlSet )
        {
            if ( threeAxisControlSet == null )
            {
                return false;
            }

            threeAxisControlSet.ParentOperatingPosition.ThreeAxisControlSets.Remove( threeAxisControlSet );
            this.DesignedSystem.RemoveUnitFromBus( threeAxisControlSet.ProviderReference.Item );

            // Re-index the remaining ThreeAxis ControlSets
            uint threeAxisControlSetIndex = 0;
            foreach ( var threeAxisControlSetToUpdate in threeAxisControlSet.ParentOperatingPosition.ThreeAxisControlSets )
            {
                threeAxisControlSetToUpdate.Index = threeAxisControlSetIndex++;
            }

            this.UpdateAdvancedControlModeInputs();

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );

            return true;
        }

        public bool RemoveStandardControlSet( StandardControlSet standardControlSet )
        {
            if ( standardControlSet == null )
            {
                return false;
            }

            standardControlSet.ParentOperatingPosition.StandardControlSets.Remove( standardControlSet );

            // Reverse/Throttle Inputs
            foreach ( TargetedInput throttleInput in standardControlSet.ThrottleInputs
                                                        .Concat( standardControlSet.ReverseInputs )
                                                        .Concat( standardControlSet.CombinedInputs ) )
            {
                var designedUnit = throttleInput.ProviderReference.Item;

                this.DesignedSystem.RemoveUnitFromBus( designedUnit );
            }

            // Steering Input
            {
                var designedSteeringInputUnit = standardControlSet.Helm.ProviderReference.Item;

                this.DesignedSystem.RemoveUnitFromBus( designedSteeringInputUnit );
            }

            // Find the Operating Position parameters containing the parameters for the Standard Control Set being removed
            OperatingPositionParameters applicableOperatingPositionParameters = null;

            foreach ( OperatingPositionParameters operatingPositionParameters in this.SystemLayout.Parameters.OperatingPositionParametersCollection )
            {
                if ( ( operatingPositionParameters.AreaIndex == standardControlSet.ParentOperatingPosition.ParentControlStation.ParentArea.Index ) &&
                     ( operatingPositionParameters.ControlStationIndex == standardControlSet.ParentOperatingPosition.ParentControlStation.Index ) &&
                     ( operatingPositionParameters.OperatingPositionIndex == standardControlSet.ParentOperatingPosition.Index ) )
                {
                    applicableOperatingPositionParameters = operatingPositionParameters;
                    break;
                }
            }

            // Remove the parameters for the Standard ControlSet
            if ( applicableOperatingPositionParameters != null )
            {
                StandardControlSetParameters parametersToRemove = null;

                foreach ( StandardControlSetParameters standardControlSetParameters in applicableOperatingPositionParameters.StandardControlSetParametersCollection )
                {
                    if ( standardControlSetParameters.StandardControlSetIndex == standardControlSet.Index )
                    {
                        parametersToRemove = standardControlSetParameters;
                        break;
                    }
                }

                if ( parametersToRemove != null )
                {
                    applicableOperatingPositionParameters.StandardControlSetParametersCollection.Remove( parametersToRemove );
                }
            }

            // Re-index the remaining Standard ControlSets
            uint standardControlSetIndex = 0;

            foreach ( StandardControlSet standardControlSetToUpdate in standardControlSet.ParentOperatingPosition.StandardControlSets )
            {
                standardControlSetToUpdate.Index = standardControlSetIndex++;

                // Make sure the Standard ControlSet Parameters have the same index as the Standard ControlSet
                standardControlSetToUpdate.Parameters.StandardControlSetIndex = standardControlSetToUpdate.Index;
            }

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );

            return true;
        }

        public void AddJetAnchorElements()
        {
            // Add ACU(s)
            var designedACU = this.DesignedSystem.AddUnit<ACU>();

            var designedACUReference = new UnitReference( designedACU );

            // Add AdvancedController
            var advancedController = new AdvancedController();
            advancedController.ProviderReference = designedACUReference;
            advancedController.Index = (uint)this.SystemLayout.AdvancedControllers.Count;

            this.SystemLayout.AdvancedControllers.Add( advancedController );

            // Add GPSInterface
            var gpsInterface = new GPSInterface();
            gpsInterface.ProviderReference = designedACUReference;
            gpsInterface.Index = (uint)this.SystemLayout.GPSInterfaces.Count;
            this.SystemLayout.GPSInterfaces.Add( gpsInterface );

            // Add GPS Antenna Parameters
            var gpsAntennaParameters = new GPSAntennaParameters();
            gpsAntennaParameters.GPSInterfaceIndex = gpsInterface.Index;
            this.SystemLayout.Parameters.VesselParameters.GPSAntennaParametersCollection.Add( gpsAntennaParameters );

            // Add AdvancedAHReference
            var advancedAHReference = new AdvancedAHReference();
            advancedAHReference.ProviderReference = designedACUReference;
            advancedAHReference.Index = (uint)this.SystemLayout.AdvancedAHReferences.Count;
            this.SystemLayout.AdvancedAHReferences.Add( advancedAHReference );

            // Add AdvancedAHReference Parameters
            var advancedAHReferenceParameters = new AHReferenceParameters();
            advancedAHReferenceParameters.Index = advancedAHReference.Index;
            this.SystemLayout.Parameters.VesselParameters.AdvancedControllerAHReferenceParametersCollection.Add( advancedAHReferenceParameters );

            designedACU.LinkSystemFunction( advancedController );
            designedACU.LinkSystemFunction( gpsInterface );
            designedACU.LinkSystemFunction( advancedAHReference );

            // Update/Add Advanced Control Mode Inputs
            this.UpdateAdvancedControlModeInputs();

            // Add Navigation Control Sets to any External Operating Positions
            this.AddNavigationControlSets();

            if ( this.DesignedSystem.UsesCombinedControl )
            {
                // Combined control layout - by default add the ACU to cross-bus 0
                if ( this.DesignedSystem.CrossBuses.Count > 0 )
                {
                    this.DesignedSystem.AddUnitToCrossBus( designedACU, 0 );
                }
            }
            else
            {
                // Full AVX layout - by default add the ACU to the RingBus
                this.DesignedSystem.AddUnitToRingBus( designedACU );
            }

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

        public void RemoveJetAnchorElements()
        {
            // Remove ACU(s) from the Designed System
            foreach ( AdvancedController advancedController in this.SystemLayout.AdvancedControllers )
            {
                var designedACU = advancedController.ProviderReference.Item as ACU;

                this.DesignedSystem.RemoveUnitFromBus( designedACU );
            }

            // Remove JetAnchor elements from the System Layout
            this.SystemLayout.AdvancedControllers.Clear();
            this.SystemLayout.GPSInterfaces.Clear();
            this.SystemLayout.AdvancedAHReferences.Clear();
            this.SystemLayout.AHReferences.Clear();

            // Updating Advanced Control Mode Inputs will remove them for us as long as we just cleared Advanced Controllers
            this.UpdateAdvancedControlModeInputs();

            // Remove Navigation Control Sets from any External Operating Positions
            this.RemoveNavigationControlSets();

            // Remove JetAnchor parameters from the System Parameters
            this.SystemLayout.Parameters.VesselParameters.AdvancedControllerAHReferenceParametersCollection.Clear();
            this.SystemLayout.Parameters.VesselParameters.RemoteControllerAHReferenceParametersCollection.Clear();
            this.SystemLayout.Parameters.VesselParameters.GPSAntennaParametersCollection.Clear();

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

        public ElectricalSystemInterface AddElectricalSystemInterface()
        {
            // Add ESIU
            var designedESIU = this.DesignedSystem.AddUnit<ESIU>();

            // Add Electrical System Interface
            var esInterface = new ElectricalSystemInterface();
            esInterface.ProviderReference = new UnitReference( designedESIU );

            this.SystemLayout.ElectricalSystemInterfaces.Add( esInterface );

            // By default add the ESIU to the RingBus
            this.DesignedSystem.AddUnitToRingBus( designedESIU );

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );

            return esInterface;
        }

        public void RemoveElectricalSystemInterface( ElectricalSystemInterface esInterface )
        {
            this.DesignedSystem.RemoveUnitFromBus( esInterface.ProviderReference.Item );
            this.SystemLayout.ElectricalSystemInterfaces.Remove( esInterface );

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

        public void AddVoyageDataRecorderInterface()
        {
            // Only add a VDRI if the LayoutMap does not already have one fitted
            if ( this.SystemLayout.VoyageDataRecorderIsFitted.Value == false )
            {
                // Add VDRIU
                var designedVDRIU = this.DesignedSystem.AddUnit<VDRIU>();

                var designedVDRIUReference = new UnitReference( designedVDRIU );

                // Add Voyage Data Recorder Interface
                var vdrInterface = new VoyageDataRecorderInterface();
                vdrInterface.ProviderReference = designedVDRIUReference;

                this.SystemLayout.VoyageDataRecorderIsFitted.Value = true;
                this.SystemLayout.VoyageDataRecorderInterface = vdrInterface;

                if ( this.DesignedSystem.UsesCombinedControl )
                {
                    // Combined control layout - by default add the ACU to cross-bus 0
                    if ( this.DesignedSystem.CrossBuses.Count > 0 )
                    {
                        this.DesignedSystem.AddUnitToCrossBus( designedVDRIU, 0 );
                    }
                }
                else
                {
                    // Full AVX layout - by default add the VDRIU to the RingBus
                    this.DesignedSystem.AddUnitToRingBus( designedVDRIU );
                }

                this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
            }
        }

        public void RemoveVoyageDataRecorderInterface()
        {
            // Only remove a VDRI if the LayoutMap has one fitted
            if ( this.SystemLayout.VoyageDataRecorderIsFitted.Value == true )
            {
                var designedVDRIU = this.SystemLayout.VoyageDataRecorderInterface.ProviderReference.Item as VDRIU;

                this.DesignedSystem.RemoveUnitFromBus( designedVDRIU );

                this.SystemLayout.VoyageDataRecorderIsFitted.Value = false;
                this.SystemLayout.VoyageDataRecorderInterface = null;

                this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
            }
        }

        public void AddExternalControlInterface( XCIU designedXCIU )
        {
            if ( designedXCIU != null )
            {
                var designedXCIUReference = new UnitReference( designedXCIU );

                var xci = new ExternalControlInterface();
                xci.ProviderReference = designedXCIUReference;
                xci.Index = (uint)this.SystemLayout.ExternalControlInterfaces.Count;

                this.SystemLayout.ExternalControlInterfaces.Add( xci );

                designedXCIU.LinkSystemFunction( xci );

                // Add the XCIU to a bus if it is not already connected to one
                if ( designedXCIU.BusReference == null )
                {
                    if ( this.DesignedSystem.UsesCombinedControl )
                    {
                        // Combined control layout - by default add the XCIU to cross-bus 0
                        if ( this.DesignedSystem.CrossBuses.Count > 0 )
                        {
                            this.DesignedSystem.AddUnitToCrossBus( designedXCIU, 0 );
                        }
                    }
                    else
                    {
                        // Full AVX layout - by default add the XCIU to the RingBus
                        this.DesignedSystem.AddUnitToRingBus( designedXCIU );
                    }
                }

                this.SystemLayout.Parameters.ControlParameters.AdvancedControlParameters.SendExtendedVesselDynamicsMessages.Value = true;
                for ( int i = 0; i < this.SystemLayout.PropulsionLines.Count(); i++ )
                {
                    this.SystemLayout.Parameters.ExternalInterfaceParameters.ExternalControlInterfaceParameters.PropulsionLineAddressCollection.Add( new PropulsionLineAddressParameters() );
                    this.SystemLayout.Parameters.ExternalInterfaceParameters.ExternalControlInterfaceParameters.PropulsionLineAddressCollection[i].Index = (uint)i;
                }

                for ( int i = 0; i < this.SystemLayout.Areas.Count(); i++ )
                {
                    this.SystemLayout.Parameters.ExternalInterfaceParameters.ExternalControlInterfaceParameters.StationAddressCollection.Add( new StationAddressParameters() );
                    this.SystemLayout.Parameters.ExternalInterfaceParameters.ExternalControlInterfaceParameters.StationAddressCollection[i].Index = (uint)i;
                }

                this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
            }
        }

        public void RemoveExternalControlInterfaces()
        {
            foreach ( var xci in this.SystemLayout.ExternalControlInterfaces )
            {
                var designedXCIU = xci.ProviderReference.Item as XCIU;

                this.DesignedSystem.RemoveUnitFromBus( designedXCIU );
            }

            this.SystemLayout.ExternalControlInterfaces.Clear();

            this.SystemLayout.Parameters.ControlParameters.AdvancedControlParameters.SendExtendedVesselDynamicsMessages.Value = false;
            this.SystemLayout.Parameters.ExternalInterfaceParameters.ExternalControlInterfaceParameters.PropulsionLineAddressCollection.Clear();
            this.SystemLayout.Parameters.ExternalInterfaceParameters.ExternalControlInterfaceParameters.StationAddressCollection.Clear();

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

        public void AddDataMonitoringLogger( bool nmea2000LoggingIsFitted )
        {
            // NOTE: At this stage only ONE DMIU per vessel, scope for more in the future.
            var designedDMIU = this.DesignedSystem.AddUnit<DMIU>();
            designedDMIU.NMEA2000IsFitted = nmea2000LoggingIsFitted;

            var designedDMIUReference = new UnitReference( designedDMIU );

            // Add Data Monitoring Interface
            var dmiuLogger = new SystemLogger();
            dmiuLogger.ProviderReference = designedDMIUReference;
            dmiuLogger.NMEA2000LoggingIsFitted = nmea2000LoggingIsFitted;

            this.SystemLayout.Loggers.Add( dmiuLogger );
            designedDMIU.LinkSystemFunction( dmiuLogger );

            if ( this.DesignedSystem.UsesCombinedControl )
            {
                // Combined control layout - by default add the DMIU to cross-bus 0
                if ( this.DesignedSystem.CrossBuses.Count > 0 )
                {
                    this.DesignedSystem.AddUnitToCrossBus( designedDMIU, 0 );
                }
            }
            else
            {
                // Full AVX layout - by default add the DMIU to the RingBus
                this.DesignedSystem.AddUnitToRingBus( designedDMIU );
            }

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );

        }

        public void RemoveDataMonitoringLogger()
        {
            // Check that we have any DMIUs in the system, we should if we are removing one
            if ( this.SystemLayout.Loggers.Any( logger => logger.ProviderReference.Item is DMIU ) )
            {
                // We expect only one DMIU in the system
                var designedDMIU = this.SystemLayout.Loggers.First( logger => logger.ProviderReference.Item is DMIU ).ProviderReference.Item as DMIU;

                this.DesignedSystem.RemoveUnitFromBus( designedDMIU );
                this.RemoveLogger( designedDMIU );

                this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
            }
        }

        public void AddIBSInterface( IBSType integratedBridgeSystem )
        {
            // Add XIU
            var designedXIU = this.DesignedSystem.AddUnit<XIU>();

            var designedXIUReference = new UnitReference( designedXIU );

            // Add Integrated Bridge System Interface
            var ibsInterface = new IntegratedBridgeSystemInterface();
            ibsInterface.ProviderReference = designedXIUReference;
            ibsInterface.Protocol.Value = ExternalProtocolType.HJXCP;

            this.SystemLayout.IBSIsFitted.Value = true;
            this.SystemLayout.IBSInterface = ibsInterface;

            if ( this.DesignedSystem.UsesCombinedControl )
            {
                // Combined control layout - by default add the XIU to cross-bus 0
                if ( this.DesignedSystem.CrossBuses.Count > 0 )
                {
                    this.DesignedSystem.AddUnitToCrossBus( designedXIU, 0 );
                }
            }
            else
            {
                // Full AVX layout - by default add the XIU to the RingBus
                this.DesignedSystem.AddUnitToRingBus( designedXIU );
            }

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

        public void RemoveIBSInterface()
        {
            if ( this.SystemLayout.IBSIsFitted.Value == true )
            {
                var designedXIU = this.SystemLayout.IBSInterface.ProviderReference.Item as XIU;

                this.DesignedSystem.RemoveUnitFromBus( designedXIU );

                this.SystemLayout.IBSIsFitted.Value = false;
                this.SystemLayout.IBSInterface = null;

                this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
            }
        }

        public void UpdateIBSInterface( IBSType integratedBridgeSystem )
        {
            if ( this.SystemLayout.IBSIsFitted.Value == true )
            {
                switch ( integratedBridgeSystem )
                {
                    case IBSType.SIMS:
                        this.SystemLayout.IBSInterface.Protocol.Value = ExternalProtocolType.HJXCP;
                        break;

                    case IBSType.Other:
                    case IBSType.None:
                    default:
                        this.SystemLayout.IBSInterface.Protocol.Value = ExternalProtocolType.Invalid;
                        break;
                }

                this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
            }
        }

        public void UpdateDynamicPositioningInterfaces( DPICount selectedDPICount )
        {
            uint dpiCountToApply = (uint)selectedDPICount;

            // Remove all dynamic positioning interfaces and units from each p-line
            foreach ( var propulsionLine in this.SystemLayout.PropulsionLines )
            {
                foreach ( var _ in propulsionLine.DynamicPositioningControlInterfaces )
                {
                    // Find our PCU and its PropulsionLineBus
                    if ( propulsionLine.PropulsionControllerProvider is PCU designedPCU )
                    {
                        if ( designedPCU.PropulsionLineBus != null )
                        {
                            var propulsionLineBus = designedPCU.PropulsionLineBus.Item as PropulsionLineBus;


                            if ( propulsionLineBus != null )
                            {
                                // Remove DPI cables if they exist
                                int currentDPIUCount = propulsionLineBus.DPIUs.Count();

                                for ( int i = 0; i < currentDPIUCount; i++ )
                                {
                                    propulsionLineBus.RemoveCable();
                                }

                                // Remove our DPIUs from the bus
                                propulsionLineBus.DPIUs.Clear();
                            }
                        }
                    }
                }

                propulsionLine.DynamicPositioningControlInterfaces.Clear();
            }

            if ( dpiCountToApply == 0 )
            {
                // We just cleared them - no need to add any
            }
            else
            // Rebuild DPIs and DPIUs
            {
                uint dpiCountLastIndex = ( dpiCountToApply - 1 );

                // for each p-line
                foreach ( var propulsionLine in this.SystemLayout.PropulsionLines )
                {
                    // for each required Dynamic Positioning Interface
                    for ( uint index = 0; index <= dpiCountLastIndex; index++ )
                    {
                        // Add DPIU
                        var designedDPIU = this.DesignedSystem.AddUnit<DPIU>();
                        designedDPIU.Index = index;
                        var designedDPIUReference = new UnitReference( designedDPIU );

                        // Get the PCU for the propulsion-line...
                        if ( propulsionLine.PropulsionControllerProvider is PCU designedPCU )
                        {
                            if ( designedPCU.PropulsionLineBus != null )
                            {
                                // ...and assign the same bus
                                designedDPIU.BusReference = designedPCU.PropulsionLineBus;
                                var propulsionLineBus = designedPCU.PropulsionLineBus.Item as PropulsionLineBus;
                                // Now we can add the completed DPIU to our p-line bus
                                propulsionLineBus.DPIUs.Add( designedDPIU );
                                // Add a cable for it
                                propulsionLineBus.Cables.Add( new EightCoreCable( DesignedSystem.PropulsionLineBusCableIdentifier ) );
                            }
                        }

                        // Create new Dynamic Positioning Interface and set provider reference and index
                        var newDPI = new DynamicPositioningControlInterface();
                        newDPI.ParentPropulsionLine = propulsionLine;
                        // Here's some I prepared earlier
                        newDPI.ProviderReference = designedDPIUReference;
                        newDPI.Index = index;
                        // Add the completed Dynamic Positioning Interface to our P-line
                        propulsionLine.DynamicPositioningControlInterfaces.Add( newDPI );
                    }
                }
            }

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

        public void SetThreeAxisControlSet( ThreeAxisControlSet threeAxisControlSet, ThreeAxisControlSetType threeAxisTypeToSet )
        {
            Bus unitBus = threeAxisControlSet?.ProviderReference?.Item.BusReference?.Item;

            if ( threeAxisControlSet?.Form.Value == ControlSetForm.External )
            {
                // Provider Reference should already be set to an XCIU - we're not changing it...
                threeAxisControlSet.Type.Value = threeAxisTypeToSet;
                // External 3-Axis does not provide Gain inputs or Thrust Hold Mode inputs.
                threeAxisControlSet.GainInputsAreFitted = new BooleanDataValue( false );
                threeAxisControlSet.ThrustHoldModeInputIsFitted = new BooleanDataValue( false );
                if ( threeAxisControlSet.GainInputs != null )
                {
                    threeAxisControlSet.GainInputs.ProviderReference = null;
                }
                if ( threeAxisControlSet.ThrustHoldModeInput != null )
                {
                    threeAxisControlSet.ThrustHoldModeInput.ProviderReference = null;
                }
            }
            else
            {
                if ( unitBus != null )
                {
                    // Remove the provider unit of the previous ThreeAxis control set type from the bus
                    this.DesignedSystem.RemoveUnitFromBus( threeAxisControlSet.ProviderReference.Item );

                    if ( threeAxisTypeToSet == ThreeAxisControlSetType.MouseBoat )
                    {
                        // Add MBU
                        var designedMBU = this.DesignedSystem.AddUnit<MBU>( unitBus );

                        var mbuProviderReference = new UnitReference( designedMBU );
                        threeAxisControlSet.ProviderReference = mbuProviderReference;

                        threeAxisControlSet.Type.Value = threeAxisTypeToSet;

                        // Setup Gain Inputs as an MBU always provides Gain Inputs.
                        threeAxisControlSet.GainInputsAreFitted = new BooleanDataValue( true );
                        threeAxisControlSet.GainInputs = new GainInputs();
                        threeAxisControlSet.GainInputs.ProviderReference = mbuProviderReference;
                        threeAxisControlSet.GainInputs.ParentControlSet = threeAxisControlSet;

                        // Setup Thrust Hold Input as an MBU always provides a Thrust Hold Input.
                        threeAxisControlSet.ThrustHoldModeInputIsFitted = new BooleanDataValue( true );
                        threeAxisControlSet.ThrustHoldModeInput = new Input();
                        threeAxisControlSet.ThrustHoldModeInput.ProviderReference = mbuProviderReference;
                        threeAxisControlSet.ThrustHoldModeInput.ParentOperatingPosition = threeAxisControlSet.ParentOperatingPosition;
                    }
                    else if ( threeAxisTypeToSet == ThreeAxisControlSetType.ManoeuvringJoystick )
                    {
                        // Add MJU
                        var designedMJU = this.DesignedSystem.AddUnit<MJU>( unitBus );

                        var mjuReference = new UnitReference( designedMJU );
                        threeAxisControlSet.ProviderReference = mjuReference;

                        threeAxisControlSet.Type.Value = threeAxisTypeToSet;
                        // MJU does not provide Gain inputs or Thrust Hold Mode inputs.
                        threeAxisControlSet.GainInputsAreFitted = new BooleanDataValue( false );
                        threeAxisControlSet.ThrustHoldModeInputIsFitted = new BooleanDataValue( false );
                        threeAxisControlSet.GainInputs.ProviderReference = null;
                        threeAxisControlSet.ThrustHoldModeInput.ProviderReference = null;
                    }
                    else if ( threeAxisTypeToSet == ThreeAxisControlSetType.TwoAxisManoeuvringJoystick )
                    {
                        // Add SMJU
                        var designedSMJU = this.DesignedSystem.AddUnit<SMJU>( unitBus );

                        threeAxisControlSet.ProviderReference = new UnitReference( designedSMJU );

                        threeAxisControlSet.Type.Value = threeAxisTypeToSet;
                        // SMJU does not provide Gain inputs or Thrust Hold Mode inputs.
                        threeAxisControlSet.GainInputsAreFitted = new BooleanDataValue( false );
                        threeAxisControlSet.ThrustHoldModeInputIsFitted = new BooleanDataValue( false );
                        threeAxisControlSet.GainInputs.ProviderReference = null;
                        threeAxisControlSet.ThrustHoldModeInput.ProviderReference = null;
                    }
                    else if ( threeAxisTypeToSet == ThreeAxisControlSetType.HandheldRemote )
                    {
                        // Add HRIU
                        var designedHRIU = this.DesignedSystem.AddUnit<HRIU>( unitBus );

                        UnitReference hriuReference = new UnitReference( designedHRIU );

                        threeAxisControlSet.ProviderReference = hriuReference;

                        threeAxisControlSet.Type.Value = threeAxisTypeToSet;
                        // HRIU does not provide Gain inputs or Thrust Hold Mode inputs.
                        threeAxisControlSet.GainInputsAreFitted = new BooleanDataValue( false );
                        threeAxisControlSet.ThrustHoldModeInputIsFitted = new BooleanDataValue( false );
                        threeAxisControlSet.GainInputs.ProviderReference = null;
                        threeAxisControlSet.ThrustHoldModeInput.ProviderReference = null;
                    }
                    else
                    {
                        // Unknown Type!
                    }
                }

                this.UpdateAdvancedControlModeInputs();

                if ( threeAxisControlSet.ProviderReference != null )
                {
                    threeAxisControlSet.ProviderReference.Item.LinkSystemFunction( threeAxisControlSet );
                }

                this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
            }
        }

        // Add AdvancedControlModeInputs for each ThreeAxisControlSet and set the provider as that unit
        public void UpdateAdvancedControlModeInputs()
        {
            foreach ( var area in this.SystemLayout.Areas )
            {
                foreach ( var controlStation in area.ControlStations )
                {
                    foreach ( var operatingPosition in controlStation.OperatingPositions )
                    {
                        // Clear current Advanced Control Mode Inputs first
                        operatingPosition.AdvancedControlModeInputsCollection.Clear();

                        // Only need to bother adding these if we actually have advanced controllers
                        if ( this.SystemLayout.AdvancedControllers.Count > 0 )
                        {
                            var xciuControlSetProvider = operatingPosition.ControlSetProviderReferences
                                                                           .Where( r => r.Key.ToLowerInvariant().Contains( "xciu" ) )
                                                                           .FirstOrDefault();

                            if ( xciuControlSetProvider != null )
                            {
                                // Add and link AdvancedControlModeInputs
                                var advancedControlModeInputs = new AdvancedControlModeInputs();
                                advancedControlModeInputs.SetActiveProviderUnitReference( xciuControlSetProvider );
                                operatingPosition.AdvancedControlModeInputsCollection.Add( advancedControlModeInputs );

                                if ( xciuControlSetProvider.Item != null )
                                {
                                    xciuControlSetProvider.Item.LinkSystemFunction( advancedControlModeInputs );
                                }
                            }

                            foreach ( var threeAxisControlSet in operatingPosition.ThreeAxisControlSets )
                            {
                                if ( threeAxisControlSet.ProviderReference.Item is ThreeAxisUnit )
                                {
                                    // Add and link AdvancedControlModeInputs
                                    var advancedControlModeInputs = new AdvancedControlModeInputs();
                                    advancedControlModeInputs.SetActiveProviderUnitReference( threeAxisControlSet.ProviderReference );
                                    operatingPosition.AdvancedControlModeInputsCollection.Add( advancedControlModeInputs );

                                    if ( threeAxisControlSet.ProviderReference.Item != null )
                                    {
                                        threeAxisControlSet.ProviderReference.Item.LinkSystemFunction( advancedControlModeInputs );
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        public void SetHelmType( Helm helm, HelmType helmTypeToSet )
        {
            // Check if new helm type is being set
            if ( ( helmTypeToSet == HelmType.Wheel ) ||
                 ( helmTypeToSet == HelmType.Joystick ) ||
                 ( helmTypeToSet == HelmType.Tiller ) ||
                 ( helmTypeToSet == HelmType.SteeringJoystick ) )
            {
                // PENDING:(WLF:-JEThink-:) This might be for an XCIU? For the Transfluid External Control Interface?
                // WhatTF do we do for that??? We certainly shouldn't go removing and adding Units...
                if ( helm?.ProviderReference?.Item is XCIU )
                {
                    helm.Type.Value = helmTypeToSet;
                }
                else
                {
                    Bus unitBus = helm?.ProviderReference?.Item.BusReference?.Item;

                    if ( unitBus != null )
                    {
                        // Save the bus position so it can be re-applied
                        int busPosition = helm.ProviderReference.Item.Position;

                        // Remove the provider unit of the previous helm type from the bus
                        this.DesignedSystem.RemoveUnitFromBus( helm.ProviderReference.Item );

                        if ( helmTypeToSet == HelmType.Wheel )
                        {
                            // Add HWU
                            var designedHWU = this.DesignedSystem.AddUnit<HWU>( unitBus, busPosition );

                            helm.ProviderReference = new UnitReference( designedHWU );

                            helm.Type.Value = helmTypeToSet;
                        }
                        else if ( helmTypeToSet == HelmType.Joystick )
                        {
                            // Add HJU
                            var designedHJU = this.DesignedSystem.AddUnit<HJU>( unitBus, busPosition );

                            helm.ProviderReference = new UnitReference( designedHJU );

                            helm.Type.Value = helmTypeToSet;
                        }
                        else if ( helmTypeToSet == HelmType.Tiller )
                        {
                            // Add HTU
                            var designedHTU = this.DesignedSystem.AddUnit<HTU>( unitBus, busPosition );

                            helm.ProviderReference = new UnitReference( designedHTU );

                            helm.Type.Value = helmTypeToSet;
                        }
                        else if ( helmTypeToSet == HelmType.SteeringJoystick )
                        {
                            // Add SJU
                            var designedSJU = this.DesignedSystem.AddUnit<SJU>( unitBus, busPosition );

                            helm.ProviderReference = new UnitReference( designedSJU );

                            helm.Type.Value = helmTypeToSet;
                        }
                        else
                        {
                            // Can't happen - we checked above...
                        }
                    }
                }
                if ( helm?.ProviderReference != null )
                {
                    helm.ProviderReference.Item.LinkSystemFunction( helm );
                }
            }
        }

        // Note that the PropulsionLineConfiguration may be set before the new PropulsionLineConfiguration has been applied to the LayoutMap -
        // so we're purposely avoiding using the PropulsionLineCollection Count here
        public void UpdateLeverType( LeverType updatedLeverType,
                                     PropulsionLineConfiguration propulsionLineConfiguration,
                                     uint areaIndex,
                                     uint controlStationIndex,
                                     bool updateAllLevers )
        {
            foreach ( Area area in this.SystemLayout.Areas )
            {
                // Apply Lever type to only this Area->ControlStation if we have full permissions, otherwise force same lever type for the whole layout
                if ( !ProjectDesignerPermissions.FullLayoutEditingIsAllowed || ( area.Index == areaIndex ) || updateAllLevers )
                {
                    foreach ( ControlStation controlStation in area.ControlStations )
                    {
                        // Apply Lever type to only this Area->ControlStation if we have full permission, otherwise force same lever type for the whole layout
                        if ( !ProjectDesignerPermissions.FullLayoutEditingIsAllowed || ( controlStation.Index == controlStationIndex ) || updateAllLevers )
                        {
                            foreach ( OperatingPosition operatingPosition in controlStation.OperatingPositions )
                            {
                                // We need to keep track of what has already been replaced at this Operating Position so we don't double up on shared levers
                                var replacedDLUs = new Collection<DLU>();

                                // Keep track of the replaced DLUs so that they can be reused in control sets that share them.
                                var leftDLUThatReplacedReferenceDLU = new Dictionary<DLU, DLU>();
                                var rightDLUThatReplacedReferenceDLU = new Dictionary<DLU, DLU>();
                                var combinedDLUThatReplacedReferenceDLU = new Dictionary<DLU, DLU>();

                                foreach ( StandardControlSet standardControlSet in operatingPosition.StandardControlSets )
                                {
                                    if ( ( standardControlSet.CombinedInputs.Count > 0 ) &&
                                         ( updatedLeverType != LeverType.Combined ) )
                                    {
                                        // Combined -> Separate or Mixed

                                        // Find the DLU that provides the Combined inputs.
                                        DLU combinedDLUToReplace = this.FindCombinedDLUToReplace( standardControlSet, replacedDLUs, out DLU combinedDLU );

                                        // Remove the existing Combined inputs
                                        standardControlSet.CombinedInputs.Clear();

                                        if ( combinedDLUToReplace == null )
                                        {
                                            // The DLU providing the Combined inputs for this standard control set
                                            // must have been shared and already replaced. Add the throttle and reverse
                                            // inputs of the DLUs that replaced the reference combined DLU, to the control set
                                            this.AddSharedThrottleAndReverseInputs( standardControlSet,
                                                                                    leftDLUThatReplacedReferenceDLU,
                                                                                    rightDLUThatReplacedReferenceDLU,
                                                                                    updatedLeverType,
                                                                                    combinedDLU,
                                                                                    propulsionLineConfiguration );
                                        }
                                        else
                                        {
                                            // The DLU providing the Combined inputs for this standard control set
                                            // was NOT already replaced.

                                            // Find the bus that contains the existing combined DLU
                                            Bus bus = combinedDLU?.BusReference?.Item;

                                            // Remove the DLU that provides the combined inputs and record
                                            // it as replaced.
                                            this.DesignedSystem.RemoveUnitFromBus( combinedDLUToReplace );
                                            replacedDLUs.Add( combinedDLUToReplace );

                                            InputTarget leftInputTarget = InputTarget.Port;
                                            InputTarget rightInputTarget = InputTarget.Starboard;

                                            if ( operatingPosition.IsAftFacing.Value == true )
                                            {
                                                leftInputTarget = InputTarget.Starboard;
                                                rightInputTarget = InputTarget.Port;
                                            }

                                            // Add new Throttle and Reverse inputs to replace the Combined inputs
                                            if ( updatedLeverType == LeverType.Separate )
                                            {
                                                leftDLUThatReplacedReferenceDLU[combinedDLU] = this.AddSeparateDLU( ControlSurface.Throttle,
                                                                                                                    leftInputTarget, rightInputTarget,
                                                                                                                    standardControlSet.ThrottleInputs,
                                                                                                                    bus );
                                                rightDLUThatReplacedReferenceDLU[combinedDLU] = this.AddSeparateDLU( ControlSurface.Reverse,
                                                                                                                        leftInputTarget, rightInputTarget,
                                                                                                                        standardControlSet.ReverseInputs,
                                                                                                                        bus );
                                            }
                                            else if ( updatedLeverType == LeverType.Mixed )
                                            {
                                                // Add new mixed Throttle and Reverse inputs to replace the Combined inputs
                                                if ( propulsionLineConfiguration == PropulsionLineConfiguration.Single )
                                                {
                                                    // By default - Mixed Lever Orientation is Throttle Left
                                                    leftDLUThatReplacedReferenceDLU[combinedDLU] = this.AddMixedDLU( ControlSurface.Throttle, ControlSurface.Reverse,
                                                                                                                        InputTarget.Centre,
                                                                                                                        standardControlSet.ThrottleInputs, standardControlSet.ReverseInputs,
                                                                                                                        bus );
                                                }
                                                else
                                                {
                                                    // By default - Mixed Lever Orientation is Throttle Inner
                                                    leftDLUThatReplacedReferenceDLU[combinedDLU] = this.AddMixedDLU( ControlSurface.Reverse, ControlSurface.Throttle,
                                                                                                                        leftInputTarget,
                                                                                                                        standardControlSet.ReverseInputs, standardControlSet.ThrottleInputs,
                                                                                                                        bus );
                                                    rightDLUThatReplacedReferenceDLU[combinedDLU] = this.AddMixedDLU( ControlSurface.Throttle, ControlSurface.Reverse,
                                                                                                                        rightInputTarget,
                                                                                                                        standardControlSet.ThrottleInputs, standardControlSet.ReverseInputs,
                                                                                                                        bus );
                                                }
                                            }
                                        }
                                    }
                                    else
                                    {
                                        if ( ( updatedLeverType == LeverType.Combined ) &&
                                             ( !standardControlSet.CombinedInputs.Any() ) )
                                        {
                                            // Either Mixed or Separate -> Combined

                                            // Find the DLUs that provide the Throttle and Reverse inputs, and specifically one of the
                                            // reverse DLUs as a reference.
                                            Collection<DLU> throttleAndReverseDLUsToReplace = this.FindThrottleAndReverseDLUsToReplace( standardControlSet, replacedDLUs, out DLU reverseDLU );

                                            // Remove the existing Throttle and Reverse inputs
                                            standardControlSet.ThrottleInputs.Clear();
                                            standardControlSet.ReverseInputs.Clear();

                                            if ( throttleAndReverseDLUsToReplace.Count() == 0 )
                                            {
                                                // The DLUs providing the Throttle and Reverse inputs for this standard control set
                                                // must have been shared and already replaced. Add the combined inputs of the DLU
                                                // that replaced the reference reverse DLU, to the control set.
                                                standardControlSet.CombinedInputs.Add( combinedDLUThatReplacedReferenceDLU[reverseDLU].Input0 );
                                                standardControlSet.CombinedInputs.Add( combinedDLUThatReplacedReferenceDLU[reverseDLU].Input1 );
                                            }
                                            else
                                            {
                                                // The DLUs providing the Throttle and Reverse inputs for this standard control set
                                                // were NOT already replaced.

                                                // Find a bus that contains one of the existing reference reverse DLUs
                                                Bus bus = reverseDLU?.BusReference?.Item;

                                                // Remove the DLUs that provided throttle and reverse inputs and record
                                                // them as replaced.
                                                foreach ( DLU designedDLU in throttleAndReverseDLUsToReplace )
                                                {
                                                    this.DesignedSystem.RemoveUnitFromBus( designedDLU );
                                                    replacedDLUs.Add( designedDLU );
                                                }

                                                InputTarget leftInputTarget = InputTarget.Port;
                                                InputTarget rightInputTarget = InputTarget.Starboard;

                                                if ( operatingPosition.IsAftFacing.Value == true )
                                                {
                                                    leftInputTarget = InputTarget.Starboard;
                                                    rightInputTarget = InputTarget.Port;
                                                }

                                                // Add new Combined inputs to replace the Throttle and Reverse inputs.
                                                combinedDLUThatReplacedReferenceDLU[reverseDLU] = this.AddCombinedDLU( leftInputTarget, rightInputTarget,
                                                                                                                        standardControlSet.CombinedInputs,
                                                                                                                        bus );
                                            }
                                        }
                                        else if ( updatedLeverType != LeverType.Combined )
                                        {
                                            // Mixed -> Separate or Separate -> Mixed

                                            // Find the DLUs that provide the Throttle and Reverse inputs, and specifically one of the
                                            // reverse DLUs as a reference.
                                            Collection<DLU> throttleAndReverseDLUsToReplace = this.FindThrottleAndReverseDLUsToReplace( standardControlSet, replacedDLUs, out DLU reverseDLU );

                                            // Remove the existing Throttle and Reverse inputs
                                            standardControlSet.ThrottleInputs.Clear();
                                            standardControlSet.ReverseInputs.Clear();

                                            if ( throttleAndReverseDLUsToReplace.Count() == 0 )
                                            {
                                                // The DLUs providing the Throttle and Reverse inputs for this standard control set
                                                // must have been shared and already replaced. Add the Throttle and Reverse inputs
                                                // of the left and right DLU that replaced the reference reverse DLU, to the control set.
                                                this.AddSharedThrottleAndReverseInputs( standardControlSet,
                                                                                        leftDLUThatReplacedReferenceDLU,
                                                                                        rightDLUThatReplacedReferenceDLU,
                                                                                        updatedLeverType,
                                                                                        reverseDLU,
                                                                                        propulsionLineConfiguration );
                                            }
                                            else
                                            {
                                                // The DLUs providing the Throttle and Reverse inputs for this standard control set
                                                // were NOT already replaced.

                                                // Find a bus that contains one of the existing reference reverse DLUs
                                                Bus bus = reverseDLU?.BusReference?.Item;

                                                // Remove the DLUs that provided throttle and reverse inputs and record
                                                // them as replaced.
                                                foreach ( DLU designedDLU in throttleAndReverseDLUsToReplace )
                                                {
                                                    this.DesignedSystem.RemoveUnitFromBus( designedDLU );
                                                    replacedDLUs.Add( designedDLU );
                                                }

                                                InputTarget leftInputTarget = InputTarget.Port;
                                                InputTarget rightInputTarget = InputTarget.Starboard;

                                                if ( operatingPosition.IsAftFacing.Value == true )
                                                {
                                                    leftInputTarget = InputTarget.Starboard;
                                                    rightInputTarget = InputTarget.Port;
                                                }

                                                if ( updatedLeverType == LeverType.Separate )
                                                {
                                                    // Add new separate Throttle and Reverse inputs to replace the mixed Throttle and Reverse inputs
                                                    leftDLUThatReplacedReferenceDLU[reverseDLU] = this.AddSeparateDLU( ControlSurface.Throttle,
                                                                                                                        leftInputTarget, rightInputTarget,
                                                                                                                        standardControlSet.ThrottleInputs,
                                                                                                                        bus );
                                                    rightDLUThatReplacedReferenceDLU[reverseDLU] = this.AddSeparateDLU( ControlSurface.Reverse,
                                                                                                                        leftInputTarget, rightInputTarget,
                                                                                                                        standardControlSet.ReverseInputs,
                                                                                                                        bus );
                                                }
                                                else if ( updatedLeverType == LeverType.Mixed )
                                                {
                                                    // Add new mixed Throttle and Reverse inputs to replace the separate Throttle and Reverse inputs
                                                    if ( propulsionLineConfiguration == PropulsionLineConfiguration.Single )
                                                    {
                                                        // By default - Mixed Lever Orientation is Throttle Left
                                                        leftDLUThatReplacedReferenceDLU[reverseDLU] = this.AddMixedDLU( ControlSurface.Throttle, ControlSurface.Reverse,
                                                                                                                        InputTarget.Centre,
                                                                                                                        standardControlSet.ThrottleInputs, standardControlSet.ReverseInputs,
                                                                                                                        bus );
                                                    }
                                                    else
                                                    {
                                                        // By default - Mixed Lever Orientation is Throttle Inner
                                                        leftDLUThatReplacedReferenceDLU[reverseDLU] = this.AddMixedDLU( ControlSurface.Reverse, ControlSurface.Throttle,
                                                                                                                        leftInputTarget,
                                                                                                                        standardControlSet.ReverseInputs, standardControlSet.ThrottleInputs,
                                                                                                                        bus );
                                                        rightDLUThatReplacedReferenceDLU[reverseDLU] = this.AddMixedDLU( ControlSurface.Throttle, ControlSurface.Reverse,
                                                                                                                            rightInputTarget,
                                                                                                                            standardControlSet.ThrottleInputs, standardControlSet.ReverseInputs,
                                                                                                                            bus );
                                                    }
                                                }
                                            }
                                        }
                                        else
                                        {
                                            // Do nothing, no change to levers
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        public void SwapMixedLeverOrientation()
        {
            // Swap the input provider instance for all standard control sets inputs
            foreach ( var area in this.SystemLayout.Areas )
            {
                foreach ( var controlStation in area.ControlStations )
                {
                    foreach ( var operatingPosition in controlStation.OperatingPositions )
                    {
                        foreach ( var controlSet in operatingPosition.StandardControlSets )
                        {
                            controlSet.SwapMixedInputOrientation();
                        }
                    }
                }
            }
        }

        public void UpdateLockingStatus( bool lockingIsEnabled )
        {
            this.SystemLayout.IsLockable.Value = lockingIsEnabled;

            foreach ( Area area in this.SystemLayout.Areas )
            {
                foreach ( ControlStation controlStation in area.ControlStations )
                {
                    controlStation.IgnoreLock.Value = false;
                }
            }
        }

        public void AddGearboxControl()
        {
            foreach ( PropulsionLine propulsionLine in this.SystemLayout.PropulsionLines )
            {
                if ( propulsionLine.PropulsionControllerProvider is PCU designedPCU )
                {
                    designedPCU.GearboxCables.Add( new GearboxCable() );

                    // Gearbox Interface
                    propulsionLine.GearboxIsFitted.Value = true;
                    propulsionLine.GearboxInterface = new GearboxInterface();
                    propulsionLine.GearboxInterface.ProviderReference = new UnitReference( designedPCU );
                }
                else if ( propulsionLine.PropulsionControllerProvider is CCU designedCCU )
                {
                    designedCCU.GearboxCables.Add( new GearboxCable() );

                    // Gearbox Interface
                    propulsionLine.GearboxIsFitted.Value = true;
                    propulsionLine.GearboxInterface = new GearboxInterface();
                    propulsionLine.GearboxInterface.ProviderReference = new UnitReference( designedCCU );
                }
                else
                {
                    // Not a support Engine Interface Provider Unit
                }

            }

            // Add gearbox inputs to operating positions
            foreach ( Area area in this.SystemLayout.Areas )
            {
                foreach ( ControlStation controlStation in area.ControlStations )
                {
                    foreach ( OperatingPosition operatingPosition in controlStation.OperatingPositions )
                    {
                        // PENDING: 6 Jet support (or even Port/Stbd split with fewer than 6 jets) will go here
                        var designedPrimarySDUs = operatingPosition.OperatorHMIs
                            .Where( ( hmi ) => hmi.Role.Value == OperatorHMIRole.Primary )
                            .Select( ( hmi ) => hmi.ProviderReference.Item as SDU );
                        var designedExternalHMIs = operatingPosition.OperatorHMIs
                            .Where( ( hmi ) => hmi.Role.Value == OperatorHMIRole.External )
                            .Select( ( hmi ) => hmi.ProviderReference.Item as XCIU );

                        foreach ( var designedSDU in designedPrimarySDUs )
                        {
                            var sduGearboxInputs = new Collection<PropulsionLineInput>();

                            // Add gearbox input for each P-Line.
                            foreach ( PropulsionLine propulsionLine in this.SystemLayout.PropulsionLines )
                            {
                                this.AddGearboxInput( sduGearboxInputs, designedSDU, propulsionLine.Location );
                            }

                            foreach ( var gearboxInput in sduGearboxInputs )
                            {
                                operatingPosition.GearboxInputs.Add( gearboxInput );
                            }
                        }

                        foreach ( var designedXCIU in designedExternalHMIs )
                        {
                            var xciGearboxInputs = new Collection<PropulsionLineInput>();

                            // Add gearbox input for each P-Line.
                            // PENDING:(WLF:-JEThink-) This decision should really come from the Layout - and what the designedXCIU has linked to it...
                            foreach ( PropulsionLine propulsionLine in this.SystemLayout.PropulsionLines )
                            {
                                this.AddGearboxInput( xciGearboxInputs, designedXCIU, propulsionLine.Location );
                            }

                            foreach ( var gearboxInput in xciGearboxInputs )
                            {
                                operatingPosition.GearboxInputs.Add( gearboxInput );
                            }
                        }

                        // If operating position is aft facing we should invert the inputs immediately
                        if ( operatingPosition.IsAftFacing.Value == true )
                        {
                            // Invert the provider instances for all Gearbox Inputs
                            operatingPosition.InvertGearboxInputs();
                        }
                    }

                    // Optionally add shared backup gearbox input for each P-Line
                    if ( _backupGearboxInputsAreShared )
                    {
                        this.AddSharedBackupGearboxInputsToControlStation( controlStation );
                    }
                }
            }
        }

        public void RemoveGearboxControl()
        {
            foreach ( PropulsionLine propulsionLine in this.SystemLayout.PropulsionLines )
            {
                if ( propulsionLine.PropulsionControllerProvider is PCU designedPCU )
                {
                    designedPCU.GearboxCables.Clear();

                    // Gearbox Interface
                    propulsionLine.GearboxIsFitted.Value = false;
                    propulsionLine.GearboxInterface = null;

                    // Don't need shared gearbox inputs if there is no gearbox control
                    propulsionLine.GearboxInputsAreShared.Value = false;
                }
                else if ( propulsionLine.PropulsionControllerProvider is CCU designedCCU )
                {
                    designedCCU.GearboxCables.Clear();

                    // Gearbox Interface
                    propulsionLine.GearboxIsFitted.Value = false;
                    propulsionLine.GearboxInterface = null;

                    // Don't need shared gearbox inputs if there is no gearbox control
                    propulsionLine.GearboxInputsAreShared.Value = false;
                }
            }

            // Remove gearbox inputs from operating positions, and remove
            // shared backup gearbox inputs
            foreach ( Area area in this.SystemLayout.Areas )
            {
                foreach ( ControlStation controlStation in area.ControlStations )
                {
                    foreach ( OperatingPosition operatingPosition in controlStation.OperatingPositions )
                    {
                        operatingPosition.GearboxInputs.Clear();
                    }

                    controlStation.BackupGearboxInputs.Clear();
                }
            }
        }

        public void AddLocalControl()
        {
            bool added = false;

            foreach ( PropulsionLine propulsionLine in this.SystemLayout.PropulsionLines )
            {
                // Get the PCU for the propulsion-line
                if ( propulsionLine.PropulsionControllerProvider is PCU designedPCU )
                {
                    // Add LCU
                    var designedLCU = this.DesignedSystem.AddUnit<LCU>( null );
                    designedPCU.LCU = designedLCU;

                    // Add Local Demand Controller
                    propulsionLine.LocalControlIsFitted.Value = true;

                    propulsionLine.LocalDemandController = new LocalDemandController();
                    propulsionLine.LocalDemandController.ProviderReference = new UnitReference( designedPCU.LCU );
                    propulsionLine.LocalDemandController.ParentPropulsionLine = propulsionLine;

                    added |= true;
                }
            }

            if ( added )
            {
                this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
            }
        }

        public void RemoveLocalControl()
        {
            foreach ( PropulsionLine propulsionLine in this.SystemLayout.PropulsionLines )
            {
                // Get the PCU for the propulsion-line
                if ( propulsionLine.PropulsionControllerProvider is PCU designedPCU )
                {
                    designedPCU.LCU = null;
                }

                // Remove Local Demand Controller
                propulsionLine.LocalControlIsFitted.Value = false;
                propulsionLine.LocalDemandController = null;
            }

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

        public void AddSharedBackupGearboxInputs()
        {
            Record.Detail( "AddSharedBackupGearboxInputs", "LayoutMapEditing" );

            _backupGearboxInputsAreShared = true;

            foreach ( Area area in this.SystemLayout.Areas )
            {
                foreach ( ControlStation controlStation in area.ControlStations )
                {
                    this.AddSharedBackupGearboxInputsToControlStation( controlStation );
                }
            }

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

        public void RemoveSharedBackupGearboxInputs()
        {
            Record.Detail( "RemoveSharedBackupGearboxInputs", "LayoutMapEditing" );

            _backupGearboxInputsAreShared = false;

            foreach ( Area area in this.SystemLayout.Areas )
            {
                foreach ( ControlStation controlStation in area.ControlStations )
                {
                    controlStation.BackupGearboxInputs.Clear();
                }
            }

            foreach ( PropulsionLine propulsionLine in this.SystemLayout.PropulsionLines )
            {
                propulsionLine.GearboxInputsAreShared.Value = false;
            }

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

        public void UpdateBackupGearboxInputsAreShared( bool backupGearboxInputsAreShared )
        {
            _backupGearboxInputsAreShared = backupGearboxInputsAreShared;

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

        public void UpdateCANTermination()
        {
            // Turn CANTermination on for the last BIU and NTU on each bus, and off at all the others.
            foreach ( BackupBus backupBus in this.DesignedSystem.BackupBuses )
            {
                if ( backupBus.BIUs.Count > 0 )
                {
                    BIU lastBIU = ( backupBus.BIUs.Last() );
                    foreach ( BIU biu in backupBus.BIUs )
                    {
                        if ( biu == lastBIU )
                        {
                            biu.CANTermination = Discrete.On;
                        }
                        else
                        {
                            biu.CANTermination = Discrete.Off;
                        }
                    }
                }
            }

            foreach ( ExtensionBus extensionBus in this.DesignedSystem.ExtensionBuses )
            {
                if ( extensionBus.NTUs.Count > 0 )
                {
                    NTU lastNTU = extensionBus.NTUs.Last();
                    foreach ( NTU ntu in extensionBus.NTUs )
                    {
                        if ( ntu == lastNTU )
                        {
                            lastNTU.CANTermination = Discrete.On;
                        }
                        else
                        {
                            ntu.CANTermination = Discrete.Off;
                        }
                    }
                }
            }
        }

        public bool IsMatched( LayoutMap otherLayoutMap )
        {
            if ( this.LayoutMapSignature == otherLayoutMap.LayoutMapSignature )
            {
                return true;
            }

            return false;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void InitialiseRingBus()
        {
            if ( !this.DesignedSystem.RingBus.VCUs.Any() )
            {
                // Create the Remote Demand Controllers and VCUs and add them to
                // the Ring bus
                var designedVCU0 = this.DesignedSystem.AddUnit<VCU>( this.DesignedSystem.RingBus );
                designedVCU0.Instance = 0;
                this.DesignedSystem.RingBus.VCUs.Add( designedVCU0 );
                this.DesignedSystem.PowerCables.Add( new TwoWayCable( NetworkIdentifier.Network0 ) );

                var designedVCU1 = this.DesignedSystem.AddUnit<VCU>( this.DesignedSystem.RingBus );
                designedVCU1.Instance = 1;
                this.DesignedSystem.RingBus.VCUs.Add( designedVCU1 );
                this.DesignedSystem.PowerCables.Add( new TwoWayCable( NetworkIdentifier.Network1 ) );

                // Add the cable between the VCUs for the cross-segment and the propulsion-segment
                this.DesignedSystem.RingBus.Cables.Add( new EightCoreCable( DesignedSystem.CrossSegmentCableIdentifier ) );
                this.DesignedSystem.RingBus.Cables.Add( new EightCoreCable( DesignedSystem.PropulsionSegmentCableIdentifier ) );
            }
        }

        private void SetupCCUCrossBuses( bool ignoreRingBus )
        {
            // Collect the existing cross-segments so that they can be used to populate the new cross-buses
            var crossSegments = new Collection<CrossSegment>();

            if ( !ignoreRingBus )
            {
                crossSegments.Add( this.DesignedSystem.RingBus.CrossSegment );
            }

            foreach ( CrossBus crossBus in this.DesignedSystem.CrossBuses )
            {
                crossSegments.Add( crossBus.CrossSegment );
            }

            // Clear out the existing Cross-buses and RingBus
            this.DesignedSystem.CrossBuses.Clear();
            this.DesignedSystem.RingBus.VCUs.Clear();
            this.DesignedSystem.RingBus.Cables.Clear();
            this.DesignedSystem.ExtensionBuses.Clear();

            // Create a new CrossBus for each CCU and link it up
            for ( int i = 0; i < this.DesignedSystem.CCUs.Count; i++ )
            {
                CrossBus crossBus = this.DesignedSystem.AddCrossBus();
                var ccuAtOneEndOfTheBus = new UnitReference( this.DesignedSystem.CCUs.ElementAt( i ) );
                var ccuAtTheOtherEndOfTheBus = new UnitReference( this.DesignedSystem.CCUs.ElementAt( ( i + 1 ) % this.DesignedSystem.CCUs.Count ) );
                crossBus.CCUs.Add( ccuAtOneEndOfTheBus );
                // Add the other end CCU only if it ends on a different one!
                // Otherwise we are double adding one CCU to the same bus.
                if ( ccuAtOneEndOfTheBus != ccuAtTheOtherEndOfTheBus )
                {
                    crossBus.CCUs.Add( new UnitReference( this.DesignedSystem.CCUs.ElementAt( ( i + 1 ) % this.DesignedSystem.CCUs.Count ) ) );
                }
                crossBus.Cables.Add( new EightCoreCable( DesignedSystem.CrossSegmentCableIdentifier ) );

                this.DesignedSystem.CCUs.ElementAt( i ).CrossBus1 = new BusReference( crossBus );
                this.DesignedSystem.CCUs.ElementAt( ( i + 1 ) % this.DesignedSystem.CCUs.Count ).CrossBus0 = new BusReference( crossBus );
            }

            CrossBus ccuCrossBus = null;
            int newCrossBusInstance = 0;

            // Move the units from the old cross-segments to the new cross-buses
            foreach ( CrossSegment crossSegment in crossSegments )
            {
                if ( newCrossBusInstance < this.DesignedSystem.CrossBuses.Count )
                {
                    ccuCrossBus = this.DesignedSystem.CrossBuses.Where( bus => ( bus.Instance == newCrossBusInstance ) ).FirstOrDefault();
                    newCrossBusInstance += 1;
                }

                // Add the cross segment units to the CCU crossbus that was last found
                if ( ccuCrossBus != null )
                {
                    ccuCrossBus.Add( crossSegment );
                }

                // We have finished with it, clear it out
                crossSegment.Clear();
            }
        }

        private void SwitchToRingBusAndNTUCrossBuses()
        {
            // Collect the existing cross-segments so that they can be used to populate the new cross-buses
            var crossSegments = new Collection<CrossSegment>();

            foreach ( CrossBus crossBus in this.DesignedSystem.CrossBuses )
            {
                crossSegments.Add( crossBus.CrossSegment );
            }

            // Clear out the existing Cross-buses and CCUs
            this.DesignedSystem.CrossBuses.Clear();
            this.DesignedSystem.CCUs.Clear();

            if ( crossSegments.Count > 0 )
            {
                // Add units from the first cross-segment to the RingBus
                this.DesignedSystem.RingBus.Add( crossSegments.ElementAt( 0 ) );

                // Add units from the rest of the cross-segments to new cross-buses
                for ( int i = 1; i < crossSegments.Count; i++ )
                {
                    if ( crossSegments.ElementAt( i ).UnitCount > 0 )
                    {
                        var crossBus = this.AddCrossBus( false );

                        if ( crossBus != null )
                        {
                            crossBus.Add( crossSegments.ElementAt( i ) );
                        }
                    }
                }
            }
        }

        private IEnumerable<Bus> MoveOperatingPositionUnitsToRingBus( OperatingPosition operatingPosition )
        {
            var collectionOfOriginalBus = new Collection<Bus>();

            // Move any OperatorHMI Units
            this.MoveUnitsToRingBus( collectionOfOriginalBus,
                                     operatingPosition.OperatorHMIs.Select( hmi => hmi.ProviderReference.Item ) );

            // Move any GearboxInput Units
            this.MoveUnitsToRingBus( collectionOfOriginalBus,
                                     operatingPosition.GearboxInputs.Select( i => i.ProviderReference.Item ) );

            // Move any StandardControlSet Units
            foreach ( StandardControlSet standardControlSet in operatingPosition.StandardControlSets )
            {
                this.MoveUnitToRingBus( collectionOfOriginalBus,
                                        standardControlSet.Helm.ProviderReference.Item );

                this.MoveUnitsToRingBus( collectionOfOriginalBus,
                                         standardControlSet.ThrottleInputs.Select( i => i.ProviderReference.Item ) );

                this.MoveUnitsToRingBus( collectionOfOriginalBus,
                                         standardControlSet.ReverseInputs.Select( i => i.ProviderReference.Item ) );

                this.MoveUnitsToRingBus( collectionOfOriginalBus,
                                         standardControlSet.CombinedInputs.Select( i => i.ProviderReference.Item ) );
            }

            // Move any ThreeAxisControlSet Units
            foreach ( ThreeAxisControlSet threeAxisControlSet in operatingPosition.ThreeAxisControlSets )
            {
                this.MoveUnitToRingBus( collectionOfOriginalBus,
                                        threeAxisControlSet.ProviderReference.Item );

                if ( threeAxisControlSet.GainInputsAreFitted.IsTrue )
                {
                    this.MoveUnitToRingBus( collectionOfOriginalBus,
                                            threeAxisControlSet.GainInputs.ProviderReference.Item );
                }

                if ( threeAxisControlSet.ThrustHoldModeInputIsFitted.IsTrue )
                {
                    this.MoveUnitToRingBus( collectionOfOriginalBus,
                                            threeAxisControlSet.ThrustHoldModeInput.ProviderReference.Item );
                }
            }

            // Move any TargetedControlSet Units
            this.MoveUnitsToRingBus( collectionOfOriginalBus,
                                     operatingPosition.TargetedControlSets.Select( cs => cs.ProviderReference.Item ) );

            // Move any NavigationControlSet Units
            this.MoveUnitsToRingBus( collectionOfOriginalBus,
                                     operatingPosition.NavigationControlSets.Select( cs => cs.ProviderReference.Item ) );

            // Move any BoostControlSet Units
            this.MoveUnitsToRingBus( collectionOfOriginalBus,
                                     operatingPosition.BoostControlSets.Select( cs => cs.ProviderReference.Item ) );

            // Move any AdvancedControlModeInput Units
            foreach ( var advancedControlModeInputs in operatingPosition.AdvancedControlModeInputsCollection )
            {
                this.MoveUnitToRingBus( collectionOfOriginalBus,
                                        advancedControlModeInputs.ProviderReference.Item );

                if ( advancedControlModeInputs.StationKeepingModeInputIsFitted.IsTrue )
                {
                    this.MoveUnitToRingBus( collectionOfOriginalBus,
                                            advancedControlModeInputs.StationKeepingModeInput.ProviderReference.Item );
                }

                if ( advancedControlModeInputs.VirtualAnchorModeInputIsFitted.IsTrue )
                {
                    this.MoveUnitToRingBus( collectionOfOriginalBus,
                                            advancedControlModeInputs.VirtualAnchorModeInput.ProviderReference.Item );
                }
            }

            return collectionOfOriginalBus.Distinct();
        }

        private void MoveUnitsToRingBus( Collection<Bus> originalBuses, IEnumerable<Unit> units )
        {
            foreach ( var unit in units )
            {
                this.MoveUnitToRingBus( originalBuses, unit );
            }
        }

        private void MoveUnitToRingBus( Collection<Bus> originalBuses, Unit unit )
        {
            if ( ( unit?.BusReference?.Item?.ReferenceKey != null ) &&
                 !unit.BusReference.Item.ReferenceKey.ToLowerInvariant().Contains( "ringbus" ) )
            {
                originalBuses.Add( unit.BusReference.Item );

                // Move the unit from its original bus to the Ring bus
                if ( this.DesignedSystem.RemoveUnitFromBus( unit ) )
                {
                    this.DesignedSystem.AddUnitToRingBus( unit );
                }
            }
        }

        private void LinkRemoteDemandControllersToVCUs()
        {
            // Switch the Remote Demand Controllers to be provided by VCUs
            this.SystemLayout.RemoteDemandControllers.Clear();
            foreach ( var vcu in this.DesignedSystem.RingBus.VCUs )
            {
                this.SystemLayout.RemoteDemandControllers.Add( new RemoteDemandController { ProviderReference = new UnitReference( vcu ) } );
            }
        }

        private void LinkRemoteDemandControllersToCCUs( PropulsionLineConfiguration propulsionLineConfiguration )
        {
            // Switch the Remote Demand Controllers to be provided by CCUs
            this.SystemLayout.RemoteDemandControllers.Clear();
            if ( propulsionLineConfiguration == PropulsionLineConfiguration.Single )
            {
                CCU centreCCU = this.DesignedSystem.CCUs.Where( ccu => ( ccu.PropulsionLineLocation == PropulsionLineLocation.Centre ) ).FirstOrDefault();

                var centreCCUReference = new UnitReference( centreCCU );

                this.SystemLayout.RemoteDemandControllers.Add( new RemoteDemandController
                {
                    ProviderReference = centreCCUReference
                } );
            }
            else
            {
                var portOuterCCU = this.DesignedSystem.CCUs.Where( ccu => ( ccu.PropulsionLineLocation == PropulsionLineLocation.PortOuter ) ).FirstOrDefault();
                var starboardOuterCCU = this.DesignedSystem.CCUs.Where( ccu => ( ccu.PropulsionLineLocation == PropulsionLineLocation.StarboardOuter ) ).FirstOrDefault();

                this.SystemLayout.RemoteDemandControllers.Add( new RemoteDemandController { ProviderReference = new UnitReference( portOuterCCU ) } );
                this.SystemLayout.RemoteDemandControllers.Add( new RemoteDemandController { ProviderReference = new UnitReference( starboardOuterCCU ) } );
            }
        }

        private void ClearPropulsionLines()
        {
            // Clear the propulsion-lines
            this.SystemLayout.PropulsionLines.Clear();
            this.SystemLayout.Parameters.PropulsionLineParametersCollection.Clear();
            this.SystemLayout.Parameters.ExternalInterfaceParameters.ExternalControlInterfaceParameters.PropulsionLineAddressCollection.Clear();

            int ringBusCableCount = this.DesignedSystem.RingBus.Cables.Count;
            int designedPCUCount = this.DesignedSystem.RingBus.PropulsionSegment.PCUs.Count;

            // Remove ALL CCUs
            this.DesignedSystem.CCUs.Clear();

            // Remove ALL the PCUs from the Ring Bus
            this.DesignedSystem.RingBus.PropulsionSegment.PCUs.Clear();

            // Remove all Propulsion-line units from the UnitLookup
            var propulsionLineUnitReferences = this.DesignedSystem.UnitLookup.Values.Where( u => ( u is CCU ) ||
                                                                                                 ( u is JCU ) ||
                                                                                                 ( u is PCU ) ||
                                                                                                 ( u is LCU ) ||
                                                                                                 ( u is BIU ) ||
                                                                                                 ( u is DPIU ) )
                                                                                    .Select( u => (u.ReferenceNumber, u.ReferenceKey) )
                                                                                    .ToList();

            foreach ( var reference in propulsionLineUnitReferences )
            {
                Record.Info( $"Removing Reference Key: {reference.ReferenceKey}", "DesignRef" );

                this.DesignedSystem.UnitLookup.Remove( reference.ReferenceNumber );
            }

            // Remove ALL the RingBus cables
            this.DesignedSystem.RingBus.Cables.Clear();

            // Add Cross Segment cables back
            for ( int i = 0; i < ( ringBusCableCount - ( designedPCUCount + 1 ) ); i++ )
            {
                this.DesignedSystem.RingBus.Cables.Add( new EightCoreCable( DesignedSystem.CrossSegmentCableIdentifier ) );
            }

            // Add cable for Propulsion Segment between VCUs
            this.DesignedSystem.RingBus.Cables.Add( new EightCoreCable( DesignedSystem.PropulsionSegmentCableIdentifier ) );

            // Clear ALL the PropulsionLine and Backup buses
            this.DesignedSystem.PropulsionLineBuses.Clear();
            this.DesignedSystem.BackupBuses.Clear();

            // Clear ALL the BackupControlSets and GearboxInputs
            foreach ( Area area in this.SystemLayout.Areas )
            {
                foreach ( ControlStation controlStation in area.ControlStations )
                {
                    controlStation.BackupControlSets.Clear();

                    // Clear gearbox inputs for each operating position
                    foreach ( OperatingPosition operatingPosition in controlStation.OperatingPositions )
                    {
                        operatingPosition.GearboxInputs.Clear();
                    }

                    // Optionally clear shared backup gearbox inputs
                    if ( _backupGearboxInputsAreShared )
                    {
                        controlStation.BackupGearboxInputs.Clear();
                    }
                }
            }
        }

        private void AddPropulsionLines( PropulsionLineConfiguration propulsionLineConfiguration,
                                         bool gearboxIsFitted,
                                         bool localControlIsFitted,
                                         DPICount dpiCount,
                                         bool useCombinedControl,
                                         JetModel jetModel,
                                         JetInterfaceProviders jetInterfaceProviders )
        {
            switch ( propulsionLineConfiguration )
            {
                case PropulsionLineConfiguration.Single:
                {
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.Centre, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    break;
                }

                case PropulsionLineConfiguration.Twin:
                {
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.PortOuter, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.StarboardOuter, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    break;
                }

                case PropulsionLineConfiguration.Triple:
                {
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.PortOuter, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.Centre, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.StarboardOuter, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    break;
                }

                case PropulsionLineConfiguration.Quad:
                {
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.PortOuter, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.PortInner, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.StarboardInner, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.StarboardOuter, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    break;
                }
                case PropulsionLineConfiguration.Quin:
                {
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.PortOuter, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.PortInner, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.Centre, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.StarboardInner, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.StarboardOuter, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    break;
                }
                case PropulsionLineConfiguration.Sextet:
                {
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.PortOuter, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.PortInner, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.CentrePort, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.CentreStarboard, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.StarboardInner, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    this.AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation.StarboardOuter, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders );
                    break;
                }
                case PropulsionLineConfiguration.Invalid:
                default:
                {
                    // Unsupported PropulsionLine configurations
                    break;
                }
            }
        }

        private void AddPropulsionLineAndUpdateControlStations( PropulsionLineLocation propulsionLineLocation,
                                                                bool gearboxIsFitted,
                                                                bool localControlIsFitted,
                                                                DPICount dpiCount,
                                                                bool useCombinedControl,
                                                                JetModel jetModel,
                                                                JetInterfaceProviders jetInterfaceProviders )
        {
            BackupBus backupBus = null;

            PropulsionLine propulsionLine = this.AddPropulsionLine( propulsionLineLocation, gearboxIsFitted, localControlIsFitted, dpiCount, useCombinedControl, jetModel, jetInterfaceProviders, out backupBus );

            // Update control stations to operate on new P-Lines
            foreach ( Area area in this.SystemLayout.Areas )
            {
                foreach ( ControlStation controlStation in area.ControlStations )
                {
                    if ( !useCombinedControl )
                    {
                        // Check ControlStation to determine if it only contains External Operating Positions.

                        var operatingPositionPRs = controlStation.OperatingPositions.SelectMany( op => op.ProviderReferences );

                        bool isExternal = operatingPositionPRs.All( pr => pr.Item is XCIU );

                        if ( !isExternal )
                        {
                            // Add backup control set for the P-Line
                            this.AddBackupControlSet( controlStation, propulsionLineLocation, backupBus );
                        }
                    }

                    // Add gearbox inputs for the P-Line.
                    // NOTE: There is no need to remove gearbox inputs if gearbox is not fitted as the gearbox inputs
                    // are cleared from all the operating positions when the propulsion configuration is updated, so they
                    // just need to be re-added if necessary
                    if ( gearboxIsFitted )
                    {
                        foreach ( OperatingPosition operatingPosition in controlStation.OperatingPositions )
                        {
                            // PENDING: 6 Jet support (or even Port/Stbd split with fewer than 6 jets) will go here
                            var designedPrimarySDUs = operatingPosition.OperatorHMIs
                                .Where( ( hmi ) => hmi.Role.Value == OperatorHMIRole.Primary )
                                .Select( ( hmi ) => hmi.ProviderReference.Item as SDU );
                            var designedExternalHMIs = operatingPosition.OperatorHMIs
                                .Where( ( hmi ) => hmi.Role.Value == OperatorHMIRole.External )
                                .Select( ( hmi ) => hmi.ProviderReference.Item as XCIU );

                            var sduGearboxInputsToUpdate = new Collection<PropulsionLineInput>();

                            foreach ( var designedSDU in designedPrimarySDUs )
                            {
                                // Find the other GearboxInputs provided by the designedSDU
                                var sduGearboxInputs = operatingPosition.GearboxInputs.Where( i => i.ProviderReference.Key == designedSDU.ReferenceKey );

                                foreach ( var sduGearboxInput in sduGearboxInputs )
                                {
                                    sduGearboxInputsToUpdate.Add( sduGearboxInput );
                                }

                                // Add gearbox input for the added P-Line
                                this.AddGearboxInput( sduGearboxInputsToUpdate, designedSDU, propulsionLine.Location );
                            }

                            var xciuGearboxInputsToUpdate = new Collection<PropulsionLineInput>();

                            foreach ( var designedXCIU in designedExternalHMIs )
                            {
                                // Find the other GearboxInputs provided by the designedXCIU
                                var xciuGearboxInputs = operatingPosition.GearboxInputs.Where( i => i.ProviderReference.Key == designedXCIU.ReferenceKey );

                                foreach ( var xciuGearboxInput in xciuGearboxInputs )
                                {
                                    xciuGearboxInputsToUpdate.Add( xciuGearboxInput );
                                }

                                // Add gearbox input for the added P-Line
                                this.AddGearboxInput( xciuGearboxInputsToUpdate, designedXCIU, propulsionLine.Location );
                            }

                            operatingPosition.GearboxInputs.Clear();

                            foreach ( var sduGearboxInput in sduGearboxInputsToUpdate )
                            {
                                operatingPosition.GearboxInputs.Add( sduGearboxInput );
                            }

                            foreach ( var xciuGearboxInput in xciuGearboxInputsToUpdate )
                            {
                                operatingPosition.GearboxInputs.Add( xciuGearboxInput );
                            }

                            // If operating position is aft facing we should invert the inputs immediately
                            if ( operatingPosition.IsAftFacing.Value == true )
                            {
                                // Invert the provider instances for all Gearbox Inputs
                                operatingPosition.InvertGearboxInputs();
                            }
                        }

                        // Optionally add shared backup gearbox input for the P-Line being added
                        if ( ( !useCombinedControl ) &&
                             ( _backupGearboxInputsAreShared ) )
                        {
                            this.AddSharedBackupGearboxInputToControlStation( controlStation, propulsionLine );
                        }
                    }
                }
            }
        }

        private PropulsionLine AddPropulsionLine( PropulsionLineLocation propulsionLineLocation,
                                                  bool gearboxIsFitted,
                                                  bool localControlIsFitted,
                                                  DPICount dpiCount,
                                                  bool useCombinedControl,
                                                  JetModel jetModel,
                                                  JetInterfaceProviders jetInterfaceProviders,
                                                  out BackupBus backupBus )
        {
            backupBus = null;

            UnitReference propulsionControllerProvider = null;
            UnitReference engineInterfaceProvider = null;
            UnitReference gearboxInterfaceProvider = null;
            UnitReference localDemandControlProvider = null;
            UnitReference jetInterfaceProvider = null;
            UnitReference reverseDuctInterfaceProvider = null;
            UnitReference steeringNozzleInterfaceProvider = null;
            UnitReference hydraulicOilPumpInterfaceProvider = null;
            UnitReference bearingOilPumpInterfaceProvider = null;

            if ( useCombinedControl )
            {
                var designedCCU = this.DesignedSystem.AddUnit<CCU>();

                // Add CCU cables
                designedCCU.Battery1Cables.Add( new BatteryCable( 1 ) );
                designedCCU.Battery1Cables.Add( new BatteryCable( 1 ) );

                designedCCU.Battery2Cables.Add( new BatteryCable( 2 ) );
                designedCCU.Battery2Cables.Add( new BatteryCable( 2 ) );

                designedCCU.EngineCables.Add( new EngineCable() );

                if ( gearboxIsFitted )
                {
                    designedCCU.GearboxCables.Add( new GearboxCable() );
                }

                designedCCU.PropulsionLineLocation = propulsionLineLocation;

                propulsionControllerProvider = new UnitReference( designedCCU );
                engineInterfaceProvider = new UnitReference( designedCCU );
                gearboxInterfaceProvider = new UnitReference( designedCCU );
                jetInterfaceProvider = new UnitReference( designedCCU );
                reverseDuctInterfaceProvider = new UnitReference( designedCCU );
                steeringNozzleInterfaceProvider = new UnitReference( designedCCU );
                hydraulicOilPumpInterfaceProvider = new UnitReference( designedCCU );
                bearingOilPumpInterfaceProvider = new UnitReference( designedCCU );

                this.DesignedSystem.CCUs.Add( designedCCU );
            }
            else
            {
                // Add PropulsionLineBus and BackupBus
                var propulsionLineBus = this.DesignedSystem.AddPropulsionLineBus();
                backupBus = this.DesignedSystem.AddBackupBus();

                // Add JCU(s) to PropulsionLineBus
                int jcuCount = jetInterfaceProviders.DistinctProviderCount();

                if ( jcuCount > 0 )
                {
                    // Add PCU-to-JCU(s) cables
                    propulsionLineBus.Cables.Add( new EightCoreCable( DesignedSystem.PropulsionLineBusCableIdentifier ) );
                    propulsionLineBus.Cables.Add( new EightCoreCable( DesignedSystem.PropulsionLineBusCableIdentifier ) );

                    // Add first JCU
                    var firstDesignedJCU = this.DesignedSystem.AddUnit<JCU>( propulsionLineBus );
                    propulsionLineBus.JCUs.Add( firstDesignedJCU );

                    // Add additional JCUs
                    for ( int i = 1; i < jcuCount; i++ )
                    {
                        var additionalDesignedJCU = this.DesignedSystem.AddUnit<JCU>( propulsionLineBus );
                        propulsionLineBus.JCUs.Add( additionalDesignedJCU );

                        // DONT add the JCU-to-JCU cable - its equivalent to the jet loom as it is shipped with the jets.
                    }
                }

                // Add PCU to RingBus
                var designedPCU = this.DesignedSystem.AddUnit<PCU>( this.DesignedSystem.RingBus );

                // Add PCU cables
                designedPCU.Battery1Cables.Add( new BatteryCable( 1 ) );
                designedPCU.Battery1Cables.Add( new BatteryCable( 1 ) );

                designedPCU.Battery2Cables.Add( new BatteryCable( 2 ) );
                designedPCU.Battery2Cables.Add( new BatteryCable( 2 ) );

                designedPCU.EngineCables.Add( new EngineCable() );

                if ( gearboxIsFitted )
                {
                    designedPCU.GearboxCables.Add( new GearboxCable() );
                }

                // Attach PCU to PropulsionLineBus and BackupBus
                designedPCU.PropulsionLineBus = new BusReference( propulsionLineBus );
                designedPCU.BackupBus = new BusReference( backupBus );

                propulsionLineBus.PCU = new UnitReference( designedPCU );
                backupBus.PCU = new UnitReference( designedPCU );

                // Create provider references
                propulsionControllerProvider = new UnitReference( designedPCU );
                engineInterfaceProvider = new UnitReference( designedPCU );
                gearboxInterfaceProvider = new UnitReference( designedPCU );

                if ( jetInterfaceProviders != null )
                {
                    jetInterfaceProvider = propulsionLineBus.GetJCUUnitReference( jetInterfaceProviders.JetInterfaceProvider.Value );
                    reverseDuctInterfaceProvider = propulsionLineBus.GetJCUUnitReference( jetInterfaceProviders.ReverseDuctInterfaceProvider.Value );
                    steeringNozzleInterfaceProvider = propulsionLineBus.GetJCUUnitReference( jetInterfaceProviders.SteeringNozzleInterfaceProvider.Value );
                    hydraulicOilPumpInterfaceProvider = propulsionLineBus.GetJCUUnitReference( jetInterfaceProviders.HydraulicOilPumpInterfaceProvider.Value );
                    bearingOilPumpInterfaceProvider = propulsionLineBus.GetJCUUnitReference( jetInterfaceProviders.BearingOilPumpInterfaceProvider.Value );
                }

                if ( localControlIsFitted )
                {
                    var designedLCU = this.DesignedSystem.AddUnit<LCU>( null );
                    designedPCU.LCU = designedLCU;

                    localDemandControlProvider = new UnitReference( designedLCU );
                }
            }

            // Add PropulsionLine
            var propulsionLine = new PropulsionLine();

            propulsionLine.Location = propulsionLineLocation;
            propulsionLine.JetModel.Value = jetModel;

            // Propulsion Controller
            propulsionLine.PropulsionController.ProviderReference = propulsionControllerProvider;

            // Engine Interface
            propulsionLine.EngineInterface.ProviderReference = engineInterfaceProvider;

            // Gearbox Interface
            propulsionLine.GearboxIsFitted.Value = gearboxIsFitted;
            if ( propulsionLine.GearboxIsFitted.Value == true )
            {
                propulsionLine.GearboxInterface = new GearboxInterface();
                propulsionLine.GearboxInterface.ProviderReference = gearboxInterfaceProvider;
            }

            // Local Demand Controller
            propulsionLine.LocalControlIsFitted.Value = localControlIsFitted;
            if ( propulsionLine.LocalControlIsFitted.Value == true )
            {
                // Add Local Demand Controller
                propulsionLine.LocalDemandController = new LocalDemandController();
                propulsionLine.LocalDemandController.ProviderReference = localDemandControlProvider;
                propulsionLine.LocalDemandController.ParentPropulsionLine = propulsionLine;
            }

            // Add Jet Interfaces. These need to exist so they can be populated by StaticData Setters.
            propulsionLine.JetInterfaceIsFitted.Value = true;
            propulsionLine.JetInterface = new JetInterface();
            propulsionLine.JetInterface.ProviderReference = jetInterfaceProvider;
            if ( jetInterfaceProvider != null )
            {
                jetInterfaceProvider.Item.LinkSystemFunction( propulsionLine.JetInterface );
            }

            propulsionLine.JetInterface.ReverseDuctIsFitted.Value = false;
            propulsionLine.JetInterface.ReverseDuctInterface = new ReverseDuctInterface();
            propulsionLine.JetInterface.ReverseDuctInterface.ProviderReference = reverseDuctInterfaceProvider;
            propulsionLine.JetInterface.ReverseDuctInterface.ParentJetInterface = propulsionLine.JetInterface;
            if ( reverseDuctInterfaceProvider != null )
            {
                reverseDuctInterfaceProvider.Item.LinkSystemFunction( propulsionLine.JetInterface.ReverseDuctInterface );
            }

            propulsionLine.JetInterface.SteeringNozzleIsFitted.Value = false;
            propulsionLine.JetInterface.SteeringNozzleInterface = new SteeringNozzleInterface();
            propulsionLine.JetInterface.SteeringNozzleInterface.ProviderReference = steeringNozzleInterfaceProvider;
            propulsionLine.JetInterface.SteeringNozzleInterface.ParentJetInterface = propulsionLine.JetInterface;
            if ( steeringNozzleInterfaceProvider != null )
            {
                steeringNozzleInterfaceProvider.Item.LinkSystemFunction( propulsionLine.JetInterface.SteeringNozzleInterface );
            }

            propulsionLine.JetInterface.TrimNozzleIsFitted.Value = false;

            propulsionLine.JetInterface.HydraulicOilPumpIsFitted.Value = false;
            propulsionLine.JetInterface.HydraulicOilPumpInterface = new HydraulicOilPumpInterface();
            propulsionLine.JetInterface.HydraulicOilPumpInterface.ProviderReference = hydraulicOilPumpInterfaceProvider;
            propulsionLine.JetInterface.HydraulicOilPumpInterface.ParentJetInterface = propulsionLine.JetInterface;
            if ( hydraulicOilPumpInterfaceProvider != null )
            {
                hydraulicOilPumpInterfaceProvider.Item.LinkSystemFunction( propulsionLine.JetInterface.HydraulicOilPumpInterface );
            }

            propulsionLine.JetInterface.BearingOilPumpIsFitted.Value = false;
            propulsionLine.JetInterface.BearingOilPumpInterface = new BearingOilPumpInterface();
            propulsionLine.JetInterface.BearingOilPumpInterface.ProviderReference = bearingOilPumpInterfaceProvider;
            propulsionLine.JetInterface.BearingOilPumpInterface.ParentJetInterface = propulsionLine.JetInterface;
            if ( bearingOilPumpInterfaceProvider != null )
            {
                bearingOilPumpInterfaceProvider.Item.LinkSystemFunction( propulsionLine.JetInterface.BearingOilPumpInterface );
            }

            propulsionLine.JetInterface.AuxiliaryHydraulicOilPumpIsFitted.Value = false;
            propulsionLine.JetInterface.ForcedWaterLubricationPumpIsFitted.Value = false;

            propulsionLine.JetInterface.ParentPropulsionLine = propulsionLine;

            this.SystemLayout.PropulsionLines.Add( propulsionLine );

            // Setup the correct number of Dynamic Positioning Interaces and corresponding DPIUs
            this.UpdateDynamicPositioningInterfaces( dpiCount );

            // Add PropulsionLine Parameters
            var propulsionLineParameters = new PropulsionLineParameters();
            propulsionLineParameters.Location = propulsionLineLocation;

            this.SystemLayout.Parameters.PropulsionLineParametersCollection.Add( propulsionLineParameters );

            // If there is an external control interface present then add an extra set of propulsion line address for it
            if ( this.SystemLayout.ExternalControlInterfaces.Count > 0 )
            {
                var externalControlInterface = this.SystemLayout.Parameters.ExternalInterfaceParameters.ExternalControlInterfaceParameters;
                externalControlInterface.PropulsionLineAddressCollection.Add( new PropulsionLineAddressParameters() );
                externalControlInterface.PropulsionLineAddressCollection.Last().Index = (uint)externalControlInterface.PropulsionLineAddressCollection.Count - 1;
            }

            propulsionLine.Parameters = propulsionLineParameters;

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );

            return propulsionLine;
        }

        private void AddBackupControlSet( ControlStation controlStation, PropulsionLineLocation propulsionLineLocation, BackupBus backupBus )
        {
            var designedBIU = this.DesignedSystem.AddUnit<BIU>();

            var backupControlSet = new BackupControlSet();
            backupControlSet.ProviderReference = new UnitReference( designedBIU );
            backupControlSet.PropulsionLine = propulsionLineLocation;
            backupControlSet.ParentControlStation = controlStation;

            controlStation.BackupControlSets.Add( backupControlSet );

            // Add BIU to BackupBus for the PropulsionLine
            if ( backupBus != null )
            {
                backupBus.BIUs.Add( designedBIU );
                designedBIU.BusReference = new BusReference( backupBus );
                designedBIU.LinkSystemFunction( backupControlSet );
                backupBus.Cables.Add( new FourCoreCable() );
            }
        }

        private void RemoveBackupControlSet( BackupControlSet backupControlSet )
        {
            backupControlSet.ParentControlStation?.BackupControlSets.Remove( backupControlSet );

            var designedBIU = backupControlSet.ProviderReference.Item as BIU;

            this.DesignedSystem.RemoveUnitFromBus( designedBIU );
        }

        private void AddSharedBackupGearboxInputsToControlStation( ControlStation controlStation )
        {
            foreach ( PropulsionLine propulsionLine in this.SystemLayout.PropulsionLines )
            {
                this.AddSharedBackupGearboxInputToControlStation( controlStation, propulsionLine );
            }
        }

        private void AddSharedBackupGearboxInputToControlStation( ControlStation controlStation, PropulsionLine propulsionLine )
        {
            propulsionLine.GearboxInputsAreShared.Value = true;

            var propulsionLineInput = new PropulsionLineInput()
            {
                ProviderReference = new UnitReference( propulsionLine.PropulsionControllerProvider ),
                PropulsionLine = propulsionLine.Location,
                ParentControlStation = controlStation,
                Type = FunctionType.Input
            };

            controlStation.BackupGearboxInputs.Add( propulsionLineInput );
        }

        private void AddGearboxInput( Collection<PropulsionLineInput> gearboxInputs, Unit designedUnit, PropulsionLineLocation propulsionLineLocation )
        {
            if ( designedUnit != null )
            {
                // A gearbox input is of type PropulsionLineInput as it is an input for a specific propulsion-line
                var gearboxInputToAdd = new PropulsionLineInput()
                {
                    ProviderReference = new UnitReference( designedUnit ),
                    ProviderInstance = (uint)gearboxInputs.Count,
                    PropulsionLine = propulsionLineLocation,
                    Type = FunctionType.Input
                };

                gearboxInputs.Add( gearboxInputToAdd );
            }
        }


        private Collection<DLU> FindThrottleAndReverseDLUsToReplace( StandardControlSet standardControlSet, Collection<DLU> replacedDLUs, out DLU reverseDLU )
        {
            Collection<DLU> throttleAndReverseDLUsToReplace = new Collection<DLU>();

            reverseDLU = standardControlSet.ReverseInputs.ElementAt( 0 ).ProviderReference.Item as DLU;

            // Add the DLUs that provide the Throttle and Reverse inputs to the throttle and reverse DLU
            // collection if those DLUs have not already been replaced as part of another standard control set
            // that shares them.
            foreach ( var input in standardControlSet.ThrottleInputs.Union( standardControlSet.ReverseInputs ) )
            {
                var inputDLU = input.ProviderReference.Item as DLU;

                if ( !replacedDLUs.Contains( inputDLU ) &&
                     !throttleAndReverseDLUsToReplace.Contains( inputDLU ) )
                {
                    throttleAndReverseDLUsToReplace.Add( inputDLU );
                }
            }

            return throttleAndReverseDLUsToReplace;
        }

        private DLU FindCombinedDLUToReplace( StandardControlSet standardControlSet, Collection<DLU> replacedDLUs, out DLU combinedDLU )
        {
            DLU combinedDLUToReplace = null;

            combinedDLU = null;

            if ( standardControlSet.CombinedInputs.Count > 0 )
            {
                combinedDLU = standardControlSet.CombinedInputs.ElementAt( 0 ).ProviderReference.Item as DLU;

                // Set the DLU that provides the Combined inputs as the combined DLU to replace if
                // that DLU has not already been replaced as part of another standard control set
                // that shares it.
                if ( !replacedDLUs.Contains( combinedDLU ) )
                {
                    combinedDLUToReplace = combinedDLU;
                }
            }

            return combinedDLUToReplace;
        }

        private void AddSharedThrottleAndReverseInputs( StandardControlSet standardControlSet,
                                                        Dictionary<DLU, DLU> leftDLUThatReplacedReferenceDLU,
                                                        Dictionary<DLU, DLU> rightDLUThatReplacedReferenceDLU,
                                                        LeverType updatedLeverType,
                                                        DLU referenceDLU,
                                                        PropulsionLineConfiguration propulsionLineConfiguration )
        {
            if ( updatedLeverType == LeverType.Separate )
            {
                standardControlSet.ThrottleInputs.Add( leftDLUThatReplacedReferenceDLU[referenceDLU].Input0 );
                standardControlSet.ThrottleInputs.Add( leftDLUThatReplacedReferenceDLU[referenceDLU].Input1 );

                standardControlSet.ReverseInputs.Add( rightDLUThatReplacedReferenceDLU[referenceDLU].Input0 );
                standardControlSet.ReverseInputs.Add( rightDLUThatReplacedReferenceDLU[referenceDLU].Input1 );
            }
            else if ( updatedLeverType == LeverType.Mixed )
            {
                if ( propulsionLineConfiguration == PropulsionLineConfiguration.Single )
                {
                    standardControlSet.ThrottleInputs.Add( leftDLUThatReplacedReferenceDLU[referenceDLU].Input0 );
                    standardControlSet.ReverseInputs.Add( leftDLUThatReplacedReferenceDLU[referenceDLU].Input1 );
                }
                else
                {
                    standardControlSet.ThrottleInputs.Add( leftDLUThatReplacedReferenceDLU[referenceDLU].Input0 );
                    standardControlSet.ThrottleInputs.Add( rightDLUThatReplacedReferenceDLU[referenceDLU].Input0 );

                    standardControlSet.ReverseInputs.Add( leftDLUThatReplacedReferenceDLU[referenceDLU].Input1 );
                    standardControlSet.ReverseInputs.Add( rightDLUThatReplacedReferenceDLU[referenceDLU].Input1 );
                }
            }
        }


        private DLU AddCombinedDLU( InputTarget leftInputTarget, InputTarget rightInputTarget,
                                    Collection<TargetedInput> inputs,
                                    Bus unitBus )
        {
            if ( unitBus != null )
            {
                // Add DLU
                var designedDLU = this.DesignedSystem.AddUnit<DLU>( unitBus );

                // Add Inputs
                this.AddLeverInput( designedDLU, 0, ControlSurface.Combined, leftInputTarget, inputs );
                this.AddLeverInput( designedDLU, 1, ControlSurface.Combined, rightInputTarget, inputs );

                return designedDLU;
            }
            return null;
        }

        private DLU AddSeparateDLU( ControlSurface controlSurface,
                                    InputTarget leftInputTarget, InputTarget rightInputTarget,
                                    Collection<TargetedInput> inputs,
                                    Bus unitBus )
        {
            if ( unitBus != null )
            {
                // Add DLU
                var designedDLU = this.DesignedSystem.AddUnit<DLU>( unitBus );

                // Add Inputs
                this.AddLeverInput( designedDLU, 0, controlSurface, leftInputTarget, inputs );
                this.AddLeverInput( designedDLU, 1, controlSurface, rightInputTarget, inputs );

                return designedDLU;
            }

            return null;
        }

        private DLU AddMixedDLU( ControlSurface leftControlSurface, ControlSurface rightControlSurface,
                                 InputTarget inputTarget,
                                 Collection<TargetedInput> leftInputs, Collection<TargetedInput> rightInputs,
                                 Bus unitBus )
        {
            if ( unitBus != null )
            {
                // Add DLU
                var designedDLU = this.DesignedSystem.AddUnit<DLU>( unitBus );

                // Add Inputs
                this.AddLeverInput( designedDLU, 0, leftControlSurface, inputTarget, leftInputs );
                this.AddLeverInput( designedDLU, 1, rightControlSurface, inputTarget, rightInputs );

                return designedDLU;
            }
            return null;
        }

        private TargetedInput AddLeverInput( DLU designedDLU,
                                             uint instance,
                                             ControlSurface controlSurface,
                                             InputTarget inputTarget,
                                             Collection<TargetedInput> inputs )
        {
            var input = new TargetedInput();
            input.ProviderInstance = instance;
            input.Target.Value = inputTarget;
            input.Surface.Value = controlSurface;

            input.ProviderReference = new UnitReference( designedDLU );

            inputs.Add( input );

            designedDLU.LinkSystemFunction( input );

            return input;
        }

        private void RemoveLogger( Unit designedUnit )
        {
            foreach ( var logger in this.SystemLayout.Loggers )
            {
                if ( logger.ProviderReference.Key == designedUnit.ReferenceKey )
                {
                    this.SystemLayout.Loggers.Remove( logger );
                    break;
                }
            }

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

        private void RemoveSupportInterface( SDU designedSDU, ControlStation controlStation )
        {
            foreach ( var supportInterface in controlStation.SupportInterfaces )
            {
                if ( supportInterface.ProviderReference.Key == designedSDU.ReferenceKey )
                {
                    controlStation.SupportInterfaces.Remove( supportInterface );
                    break;
                }
            }

            this.LayoutMapUpdatedHandler?.Invoke( this, EventArgs.Empty );
        }

        private void AddNavigationControlSets()
        {
            foreach ( var area in this.SystemLayout.Areas )
            {
                foreach ( var controlStation in area.ControlStations )
                {
                    foreach ( var operatingPosition in controlStation.OperatingPositions )
                    {
                        // Only need to bother adding Navigation Control Sets if we actually have advanced controllers
                        if ( this.SystemLayout.AdvancedControllers.Any() )
                        {
                            var xciuControlSetProvider = operatingPosition.ControlSetProviderReferences
                                                                          .Where( r => r.Key.ToLowerInvariant().Contains( "xciu" ) )
                                                                          .FirstOrDefault();

                            if ( xciuControlSetProvider != null )
                            {
                                // Add and link AdvancedControlModeInputs
                                var navigationControlSet = new NavigationControlSet();
                                navigationControlSet.ProviderReference = xciuControlSetProvider;
                                navigationControlSet.Index = (uint)operatingPosition.NavigationControlSets.Count;

                                operatingPosition.NavigationControlSets.Add( navigationControlSet );

                                if ( xciuControlSetProvider.Item != null )
                                {
                                    xciuControlSetProvider.Item.LinkSystemFunction( navigationControlSet );
                                }
                            }
                        }
                    }
                }
            }
        }

        private void RemoveNavigationControlSets()
        {
            foreach ( var area in this.SystemLayout.Areas )
            {
                foreach ( var controlStation in area.ControlStations )
                {
                    foreach ( var operatingPosition in controlStation.OperatingPositions )
                    {
                        // Remove any Navigation Control Sets if there are no advanced controllers
                        if ( !this.SystemLayout.AdvancedControllers.Any() )
                        {
                            operatingPosition.NavigationControlSets.Clear();
                        }
                    }
                }
            }
        }

        private byte[] GetDataBlock<T>( T data )
        {
            MemoryStream buffer = null;
            StreamWriter writer = null;

            byte[] dataBlock = new byte[0];

            try
            {
                XmlSerializer serializer = new XmlSerializer( typeof( T ) );

                buffer = new MemoryStream();

                writer = new StreamWriter( buffer );

                serializer.Serialize( writer, data );

                dataBlock = buffer.ToArray();
            }
            catch ( Exception exception )
            {
                Record.Exception( exception );
            }
            finally
            {
                if ( buffer != null )
                {
                    buffer.Close();
                }

                if ( writer != null )
                {
                    writer.Close();
                }
            }

            return dataBlock;
        }
    }
}