/// Manages the XCP messages that go OUT on the J1939/ISO11783 External Network.
///

// Includes
// Make sure we #include this one FIRST!!!
#include "XCPTypeConvert.h"
#include "TrackedAlarm.h"
#include "XCPOutputManager.h"
#include "XCPInputManager.h"
#include "XCPAlarmManager.h"
#include "XCPAddressManager.h"
#include "Generated/NetworkMap.h"

#include "XCIUControlInterface.h"
#include "XCIUControlInterfaceParameters.h"

#include "ErrorCategorisation.h"
#include "MembershipManager.h"
#include "NotificationDataUtilities.h"
#include "SystemModelManager.h"
#include "OperatingConditionManager.h"
#include "Utilities.h"

#include "XCProtocol/Protocol.h"
#include "HJDataUtilities/Convert.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3SystemModel/Caster.h"
#include "HJNetworkComms/NetworkService.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Utilities/ChangeDetection.h"


using namespace AVX3;
using namespace AVX3::Utilities;
using namespace HamJet::Comms::Network;
using namespace HamJet::Protocols;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Types;
using namespace HamJet::Models;
using namespace HamJet::Data::Utilities::Convert;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Math;

using HamJet::Models::SystemModels::AVX3::SystemConstraints;


// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

XCTypes::Address XCPOutputManager::_stationInControl = XCTypes::Address::Null;
bool XCPOutputManager::_controlLocked = false;
bool XCPOutputManager::_alarmPresent = false;
bool XCPOutputManager::_warningPresent = false;
bool XCPOutputManager::_cautionPresent = false;
bool XCPOutputManager::_xciInControl = false;
bool XCPOutputManager::_onAutopilot = false;
bool XCPOutputManager::_onAdvancedControl = false;
bool XCPOutputManager::_jetAnchorModesAreAvailable = false;
bool XCPOutputManager::_headingAndVelocityModesAreAvailable = false;
bool XCPOutputManager::_propulsionLinesAreAvailable = false;
// NOTE: Advanced Control Detail is static for reporting to other code...
XCTypes::AdvancedControlDetail XCPOutputManager::_advancedControlDetail = XCTypes::AdvancedControlDetail::Unknown;
XCTypes::AdvancedControlMode XCPOutputManager::_advancedControlMode = XCTypes::AdvancedControlMode::Unknown;

SystemModels::AVX3::RemoteControlSet* XCPOutputManager::_pcontrolSetForFeedback;
SystemModels::AVX3::RemoteControlSet* XCPOutputManager::_pcontrolSetInControl;
XCProtocol::ControlSetFeedback XCPOutputManager::_controlsFeedbackMessage;
XCProtocol::ElectricAndHybridVesselStatus XCPOutputManager::_electricAndHybridVesselStatusMessage;
XCProtocol::ElectricRangeFeedback XCPOutputManager::_electricRangeFeedbackMessage;

// Constant data

// Local Functions

namespace
{
    template<typename SenderT, typename ModelItemT, typename SenderCollectionT>
    static SenderT* FindSender( SenderCollectionT& senders, const ModelItemT* pmodelItem )
    {
        if ( pmodelItem != nullptr )
        {
            auto* pfoundSender = std::find_if( senders.begin(),
                                              senders.end(),
                                              [&]( SenderT& sender )
            {
                return ( sender.pModelItem != nullptr ) && ( sender.pModelItem == pmodelItem );
            } );

            if ( pfoundSender != senders.end() )
            {
                return pfoundSender;
            }
        }

        return nullptr;
    }
}

XCPOutputManager::OperatingPositionStatusSender* XCPOutputManager::FindOperatingPositionStatusSender( const SystemModels::AVX3::OperatingPosition* poperatingPosition )
{
    return FindSender<XCPOutputManager::OperatingPositionStatusSender>( _operatingPositionStatusSenders, poperatingPosition );
}

bool XCPOutputManager::UpdateOperatingPositionStatus( OperatingPositionStatusSender& sender,
                                                      SystemModels::AVX3::NotificationIndicator* pnotificationIndicator )
{
    bool changed = false;

    // Update the indicated Notification on the HMI. This is only updated on change.
    if ( pnotificationIndicator != nullptr )
    {
        SystemModels::AVX3::NotificationSubCode subCode;
        subCode.UnpackKey( pnotificationIndicator->IndicatedNotificationSubCode().Value( AVX3Types::NotificationSubCodeKey::None ) );

        auto id = pnotificationIndicator->IndicatedNotification().Value( AVX3Types::NotificationID::None );

        auto* pnotificationData = _notificationDatabase.GetNotification( id );

        TrackedAlarm alarm( id, subCode, ( pnotificationData != nullptr ) ? pnotificationData->Level() :
                            NotificationData::NotificationLevel::None );

        auto source = (XCTypes::Address)XCPAddressManager::ToAddress( alarm.OwnerFunction, alarm.OwnerInstance );
        DetectChange( changed, sender.Message.IndicatedAlarmSource, source );
        DetectChange( changed, sender.Message.IndicatedAlarmCode, (XCTypes::AlarmCode)alarm.AlarmCode() );
        DetectChange( changed, sender.Message.IndicatedAlarmSubcode, (XCTypes::AlarmSubcode)alarm.AlarmSubcode() );
        DetectChange( changed, sender.Message.IndicatedAlarmOrigin, alarm.Origin );
    }

    // Update the InControl field, which indicates that a ControlSet within this OperatingPosition is in control.
    bool isInControl = false;
    if ( _pcontrolSetInControl != nullptr )
    {
        auto* pinControlOperatingPosition = _pcontrolSetInControl->ParentOperatingPosition();
        isInControl = ( pinControlOperatingPosition != nullptr ) && ( pinControlOperatingPosition == sender.pModelItem );
    }
    DetectChange( changed, sender.Message.InControl, isInControl );

    return changed;
}

XCPOutputManager::ControlSetFeedbackSender* XCPOutputManager::FindControlSetFeedbackSender( const SystemModels::AVX3::RemoteControlSet* pcontrolSet )
{
    return FindSender<XCPOutputManager::ControlSetFeedbackSender>( _controlSetFeedbackSenders, pcontrolSet );
}

bool XCPOutputManager::UpdateControlSetFeedback( ControlSetFeedbackSender& sender )
{
    bool somethingChanged = false;

    if ( sender.pModelItem != nullptr )
    {
        // Note: We have a separate sender for each ControlSet, so there's no need to update the Index fields.
        //  The control's axes positions are not updated here. We're relying on the appropriate update handler
        //  updating them recently if the control was moved.
        DetectChange( somethingChanged, sender.Message.InControl, sender.pModelItem->IsInControl() );
        DetectChange( somethingChanged, sender.Message.Locked, _controlLocked );
    }

    return somethingChanged;
}

XCTypes::PercentageShortish XCPOutputManager::ToInputPosition( const SystemModels::AVX3::Source<HJTypes::SignalBipolar>& source )
{
    return ToNumericXCType<XCTypes::PercentageShortish>( ClampToNominalLimits( source.Value( HJTypes::SignalBipolar::Values::Error ) ) );
}


// Class Implementation

void XCPOutputManager::HandleSystemModelUpdated()
{
    // A Node Record has been loaded, or failed to load - Parameters AND the SystemModel are now set-up at this point...

    // We assume that SystemModelManager checks the OperatingCondition is Stopped or Non-Functional before updating the System Model.
    _DEBUG_ASSERT_( ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped ) ||
                    ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation ) );

    // Reset all stored System Model attributes, these are now invalid
    _stationInControl = XCTypes::Address::Null;
    _controlLocked = false;
    _alarmPresent = false;
    _warningPresent = false;
    _cautionPresent = false;
    _xciInControl = false;
    _onAutopilot = false;
    _onAdvancedControl = false;
    _jetAnchorModesAreAvailable = false;
    _headingAndVelocityModesAreAvailable = false;
    _propulsionLinesAreAvailable = false;
    _advancedControlDetail = XCTypes::AdvancedControlDetail::Unknown;
    _advancedControlMode = XCTypes::AdvancedControlMode::Unknown;

    _pcontrolSetInControl = nullptr;
    // The pointer to the 'Control Set For Feedback' was cleared and set up during System Model building - DON'T CLEAR IT HERE!

    _controlSetFeedbackSenders.Clear();
    _operatingPositionStatusSenders.Clear();

    auto& systemModel = SystemModelManager::Instance().SystemModel();

    // Now make new ones for every Control Station that has Associated Operator HMI
    for ( const auto& controlStationIter : systemModel.ControlStations() )
    {
        const auto& controlStation = controlStationIter.Item();

        for ( const auto& operatingPositionIter : controlStation.OperatingPositions() )
        {
            const auto& operatingPosition = operatingPositionIter.Item();

            // NOTE that all of these locations are 1-based numbers - NOT 0-based indexes...
            {
                XCProtocol::OperatorPositionStatus message;
                message.ControlStation = (XCTypes::ControlStation)( controlStation.GlobalIndex() + 1 );
                message.OperatorPosition = (XCTypes::OperatorPosition)( operatingPosition.Index() + 1 );

                _operatingPositionStatusSenders.Add( { operatingPosition, message } );
            }

            for ( const auto& controlSetIter : operatingPosition.RemoteControlSets() )
            {
                const auto& controlSet = controlSetIter.Item();
                {
                    XCProtocol::ControlSetFeedback message(
                        controlStation.GlobalIndex() + 1,
                        operatingPosition.Index() + 1,
                        controlSet.Index() + 1,
                        false,
                        false,
                        controlSet.Type() == HJTypes::ControlSetType::ThreeAxis,
                        XCTypes::PercentageShortish::Values::NotFitted,
                        XCTypes::PercentageShortish::Values::NotFitted,
                        XCTypes::PercentageShortish::Values::NotFitted,
                        XCTypes::PercentageShortish::Values::NotFitted,
                        XCTypes::PercentageShortish::Values::NotFitted);

                    _controlSetFeedbackSenders.Add( { controlSet, message } );
                }
            }
        }
    }
}


