/// Propulsion-Line I/O Expander.
/// Owns Sources for the I/O Expander interface, and is linked to a PropulsionLine ( which is bound to a Propulsion Control Unit
/// or Combined Control Unit ) and will be bound to its own PCXU.
///


// Includes
#include "AVX3SystemModel/Layout/PropulsionLine/IOExpander.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Models::System;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{
    IOExpander::IOExpander() :
        _digitalInputGroupData(),
        _digitalInputIsActive{ { AVX3Types::DiagnosticCode::ExtendedDigitalInputState, _digitalInputGroupData },
                               { AVX3Types::DiagnosticCode::ExtendedDigitalInputState, _digitalInputGroupData },
                               { AVX3Types::DiagnosticCode::ExtendedDigitalInputState, _digitalInputGroupData },
                               { AVX3Types::DiagnosticCode::ExtendedDigitalInputState, _digitalInputGroupData },
                               { AVX3Types::DiagnosticCode::ExtendedDigitalInputState, _digitalInputGroupData },
                               { AVX3Types::DiagnosticCode::ExtendedDigitalInputState, _digitalInputGroupData },
                               { AVX3Types::DiagnosticCode::ExtendedDigitalInputState, _digitalInputGroupData },
                               { AVX3Types::DiagnosticCode::ExtendedDigitalInputState, _digitalInputGroupData },
                               { AVX3Types::DiagnosticCode::ExtendedDigitalInputState, _digitalInputGroupData },
                               { AVX3Types::DiagnosticCode::ExtendedDigitalInputState, _digitalInputGroupData } },
        _analogInputGroupData(),
        _analogInputs{ { AVX3Types::DiagnosticCode::ExtendedAnalogInput, _analogInputGroupData },
                       { AVX3Types::DiagnosticCode::ExtendedAnalogInput, _analogInputGroupData },
                       { AVX3Types::DiagnosticCode::ExtendedAnalogInput, _analogInputGroupData },
                       { AVX3Types::DiagnosticCode::ExtendedAnalogInput, _analogInputGroupData } },
        _pparent( nullptr )
    { }


    void IOExpander::Tick()
    {
        // Tick sources and pull Triggers...
        {
            SourceEvents eventFlags;
            for ( auto& source : _digitalInputIsActive )
            {
                source.Tick( eventFlags );
            }
            // Always Tick the PotentialSourceData LAST!
            _digitalInputGroupData.Tick();
            PullUpdatedTriggerIfRelevant<IOExpander>( ExtendedDigitalInputUpdated, *this, eventFlags );
        }

        {
            SourceEvents eventFlags;
            for ( auto& source : _analogInputs )
            {
                source.Tick( eventFlags );
            }
            // Always Tick the PotentialSourceData LAST!
            _analogInputGroupData.Tick();
            PullUpdatedTriggerIfRelevant<IOExpander>( ExtendedAnalogInputUpdated, *this, eventFlags );
        }

    }

    bool IOExpander::Host( IVisitor<IModelItem&>& visitor )
    {
        bool keepHosting = true;
        for ( uint_fast8_t i = 0; ( i < NumOfDigitalInputs ) && keepHosting; i++ )
        {
            keepHosting = visitor.Visit( _digitalInputIsActive[i] );
        }
        for ( uint_fast8_t i = 0; ( i < NumOfAnalogInputs ) && keepHosting; i++ )
        {
            keepHosting = visitor.Visit( _analogInputs[i] );
        }

        return keepHosting;
    }


    const Source<Discrete>& IOExpander::DigitalInputIsActive( uint_fast8_t index ) const
    {
        _TRACE_ASSERT_( index < NumOfDigitalInputs );
        return _digitalInputIsActive[index];
    }

    const Source<Signal>& IOExpander::AnalogInput( uint_fast8_t index ) const
    {
        _TRACE_ASSERT_( index < NumOfAnalogInputs );
        return _analogInputs[index];
    }


    // Source Updaters - Update Sources by processing incoming messages
    void IOExpander::Update( const PropulsionLineExtendedDigitalInput& message, AVX3::Node* psourceNode, uint8_t sourceNetwork)
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().IOExpander()
                                                        : nullptr;
        if ( psourceOwner != nullptr )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')
            {
                SourceEvents eventFlags;

                uint_fast8_t i = 0;
                for ( auto& source : psourceOwner->_digitalInputIsActive )
                {
                    // Source array is sized to track all digital inputs in a message.
                    source.Update( message.InputIsActive[i], sourceNetwork, eventFlags );
                    i++;
                }

                // Notify users of changes
                PullUpdatedTriggerIfRelevant<IOExpander>( ExtendedDigitalInputUpdated, *psourceOwner, eventFlags );
            }
        }
    }

    void IOExpander::Update( const PropulsionLineExtendedAnalogInput& message, AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().IOExpander()
            : nullptr;
        if ( psourceOwner != nullptr )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')
            {
                SourceEvents eventFlags;

                uint_fast8_t i = 0;
                for ( auto& source : psourceOwner->_analogInputs )
                {
                    // Source array is sized to track all inputs in a message.
                    source.Update( message.Inputs[i], sourceNetwork, eventFlags );
                    i++;
                }

                // Notify users of changes
                PullUpdatedTriggerIfRelevant<IOExpander>( ExtendedAnalogInputUpdated, *psourceOwner, eventFlags );
            }
        }
    }

}
// namespace HamJet::Models::SystemModels::AVX3
