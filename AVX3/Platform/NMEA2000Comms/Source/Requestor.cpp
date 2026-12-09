/// Requests a PGN from a target.
///

// Includes
#include "NMEA2000Comms/Requestor.h"
#include "NMEA2000Protocol/Protocol.h"
#include "ISO11783Protocol/Protocol.h"

#include "ISO11783Comms/PDUPool.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Comms::NMEA2000;
using namespace HamJet::Protocols;


// Class Implementation

Requestor::Requestor()
    : GroupFunction()
{
}

void Requestor::Send()
{
    // -:RQSTRPDUOWNERCLAIM:- Search on this text to find all matching un-claims...
    ISO11783::PDUBuffer* ppduBuffer = ISO11783::PDUPool::Claim();
    if ( ppduBuffer != nullptr && _ppduPort != nullptr )
    {
        if ( _pfields == nullptr )
        {
            // send an ISO11783 Simple Request
            ISO11783Protocol::Request msg( _pgn );
            ppduBuffer->PDUContent.Initialise( msg, _address );
            ppduBuffer->PDUContent.EncodeParameterGroup( msg );
        }
        else
        {
            // send an NMEA2000 Complex Request
            HamJet::RTE::Collections::Blob* blob = _pfields->Pack();
            NMEA2000Protocol::RequestGroupFunction msg( _pgn, UINT32_MAX, UINT16_MAX, _pfields->Number(), blob );
            ppduBuffer->PDUContent.Initialise( msg, _address );
            ppduBuffer->PDUContent.EncodeParameterGroup( msg );
        }

        // if it fails to send here we'll retry later when we don't get a response
        (void)_ppduPort->Send(*ppduBuffer);
        // -:RQSTRPDUOWNERCLAIM:- Release the claim made above...
        ppduBuffer->ReleaseClaim();
    }
}

void Requestor::Start( uint32_t pgn,
                       HamJet::Comms::ISO11783::IPDUBufferPort& port, uint32_t networkPortReference,
                       ISO11783Protocol::Address address,
                       BaseProtocol::BaseParameterPairs* pfields /*=nullptr*/,
                       uint16_t timeout /*=RetransmitTime*/ )
{
    if (pfields != nullptr)
    {
        // MUST address a specific node
        _DEBUG_ASSERT_(address != ISO11783Protocol::Address::AddressGlobal);
    }
    _ppduPort = &port;

    GroupFunctionTarget target;
    target.Address = address;
    target.NetworkPortReference = networkPortReference;
    StartInternal(pgn, target, pfields, timeout);
}

