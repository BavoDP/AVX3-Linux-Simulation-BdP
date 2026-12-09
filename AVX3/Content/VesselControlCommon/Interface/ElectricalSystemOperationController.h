/// The RemoteElectricalSystemController needs to be able to control Electrical System Operations on a per-Electrical System basis,
/// as well as maintaining certain sequencing requirements. It can only trigger a single Operation, on a single Electrical System at a time,
/// but the operator (either manually or via some automated "short-cut" style functionality) is able to request multiple operations at once.
///
/// An ElectricalSystemOperationController maintains a queue of Resets and Start/Stop Operations, as well as Availability and the Status of each Electrical System.
/// Functionality is provided to take a collection of these Controllers and dequeue the single pending Operation (if any) that is appropriate to trigger.
/// This could be kept as private implementation for the RemoteElectricalSystemController, however pulling it out allows for detailed Unit Testing.
///

#pragma once

#include <stdint.h>
#include <optional>
#include "HJTypes/Types.h"

#include "HamRTime/Collections/UnorderedFlatMap.h"
#include "HamRTime/Collections/List.h"
#include "HamRTime/Timing/ExpiryTimer.h"

#include "AVX3SystemModel/SystemConstraints.h"

#include "ElectricalSystemSubCode.h"

namespace AVX3
{
    class ElectricalSystemOperationController
    {
    public:
        struct StartStopInputAvailability
        {
            bool Stop = false;
            bool SwitchboardStart = false;
            bool GensetStart = false;
        };

        struct GensetWarmUpInputAvailability
        {
            bool Begin = false;
            bool Cancel = false;
        };

        struct Reset
        {
            Reset() = default;

            Reset( HamJet::Types::HJTypes::ElectricalSystemComponent component,
                   HamJet::Types::HJTypes::ElectricalSystemScope scope ) :
                Component( component ),
                Scope( scope )
            {}

            Reset( HamJet::Types::HJTypes::ElectricalSystemComponent component,
                   HamJet::Types::HJTypes::ElectricalSystemScope scope,
                   HamJet::Types::HJTypes::InstanceLonger instance,
                   HamJet::Types::HJTypes::SystemInstance systemInstance,
                   HamJet::Types::HJTypes::SubSystemInstance subSystemInstance ) :
                Component( component ),
                Scope( scope ),
                Instance( instance ),
                SystemInstance( systemInstance ),
                SubSystemInstance( subSystemInstance )
            {}

            Reset( HamJet::Types::HJTypes::ElectricalSystemComponent component, ElectricalSystemSubCode subCode ) :
                Reset
                (
                    component,
                    subCode.Scope(),
                    subCode.Instance(),
                    subCode.SystemInstance(),
                    subCode.SubSystemInstance()
                )
            {}

            HamJet::Types::HJTypes::ElectricalSystemComponent Component = HamJet::Types::HJTypes::ElectricalSystemComponent::None;
            HamJet::Types::HJTypes::ElectricalSystemScope Scope = HamJet::Types::HJTypes::ElectricalSystemScope::None;
            HamJet::Types::HJTypes::InstanceLonger Instance = HamJet::Types::HJTypes::InstanceLonger::Values::None;
            HamJet::Types::HJTypes::SystemInstance SystemInstance = HamJet::Types::HJTypes::SystemInstance::Values::None;
            HamJet::Types::HJTypes::SubSystemInstance SubSystemInstance = HamJet::Types::HJTypes::SubSystemInstance::Values::None;

            bool operator==( const Reset& other ) const
            {
                return Component == other.Component &&
                    Scope == other.Scope &&
                    Instance == other.Instance &&
                    SystemInstance == other.SystemInstance &&
                    SubSystemInstance == other.SubSystemInstance;
            }

            bool operator!=( const Reset& other ) const
            {
                return !( *this == other );
            }
        };

        enum class StartStop : uint8_t
        {
            Stop,
            SwitchboardStart,
            GensetStart
        };

        enum class StartStopStatus : uint8_t
        {
            Unknown,
            Started,
            Stopped,
            Conflicted
        };

