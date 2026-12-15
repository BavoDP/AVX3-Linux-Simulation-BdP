/// Commands a PGN on a target.
///

// Includes
#include "NMEA2000Comms/Commander.h"
#include "NMEA2000Protocol/Protocol.h"

#include "ISO11783Comms/PDUPool.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Comms::NMEA2000;
using namespace HamJet::Protocols;


// Class Implementation

Commander::Commander()
    : GroupFunction()
{
}

void Commander::Send()
{
    _DEBUG_ASSERT_(_pfields != nullptr);

    HamJet::RTE::Collections::Blob* blob = _pfields->Pack();
    // We'll never use the "set priority" feature, so always leave it as "do not change priority"
    NMEA2000Protocol::CommandGroupFunction msg( _pgn,
                                                HamJet::Types::NMEA2000Types::PrioritySet::DoNotChangePriority,
                                                _pfields->Number(),
                                                blob );

    // -:CMNDRPDUOWNERCLAIM:- Search on this text to find all matching un-claims...
    ISO11783::PDUBuffer* ppduBuffer = ISO11783::PDUPool::Claim();

    if ( ppduBuffer != nullptr && _ppduPort != nullptr )
    {
        ppduBuffer->PDUContent.Initialise( msg, _address );
        ppduBuffer->PDUContent.EncodeParameterGroup( msg );
        // if it fails to send here we'll retry later when we don't get a response
        (void)_ppduPort->Send( *ppduBuffer );

        // -:CMNDRPDUOWNERCLAIM:- Release the claim made above...
        ppduBuffer->ReleaseClaim();
    }
}

void Commander::Start( uint32_t pgn,
                       HamJet::Comms::ISO11783::IPDUBufferPort& port,
                       uint32_t networkPortReference,
                       ISO11783Protocol::Address address,
                       BaseProtocol::BaseParameterPairs* pfields,
                       uint16_t timeout /*=RetransmitTime*/ )
{
    // MUST address a specific node
    _DEBUG_ASSERT_(address != ISO11783Protocol::Address::AddressGlobal);

    _ppduPort = &port;
    _DEBUG_ASSERT_( _ppduPort != nullptr );
    GroupFunctionTarget target;
    target.Address = address;
    target.NetworkPortReference = networkPortReference;
    StartInternal(pgn, target, pfields, timeout);
}
