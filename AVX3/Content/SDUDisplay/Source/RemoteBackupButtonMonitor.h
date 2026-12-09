/// Remote Backup Button Monitor
/// Monitors and sends state of buttons during remote backup as a RemoteBackupButtonInput
///

#pragma once

#include "RateLimitedSender.h"
#include "DisplayButtonManager.h"
#include "AVX3Protocol/Protocol.h"
#include "HJTypes/Types.h"
#include "AVX3SystemModel/Layout/RemoteDemandController.h"
#include "AVX3SystemModel/Layout/DisplayController.h"
#include "HamRTime/Collections/Array.h"


namespace AVX3
{
class RemoteBackupButtonMonitor
{
public:

    enum class RemoteBackupInputFunction
    {
        OnOffBackup,
        ZeroSpeed,
        Idle,
        ReverseIncrement,
        ReverseDecrement,
        SteeringIncrement,
        SteeringDecrement,
        RPMIncrement,
        RPMDecrement,
        OnOffPortOnly,
        OnOffStbdOnly,
        ToGearboxNVISControl,
        ExitGearboxControl,
        ToThrottleControl,
        ToReverseControl,
        BackToPreviousScreen,
        ToHelpScreen,

        // Direct exit to HomeScreen, not thru RemoteBackupInput Message
        ExitToHomeScreen,

        //Shortcut
        ShortcutToNightVisionAdjustmentScreen,

        None,
        Count = None,
    };

    struct RemoteBackupButton
    {
        RemoteBackupButton( DisplayButtonManager::Button button, RemoteBackupInputFunction function ) :
            Button(button), Function(function), State(HamJet::Types::HJTypes::ButtonState::IsNotFitted) {}

        RemoteBackupButton() :
            Button(DisplayButtonManager::Button::TotalButtonCount),
            Function(RemoteBackupInputFunction::None),
            State(HamJet::Types::HJTypes::ButtonState::IsNotFitted) {}

        void Reset()
        {
            Function = RemoteBackupInputFunction::None;
            State = HamJet::Types::HJTypes::ButtonState::IsNotFitted;
        }

        bool UpdateState( HamJet::Types::HJTypes::ButtonState state )
        {
            bool changed = ( State != state );
            State = state;
            return changed;
        }

        DisplayButtonManager::Button Button;
        RemoteBackupInputFunction Function;
        HamJet::Types::HJTypes::ButtonState State;
    };

    using RemoteBackupButtons = HamJet::RTE::Collections::FixedSizeArray< RemoteBackupButton, 8 >;

    /// Handle Button updates and generate events depending on current functionality
    ///
    /// @attribute Handler(DisplayButtonInputsUpdated, Function)
    ///
    static void HandleDisplayButtonInputsUpdated( HamJet::Models::SystemModels::AVX3::DisplayController& displayController,
                                                  const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(InControlSetUpdated, Function)
    ///
    static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Send an RemoteBackupButtonInput message at the SlowUpdateRate
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void SendNextStatusMessage();

    static void SetBackupButton( const RemoteBackupButtons* pbuttons);

    static void ResetRemoteBackupButtonInputs();

    static RemoteBackupButtons* RemoteBackupControlButtons();

private:

    /// Private constructor as this is a static class
    ///
    RemoteBackupButtonMonitor();

    /// Send the status message
    ///
    static void SendStatus( bool changed );

    static RateLimitedSender _statusSender;

    static bool _inControl;

    static HamJet::Protocols::AVX3Protocol::RemoteBackupButtonInput _remoteBackupButtonInput;

    static RemoteBackupButtons* _premoteBackupButtons;

    static const HamJet::Protocols::AVX3Protocol::RemoteBackupButtonInput _ResetValues;

};
}
// namespace AVX3
