/// Manages the message Interface between the HRIURemoteInterface and HRJUConsole
///

// Includes
#include "RemoteInterfaceManager.h"
#include "MembershipManager.h"
#include "OperatingConditionManager.h"
#include "Switch.h"
#include "LampTester.h"

#include "HRIURemoteInterface.h"
#include "Generated/NetworkMap.h"
#include "Generated/HWMap.h"

#include "AVX3SystemTracking/NodeTracker.h"
#include "HJNetworkComms/NetworkService.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "Generated/HWMap.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3SystemModel/Physical/Nodes/Node.h"
#include "HJDataUtilities/Enum.h"

using namespace AVX3;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Comms::Network;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Drivers;
using namespace HamJet::Data::Utilities::Enum;
using namespace HamJet::RTE::Diagnostics;

using HamJet::RTE::Timing::ExpiryTimer;


// Class Implementation
Axis* (*RemoteInterfaceManager::_ppaxes)[NumberOfAxes] = nullptr;
ExternalButtonVector* RemoteInterfaceManager::_pbuttons = nullptr;

ExternalIndicator* RemoteInterfaceManager::_ptakeControlAvailableIndicator = nullptr;
ExternalIndicator* RemoteInterfaceManager::_pinControlIndicator = nullptr;
ExternalIndicator* RemoteInterfaceManager::_plockedIndicator = nullptr;
ExternalIndicator* RemoteInterfaceManager::_pvaAvailableIndicator = nullptr;
ExternalIndicator* RemoteInterfaceManager::_pskAvailableIndicator = nullptr;
ExternalIndicator* RemoteInterfaceManager::_pvaActiveIndicator = nullptr;
ExternalIndicator* RemoteInterfaceManager::_pskActiveIndicator = nullptr;
ExternalIndicator RemoteInterfaceManager::_alarmIndicator;

const ControlSetContext* RemoteInterfaceManager::_plocalContext = nullptr;
const HamJet::Models::SystemModels::AVX3::Node* RemoteInterfaceManager::_pconnectedHRJUNode = nullptr;
bool RemoteInterfaceManager::_sounderIsDisabled = false;
bool RemoteInterfaceManager::_isInControl = false;
// We consider the remote safe to use if the HRIU is powered on with the HRJU's Deadman switch disconnected,
// at least until it is plugged in:
bool RemoteInterfaceManager::_operatorHasOverriddenFailsafe = true;
ButtonStateReceiver RemoteInterfaceManager::_takeControlButton;

RemoteJoystickIndication RemoteInterfaceManager::_indicationMessage;
SounderNotificationDatabase RemoteInterfaceManager::_notificationDatabase;

// Expiry Timers start as OFF (and therefore unexpired but also not Active)
ExpiryTimer RemoteInterfaceManager::_commsTimer;
bool RemoteInterfaceManager::_receivedSinceLostComms[_HRJUMessageCount];


void RemoteInterfaceManager::Init( Axis* (&paxes)[NumberOfAxes], ExternalButtonVector& buttons,
                                   ExternalIndicator& inCtrlIndicator, ExternalIndicator& lockedIndicator,
                                   ExternalIndicator& takeControlAvailableIndicator,
                                   ExternalIndicator& virtualAnchorAvailableIndicator, ExternalIndicator& stationKeepingAvailableIndicator,
                                   ExternalIndicator& virtualAnchorActiveIndicator, ExternalIndicator& stationKeepingActiveIndicator )
{
    _ppaxes = &paxes;
    _pbuttons = &buttons;
    _ptakeControlAvailableIndicator = &takeControlAvailableIndicator;
    _pinControlIndicator = &inCtrlIndicator;
    _plockedIndicator = &lockedIndicator;
    _pvaAvailableIndicator = &virtualAnchorAvailableIndicator;
    _pskAvailableIndicator = &stationKeepingAvailableIndicator;
    _pvaActiveIndicator = &virtualAnchorActiveIndicator;
    _pskActiveIndicator = &stationKeepingActiveIndicator;

    _indicationMessage.IlluminationLevel = HJTypes::IlluminationLevel::NotFitted;
    _indicationMessage.TakeControlIsAvailable = false;
    _indicationMessage.InControlIsActive = false;
    _indicationMessage.ControlIsLocked = false;
    _indicationMessage.VirtualAnchorIsAvailable = false;
    _indicationMessage.StationKeepingIsAvailable = false;
    _indicationMessage.VirtualAnchorIsActive = false;
    _indicationMessage.StationKeepingIsActive = false;
    _indicationMessage.AlarmLampIsActive = false;
    _indicationMessage.Sound = NotificationSound::Silence;
    _indicationMessage.SoundSequenceNumber = 0;
    // Whatever we're at now, so shall it be for all our followers...
    _indicationMessage.VesselIndicationIsEnabled = Indicator::IndicationIsEnabled();

    LampTester::AddIndicator( _alarmIndicator );

    // Let's give ourselves a little grace time at start-up...
    _commsTimer.Start( _HRJUCommsTimeout * 2 );
}

