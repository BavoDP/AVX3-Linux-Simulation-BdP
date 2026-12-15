/// A Fire-Fighting (JETfighter) Control Set in the System Model.
/// Owns Sources for JETfighter control; and is bound to a FFCU.
///

// Includes
#include "AVX3SystemModel/Layout/Area/FireFightingControlSet.h"
#include "AVX3SystemModel/Layout/Area/ControlStation.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Models::System;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

    FireFightingControlSet::FireFightingControlSet() :
        _target( HJTypes::PropulsionLineLocation::Unknown ),
        _pparent( nullptr ),
        _fifiInputGroupData(),
        _onOff( AVX3Types::DiagnosticCode::FiFiOnOff, _fifiInputGroupData ),
        _throttleIdle( AVX3Types::DiagnosticCode::FiFiThrottleIdleInput, _fifiInputGroupData ),
        _throttle( AVX3Types::DiagnosticCode::FiFiThrottleInput, _fifiInputGroupData )
    { }

    void FireFightingControlSet::Tick()
    {
        // Tick sources and pull Triggers...
        {
            SourceEvents eventFlags;
            _onOff.Tick( eventFlags );
            _throttleIdle.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<FireFightingControlSet>( FiFiButtonInputUpdated, *this, eventFlags );
        }
        {
            SourceEvents eventFlags;
            _throttle.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<FireFightingControlSet>( FiFiThrottleInputUpdated, *this, eventFlags );
        }
        // Always Tick the PotentialSourceData LAST!
        _fifiInputGroupData.Tick();
    }

    bool FireFightingControlSet::Host( IVisitor<IModelItem&>& visitor )
    {
        return visitor.Visit( _onOff ) &&
               visitor.Visit( _throttleIdle ) &&
               visitor.Visit( _throttle );
    }

    void FireFightingControlSet::SetParentControlStation( ControlStation& parent )
    {
        _pparent = &( parent );
        parent.FireFightingControlSets().Add( *this );
    }

    // Source Updaters - Update Sources by processing incoming messages

    void FireFightingControlSet::Update( const SecondaryControlInput& message,
                                         const AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().FireFightingControlSet()
                                                        : nullptr;
        if ( psourceOwner != nullptr )
        {
            // No Leaders for FiFiControlSet - process ALL Updates...
            // Update Sources (using the message Network Reference as Source 'Identifier')
            {
                SourceEvents eventFlags;

                psourceOwner->_onOff.Update( message.Button[0], sourceNetwork, eventFlags );
                psourceOwner->_throttleIdle.Update( message.Button[1], sourceNetwork, eventFlags );
                // Notify users of potential changes
                PullUpdatedTriggerIfRelevant<FireFightingControlSet>( FiFiButtonInputUpdated, *psourceOwner, eventFlags );
            }
            {
                SourceEvents eventFlags;

                psourceOwner->_throttle.Update( message.Position[0], sourceNetwork, eventFlags );
                // Notify users of potential changes
                PullUpdatedTriggerIfRelevant<FireFightingControlSet>( FiFiThrottleInputUpdated, *psourceOwner, eventFlags );
            }
        }
    }

    void FireFightingControlSet::UpdateFiFiInputSourcesTimeout( bool fifiControlSetIsActive )
    {
        _fifiInputGroupData.SetTimeout( fifiControlSetIsActive ? SystemConstraints::FastRateExpiryTime
                                                               : SystemConstraints::SlowRateExpiryTime );
    }

}
// namespace HamJet::Models::SystemModels::AVX3
