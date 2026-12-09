/// Manages the multiplexer that controls which node is physically connected to the outputs
/// Allows control to be requested, relinquished, and determined
///
/// This contains a RACTL specific implementation of RequestMux(). A RACTL specific implementation
/// is needed because updating the state of dependent input pins after writing to an output pin
/// is much slower in hardware emulation (and therefore needs a sleep) than in real hardware.
///
/// Multiplexer logic table:
/// A  B  Switch
/// 0  0  Stay
/// 0  1  B
/// 1  0  A
/// 1  1  Stay
///

// Includes
#include "MuxManager.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Diagnostics;
using HamJet::Types::HJTypes::NodeNumber;


namespace AVX3
{
    // Partial Class Implementation

    void MuxManager::RequestMux()
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );

        // If we haven't been initialised yet, _request will be ChannelNone and HAL will throw a _DEBUG_ASSERT_
        if ( !HAL::WritePin( _request, true, true ) )
        {
            Trace::WriteLineIf( _Trace, "%s: Fault: Unable to request MUX.", __FUNCTION__ );
        }
        else if ( _requestStatus != HWMap::ChannelNone )
        {
            // If this is a "NOREQ", 'true' means NOTHING is requesting the Mux
            // If this is a "IS_REQD", 'true' means SOMETHING is requesting the Mux
            bool requestPin;

            // PENDING(NE 16/2/18) - It seems like a delay is needed between writing to the Request
            // pin and reading the NoRequest pin. On the PCU the ReadPin below ALWAYS returns noRequestPin=true
            // even though the node got the Mux. Adding a sleep of 0.5 ms between writing and reading causes
            // the ReadPin to return noRequestPin=false as expected. Shorter delays may be OK.

            if ( !HAL::ReadPin(_requestStatus, requestPin, true) || (requestPin == _requestIsNoRequest) )
            {
                // There is a Pin defined, AND either we couldn't read it OR it is a "NOREQ" and is 'true' OR it is a "IS_REQD" and is 'false'...
                // PENDING: This is a fault that should be sent to the fault handling entity.
                Trace::WriteLineIf( _Trace, "%s: Fault: Unable to request MUX.", __FUNCTION__ );
            }
        }
    }

}
// namespace AVX3
