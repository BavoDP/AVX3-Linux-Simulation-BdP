/// DisplayController.
/// Owns Sources for Display Control, and is bound to a SDU.
///

// Includes
#include "AVX3SystemModel/Layout/AdvancedController.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HamRTime/Macros.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Memory;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    DisplayButtonStateSources::DisplayButtonStateSources( AVX3PotentialSourceData& groupedSourceData ) :
        NavUpInput( AVX3Types::DiagnosticCode::NavigationUpInput, groupedSourceData ),
        NavDownInput( AVX3Types::DiagnosticCode::NavigationDownInput, groupedSourceData ),
        NavSelectInput( AVX3Types::DiagnosticCode::NavigationSelectInput, groupedSourceData ),
        AlarmAckOrSilenceInput( AVX3Types::DiagnosticCode::AlarmAcknowledgementOrSilenceInput, groupedSourceData ),
        SoftButtonInputs
        {
            { AVX3Types::DiagnosticCode::SoftButtonInput, groupedSourceData },
            { AVX3Types::DiagnosticCode::SoftButtonInput, groupedSourceData },
            { AVX3Types::DiagnosticCode::SoftButtonInput, groupedSourceData },
            { AVX3Types::DiagnosticCode::SoftButtonInput, groupedSourceData },
            { AVX3Types::DiagnosticCode::SoftButtonInput, groupedSourceData },
        }
    { }

    DisplayButtonAvailabilitySources::DisplayButtonAvailabilitySources( AVX3PotentialSourceData& groupedSourceData ) :
        NavUpAvailability( AVX3Types::DiagnosticCode::NavigationUpAvailability, groupedSourceData ),
        NavDownAvailability( AVX3Types::DiagnosticCode::NavigationDownAvailability, groupedSourceData ),
        NavSelectAvailability( AVX3Types::DiagnosticCode::NavigationSelectAvailability, groupedSourceData ),
        SoftButtonAvailability
        {
            { AVX3Types::DiagnosticCode::SoftButtonAvailability, groupedSourceData },
            { AVX3Types::DiagnosticCode::SoftButtonAvailability, groupedSourceData },
            { AVX3Types::DiagnosticCode::SoftButtonAvailability, groupedSourceData },
            { AVX3Types::DiagnosticCode::SoftButtonAvailability, groupedSourceData },
            { AVX3Types::DiagnosticCode::SoftButtonAvailability, groupedSourceData },
        }
    { }

    DisplayController::DisplayController() :
        _buttonStateGroupData(),
        _availabilityGroupData(),
        _pparentSystem( nullptr )
    { }


    Source<ButtonState>& DisplayController::NavUpInput()
    {
        _TRACE_ASSERT_( _pbuttonStateSources != nullptr );
        return _pbuttonStateSources->NavUpInput;
    }

    Source<ButtonState>& DisplayController::NavDownInput()
    {
        _TRACE_ASSERT_( _pbuttonStateSources != nullptr );
        return _pbuttonStateSources->NavDownInput;
    }

    Source<ButtonState>& DisplayController::NavSelectInput()
    {
        _TRACE_ASSERT_( _pbuttonStateSources != nullptr );
        return _pbuttonStateSources->NavSelectInput;
    }

    Source<ButtonState>& DisplayController::AlarmAckOrSilenceInput()
    {
        _TRACE_ASSERT_( _pbuttonStateSources != nullptr );
        return _pbuttonStateSources->AlarmAckOrSilenceInput;
    }

    Source<ButtonState>& DisplayController::SoftButtonInput( uint32_t index )
    {
        _TRACE_ASSERT_( (_pbuttonStateSources != nullptr) && (index < SoftButtonCount) );
        return _pbuttonStateSources->SoftButtonInputs[index];
    }

    Source<Discrete>& DisplayController::NavUpAvailability()
    {
        _TRACE_ASSERT_( _pbuttonAvailabilitySources != nullptr );
        return _pbuttonAvailabilitySources->NavUpAvailability;
    }

    Source<Discrete>& DisplayController::NavDownAvailability()
    {
        _TRACE_ASSERT_( _pbuttonAvailabilitySources != nullptr );
        return _pbuttonAvailabilitySources->NavDownAvailability;
    }

    Source<Discrete>& DisplayController::NavSelectAvailability()
    {
        _TRACE_ASSERT_( _pbuttonAvailabilitySources != nullptr );
        return _pbuttonAvailabilitySources->NavSelectAvailability;
    }

    Source<Discrete>& DisplayController::SoftButtonAvailability( uint32_t index )
    {
        _TRACE_ASSERT_( (_pbuttonAvailabilitySources != nullptr) && (index < SoftButtonCount) );
        return _pbuttonAvailabilitySources->SoftButtonAvailability[index];
    }

    void DisplayController::AddButtonInputSources( Heap& sourceHeap )
    {
        _pbuttonStateSources = new(sourceHeap) DisplayButtonStateSources( _buttonStateGroupData );
    }

    void DisplayController::AddButtonAvailabilitySources( Heap& sourceHeap )
    {
        _pbuttonAvailabilitySources = new(sourceHeap) DisplayButtonAvailabilitySources( _availabilityGroupData );
    }

    void DisplayController::AddAllOptionalSources( Heap& sourceHeap )
    {
        AddButtonInputSources( sourceHeap );
        AddButtonAvailabilitySources( sourceHeap );
    }

    void DisplayController::Tick()
    {
        // Tick DisplayController Button Input sources
        if ( _pbuttonStateSources != nullptr )
        {
            SourceEvents eventFlags;
            _pbuttonStateSources->NavUpInput.Tick( eventFlags );
            _pbuttonStateSources->NavDownInput.Tick( eventFlags );
            _pbuttonStateSources->NavSelectInput.Tick( eventFlags );
            _pbuttonStateSources->AlarmAckOrSilenceInput.Tick( eventFlags );
            for ( auto& softButtonInput : _pbuttonStateSources->SoftButtonInputs )
            {
                softButtonInput.Tick( eventFlags );
            }
            // Always Tick the PotentialSourceData LAST!
            _buttonStateGroupData.Tick();

            PullUpdatedTriggerIfRelevant<DisplayController>( DisplayButtonInputsUpdated, *this, eventFlags );
        }
        // Tick DisplayController Button Availability Sources
        if ( _pbuttonAvailabilitySources != nullptr )
        {
            SourceEvents eventFlags;
            _pbuttonAvailabilitySources->NavUpAvailability.Tick( eventFlags );
            _pbuttonAvailabilitySources->NavDownAvailability.Tick( eventFlags );
            _pbuttonAvailabilitySources->NavSelectAvailability.Tick( eventFlags );
            for ( auto& softButtonAvailability : _pbuttonAvailabilitySources->SoftButtonAvailability )
            {
                softButtonAvailability.Tick( eventFlags );
            }
            PullUpdatedTriggerIfRelevant<DisplayController>( DisplayButtonAvailabilityUpdated, *this, eventFlags );
        }
        // Always Tick the PotentialSourceData LAST!
        _availabilityGroupData.Tick();
    }

    bool DisplayController::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit DisplayController Input sources
        bool keepHosting = ( _pbuttonStateSources == nullptr ) ||
                                ( visitor.Visit( _pbuttonStateSources->NavUpInput ) &&
                                  visitor.Visit( _pbuttonStateSources->NavDownInput ) &&
                                  visitor.Visit( _pbuttonStateSources->NavSelectInput ) &&
                                  visitor.Visit( _pbuttonStateSources->AlarmAckOrSilenceInput ) );
        if ( _pbuttonStateSources != nullptr )
        {
            for ( uint_fast8_t i = 0; (i < SoftButtonCount) && keepHosting; i++ )
            {
                keepHosting = visitor.Visit( _pbuttonStateSources->SoftButtonInputs[i] );
            }
        }

        // Visit DisplayController Availability Sources
        keepHosting = keepHosting && ( ( _pbuttonAvailabilitySources == nullptr ) ||
                            ( visitor.Visit( _pbuttonAvailabilitySources->NavUpAvailability ) &&
                              visitor.Visit( _pbuttonAvailabilitySources->NavDownAvailability ) &&
                              visitor.Visit( _pbuttonAvailabilitySources->NavSelectAvailability ) ) );
        if ( _pbuttonAvailabilitySources != nullptr )
        {
            for ( uint_fast8_t i = 0; (i < SoftButtonCount) && keepHosting; i++ )
            {
                keepHosting = visitor.Visit( _pbuttonAvailabilitySources->SoftButtonAvailability[i] );
            }
        }

        return keepHosting;
    }

    void DisplayController::SetParentSystem( SystemModel& parentSystem )
    {
        _pparentSystem = &( parentSystem );
        parentSystem.SetLocalDisplayController( this );
    }

    // Source Updaters - Update Sources by processing incoming messages

    void DisplayController::UpdateDisplayButtonInputs( const OperatorHMIButtonInput& message,
                                                       AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        UpdateButtonInputs( message.NavigateUp, message.NavigateDown, message.NavigateSelect, message.AlarmAckOrSilence, message.SoftButton,
                            psourceNode, sourceNetwork );
    }

    void DisplayController::UpdateDisplayButtonInputs( const HybridButtonInput& message,
                                                       AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        UpdateButtonInputs( message.NavigateUp, message.NavigateDown, message.NavigateSelect, message.AlarmAckOrSilence, message.SoftButton,
                            psourceNode, sourceNetwork );
    }

    void DisplayController::UpdateButtonInputs( ButtonState upButton, ButtonState downButton,
                                                ButtonState selectButton, ButtonState alarmButton,
                                                const ButtonState( &softButton )[RemoteButtonInput::BoundButtonCapacity],
                                                AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().DisplayController() : nullptr;
        if ( ( psourceOwner != nullptr ) && ( psourceOwner->_pbuttonStateSources != nullptr ) )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;

            psourceOwner->_pbuttonStateSources->NavUpInput.Update( upButton, sourceNetwork, eventFlags );
            psourceOwner->_pbuttonStateSources->NavDownInput.Update( downButton, sourceNetwork, eventFlags );
            psourceOwner->_pbuttonStateSources->NavSelectInput.Update( selectButton, sourceNetwork, eventFlags );
            psourceOwner->_pbuttonStateSources->AlarmAckOrSilenceInput.Update(alarmButton, sourceNetwork, eventFlags );

            // The SoftButton[] are indexed based on the SoftButton enum in SDUConsoleInputMap. This also matched the Physical Order of the Softkeys.
            for ( uint_fast8_t i = 0; i < RemoteButtonInput::BoundButtonCapacity; i++ )
            {
                // Don't Update if the SoftButtonInput is Disabled. This avoids updating buttons that we don't expect
                // if we get bound before the Console. This was causing spurious SourceFunctionality faults because the SDUConsole
                // would send a message with the button labeled as a SoftButton, and it's source condition would go to OK, but then once the SDUConsole
                // became bound that button could become a GearboxButton, so we would no longer get updates for it here and the source condition
                // would become LostFunctionality.
                if ( psourceOwner->_pbuttonStateSources->SoftButtonInputs[i].Status() != SourceStatus::Disabled )
                {
                    psourceOwner->_pbuttonStateSources->SoftButtonInputs[i].Update( softButton[i], sourceNetwork, eventFlags );
                }
            }

            // Notify users of potential changes
            PullUpdatedTriggerIfRelevant<DisplayController>( DisplayButtonInputsUpdated, *psourceOwner, eventFlags );
        }
    }

    void DisplayController::UpdateDisplayButtonAvailability( const SDUDisplayStatus& message,
                                                             AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().DisplayController()
                                                        : nullptr;
        if ( (psourceOwner != nullptr) && (psourceOwner->_pbuttonAvailabilitySources != nullptr) )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;

            psourceOwner->_pbuttonAvailabilitySources->NavUpAvailability.Update( message.NavigateUpAvailable, sourceNetwork, eventFlags );
            psourceOwner->_pbuttonAvailabilitySources->NavDownAvailability.Update( message.NavigateDownAvailable, sourceNetwork, eventFlags );
            psourceOwner->_pbuttonAvailabilitySources->NavSelectAvailability.Update( message.NavigateSelectAvailable, sourceNetwork, eventFlags );

            for ( uint_fast8_t i = 0; i < NUM_ELEMS( message.SoftButtonAvailable ); i++ )
            {
                psourceOwner->_pbuttonAvailabilitySources->SoftButtonAvailability[i].Update( message.SoftButtonAvailable[i], sourceNetwork, eventFlags );
            }
            // Notify users of potential changes to availability
            PullUpdatedTriggerIfRelevant<DisplayController>( DisplayButtonAvailabilityUpdated, *psourceOwner, eventFlags );
        }
    }

}
}
}
}
// namespace HamJet::Models::SystemModels::AVX3
