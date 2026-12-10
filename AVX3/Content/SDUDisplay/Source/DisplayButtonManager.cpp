/// Static class to manage the SDU Display Button functionality, availability, and events.
/// Manages the three Navigation buttons, and the softkey buttons.
///
/// Terminology note: A Softkey is the display on the GUI of the SoftButton functionality
/// A SoftButton is the physical button
///

// Includes
#include "DisplayButtonManager.h"
#include "DisplayModelManager.h"
#include "GUI/MainArea/MainAreaManager.h"

#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"

#include "HamRTime/Diagnostics/Debug.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Models::SystemModels::AVX3;

// Types

// External Functions & Data

// Global data

// Local data
static_assert( DisplayButtonManager::AuthorityCount == 6, "ButtonManager requires AuthorityCount == 6 for correct initialisation" );
static_assert( DisplayButtonManager::TotalButtonCount == 10, "ButtonManager requires TotalButtonCount == 10 for correct initialisation" );

LockableButtonStateReceiver DisplayButtonManager::_buttons[TotalButtonCount];

DisplayButtonManager::Authority DisplayButtonManager::_activeAuthority[TotalButtonCount] =
{
    DisplayButtonManager::Authority::Internal, DisplayButtonManager::Authority::Internal, DisplayButtonManager::Authority::Internal,
    DisplayButtonManager::Authority::Internal, DisplayButtonManager::Authority::Internal, DisplayButtonManager::Authority::Internal,
    DisplayButtonManager::Authority::Internal, DisplayButtonManager::Authority::Internal, DisplayButtonManager::Authority::Internal,
    DisplayButtonManager::Authority::Internal
};

DisplayButtonManager::Request DisplayButtonManager::_requests[AuthorityCount][TotalButtonCount] =
{
    {
        // Authority::Internal is always "requesting" as it's our fallback
        { true, Function::None }, { true, Function::None }, { true, Function::None },
        { true, Function::None }, { true, Function::None }, { true, Function::None },
        { true, Function::None }, { true, Function::None }, { true, Function::None }, { true, Function::None },
    },
    {
        { false, Function::None }, { false, Function::None }, { false, Function::None },
        { false, Function::None }, { false, Function::None }, { false, Function::None },
        { false, Function::None }, { false, Function::None }, { false, Function::None }, { false, Function::None }
    },
    {
        { false, Function::None }, { false, Function::None }, { false, Function::None },
        { false, Function::None }, { false, Function::None }, { false, Function::None },
        { false, Function::None }, { false, Function::None }, { false, Function::None }, { false, Function::None }
    },
    {
        { false, Function::None }, { false, Function::None }, { false, Function::None },
        { false, Function::None }, { false, Function::None }, { false, Function::None },
        { false, Function::None }, { false, Function::None }, { false, Function::None }, { false, Function::None }
    },
    {
        { false, Function::None }, { false, Function::None }, { false, Function::None },
        { false, Function::None }, { false, Function::None }, { false, Function::None },
        { false, Function::None }, { false, Function::None }, { false, Function::None }, { false, Function::None }
    },
    {
        { false, Function::None }, { false, Function::None }, { false, Function::None },
        { false, Function::None }, { false, Function::None }, { false, Function::None },
        { false, Function::None }, { false, Function::None }, { false, Function::None }, { false, Function::None }
    }
};

bool DisplayButtonManager::_adjustmentShortcutAvailability( false );
bool DisplayButtonManager::_remoteBackupControlAvailability( false );
// Constant data

// Local Functions

// Class Implementation

void DisplayButtonManager::Init()
{
    // Nothing to do, all variable initialisation has been done statically
}

bool DisplayButtonManager::SetButtonFunction( Button button, Function function, Authority authority )
{
    if ( button >= Button::TotalButtonCount )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    else
    {
        uint32_t buttonIndex = static_cast<uint32_t>( button );
        uint32_t authorityIndex = static_cast<uint32_t>( authority );
        Function priorFunction = GetButtonFunction( button );
        HJTypes::Discrete priorAvailability = GetButtonAvailability( button );

        _requests[authorityIndex][buttonIndex].AuthorityRequested = true;
        _requests[authorityIndex][buttonIndex].FunctionRequested = function;
        if ( authority >= _activeAuthority[buttonIndex] )
        {
            _activeAuthority[buttonIndex] = authority;
            if ( function != priorFunction )
            {
                HandleButtonFunctionChanged( button, function );
            }
        }

        // Return whether the button availability changed
        return ( GetButtonAvailability( button ) != priorAvailability );
    }
}

