/// System Model Manager
///
/// Base class for managing the various System Models.
/// Also provides the interface to check the status of the Sources in the Model.
///

#pragma once

// Includes
#include "AVX3SystemModel/SystemModel.h"
#include "AVX3SystemModel/UnitHeap.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HamRTime/Patterns/Highlander.h"
#include "HJNetworkComms/NetworkService.h"


namespace AVX3
{
    /// At the AVX3 System level we decide to use NetworkPortReferences as the Identifier for AVX3SystemModel Sources.
    /// This means that the NetworkPort::LocalIdentifier and the PotentialSourceData::LocalIdentifier must be equal
    static_assert( HamJet::Models::SystemModels::AVX3::AVX3PotentialSourceData::LocalIdentifier ==
                   HamJet::Comms::Network::LocalNetwork,
                   "AVX3SystemModel PotentialSourceData::LocalIdentifier must equal LocalNetwork" );
    /// And that the PotentialSource<>::Identifier must be at least as big as NetworkPortReference.
    static_assert( sizeof( HamJet::Models::SystemModels::AVX3::AVX3PotentialSourceData::Identifiers[0] ) >=
                   sizeof( HamJet::Comms::Network::NetworkPortReference ),
                   "AVX3SystemModel PotentialSourceData::Identifiers too small for HJNetworkComms NetworkPortReference" );
    /// We also require NodeNetworkInfo to be able to deal with the Local Node having Address Null.
    static_assert( HamJet::Models::SystemModels::AVX3::NodeNetworkInfo::LocalNetworkID ==
                   HamJet::Comms::Network::LocalNetwork,
                   "AVX3SystemModel NodeNetworkInfo::LocalNetworkID must equal LocalNetwork" );

    class SystemModelManager : public HamJet::RTE::Patterns::Highlander<SystemModelManager>
    {
    public:

        SystemModelManager() :
            _model{}
        {}

        virtual ~SystemModelManager() = default;

        /// Get the Model belonging to this Manager.
        /// NOTE that the Model may be empty - but it is ALWAYS there
        ///
        HamJet::Models::SystemModels::AVX3::SystemModel& SystemModel() { return _model; };
        const HamJet::Models::SystemModels::AVX3::SystemModel& SystemModel() const { return _model; };

        /// @attribute Handler(AllInternalNetworksEstablished, Function)
        ///
        static void HandleAllInternalNetworksEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// Get the Unit Heap from this Manager.
        /// Pure virtual so it needs to be implemented by inheriting classes (who actually own the heap)
        ///
        virtual HamJet::Models::SystemModels::AVX3::UnitHeap& UnitHeap() = 0;

        /// Tick the entire Model belonging to this Manager.
        /// Used to expire Sources.
        ///
        void Tick() { _model.Tick(); }

        /// Check if any of the sources in this Model have lost redundancy.
        ///
        /// NOTE: Just because redundancy has not been lost does not mean there is full redundancy nor functionality!
        /// It just means there was redundancy and now there isn't.
        /// ALSO: A loss of functionality does not result in a loss of redundancy!
        ///
        /// AND ALSO NOTE: This function now has a side-effect of sending a `SourceDiagnostic` PGN on the transition from
        /// no-fault to fault state.
        ///
        bool LostRedundancy();

        /// Check if any sources in this Model have lost functionality.
        ///
        /// ALSO NOTE: This function now has a side-effect of sending a `SourceDiagnostic` PGN on the transition from
        /// no-fault to fault state.
        ///
        bool LostFunctionality();


        /// (Re)Build the SystemModel when a new Node Record is loaded
        ///
        virtual void UpdateSystemModel() = 0;

        /// Check all of the Heaps we own to see if any have failed to acquire
        ///
        virtual bool FailedToAcquire() const = 0;

        /// PENDING:(WLF:) I'm not 100% sold on having these here. I have a cunning plan to do this in the System Model instead if
        /// there is sufficient objection to this solution...
        /// Get the Local Remote Vessel Control. May be nullptr if no System Model is built.
        virtual HamJet::Models::SystemModels::AVX3::RemoteController* LocalRemoteController() const { return nullptr; }
        /// Get the Peer Remote Vessel Control. May be nullptr if no System Model is built.
        virtual HamJet::Models::SystemModels::AVX3::RemoteController* PeerRemoteController() const { return nullptr; }

