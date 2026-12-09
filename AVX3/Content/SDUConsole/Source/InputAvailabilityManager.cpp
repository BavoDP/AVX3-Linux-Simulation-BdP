/// Manages the Input Availability Indicators for an SDU: An array of Softkey availability indicators and a navigation availability indicator
/// Its purpose is to show the Backup Availability state.
///
/// Consists of an array of adjustable indicators, and a separate adjustable indicator.
/// It has been written to use the SDU button mapping so it can determine which softkey buttons correspond to which
/// function
///

// Includes
#include "InputAvailabilityManager.h"
#include "Context.h"

#include "OperatingConditionManager.h"
#include "InputAvailabilityLamp.h"
#include "MembershipManager.h"
#include "ConsoleModelManager.h"
#include "SDUConsoleInputMap.h"
#include "SDUConsole.h"
#include "SDUConsoleButtonMonitor.h"
#include "SDUConsoleParameters.h"

#include "AVX3Types/Types.h"

using AVX3::InputAvailabilityManager;
using AVX3::InputAvailabilityLamp;
using AVX3::ButtonVector;
using AVX3::Button;

using namespace HamJet::Models;
using HamJet::Models::SystemModels::AVX3::PropulsionLine;
using HamJet::Models::SystemModels::AVX3::DisplayController;
using namespace HamJet::Types;
using HamJet::Types::AVX3Types::VesselPowerMode;


// Defines

// Types

// External data

// Local data
InputAvailabilityManager::SoftButtons InputAvailabilityManager::_softButtons;

bool InputAvailabilityManager::_inControl = false;
SystemModels::AVX3::DisplayController* InputAvailabilityManager::_pdisplayController = nullptr;
SystemModels::AVX3::RemoteController* InputAvailabilityManager::_premoteController = nullptr;

void InputAvailabilityManager::Init( ButtonVector& buttons )
{
    // Save references for all the buttons with SoftButton functions
    for ( const auto& iterator : buttons )
    {
        auto& button = iterator.Item();
        switch ( button.GetFunction() )
        {
        case Button::Function::DisplaySoftButton:
        case Button::Function::RemotePortOuterGearboxControl:
        case Button::Function::RemotePortInnerGearboxControl:
        case Button::Function::RemoteCentrePortGearboxControl:
        case Button::Function::RemoteCentreGearboxControl:
        case Button::Function::RemoteCentreStarboardGearboxControl:
        case Button::Function::RemoteStarboardInnerGearboxControl:
        case Button::Function::RemoteStarboardOuterGearboxControl:
        case Button::Function::HybridAutomatic:
        case Button::Function::HybridElectric:
        case Button::Function::HybridBoost:
        case Button::Function::HybridDiesel:
        case Button::Function::HybridGeneration:
            // This is a button with a softkey function, this could change!
            _softButtons.Add( button );
            break;
        default:
            // This button in the input map does not have a softkey function
            break;
        }

        if ( _softButtons.FreeSpace() == 0 )
        {
            break;
        }
    }

    // Set the initial availability state
    InputAvailabilityLamp::SetNavigateUpAvailable( false );
    SDUConsoleButtonMonitor::SetNavUpButtonActive( false );

    InputAvailabilityLamp::SetNavigateSelectAvailable( false );

    InputAvailabilityLamp::SetNavigateDownAvailable( false );
    SDUConsoleButtonMonitor::SetNavDownButtonActive( false );

    for ( uint32_t i = 0; i < InputAvailabilityLamp::SoftButtonCount; i++ )
    {
        InputAvailabilityLamp::SetSoftButtonIsAvailable( i, false );
    }
}

void InputAvailabilityManager::HandleSystemModelUpdated()
{
    // We assume that the ModelManager will only call this handler when Stopped or in FunctionalInitialisation.
    _DEBUG_ASSERT_( ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped ) ||
                    ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation ) ||
                    ( OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults ) );

    // Reset all stored system model pointers, these are now invalid
    _inControl = false;
    _pdisplayController = nullptr;
    _premoteController = nullptr;

    // Set the initial availability state
    InputAvailabilityLamp::SetNavigateUpAvailable( false );
    SDUConsoleButtonMonitor::SetNavUpButtonActive( false );

    InputAvailabilityLamp::SetNavigateSelectAvailable( false );

    InputAvailabilityLamp::SetNavigateDownAvailable( false );
    SDUConsoleButtonMonitor::SetNavDownButtonActive( false );

    for ( uint32_t i = 0; i < InputAvailabilityLamp::SoftButtonCount; i++ )
    {
        InputAvailabilityLamp::SetSoftButtonIsAvailable( i, false );
    }
}