void XCPOutputManager::HandleStandardControlSteeringUpdated( SystemModels::AVX3::StandardControlSet& controlSet,
                                                             const SystemModels::AVX3::SourceEvents& eventFlags )
{
    if ( ( &controlSet == _pcontrolSetForFeedback ) ||
         ( _pcontrolSetForFeedback == nullptr ) )
    {
        auto* psender = FindControlSetFeedbackSender( &controlSet );
        if ( psender != nullptr )
        {
            bool somethingChanged = UpdateControlSetFeedback( *psender );
            // "If the control set is a standard control set Position 0 represents the helm position"
            auto helmInput = ToInputPosition( controlSet.SteeringInput() );
            DetectChange( somethingChanged, psender->Message.Position0, helmInput );

            SendControlSetFeedback( *psender, somethingChanged );
        }
    }
}

void XCPOutputManager::HandleStandardControlDualInputUpdated( SystemModels::AVX3::DualInput& dualInput,
                                                              const SystemModels::AVX3::SourceEvents& eventFlags )
{
    for ( uint_fast8_t parent = 0; parent < dualInput.ParentCount(); parent++ )
    {
        if ( auto* pcontrolSet = dualInput.Parent( parent );
             ( pcontrolSet != nullptr ) &&
             ( ( pcontrolSet == _pcontrolSetForFeedback ) ||
               ( _pcontrolSetForFeedback == nullptr ) ) )
        {
            auto* psender = FindControlSetFeedbackSender( pcontrolSet );
            if ( psender != nullptr )
            {
                bool somethingChanged = UpdateControlSetFeedback( *psender );
                for ( uint32_t instance = 0; instance < SystemModels::AVX3::DualInput::MaxInputs; instance++ )
                {
                    switch ( dualInput.InputSurface( instance ) )
                    {
                        case HJTypes::ControlSurface::Throttle:
                        {
                            // Throttle needs to be de-polarised so that the Lever range of -100 - +100 maps to 0 - +100
                            // `Depolarise<>()` does the clamping to Nominal Limits for us...
                            // NOTE that this specific conversion use-case is tested in Common-UnitTest (`TestXCPTypeConvert`).
                            // The process used here needs to be kept aligned with that code to be of any real use...
                            auto unipolarValue = Depolarise<HJTypes::PercentageUnipolar>( dualInput.Input( instance )->Value( HJTypes::SignalBipolar::Values::Error ) );
                            auto throttleInput = ToNumericXCType<XCTypes::PercentageShortish>( unipolarValue );
                            // "If the control set is a standard control set Position <2/4> represents the <port/starboard> throttle lever position"
                            switch ( dualInput.Input( instance )->Target() )
                            {
                                case HJTypes::InputTarget::All:
                                    DetectChange( somethingChanged, psender->Message.Position2, throttleInput );
                                    DetectChange( somethingChanged, psender->Message.Position4, throttleInput );
                                    break;
                                case HJTypes::InputTarget::Port:
                                    DetectChange( somethingChanged, psender->Message.Position2, throttleInput );
                                    break;
                                case HJTypes::InputTarget::Starboard:
                                    DetectChange( somethingChanged, psender->Message.Position4, throttleInput );
                                    break;
                                default:
                                    // Might be 'Centre' - we didn't think of that, did we!?!?!
                                    break;
                            }
                        }
                        break;
                        case HJTypes::ControlSurface::Reverse:
                        {
                            // Reverse goes straight through as -100 - +100
                            // NOTE that this specific conversion use-case is tested in Common-UnitTest (`TestXCPTypeConvert`).
                            // The process used here needs to be kept aligned with that code to be of any real use...
                            auto reverseInput = ToNumericXCType<XCTypes::PercentageShortish>( ClampToNominalLimits( dualInput.Input( instance )->Value( HJTypes::SignalBipolar::Values::Error ) ) );
                            // "If the control set is a standard control set Position <1/3> represents the <port/starboard> reverse lever position"
                            switch ( dualInput.Input( instance )->Target() )
                            {
                                case HJTypes::InputTarget::All:
                                    DetectChange( somethingChanged, psender->Message.Position1, reverseInput );
                                    DetectChange( somethingChanged, psender->Message.Position3, reverseInput );
                                    break;
                                case HJTypes::InputTarget::Port:
                                    DetectChange( somethingChanged, psender->Message.Position1, reverseInput );
                                    break;
                                case HJTypes::InputTarget::Starboard:
                                    DetectChange( somethingChanged, psender->Message.Position3, reverseInput );
                                    break;
                                default:
                                    // Might be 'Centre' - we didn't think of that, did we!?!?!
                                    break;
                            }
                        }
                        break;
                        case HJTypes::ControlSurface::Combined:
                        {
                            // Read out the raw lever input position, and separate into throttle and reverse components...
                            // NOTE that this specific conversion use-case is tested in Common-UnitTest (`TestXCPTypeConvert`).
                            // The process used here needs to be kept aligned with that code to be of any real use...
                            auto input = ClampToNominalLimits( dualInput.Input( instance )->Value( HJTypes::SignalBipolar::Values::Error ) );
                            auto reverse = ToNumericXCType<XCTypes::PercentageShortish>( ApplyCombinedLeverReverseCurve( input,
                                                                                                                         HJTypes::SignalBipolar::FromConstant( 0 ),
                                                                                                                         CombinedReverseSaturation ) );
                            auto throttle = ToNumericXCType<XCTypes::PercentageShortish>( ApplyCombinedLeverThrottleCurve( input,
                                                                                                                           CombinedThrottleDeadband,
                                                                                                                           CombinedThrottleSaturation,
                                                                                                                           HJTypes::PercentageUnipolar::NominalMaximum ) );
                            // "If the control set is a standard control set Position <1/2/3/4> represents the <port/starboard> <throttle/reverse> lever position"
                            switch ( dualInput.Input( instance )->Target() )
                            {
                                case HJTypes::InputTarget::All:
                                    DetectChange( somethingChanged, psender->Message.Position1, reverse );
                                    DetectChange( somethingChanged, psender->Message.Position3, reverse );
                                    DetectChange( somethingChanged, psender->Message.Position2, throttle );
                                    DetectChange( somethingChanged, psender->Message.Position4, throttle );
                                    break;
                                case HJTypes::InputTarget::Port:
                                    DetectChange( somethingChanged, psender->Message.Position1, reverse );
                                    DetectChange( somethingChanged, psender->Message.Position2, throttle );
                                    break;
                                case HJTypes::InputTarget::Starboard:
                                    DetectChange( somethingChanged, psender->Message.Position3, reverse );
                                    DetectChange( somethingChanged, psender->Message.Position4, throttle );
                                    break;
                                default:
                                    // Might be 'Centre' - we didn't think of that, did we!?!?!
                                    break;
                            }
                        }
                        break;
                        default:
                            somethingChanged = false;
                            break;
                    }
                }
                SendControlSetFeedback( *psender, somethingChanged );
            }
        }
    }
}

void XCPOutputManager::HandleThreeAxisControlInputsUpdated( SystemModels::AVX3::ThreeAxisControlSet& controlSet,
                                                            const SystemModels::AVX3::SourceEvents& eventFlags )
{
    if ( ( &controlSet == _pcontrolSetForFeedback ) ||
         ( _pcontrolSetForFeedback == nullptr ) )
    {
        auto* psender = FindControlSetFeedbackSender( &controlSet );
        if ( psender != nullptr )
        {
            bool somethingChanged = UpdateControlSetFeedback( *psender );
            {
                // "If the control set is a three axis control set Position 0 represents the yaw axis position."
                auto input = ToInputPosition( controlSet.YawInput() );
                DetectChange( somethingChanged, psender->Message.Position0, input );
            }
            {
                // "If the control set is a three axis control set Position 1 represents the sway axis position."
                auto input = ToInputPosition( controlSet.SwayInput() );
                DetectChange( somethingChanged, psender->Message.Position1, input );
            }
            {
                // "If the control set is a three axis control set Position 2 represents the surge axis position."
                auto input = ToInputPosition( controlSet.SurgeInput() );
                DetectChange( somethingChanged, psender->Message.Position2, input );
            }
            // "If the control set is a three axis control set Position 3 is set to Not Fitted."
            // "If the control set is a three axis control set Position 4 is set to Not Fitted."
            DetectChange( somethingChanged, psender->Message.Position3, XCTypes::PercentageShortish( XCTypes::PercentageShortish::Values::NotFitted ) );
            DetectChange( somethingChanged, psender->Message.Position4, XCTypes::PercentageShortish( XCTypes::PercentageShortish::Values::NotFitted ) );

            SendControlSetFeedback( *psender, somethingChanged );
        }
    }
}


