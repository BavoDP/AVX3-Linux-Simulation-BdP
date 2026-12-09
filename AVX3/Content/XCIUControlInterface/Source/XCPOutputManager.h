/// Manages the XCP messages that go OUT on the J1939/ISO11783 External Network.
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "XCTypes/Types.h"
#include "XCProtocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/Area/DualInput.h"
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "RateLimitedSender.h"
#include "SummaryNotificationDatabase.h"

// Defines

// Types

namespace AVX3
{

/// Manages the XCP messages that go OUT on the J1939/ISO11783 External Network.
///
class XCPOutputManager
{
public:

    /// Handle the System Model being updated by an attempt to load a NodeRecord
    /// @attribute Handler(SystemModelUpdated, Function)
    static void HandleSystemModelUpdated();


    /// Handle when a Standard Control Set Steering is updated or expires, etc.
    /// What we're looking for here is changes in the currently assigned 'Operating Position Feedback' Control Set.
    ///
    /// @attribute Handler(StandardControlSteeringInputUpdated, Function)
    static void HandleStandardControlSteeringUpdated( HamJet::Models::SystemModels::AVX3::StandardControlSet& controlSet,
                                                      const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle when a Standard Control Set Dual Input is updated or expires, etc.
    /// What we're looking for here is changes in the currently assigned 'Operating Position Feedback' Control Set.
    ///
    /// @attribute Handler(StandardControlDualInputUpdated, Function)
    static void HandleStandardControlDualInputUpdated( HamJet::Models::SystemModels::AVX3::DualInput& dualInput,
                                                       const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle when a Three-Axis Control Set Input is updated or expires, etc.
    /// What we're looking for here is changes in the currently assigned 'Operating Position Feedback' Control Set.
    ///
    /// @attribute Handler(ThreeAxisControlInputsUpdated, Function)
    static void HandleThreeAxisControlInputsUpdated( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet& controlSet,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle when the In-Control Set source is updated or expires, etc.
    ///
    /// @attribute Handler(InControlSetUpdated, Function)
    static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle when the Control Transfer Locked source is updated or expires, etc.
    ///
    /// @attribute Handler(ControlTransferLockedUpdated, Function)
    static void HandleControlTransferLockedUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle when the Notification Level source is updated or expires, etc.
    ///
    /// @attribute Handler(RemoteNotificationLevelUpdated, Function)
    static void HandleRemoteNotificationLevelUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                      const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle when the Autopilot State source is updated or expires, etc.
    ///
    /// @attribute Handler(AutopilotStateUpdated, Function)
    static void HandleAutopilotStateUpdated( HamJet::Models::SystemModels::AVX3::AutopilotController& autopilotController,
                                             const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle when the Control Mode & Action sources are updated or expire, etc.
    ///
    /// @attribute Handler(ControlModeAndActionUpdated, Function)
    static void HandleControlModeAndActionUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle when the Vessel Power Mode changes or expires, etc
    ///
    /// @attribute Handler(VesselPowerModeUpdated, Function)
    static void HandleVesselPowerModeUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                              const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle when the Remote Availability sources are updated or expire, etc.
    ///
    /// @attribute Handler(RemoteAvailabilityUpdated, Function)
    static void HandleRemoteAvailabilityUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle when the Remote Hybrid Availability sources are updated or expire, etc.
    ///
    /// @attribute Handler(RemoteHybridAvailabilityUpdated, Function)
    static void HandleRemoteHybridAvailabilityUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                       const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle when the Remote Shore Charging Availability sources are updated or expire, etc.
    ///
    /// @attribute Handler(RemoteElectricalSystemControlAvailabilityUpdated, Function)
    static void HandleRemoteElectricalSystemControlAvailabilityUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(IndicatedNotificationUpdated, Function)
    static void HandleIndicatedNotificationUpdated( HamJet::Models::SystemModels::AVX3::NotificationIndicator& notificationIndicator,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(EnergyStorageSystemStatusUpdated, Function)
    ///
    static void HandleEnergyStorageSystemStatusUpdated( HamJet::Models::SystemModels::AVX3::EnergyStorageSystem& ess,
                                                       const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle a request for GPS Dynamics from the External Controller (XCP-Side).
    ///
    /// @param sourceNetwork        Network on which the request was received
    /// @param sourceAddress        Address from which the request was received
    /// @param destinationAddress   Address the Request was directed at (must NOT be 'Global')
    /// @param ack                  Acknowledgement message that can be filled out by the function
    ///
    /// @return     Whether or not to send the Acknowledgement ('true' means 'Send ACK/NACK').
    ///
    /// @attribute Handler(Request, HamJet::Protocols::XCProtocol::PGNumber::PGNAdvancedControlGPSDynamics)
    static bool HandleAdvancedControlGPSDynamicsRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                         HamJet::Protocols::ISO11783Protocol::Address destinationAddress,
                                                         HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

    /// Handle a request for GPS Position and Accuracy from the External Controller (XCP-Side).
    ///
    /// @param sourceNetwork        Network on which the request was received
    /// @param sourceAddress        Address from which the request was received
    /// @param destinationAddress   Address the Request was directed at (must NOT be 'Global')
    /// @param ack                  Acknowledgement message that can be filled out by the function
    ///
    /// @return     Whether or not to send the Acknowledgement ('true' means 'Send ACK/NACK').
    ///
    /// @attribute Handler(Request, HamJet::Protocols::XCProtocol::PGNumber::PGNAdvancedControlGPSPositionAndAccuracy)
    static bool HandleAdvancedControlGPSPositionAndAccuracyRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                    HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                                    HamJet::Protocols::ISO11783Protocol::Address destinationAddress,
                                                                    HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

    // ===== "Tick"-triggered 'Send' Functions =====
    // These are all separated to get at least some staggering of all the 'Sends'

    /// @attribute Handler(CommandTick, 1000)
    static void SendSystemStatus();

    /// @attribute Handler(CommandTick, 1000)
    static void SendExternalControlInterface();

    /// @attribute Handler(CommandTick, 100)
    static void SendAutopilotStatus();

    /// @attribute Handler(CommandTick, 100)
    static void SendWaterjetSteeringStatus();

    /// @attribute Handler(CommandTick, 100)
    static void SendWaterjetReverseStatus();

    /// @attribute Handler(CommandTick, 1000)
    static void SendThrustBearing();

    /// @attribute Handler(CommandTick, 1000)
    static void SendHydraulicPowerUnit();

    /// @attribute Handler(CommandTick, 1000)
    static void SendWaterjetControllerStatus();

    /// @attribute Handler(CommandTick, 100)
    static void SendShaftStatus();

    /// @attribute Handler(CommandTick, 1000)
    static void SendTransmissionStatus();

    /// @attribute Handler(CommandTick, 100)
    static void SendEngineStatus();

    /// @attribute Handler(CommandTick, 1000)
    static void SendEngineControllerStatus();

    /// @attribute Handler(CommandTick, 50)
    static void SendSupplyStatus();
    static constexpr uint_fast8_t SupplyStatusTicksPerSecond = 20;

    /// @attribute Handler(CommandTick, 1000)
    static void SendAdvancedControlStatus();

    /// @attribute Handler(CommandTick, 250)
    static void SendAdvancedControlErrors();

    /// @attribute Handler(CommandTick, 100)
    static void SendVesselHeadingAndVelocityStatus();

    /// @attribute Handler(CommandTick, 50)
    static void SendAllControlSetFeedback();

    /// Tick at 100 ms but will only send every 1 s, or on change
    /// @attribute Handler(CommandTick, 100)
    static void SendElectricAndHybridVesselStatus();

    /// Tick at 100 ms but will only send every 1 s, or on change
    /// @attribute Handler(CommandTick, 100)
    static void SendElectricRangeFeedback();

    /// @attribute Handler(CommandTick, 50)
    static void SendAllOperatingPositionStatus();


    // ===== Configuration & State Reporting =====

    /// Set the currently assigned magic JETsense Control Set - use `nullptr` to clear (which means "Use the Control Set In-Control")
    ///
    static void SetOperatorPositionFeedbackControlSet( HamJet::Models::SystemModels::AVX3::RemoteControlSet* pcontrolSetToUse = nullptr )
    {
        _pcontrolSetForFeedback = pcontrolSetToUse;
    }

    /// Get the current "In-Control" state of the XCIU - this is what is currently being reported to the XCP-side
    ///
    static bool XCIUIsInControl() { return _xciInControl; }

    /// Get the current "Heading And Velocity Modes Are Available" state as reported by the AVX Remote Controller
    ///
    static bool HeadingAndVelocityIsAvailable() { return _headingAndVelocityModesAreAvailable; }

    /// Report the Advanced Control Mode currently being reported to the XCP-side
    ///
    static HamJet::Types::XCTypes::AdvancedControlMode ReportedAdvancedControlMode() { return _advancedControlMode; }


private:
    static constexpr uint32_t _MaximumOperatingPositions = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumOperatingPositions;
    static constexpr uint32_t _MaximumRemoteControlSets = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumRemoteControlSets;

    template<typename MessageT, typename ModelItemT>
    struct ModelItemSender
    {
        ModelItemSender() :
            pModelItem( nullptr ),
            Message(),
            Sender()
        { }

        ModelItemSender( const ModelItemT& item, const MessageT& message ) :
            pModelItem( &item ),
            Message( message ),
            Sender()
        { }

        const ModelItemT* pModelItem;
        MessageT Message;
        RateLimitedSender Sender;
    };

    using ControlSetFeedbackSender = ModelItemSender<HamJet::Protocols::XCProtocol::ControlSetFeedback,
                                                     HamJet::Models::SystemModels::AVX3::RemoteControlSet>;
    using OperatingPositionStatusSender = ModelItemSender<HamJet::Protocols::XCProtocol::OperatorPositionStatus,
                                                          HamJet::Models::SystemModels::AVX3::OperatingPosition>;

    // Private constructor as this is a static class
    XCPOutputManager() = delete;
    ~XCPOutputManager() = default;

    static OperatingPositionStatusSender* FindOperatingPositionStatusSender( const HamJet::Models::SystemModels::AVX3::OperatingPosition* poperatingPosition );
    static bool UpdateOperatingPositionStatus( OperatingPositionStatusSender& sender,
                                               HamJet::Models::SystemModels::AVX3::NotificationIndicator* pnotificationIndicator );
    static void SendOperatingPositionStatus( OperatingPositionStatusSender& sender, bool changed );

    static ControlSetFeedbackSender* FindControlSetFeedbackSender( const HamJet::Models::SystemModels::AVX3::RemoteControlSet* pcontrolSet );

    // Update the Control-Set-related parts of the Operating Position Feedback message.
    // Returns `true` if something changed, `false` if not.
    static bool UpdateControlSetFeedback( ControlSetFeedbackSender& sender );
    static void SendControlSetFeedback( ControlSetFeedbackSender& sender, bool changed = false );
    static HamJet::Types::XCTypes::PercentageShortish ToInputPosition(
                                                const HamJet::Models::SystemModels::AVX3::Source<HamJet::Types::HJTypes::SignalBipolar>& source );

    static HamJet::Types::XCTypes::Address _stationInControl;
    static bool _controlLocked;
    static bool _alarmPresent;
    static bool _warningPresent;
    static bool _cautionPresent;
    static bool _xciInControl;
    static bool _onAutopilot;
    static bool _onAdvancedControl;
    static bool _jetAnchorModesAreAvailable;
    static bool _headingAndVelocityModesAreAvailable;
    static bool _propulsionLinesAreAvailable;
    static HamJet::Types::XCTypes::AdvancedControlDetail _advancedControlDetail;
    static HamJet::Types::XCTypes::AdvancedControlMode _advancedControlMode;

    // Pointer to the Control Set to use for 'Control Set Feedback' Output - or `nullptr` to use the Control Set In-Control
    static HamJet::Models::SystemModels::AVX3::RemoteControlSet* _pcontrolSetForFeedback;
    // Pointer to the Control Set currently In-Control (which may be one from this XCIU!)
    static HamJet::Models::SystemModels::AVX3::RemoteControlSet* _pcontrolSetInControl;
    // We need a static instance of this message so we can track changes...
    static HamJet::Protocols::XCProtocol::ControlSetFeedback _controlsFeedbackMessage;
    static HamJet::Protocols::XCProtocol::ElectricAndHybridVesselStatus _electricAndHybridVesselStatusMessage;
    static HamJet::Protocols::XCProtocol::ElectricRangeFeedback _electricRangeFeedbackMessage;

    static inline HamJet::RTE::Collections::FixedSizeVector<ControlSetFeedbackSender, _MaximumRemoteControlSets> _controlSetFeedbackSenders;
    static inline HamJet::RTE::Collections::FixedSizeVector<OperatingPositionStatusSender, _MaximumOperatingPositions> _operatingPositionStatusSenders;

    // Note that SummaryNotificationDatabase only consists of one pointer - the actual data is statically allocated
    // PENDING: Why isn't there a static accessor?
    static inline SummaryNotificationDatabase _notificationDatabase;

};

}
// namespace AVX3