void DisplayButtonManager::SetAdjustmentShortcutAvailability( bool isAvailable )
{
    if ( _adjustmentShortcutAvailability != isAvailable )
    {
        _adjustmentShortcutAvailability = isAvailable;
        ButtonAvailabilityChanged();
    }
}

void DisplayButtonManager::SetRemoteBackupControlAvailability( bool isAvailable )
{
    if ( _remoteBackupControlAvailability != isAvailable )
    {
        _remoteBackupControlAvailability = isAvailable;
        ButtonAvailabilityChanged();
    }
}

bool DisplayButtonManager::ReleaseAuthority( Button button, Authority authority )
{
    // Can't relinquish Internal authority.
    _DEBUG_ASSERT_( authority >= Authority::LowestAuthority );
    if ( authority >= Authority::LowestAuthority )
    {
        uint32_t buttonIndex = static_cast<uint32_t>( button );
        uint32_t authorityIndex = static_cast<uint32_t>( authority );
        Function priorFunction = GetButtonFunction( button );
        HJTypes::Discrete priorAvailability = GetButtonAvailability( button );

        // Reset the request for this button for this authority
        _requests[authorityIndex][buttonIndex].AuthorityRequested = false;
        _requests[authorityIndex][buttonIndex].FunctionRequested = Function::None;

        // Find the new active authority for this button
        uint32_t highestAuthority = static_cast<uint32_t>( Authority::Internal );
        for ( uint32_t auth = 0; auth < AuthorityCount; auth++ )
        {
            if ( _requests[auth][buttonIndex].AuthorityRequested == true )
            {
                highestAuthority = auth;
            }
        }
        if ( highestAuthority == static_cast<uint32_t>( Authority::Internal ) )
        {
            // Nothing external is requesting authority over this button
            if ( SetButtonFunction( button, Function::None, Authority::Internal ) )
            {
                ButtonAvailabilityChanged();
            }
        }
        else
        {
            // Set to the next highest authority. Trigger an event if the function changed
            _activeAuthority[buttonIndex] = static_cast<Authority>( highestAuthority );
            Function newFunction = GetButtonFunction( button );
            if ( newFunction != priorFunction )
            {
                HandleButtonFunctionChanged( button, newFunction );
            }
        }

        // Return whether the button availability changed
        return ( GetButtonAvailability( button ) != priorAvailability );
    }
    else
    {
        return false;
    }
}

DisplayButtonManager::Function DisplayButtonManager::GetButtonFunction( Button button )
{
    if ( button >= Button::TotalButtonCount )
    {
        _DEBUG_ASSERT_( false );
        return Function::None;
    }
    else
    {
        uint32_t buttonIndex = static_cast<uint32_t>( button );
        uint32_t authorityIndex = static_cast<uint32_t>( _activeAuthority[buttonIndex] );
        return _requests[authorityIndex][buttonIndex].FunctionRequested;
    }
}

HJTypes::Discrete DisplayButtonManager::GetButtonAvailability( Button button )
{
    HJTypes::Discrete availability = HJTypes::Discrete::NotFitted;
    if ( button >= Button::TotalButtonCount )
    {
        _DEBUG_ASSERT_( false );
    }
    else
    {
        const Function function = GetButtonFunction( button );
        switch ( function )
        {
            case Function::None:
                availability = HJTypes::Discrete::Off;
                break;
            case Function::NavigateUp:
            case Function::NavigateSelect:
            case Function::NavigateDown:
            case Function::Back:
            case Function::BackToHomeScreen:
            case Function::AlarmAcknowledge:
                availability = HJTypes::Discrete::On;
                break;
            case Function::EngineIdleAdjustmentShortcut:
            case Function::ThreeAxisGainAdjustmentShortcut:
            case Function::NightVisionAdjustmentShortcut:
            case Function::ShoreChargingScreenShortcut:
                availability = MainAreaManager::SoftButtonIsAvailable( function ) ? HJTypes::Discrete::On : HJTypes::Discrete::Off;
                break;
            case Function::RemoteBackupToFeedbackScreen:
            case Function::RemoteBackupExitToHomeScreen:
            case Function::RemoteBackupToConfirmationScreen:
            case Function::RemoteBackupToHelpScreen:
            case Function::RemoteBackupNavUpButton:
            case Function::RemoteBackupNavSelectButton:
            case Function::RemoteBackupNavDownButton:
            case Function::RemoteBackupSteeringDecrement:
            case Function::RemoteBackupSteeringIncrement:
            case Function::RemoteBackupToGearboxSelect:
            case Function::RemoteBackupToGearboxNVISSelect:
            case Function::RemoteBackupExitGearboxSelect:
            case Function::RemoteBackupSwitchToRPMControl:
            case Function::RemoteBackupSwitchToRevControl:
                availability = ( _remoteBackupControlAvailability ) ? HJTypes::Discrete::On : HJTypes::Discrete::Off;
                break;

            case Function::RemoteBackupUnavailable:
                // This button is always unavailable. It only displays the icon.
                availability = HJTypes::Discrete::Off;
                break;
            case Function::IlluminationUp:
            case Function::IlluminationDown:
            case Function::GearboxPortOuter:
            case Function::GearboxPortInner:
            case Function::GearboxCentrePort:
            case Function::GearboxCentre:
            case Function::GearboxCentreStarboard:
            case Function::GearboxStarboardInner:
            case Function::GearboxStarboardOuter:
            case Function::HybridAutomatic:
            case Function::HybridElectric:
            case Function::HybridBoost:
            case Function::HybridDiesel:
            case Function::HybridGeneration:
            default:
                // Not Fitted i.e. "Not up to us"
                availability = HJTypes::Discrete::NotFitted;
                break;
        }
    }
    return availability;
}

