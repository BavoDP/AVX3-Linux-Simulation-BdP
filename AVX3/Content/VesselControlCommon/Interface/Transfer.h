/// Manages the transfer of Control
///

#pragma once

// Includes
#include <stdint.h>
#include "LatchingButtonReceiver.h"
#include "RateLimitedSender.h"

#include "ControlSetProcessorData.h"

#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/Area/RemoteControlSet.h"
#include "AVX3SystemModel/Layout/Area/StandardControlSet.h"
#include "AVX3SystemModel/Layout/Area/ThreeAxisControlSet.h"
#include "AVX3SystemModel/SystemConstraints.h"

#include "AVX3Protocol/Protocol.h"

#include "HJFileSystem/File.h"
#include "HamRTime/Timing/Timer.h"


// Defines

// Types
class TestThreeAxisControlSetProcessor;
class TestGearboxSTMManager;

namespace AVX3
{
class Transfer
{
public:
    enum class ControlSetState
    {
        Unsafe,
        Safe,
        Unsupported
    };

    /// Periodically check that the In Control Set is not provided by an HRIU with a Failsafe Disconnected fault.
    /// We want to unlock and not allow locking in this state (until the Failsafe is reconnected or control is transferred away).
    /// While this is safety critical, it does not have to be overly responsive.
    ///
    /// @attribute Handler(CommandTick, 500)
    ///
    static void Tick();

    /// Get the currently In-Control RemoteControlSet
    ///
    static HamJet::Models::SystemModels::AVX3::RemoteControlSet* ControlSetInControl() { return _pcontrolSetInControl; }

    /// Getter for Control Transfer Locked
    static bool ControlTransferLocked() { return _controlTransferLocked; }

    /// Check if the given RemoteControlSet is in a safe state to transfer to or to allow override.
    /// For a Standard Control Set this means it has its reverse levers at Zero Speed and throttles at Idle.
    /// For a Three Axis Control Set this means all axes are at centre.
    /// For a Navigation Control Set this means NEVER!!!
    /// An unsupported Control Set should not be transferred to, but should be override-able.
    ///
    static ControlSetState ControlSetInSafeState( HamJet::Models::SystemModels::AVX3::RemoteControlSet& controlSet );

    /// Check if the Peer RemoteController is Synchronised with us when it comes to the Control Set In-Control.
    ///
    static bool IsSynchronised();

    /// Set whether system is single jet so transfer rules can ignore sway input
    ///
    static void SetSwayInputIsFitted( bool swayInputIsFitted ) { _swayInputIsFitted = swayInputIsFitted; }

    /// Handle the System Model being updated
    ///
    /// @attribute Handler(SystemModelUpdated, Function )
    ///
    static void HandleSystemModelUpdated();

