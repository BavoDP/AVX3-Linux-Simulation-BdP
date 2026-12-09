/// A static class that handles the command and request messaging for other operations.
///


// Includes
#include "CommandAndRequestOperations.h"
#include "HJNetworkComms/NetworkService.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Comms::Network;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Comms::NMEA2000;

Requestor CommandAndRequestOperations::_requestor;
Commander CommandAndRequestOperations::_commander;
IFunctor0<void>* CommandAndRequestOperations::_psuccessCallback = nullptr;
IFunctor0<void>* CommandAndRequestOperations::_pfailureCallback = nullptr;
VesselIdentityManager::VesselGUID* CommandAndRequestOperations::_preceivedVesselGUID = nullptr;



void CommandAndRequestOperations::HandleError( GroupFunction* pfunction )
{
    if ( ( _pfailureCallback != nullptr ) &&
         ( ( pfunction == &_requestor ) || ( pfunction == &_commander ) ) )
    {
        ( *_pfailureCallback )( );
    }
}

void CommandAndRequestOperations::HandleSuccess( GroupFunction* pfunction )
{
    if ( ( _psuccessCallback != nullptr ) &&
        ( ( pfunction == &_requestor ) || ( pfunction == &_commander ) ) )
    {
        ( *_psuccessCallback )( );
    }
}

void CommandAndRequestOperations::SendReformatNVFileSystemRequest( uint8_t networkID, ISO11783Protocol::Address address,
                                                                   IFunctor0<void>* psuccessCallback,
                                                                   IFunctor0<void>* pfailureCallback )
{
    Trace::WriteLineIf( _Trace, __FUNCTION__ );
    _requestor.Cancel();
    _psuccessCallback = psuccessCallback;
    _pfailureCallback = pfailureCallback;
    NetworkPort* pport = NetworkService::Port( networkID );
    _requestor.Start( HJProtocol::PGNumber::PGNReformatNVFileSystem,
                      *pport, networkID, address, nullptr );
}

void CommandAndRequestOperations::SendVesselIdentityRequest( uint8_t networkID, ISO11783Protocol::Address address,
                                                             VesselIdentityManager::VesselGUID& receivedVesselGUID,
                                                             IFunctor0<void>* psuccessCallback,
                                                             IFunctor0<void>* pfailureCallback )
{
    Trace::WriteLineIf( _Trace, __FUNCTION__ );
    _requestor.Cancel();
    _psuccessCallback = psuccessCallback;
    _pfailureCallback = pfailureCallback;
    NetworkPort* pport = NetworkService::Port( networkID );
    _requestor.Start( AVX3Protocol::PGNumber::PGNVesselIdentity,
                      *pport, networkID, address, nullptr );
    _preceivedVesselGUID = &receivedVesselGUID;
}

void CommandAndRequestOperations::SendVesselIdentityCommand( uint8_t networkID, ISO11783Protocol::Address address,
                                                             VesselIdentityManager::VesselGUID& vesselGUID,
                                                             IFunctor0<void>* psuccessCallback,
                                                             IFunctor0<void>* pfailureCallback )
{
    Trace::WriteLineIf( _Trace, __FUNCTION__ );
    _commander.Cancel();
    _psuccessCallback = psuccessCallback;
    _pfailureCallback = pfailureCallback;
    NetworkPort* pport = NetworkService::Port( networkID );
    // The Commander saves a pointer to the ParameterPairs so this needs to hang around...
    static AVX3Protocol::VesselIdentityParameterPairs commandFields;
    commandFields.Clear();
    commandFields.VesselGUID.SetValue( reinterpret_cast<VesselIdentityManager::VesselGUIDAsBytes&>( vesselGUID ) );

    _commander.Start( AVX3Protocol::PGNumber::PGNVesselIdentity,
                      *pport, networkID, address, &commandFields );
}


void CommandAndRequestOperations::HandleVesselIdentity( const AVX3Protocol::VesselIdentity& message,
                                                        const HamJet::Comms::ISO11783::PDU& pdu,
                                                        ISO11783Protocol::Address sourceAddress )
{
    Trace::WriteLineIf( _Trace, "%s: %d", __FUNCTION__, sourceAddress );
    if ( _requestor.IsRunning() && ( _requestor.Address() == sourceAddress ) && ( nullptr != _preceivedVesselGUID ) )
    {
        uint_fast8_t i = 0;
        for ( char& character : *_preceivedVesselGUID )
        {
            character = message.VesselGUID[i];
            i++;
            Trace::PrintIf( _Trace, "%c", character );
        }

        _requestor.Done();
        Trace::WriteLineIf( _Trace, "!" );
        if ( _psuccessCallback != nullptr )
        {
            ( *_psuccessCallback )( );
        }
    }
}