void DisplayButtonManager::HandleDisplayButtonInputsUpdated( DisplayController& displayController, const SourceEvents& eventFlags )
{
    // No need to handle expiry here as if our DisplayController inputs expire we reset to Service Mode
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }
    HJTypes::ButtonEvent buttonEvent = HJTypes::ButtonEvent::None;
    // Go through all the buttons and figure out whether to fire any events
    for ( uint8_t i = 0; i < TotalButtonCount; i++ )
    {
        Button button = static_cast<Button>( i );
        switch ( button )
        {
            case Button::SoftButton0:
            case Button::SoftButton1:
            case Button::SoftButton2:
            case Button::SoftButton3:
            case Button::SoftButton4:
                buttonEvent = _buttons[i].Update( displayController.SoftButtonInput( i ).Value( HJTypes::ButtonState::IsUnknown ) );
                break;
            case Button::NavUpButton:
                buttonEvent = _buttons[i].Update( displayController.NavUpInput().Value( HJTypes::ButtonState::IsUnknown ) );
                break;
            case Button::NavSelectButton:
                buttonEvent = _buttons[i].Update( displayController.NavSelectInput().Value( HJTypes::ButtonState::IsUnknown ) );
                break;
            case Button::NavDownButton:
                buttonEvent = _buttons[i].Update( displayController.NavDownInput().Value( HJTypes::ButtonState::IsUnknown ) );
                break;
            case Button::AlarmButton:
                buttonEvent = _buttons[i].Update( displayController.AlarmAckOrSilenceInput().Value( HJTypes::ButtonState::IsUnknown ) );
                break;
            case Button::AssociatedAlarmButton:
                // Associated alarm Button doesn't get updated by DisplayController
                break;
            default:
                // Unhandled button!
                _DEBUG_ASSERT_( false );
                break;
        }
        if ( ( buttonEvent != HJTypes::ButtonEvent::None ) &&
             ( GetButtonAvailability( button ) == HJTypes::Discrete::On ) )
        {
            FireEvent( GetButtonFunction( button ), buttonEvent );
        }
    }
}

void DisplayButtonManager::HandleAssociatedAlarmAckOrSilenceButtonInputUpdated( AssociatedAlarmAckOrSilenceHMI& sender, const SourceEvents& eventFlags )
{
    if ( eventFlags.LatchedSourceExpired || eventFlags.LatchedSourceInvalidated)
    {
        // We *do* care about expiries here because this source could expire, but not the DisplayController sources and we'd stay operational
        // Lock the ButtonReceiver so that no press event will be caused until after the button is Up
        (void)_buttons[Enum::Value( Button::AssociatedAlarmButton )].Lock();
    }
    else if ( eventFlags.LatchedSourceUpdated )
    {
        auto button = Button::AssociatedAlarmButton;
        HJTypes::ButtonEvent buttonEvent = _buttons[Enum::Value( Button::AssociatedAlarmButton )].Update( sender.AlarmAckOrSilenceInput().Value( HJTypes::ButtonState::IsUnknown ) );

        if ( ( buttonEvent != HJTypes::ButtonEvent::None ) &&
             ( GetButtonAvailability( button ) == HJTypes::Discrete::On ) )
        {
            FireEvent( GetButtonFunction( button ), buttonEvent );
        }
    }
    // else not an event we care about
}