void InputAvailabilityManager::HandleInControlSetUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                          const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        bool priorInControl = _inControl;
        if ( const auto inControlSet = remoteController.InControlSetContext().Latched();
             inControlSet.has_value() )
        {
            _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

            if ( SDUConsole::NodeRecordExists() )
            {
                _inControl = Context::Matches( inControlSet.value() );
            }
            else
            {
                // Don't update the _inControl flag when not bound
            }
        }
        else
        {
            _inControl = false;
        }

        if ( priorInControl != _inControl )
        {
            UpdateGearboxIndicators();
        }
    }
}

void InputAvailabilityManager::HandleDisplayButtonAvailabilityUpdated( SystemModels::AVX3::DisplayController& displayController,
                                                                       const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Always need to update display button availabilities, no matter what the Operating Condition.
    if ( _pdisplayController == nullptr )
    {
        _pdisplayController = &displayController;
    }
    else
    {
        // We've already got it, however we only expect to have one of these so
        // This will catch us if we see more than one
        _DEBUG_ASSERT_( _pdisplayController == &displayController );
    }
    UpdateDisplayIndicators();
}

void InputAvailabilityManager::HandlePropulsionLineModeUpdated( SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                                          const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // NOTE: We only follow our current Leader...
    // We assume that the Source Manager checks the OperatingCondition is Operational before
    // updating the Source and triggering this trigger.
    _DEBUG_ASSERT_( !eventFlags.LatchedSourceUpdated || OperatingConditionManager::IsOperational() );

    UpdateGearboxIndicators();
}

void InputAvailabilityManager::HandleRemoteHybridAvailabilityUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                                      const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // NOTE: We only follow our current Leader...
    // We assume that the Source Manager checks the OperatingCondition is Operational before
    // updating the Source and triggering this trigger.
    _DEBUG_ASSERT_( !eventFlags.LatchedSourceUpdated || OperatingConditionManager::IsOperational() );

    if ( eventFlags.LatchedSourceUpdated )
    {
        _premoteController = &remoteController;
        UpdateHybridIndicators();
    }
}

void InputAvailabilityManager::Tick()
{
    UpdateDisplayIndicators();
    UpdateGearboxIndicators();
    UpdateHybridIndicators();
}

void InputAvailabilityManager::UpdateGearboxIndicators()
{
    SystemModels::AVX3::SystemModel& systemModel = ConsoleModelManager::Instance().SystemModel();

    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        PropulsionLine& propulsionLine = iterator.Item();
        // Find the softkey that is bound to this location
        const HJTypes::PropulsionLineLocation location = propulsionLine.BoundLocation();
        const Button::Function function = Button::ToFunction( location );
        const bool controlAvailable = propulsionLine.RemoteGearboxControlStatus().Equals( AVX3Types::GearboxControlStatus::Available );
        for ( uint32_t i = 0; i < _softButtons.Count(); i++ )
        {
            if ( _softButtons.Item( i ).GetFunction() == function )
            {
                // We can change gears if the remote gearbox control is available and we're in control
                InputAvailabilityLamp::SetSoftButtonIsAvailable( i, controlAvailable && _inControl );
            }
        }
    }
}