        /// Get the Design Reference of the system's Voyage Data Recorder Interface (if fitted). Will be 'None' if not fitted.
        /// PENDING:(WLF:) NOTE that this is only made available here as there is no System Model entity for Voyage Data Recorder Interfaces.
        /// As soon as there is one, we should go through the System Model instead and remove this function.
        virtual HamJet::Types::AVX3Types::DesignReference VoyageDataRecorderInterfaceReference() const
        {
            return HamJet::Types::AVX3Types::DesignReference::None;
        }

    protected:
        static const bool _Trace = false;

        /// Clear everything out - contained System Model and the state of this class
        ///
        void Clear();

        /// Build a model of a control system from Binding Data.
        /// Protected so inheriting classes can decide whether to build directly, or from a Trigger.
        ///
        void BuildSystemModel();

        /// Build an Area from Binding Data (to be added to the Model)
        ///
        virtual HamJet::Models::SystemModels::AVX3::Area* BuildArea( uint32_t index )
        { return nullptr; }

        /// Build a ControlStation from Binding Data (to be added to an Area)
        ///
        virtual HamJet::Models::SystemModels::AVX3::ControlStation* BuildControlStation( uint32_t index,
                                                                                         uint32_t& areaIndex )
        { return nullptr; }

        /// Build an EngineeringStation from Binding Data (to be added to an Area)
        ///
        virtual HamJet::Models::SystemModels::AVX3::EngineeringStation* BuildEngineeringStation( uint32_t index,
                                                                                                 uint32_t& areaIndex )
        { return nullptr; }

        /// Build a BackupControlSet for a Control Station from Binding Data
        ///
        virtual HamJet::Models::SystemModels::AVX3::BackupControlSet* BuildBackupControlSet( uint32_t stationIndex, uint32_t index )
        { return nullptr; }

        /// Build a FireFightingControlSet for a Control Station from Binding Data
        ///
        virtual HamJet::Models::SystemModels::AVX3::FireFightingControlSet* BuildFireFightingControlSet( uint32_t stationIndex, uint32_t index )
        { return nullptr; }

        /// Build a SharedGearboxInput for a Control Station from Binding Data
        ///
        virtual HamJet::Models::SystemModels::AVX3::SharedGearboxInput* BuildSharedGearboxInput( uint32_t stationIndex, uint32_t index )
        { return nullptr; }

        /// Build a Support Interface from Binding Data (to be added to a ControlStation)
        ///
        virtual HamJet::Models::SystemModels::AVX3::SupportInterface* BuildOperatorSupportInterface( uint32_t index,
                                                                                                     uint32_t& areaIndex, uint32_t& stationIndex )
        { return nullptr; }

        /// Build an OperatingPosition from Binding Data (to be added to a ControlStation)
        ///
        virtual HamJet::Models::SystemModels::AVX3::OperatingPosition* BuildOperatingPosition( uint32_t index,
                                                                                               uint32_t& areaIndex, uint32_t& stationIndex )
        { return nullptr; }

        /// Build a StandardControlSet from Binding Data (to be added to an OperatingPosition)
        ///
        virtual HamJet::Models::SystemModels::AVX3::StandardControlSet* BuildStandardControlSet( uint32_t index,
                                                                                                 uint32_t& areaIndex, uint32_t& stationIndex,
                                                                                                 uint32_t& operatingPositionIndex )
        { return nullptr; }

        /// Build a ThreeAxisControlSet from Binding Data (to be added to an OperatingPosition)
        ///
        virtual HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet* BuildThreeAxisControlSet( uint32_t index,
                                                                                                   uint32_t& areaIndex, uint32_t& stationIndex,
                                                                                                   uint32_t& operatingPositionIndex )
        { return nullptr; }

