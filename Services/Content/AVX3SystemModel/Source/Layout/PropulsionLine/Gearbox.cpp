/// Gearbox.
/// Owns Sources for Gearbox interface; and is linked to a PropulsionLine -
/// which is bound to a PCU or CCU.
///

// Includes
#include "AVX3SystemModel/Layout/PropulsionLine/Gearbox.h"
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

    Gearbox::Gearbox() :
        _controlGearboxFeedback( AVX3Types::DiagnosticCode::ControlGearboxFeedback ),
        _gearboxStatusGroupData(),
        _shiftInhibitPinState( AVX3Types::DiagnosticCode::ShiftInhibitPinState, _gearboxStatusGroupData ),
        _shiftIsInhibited( AVX3Types::DiagnosticCode::ShiftIsInhibited, _gearboxStatusGroupData )
    { }

    void Gearbox::Tick()
    {
        // Tick Gearbox Feedback sources
        {
            SourceEvents eventFlags;
            _controlGearboxFeedback.Tick( eventFlags );

            PullUpdatedTriggerIfRelevant<Gearbox>( ControlGearboxFeedbackUpdated, *this, eventFlags );
        }

        // Tick Gearbox Status (Control Availability) sources
        {
            SourceEvents eventFlags;
            _shiftInhibitPinState.Tick( eventFlags );
            _shiftIsInhibited.Tick( eventFlags );
            // Always Tick the PotentialSourceData LAST!
            _gearboxStatusGroupData.Tick();

            PullUpdatedTriggerIfRelevant<Gearbox>( GearboxShiftInhibitUpdated, *this, eventFlags );
        }
    }

    bool Gearbox::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit Gearbox sources
        return (
            visitor.Visit( _controlGearboxFeedback ) &&
            visitor.Visit( _shiftInhibitPinState ) &&
            visitor.Visit( _shiftIsInhibited ) );
    }


    // Source Updaters - Update Sources by processing incoming messages

    void Gearbox::UpdateControlGearboxFeedback( const PropulsionControlFeedback& message, uint8_t sourceNetwork, bool pullTrigger )
    {
        // NOTE: We only get this message when the PCU Propulsion-Line's Leader VCU is in ControlMethod::DirectSurface.
        // We don't check for this here - if it needs to be checked for, the caller can do it.
        // Previous code (BackupSourceManager, PropulsionLineSourceManager, DisplaySourceManager) just assumed that
        // the PCU Propulsion-Line was doing its job...

        // Update Sources (using the message Network Reference as Source 'Identifier')
        SourceEvents eventFlags;

        _controlGearboxFeedback.Update( message.PhysicalGearbox, sourceNetwork, eventFlags );

        // Notify users of potential changes, ONLY if this Node is the Leader
        PullUpdatedTriggerIfRelevant<Gearbox>( ControlGearboxFeedbackUpdated, *this, eventFlags, pullTrigger );
    }

    void Gearbox::UpdateControlGearboxFeedback( const PropulsionVectorControlFeedback& message, uint8_t sourceNetwork, bool pullTrigger )
    {
        // NOTE: We only get this message when the PCU Propulsion-Line's Leader VCU is in ControlMethod::ThrustVector.
        // We don't check for this here - if it needs to be checked for, the caller can do it.
        // Previous code (BackupSourceManager, PropulsionLineSourceManager, DisplaySourceManager) just assumed that
        // the PCU Propulsion-Line was doing its job...

        // Update Sources (using the message Network Reference as Source 'Identifier')
        SourceEvents eventFlags;

        _controlGearboxFeedback.Update( message.PhysicalGearbox, sourceNetwork, eventFlags );

        // Notify users of potential changes, ONLY if this Node is the Leader
        PullUpdatedTriggerIfRelevant<Gearbox>( ControlGearboxFeedbackUpdated, *this, eventFlags, pullTrigger );
    }

    void Gearbox::UpdateGearboxControlAvailability( const PropulsionLineStatus& message, uint8_t sourceNetwork, bool pullTrigger )
    {
        // Update Sources (using the message Network Reference as Source 'Identifier')
        SourceEvents eventFlags;

        _shiftInhibitPinState.Update( message.ShiftInhibitPinState, sourceNetwork, eventFlags );
        _shiftIsInhibited.Update( message.ShiftIsInhibited, sourceNetwork, eventFlags );

        // Notify users of potential changes, ONLY if this Node is the Leader
        PullUpdatedTriggerIfRelevant<Gearbox>( GearboxShiftInhibitUpdated, *this, eventFlags, pullTrigger );
    }

}
// namespace HamJet::Models::SystemModels::AVX3
