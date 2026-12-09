/// Backup Demand Controller
///
/// Static class to handle BackupButtonInput from the BIU,
/// PropulsionFeedback from the PCUPropulsionLine
/// and generate BackupPropulsionDemand messages
///
/// Periodically sends BackupPropulsionDemand messages.
///
///

#pragma once

//Includes
#include "ISO11783Protocol/Protocol.h"

#include "AVX3Protocol/Protocol.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"

#include "AVX3SystemModel/SystemModel.h"
#include "AVX3SystemModel/SystemConstraints.h"

#include "HJNetworkComms/NetworkPort.h"

#include "RateLimitedSender.h"
#include "LatchingButtonReceiver.h"

#include "ControlPanel.h"
#include "BackupIndex.h"
#include "BackupAvailabilitySTM.h"

namespace AVX3
{
class BackupDemandController
{
public:
    /// @attribute Handler(SystemNetwork0Established, Function)
    ///
    static void HandleSystemNetwork0Established( HamJet::Comms::Network::NetworkPortReference networkReference );

    /// @attribute Handler(SystemNetwork1Established, Function)
    ///
    static void HandleSystemNetwork1Established( HamJet::Comms::Network::NetworkPortReference networkReference );

    /// Handle the System Model being updated
    ///
    /// @attribute Handler(SystemModelUpdated, Function)
    ///
    static void HandleSystemModelUpdated();

    /// @attribute Handler(NewParametersLoaded, Function)
    ///
    static void HandleNewParametersLoaded();

    /// Handle BackupIncDecInputsUpdated function.
    ///
    /// @attribute Handler(BackupIncDecInputsUpdated, Function)
    ///
    static void HandleBackupIncDecInputsUpdated( HamJet::Models::SystemModels::AVX3::BackupControlSet &backupControlSet,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle BackupGearboxInputUpdated function
    ///
    /// @attribute Handler(BackupGearboxInputUpdated, Function)
    ///
    static void HandleBackupGearboxInputUpdated( HamJet::Models::SystemModels::AVX3::BackupControlSet &backupControlSet,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle PropulsionLineModeUpdated function.
    ///
    /// @attribute Handler(PropulsionLineModeUpdated, Function)
    ///
    static void HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle ControlShaftEngagementFeedbackUpdated function.
    ///
    /// @attribute Handler(ControlShaftEngagementFeedbackUpdated, Function)
    ///
    static void HandleControlShaftEngagementFeedbackUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                             const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle PowertrainOutputUpdated function.
    ///
    /// @attribute Handler(PowertrainOutputUpdated, Function)
    ///
    static void HandlePowertrainOutputUpdated( const HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                               const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(GearboxDemandSTMSignal, Function)
    ///
    static void HandleGearboxDemandStateSignal( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                AVX3::GearboxDemandSTM::Signal signal );


    // TODO BK - AND MORE LIKE IT!
    /// AT attribute Handler(AutomaticGearboxDemandSTMSignal, Function)
    ///
    //static void HandleAutomaticGearboxDemandStateSignal( HamJet::Types::HJTypes::PropulsionLineLocation location,
    //                                                     AVX3::AutomaticGearboxDemandSTM::Signal signal );

    /// @attribute Handler(BackupAvailabilitySTMStateChanged, Function)
    ///
    static void HandleBackupAvailabilitySTMStateChanged( uint8_t index, BackupAvailabilitySTM::State previous, BackupAvailabilitySTM::State current );

    /// Tick the state machine along. Required so that the ExpiryTimers are checked.
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void Tick();

    /// Expose the gearbox demand value
    ///
    static HamJet::Types::HJTypes::GearboxState GearboxDemand();

private:
    static const bool _Trace = true;

    BackupDemandController() = delete;

    /// Send a BackupDemand message to the System Networks.
    ///
    static void SendBackupDemand();

    /// Get the overall Button State from an array of all the RPM button states for all Backup Control Sets.
    /// This is to prevent switching of the Increment/Decrement throttle when in Backup due to treating one
    /// IsPressed and one IsUp as an alternating set rather than latching to the IsPressed button.
    ///
    static HamJet::Types::HJTypes::ButtonState GetOverallRPMButtonState( HamJet::Types::HJTypes::ButtonState ( &buttonState )[BackupIndex::MaximumBackupControlSetCount] );

    // Networks
    static HamJet::Comms::Network::NetworkPortReference _systemNetwork0Reference;
    static HamJet::Comms::Network::NetworkPortReference _systemNetwork1Reference;

    // Control Panel Demands
    static GearboxDemandSTM _gearboxDemandSTM;
    static ControlPanel _controlPanel;

    // Buttons
    using BackupButtonReceiver = LatchingButtonStateReceiver<HamJet::Types::AVX3Types::DesignReference>;
    static BackupButtonReceiver _gearboxButton;
    static BackupButtonReceiver _rpmIncButton;
    static BackupButtonReceiver _rpmDecButton;
    static BackupButtonReceiver _steeringIncButton;
    static BackupButtonReceiver _steeringDecButton;
    static BackupButtonReceiver _reverseIncButton;
    static BackupButtonReceiver _reverseDecButton;

    static RateLimitedSender _backupDemandSender;

    static const uint32_t SharedButtonOnChangeRateLimit = 100;
    static const uint32_t SharedButtonSlowUpdateRateLimit = 1000;
    // PENDING:(WLF:) Check array number
    static RateLimitedSender _sharedGearboxButtonInputSender[BackupIndex::MaximumBackupControlSetCount];
    static HamJet::Types::HJTypes::ButtonState _lastSharedGearboxButtonState[BackupIndex::MaximumBackupControlSetCount];
    // Save these Button States as they need to drive the Increment/Decrement throttle hardware directly
    // but must be conditioned on whether ANY of the buttons are pressed!
    static HamJet::Types::HJTypes::ButtonState _rpmIncrementButtonState[BackupIndex::MaximumBackupControlSetCount];
    static HamJet::Types::HJTypes::ButtonState _rpmDecrementButtonState[BackupIndex::MaximumBackupControlSetCount];

    // Storage for RemoteButtonInput sender
    // This needs to change if RemoteButtonInput does
    static const uint32_t RemoteFixedButtonInputCount = 4;
    static const uint32_t RemoteBoundButtonInputCount = 5;
    static HamJet::Types::HJTypes::ButtonState _fixedButtonState[RemoteFixedButtonInputCount];
    static HamJet::Types::HJTypes::ButtonState _boundButtonState[RemoteBoundButtonInputCount];
    static HamJet::Types::AVX3Types::BoundButtonFunction _boundButtonFunction[RemoteBoundButtonInputCount];

    static void SendSharedGearboxButtonInput( HamJet::Models::SystemModels::AVX3::BackupControlSet& backupControlSet, uint_fast8_t index );

    static HamJet::Types::AVX3Types::PropulsionLineMode _propulsionLineMode;

    static bool _backupDemandPending;
};

}
// namespace AVX3