        /// Build an ExternalControlStation from Binding Data (to be added to an Area)
        ///
        /// This one needs to return a bunch of pointers so we wrap them into a struct (or a tuple if you prefer)
        struct ExternalControlStation
        {
            // If this is `nullptr` then the rest are ignored...
            HamJet::Models::SystemModels::AVX3::ControlStation* ControlStation = nullptr;
            HamJet::Models::SystemModels::AVX3::OperatingPosition* OperatingPosition = nullptr;
            HamJet::Models::SystemModels::AVX3::StandardControlSet* StandardControlSet = nullptr;
            HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet* ThreeAxisControlSet = nullptr;
            HamJet::Models::SystemModels::AVX3::TargetedControlSet* TargetedControlSet = nullptr;
            HamJet::Models::SystemModels::AVX3::NavigationControlSet* NavigationControlSet = nullptr;
        };

        virtual ExternalControlStation BuildExternalControlStation( uint32_t index, uint32_t& areaIndex )
        {
            // Return an empty Interface
            return ExternalControlStation();
        }

        /// Build a PropulsionLine from Binding Data ready to be bound to a specific PropulsionControlUnit
        /// Should also build any required Linked Source Owners and Link them before passing the parent back.
        ///
        virtual HamJet::Models::SystemModels::AVX3::PropulsionLine* BuildPropulsionLine( uint32_t index )
        { return nullptr; }

        /// Build a RemoteController from Binding Data ready to be bound to a specific VesselControlUnit.
        /// Should also build any required Linked Source Owners and Link them before passing the parent back.
        ///
        virtual HamJet::Models::SystemModels::AVX3::RemoteController* BuildRemoteController( uint32_t index )
        { return nullptr; }

        /// Build an AdvancedController from Binding Data ready to be bound to a specific AdvancedControlUnit.
        ///
        virtual HamJet::Models::SystemModels::AVX3::AdvancedController* BuildAdvancedController( uint32_t index )
        { return nullptr; }

        /// Build an Autopilot from Binding Data ready to be bound to a specific StationDisplayUnit.
        /// NOTE - currently limited to '1' by SystemConstraints::MaximumAutopilots.
        ///
        virtual HamJet::Models::SystemModels::AVX3::Autopilot* BuildAutopilot( uint32_t index )
        { return nullptr; }

        /// Build a Vessel IO Expander from Binding Data ready to be bound to a specific StationDisplayUnit
        /// (or, in a possible future, a VCXU).
        /// NOTE - currently limited to '1' by SystemConstraints::MaximumVesselIOExpanders.
        ///
        virtual HamJet::Models::SystemModels::AVX3::VesselIOExpander* BuildVesselIOExpander( uint32_t index )
        { return nullptr; }

        /// Build an Electrical System Interface from Binding Data ready to be bound to a specific ElectricalSystemInterfaceUnit.
        /// NOTE - currently limited to '4' by SystemConstraints::MaximumElectricalSystemInterfaces.
        ///
        virtual HamJet::Models::SystemModels::AVX3::ElectricalSystemInterface* BuildElectricalSystemInterface( uint32_t index )
        { return nullptr; }

        /// Build a DisplayController for the Local Unit GUID ready to be bound to that specific StationDisplayUnit.
        /// NOTE that currently we only ever build ONE of these for the LOCAL Unit - it's not a per-SDU thing.
        ///
        virtual HamJet::Models::SystemModels::AVX3::DisplayController* BuildLocalDisplayController()
        { return nullptr; }

        /// Build a NotificationIndicator from Binding Data ready to be bound to that specific StationDisplayUnit.
        /// This is for use by nodes that only build one of these for the Unit local to the Operating Position (which may be ourselves, or another unit).
        ///
        virtual HamJet::Models::SystemModels::AVX3::NotificationIndicator* BuildLocalNotificationIndicator()
        { return nullptr; }

        /// Build an AssociatedAlarmAckOrSilenceHMI for the ready to be bound to a specific ExternalControlInterfaceUnit.
        /// NOTE that currently we only ever build ONE of these for the associated input associated with the LOCAL Unit - it's not a per-XCIU thing.
        ///
        virtual HamJet::Models::SystemModels::AVX3::AssociatedAlarmAckOrSilenceHMI* BuildAssociatedAlarmAckOrSilenceHMI()
        { return nullptr; }