    /// @attribute Handler(TakeControlInputUpdated, Function)
    ///
    static void HandleTakeControlInputUpdated( HamJet::Models::SystemModels::AVX3::RemoteControlSet& controlSet,
                                               const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle when the ControlTransferLocked is updated (either by our own Sync or by the Active RemoteController)
    ///
    /// @attribute Handler(ControlTransferLockedUpdated, Function)
    ///
    static void HandleControlTransferLockedUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle when the Control Set In-Control is updated (either by our own Sync or by the Active RemoteController)
    ///
    /// @attribute Handler(InControlSetUpdated, Function)
    ///
    static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

private:
    static constexpr bool _Trace = true;

    /// The result of an Alignment check
    /// We need to show the user different things
    /// depending on whether alignment is possible
    enum class AlignmentResult
    {
        NotPossible,
        NotAligned,
        Aligned
    };

    enum class TransferResult
    {
        Unsupported,
        Allowed,
        NeedsZeroSpeedIdle,
        NeedsCentredController,
        NeedsStandardAlignment,
        NeedsUnlock,
        NeedsNeutralIdle,
        NeedsNeutralCentredController,
        UnAlignable
    };

    static constexpr HamJet::Types::HJTypes::InputTarget _AllTargets[] = { HamJet::Types::HJTypes::InputTarget::Centre,
                                                                           HamJet::Types::HJTypes::InputTarget::Port,
                                                                           HamJet::Types::HJTypes::InputTarget::Starboard,
                                                                           HamJet::Types::HJTypes::InputTarget::All
                                                                         };
    static constexpr const char* _TransferResultStrings[] = { "Unsupported", "Allowed", "NeedsZeroSpeedIdle",
                                                              "NeedsCentredController", "NeedsStandardAlignment",
                                                              "NeedsUnlock",
                                                              "NeedsNeutralIdle", "NeedsNeutralCentredController",
                                                              "UnAlignable" };

    /// @attribute Trigger(ControlTransferredOrReasserted, Function)
    ///
    static void ControlTransferredOrReasserted();

    /// Check if the given StandardControlSet has its combined levers at Zero Speed/Idle
    ///
    static bool AllCombinedInputsAtZeroSpeedIdle( HamJet::Models::SystemModels::AVX3::StandardControlSet& controlSet );

    /// Check if the given StandardControlSet has its reverse levers at Zero Speed
    ///
    static bool AllReverseInputsAtZeroSpeed( HamJet::Models::SystemModels::AVX3::StandardControlSet& controlSet );

    /// Check if the given StandardControlSet has its throttle levers at Idle
    ///
    static bool AllThrottleInputsAtIdle( HamJet::Models::SystemModels::AVX3::StandardControlSet& controlSet );

    /// Check if the given TargetedControlSet has functional steering inputs
    ///
    static bool AllSteeringInputsOK( HamJet::Models::SystemModels::AVX3::TargetedControlSet& controlSet );

    /// Check if the given TargetedControlSet has its reverse inputs at Zero Speed
    ///
    static bool AllReverseInputsAtZeroSpeed( HamJet::Models::SystemModels::AVX3::TargetedControlSet& controlSet );

    /// Check if the given TargetedControlSet has its throttle inputs at Idle
    ///
    static bool AllThrottleInputsAtIdle( HamJet::Models::SystemModels::AVX3::TargetedControlSet& controlSet );

    /// Check if the given ThreeAxisControlSet has its surge input at centre
    ///
    static bool SurgeInputAtCentre( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet& controlSet );

    /// Check if the given ThreeAxisControlSet has its sway input at centre
    ///
    static bool SwayInputAtCentre( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet& controlSet );

    /// Check if the given ThreeAxisControlSet has its yaw input at centre
    ///
    static bool YawInputAtCentre( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet& controlSet );

    /// Check if the given RemoteControlSet can be transferred to from the currently In-Control Remote Control Set
    ///
    static TransferResult TransferIsAllowed( HamJet::Models::SystemModels::AVX3::RemoteControlSet& toControlSet );

    /// Check if the target control set we are transferring to is in the same station as the current control set
    ///
    static bool TargetIsInTheSameStation( HamJet::Models::SystemModels::AVX3::RemoteControlSet& toControlSet );

    /// Check if (for all gearboxes that are fitted) that the ShaftEngagementOutput (i.e. the demand for the
    /// current mode) and ControlShaftEngagementFeedback are both Neutral
    ///
    static bool AllGearboxesInNeutral( );

    /// Check if the given StandardControlSet has its reverse levers aligned with the currently in control StandardControlSet
    ///
    static AlignmentResult AllReverseInputsAligned( HamJet::Models::SystemModels::AVX3::StandardControlSet& toControlSet,
                                                    HamJet::Models::SystemModels::AVX3::StandardControlSet& inControl );

    /// Check if the given StandardControlSet has its throttle levers aligned with the currently in control StandardControlSet
    ///
    static AlignmentResult AllThrottleInputsAligned( HamJet::Models::SystemModels::AVX3::StandardControlSet& toControlSet,
                                                     HamJet::Models::SystemModels::AVX3::StandardControlSet& inControl );

    /// Check if the given StandardControlSet has its combined levers aligned with the currently in control StandardControlSet.
    /// The given StandardControlSet MUST have Combined Reverse and Throttle Inputs (so check first).
    /// if the In-Control Standard Control Set does not, it will return NotPossible.
    ///
    static AlignmentResult AllCombinedInputsAligned( HamJet::Models::SystemModels::AVX3::StandardControlSet& toControlSet,
                                                     HamJet::Models::SystemModels::AVX3::StandardControlSet& inControl );

    /// Check if the given StandardControlSet has its combined levers aligned with the currently in control StandardControlSet.
    /// The given StandardControlSet MUST have Combined Reverse and Throttle Inputs (so check first).
    /// if the In-Control Standard Control Set does not, it will return NotPossible.
    ///
    static AlignmentResult AllInputsAlignedForSurface( HamJet::Types::HJTypes::ControlSurface surface,
                                                       HamJet::Models::SystemModels::AVX3::StandardControlSet& toControlSet,
                                                       HamJet::Models::SystemModels::AVX3::StandardControlSet& inControl );

    /// Check if the given TargetedControlSet has its reverse inputs aligned with the current FEEDBACK.
    /// Targeted Control Sets are matched to Feedback as this works better with External Controls.
    /// See '86216_c HamiltonJet External Control Protocol - J1939 Binding' : Application Notes : 14.6 How can I transfer while moving?
    ///     "So to transfer while moving the external controller should take the steering, reverse, and
    ///     throttle status, send those as demands, and then perform a matched transfer."
    /// Steering, Reverse, and Throttle Status come from FEEDBACK - not Demand.
    ///
    static AlignmentResult AllReverseInputsAlignedToFeedback( HamJet::Models::SystemModels::AVX3::TargetedControlSet& toControlSet );

    /// Check if the given TargetedControlSet has its throttle inputs aligned with the current FEEDBACK
    /// Targeted Control Sets are matched to Feedback as this works better with External Controls.
    /// See '86216_c HamiltonJet External Control Protocol - J1939 Binding' : Application Notes : 14.6 How can I transfer while moving?
    ///     "So to transfer while moving the external controller should take the steering, reverse, and
    ///     throttle status, send those as demands, and then perform a matched transfer."
    /// Steering, Reverse, and Throttle Status come from FEEDBACK - not Demand.
    ///
    static AlignmentResult AllThrottleInputsAlignedToFeedback( HamJet::Models::SystemModels::AVX3::TargetedControlSet& toControlSet );

    /// Check if the given NavigationControlSet has its Heading and Velocity inputs aligned with the current VESSEL FEEDBACK
    ///
    static AlignmentResult HeadingAndVelocityInputsAlignedToFeedback( HamJet::Models::SystemModels::AVX3::NavigationControlSet& toControlSet );

    /// Update the Control Set pointer to match the given InControlSet Indices
    /// Used when recovering the last In-Control Set at power-up
    ///
    static void UpdateControlSetInControl( const HamJet::Models::SystemModels::AVX3::ControlSetContext& inControl );

    /// Set control transfer locked and notify user the lock state
    ///
    static void SetLockedAndNotify( bool locked );

    /// Save the current state to Non-Volatile storage
    /// To avoid unnecessary writes, this should only be called when the state changes.
    ///
    static void SaveCurrentState();

    // A single External Control Station Interface Provider (i.e. a single XCIU design reference) can be bound simultaneously
    // to Standard, Three Axis, Targeted, and Navigation Remote Control Sets.
    // We need to track the Type as well as the Design Reference to uniquely identify a Take Control Button Input.
    struct ButtonID
    {
        HamJet::Types::HJTypes::ControlSetType Type;
        HamJet::Types::AVX3Types::DesignReference DesignReference;

        bool operator==( const ButtonID& other ) const
        {
            return ( ( Type == other.Type ) &&
                     ( DesignReference == other.DesignReference ) );
        }
    };
    static LatchingButtonStateReceiver<ButtonID> _takeControlButton;
    // NOTE that this is 'inline'd - This is to allow Transfer::ControlSetInControl() to be used by Unit Tests
    // (although Transfer itself is NOT Unit-Tested)
    inline static HamJet::Models::SystemModels::AVX3::RemoteControlSet* _pcontrolSetInControl = nullptr;
    static bool _systemModelLoaded;
    static bool _controlTransferLocked;
    static bool _lockingIsForbidden;
    static bool _swayInputIsFitted;

    static const auto _NVDirectoryID = (HamJet::DataAccess::File::DirectoryID)HamJet::Types::AVX3Types::DirectoryID::PersistentVariables;
    static const auto _NVInControlSetContextID = HJ_FILEID_FROM_PGN( HamJet::Protocols::AVX3Protocol::PGNControlSync);
    static const uint8_t _NVFileMajorVersion = 0;
    static const uint8_t _NVFileMinorVersion = 2;
    /// Change History:
    /// 0.0: InControlSet assumes StandardControlSet
    /// 0.1: Added ControlSetType to InControlSet
    /// 0.2: Original ControlSetType was DEPRECATED in HJTypes and replaced with an extended version

    friend class ::TestThreeAxisControlSetProcessor;
    friend class ::TestGearboxSTMManager;
};

}
