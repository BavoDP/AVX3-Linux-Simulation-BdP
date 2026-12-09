/// An external Alarm Ack Or Silence HMI that is associated with an AVX Control Station,
/// and is bound to an XCIU.
///

// Includes
#include "AVX3SystemModel/Layout/AssociatedAlarmAckOrSilenceHMI.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HamRTime/Macros.h"

using namespace HamJet::Models::System;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Memory;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


AssociatedAlarmAckOrSilenceHMI::AssociatedAlarmAckOrSilenceHMI() :
    _alarmAckOrSilenceInput( AVX3Types::DiagnosticCode::AssociatedAlarmAcknowledgementOrSilenceInput ),
    _pparentSystem( nullptr )
{ }


void AssociatedAlarmAckOrSilenceHMI::Tick()
{
    SourceEvents eventFlags;

    _alarmAckOrSilenceInput.Tick( eventFlags );

    PullUpdatedTriggerIfRelevant<AssociatedAlarmAckOrSilenceHMI>( AssociatedAlarmAckOrSilenceButtonInputUpdated, *this, eventFlags );
}

bool AssociatedAlarmAckOrSilenceHMI::Host( IVisitor<IModelItem&>& visitor )
{
    // Visit AssociatedAlarmAckOrSilenceHMI Input sources
    bool keepHosting = visitor.Visit( _alarmAckOrSilenceInput );

    return keepHosting;
}

void AssociatedAlarmAckOrSilenceHMI::SetParentSystem( SystemModel& parentSystem )
{
    _pparentSystem = &( parentSystem );
    parentSystem.SetAssociatedAlarmAckOrSilenceHMI( this );
}

// Source Updaters - Update Sources by processing incoming messages

void AssociatedAlarmAckOrSilenceHMI::UpdateAssociatedAlarmAckOrSilenceButtonInputs( const OperatorHMIButtonInput& message,
                                                                                           AVX3::Node* psourceNode, uint8_t sourceNetwork )
{
    auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().AssociatedAlarmAckOrSilenceHMI() : nullptr;
    if ( psourceOwner != nullptr )
    {
        // Update Sources (using the message Network Reference as Source 'Identifier')
        SourceEvents eventFlags;

        psourceOwner->_alarmAckOrSilenceInput.Update( message.AlarmAckOrSilence, sourceNetwork, eventFlags );

        // Notify users of potential changes
        PullUpdatedTriggerIfRelevant<AssociatedAlarmAckOrSilenceHMI>( AssociatedAlarmAckOrSilenceButtonInputUpdated, *psourceOwner, eventFlags );
    }
}