void RemoteInterfaceManager::Tick()
{
    NetworkPortReference sendPort = NetworkStack::NetworkReference( NetworkPortID::HandheldRemoteNetwork );

    auto StateOf = []( ExternalIndicator* pindicator ) -> bool
    {
        return pindicator == nullptr ? false : pindicator->State();
    };

    _indicationMessage.TakeControlIsAvailable = StateOf( _ptakeControlAvailableIndicator );
    _indicationMessage.InControlIsActive = StateOf( _pinControlIndicator );
    _indicationMessage.ControlIsLocked = StateOf( _plockedIndicator );
    _indicationMessage.VirtualAnchorIsAvailable = StateOf( _pvaAvailableIndicator );
    _indicationMessage.StationKeepingIsAvailable = StateOf( _pskAvailableIndicator );
    _indicationMessage.VirtualAnchorIsActive = StateOf( _pvaActiveIndicator );
    _indicationMessage.StationKeepingIsActive = StateOf( _pskActiveIndicator );
    _indicationMessage.AlarmLampIsActive = _alarmIndicator.State();

    NetworkService::Send( &_indicationMessage, sendPort );

    // Ensure the Expiry Time doesn't wrap around to 'Unexpired'...
    if ( _commsTimer.IsExpired() )
    {
        _commsTimer.Stop();
        // Reset our received message trackers:
        for ( auto& received : _receivedSinceLostComms )
        {
            received = false;
        }
    }
}

bool RemoteInterfaceManager::RemoteIsSafeToUse()
{
    if ( DeadmanSwitchDisconnected() )
    {
        // The Remote is only safe with the Deadman Switch disconnected if the operator has explicitly overridden the failsafe.
        return _operatorHasOverriddenFailsafe;
    }
    else
    {
        // Now that it is safe to use we need to reset the override, so it will require another explicit override next time.
        _operatorHasOverriddenFailsafe = false;
        return true;
    }
}

void RemoteInterfaceManager::HandleControlInput( const ControlInput& message, NetworkPortReference sourceNetwork, Address sourceAddress )
{
    if ( NetworkStack::NetworkReference( NetworkPortID::HandheldRemoteNetwork ) == sourceNetwork )
    {
        auto* pnode = NodeTracker::Find( sourceAddress, sourceNetwork );
        if ( (pnode != nullptr) && (pnode->Type() == AppType::HRJUConsoleNode) )
        {
            _pconnectedHRJUNode = pnode;
            HandleHRJUMessageReceived( HRJUMessage::ControlInput );

            if ( _ppaxes != nullptr )
            {
                for ( uint_fast8_t i = 0; i < NumberOfAxes; i++ )
                {
                    auto* paxis = ((*_ppaxes)[i]);
                    paxis->Set( message.Position[i] );
                }
            }
            if ( _pbuttons != nullptr )
            {
                for ( const auto& iterator : *_pbuttons )
                {
                    ExternalButton& button = iterator.Item();
                    if ( button.GetFunction() == Button::Function::TakeControl )
                    {
                        button.Set( message.TakeControl );
                        HandleTakeControlButtonEvent( _takeControlButton.Update( message.TakeControl ) );
                        break;
                    }
                }
            }
        }
    }
}

