/// Remote Demand Controller.
/// Owns Sources for Remote Demand Control of Propulsion-Lines; and is bound to a Vessel Controller via
/// a link to a RemoteController.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Memory/Heap.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;

    /// Collection of Common Remote Demand Sources
    /// Grouped together so they can be added or left out as a group
    /// NOTE: There is ONLY 1 of each of these for ALL PropulsionLineLocations.
    /// We can get away with it as even tho' they arrive in a per-Propulsion-Line message,
    /// the Vessel Controller sets ALL messages to the same value - it will either "Request Remote"
    /// for ALL Propulsion-Lines, or NONE of them; and Minimum Throttle is the same for ALL
    /// Propulsion-Lines.
    /// We can use that to our advantage and only have ONE of these...
    struct CommonRemoteDemandSources
    {
        CommonRemoteDemandSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<bool> RemoteBackupControllerIsActive[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageUnipolar> RemoteMinimumThrottle;
        GroupedAutoSource<bool> ControlInputAtZeroSpeedPosition[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
    };

    /// Collection of Remote Gearbox Demand Sources
    /// Grouped together so they can be added or left out as a group
    struct RemoteGearboxDemandSources
    {
        RemoteGearboxDemandSources( uint16_t timeout, uint16_t overtime );

        AutoSource<HamJet::Types::HJTypes::GearboxState> RemoteGearboxDemand[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
    };

    /// Collection of Remote Direct-Surface Demand related Sources
    /// Grouped together so they can be added or left out as a group
    struct RemoteDirectSurfaceDemandSources
    {
        RemoteDirectSurfaceDemandSources( AVX3PotentialSourceData (&groupedSourceData)[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines] );

        GroupedAutoSource<HamJet::Types::HJTypes::PercentageBipolar> RemoteSteeringDemand[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageBipolar> RemoteReverseDemand[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageUnipolar> RemoteThrottleDemand[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
        GroupedAutoSource<bool> RemoteApplySteeringRamp[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
        GroupedAutoSource<bool> RemoteApplyReverseRamp[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
        GroupedAutoSource<bool> RemoteApplyThrottleRamp[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
    };

    /// Collection of Remote Vectored Demand related Sources
    /// Grouped together so they can be added or left out as a group
    struct RemoteVectoredDemandSources
    {
        RemoteVectoredDemandSources( AVX3PotentialSourceData( &groupedSourceData )[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines] );

        GroupedAutoSource<HamJet::Types::HJTypes::PercentageBipolar> RemoteXDemand[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageBipolar> RemoteYDemand[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
        // PENDING: FiFi: PENDING: BT: Merge
        // This is borrowed from BowThruster to do throttle ramp under Vector Control
        // This can be removed/renamed when merge with BT.
        GroupedAutoSource<bool> RemoteApplyThrottleRamp[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
    };

    /// Collection of Backup Propulsion Demand related Sources
    /// Grouped together so they can be added or left out as a group
    struct BackupPropulsionDemandSources
    {
        BackupPropulsionDemandSources( AVX3PotentialSourceData( &groupedSourceData )[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines] );

        GroupedAutoSource<HamJet::Types::HJTypes::IncDec> SteeringDemand[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
        GroupedAutoSource<HamJet::Types::HJTypes::IncDec> ReverseDemand[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
        GroupedAutoSource<HamJet::Types::HJTypes::IncDec> ThrottleDemand[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> ThrottleIncrementDemand[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> ThrottleDecrementDemand[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
    };

    struct RemoteBackupOpenLoopControlSources
    {
        RemoteBackupOpenLoopControlSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<bool> RemoteBackupSteeringInOpenLoop;
        GroupedAutoSource<bool> RemoteBackupReverseInOpenLoop;
    };

    struct FiFiDemandSources
    {
        FiFiDemandSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<bool> FiFiAllowed[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
        GroupedAutoSource<bool> RequestingFiFi[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageShorter> FiFiControlSetThrottleDemand[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
    };

    /// Remote Demand Controller.
    /// Owns Sources for Remote Demand Control of Propulsion-Lines; and is bound to a Vessel Controller via
    /// a link to a RemoteController.
    ///
    class RemoteDemandController : public ChildSystemFunction<RemoteController>
    {
    public:
        RemoteDemandController();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

        /// Note that this also wipes out the memory of the common remote demand sources
        ///
        void EnableDisableControlMethodDependentSources( HamJet::Types::HJTypes::ControlMethod method );

        void EnableDisableRemoteBackupControlDependentSources();

        // Properties
        // Use this function before obtaining Sources by Location - using an invalid Location
        // for the below functions will result in a _TRACE_ASSERT_()
        static bool LocationIsValid( HamJet::Types::HJTypes::PropulsionLineLocation location );

        // Sources
        Source<bool>& RemoteBackupControllerIsActive( HamJet::Types::HJTypes::PropulsionLineLocation location );
        Source<HamJet::Types::HJTypes::PercentageUnipolar>& RemoteMinimumThrottle();
        Source<bool>& ControlInputAtZeroSpeedPosition( HamJet::Types::HJTypes::PropulsionLineLocation location );
        void AddCommonRemoteSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfCommonRemoteSources = sizeof( CommonRemoteDemandSources );

        // NOTE: Using an invalid Location for ANY of these will result in a _TRACE_ASSERT_()

        Source<HamJet::Types::HJTypes::GearboxState>& RemoteGearboxDemand( HamJet::Types::HJTypes::PropulsionLineLocation location );
        void AddRemoteGearboxDemandSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfRemoteGearboxDemandSources = sizeof( RemoteGearboxDemandSources );

        Source<HamJet::Types::HJTypes::PercentageBipolar>& RemoteSteeringDemand( HamJet::Types::HJTypes::PropulsionLineLocation location );
        Source<HamJet::Types::HJTypes::PercentageBipolar>& RemoteReverseDemand( HamJet::Types::HJTypes::PropulsionLineLocation location );
        Source<HamJet::Types::HJTypes::PercentageUnipolar>& RemoteThrottleDemand( HamJet::Types::HJTypes::PropulsionLineLocation location );
        Source<bool>& RemoteApplySteeringRamp( HamJet::Types::HJTypes::PropulsionLineLocation location );
        Source<bool>& RemoteApplyReverseRamp( HamJet::Types::HJTypes::PropulsionLineLocation location );
        Source<bool>& RemoteApplyThrottleRamp( HamJet::Types::HJTypes::PropulsionLineLocation location );
        void AddRemoteDirectSurfaceDemandSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfRemoteDirectSurfaceDemandSources = sizeof( RemoteDirectSurfaceDemandSources );

        Source<HamJet::Types::HJTypes::PercentageBipolar>& RemoteXDemand( HamJet::Types::HJTypes::PropulsionLineLocation location );
        Source<HamJet::Types::HJTypes::PercentageBipolar>& RemoteYDemand( HamJet::Types::HJTypes::PropulsionLineLocation location );
        Source<bool>& RemoteApplyVectorThrottleRamp( HamJet::Types::HJTypes::PropulsionLineLocation location );
        void AddRemoteVectoredDemandSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfRemoteVectoredDemandSources = sizeof( RemoteVectoredDemandSources );

        Source<HamJet::Types::HJTypes::IncDec>& BackupSteeringDemand( HamJet::Types::HJTypes::PropulsionLineLocation location );
        Source<HamJet::Types::HJTypes::IncDec>& BackupReverseDemand( HamJet::Types::HJTypes::PropulsionLineLocation location );
        Source<HamJet::Types::HJTypes::IncDec>& BackupThrottleDemand( HamJet::Types::HJTypes::PropulsionLineLocation location );
        Source<HamJet::Types::HJTypes::Discrete>& BackupThrottleIncrementDemand( HamJet::Types::HJTypes::PropulsionLineLocation location );
        Source<HamJet::Types::HJTypes::Discrete>& BackupThrottleDecrementDemand( HamJet::Types::HJTypes::PropulsionLineLocation location );
        void AddBackupPropulsionDemandSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfBackupPropulsionDemandSources = sizeof( BackupPropulsionDemandSources );

        Source<bool>& RemoteBackupSteeringInOpenLoop();
        Source<bool>& RemoteBackupReverseInOpenLoop();
        void AddRemoteBackupOpenLoopControlSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfRemoteBackupOpenLoopControlSources = sizeof( RemoteBackupOpenLoopControlSources );

        const Source<bool>& FiFiAllowed( HamJet::Types::HJTypes::PropulsionLineLocation location );
        const Source<bool>& RequestingFiFi( HamJet::Types::HJTypes::PropulsionLineLocation location );
        const Source<HamJet::Types::HJTypes::PercentageShorter>& FiFiControlSetThrottleDemand( HamJet::Types::HJTypes::PropulsionLineLocation location );
        void AddFiFiDemandSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfFiFiDemandSources = sizeof( FiFiDemandSources );

        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update Remote Demand-related Sources by processing RemotePropulsionDemand messages
        /// (expected from VCUControl/CCUControl Nodes)
        static void UpdateRemoteDemandSources( const HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand& message,
                AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        /// Update Remote Demand-related Sources by processing RemotePropulsionVectorDemand messages
        /// (expected from VCUControl/CCUControl Nodes)
        static void UpdateRemoteDemandSources( const HamJet::Protocols::AVX3Protocol::RemotePropulsionVectorDemand& message,
                AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        /// Update Backup Demand-related Sources by processing BackupPropulsionDemand messages
        /// (expected from CCUControl Nodes)
        static void UpdateBackupPropulsionDemandSources( const HamJet::Protocols::AVX3Protocol::BackupPropulsionDemand& message,
                                                         AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        /// Update Remote Backup Open Loop Control-related Sources by processing VesselControlStatus messages
        /// (expected from CCUControl Nodes)
        static void UpdateRemoteBackupOpenLoopControlSources( const HamJet::Protocols::AVX3Protocol::VesselControlStatus& message,
                                                              AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

        /// Update sources by processing FiFiDemand message
        static void Update( const HamJet::Protocols::AVX3Protocol::FiFiDemand& message,
                            AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

    private:
        // Triggers

        /// Indicates, to any handlers, that the Remote Common Demand sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(RemoteCommonDemandUpdated, Function)
        ///
        static void RemoteCommonDemandUpdated( RemoteDemandController& remoteDemandController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Remote Backup Control sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(RemoteBackupControlUpdated, Function)
        ///
        static void RemoteBackupControlUpdated( RemoteDemandController& remoteDemandController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Remote Gearbox Demand sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(RemoteGearboxDemandUpdated, Function)
        ///
        static void RemoteGearboxDemandUpdated( RemoteDemandController& remoteDemandController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Remote Propulsion Demand sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(RemotePropulsionDemandUpdated, Function)
        ///
        static void RemotePropulsionDemandUpdated( RemoteDemandController& remoteDemandController, const SourceEvents& eventFlags );


        // Helper method for the two UpdateRemoteDemandSources() ... updates the sources common to both:
        //    - requestingRemote
        //    - minimumThrottle
        //    - controlInputAtZeroSpeedPosition, and
        //    - gearboxState
        static void UpdateRemoteDemandCommonSources( RemoteDemandController* psourceOwner, int32_t index, uint8_t sourceNetwork,
                                                     bool requestingRemote, HamJet::Types::HJTypes::PercentageUnipolar minimumThrottle,
                                                     bool controlInputAtZeroSpeedPosition, HamJet::Types::HJTypes::GearboxState gearboxState,
                                                     bool pullTrigger );

        /// Indicates, to any handlers, that the Remote Backup Propulsion Demand sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(RemoteBackupPropulsionDemandUpdated, Function)
        ///
        static void RemoteBackupPropulsionDemandUpdated( RemoteDemandController& remoteDemandController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Remote Backup Open Loop Control sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(RemoteBackupOpenLoopControlUpdated, Function)
        ///
        static void RemoteBackupOpenLoopControlUpdated( RemoteDemandController& remoteDemandController, const SourceEvents& eventFlags );

        // Helper functions
        /// The rate at which some of the Sources in this Backup Propulsion Demand are sent depends on the RemoteBackupControllerIsActive.
        ///
        void UpdateBackupPropulsionDemandSourceTimeouts( uint32_t index, bool remoteBackupIsActive );

        /// Indicates, to any handlers, that the FiFi Demand sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(FiFiDemandUpdated, Function)
        ///
        static void FiFiDemandUpdated( RemoteDemandController& remoteDemandController, const SourceEvents& eventFlags );


        // Properties
        // -- None --

        // Sources
        AVX3PotentialSourceData _commonRemoteDemandGroupData;
        CommonRemoteDemandSources* _pcommonRemoteDemandSources;

        RemoteGearboxDemandSources* _premoteGearboxDemandSources;

        AVX3PotentialSourceData _remotePropulsionDemandGroupDataSRT[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
        RemoteDirectSurfaceDemandSources* _premoteDirectSurfaceDemandSources;

        AVX3PotentialSourceData _remotePropulsionDemandGroupDataVectored[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
        RemoteVectoredDemandSources* _premoteVectoredDemandSources;

        AVX3PotentialSourceData _backupPropulsionDemandGroupData[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
        BackupPropulsionDemandSources* _pbackupPropulsionDemandSources;

        AVX3PotentialSourceData _remoteBackupOpenLoopControlGroupData;
        RemoteBackupOpenLoopControlSources* _premoteBackupOpenLoopControlSources;

        AVX3PotentialSourceData _fifiDemandGroupData;
        FiFiDemandSources* _pfifiDemandSources;

        // Model
        RemoteController* _pparent;
    };

}
// namespace HamJet::Models::SystemModels::AVX3