void XCPOutputManager::HandleInControlSetUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                  const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // The SourceManager should only pull this trigger when we are Operational,
    // OR RemoteController::Tick() called this function following an expiry,
    // in which case the InControlStation will be nullptr
    _DEBUG_ASSERT_( ( OperatingConditionManager::IsOperational() ||
                    ( remoteController.ControlStationInControl() == nullptr ) ) );

    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        if ( remoteController.ControlStationInControl() == nullptr )
        {
            // PENDING:(WLF:-XCIU-:) This happens when NO-ONE is in-control, and AFAIK, this is also what will happen if the OTHER XCIU is
            // in-control - as the OTHER XCIU Station is not part of THIS XCIU's System Model.
            // In this case we have no idea what Address it claimed. And even if we did it's probably irrelevant as it is probably on another
            // J1939 Network - so output Null Address...
            _stationInControl = XCTypes::Address::Null;
            _xciInControl = false;
        }
        else
        {
            if ( remoteController.ControlStationInControl()->Name() == XCIUControlInterfaceParameters::XCIName() )
            {
                // IT'S US!!! Fetch our own Address...
                _stationInControl = (XCTypes::Address)XCPAddressManager::ToAddress( XCTypes::Function::ExternalControlInterface, 0 );
                _xciInControl = true;
            }
            else
            {
                _stationInControl = (XCTypes::Address)XCPAddressManager::ToAddress( remoteController.ControlStationInControl()->GlobalIndex() );
                _xciInControl = false;
            }
        }
        _pcontrolSetInControl = remoteController.RemoteControlSetInControl();

        // Update the InControl field on the OperatingPositionStatus message.
        if ( _pcontrolSetInControl != nullptr )
        {
            auto* psender = FindOperatingPositionStatusSender( _pcontrolSetInControl->ParentOperatingPosition() );
            if ( psender != nullptr )
            {
                // Note that we don't update the message for the OperatingPosition that was in-control previously. It will be updated
                // prior to the next time it is sent, on tick.
                bool changed = UpdateOperatingPositionStatus( *psender, nullptr );
                SendOperatingPositionStatus( *psender, changed );
            }
        }
    }
}

void XCPOutputManager::HandleControlTransferLockedUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                           const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        _controlLocked = remoteController.ControlTransferLocked().Value( false );
    }
}

void XCPOutputManager::HandleRemoteNotificationLevelUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                             const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        // Default all to 'Not Present'
        _alarmPresent = remoteController.AlarmPresent().Value( false );
        _warningPresent = remoteController.WarningPresent().Value( false );
        _cautionPresent = remoteController.CautionPresent().Value( false );
    }
}

void XCPOutputManager::HandleAutopilotStateUpdated( SystemModels::AVX3::AutopilotController& autopilotController,
                                                    const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( MembershipManager::IsLastSeenLeader( *autopilotController.BoundUnit() ) )
    {
        _onAutopilot = autopilotController.AutopilotState().Value( HJTypes::AutopilotState::Error ) == HJTypes::AutopilotState::Engaged;
    }
}

void XCPOutputManager::HandleControlModeAndActionUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                          const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        _advancedControlMode = ToAdvancedControlMode( remoteController.ControlMode().Value( HJTypes::ControlMode::Invalid ),
                                                      remoteController.ControlAction().Value( HJTypes::ControlAction::Invalid ) );
        _onAdvancedControl = remoteController.ControlMode().Equals( HJTypes::ControlMode::StationKeeping ) ||
                             remoteController.ControlMode().Equals( HJTypes::ControlMode::VirtualAnchor ) ||
                             remoteController.ControlMode().Equals( HJTypes::ControlMode::Velocity ) ||
                             remoteController.ControlMode().Equals( HJTypes::ControlMode::HeadingAndVelocity ) ||
                             remoteController.ControlMode().Equals( HJTypes::ControlMode::HeadingAndSurgeThrust ) ||
                             remoteController.ControlMode().Equals( HJTypes::ControlMode::YawThrustAndVelocity );
    }
}

void XCPOutputManager::HandleVesselPowerModeUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                     const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        _electricAndHybridVesselStatusMessage.VesselPowerMode = ToVesselPowerMode( remoteController.VesselPowerMode().Value( AVX3Types::VesselPowerMode::Invalid ) );
    }
}

void XCPOutputManager::HandleRemoteAvailabilityUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                        const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        _jetAnchorModesAreAvailable = remoteController.StationKeepingIsAvailable().Value( false ) ||
                                      remoteController.VirtualAnchorIsAvailable().Value( false );
        _headingAndVelocityModesAreAvailable = remoteController.HeadingAndVelocityIsAvailable().Value( false );
        _propulsionLinesAreAvailable = remoteController.PropulsionLinesAreAvailable().Value( false );
    }
}

void XCPOutputManager::HandleRemoteHybridAvailabilityUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                              const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        _electricAndHybridVesselStatusMessage.HybridAutomaticIsAvailable = remoteController.HybridAutomaticIsAvailable().Value( false );
        _electricAndHybridVesselStatusMessage.HybridElectricIsAvailable = remoteController.HybridElectricIsAvailable().Value( false );
        _electricAndHybridVesselStatusMessage.HybridGenerationIsAvailable = remoteController.HybridGenerationIsAvailable().Value( false );
        _electricAndHybridVesselStatusMessage.HybridDieselIsAvailable = remoteController.HybridDieselIsAvailable().Value( false );
        _electricAndHybridVesselStatusMessage.HybridBoostIsAvailable = remoteController.HybridBoostIsAvailable().Value( false );
        _electricAndHybridVesselStatusMessage.ShoreChargingStartIsAvailable = remoteController.ShoreChargingStartIsAvailable().Value( false );
        _electricAndHybridVesselStatusMessage.ShoreChargingStopIsAvailable = remoteController.ShoreChargingStopIsAvailable().Value( false );
    }
}

void XCPOutputManager::HandleRemoteElectricalSystemControlAvailabilityUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                                               const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        _electricAndHybridVesselStatusMessage.ShoreChargingStartIsAvailable = remoteController.ShoreChargingStartIsAvailable().Value( false );
        _electricAndHybridVesselStatusMessage.ShoreChargingStopIsAvailable = remoteController.ShoreChargingStopIsAvailable().Value( false );

        static_assert( SystemModels::AVX3::RemoteElectricalSystemControlAvailabilitySources::ElectricalSystemCount == 2,
                       "The implementation here only supports two Electrical Systems" );

        static_assert( _electricAndHybridVesselStatusMessage.ElectricalSystemStopIsAvailableCapacity == 2 );
        _electricAndHybridVesselStatusMessage.ElectricalSystemStopIsAvailable[0] = remoteController.ElectricalSystemStopIsAvailable( 0 ).Value( false );
        _electricAndHybridVesselStatusMessage.ElectricalSystemStopIsAvailable[1] = remoteController.ElectricalSystemStopIsAvailable( 1 ).Value( false );

        static_assert( _electricAndHybridVesselStatusMessage.ElectricalSystemSwitchboardStartIsAvailableCapacity == 2 );
        _electricAndHybridVesselStatusMessage.ElectricalSystemSwitchboardStartIsAvailable[0] = remoteController.ElectricalSystemSwitchboardStartIsAvailable( 0 ).Value( false );
        _electricAndHybridVesselStatusMessage.ElectricalSystemSwitchboardStartIsAvailable[1] = remoteController.ElectricalSystemSwitchboardStartIsAvailable( 1 ).Value( false );

        static_assert( _electricAndHybridVesselStatusMessage.ElectricalSystemGensetStartIsAvailableCapacity == 2 );
        _electricAndHybridVesselStatusMessage.ElectricalSystemGensetStartIsAvailable[0] = remoteController.ElectricalSystemGensetStartIsAvailable( 0 ).Value( false );
        _electricAndHybridVesselStatusMessage.ElectricalSystemGensetStartIsAvailable[1] = remoteController.ElectricalSystemGensetStartIsAvailable( 1 ).Value( false );

        static_assert( _electricAndHybridVesselStatusMessage.BeginGensetWarmUpIsAvailableCapacity == 2 );
        _electricAndHybridVesselStatusMessage.BeginGensetWarmUpIsAvailable[0] = remoteController.BeginGensetWarmUpIsAvailable( 0 ).Value( false );
        _electricAndHybridVesselStatusMessage.BeginGensetWarmUpIsAvailable[1] = remoteController.BeginGensetWarmUpIsAvailable( 1 ).Value( false );

        static_assert( _electricAndHybridVesselStatusMessage.CancelGensetWarmUpIsAvailableCapacity == 2 );
        _electricAndHybridVesselStatusMessage.CancelGensetWarmUpIsAvailable[0] = remoteController.CancelGensetWarmUpIsAvailable( 0 ).Value( false );
        _electricAndHybridVesselStatusMessage.CancelGensetWarmUpIsAvailable[1] = remoteController.CancelGensetWarmUpIsAvailable( 1 ).Value( false );
    }
}

void XCPOutputManager::HandleIndicatedNotificationUpdated( SystemModels::AVX3::NotificationIndicator& notificationIndicator,
                                                           const SystemModels::AVX3::SourceEvents& eventFlags )
{
    auto* pparentOperatingPosition = notificationIndicator.ParentOperatingPosition();
    auto* psender = FindOperatingPositionStatusSender( pparentOperatingPosition );

    if ( psender != nullptr )
    {
        bool changed = UpdateOperatingPositionStatus( *psender, &notificationIndicator );
        SendOperatingPositionStatus( *psender, changed );
    }
}

