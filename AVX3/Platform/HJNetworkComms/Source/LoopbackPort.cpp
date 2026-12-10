/// Implementation of a LoopbackPort (a special kind of PDUBuffer Port) that allows sending PDUs to ourselves
///

// Includes
#include "HJNetworkComms/LoopbackPort.h"

using namespace HamJet::Comms::ISO11783;


namespace HamJet {
namespace Comms {
namespace Network
{

/// Create a new LoopbackPort
///
LoopbackPort::LoopbackPort( uint_fast8_t capacity, HamJet::RTE::Blocking::ISettable* ploopbacksWaitingEvent ) :
    _pduPool( capacity ),
    _pduQueue( capacity, ploopbacksWaitingEvent )
{ }

bool LoopbackPort::HasDataToFetch()
{
    return _pduQueue.Count() > 0;
}

PDUBuffer* LoopbackPort::Fetch()
{
    if ( _pduQueue.Count() > 0 )
    {
        // DO release the claim on this PDUBuffer as it's now out of the queue.
        // There is still the LOOPBACKCLAIM PDUPool claim outstanding, which will be resolved later
        return _pduQueue.Dequeue( true );
    }
    return nullptr;
}

bool LoopbackPort::Send( PDUBuffer& pduBuffer )
{
    // -:LOOPBACKCLAIM:- Search on this text to find all matching un-claims...
    PDUBuffer* ppdu = _pduPool.Claim();
    if ( ppdu != nullptr )
    {
        ppdu->PDUContent = pduBuffer.PDUContent;
        if ( _pduQueue.Enqueue( *ppdu ) )
        {
            // Success!!!
            return true;
        }
        // We failed to enqueue the Loopback - make sure we release the Buffer back to its Pool
        // -:LOOPBACKCLAIM:- Search on this text to find all matching claims...
        ppdu->ReleaseClaim();
    }
    // Failure :-(
    // This will only fail if your Loopback queue or PDUPool isn't deep enough - which is a programming error -
    // but not one that should stop the code running in Release...
    _DEBUG_ASSERT_INFO_( false, "Loopback Failed! Make your Loopback queue deeper." );
    return false;
}

}
}
}
// namespace HamJet::Comms::Network
