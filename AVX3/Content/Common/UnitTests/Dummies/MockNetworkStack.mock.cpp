/// Mock the Network Stack so that Common classes that rely on a NetworkPortID->NetworkPortReference
/// mapping can be unit tested.

#include "MockNetworkMap.mock.h"

namespace HamJet {
namespace Comms {
namespace Network
{
    NetworkPortReference NetworkStack::NetworkReference( NetworkPortID networkPortID )
    {
        switch ( networkPortID )
        {
        case NetworkPortID::MockNetwork0:
            return ( 1 << 0 );
        case NetworkPortID::MockNetwork1:
            return ( 1 << 1 );
        default:
            return 0;
        }
    }
}
}
}