        /// Build a RemoteNetworkExtender from Binding Data ready to be bound to a specific NetworkTeeUnit.
        ///
        virtual HamJet::Models::SystemModels::AVX3::RemoteNetworkExtender* BuildRemoteNetworkExtender( uint32_t index,
                                                                                                       HamJet::Models::SystemModels::AVX3::
                                                                                                       RemoteNetworkExtender::Context context )
        { return nullptr; }

        /// A Helper function for inheriting SystemModelManagers to Add new or already allocated DualInputs so it can bind each DualInput
        /// to multiple Control Stations.
        ///
        void AddDualInputToControlSet( HamJet::RTE::Memory::Heap& sourceOwnerHeap,
                                       HamJet::Models::SystemModels::AVX3::StandardControlSet& controlSet,
                                       HamJet::Types::AVX3Types::DesignReference dualInputReference,
                                       HamJet::Types::HJTypes::ControlSurface( &surfaces )[HamJet::Models::SystemModels::AVX3::DualInput::MaxInputs],
                                       HamJet::Types::HJTypes::InputTarget( &targets )[HamJet::Models::SystemModels::AVX3::DualInput::MaxInputs] );

        /// Helper functions to check the given System Model Heaps for failure to allocate.
        ///
        bool AnyHeapFailedToAcquire( const HamJet::RTE::Memory::Heap& sourceHeap,
                                     const HamJet::RTE::Memory::Heap& sourceOwnerHeap,
                                     const HamJet::Models::SystemModels::AVX3::UnitHeap& unitHeap ) const;

        /// Not all SystemModelManagers have a sourceHeap, sometimes they just need the sourceOwnerHeap.
        ///
        bool AnyHeapFailedToAcquire( const HamJet::RTE::Memory::Heap& sourceOwnerHeap,
                                      const HamJet::Models::SystemModels::AVX3::UnitHeap& unitHeap ) const;

        /// Notify other classes that the System Model this class manages has been updated
        ///
        /// @attribute Trigger(SystemModelUpdated, Function)
        ///
        static void SystemModelUpdated();

        /// The actual System Model instance
        ///
        HamJet::Models::SystemModels::AVX3::SystemModel _model;

        /// Source Owner Heap Sizing Helpers.
        /// The Source Owner Heap for a given inheriting class can be sized by summing the Sizes below for all of the required Source Owners in the
        /// particular System Model.
        /// NOTE that these are all for the Maximum System - if less than this is needed then an appropriate specific size should be used instead.

