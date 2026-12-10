/// The Support Operation to read the Vessel Identifier from the Vessel Controller
///

// Includes
#include "RetrieveVesselIdentifier.h"
#include "VesselControllerReplacementMonitor.h"

#include "VesselIdentityManager.h"
#include "MembershipManager.h"

#include "HJNetworkComms/NetworkService.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Comms::Network;
using namespace HamJet::Comms::NMEA2000;

using namespace HamJet::RTE::Diagnostics;


// Class Implementation
Requestor RetrieveVesselIdentifier::_requestor;


RetrieveVesselIdentifier::RetrieveVesselIdentifier( ManualMembership* pmembership ) :
    _pmembership( pmembership )
{
    Trace::WriteLine( __FUNCTION__ );

    // PENDING: handle failure?
    _requestor.Cancel();

    if ( ( _pmembership != nullptr ) && MembershipManager::MembershipActivitiesAreEnabled() )
    {
        // Keep Overridden and Stopped - If required.
        _pmembership->Override();
        _pmembership->Stop();
    }
}

RetrieveVesselIdentifier::~RetrieveVesselIdentifier()
{
    Trace::WriteLine( __FUNCTION__ );
}

PercentageShort RetrieveVesselIdentifier::Poll()
{
    if ( MembershipManager::MembershipActivitiesAreEnabled() )
    {
        // Keep Overridden and Stopped
        _pmembership->Override();
        _pmembership->Stop();
    }

    PercentageShort progress = PercentageShort::Error;
    if ( VesselControllerReplacementMonitor::UnitReplacementDataIsOK() == Discrete::NotFitted )
    {
        // No need to do anything.
        progress = PercentageShort::OK;
    }
    else if ( (_pmembership == nullptr) ||
              (_pmembership->LeaderNode() == nullptr) ||
              (_pmembership->LeaderNode()->FirstPresentNetworkInfo() == nullptr) )
    {
        Trace::WriteLine( "%s: ABORTING - No Leader Unit", __FUNCTION__ );
        progress = PercentageShort::Error;
    }
    else if ( auto requestState = _requestor.State();
              requestState == GroupFunction::StateType::Idle )
    {
        // We haven't started yet - let's kick things off...
        NetworkPortReference network = _pmembership->LeaderNode()->FirstPresentNetworkInfo()->NetworkID;
        auto* pport = NetworkService::Port( network );
        ISO11783Protocol::Address address = _pmembership->LeaderNode()->FirstPresentNetworkInfo()->Address;

        _requestor.Start( AVX3Protocol::PGNumber::PGNVesselIdentity, *pport, network, address );

        progress = ( PercentageShort::Maximum / 3 ) * 1;
    }
    else if ( requestState == GroupFunction::StateType::Running )
    {
        // Waiting for the Leader to send us the Vessel Identifier
        progress = ( PercentageShort::Maximum / 3 ) * 2;
    }
    else if ( requestState == GroupFunction::StateType::Succeeded )
    {

        progress = PercentageShort::OK;
    }
    else
    {
        // Something went wrong :(
        progress = PercentageShort::Error;
    }

    Trace::WriteLineIf( _Trace || !IsInRange( progress ), "%s: %u %s", __FUNCTION__, progress.BaseValue(), PercentageShort::ToString( progress ) );
    return progress;
}


void RetrieveVesselIdentifier::HandleVesselIdentity( const AVX3Protocol::VesselIdentity& message,
                                                            const HamJet::Comms::ISO11783::PDU& pdu,
                                                            ISO11783Protocol::Address sourceAddress )
{
    Trace::WriteLineIf( _Trace, "%s: %d", __FUNCTION__, sourceAddress );
    if ( _requestor.IsRunning() && ( _requestor.Address() == sourceAddress ) )
    {
        VesselIdentityManager::VesselGUID vesselGUID;
        uint_fast8_t i = 0;
        for ( char& character : vesselGUID )
        {
            character = message.VesselGUID[i];
            i++;
        }

        // NOTE: this also erases the PersistentVariables directory in NV file system
        VesselIdentityManager::SetVesselIdentifier( vesselGUID );

        _requestor.Done();

        // New data has been retrieved. Re-Init the monitor!
        VesselControllerReplacementMonitor::Init();
    }
}
