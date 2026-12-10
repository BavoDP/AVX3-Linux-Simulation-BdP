/// Controls the CAN Termination on the NTU
///

#include "NTUCANTerminationController.h"

#include "AVX3SystemTracking/NodeTracker.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HJNetworkComms/NetworkService.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols::HJProtocol;
using namespace HamJet::Comms::Network;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Timing;

// Start with pre-expired timers
NTUCANTerminationInfo NTUCANTerminationController::_ntu0CANTerminationInfo = { GUID28::Invalid, Discrete::NotFitted, ExpiryTimer{ 0 } };
NTUCANTerminationInfo NTUCANTerminationController::_ntu1CANTerminationInfo = { GUID28::Invalid, Discrete::NotFitted, ExpiryTimer{ 0 } };

Discrete NTUCANTerminationController::_desiredState = Discrete::NotFitted;

bool NTUCANTerminationController::_active;

void NTUCANTerminationController::SetActive( bool active )
{
    _active = active;
    if ( active )
    {
        RequestState( NetworkPortID::SystemNetwork0 );
        RequestState( NetworkPortID::SystemNetwork1 );
    }
    else
    {
        _desiredState = Discrete::NotFitted;
    }
}

void NTUCANTerminationController::Tick()
{
    CheckExpiry( _ntu0CANTerminationInfo );
    CheckExpiry( _ntu1CANTerminationInfo );

    if ( _active )
    {
        // If the actual state doesn't match the desired state, send a command

        if ( !SendStateCommandIfRequired( NetworkPortID::SystemNetwork0, _ntu0CANTerminationInfo ) )
        {
            RequestState( NetworkPortID::SystemNetwork0 );
        }

        if ( !SendStateCommandIfRequired( NetworkPortID::SystemNetwork1, _ntu1CANTerminationInfo ) )
        {
            RequestState( NetworkPortID::SystemNetwork1 );
        }
    }
}

void NTUCANTerminationController::SetTerminationState( bool enabled )
{
    _desiredState = ( enabled ) ? Discrete::On : Discrete::Off;
}

void NTUCANTerminationController::HandleCANTerminationMessage( const CANTermination& message, NetworkPortReference sourceNetwork,
                                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
{
    NTUCANTerminationInfo& info = ( sourceNetwork == NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) ) ?
                                  _ntu0CANTerminationInfo : _ntu1CANTerminationInfo;

    Node* pnode = NodeTracker::Find( sourceAddress, sourceNetwork );

    if ( pnode != nullptr )
    {
        info.UnitGUID = pnode->BaseUnit().UnitGUID();
        info.ExpiryTimer.Start( _ExpiryTime );
        info.TerminationState = message.State;

        CANTerminationStateChanged();
    }
    else
    {
        // Invalidate
        info.UnitGUID = GUID28::Invalid;
        info.TerminationState = Discrete::NotFitted;
    }

}

void NTUCANTerminationController::CheckExpiry( NTUCANTerminationInfo& info )
{
    if ( IsValid(info.UnitGUID) &&
         !info.ExpiryTimer.IsActive() )
    {
        info.UnitGUID = GUID28::Invalid;
        info.TerminationState = Discrete::NotFitted;
        CANTerminationStateChanged();
    }
}

void NTUCANTerminationController::RequestState( NetworkPortID port )
{
    CANTermination message( 0, false, Discrete::NotFitted );
    NetworkService::Send( &message, NetworkStack::NetworkReference( port ) );
}

bool NTUCANTerminationController::SendStateCommandIfRequired( NetworkPortID port, NTUCANTerminationInfo& info )
{
    bool sent = false;

    // Send the command if:
    //   - The desired state has been set AND
    //   - We know what the actual state is AND
    //   - The actual state doesn't match the desired
    if ( ( _desiredState == Discrete::On || _desiredState == Discrete::Off ) &&
         ( info.TerminationState == Discrete::On || info.TerminationState == Discrete::Off ) &&
         ( info.TerminationState != _desiredState ) )
    {
        CANTermination message( _TerminatorKey, true, _desiredState );
        sent = NetworkService::Send( &message, NetworkStack::NetworkReference( port ) );
    }
    return sent;
}