        enum class StartAvailability : uint8_t
        {
            None,
            Switchboard,
            Genset,
            Both
        };

        enum class ChargePermission : uint8_t
        {
            None,
            Granted,
            Expired
        };

        ElectricalSystemOperationController() = default;

        StartStopInputAvailability StartStopAvailability() const { return _startStopAvailability; }

        GensetWarmUpInputAvailability GensetWarmUpAvailability() const { return _gensetWarmUpAvailability; }

        /// Enqueue a pending Reset. If the Reset queue capacity is exceeded, this new Reset will be dropped.
        ///
        void EnqueuePendingReset( const Reset& reset );

        /// Dequeue a pending Reset. If the Reset queue is empty, returns nullopt.
        /// This action will remove this Reset from the queue: it is assumed that the caller unconditionally sends this Reset once it is dequeued.
        ///
        std::optional<Reset> DequeuePendingReset();

        /// Enqueue a pending Start/Stop. If there is already a pending Start/Stop, it will be overwritten by the new one.
        ///
        void EnqueuePendingStartStop( StartStop start );

        /// Enqueue a pending Genset Warm-Up (or cancel an in-progress one).
        /// If there is already a pending Genset Warm-Up operation, it will be overwritten by the new one.
        ///
        void EnqueuePendingGensetWarmUp( bool warmUp );

        /// Dequeue a pending Start/Stop. If there is no pending Start/Stop, returns nullopt.
        /// This action will remove the Start/Stop from "pending", and mark it as "Requested".
        /// it is assumed that the caller unconditionally sends this Start/Stop once it is dequeued.
        /// A Requested Start/Stop will count as InProgress for a short duration, waiting for the Electrical System to report that it is actually In Progress.
        ///
        std::optional<StartStop> DequeuePendingStartStop( bool stopIsAlreadyInProgress, bool switchboardStartIsAlreadyInProgress, bool gensetStartIsAlreadyInProgress );

        /// Dequeue a pending Genset Warm-Up Operation (Begin or Cancel, corresponding to true and false).
        /// If there is no pending Genset Warm-Up operation, returns nullopt.
        ///
        std::optional<bool> DequeuePendingGensetWarmUp();

        /// Peek at the pending Start/Stop and check if it is either a Switchboard or Genset Start.
        /// Does not modify the pending Start/Stop.
        ///
        bool StartIsPending() const;

        /// Peek at the pending Start/Stop and check if it is a Stop
        /// Does not modify the pending Start/Stop.
        ///
        bool StopIsPending() const;

        /// Check if this Electrical System either has a Requested or actually In Progress Stop.
        ///
        bool StopIsInProgress() const;

        /// Check if this Electrical System either has a Requested or actually In Progress Switchboard Start.
        ///
        bool SwitchboardStartIsInProgress() const;

        /// Check if this Electrical System either has a Requested or actually In Progress Genset Start.
        ///
        bool GensetStartIsInProgress() const;

        /// Check if Charge Permission has expired for this System.
        /// Charge Permission will expire after a configurable time if no plug is inserted.
        ///
        bool ChargePermissionHasExpired() const;

        /// Update this controller with:
        /// the In Progress Start/Stop Operation, from the Electrical System,
        /// whether the Electrical System is currently Started or Stopped,
        /// whether the Genset/AC Switchboard Start preconditions are met,
        /// whether the vessel-wide Stop interlock is triggered or clear,
        /// whether the Electrical System is currently running a Genset Warm-Up (if fitted).
        ///
        void Update( std::optional<StartStop> inProgressStartStop,
                     StartStopStatus startStopStatus,
                     StartAvailability startAvailability,
                     bool stopIsAllowed,
                     bool gensetWarmUpIsAllowed,
                     HamJet::Types::HJTypes::Discrete gensetWarmUpStatus );