void RemoteInterfaceManager::HandleRemoteButtonInput( const RemoteButtonInput& message, NetworkPortReference sourceNetwork, Address sourceAddress )
{
    if ( NetworkStack::NetworkReference( NetworkPortID::HandheldRemoteNetwork ) == sourceNetwork )
    {
        auto* pnode = NodeTracker::Find( sourceAddress, sourceNetwork );
        if ( (pnode != nullptr) && (pnode->Type() == AppType::HRJUConsoleNode) )
        {
            _pconnectedHRJUNode = pnode;
            HandleHRJUMessageReceived( HRJUMessage::RemoteButtonInput );

            if ( _pbuttons != nullptr )
            {
                for ( const auto& iterator : *_pbuttons )
                {
                    ExternalButton& button = iterator.Item();
                    switch ( button.GetFunction() )
                    {
                    case Button::Function::StationKeepingToggle:
                        for ( uint_fast8_t i = 0; i < message.BoundButtonCapacity; i++ )
                        {
                            if ( message.BoundFunction[i] == BoundButtonFunction::StationKeeping )
                            {
                                button.Set( message.BoundButton[i] );
                                break;
                            }
                        }
                        break;
                    case Button::Function::VirtualAnchorToggle:
                        for ( uint_fast8_t i = 0; i < message.BoundButtonCapacity; i++ )
                        {
                            if ( message.BoundFunction[i] == BoundButtonFunction::VirtualAnchor )
                            {
                                button.Set( message.BoundButton[i] );
                                break;
                            }
                        }
                        break;
                    case Button::Function::TakeControl:
                        // Not part of the RemoteButtonInput message - Handled by HandleControlInput()...
                        break;

                    default:
                        _DEBUG_ASSERT_INFO_( false, "Unknown Button Function!!! You have work to do here..." );
                        break;
                    }
                }
            }
        }
    }
}

void RemoteInterfaceManager::HandleAreaIlluminationUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        // SID-5-2284: Remain at current level
        return;
    }
    // The fallback value is irrelevant here - we've filtered out everything except Updates; and a boolean
    // Source CANNOT be Out-Of-Range or invalid.
    // But for the sake of argument, let's say we fall-back to 'Enabled'...
    _indicationMessage.VesselIndicationIsEnabled = remoteController.VesselIndicationIsEnabled().Value( true );
    // Let's drink our own Kool-Aid...
    Indicator::EnableIndication( _indicationMessage.VesselIndicationIsEnabled );

    if ( _plocalContext != nullptr )
    {
        // We only care about OUR Illumination source
        Source<HJTypes::IlluminationLevel>* psource = remoteController.AreaIlluminationLevel( _plocalContext->AreaIndex() );
        if ( const auto illuminationLevel = (psource != nullptr) ? psource->Latched() : std::nullopt;
             illuminationLevel.has_value() )
        {
            _indicationMessage.IlluminationLevel = illuminationLevel.value();
        }
        else
        {
            // SID-5-2284: Remain at current level
        }
    }
}

void RemoteInterfaceManager::HandleInControlSetUpdated( RemoteController& remoteController,
                                                        const SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        bool inControl = false;
        if ( _plocalContext != nullptr )
        {
            if ( const auto inControlSet = remoteController.InControlSetContext().Latched();
                 inControlSet.has_value() )
            {
                // If the source is functional (not expired or invalid), then the call to this function
                // should have come via an Update from the SourceManager.
                // We assume that SourceManager checks the OperatingCondition is Operational before updating
                // Sources and triggering this Trigger, and it will also have filtered out any Triggers that
                // aren't from OUR Leader.
                _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

                inControl = ( inControlSet.value() == *_plocalContext );
            }
            else
            {
                // Default to not in control
            }
        }
        else
        {
            // Default to not in control
        }
        _isInControl = inControl;
    }
}

void RemoteInterfaceManager::HandleRemoteNotificationLevelUpdated( RemoteController& remoteController,
                                                                   const SourceEvents& eventFlags )
{
    if ( !LampTester::TestInProgress() )
    {
    // Light the Lamp IF... We've lost the AlarmPresent source altogether (after previously having it), OR an Alarm is present
    bool alarmPresent = remoteController.AlarmPresent().LostFunctionality() || remoteController.AlarmPresent().Value( false );

    _alarmIndicator.SetState( alarmPresent );
}
}