void InputAvailabilityManager::UpdateDisplayIndicators()
{
    // Set the Nav Buttons.
    // Available means that they will be Illuminated.
    // Active means they will be processed internally for Illumination control (rather than used for GUI navigation)
    bool navUpAvailable = false;
    bool navUpActive = false;
    bool navSelectAvailable = false;
    // We never handle navSelect locally so this variable is just to keep things consistent.
    // We won't actually use it.
    bool navSelectActive = false;
    bool navDownAvailable = false;
    bool navDownActive = false;

    if ( _pdisplayController == nullptr )
    {
        // We don't know yet.
        // Assume we can use these for Illumination, if we're Operational
        if ( OperatingConditionManager::IsOperational() )
        {
            navUpAvailable = true;
            navUpActive = true;

            // Nav Select is not used for Illumination
            navSelectAvailable = false;
            navSelectActive = false;

            navDownAvailable = true;
            navDownActive = true;
        }
        else
        {
            // Don't use the buttons for anything
            navUpAvailable = false;
            navUpActive = false;

            navSelectAvailable = false;
            navSelectActive = false;

            navDownAvailable = false;
            navDownActive = false;
        }
    }
    else
    {
        navUpAvailable = NavButtonIsAvailable( navUpActive, _pdisplayController->NavUpAvailability() );
        navSelectAvailable = NavButtonIsAvailable( navSelectActive, _pdisplayController->NavSelectAvailability() );
        navDownAvailable = NavButtonIsAvailable( navDownActive, _pdisplayController->NavDownAvailability() );

        // Set the SoftButtons
        for ( const auto& iterator : _softButtons )
        {
            auto& button = iterator.Item();
            const auto availability = _pdisplayController->SoftButtonAvailability( iterator.Index() ).Value( HJTypes::Discrete::NotFitted );
            if ( availability == HJTypes::Discrete::NotFitted )
            {
                // The GUI doesn't want authority over this button. We will handle it ourselves.
                button.ClearAlternativeFunction();
            }
            else
            {
                if ( button.GetFunction() != Button::Function::DisplaySoftButton )
                {
                    // This button may be bound to a Gearbox, but the Display has demanded use of it. Set the alternative function to allow this.
                    button.SetAlternativeFunction( Button::Function::DisplaySoftButton );
                }
                InputAvailabilityLamp::SetSoftButtonIsAvailable( iterator.Index(), ( availability == HJTypes::Discrete::On ) );
            }
        }
    }

    // These are set whether or not we have a DisplayController
    InputAvailabilityLamp::SetNavigateUpAvailable( navUpAvailable );
    SDUConsoleButtonMonitor::SetNavUpButtonActive( navUpActive );

    InputAvailabilityLamp::SetNavigateSelectAvailable( navSelectAvailable );
    // Note no SetNavigateSelectActive as we don't have any local handler

    InputAvailabilityLamp::SetNavigateDownAvailable( navDownAvailable );
    SDUConsoleButtonMonitor::SetNavDownButtonActive( navDownActive );
}

void InputAvailabilityManager::UpdateHybridIndicators()
{
    bool automaticIsAvailable = false;
    bool electricIsAvailable = false;
    bool boostIsAvailable = false;
    bool dieselIsAvailable = false;
    bool generationIsAvailable = false;

    if ( _premoteController != nullptr )
    {
        automaticIsAvailable = _premoteController->HybridAutomaticIsAvailable().Value( false );
        electricIsAvailable = _premoteController->HybridElectricIsAvailable().Value( false );
        boostIsAvailable =  _premoteController->HybridBoostIsAvailable().Value( false );
        dieselIsAvailable = _premoteController->HybridDieselIsAvailable().Value( false );
        generationIsAvailable = _premoteController->HybridGenerationIsAvailable().Value( false );
    }

    // If we're not a Hybrid none of the Button Functions here will match
    for ( auto& iterator : _softButtons )
    {
        const auto& button = iterator.Item();
        auto index = iterator.Index();
        switch ( button.GetFunction() )
        {
        case Button::Function::HybridAutomatic:
            InputAvailabilityLamp::SetSoftButtonIsAvailable( index, automaticIsAvailable && _inControl );
            break;
        case Button::Function::HybridElectric:
            InputAvailabilityLamp::SetSoftButtonIsAvailable( index, electricIsAvailable && _inControl );
            break;
        case Button::Function::HybridBoost:
            InputAvailabilityLamp::SetSoftButtonIsAvailable( index, boostIsAvailable && _inControl );
            break;
        case Button::Function::HybridDiesel:
            InputAvailabilityLamp::SetSoftButtonIsAvailable( index, dieselIsAvailable && _inControl );
            break;
        case Button::Function::HybridGeneration:
            InputAvailabilityLamp::SetSoftButtonIsAvailable( index, generationIsAvailable && _inControl );
            break;
        default:
            // Not interested in this button
            break;
        }
    }
}

bool InputAvailabilityManager::NavButtonIsAvailable( bool& isActive, SystemModels::AVX3::Source<HJTypes::Discrete>& availabilitySource )
{
    bool isAvailable = false;
    const HJTypes::Discrete availability = availabilitySource.Value( HJTypes::Discrete::NotFitted );
    if ( availability == HJTypes::Discrete::NotFitted )
    {
        // The Display is either no longer present, or it is present and is telling us to use this button for whatever we want
        if ( OperatingConditionManager::IsOperational() )
        {
            isAvailable = true;
            isActive = true;
        }
        else
        {
            isAvailable = false;
            isActive = false;
        }
    }
    else
    {
        if ( availability == HJTypes::Discrete::On )
        {
            // The Display is requesting the use of this button
            isAvailable = true;
            isActive = false;
        }
        else
        {
            // The Display is explicitly telling us to turn off this button
            isAvailable = false;
            isActive = false;
        }
    }

    return isAvailable;
}