void XCPOutputManager::HandleEnergyStorageSystemStatusUpdated( HamJet::Models::SystemModels::AVX3::EnergyStorageSystem& ess,
                                                               const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
{
    // The XCIU System Model only has the Combined ESS Status which is provided by the vessel controller,
    // which is also our leader. We only want to follow updates from the vessel controller which is
    // currently our leader.
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( !MembershipManager::IsLastSeenLeader( *ess.BoundUnit() ) )
    {
        return;
    }

    // Handle both Updates and Expiries:
    const auto timeRemaining = ess.TimeRemainingAtCurrentDischargePower().Value( HJTypes::TimeIntervalSuperHigh::Error );
    _electricRangeFeedbackMessage.TimeRemaining = ToNumericXCType<decltype( _electricRangeFeedbackMessage.TimeRemaining )>( timeRemaining );

    // Distance is only available if an ACU is fitted and has a fix. Additionally, we return ::NotFitted when the vessel's velocity is below the
    // threshold parameter.
    // PENDING: We could send ::Error in this case that a fix is unavailable if that enables some explicit HMI for this scenario.
    XCTypes::RangeDistance rangeDistance = XCTypes::RangeDistance::NotFitted;

    HJTypes::Velocity vesselSpeedThreshold = XCIUControlInterfaceParameters::EHDUInterfaceVesselSpeedThreshold();

    // Now set Distance Remaining, which depends on the Time combined with the surge velocity from the ACU:
    if ( _electricRangeFeedbackMessage.TimeRemaining == XCTypes::RangeTime::Unlimited )
    {
        // In this case we return ::Unlimited, which will hide both of these fields on the HMI
        rangeDistance = XCTypes::RangeDistance::Unlimited;
    }
    else if ( auto* padvancedController = SystemModelManager::Instance().SystemModel().AdvancedControllers().ItemIfExists( 0 );
              padvancedController != nullptr )
    {
        auto surgeVelocity = padvancedController->SurgeVesselVelocityFeedback().Value( HJTypes::VelocityBipolar::Values::NotFitted );
        auto swayVelocity = padvancedController->SwayVesselVelocityFeedback().Value( HJTypes::VelocityBipolar::Values::NotFitted );

        if ( surgeVelocity.IsInRange() && swayVelocity.IsInRange() && IsInRange(timeRemaining) )
        {
            // Calculate the abs vessel speed in any direction using Pythagoras.
            auto vesselSpeed = Convert::FloatTo<HJTypes::Velocity>( Magnitude( surgeVelocity.ToFloat(), swayVelocity.ToFloat() ) );

            // Only report the range estimate if speed is above the configured threshold.
            if ( !vesselSpeedThreshold.IsInRange() ||
                 ( vesselSpeed >= vesselSpeedThreshold ) )
            {
                // Vessel speed is in m/s, timeRemaining is in s, distance is in m. Thanks to using SI units consistently,
                // this doesn't need any extra conversion.
                rangeDistance = Convert::MultiplyTo<XCTypes::RangeDistance>( surgeVelocity, timeRemaining )
                                    .value_or( XCTypes::RangeDistance::Unlimited );
            }
        }
    }
    // else { use the default value for rangeDistance }

    _electricRangeFeedbackMessage.DistanceRemaining = rangeDistance;

    _electricRangeFeedbackMessage.TimeToFullCharge = ToNumericXCType<decltype( _electricRangeFeedbackMessage.TimeToFullCharge )>(
        ess.TimeToFullCharge().Value( HJTypes::TimeIntervalSuperHighShortisher::Error )
    );
}

bool XCPOutputManager::HandleAdvancedControlGPSDynamicsRequest( NetworkPortReference sourceNetwork,
                                                                Address sourceAddress,
                                                                Address destinationAddress,
                                                                AcknowledgementMessage& ack )
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return false;
    }
    // Default to NOT sending a ACK/NACK (if we don't recognise the Address this will be the default)
    bool gotData = true;
    // Set up the Acknowledgement to be a NACK if the Request fails..
    ack.ControlByte = ISO11783Types::AcknowledgementType::NACK;

    auto* pport = NetworkService::Port( externalNetwork );
    if ( ( pport->LocalAddress() == destinationAddress ) )
    {
        if ( auto* padvancedController = SystemModelManager::Instance().SystemModel().AdvancedControllers().ItemIfExists( 0 );
             padvancedController != nullptr )
        {

            auto gpsVelocityNorth = ToNumericXCType<XCTypes::Velocity>( padvancedController->NorthVelocity().Value( HJTypes::VelocityBipolar::Error ) );
            auto gpsVelocityEast = ToNumericXCType<XCTypes::Velocity>( padvancedController->EastVelocity().Value( HJTypes::VelocityBipolar::Error ) );
            auto gpsHeading = ToNumericXCType<XCTypes::Heading>( padvancedController->Heading().Value( HJTypes::AngleDegreesShortish::Error ) );
            auto gpsRateOfTurn = ToNumericXCType<XCTypes::RateOfTurn>( padvancedController->YawVesselVelocityFeedback().Value( HJTypes::AngularVelocityBipolar::Error ) );

            XCProtocol::AdvancedControlGPSDynamics message( gpsVelocityNorth,
                                                            gpsVelocityEast,
                                                            gpsHeading,
                                                            gpsRateOfTurn );

            (void)NetworkService::Send( &message, externalNetwork, sourceAddress );
        }
        else
        {
            // No ACU in the system
            gotData = false;
        }
    }
    else
    {
        // Unrecognised (or Global) Address - WTF??? Ignore...
    }

    return !gotData;
}

bool XCPOutputManager::HandleAdvancedControlGPSPositionAndAccuracyRequest( NetworkPortReference sourceNetwork,
                                                                              Address sourceAddress,
                                                                              Address destinationAddress,
                                                                              AcknowledgementMessage& ack )
{

    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return false;
    }

    // Default to NOT sending a ACK/NACK (if we don't recognise the Address this will be the default)
    bool gotData = true;
    // Set up the Acknowledgement to be a NACK if the Request fails..
    ack.ControlByte = ISO11783Types::AcknowledgementType::NACK;

    auto* pport = NetworkService::Port( externalNetwork );
    if ( (pport->LocalAddress() == destinationAddress) )
    {
        if ( auto* padvancedController = SystemModelManager::Instance().SystemModel().AdvancedControllers().ItemIfExists( 0 );
             padvancedController != nullptr )
        {
            XCTypes::LatitudeDegrees latitudeDegrees = XCTypes::LatitudeDegrees::Unknown;
            XCTypes::FractionOfADegree latitudeFraction = XCTypes::FractionOfADegree::Error;
            XCTypes::LongitudeDegrees longitudeDegrees = XCTypes::LongitudeDegrees::Unknown;
            XCTypes::FractionOfADegree longitudeFraction = XCTypes::FractionOfADegree::Error;

            SplitLatitudeDegreesAndFractions( padvancedController->Latitude().Value( HJTypes::AngleDegreesBipolarLong::Error ),
                                                              latitudeDegrees, latitudeFraction );
            SplitLongitudeDegreesAndFractions( padvancedController->Longitude().Value( HJTypes::AngleDegreesBipolarLong::Error ),
                                                               longitudeDegrees, longitudeFraction );

            auto numberOfSatellites = ToNumericXCType<XCTypes::Satellites>( padvancedController->SatelliteCount().Value( HJTypes::CountShorter::Error ) );
            auto hdop = ToNumericXCType<XCTypes::HDOP>( padvancedController->HDOP().Value( HJTypes::PercentageLowShort::Error ) );


            XCProtocol::AdvancedControlGPSPositionAndAccuracy message( latitudeDegrees,
                                                                       latitudeFraction,
                                                                       longitudeDegrees,
                                                                       longitudeFraction,
                                                                       numberOfSatellites,
                                                                       hdop );
            (void)NetworkService::Send( &message, externalNetwork, sourceAddress );
        }
        else
        {
            // No ACU in the system
            gotData = false;
        }
    }
    else
    {
        // Unrecognised (or Global) Address - WTF??? Ignore...
    }

    return !gotData;
}


// ===== "Tick"-triggered 'Send' Functions =====

void XCPOutputManager::SendSystemStatus()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) ||
         ( !OperatingConditionManager::IsOperational() && !MembershipManager::IsStopped() ) )
    {
        // No Network yet or (Not Operational AND Not Stopped) - don't do anything
        return;
    }
    // Are we 'Stopped' (In Setup)?
    bool inSetup = MembershipManager::IsStopped();
    // Determine if ANY Propulsion-Line is in Backup - and check for 'Stopped' (In Setup) while we're there
    bool inBackup = false;
    auto& systemModel = SystemModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        // Only SET these flags - never CLEAR (so that we are essentially doing an 'OR' operation)
        auto& propulsionLine = iterator.Item();
        if ( propulsionLine.Mode().Equals( AVX3Types::PropulsionLineMode::Backup ) )
        {
            inBackup = true;
        }
        if ( auto* punit = propulsionLine.BoundUnit();
             punit != nullptr )
        {
            auto* pnode = punit->NodeByNumber( 0 );
            if ( ( pnode != nullptr ) && pnode->IsStopped() )
            {
                inSetup = true;
            }
            pnode = punit->NodeByNumber( 1 );
            if ( ( pnode != nullptr ) && pnode->IsStopped() )
            {
                inSetup = true;
            }
        }
    }

    XCProtocol::SystemStatus message( _stationInControl,
                                      _controlLocked,
                                      inBackup,
                                      inSetup,
                                      _alarmPresent,
                                      _warningPresent,
                                      _cautionPresent );
    // Send from our Claimed Address - which will be an XCI Address
    (void)NetworkService::Send( &message, externalNetwork );
}