        static constexpr uint32_t _MaximumPropulsionLineSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::PropulsionLine ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines);
        static constexpr uint32_t _MaximumPropulsionOutputControllerSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::PropulsionOutputController ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines);
        static constexpr uint32_t _MaximumPropulsionErrorControllerSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::PropulsionErrorController ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines);
        static constexpr uint32_t _MaximumPropulsionLineUnitMonitorSourceOwnerHeapSize =
                                        ( sizeof( HamJet::Models::SystemModels::AVX3::PropulsionLineUnitMonitor ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines *
                                            HamJet::Models::SystemModels::AVX3::PropulsionLine::PropulsionLineUnitMonitorCount );
        static constexpr uint32_t _MaximumBackupUnitMonitorSourceOwnerHeapSize =
                                        ( sizeof( HamJet::Models::SystemModels::AVX3::BackupUnitMonitor ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines );
        static constexpr uint32_t _MaximumGearboxSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::Gearbox ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines);
        static constexpr uint32_t _MaximumEngineSourceOwnerHeapSize =
                                        ( sizeof( HamJet::Models::SystemModels::AVX3::Engine ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines );
        static constexpr uint32_t _MaximumJetSteeringSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::JetSteering ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines);
        static constexpr uint32_t _MaximumJetReverseSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::JetReverse ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines);
        static constexpr uint32_t _MaximumFFSControllerSourceOwnerHeapSize =
                                        ( sizeof( HamJet::Models::SystemModels::AVX3::FFSController ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines );
        static constexpr uint32_t _MaximumAreaSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::Area ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumAreas);
        static constexpr uint32_t _MaximumControlStationSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::ControlStation ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumControlStations);
        static constexpr uint32_t _MaximumEngineeringStationSourceOwnerHeapSize =
                                        ( sizeof( HamJet::Models::SystemModels::AVX3::EngineeringStation ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumEngineeringStations );
        // A complete External Control Interface comprises:
        //  a Control Station; an Operating Position (complete with HMI);
        //  a Standard Control Set with 2 Dual Inputs; a Three-Axis Control Set; a Targeted Control Set; and a Navigation Control Set.
        static constexpr uint32_t _MaximumExternalControlInterfaceSourceOwnerHeapSize =
                                        ( ( sizeof( HamJet::Models::SystemModels::AVX3::ControlStation ) +
                                            sizeof( HamJet::Models::SystemModels::AVX3::OperatingPosition ) +
                                            sizeof( HamJet::Models::SystemModels::AVX3::OperatorHMI ) +
                                            sizeof( HamJet::Models::SystemModels::AVX3::StandardControlSet ) +
                                            ( sizeof( HamJet::Models::SystemModels::AVX3::DualInput ) * 2 ) +
                                            sizeof( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet ) +
                                            sizeof( HamJet::Models::SystemModels::AVX3::TargetedControlSet ) +
                                            sizeof( HamJet::Models::SystemModels::AVX3::NavigationControlSet ) )  *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumExternalControlInterfaces );
        static constexpr uint32_t _MaximumSharedGearboxInputSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::SharedGearboxInput ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumBackupControlSets);
        // NOTE: These EXCLUDE allowance for External Control Interfaces - if you care about them, add space separately...
        static constexpr uint32_t _MaximumOperatingPositionSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::OperatingPosition ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumOperatingPositions);
        static constexpr uint32_t _MaximumOperatorHMISourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::OperatorHMI ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumOperatorHMIs);
        static constexpr uint32_t _MaximumNotificationIndicatorSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::NotificationIndicator ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNotificationIndicators);
        static constexpr uint32_t _MaximumAssociatedOperatorHMISourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::OperatorHMI ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumAssociatedOperatorHMIs);
        static constexpr uint32_t _MaximumEngineerHMISourceOwnerHeapSize =
                                        ( sizeof( HamJet::Models::SystemModels::AVX3::EngineerHMI ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumEngineerHMIs );
        static constexpr uint32_t _MaximumStandardControlSetSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::StandardControlSet ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumStandardControlSets);
        static constexpr uint32_t _MaximumDualInputSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::DualInput ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumDLUs);
        static constexpr uint32_t _MaximumThreeAxisControlSetSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumThreeAxisControlSets);
        // This is usually wrapped-up into the '_MaximumExternalControlInterfaceSourceOwnerHeapSize'...
        static constexpr uint32_t _MaximumTargetedControlSetSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::TargetedControlSet ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumTargetedControlSets);
        static constexpr uint32_t _MaximumRemoteControllerSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::RemoteController ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers);
        static constexpr uint32_t _MaximumRemoteDemandControllerSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::RemoteDemandController ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers);
        static constexpr uint32_t _MaximumAutopilotControllerSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::AutopilotController ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers);
        static constexpr uint32_t _MaximumRemoteErrorControllerSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::RemoteErrorController ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers);
        static constexpr uint32_t _MaximumRemoteNotificationControllerSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::RemoteNotificationController ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers);
        static constexpr uint32_t _MaximumRemoteUnitMonitorSourceOwnerHeapSize =
                                        ( sizeof( HamJet::Models::SystemModels::AVX3::RemoteUnitMonitor ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers );
        static constexpr uint32_t _MaximumCombinedUnitMonitorSourceOwnerHeapSize =
                                        ( sizeof( HamJet::Models::SystemModels::AVX3::CombinedUnitMonitor ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers );
        static constexpr uint32_t _MaximumAdvancedControllerSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::AdvancedController ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumAdvancedControllers);
        static constexpr uint32_t _MaximumAutopilotSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::Autopilot ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumAutopilots);
        static constexpr uint32_t _MaximumVesselIOExpanderSourceOwnerHeapSize =
                                        ( sizeof( HamJet::Models::SystemModels::AVX3::VesselIOExpander ) *
                                          HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumVesselIOExpanders );
        static constexpr uint32_t _MaximumSupportInterfaceSourceOwnerHeapSize =
                                        (sizeof( HamJet::Models::SystemModels::AVX3::SupportInterface ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumSupportInterfaces);
        static constexpr uint32_t _MaximumRemoteNetworkExtenderSourceOwnerHeapSize =
                                        ( sizeof( HamJet::Models::SystemModels::AVX3::RemoteNetworkExtender ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteNetworkExtenders );
        static constexpr uint32_t _MaximumCrossBusUnitMonitorSourceOwnerHeapSize =
                                        ( sizeof( HamJet::Models::SystemModels::AVX3::CrossBusUnitMonitor ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteNetworkExtenders );
        // An Electrical System Interface consists of one or two Electrical Systems
        // Note that this does not include the size of any optional Energy Storage Systems -
        // that is counted separately as _MaximumEnergyStorageSystemSourceOwnerHeapSize
        static constexpr uint32_t _MaximumElectricalSystemInterfaceSourceOwnerHeapSize =
                                        ( ( sizeof( HamJet::Models::SystemModels::AVX3::ElectricalSystemInterface ) +
                                            ( sizeof( HamJet::Models::SystemModels::AVX3::ElectricalSystem ) *
                                              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystemsPerElectricalSystemInterface ) ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystemInterfaces );
        static constexpr uint32_t _MaximumEnergyStorageSystemSourceOwnerHeapSize =
                                        ( sizeof( HamJet::Models::SystemModels::AVX3::EnergyStorageSystem ) *
                                          HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystemInterfaces *
                                          HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystemsPerElectricalSystemInterface );
        static constexpr uint32_t _MaximumElectricMachineInterfaceSourceOwnerHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::ElectricMachineInterface ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricMachineInterfacesPerPropulsionLine *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines );
        static constexpr uint32_t _MaximumElectricalSystemErrorControllerSourceOwnerHeapSize =
                                        ( sizeof( HamJet::Models::SystemModels::AVX3::ElectricalSystemErrorController ) *
                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystemInterfaces );
        static constexpr uint32_t _MaximumRemoteElectricalSystemControllerSourceOwnerHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::ElectricalSystemController ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteElectricalSystemControllers );
        static constexpr uint32_t _MaximumAggregatedElectricalSystemSourceOwnerHeapSize =
            ( ( sizeof( HamJet::Models::SystemModels::AVX3::ElectricalSystem ) +
                sizeof( HamJet::Models::SystemModels::AVX3::EnergyStorageSystem ) ) *
              HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControllers );
        // Some Models can either build a set of Remote ElectricalSystemControllers, or a PropulsionLine ElectricalSystemController,
        // depending on Binding:
        static constexpr uint32_t _MaximumElectricalSystemControllerSourceOwnerHeapSize =
            ( sizeof( HamJet::Models::SystemModels::AVX3::ElectricalSystemController ) *
              HamJet::Data::Utilities::Maximum( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteElectricalSystemControllers,
                                                HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLineElectricalSystemControllers ) );

    private:
        /// Find an already allocated DualInput with the matching unitGUID
        /// Returns nullptr if no matching DualInput is found.
        ///
        HamJet::Models::SystemModels::AVX3::DualInput* FindSharedDualInput( HamJet::Types::HJTypes::GUID28 unitGUID );
        /// Clear the contained System Model, and reclaim everything it acquired back into the
        /// Source and Source Owner Heaps.
        /// Doesn't have to do ANYTHING else - everything is constructed from NEW every time.
        /// This is *private* as derived classes must implement it, but should call Clear()
        /// which will call this method.
        ///
        virtual void ClearModel() = 0;

        static inline HamJet::Comms::Network::NetworkPortReference _internalNetworks = HamJet::Comms::Network::NetworkService::NetworkNone;
    };
}