        /// Update this controller with:
        /// whether the global charge permission granted flag is set,
        /// whether the shore charging plug has been inserted,
        /// the length of time that the charge permission is valid for, in the case where the plug isn't inserted.
        ///
        void UpdateChargePermission( bool chargePermissionIsGranted,
                                     bool chargePlugIsInserted,
                                     HamJet::Types::HJTypes::TimeIntervalVeryHigh expiryTime );

    private:
        // After we have finished sending a Start/Stop Operation, but before it's had a chance to feed back to us,
        // we need to wait and not immediately be able to dequeue the next Start/Stop for another System.
        // If we send a Start/Stop but we don't see the Electrical System actually begin, we still give up after 3s and then we can retry, or try another.
        static constexpr uint32_t _StartStopRequestGiveUpTime = 3000;
        // We only support 1 Reset in the queue, as we expect and would like user input to be slow and considered, rather than "spammy".
        // However, this has been written to give us the option in future to increase this, trading-off memory for extra capacity.
        // PENDING: If this were to be made larger, a QueueN would be more efficient. However, currently QueueN doesn't support
        // copy or move operations, which means it can't be used here yet.
        HamJet::RTE::Collections::FixedSizeList<Reset, 1> _pendingResets;
        HamJet::RTE::Timing::ExpiryTimer _startStopRequestGiveUpTimer;
        HamJet::RTE::Timing::ExpiryTimer _chargePermissionExpiryTimer;
        ChargePermission _chargePermission = ChargePermission::None;
        // We cache Start/Stop and Genset Warm-Up availability here, and update it on Update, rather than generating it fresh on demand.
        StartStopInputAvailability _startStopAvailability;
        GensetWarmUpInputAvailability _gensetWarmUpAvailability;
        // To implement sequential starts, we need to store some per-Electrical System State:
        // A Pending Start/Stop is the latest Operation that has been enqueued, but has not yet been dequeued for send.
        std::optional<StartStop> _pendingStartStop;
        // The Requested Start/Stop is the latest that has been dequeued for send. We assume that the caller *always* sends what it dequeues.
        std::optional<StartStop> _requestedStartStop;
        // The In Progress Start/Stop is what is actually reported by the Electrical System Interface.
        std::optional<StartStop> _inProgressStartStop;
        std::optional<bool> _pendingGensetWarmUp;
    };

    // PENDING: Only supports up to 2 electrical systems:
    static constexpr uint32_t MaximumElectricalSystemCount = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystems;
    using ElectricalSystemOperationControllerMap = HamJet::RTE::Collections::UnorderedFlatMap<
        HamJet::Types::HJTypes::ElectricalSystemScope,
        ElectricalSystemOperationController,
        MaximumElectricalSystemCount>;

    /// Given a set of Electrical System Operation Controllers, dequeue the next Electrical System Operation.
    /// It is assumed that the caller will send this Operation unconditionally once dequeued.
    /// Returns nullopt if there are no pending operations, or if the currently pending operations are being deferred until later.
    /// Prefers Reset Operations over Start/Stop Operations: A Reset may be triggered at any time, even while a Start/Stop is In Progress.
    /// Prefers to work in the order of the Controllers (usually Port->Starboard).
    /// Will defer Start operations so that only one is in progress at any time (Starts are sequential)
    /// Will defer Switchboard Start operations so that they do not occur while a Stop is already in progress.
    /// - If the Stop results in a loss of Switchboard power, the operation will still be dequeued, it is up to the Electrical System Interface to fail the Start.
    /// Will defer Stop operations so that they do not occur while a Switchboard Start is in progress.
    /// - This allows the Switchboard Start to complete without potentially racing against a Stop
    /// - A Stop can still be used to cancel an In Progress Start (Switchboard or otherwise), because only other Electrical Systems are counted.
    /// Stops can occur in parallel, so will be immediately dequeued one after the other.
    /// Stops can occur in parallel with Genset Starts, so these will similarly not be deferred.
    ///
    std::optional<HamJet::Protocols::AVX3Protocol::ElectricalSystemOperation> NextElectricalSystemOperation( ElectricalSystemOperationControllerMap& controllers );
}