/// Remote Vessel Control.
/// Owns Sources for Remote Controller; and is bound to a Vessel Control Unit.
/// Also serves as a bound parent for all other Remote Controller Source Owners.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3SystemModel/Layout/ControlSetContext.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Memory/Heap.h"
#include "HJNetworkComms/NetworkPort.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;
    class SystemModel;
    class RemoteControlSet;
    class ControlStation;
    class RemoteDemandController;
    class AutopilotController;
    class RemoteErrorController;
    class RemoteNotificationController;
    class RemoteUnitMonitor;
    class CombinedUnitMonitor;
    class ElectricalSystemController;
    class EnergyStorageSystem;
    class ElectricalSystem;


    /// Collection of Notification Level related Sources
    /// Grouped together so they can be added or left out as a group
    struct RemoteNotificationLevelSources
    {
        explicit RemoteNotificationLevelSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<bool> AlarmPresent;
        GroupedAutoSource<bool> WarningPresent;
        GroupedAutoSource<bool> CautionPresent;
    };

    /// Collection of Control Mode related Sources
    /// Grouped together so they can be added or left out as a group
    struct ControlModeSources
    {
        explicit ControlModeSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::ControlMode> ControlMode;
        GroupedAutoSource<HamJet::Types::HJTypes::ControlAction> ControlAction;
    };

    struct VesselPowerModeSources
    {
        explicit VesselPowerModeSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::AVX3Types::VesselPowerMode> VesselPowerMode;
        GroupedAutoSource<bool> InHybridAutomatic;
        GroupedAutoSource<uint8_t> PowerModeSequence;
    };

    struct RemoteAvailabilitySources
    {
        explicit RemoteAvailabilitySources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<bool> StationKeepingIsAvailable;
        GroupedAutoSource<bool> VirtualAnchorIsAvailable;
        GroupedAutoSource<bool> HeadingAndVelocityIsAvailable;
        GroupedAutoSource<bool> PropulsionLinesAreAvailable;
        GroupedAutoSource<bool> NightVisionModeIsAvailable;
    };

    struct RemoteHybridAvailabilitySources
    {
        explicit RemoteHybridAvailabilitySources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<bool> HybridAutomaticIsAvailable;
        GroupedAutoSource<bool> HybridElectricIsAvailable;
        GroupedAutoSource<bool> HybridBoostIsAvailable;
        GroupedAutoSource<bool> HybridDieselIsAvailable;
        GroupedAutoSource<bool> HybridGenerationIsAvailable;
    };

    struct RemoteElectricalSystemControlAvailabilitySources
    {
        explicit RemoteElectricalSystemControlAvailabilitySources( AVX3PotentialSourceData& groupedSourceData );

        static constexpr uint32_t ElectricalSystemCount = SystemConstraints::MaximumElectricalSystems;

        GroupedAutoSource<bool> ShoreChargingStartIsAvailable;
        GroupedAutoSource<bool> ShoreChargingStopIsAvailable;

        GroupedAutoSource<bool> ElectricalSystemStopIsAvailable[ElectricalSystemCount];
        GroupedAutoSource<bool> ElectricalSystemSwitchboardStartIsAvailable[ElectricalSystemCount];
        GroupedAutoSource<bool> ElectricalSystemGensetStartIsAvailable[ElectricalSystemCount];
        GroupedAutoSource<bool> BeginGensetWarmUpIsAvailable[ElectricalSystemCount];
        GroupedAutoSource<bool> CancelGensetWarmUpIsAvailable[ElectricalSystemCount];
    };

    struct VesselStatusSources
    {
        explicit VesselStatusSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::AVX3Types::RegistrationStatus> RegistrationStatus;
    };


    /// Remote Vessel Control.
    /// Owns Sources for Remote Controller; and is bound to a Vessel Control Unit.
    /// Also serves as a bound parent for all other Remote Controller Source Owners.
    ///
    class RemoteController : public SystemFunction
    {
    public:
        RemoteController();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        void EnableDisableControlMethodDependentSources( HamJet::Types::HJTypes::ControlMethod method );


        // Properties
        // -- None --

        // Sources
        // NOTE that the SyncCount Source is not publicly available - it's not meant to be used in Node Apps.
        // All it's for is triggering the FeedbackSync and DemandSync.
        void AddSyncCountSource( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfSyncCountSource = sizeof( GroupedAutoSource<uint8_t> );

        Source<bool>& AlarmPresent();
        Source<bool>& WarningPresent();
        Source<bool>& CautionPresent();
        void AddRemoteNotificationLevelSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfRemoteNotificationLevelSources = sizeof( RemoteNotificationLevelSources );

        Source<HamJet::Types::HJTypes::ControlMode>& ControlMode();
        Source<HamJet::Types::HJTypes::ControlAction>& ControlAction();
        void AddControlModeSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfControlModeSources = sizeof( ControlModeSources );

        Source<HamJet::Types::HJTypes::ControlMethod>& ControlMethod();
        void AddControlMethodSource( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfControlMethodSource = sizeof( GroupedAutoSource<HamJet::Types::HJTypes::ControlMethod> );

        Source<HamJet::Types::AVX3Types::VesselPowerMode>& VesselPowerMode();
        Source<bool>& InHybridAutomatic();
        Source<uint8_t>& PowerModeSequence();
        void AddVesselPowerModeSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfVesselPowerModeSources = sizeof( VesselPowerModeSources );

        Source<bool>& TakeControlAvailable();
        void AddTakeControlAvailableSource( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfTakeControlAvailableSource = sizeof( GroupedAutoSource<bool> );

        Source<uint8_t>& DPxIsAllowedFlags() const;
        void AddDPxIsAllowedFlagsSource( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfDPxIsAllowedFlagsSource = sizeof( GroupedAutoSource<uint8_t> );

        Source<bool>& StationKeepingIsAvailable();
        Source<bool>& VirtualAnchorIsAvailable();
        Source<bool>& HeadingAndVelocityIsAvailable();
        Source<bool>& PropulsionLinesAreAvailable();
        Source<bool>& NightVisionModeIsAvailable();

        void AddRemoteAvailabilitySources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfRemoteAvailabilitySources = sizeof( RemoteAvailabilitySources );

        Source<bool>& HybridAutomaticIsAvailable();
        Source<bool>& HybridElectricIsAvailable();
        Source<bool>& HybridBoostIsAvailable();
        Source<bool>& HybridDieselIsAvailable();
        Source<bool>& HybridGenerationIsAvailable();

        void AddRemoteHybridAvailabilitySources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfRemoteHybridAvailabilitySources = sizeof( RemoteHybridAvailabilitySources );

        const Source<bool>& ShoreChargingStartIsAvailable() const;
        const Source<bool>& ShoreChargingStopIsAvailable() const;
        const Source<bool>& ElectricalSystemStopIsAvailable( uint32_t index ) const;
        const Source<bool>& ElectricalSystemSwitchboardStartIsAvailable( uint32_t index ) const;
        const Source<bool>& ElectricalSystemGensetStartIsAvailable( uint32_t index ) const;
        const Source<bool>& BeginGensetWarmUpIsAvailable( uint32_t index ) const;
        const Source<bool>& CancelGensetWarmUpIsAvailable( uint32_t index ) const;

        void AddRemoteElectricalSystemControlAvailabilitySources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfRemoteElectricalSystemControlAvailabilitySources = sizeof( RemoteElectricalSystemControlAvailabilitySources );

        Source<HamJet::Types::AVX3Types::RegistrationStatus>& RegistrationStatus();
        void AddVesselStatusSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfVesselStatusSources = sizeof( VesselStatusSources );

        Source<bool>& ControlTransferLocked();
        void AddControlTransferLockedSource( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfControlTransferLockedSource = sizeof( GroupedAutoSource<bool> );

        Source<SystemModels::AVX3::ControlSetContext>& InControlSetContext();
        void AddInControlSetContextSource( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfInControlSetContextSource = sizeof( GroupedAutoSource<SystemModels::AVX3::ControlSetContext> );

        Source<HamJet::Types::HJTypes::UnityScalar>& ThrustScalingFactor();
        void AddThrustScalingFactorSource( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfThrustScalingFactorSource = sizeof( AutoSource<HamJet::Types::HJTypes::UnityScalar> );

        Source<bool>& AutomaticShaftEngagementEnabled() const;
        void AddAutomaticShaftEngagementEnabledSource( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfAutomaticShaftEngagementEnabledSource = sizeof( GroupedAutoSource<bool> );

        // Note this Source function MAY return 'nullptr' if 'areaIndex' is invalid!
        Source<HamJet::Types::HJTypes::IlluminationLevel>* AreaIlluminationLevel( uint_fast8_t areaIndex );
        void AddAreaIlluminationLevelSource( HamJet::RTE::Memory::Heap& sourceHeap, uint_fast8_t areaIndex );
        static const uint32_t SizeOfAreaIlluminationLevelSource = sizeof( GroupedAutoSource<HamJet::Types::HJTypes::IlluminationLevel> );

        // This Source is MANDATORY - no need to Add it
        const Source<bool>& VesselIndicationIsEnabled() const { return _vesselIndicationIsEnabled; }

        // NOTE: This does not quite add *ALL* Optional Sources - we exclude some rarely-used specialist Sources...
        void AddAllOptionalSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfAllOptionalSources =
            SizeOfSyncCountSource + SizeOfRemoteNotificationLevelSources + SizeOfControlModeSources +
            SizeOfControlMethodSource + SizeOfVesselPowerModeSources + SizeOfTakeControlAvailableSource +
            SizeOfRemoteAvailabilitySources + SizeOfRemoteHybridAvailabilitySources + SizeOfVesselStatusSources +
            SizeOfControlTransferLockedSource + SizeOfInControlSetContextSource + SizeOfThrustScalingFactorSource +
            ( SizeOfAreaIlluminationLevelSource * SystemConstraints::MaximumAreas );

        // Model
        void SetParentSystem( SystemModel& parentSystem );
        SystemModel* ParentSystem() const { return _pparentSystem; }

        // Linked Source Owners
        void LinkSourceOwner( AVX3::RemoteDemandController& remoteDemandController );
        AVX3::RemoteDemandController* RemoteDemandController() const { return _premoteDemandController; }

        void LinkSourceOwner( AVX3::AutopilotController& autopilotController );
        AVX3::AutopilotController* AutopilotController() const { return _pautopilotController; }

        void LinkSourceOwner( AVX3::RemoteErrorController& remoteErrorController );
        AVX3::RemoteErrorController* RemoteErrorController() const { return _premoteErrorController; }

        void LinkSourceOwner( AVX3::RemoteNotificationController& remoteNotificationController );
        AVX3::RemoteNotificationController* RemoteNotificationController() const { return _premoteNotificationController; }

        void LinkSourceOwner( AVX3::RemoteUnitMonitor& remoteUnitMonitor );
        AVX3::RemoteUnitMonitor* RemoteUnitMonitor() const { return _premoteUnitMonitor; }

        void LinkSourceOwner( AVX3::CombinedUnitMonitor& combinedUnitMonitor );
        AVX3::CombinedUnitMonitor* CombinedUnitMonitor() const { return _pcombinedUnitMonitor; }

        void LinkSourceOwner( AVX3::ElectricalSystemController& electricalSystemController );
        AVX3::ElectricalSystemController* ElectricalSystemController() const { return _pelectricalSystemController; }

        // The aggregated status of all the Electrical Systems on the vessel
        // This is modelled as an ElectricalSystem
        void LinkSourceOwner( AVX3::ElectricalSystem& electricalSystem );
        AVX3::ElectricalSystem* AggregatedElectricalSystem() const { return _paggregatedElectricalSystem; }


        /// Get the currently in-control Remote Control Set
        /// Will be nullptr if no RemoteControlSet is in-control or if the state is unknown
        ///
        RemoteControlSet* RemoteControlSetInControl() { return _pcontrolSetInControl; }

        /// Get the Control Station currently in-control
        /// Will be nullptr if no RemoteControlSet is in-control or if the state is unknown
        ///
        ControlStation* ControlStationInControl() { return _pcontrolStationInControl; }


        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update ControlSync-related Sources by processing ControlSync messages
        /// (expected from Vessel Control Nodes)
        /// Will also update the SyncCount (if it has been added) and Trigger FeedbackSync / DemandSync as necessary
        static void UpdateControlSyncSources( const HamJet::Protocols::AVX3Protocol::ControlSync& message,
                                              AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        /// Update ThrustScalingFactor Sources by processing VesselVectorControlCapability messages
        /// (expected from Vessel Control Nodes)
        static void UpdateThrustScalingFactor( const HamJet::Protocols::AVX3Protocol::VesselVectorControlCapability& message,
                                               AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        /// Update AreaIllumination Sources by processing AreaIllumination messages
        /// (expected from Vessel Control Nodes)
        static void UpdateAreaIllumination( const HamJet::Protocols::AVX3Protocol::AreaIllumination& message,
                                            AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        /// Update 'Enable' state of Sources by processing LeadershipStatus messages
        /// (expected from Vessel Control Nodes)
        /// Used to disable sources from Vessel Control Units that aren't Active/Standdown and aren't sending source messages
        static void EnableDisableLeadershipDependentSources( const HamJet::Protocols::AVX3Protocol::LeadershipStatus& message,
                                                             AVX3::Node* psourceNode );

        /// Update Remote Availability Sources by processing RemoteAvailabilityIndication messages
        /// (expected from Vessel Control Nodes)
        static void UpdateRemoteAvailabilitySources( const HamJet::Protocols::AVX3Protocol::RemoteAvailabilityIndication& message,
                                                     AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        /// Update Vessel Status Sources by processing VesselStatus messages
        /// (expected from Vessel Control Nodes)
        static void UpdateVesselStatusSources( const HamJet::Protocols::AVX3Protocol::VesselStatus& message,
                                               AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

    private:
        /// Update the in-control Remote Control Set and/or the Control Station in-control given
        /// the Control Set Context in-control (indices & Type).
        /// Automatically Updates the RemoteControlSet Expiry Times to match the new status.
        ///
        void UpdateControlSetInControl( const ControlSetContext& inControlSetContext );

        // Triggers

        /// Indicates, to any handlers, that it is time to send 'Demand' messages
        /// This is called on even Sync Counts, when the Sync Count source has been updated
        ///
        /// @attribute Trigger(DemandSync, Function)
        ///
        static void DemandSync( RemoteController& remoteController );

        /// Indicates, to any handlers, that it is time to send 'Feedback' messages
        /// This is called on odd Sync Counts, when the Sync Count source has been updated
        ///
        /// @attribute Trigger(FeedbackSync, Function)
        ///
        static void FeedbackSync( RemoteController& remoteController );

        /// Indicates, to any handlers, that the TakeControlAvailability source has been updated, or has been 'Ticked'
        ///
        /// @attribute Trigger(TakeControlAvailableUpdated, Function)
        ///
        static void TakeControlAvailableUpdated( RemoteController& remoteController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the RemoteAvailability source has been updated, or has been 'Ticked'
        ///
        /// @attribute Trigger(RemoteAvailabilityUpdated, Function)
        ///
        static void RemoteAvailabilityUpdated( RemoteController& remoteController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the RemoteHybridAvailability source has been updated, or has been 'Ticked'
        ///
        /// @attribute Trigger(RemoteHybridAvailabilityUpdated, Function)
        ///
        static void RemoteHybridAvailabilityUpdated( RemoteController& remoteController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the RemoteShoreChargingAvailability source has been updated, or has been 'Ticked'
        ///
        /// @attribute Trigger(RemoteElectricalSystemControlAvailabilityUpdated, Function)
        ///
        static void RemoteElectricalSystemControlAvailabilityUpdated( RemoteController& remoteController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the VesselStatus source has been updated, or has been 'Ticked'
        ///
        /// @attribute Trigger(VesselStatusUpdated, Function)
        ///
        static void VesselStatusUpdated( RemoteController& remoteController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the In-Control Set source has been updated, or has been 'Ticked'
        ///
        /// @attribute Trigger(InControlSetUpdated, Function)
        ///
        static void InControlSetUpdated( RemoteController& remoteController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the DPx Is Allowed Flags source has been updated, or has been 'Ticked'
        ///
        /// @attribute Trigger(DPxIsAllowedFlagsUpdated, Function)
        ///
        static void DPxIsAllowedFlagsUpdated( RemoteController& remoteController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the ControlTransferLocked source has been updated, or has been 'Ticked'
        ///
        /// @attribute Trigger(ControlTransferLockedUpdated, Function)
        ///
        static void ControlTransferLockedUpdated( RemoteController& remoteController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Notification Level (Alarm, Warning, Caution Present) sources have
        /// been updated, or have been 'Ticked'
        ///
        /// @attribute Trigger(RemoteNotificationLevelUpdated, Function)
        ///
        static void RemoteNotificationLevelUpdated( RemoteController& remoteController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Illumination source has been updated, or has been 'Ticked'
        ///
        /// @attribute Trigger(AreaIlluminationUpdated, Function)
        ///
        static void AreaIlluminationUpdated( RemoteController& remoteController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the LampTest sources have been updated, or have been 'Ticked'
        ///
        /// @attribute Trigger(LampTestsUpdated, Function)
        ///
        static void LampTestsUpdated( RemoteController& remoteController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Control Mode and/or Action sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(ControlModeAndActionUpdated, Function)
        ///
        static void ControlModeAndActionUpdated( RemoteController& remoteController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Control Method source has been updated,
        /// or has been 'Ticked'
        ///
        /// @attribute Trigger(ControlMethodUpdated, Function)
        ///
        static void ControlMethodUpdated( RemoteController& remoteController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Thrust Scaling Factor source has been updated,
        /// or has been 'Ticked'
        ///
        /// @attribute Trigger(ThrustScalingFactorUpdated, Function)
        ///
        static void ThrustScalingFactorUpdated( RemoteController& remoteController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Automatic Shaft Engagement Enabled source has been updated,
        /// or has been 'Ticked'
        ///
        /// @attribute Trigger(AutomaticShaftEngagementEnabledUpdated, Function)
        ///
        static void AutomaticShaftEngagementEnabledUpdated( RemoteController& remoteController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Power Mode source has been updated,
        /// or has been 'Ticked'
        ///
        /// @attribute Trigger(VesselPowerModeUpdated, Function)
        ///
        static void VesselPowerModeUpdated( RemoteController& remoteController, const SourceEvents& eventFlags );

        // Properties
        // -- None --

        // Sources
        AVX3PotentialSourceData _controlSyncGroupData;
        GroupedAutoSource<uint8_t>* _psyncCount;
        RemoteNotificationLevelSources* _premoteNotificationLevelSources;
        ControlModeSources* _pcontrolModeSources;
        GroupedAutoSource<HamJet::Types::HJTypes::ControlMethod>* _pcontrolMethod;

        GroupedAutoSource<bool>* _ptakeControlAvailable;
        GroupedAutoSource<bool>* _pcontrolTransferLocked;
        GroupedAutoSource<SystemModels::AVX3::ControlSetContext>* _pinControlSetContext;
        GroupedAutoSource<uint8_t>* _pdpxIsAllowedFlags;

        VesselPowerModeSources* _pvesselPowerModeSources;

        AVX3PotentialSourceData _remoteAvailabilityGroupData;
        RemoteAvailabilitySources* _premoteAvailabilitySources;
        RemoteHybridAvailabilitySources* _premoteHybridAvailabilitySources;
        RemoteElectricalSystemControlAvailabilitySources* _premoteElectricalSystemControlAvailabilitySources;

        AVX3PotentialSourceData _vesselStatusGroupData;
        VesselStatusSources* _pvesselStatusSources;

        AutoSource<HamJet::Types::HJTypes::UnityScalar>* _pthrustScalingFactor;

        GroupedAutoSource<bool>* _pautomaticShaftEngagementEnabled;

        AVX3PotentialSourceData _illuminationGroupData;
        GroupedAutoSource<HamJet::Types::HJTypes::IlluminationLevel>* _pareaIlluminationLevels[SystemConstraints::MaximumAreas];
        GroupedAutoSource<bool> _vesselIndicationIsEnabled;


        // Model
        SystemModel* _pparentSystem;
        // Remote Control Set currently In-Control
        RemoteControlSet* _pcontrolSetInControl;
        // Control Station currently In-Control
        ControlStation* _pcontrolStationInControl;

        // Linked Source Owners
        AVX3::RemoteDemandController* _premoteDemandController;
        AVX3::AutopilotController* _pautopilotController;
        AVX3::RemoteErrorController* _premoteErrorController;
        AVX3::RemoteNotificationController* _premoteNotificationController;
        AVX3::RemoteUnitMonitor* _premoteUnitMonitor;
        AVX3::CombinedUnitMonitor* _pcombinedUnitMonitor;
        AVX3::ElectricalSystemController* _pelectricalSystemController;
        AVX3::ElectricalSystem* _paggregatedElectricalSystem;
    };

}
// namespace HamJet::Models::SystemModels::AVX3
