/// Engine.
/// Owns Sources for Engine interface; and is linked to a PropulsionLine -
/// which is bound to a PCU or CCU.
///
///

// Includes
#include "AVX3SystemModel/Layout/PropulsionLine/Engine.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

    Engine::Engine() :
        _inLocal( AVX3Types::DiagnosticCode::EngineInLocal ),
        _state( AVX3Types::DiagnosticCode::EngineState ),
        _startIsAllowed( AVX3Types::DiagnosticCode::EngineStartIsAllowed ),
        _rpm( AVX3Types::DiagnosticCode::PropulsionLineRPM )
    { }

    void Engine::Tick()
    {
        // Tick Engine Status sources
        {
            SourceEvents eventFlags;
            _inLocal.Tick( eventFlags );
            _state.Tick( eventFlags );
            _startIsAllowed.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<Engine>( EngineStatusUpdated, *this, eventFlags );
        }

        // Tick Engine Speed sources
        {
            SourceEvents eventFlags;
            _rpm.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<Engine>( EngineSpeedUpdated, *this, eventFlags );
        }
    }

    bool Engine::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit Engine sources
        return ( visitor.Visit( _inLocal ) &&
                 visitor.Visit( _state ) &&
                 visitor.Visit( _startIsAllowed ) &&
                 visitor.Visit( _rpm ) );
    }

    // Source Updaters - Update Sources by processing incoming messages

    void Engine::UpdateEngineStatus( const PropulsionLineStatus& message, uint8_t sourceNetwork, bool pullTrigger )
    {
        // Update Sources (using the message Network Reference as Source 'Identifier')
        SourceEvents eventFlags;

        _inLocal.Update( message.EngineInLocal, sourceNetwork, eventFlags );
        _state.Update( message.EngineState, sourceNetwork, eventFlags );
        _startIsAllowed.Update( message.EngineStartIsAllowed, sourceNetwork, eventFlags );

        // Notify users of potential changes, ONLY if this Node is the Leader
        PullUpdatedTriggerIfRelevant<Engine>( EngineStatusUpdated, *this, eventFlags, pullTrigger );
    }

    void Engine::UpdateEngineSpeed( const PropulsionIndicationFeedback& message, uint8_t sourceNetwork, bool pullTrigger )
    {
        // Update Sources (using the message Network Reference as Source 'Identifier')
        SourceEvents eventFlags;

        _rpm.Update( message.PropulsionLineRPM, sourceNetwork, eventFlags );

        // Notify users of potential changes, ONLY if this Node is the Leader
        PullUpdatedTriggerIfRelevant<Engine>( EngineStatusUpdated, *this, eventFlags, pullTrigger );
    }

}
// namespace HamJet::Models::SystemModels::AVX3
