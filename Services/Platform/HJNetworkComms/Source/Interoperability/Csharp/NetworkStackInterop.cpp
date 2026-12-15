///
/// Implementation of parts of NetworkStack that are nornmally code-gen'd for
/// framework users
///

// Includes
#include "HJNetworkComms\NetworkStack.h"

namespace HamJet {
namespace Comms {
namespace Network
{

// Class implementation

// Assume ALL protocols are supported for framework app users - in most cases they are
// C# apps that have their own methods for routing incoming methods.
// If you have a use case that requires something different, feel free to implement it!
bool NetworkStack::ProtocolIsSupported( HamJet::Comms::Network::NetworkPortReference network,
    HamJet::Protocols::BaseProtocol::ProtocolName name )
{
    return true;
}
}
}
}