void XCPOutputManager::SendExternalControlInterface()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return;
    }

    // The following TransferDetail values are NOT checked for the listed reasons:
    //  - "Prohibited" : The AVX3 system does not prohibit the XCIU from taking control outside of the already implemented reasons
    //  - "Currently Changing" : The AVX3 system changes control quickly enough that this is not needed
    //  - "Currently In Conflict" : There is one source of truth for who is in control so there are no conflicts in the AVX3 system
    //  - "In Backup" : AVX3 allows control transfers while in backup control
    //  - "Reverse Non-Zero" : This is covered by the IncorrectDemands check
    //  - "Throttle High" : This is covered by the IncorrectDemands check
    //  - "Alarm Present" : AVX3 allows control transfers while Alarms are present
    XCTypes::TransferDetail detail = XCTypes::TransferDetail::Unknown;
    // According to the Protocol Definition:
    // "Set if the XCI and external demands are in an appropriate state to take control. Set if the XCI is currently in control."
    bool transferOK = false;

    if ( _xciInControl )
    {
        detail = XCTypes::TransferDetail::InControl;
        transferOK = true;
    }
    else if ( !XCPInputManager::DemandIsInRange() )
    {
        // One or more of the external demands is missing, in error, or otherwise invalid - Deny.
        //  '86218_b HamiltonJet External Control Protocol' : 4.1 Fault Handling
        //      "Any invalid signal will prevent transfer to external control."
        detail = XCTypes::TransferDetail::InvalidDemands;
    }
    else if ( _controlLocked )
    {
        // Another is in control and is LOCKED - Deny.
        detail = XCTypes::TransferDetail::OtherIsLocked;
    }
    else if ( XCPInputManager::TransferDemandWillBeDenied() )
    {
        // Transfer will be denied for some reason that is not covered above or below...
        detail = XCTypes::TransferDetail::Denied;
    }
    else if ( XCPInputManager::DemandAtZeroSpeedIdleOrCentred() )
    {
        // Can always transfer if the Reverse input is Zero-Speed+Idle OR the Three-Axis Input is centred
        // NOTE that we use AVX Rules - not the blueARROW rules from the XCP spec
        // Refer #7791: http://hamctl/trac/ticket/7791
        detail = XCTypes::TransferDetail::AtZeroSpeed;
        transferOK = true;
    }
    else if ( _stationInControl == XCTypes::Address::Null )
    {
        // No-one is in control, and we're not at zero speed
        detail = XCTypes::TransferDetail::IncorrectDemands;
    }
    else
    {
        // Another is in control - Can transfer if using Targeted demands and the demands match the current Feedback, OR
        // using Heading And Velocity demands and they match the current vessel Feedback.
        // NOTE: Three-Axis can only take control if centered and that was checked for earlier...
        transferOK = XCPInputManager::DemandMatchesFeedback( detail );
    }

    // "On Forced Local" = set true if ANY Propulsion-Line is in Local Control mode OR has its Engine under local control.
    // PENDING: This should always be false for AVX. The above interpretation and below implementation is a misunderstanding.
    bool anyInLocal = false;
    auto& systemModel = SystemModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        auto& pline = iterator.Item();
        anyInLocal = pline.Mode().Equals( AVX3Types::PropulsionLineMode::Local ) ? true : anyInLocal;
        anyInLocal = ( pline.Engine() != nullptr ) && pline.Engine()->InLocal().Value( false ) ? true : anyInLocal;
    }
    // "Demand Timeout" = set true if the XCIU has not seen a valid ("in-range") demand for ANY one or more of the control surfaces for >= 5 seconds.
    // We only raise the "Demand Timeout" Fault if we are 'In-Control' (See #7795 - Comment 7 (http://hamctl/trac/ticket/7795#comment:7))
    // BUT we still raise the XCP-side "Demand Timeout" Flag regardless of the 'In-Control' State...
    bool demandHasTimedOut = XCPInputManager::AnyControlSignalLost();

    XCProtocol::ExternalControlInterface message( _xciInControl, _xciInControl && _controlLocked, _onAutopilot, transferOK, _onAdvancedControl,
                                                  // 'On Test' is currently always 'false' for AVX
                                                  false,
                                                  anyInLocal, demandHasTimedOut, detail,
                                                  // 'On DPI' and 'On Override' are currently always 'false' for AVX
                                                  false, false );
    // Send from our Claimed Address - which will be an XCI Address
    (void)NetworkService::Send( &message, externalNetwork );
}

void XCPOutputManager::SendAutopilotStatus()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return;
    }
    // Only send the message IF there is an Autopilot in the System - otherwise there is no point using up bandwidth...
    auto& systemModel = SystemModelManager::Instance().SystemModel();
    if ( systemModel.Autopilots().Count() > 0 )
    {
        // There is only ever ONE Autopilot in an AVX System (at least for now...)
        static_assert( SystemConstraints::MaximumAutopilots == 1, "Invalid assumption about Maximum number of Autopilots" );

        auto& autopilot = systemModel.Autopilots().Item( 0 );
        XCTypes::Percentage autopilotOrder =
                                ToNumericXCType<XCTypes::Percentage>( autopilot.AutopilotSteeringInput().Value( HJTypes::SignalBipolar::Error ) );
        XCTypes::Discrete isEngaged = ToDiscrete( autopilot.AutopilotActivated().Latched() );

        XCProtocol::AutopilotStatus message( autopilotOrder, isEngaged );
        // Send from our Claimed Address - which will be an XCI Address
        (void)NetworkService::Send( &message, externalNetwork );
    }
}

void XCPOutputManager::SendWaterjetSteeringStatus()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return;
    }
    // Send out a WaterjetSteeringStatus message for every Propulsion Line in the System Model
    auto& systemModel = SystemModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        auto& propulsionLine = iterator.Item();
        auto sourceAddress = XCPAddressManager::ToAddress( propulsionLine.BoundLocation() );
        if ( sourceAddress == ISO11783Protocol::Address::AddressNull )
        {
            continue;
        }
        auto steeringFeedback = propulsionLine.IndicationSteeringFeedback().Value( HJTypes::PercentageBipolarShortish::Error );
        auto position = ToNumericXCType<XCTypes::Percentage>( steeringFeedback );

        XCProtocol::WaterjetSteeringStatus message( position );
        (void)NetworkService::SendFrom( &message, sourceAddress, externalNetwork );
    }
}

void XCPOutputManager::SendWaterjetReverseStatus()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return;
    }
    // Send out a WaterjetReverseStatus message for every Propulsion Line in the System Model
    auto& systemModel = SystemModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        auto& propulsionLine = iterator.Item();
        auto sourceAddress = XCPAddressManager::ToAddress( propulsionLine.BoundLocation() );
        if ( sourceAddress == ISO11783Protocol::Address::AddressNull )
        {
            continue;
        }
        auto reverseFeedback = propulsionLine.IndicationReverseFeedback().Value( HJTypes::PercentageBipolarShortish::Error );
        auto position = ToNumericXCType<XCTypes::Percentage>( reverseFeedback );
        auto linearFeedback = propulsionLine.JetReverse()->LinearReverseFeedback().Value( HJTypes::Signal::Error );
        auto linearPosition = ToNumericXCType<XCTypes::PercentageSingleSided>( linearFeedback );

        XCProtocol::WaterjetReverseStatus message( position, linearPosition );
        (void)NetworkService::SendFrom( &message, sourceAddress, externalNetwork );
    }
}

void XCPOutputManager::SendThrustBearing()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return;
    }
    // Send out a ThrustBearing message for every Propulsion Line in the System Model
    auto& systemModel = SystemModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        auto& propulsionLine = iterator.Item();
        auto sourceAddress = XCPAddressManager::ToAddress( propulsionLine.BoundLocation() );
        if ( sourceAddress == ISO11783Protocol::Address::AddressNull )
        {
            continue;
        }
        XCTypes::PercentageShort oilLevel = XCTypes::PercentageShort::NotFitted;
        XCTypes::Temperature oilTemp = XCTypes::Temperature::NotFitted;
        XCTypes::Discrete oilLevelOK = XCTypes::Discrete::NotFitted;
        XCTypes::Discrete oilTempOK = XCTypes::Discrete::NotFitted;
        XCTypes::Discrete oilFlowOK = XCTypes::Discrete::NotFitted;

        // The 'Jet Steering' System Function provides Thrust Bearing sources...
        if ( propulsionLine.JetSteering() != nullptr )
        {
            auto& jet = *( propulsionLine.JetSteering() );

            oilLevel = ToNumericXCType<XCTypes::PercentageShort>( jet.BearingOilLevel().Value( HJTypes::PercentageShort::Error ) );
            oilTemp = ToNumericXCType<XCTypes::Temperature>( jet.BearingOilTemperature().Value( HJTypes::TemperatureBipolarShortish::Error ) );
            oilLevelOK = ToDiscrete( jet.BearingOilLevelOK().Latched() );
            oilTempOK = ToDiscrete( jet.BearingOilTemperatureOK().Latched() );
            oilFlowOK = ToDiscrete( jet.BearingOilPressureOK().Latched() );
        }

        XCProtocol::ThrustBearing message( oilLevel, oilTemp, oilLevelOK, oilTempOK, oilFlowOK );
        (void)NetworkService::SendFrom( &message, sourceAddress, externalNetwork );
    }
}

void XCPOutputManager::SendHydraulicPowerUnit()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return;
    }
    // Send out a HydraulicPowerUnit message for every Propulsion Line in the System Model
    auto& systemModel = SystemModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        auto& propulsionLine = iterator.Item();
        auto sourceAddress = XCPAddressManager::ToAddress( propulsionLine.BoundLocation() );
        if ( sourceAddress == ISO11783Protocol::Address::AddressNull )
        {
            continue;
        }
        XCTypes::PercentageShort oilLevel = XCTypes::PercentageShort::NotFitted;
        XCTypes::Temperature oilTemp = XCTypes::Temperature::NotFitted;
        XCTypes::Pressure oilPressure = XCTypes::Pressure::NotFitted;
        XCTypes::Discrete oilLevelOK = XCTypes::Discrete::NotFitted;
        XCTypes::Discrete oilTempOK = XCTypes::Discrete::NotFitted;
        XCTypes::Discrete oilPressureOK = XCTypes::Discrete::NotFitted;
        XCTypes::Discrete powerPresent = XCTypes::Discrete::NotFitted;

        // The 'Jet Reverse' System Function provides Hydraulic Oil sources...
        if ( propulsionLine.JetReverse() != nullptr )
        {
            auto& jet = *( propulsionLine.JetReverse() );

            oilLevel = ToNumericXCType<XCTypes::PercentageShort>( jet.HydraulicOilLevel().Value( HJTypes::PercentageShort::Error ) );
            oilTemp = ToNumericXCType<XCTypes::Temperature>( jet.HydraulicOilTemperature().Value( HJTypes::TemperatureBipolarShortish::Error ) );
            oilPressure = ToNumericXCType<XCTypes::Pressure>( jet.HydraulicOilPressure().Value( HJTypes::PressureShort::Error ) );
            oilLevelOK = ToDiscrete( jet.HydraulicOilLevelOK().Latched() );
            oilTempOK = ToDiscrete( jet.HydraulicOilTemperatureOK().Latched() );
            oilPressureOK = ToDiscrete( jet.HydraulicOilPressureOK().Latched() );
        }
        // And the PropulsionLine itself reports whether there's power present
        if ( propulsionLine.PropulsionOutputController() != nullptr )
        {
            powerPresent = ToDiscrete( propulsionLine.PropulsionOutputController()->HydraulicPowerIsPresent().Latched() );
        }

        XCProtocol::HydraulicPowerUnit message( oilLevel, oilTemp, oilPressure, oilLevelOK, oilTempOK, oilPressureOK, powerPresent );
        (void)NetworkService::SendFrom( &message, sourceAddress, externalNetwork );
    }
}

