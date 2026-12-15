///
/// PDUBuffer function implementation
///

// Includes
#include "ISO11783Comms/PDUBuffer.h"

using namespace HamJet::Comms;


// Defines & Macros

namespace HamJet {
namespace Comms {
namespace ISO11783
{

    // Class Implementation

    /// Override the default 'Release' so we can also release the Datablock
    /// used if there is one.
    ///
    bool PDUBuffer::ReleaseClaim()
    {
        if ( ReferenceCount() == 1 )
        {
            // We need to release any datablock we may hold, before we release 'this',
            // Otherwise to Comms stack can pick 'this' in a new claim, before we have tidied up properly
            PDUContent.ReleaseDatablock();
        }

        return Buffer::ReleaseClaim();
    }

}
}
}
