/// Controls CAN termination for the NTU
///

#include "NTUCANTerminator.h"
#include "CANTerminator.h"

#include "HJTypes/Types.h"
#include "HJNetworkComms/NetworkService.h"

using namespace AVX3;
using namespace HamJet::Protocols::HJProtocol;
using namespace HamJet::Comms::Network;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Types::HJTypes;

void NTUCANTerminator::HandleCANTerminationMessage( const CANTermination & message, NetworkPortReference sourceNetwork,
                                                          Address sourceAddress )
{
    // The VCU & NTU bus bridge is set up to not bridge CANTermination messages,
    // so we assume that if the message has got this far it must be for me!

    // Set the CAN Termination if told too and the key is correct
    if ( message.SetState && ( message.Key == _TerminationKey ) &&
         ( ( message.State == Discrete::On ) || ( message.State == Discrete::Off ) ) )
    {
        CANTerminator::Set( message.State );
    }

    // Whatever the contents of the message,
    // send a message with our CAN Termination status
    CANTermination response;
    response.SetState = false;
    response.Key = 0;
    response.State = CANTerminator::IsSet();

    // Send the response addressed back to the sender - this means that other NTUs on the
    // extension bus won't respond to this message.
    // This may well mean that the PG gets wrapped up in a "destination addressable"
    // PG, so the bus bridge filtering needs to be able to cope with that.
    NetworkService::Send( &response, sourceNetwork, sourceAddress );
}
