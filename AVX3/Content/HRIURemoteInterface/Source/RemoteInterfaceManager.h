/// Manages the message Interface between the HRIURemoteInterface and HRJUConsole
///

#pragma once

// Includes
#include <stdint.h>

#include "Axis.h"
#include "ExternalButton.h"
#include "ExternalIndicator.h"
#include "OperatingConditionSTM.h"
#include "SounderNotificationDatabase.h"
#include "ButtonReceiver.h"

#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/NotificationIndicator.h"
#include "HJDataUtilities/Enum.h"


// Types
namespace AVX3
{

/// Manages the message Interface between the HRIURemoteInterface and HRJUConsole
///
class RemoteInterfaceManager
{
public:
    static const uint32_t NumberOfAxes = HamJet::Protocols::AVX3Protocol::ControlInput::PositionCapacity;

    static void Init( Axis* (&paxes)[NumberOfAxes], ExternalButtonVector& buttons,
                      ExternalIndicator& inCtrlIndicator, ExternalIndicator& lockedIndicator, ExternalIndicator& takeControlAvailableIndicator,
                      ExternalIndicator& virtualAnchorAvailableIndicator, ExternalIndicator& stationKeepingAvailableIndicator,
                      ExternalIndicator& virtualAnchorActiveIndicator, ExternalIndicator& stationKeepingActiveIndicator );

    /// @attribute Handler(CommandTick, 50)
    ///
    static void Tick();

    /// Call this when the Parameters change to:
    /// - Enable/Disable the Sounder of the connected HRJU.
    /// - Set the local context. This is used to determine whether the local node is in control.
    ///
    static void HandleParametersUpdated( bool sounderIsDisabled, const HamJet::Models::SystemModels::AVX3::ControlSetContext* plocalContext )
    {
        _pconnectedHRJUNode = nullptr;
        _sounderIsDisabled = sounderIsDisabled;
        _plocalContext = plocalContext;
    }

    /// When the Deadman switch is disconnected, this trips a failsafe where we have to go to zero-thrust input.
    /// Even with the Dead-Man switch still disconnected, the operator needs to be allowed to re-assert control,
    /// which we have to interpret as the remote being safe to use again.
    /// http://hamctl/trac/ticket/7228
    ///
    static bool RemoteIsSafeToUse();

    /// Determine if the plugged in HRJU is sending messages.
    ///
    /// @return  True if communication between HRJU and HRIU is OK.
    static bool CommsIsOK();

    /// Determine if the plugged in HRJU deadman switch is disconnected
    ///
    /// @return  True if the deadman switch is disconnected, otherwise false
    static bool DeadmanSwitchDisconnected();

    /// Determine if the plugged in HRIU is in control
    ///
    /// @return  True if in control, otherwise false
    static bool IsInControl();

    /// Function to determine if a particular button is ok (not Stuck and not Unknown)
    ///
    /// @param   function  The function of the button to check
    ///
    /// @return  True if is IsUp, IsNotFitted, IsPressed or IsHeld, otherwise false.
    static bool ButtonIsOk( Button::Function function );


    // Handlers for messages from the connected HRJU that need to be proxied to the System

    /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlInput)
    static void HandleControlInput( const HamJet::Protocols::AVX3Protocol::ControlInput& message,
                                    HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                    HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemoteButtonInput)
    static void HandleRemoteButtonInput( const HamJet::Protocols::AVX3Protocol::RemoteButtonInput& message,
                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress );


    // Handlers for changes in the System that need to be proxied to the HRJU

    /// @attribute Handler(AreaIlluminationUpdated, Function)
    static void HandleAreaIlluminationUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                               const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(InControlSetUpdated, Function)
    static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(RemoteNotificationLevelUpdated, Function)
    static void HandleRemoteNotificationLevelUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                      const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(IndicatedNotificationUpdated, Function)
    static void HandleIndicatedNotificationUpdated( HamJet::Models::SystemModels::AVX3::NotificationIndicator& notificationIndicator,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );


    /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
    ///
    static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                         OperatingConditionSTM::State previous, OperatingConditionSTM::State current );

private:
    enum class HRJUMessage : uint32_t
    {
        ControlInput,
        RemoteButtonInput,
        Count
    };
    static constexpr auto _HRJUMessageCount = HamJet::Data::Utilities::Enum::Value( HRJUMessage::Count );

    static const bool _Trace = true;

    // Private, deleted constructor as this is a static class...
    RemoteInterfaceManager() = delete;
    ~RemoteInterfaceManager() = default;

    /// We need an internal handler for the button event as well as passing the state along to
    /// the ExternalButton. This is so we can reset the Failsafe mechanism.
    ///
    static void HandleTakeControlButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

    /// Call this each time a message is received from an HRJU.
    /// Resets the relevant timers.
    ///
    static void HandleHRJUMessageReceived( HRJUMessage message );

    static bool ReceivedAllExpectedMessages();

    static Axis* (*_ppaxes)[NumberOfAxes];
    static ExternalButtonVector* _pbuttons;
    static ExternalIndicator* _ptakeControlAvailableIndicator;
    static ExternalIndicator* _pinControlIndicator;
    static ExternalIndicator* _plockedIndicator;
    static ExternalIndicator* _pvaAvailableIndicator;
    static ExternalIndicator* _pskAvailableIndicator;
    static ExternalIndicator* _pvaActiveIndicator;
    static ExternalIndicator* _pskActiveIndicator;
    static ExternalIndicator _alarmIndicator;

    static HamJet::Protocols::AVX3Protocol::RemoteJoystickIndication _indicationMessage;
    static SounderNotificationDatabase _notificationDatabase;

    static const HamJet::Models::SystemModels::AVX3::ControlSetContext* _plocalContext;
    static const HamJet::Models::SystemModels::AVX3::Node* _pconnectedHRJUNode;
    static bool _sounderIsDisabled;
    static bool _isInControl;
    // The operator overrides the failsafe by pressing the take control button while the dead-man switch is disconnected.
    // This override resets for each instance of the dead-man switch being disconnected.
    static bool _operatorHasOverriddenFailsafe;
    static ButtonStateReceiver _takeControlButton;

    // Maximum Time (in ms) between updates before we consider Comms to be lost
    static constexpr uint32_t _HRJUCommsTimeout = 150;

    static HamJet::RTE::Timing::ExpiryTimer _commsTimer;
    static bool _receivedSinceLostComms[_HRJUMessageCount];

};

}