void XCPOutputManager::SendWaterjetControllerStatus()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return;
    }
    // Send out a HydraulicPowerUnit message for every Propulsion Line in the System Model
    auto& systemModel = SystemModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        auto& propulsionLine = iterator.Item();
        auto sourceAddress = XCPAddressManager::ToAddress( propulsionLine.BoundLocation() );
        if ( sourceAddress == ISO11783Protocol::Address::AddressNull )
        {
            continue;
        }
        bool inBackup = propulsionLine.Mode().Equals( AVX3Types::PropulsionLineMode::Backup );

        // Report Error for 'Under Local Control' if the source is dysfunctional.
        // PENDING: It would be better to report NotFitted on systems without local control
        //          (e.g. all AVXexpress vessels and some AVX ones). This would require a node record
        //          change as currently the XCIU has no way of knowing if it is fitted or not.
        //          For now, if local control isn't fitted we'll always report Off - which isn't incorrect.
        XCTypes::Discrete underLocalControl = []( auto mode )-> XCTypes::Discrete
        {
            if ( mode == AVX3Types::PropulsionLineMode::Unknown )
            {
                return XCTypes::Discrete::Error;
            }
            else if ( mode == AVX3Types::PropulsionLineMode::Local )
            {
                return XCTypes::Discrete::On;
            }
            else
            {
                return XCTypes::Discrete::Off;
            }
        }( propulsionLine.Mode().Value( AVX3Types::PropulsionLineMode::Unknown ) );

        bool jetAvailable = false;
        // Determine if this jet is available. For the jet to be available the following conditions need to be satisfied:
        //  - Engine not missing
        //  - Engine not in backup
        //  - Engine not in shutdown
        //  - Engine not in local control
        //  - Engine not in setup
        //  - Gearbox feedback in drive( if gearbox is fitted )
        //  - Jet has hydraulic power
        //  - Steering feedback in range
        //  - Reverse feedback in range
        // The AVX3 system is unable to check the following conditions as either it is
        // not a valid state in AVX or we are unable to check it
        //  - Engine following up
        //  - Jet not missing
        //  - Jet not in backup
        //  - Jet not in setup
        //  - Jet not stuck (but we could detect this by a propulsion-line error)

        if ( !propulsionLine.Engine()->State().IsDysfunctional() &&
             propulsionLine.Engine()->State().NotEquals( HJTypes::Discrete::Off ) )
        {
            if ( propulsionLine.Mode().Equals( AVX3Types::PropulsionLineMode::Remote ) &&
                 propulsionLine.Engine()->InLocal().Equals( false ) )
            {
                if ( propulsionLine.ControlShaftEngagementFeedback().Equals( HJTypes::GearboxState::Drive ) ||
                     propulsionLine.ControlShaftEngagementFeedback().Equals( HJTypes::GearboxState::NotFitted ) )
                {
                    if ( propulsionLine.JetReverse() != nullptr && propulsionLine.JetSteering() != nullptr )
                    {
                        if ( propulsionLine.JetReverse()->HydraulicOilPressureOK().Value( false ) &&
                             IsInRange( propulsionLine.IndicationReverseFeedback().Value( HJTypes::PercentageBipolarShortish::Error ) ) &&
                             IsInRange( propulsionLine.IndicationSteeringFeedback().Value( HJTypes::PercentageBipolarShortish::Error ) ) )
                        {
                            jetAvailable = true;
                        }
                    }
                }
            }
        }

        XCTypes::Discrete hasFault = XCTypes::Discrete::Error;
        if ( ( propulsionLine.PropulsionErrorController() != nullptr ) &&
             !propulsionLine.PropulsionErrorController()->PropulsionLineErrorList().IsDysfunctional() )
        {
            bool hasRelevantError = NotificationDataUtilities::CheckForPropulsionLineErrors( propulsionLine, ErrorCategorisation::JetFaultErrors );
            hasFault = hasRelevantError ? XCTypes::Discrete::On : XCTypes::Discrete::Off;
        }

        XCProtocol::WaterjetControllerStatus message( inBackup, jetAvailable, underLocalControl, hasFault );
        (void)NetworkService::SendFrom( &message, sourceAddress, externalNetwork );
    }
}

void XCPOutputManager::SendShaftStatus()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return;
    }
    // Send out a ShaftStatus message for every Propulsion Line in the System Model
    auto& systemModel = SystemModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        auto& propulsionLine = iterator.Item();
        auto sourceAddress = XCPAddressManager::ToAddress( propulsionLine.BoundLocation() );
        if ( sourceAddress == ISO11783Protocol::Address::AddressNull )
        {
            continue;
        }
        auto rpm = ToNumericXCType<XCTypes::RPM>( propulsionLine.IndicationJetShaftSpeedFeedback().Value( HJTypes::RPM::Error ) );
        auto shaftDirection = ToShaftDirection( propulsionLine.ControlShaftEngagementFeedback().Latched() );
        auto shaftBrakeStatus = ToShaftBrakeStatus( propulsionLine.ShaftBrakeStatus().Value( HJTypes::ShaftBrakeStatus::Error ) );
        auto powerLimitIsActive = ToDiscrete( propulsionLine.PowerLimitIsActive().Latched() );

        XCProtocol::ShaftStatus message( rpm, shaftDirection, shaftBrakeStatus, powerLimitIsActive );
        (void)NetworkService::SendFrom( &message, sourceAddress, externalNetwork );
    }
}

void XCPOutputManager::SendTransmissionStatus()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return;
    }
    // Send out a TransmissionStatus message for every Propulsion Line in the System Model
    auto& systemModel = SystemModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        auto& propulsionLine = iterator.Item();
        auto sourceAddress = XCPAddressManager::ToEngineAddress( propulsionLine.BoundLocation() );
        if ( sourceAddress == ISO11783Protocol::Address::AddressNull )
        {
            continue;
        }

        XCTypes::Discrete shiftInhibitInput = XCTypes::Discrete::NotFitted;
        XCTypes::ShiftDetail shiftDetail = XCTypes::ShiftDetail::NoGearbox;
        XCTypes::TransmissionGear currentGear = XCTypes::TransmissionGear::Error;
        if ( propulsionLine.Gearbox() != nullptr )
        {
            auto& gearbox = *propulsionLine.Gearbox();
            currentGear = ToTransmissionGear( gearbox.ControlGearboxFeedback().Latched() );

            if ( auto* pengine = propulsionLine.Engine(); pengine != nullptr )
            {
                bool engineIsInLocal = pengine->InLocal().Value( false );
                bool engineIsRunning = pengine->State().Equals( HJTypes::Discrete::On ) || pengine->State().Equals( HJTypes::Discrete::NotFitted );

                shiftInhibitInput = ToDiscrete( propulsionLine.Gearbox()->ShiftInhibitPinState().Latched() );

                if ( !_xciInControl )
                {
                    shiftDetail = XCTypes::ShiftDetail::NotInControl;
                }
                else if ( currentGear == XCTypes::TransmissionGear::NotFitted )
                {
                    shiftDetail = XCTypes::ShiftDetail::NoGearbox;
                }
                else if ( currentGear == XCTypes::TransmissionGear::Unknown )
                {
                    shiftDetail = XCTypes::ShiftDetail::Unknown;
                }
                else if ( ( shiftInhibitInput == XCTypes::Discrete::On ) || !engineIsRunning )
                {
                    shiftDetail = XCTypes::ShiftDetail::Inhibited;
                }
                else if ( propulsionLine.Mode().Equals( AVX3Types::PropulsionLineMode::ThrottleShutdown ) )
                {
                    // In Throttle-Shutdown - waiting for Throttle Demand to drop
                    shiftDetail = XCPInputManager::EngineDemandIsExpired( sourceAddress ) ? XCTypes::ShiftDetail::InvalidDemands
                                                                                          : XCTypes::ShiftDetail::ThrottleHigh;
                }
                else if ( engineIsInLocal || !propulsionLine.Mode().Equals( AVX3Types::PropulsionLineMode::Remote ) )
                {
                    // Engine in Local; OR Propulsion-Line in Backup or Local (or something NOT Remote anyway...)
                    shiftDetail = XCTypes::ShiftDetail::LocalControl;
                }
                else if ( XCPInputManager::EngineDemandIsExpired( sourceAddress ) )
                {
                    shiftDetail = XCTypes::ShiftDetail::InvalidDemands;
                }
                else
                {
                    auto requestedGear = XCPInputManager::RequestedGearboxState( propulsionLine.BoundLocation() );
                    // Use the actual Propulsion-Controller Output - we know we are under XCP control, and the Throttle hasn't expired, so
                    // the Propulsion-Controller is outputting SOMETHING based on our XCP Input.
                    // Using this value will very accurately reflect the willingness of the Propulsion-Line to change Gear...
                    auto throttleOutput = propulsionLine.PropulsionOutputController()->ThrottleOutput().Value( HJTypes::PercentageUnipolar::Error );
                    auto throttleLimit = ( requestedGear == XCTypes::TransmissionGear::Neutral ) ?
                                                XCIUControlInterfaceParameters::ThrottleOutputDisengageLimit( propulsionLine.BoundLocation() ) :
                                                XCIUControlInterfaceParameters::ThrottleOutputEngageLimit( propulsionLine.BoundLocation() ) ;

                    // Note that for Electric/Series vessels without a gearbox, shaft engagement control is still fitted,
                    // but there are (currently) no engage or disengage limits. The parameters will be set to NotFitted,
                    // and this will correctly be handled below.

                    if ( !IsInRange( throttleLimit ) )
                    {
                        // If no valid throttleLimit is set, use a value that will
                        // NEVER allow ThrottleHigh
                        throttleLimit = HJTypes::PercentageUnipolar::Maximum;
                    }

                    if ( !IsInRange( throttleOutput ) )
                    {
                        // Throttle demand is invalid
                        shiftDetail = XCTypes::ShiftDetail::InvalidDemands;
                    }
                    else if ( Convert::TypeTo<HJTypes::PercentageUnipolar>( throttleOutput ) >= throttleLimit )
                    {
                        // Gear shift will blocked by high throttle demand
                        shiftDetail = XCTypes::ShiftDetail::ThrottleHigh;
                    }
                    else if ( currentGear == requestedGear )
                    {
                        shiftDetail = XCTypes::ShiftDetail::Shifted;
                    }
                    // PENDING: CAP: NOTE that in future the Gearbox Interface Throttle Limits Indexing WILL be changing!!!
                    // For now they are expected to be in "Left-to-Right across the Back-of-the-Boat" order (which matches XCP-Function-Instance Order!).
                    // In the CAP future they will switch to being in `PropulsionLineMap::Index` order (aka "Sparsely-Populated" Order)...
                    else if ( requestedGear == XCTypes::TransmissionGear::Drive || requestedGear == XCTypes::TransmissionGear::Reverse )
                    {
                        if ( currentGear != XCTypes::TransmissionGear::Neutral )
                        {
                            shiftDetail = XCTypes::ShiftDetail::InvalidTransition;
                        }
                        else
                        {
                            shiftDetail = XCTypes::ShiftDetail::OK;
                        }
                    }
                    else if ( requestedGear == XCTypes::TransmissionGear::Neutral )
                    {
                        shiftDetail = XCTypes::ShiftDetail::OK;
                    }
                    else
                    {
                        shiftDetail = XCTypes::ShiftDetail::InvalidGear;
                    }
                }
            }
        }
        bool shiftOK = shiftDetail == XCTypes::ShiftDetail::OK || shiftDetail == XCTypes::ShiftDetail::Shifted;
        XCProtocol::TransmissionStatus message( currentGear, shiftInhibitInput, shiftOK, shiftDetail );
        (void)NetworkService::SendFrom( &message, sourceAddress, externalNetwork );
    }
}