bool DisplayButtonManager::FunctionIsAssignedToSoftButton( Function function )
{
    switch ( function )
    {
    case Function::Back:
    case Function::BackToHomeScreen:
    case Function::EngineIdleAdjustmentShortcut:
    case Function::ThreeAxisGainAdjustmentShortcut:
    case Function::NightVisionAdjustmentShortcut:
    case Function::ShoreChargingScreenShortcut:

    // RemoteBackup functions that are assigned to SoftButton
    case Function::RemoteBackupToFeedbackScreen:
    case Function::RemoteBackupToConfirmationScreen:
    case Function::RemoteBackupExitToHomeScreen:
    case Function::RemoteBackupToHelpScreen:
    case Function::RemoteBackupSteeringIncrement:
    case Function::RemoteBackupSteeringDecrement:
    case Function::RemoteBackupToGearboxSelect:
    case Function::RemoteBackupToGearboxNVISSelect:
    case Function::RemoteBackupExitGearboxSelect:
    case Function::RemoteBackupSwitchToRPMControl:
    case Function::RemoteBackupSwitchToRevControl:
    case Function::RemoteBackupUnavailable:
        return true;
    // All other functions (Gearbox, Hybrid, Illumination) are not:
    default:
        return false;
    };
}

void DisplayButtonManager::HandleButtonFunctionChanged( Button button, Function function )
{
    auto buttonIndex = static_cast< uint32_t >( button );
    // Lock the ButtonReceiver so that no press event will be caused until after the button is Up
    _buttons[buttonIndex].Lock();
    if ( button < Button::SoftButtonCount )
    {
        // Disable all SoftButtons that the Display doesn't handle.
        // This prevents spurious SoftButton LostFunctionality faults if the SDUConsole is bound before us
        // and sends inputs for those buttons, causing their condition to leave NeverFunctional and then go to LostFunctionality
        // once the SDUConsole is bound and stops sending these as SoftButtons. The DisplaySourceManager checks for
        // Disabled SoftButtons and doesn't update them.
        auto* pdisplayController = DisplayModelManager::Instance().SystemModel().LocalDisplayController();
        if ( pdisplayController != nullptr )
        {
            pdisplayController->SoftButtonInput( buttonIndex ).SetEnabled( FunctionIsAssignedToSoftButton( function ) );
        }
    }

    // Notify other classes that this function has changed
    ButtonFunctionChanged( button, function );
}

void DisplayButtonManager::FireEvent( Function function, HJTypes::ButtonEvent buttonEvent )
{
    switch ( function )
    {
        case Function::AlarmAcknowledge:
            AlarmButtonEvent( buttonEvent );
            break;

        case Function::EngineIdleAdjustmentShortcut:
        case Function::ThreeAxisGainAdjustmentShortcut:
        case Function::NightVisionAdjustmentShortcut:
        case Function::RemoteBackupToHelpScreen:
        case Function::RemoteBackupSwitchToRPMControl:
        case Function::RemoteBackupSwitchToRevControl:
        case Function::RemoteBackupExitToHomeScreen:
        case Function::RemoteBackupExitGearboxSelect:
        case Function::RemoteBackupToGearboxSelect:
        case Function::RemoteBackupToGearboxNVISSelect:
        case Function::RemoteBackupToConfirmationScreen:
        case Function::Back:
        case Function::BackToHomeScreen:
        case Function::NavigateUp:
        case Function::NavigateDown:
        case Function::NavigateSelect:
        case Function::ShoreChargingScreenShortcut:
            DisplayButtonEvent( buttonEvent, function );
            break;

        case DisplayButtonManager::Function::None:
            // Do nothing, a button was pressed while not available
            // Fall-through..
        case Function::RemoteBackupNavUpButton:
        case Function::RemoteBackupNavDownButton:
        case Function::RemoteBackupSteeringDecrement:
        case Function::RemoteBackupSteeringIncrement:
        case Function::RemoteBackupToFeedbackScreen:
        case Function::IlluminationUp:
        case Function::IlluminationDown:
        case Function::GearboxPortOuter:
        case Function::GearboxPortInner:
        case Function::GearboxCentrePort:
        case Function::GearboxCentre:
        case Function::GearboxCentreStarboard:
        case Function::GearboxStarboardInner:
        case Function::GearboxStarboardOuter:
        case Function::HybridAutomatic:
        case Function::HybridElectric:
        case Function::HybridBoost:
        case Function::HybridDiesel:
        case Function::HybridGeneration:
        default:
            // Do nothing, we don't handle this function
            break;
    }
}