void RemoteInterfaceManager::HandleIndicatedNotificationUpdated( NotificationIndicator& notificationIndicator,
                                                                 const SourceEvents& eventFlags )
{
    // We follow the Notification from the Display even when not Operational.
    if ( eventFlags.LatchedSourceUpdated )
    {
        static uint8_t lastSequenceNumber = RemoteJoystickIndication::MaxSoundSequenceNumber + 1;

        if ( const auto sequence = notificationIndicator.NotificationSequenceNumber().Latched();
             ( sequence.has_value() &&
             ( sequence.value() != lastSequenceNumber ) ) )
        {
            _indicationMessage.SoundSequenceNumber = sequence.value();
            if ( lastSequenceNumber <= RemoteJoystickIndication::MaxSoundSequenceNumber )
            {
                if ( const auto id = notificationIndicator.IndicatedNotification().Latched();
                     id.has_value() )
                {
                    // This is not the first ever update - if it is, we leave the Sound as initialised ('Silence')
                    auto* pdata = _notificationDatabase.GetNotification( id.value() );
                    if ( pdata != nullptr )
                    {
                        _indicationMessage.Sound = _sounderIsDisabled ? NotificationSound::Silence : pdata->Sound();
                    }
                    else
                    {
                        // Revert to 'Silence' for unrecognised Notifications
                        _indicationMessage.Sound = NotificationSound::Silence;
                    }
                }
            }
            lastSequenceNumber = sequence.value();
        }
    }
}


void RemoteInterfaceManager::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                                      OperatingConditionSTM::State previous, OperatingConditionSTM::State current )
{
    if ( !psignallingSTM->SubstateOfOperational( current ) )
    {
        // Not operational - turn everything off
        _indicationMessage.IlluminationLevel = HJTypes::IlluminationLevel::NotFitted;

        // Everything else is handled by ControlLamps and AdvancedControlLamps
    }
}

void RemoteInterfaceManager::HandleTakeControlButtonEvent( HJTypes::ButtonEvent buttonEvent )
{
    // Note that this will allow control to be re-asserted even while the input is not at zero-thrust.
    // It will immediately return to the actual input of the controller.
    // As the Remote Demand Controller will only see the zero-thrust fail-safe input, this will
    // effectively allow non-zero-thrust transfers back to a HRJU with a disconnected failsafe.
    // This has been conceded to allow a single press to reactivate control of the vessel using the
    // HRJU in an emergency. This is even the case if the HRIU wasn't in control when the Deadman switch was disconnected.
    switch ( buttonEvent )
    {
    case HJTypes::ButtonEvent::ShortPress:
    case HJTypes::ButtonEvent::LongPress:
        // Condition this on the Deadman Switch actually being disconnected. It doesn't count while it's still plugged in!
        _operatorHasOverriddenFailsafe = DeadmanSwitchDisconnected();
        break;
    default:
        // Do nothing
        break;
    }
}

void RemoteInterfaceManager::HandleHRJUMessageReceived( HRJUMessage message )
{
    _receivedSinceLostComms[HamJet::Data::Utilities::Enum::Value( message )] = true;
    if ( ReceivedAllExpectedMessages() )
    {
        // We only report comms is OK when all expected messages have been received since lost comms.
        // Otherwise there is a race condition between axis/button checking and message receiving.
        _commsTimer.Start( _HRJUCommsTimeout );
    }
}

bool RemoteInterfaceManager::ReceivedAllExpectedMessages()
{
    for ( auto received : _receivedSinceLostComms )
    {
        if ( !received )
        {
            return false;
        }
    }
    return true;
}

bool RemoteInterfaceManager::CommsIsOK()
{
    // We implemented the ability of detecting which end of the cable between HRIU and HRJU is unplugged.
    // However, due to... reasons, this is not possible physically.
    // Ticket: 7161 (http://hamctl/trac/ticket/7161)
    // Disclaimer: Adam Leatherland decided to erase the evidence that cable unplugging detection has ever
    //             existed. Show diff on this change if/when we need to bring this back.

    // The timer is Active whenever we have recently received a message, so if it's not, we haven't!
    return _commsTimer.IsActive();
}

bool RemoteInterfaceManager::DeadmanSwitchDisconnected()
{
    return ( ( _pconnectedHRJUNode != nullptr ) &&
             ( _pconnectedHRJUNode->FirstPresentNetworkInfo() != nullptr ) &&
             ( _pconnectedHRJUNode->FaultIsPresent( AVX3Types::xJUConsoleFaultFlagID::FailsafeDisconnected ) ) );
}

bool RemoteInterfaceManager::IsInControl()
{
    return _isInControl;
}

bool RemoteInterfaceManager::ButtonIsOk( Button::Function function )
{
    if ( _pbuttons != nullptr )
    {
        return Button::ButtonIsOk( *_pbuttons, function );
    }
    return false;
}
