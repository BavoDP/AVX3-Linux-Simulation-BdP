/// A Backup Control Set in the System Model - Will be linked to a Control Station.
/// Owns Sources for Backup Input; and is bound to a BIU.
///

// Includes
#include "AVX3SystemModel/Layout/Area/BackupControlSet.h"
#include "AVX3SystemModel/Layout/Area/ControlStation.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types;
using namespace HamJet::Models::System;


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    BackupControlSet::BackupControlSet() :
        _gearboxButtonIsShared( false ),
        _inputAvailable( false ),
        _backupButtonInputGroupData(),
        _onOff( AVX3Types::DiagnosticCode::BackupOnOff, _backupButtonInputGroupData ),
        _gearboxInput( AVX3Types::DiagnosticCode::BackupGearboxInput, _backupButtonInputGroupData ),
        _rpmIncrement( AVX3Types::DiagnosticCode::BackupRPMIncrement, _backupButtonInputGroupData ),
        _rpmDecrement( AVX3Types::DiagnosticCode::BackupRPMDecrement, _backupButtonInputGroupData ),
        _steeringIncrement( AVX3Types::DiagnosticCode::BackupSteeringIncrement, _backupButtonInputGroupData ),
        _steeringDecrement( AVX3Types::DiagnosticCode::BackupSteeringDecrement, _backupButtonInputGroupData ),
        _reverseIncrement( AVX3Types::DiagnosticCode::BackupReverseIncrement, _backupButtonInputGroupData ),
        _reverseDecrement( AVX3Types::DiagnosticCode::BackupReverseDecrement, _backupButtonInputGroupData ),
        _pparent( nullptr )
    { }

    void BackupControlSet::Tick()
    {
        // Tick BackupControlSet sources
        {
            SourceEvents eventFlags;
            _onOff.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<BackupControlSet>( BackupOnOffInputUpdated, *this, eventFlags );
        }
        {
            SourceEvents eventFlags;
            _gearboxInput.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<BackupControlSet>( BackupGearboxInputUpdated, *this, eventFlags );
        }
        {
            SourceEvents eventFlags;
            _rpmIncrement.Tick( eventFlags );
            _rpmDecrement.Tick( eventFlags );
            _steeringIncrement.Tick( eventFlags );
            _steeringDecrement.Tick( eventFlags );
            _reverseIncrement.Tick( eventFlags );
            _reverseDecrement.Tick( eventFlags );

            PullUpdatedTriggerIfRelevant<BackupControlSet>( BackupIncDecInputsUpdated, *this, eventFlags );
        }
        // Always Tick the PotentialSourceData LAST!
        _backupButtonInputGroupData.Tick();
    }

    bool BackupControlSet::Host( IVisitor<IModelItem&>& visitor )
    {
        return visitor.Visit( _onOff ) &&
               visitor.Visit( _gearboxInput ) &&
               visitor.Visit( _rpmIncrement ) &&
               visitor.Visit( _rpmDecrement ) &&
               visitor.Visit( _steeringIncrement ) &&
               visitor.Visit( _steeringDecrement ) &&
               visitor.Visit( _reverseIncrement) &&
               visitor.Visit( _reverseDecrement );
    }

    void BackupControlSet::SetParentControlStation( ControlStation& parent )
    {
        _pparent = &( parent );
        parent.BackupControlSets().Add( *this );
    }

    // Source Updaters - Update Sources by processing incoming messages

    void BackupControlSet::UpdateBackupInputSources( const BackupButtonInput& message,
                                                     AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().BackupControlSet()
                                                        : nullptr;
        if ( psourceOwner != nullptr )
        {
            // No Leaders for Backup - process ALL Updates...
            // Update Sources (using the message Network Reference as Source 'Identifier')
            {
                SourceEvents eventFlags;

                psourceOwner->_onOff.Update( message.OnOff, sourceNetwork, eventFlags );
                // Notify users of potential changes
                PullUpdatedTriggerIfRelevant<BackupControlSet>( BackupOnOffInputUpdated, *psourceOwner, eventFlags );
            }
            {
                SourceEvents eventFlags;

                psourceOwner->_gearboxInput.Update( message.Gearbox, sourceNetwork, eventFlags );
                // Notify users of potential changes
                PullUpdatedTriggerIfRelevant<BackupControlSet>( BackupGearboxInputUpdated, *psourceOwner, eventFlags );
            }
            {
                SourceEvents eventFlags;

                psourceOwner->_rpmIncrement.Update( message.RPMIncrement, sourceNetwork, eventFlags );
                psourceOwner->_rpmDecrement.Update( message.RPMDecrement, sourceNetwork, eventFlags );
                psourceOwner->_steeringIncrement.Update( message.SteeringIncrement, sourceNetwork, eventFlags );
                psourceOwner->_steeringDecrement.Update( message.SteeringDecrement, sourceNetwork, eventFlags );
                psourceOwner->_reverseIncrement.Update( message.ReverseIncrement, sourceNetwork, eventFlags );
                psourceOwner->_reverseDecrement.Update( message.ReverseDecrement, sourceNetwork, eventFlags );

                // Notify users of potential changes
                PullUpdatedTriggerIfRelevant<BackupControlSet>( BackupIncDecInputsUpdated, *psourceOwner, eventFlags );
            }
        }
    }

}
}
}
}
// namespace HamJet::Models::SystemModels::AVX3