void XCPOutputManager::SendEngineStatus()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return;
    }
    // Send out a EngineStatus message for every Propulsion Line in the System Model
    auto& systemModel = SystemModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        auto& propulsionLine = iterator.Item();
        auto sourceAddress = XCPAddressManager::ToEngineAddress( propulsionLine.BoundLocation() );
        if ( sourceAddress == ISO11783Protocol::Address::AddressNull )
        {
            continue;
        }
        XCTypes::RPM rpm = XCTypes::RPM::NotFitted;
        XCTypes::Discrete isRunning = XCTypes::Discrete::NotFitted;
        // NOTE: We have no means of detecting "Engine Is In Warm-up" from AVX.
        // We could create an engine model to estimate such information but we see no benefit in doing so.
        XCTypes::Discrete isInWarmup = XCTypes::Discrete::NotFitted;
        XCTypes::Discrete isInLocal = XCTypes::Discrete::NotFitted;

        if ( propulsionLine.Engine() != nullptr )
        {
            auto& engine = *propulsionLine.Engine();

            isInLocal = ToDiscrete( engine.InLocal().Latched() );
            isRunning = ToDiscrete( engine.State().Value( HJTypes::Discrete::Error ) );
            rpm = ToNumericXCType<XCTypes::RPM>( engine.RPM().Value( HJTypes::RPM::Error ) );
        }
        XCProtocol::EngineStatus message( rpm, isRunning, isInWarmup, isInLocal );
        (void)NetworkService::SendFrom( &message, sourceAddress, externalNetwork );
    }
}

void XCPOutputManager::SendEngineControllerStatus()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return;
    }
    // Send out a EngineControllerStatus message for every Propulsion Line in the System Model
    auto& systemModel = SystemModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        auto& propulsionLine = iterator.Item();
        auto sourceAddress = XCPAddressManager::ToEngineAddress( propulsionLine.BoundLocation() );
        if ( sourceAddress == ISO11783Protocol::Address::AddressNull )
        {
            continue;
        }
        bool inBackup = propulsionLine.Mode().Equals( AVX3Types::PropulsionLineMode::Backup );
        bool inThrottleShutdown = propulsionLine.Mode().Equals( AVX3Types::PropulsionLineMode::ThrottleShutdown );

        XCTypes::Discrete startIsAllowed = XCTypes::Discrete::NotFitted;
        if ( auto* pengine = propulsionLine.Engine(); pengine != nullptr )
        {
            startIsAllowed = ToDiscrete( pengine->StartIsAllowed().Latched() );
        }

        XCProtocol::EngineControllerStatus message( inThrottleShutdown, inBackup, startIsAllowed );
        (void)NetworkService::SendFrom( &message, sourceAddress, externalNetwork );
    }
}

/// Called on a Tick
///
/// Sends (0 or 1) Supply Status message on each call - cycles side A then B through
/// all the Propulsion Lines. Completes a full set, and repeats at 1Hz.
///
void XCPOutputManager::SendSupplyStatus()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return;
    }

    auto& propulsionLines = SystemModelManager::Instance().SystemModel().PropulsionLines();

    // Start with out-of-range index, and reset to 0 first time through
    static uint_fast8_t sendIndex = SupplyStatusTicksPerSecond+1;
    static_assert( SupplyStatusTicksPerSecond >= ( 2 * SystemConstraints::MaximumPropulsionLines ), "Not enough timeslots to cover all PropulsionLines" );
    if ( ++sendIndex >= SupplyStatusTicksPerSecond )
    {
        // Start with the first pline, sideA
        sendIndex = 0;
    }

    // change sides every time, but bump the pline every 2nd time
    bool sideB = ( sendIndex % 2 ) == 1;
    uint32_t propulsionLineIndex = sendIndex / 2;

    SystemModels::AVX3::PropulsionLine* ppropulsionLine = propulsionLines.ItemIfExists( propulsionLineIndex );

    if ( ppropulsionLine != nullptr )
    {
        auto supplyVoltage = ( sideB ? ppropulsionLine->SupplyBVoltage()
                                     : ppropulsionLine->SupplyAVoltage() ).Value( HJTypes::Voltage::Error );

        auto supplyStatus = ( sideB ? ppropulsionLine->SupplyBStatus()
                                    : ppropulsionLine->SupplyAStatus() ).Value( HJTypes::Discrete::Error );

        auto supplySource = sideB ? XCTypes::SupplySource::B
                                  : XCTypes::SupplySource::A;

        auto sourceAddress = XCPAddressManager::ToAddress( ppropulsionLine->BoundLocation() );
        if ( sourceAddress != ISO11783Protocol::Address::AddressNull )
        {
            XCProtocol::SupplyStatus message( ToNumericXCType<XCTypes::Voltage>( supplyVoltage ), supplySource, ToDiscrete( supplyStatus ) );
            NetworkService::SendFrom( &message, sourceAddress, externalNetwork );
        }
    }
}

