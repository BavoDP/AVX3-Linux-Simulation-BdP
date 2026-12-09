/// Static class to manage Dynamic Alignment Notifications in the Notification Area
///

#pragma once

// Includes
#include <stdint.h>
#include "GUI/StandardControlSetViewModel.h"
#include "AlignmentViewModel.h"
#include "DisplayNotificationData.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/Area/StandardControlSet.h"
#include "HJHAL/PipeDriver.h"
#include "HJDataUtilities/Convert.h"


// Types
namespace AVX3
{
class AlignmentNotification
{
public:
    /// The different modes this AlignmentNotification can be in
    /// depending on what NotificationData it is using.
    enum class Mode
    {
        Inactive,
        AutopilotAlign,
        ControlSetAlign,
        ZeroSpeedIdle,
        ReduceThrottle,
        ThrottleShutdown
    };

    /// Set the NotificationData this Alignment Notification will use.
    /// Giving nullptr or a non-dynamic Notification will deactivate the alignment notification
    /// Should only be called on change.
    ///
    static void SetNotification( const DisplayNotificationData* pnotification );

    /// Set the SubCode to the one given. Relevancy of the SubCode should be checked before setting it.
    ///
    static void SetSubCode( const HamJet::Models::SystemModels::AVX3::NotificationSubCode subCode );

    /// Refresh all ViewModels in this Notification.
    /// Will also refresh the MainArea/HomeScreens/NotInControlInputScreen as we reuse that
    /// to keep track of the Input of the InControl ControlSet.
    ///
    static void Refresh();

    /// @attribute Handler(InControlSetUpdated, Function)
    ///
    static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(StandardControlSteeringInputUpdated, Function)
    ///
    static void HandleStandardControlSteeringInputUpdated( HamJet::Models::SystemModels::AVX3::StandardControlSet& controlSet,
                                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle the System Model being updated
    ///
    /// @attribute Handler(SystemModelUpdated, Function )
    ///
    static void HandleSystemModelUpdated();

    /// Update all ViewModels from the system model
    /// Done periodically and any time the Mode or InControl ControlSet is changed
    ///
    /// @attribute Handler(CommandTick, 50)
    ///
    static void UpdateViewModels();

private:
    // Private constructor as this is a static class
    AlignmentNotification() = delete;

    static void HandleStandardControlInputUpdated( HamJet::Models::SystemModels::AVX3::StandardControlSet& standardControlSet );

    /// Check a Steering Input for Alignment depending on the current Mode of this Notification
    ///
    static AlignmentViewModel::Alignment CheckSteeringAlignment( HamJet::Types::HJTypes::SignalBipolar input );

    /// Check a Reverse Input for Alignment with the Target depending on the current Mode of this Notification
    /// If the target is SignalBipolar::Error the alignment will be AlignmentNotNecessary.
    /// Does NOT check for AlignedWithDefault, this needs to be handled separately
    ///
    static AlignmentViewModel::Alignment CheckReverseAlignment( HamJet::Types::HJTypes::SignalBipolar input,
                                                                HamJet::Types::HJTypes::SignalBipolar target );

    /// Check a Throttle Input for Alignment with the Target depending on the current Mode of this Notification
    /// If the target is SignalBipolar::Error the alignment will be AlignmentNotNecessary.
    /// Does NOT check for AlignedWithDefault, this needs to be handled separately
    ///
    static AlignmentViewModel::Alignment CheckThrottleAlignment( HamJet::Types::HJTypes::SignalBipolar input,
                                                                 HamJet::Types::HJTypes::SignalBipolar target );

    /// Check a Combined Input for Alignment with the Target depending on the current Mode of this Notification
    /// If the target is SignalBipolar::Error the alignment will be AlignmentNotNecessary.
    /// Does NOT check for AlignedWithDefault, this needs to be handled separately
    ///
    static AlignmentViewModel::Alignment CheckCombinedAlignment( HamJet::Types::HJTypes::SignalBipolar input,
                                                                 HamJet::Types::HJTypes::SignalBipolar target );

    /// Translate the current AlignmentNotification Mode to its corresponding AlignmentViewModel alignment mode
    ///
    static AlignmentViewModel::AlignmentMode GetAlignmentMode();

    /// Get the mode the AlignmentNotification should be set to from a NotificationID
    ///
    static Mode GetMode( HamJet::Types::AVX3Types::NotificationID id );

    static Mode _mode;
    static HamJet::Models::SystemModels::AVX3::NotificationSubCode _subCode;

    static StandardControlSetViewModel _inputViewModel;
    static StandardControlSetViewModel _targetViewModel;
    static AlignmentViewModel _alignViewModel;

    // Keep track of the InControl Standard Control Set, and the control set at this OperatingPosition
    // we want to align
    // This will come out as nullptr if there's no StandardControlSet in control
    static HamJet::Models::SystemModels::AVX3::StandardControlSet* _pstandardInControlSet;
    static HamJet::Models::SystemModels::AVX3::StandardControlSet* _palignmentControlSet;

    // Fixed Target values for the GUI.
    static constexpr auto _DeadAheadSteeringTarget = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::SignalBipolar>( 0 );
    static constexpr auto _IdleThrottleTarget = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::SignalBipolar>( -100 );
    // (25% after depolarisation) PENDING: Rationalise this value OR get it from somewhere else
    // PENDING: IPA - This isn't correct if a throttle lever curve is applied
    static constexpr auto _SafeThrottleTarget = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::SignalBipolar>( -50 );
    static constexpr auto _ZeroSpeedReverseTarget = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::SignalBipolar>( 0 );
    static constexpr auto _ZeroSpeedIdleCombinedTarget = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::SignalBipolar>( 0 );
    // With the Combined Lever Throttle Curve the corresponding Combined Input for 25% Throttle is 50%
    // Note this means anywhere from -50% to 50% is "safe" (as it's below 25% throttle)
    // PENDING: Should this be obtained from somewhere else?
    // PENDING: IPA - This isn't correct if a throttle lever curve is applied
    static constexpr auto _SafeCombinedTarget = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::SignalBipolar>( 50 );

};
}