void XCPOutputManager::SendAdvancedControlStatus()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return;
    }
    // Only send the message IF there is an Advanced Controller in the System - otherwise there is no point using up bandwidth...
    auto& systemModel = SystemModelManager::Instance().SystemModel();
    if ( auto* padvancedController = systemModel.AdvancedControllers().ItemIfExists( 0 );
         padvancedController != nullptr )
    {
        // PENDING:(WLF:-XCIU-:) Support for TWO Advanced Controllers not implemented yet - we only use the first one we can find...
        uint8_t sensorFlags = (uint8_t)XCTypes::SensorStatus::None;
        uint8_t controlFlags = (uint8_t)XCTypes::ControlStatus::None;

        if ( auto* pacUnit = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::AdvancedControlUnit>( padvancedController->BoundUnit() );
             pacUnit != nullptr )
        {
            constexpr HamJet::RTE::Collections::Flags SensorFaultyFaults(
            {
                AVX3Types::ACUControlFaultFlagID::GPSInput,
                AVX3Types::ACUControlFaultFlagID::DisallowedGPSSoftwareVersion
            } );
            constexpr HamJet::RTE::Collections::Flags SensorDegraded(
            {
                AVX3Types::ACUControlFaultFlagID::DegradedGPS,
                AVX3Types::ACUControlFaultFlagID::NoGPS,
                AVX3Types::ACUControlFaultFlagID::DegradedMotionSensor
            } );

            if ( pacUnit->ControlNode().FaultIsPresent( SensorFaultyFaults ) )
            {
                sensorFlags |= (uint8_t)XCTypes::SensorStatus::SensorFault;
            }
            if ( pacUnit->ControlNode().FaultIsPresent( SensorDegraded ) )
            {
                sensorFlags |= (uint8_t)XCTypes::SensorStatus::SensorDegraded;
            }
            if ( padvancedController->PositionFixStatus().Equals( HJTypes::PositionFixStatus::NoFix ) ||
                 padvancedController->PositionFixStatus().Equals( HJTypes::PositionFixStatus::Unknown ) )
            {
                sensorFlags |= (uint8_t)XCTypes::SensorStatus::SensorAcquiringLock;
            }

            if ( XCPAlarmManager::NotificationIsPresent( AVX3Types::NotificationID::AlarmJETanchorPoorGPSQuality ) )
            {
                controlFlags |= (uint8_t)XCTypes::SensorStatus::SensorFault;
            }
            if ( XCPAlarmManager::NotificationIsPresent( AVX3Types::NotificationID::WarnJETanchorCannotHoldPosition ) ||
                 XCPAlarmManager::NotificationIsPresent( AVX3Types::NotificationID::WarnJETanchorCannotHoldHeading ) )
            {
                controlFlags |= (uint8_t)XCTypes::ControlStatus::CantHoldWarning;
            }
            if ( XCPAlarmManager::NotificationIsPresent( AVX3Types::NotificationID::AlarmJETanchorCannotHoldPosition ) ||
                 XCPAlarmManager::NotificationIsPresent( AVX3Types::NotificationID::AlarmJETanchorCannotHoldHeading ) )
            {
                controlFlags |= (uint8_t)XCTypes::ControlStatus::CantHoldAlarm;
            }
            if ( XCPAlarmManager::NotificationIsPresent( AVX3Types::NotificationID::AlarmJETanchorFault ) )
            {
                controlFlags |= (uint8_t)XCTypes::ControlStatus::ControlFault;
            }
        }

        // NOTE: Advanced Control Detail is static for reporting to other XCP code...
        if ( sensorFlags != (uint8_t)XCTypes::SensorStatus::None )
        {
            _advancedControlDetail = XCTypes::AdvancedControlDetail::SensorFault;
        }
        // PENDING:(WLF:) ???
        else if ( controlFlags != (uint8_t)XCTypes::ControlStatus::None )
        {
            _advancedControlDetail = XCTypes::AdvancedControlDetail::ControlFault;
        }
        else if ( !_propulsionLinesAreAvailable )
        {
            _advancedControlDetail = XCTypes::AdvancedControlDetail::InsufficientPropulsionLinesAvailable;
        }
        else if ( _onAutopilot )
        {
            _advancedControlDetail = XCTypes::AdvancedControlDetail::APIActive;
        }
        else if ( !_jetAnchorModesAreAvailable && !_headingAndVelocityModesAreAvailable )
        {
            _advancedControlDetail = XCTypes::AdvancedControlDetail::Denied;
        }
        else
        {
            _advancedControlDetail = XCTypes::AdvancedControlDetail::AdvancedControlOK;
        }
        // PENDING:(WLF) TO-DO!!!
        //XCTypes::AdvancedControlDetail::DPIActive;

        bool advancedControlOK = _advancedControlDetail == XCTypes::AdvancedControlDetail::AdvancedControlOK;
        XCProtocol::AdvancedControlStatus message( advancedControlOK, _advancedControlMode,
                                                   (XCTypes::SensorStatus)sensorFlags, (XCTypes::ControlStatus)controlFlags,
                                                   _advancedControlDetail );
        // Send from our Claimed Address - which will be an XCI Address
        (void)NetworkService::Send( &message, externalNetwork );
    }
}

void XCPOutputManager::SendAdvancedControlErrors()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return;
    }
    auto& systemModel = SystemModelManager::Instance().SystemModel();

    // Only send the message IF there is an Advanced Controller in the System - otherwise there is no point using up bandwidth...
    // PENDING:(WLF:-XCIU-:) Support for TWO Advanced Controllers not implemented yet - we only use the first one we can find...
    if ( auto* padvancedController = systemModel.AdvancedControllers().ItemIfExists( 0 ); padvancedController != nullptr )
    {
        HJTypes::DistanceLowBipolar surgeError = padvancedController->SetpointErrorSurge().Value( HJTypes::DistanceLowBipolar::Error );
        HJTypes::DistanceLowBipolar swayError = padvancedController->SetpointErrorSway().Value( HJTypes::DistanceLowBipolar::Error );
        HJTypes::AngleDegreesBipolarShortish yawError = padvancedController->SetpointErrorYaw().Value( HJTypes::AngleDegreesBipolarShortish::Error );

        XCProtocol::AdvancedControlErrors message( ToNumericXCType<XCTypes::ErrorDistance>( surgeError ),
                                                   ToNumericXCType<XCTypes::ErrorDistance>( swayError ),
                                                   ToNumericXCType<XCTypes::ErrorAngular>( yawError ) );
        // Send from our Claimed Address - which will be an XCI Address
        (void)NetworkService::Send( &message, externalNetwork );
    }
}

void XCPOutputManager::SendVesselHeadingAndVelocityStatus()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return;
    }

    auto& systemModel = SystemModelManager::Instance().SystemModel();
    // Only send the message IF there is an Advanced Controller in the System - otherwise there is no point using up bandwidth...
    // PENDING:(WLF:-XCIU-:) Support for TWO Advanced Controllers not implemented yet - we only use the first one we can find...
    if ( auto* padvancedController = systemModel.AdvancedControllers().ItemIfExists( 0 ); padvancedController != nullptr )
    {
        static RateLimitedSender sender;

        auto currentHeading = padvancedController->Heading().Value( HJTypes::AngleDegreesShortish::Error );
        auto currentVelocity = padvancedController->SurgeVesselVelocityFeedback().Value( HJTypes::VelocityBipolar::Error );
        auto currentRateOfTurn = padvancedController->YawVesselVelocityFeedback().Value( HJTypes::AngularVelocityBipolar::Error );
        XCProtocol::VesselHeadingAndVelocityStatus message( ToNumericXCType<XCTypes::Heading>( currentHeading ),
                                                            ToNumericXCType<XCTypes::Velocity>( currentVelocity ),
                                                            ToNumericXCType<XCTypes::RateOfTurn>( currentRateOfTurn ) );
        // Send from our Claimed Address - which will be an XCI Address
        // NOTE: Assumes a 100 ms Tick!!!
        sender.SendAsRequired( &message, _onAdvancedControl, false, externalNetwork );
    }
}

void XCPOutputManager::SendAllControlSetFeedback()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return;
    }

    static uint32_t tick = 0;
    if ( tick < _controlSetFeedbackSenders.Count() )
    {
        auto& sender = _controlSetFeedbackSenders.Item( tick );

        if ( _pcontrolSetForFeedback == nullptr ||
             ( _pcontrolSetForFeedback != nullptr && _pcontrolSetForFeedback == sender.pModelItem ) )
        {
            SendControlSetFeedback( sender );
        }
    }

    tick++;
    // We're staggering the sending of these messages so that we don't overwhelm the transmit queue.
    // Ticking at 50ms, and we want to send each feedback message every 1s.
    if ( tick >= 20 )
    {
        tick = 0;
    }
}

void XCPOutputManager::SendControlSetFeedback( ControlSetFeedbackSender& sender, bool changed /*=false*/ )
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return;
    }

    // Send from our Claimed Address - which will be an XCI Address
    sender.Sender.Send( &sender.Message, changed, externalNetwork );
}

void XCPOutputManager::SendElectricAndHybridVesselStatus()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() ||
         !Utilities::VesselPowerModeControlIsFitted( XCIUControlInterfaceParameters::PropulsionType() ) )
    {
        // No Network yet or (Not Operational AND Not Stopped) or no Power Mode Control - don't do anything
        return;
    }

    // PENDING: This is really about the available Vessel Power Modes, rather than Electric and Hybrid Status.
    // Could be re-named.
    static XCProtocol::ElectricAndHybridVesselStatus previousMessage;
    bool changed = false;
    DetectChange( changed, previousMessage, _electricAndHybridVesselStatusMessage );

    static RateLimitedSender sender;
    // Send from our Claimed Address - which will be an XCI Address
    sender.Send( &_electricAndHybridVesselStatusMessage, changed, externalNetwork );
}

void XCPOutputManager::SendElectricRangeFeedback()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() ||
         !Utilities::ElectricalSystemControlIsFitted( XCIUControlInterfaceParameters::PropulsionType() ) )
    {
        // No Network yet or (Not Operational AND Not Stopped) or no Electrical System Control - don't do anything
        return;
    }

    static XCProtocol::ElectricRangeFeedback previousMessage;
    bool changed = false;
    DetectChange( changed, previousMessage, _electricRangeFeedbackMessage );

    static RateLimitedSender sender;
    // Send from our Claimed Address - which will be an XCI Address
    sender.Send( &_electricRangeFeedbackMessage, changed, externalNetwork );
}

void XCPOutputManager::SendAllOperatingPositionStatus()
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork == NoNetwork ) || !OperatingConditionManager::IsOperational() )
    {
        // No Network yet or Not Operational - don't do anything
        return;
    }

    static uint32_t tick = 0;
    if ( tick < _operatingPositionStatusSenders.Count() )
    {
        auto& sender = _operatingPositionStatusSenders.Item( tick );

        bool changed = UpdateOperatingPositionStatus( sender, nullptr );
        SendOperatingPositionStatus( sender, changed );
    }

    tick++;
    // We're staggering the sending of these messages so that we don't overwhelm the transmit queue.
    // Ticking at 50ms, and we want to send each feedback message every 1s.
    if ( tick >= 20 )
    {
        tick = 0;
    }
}

void XCPOutputManager::SendOperatingPositionStatus( OperatingPositionStatusSender& sender, bool changed )
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork != NoNetwork ) && OperatingConditionManager::IsOperational() &&
         ( sender.pModelItem != nullptr ) )
    {
        const auto* pparentStation = sender.pModelItem->ParentControlStation();
        if ( pparentStation != nullptr )
        {
            auto sourceAddress = XCPAddressManager::ToAddress( pparentStation->GlobalIndex() );
            if ( sourceAddress != ISO11783Protocol::Address::AddressNull )
            {
                // Send from the claimed Control Station address
                sender.Sender.SendFrom( &sender.Message, sourceAddress, changed, externalNetwork );
            }
        }
    }
}

