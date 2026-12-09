/// Manages the Multiplexer that controls which node is physically connected to the outputs and external devices.
/// Allows control to be requested, relinquished, and determined.
///
/// This contains a Win32 specific implementation of RequestMux().
/// A Win32 specific implementation is needed because updating the state of dependent input pins after writing to
/// an output pin is much slower in hardware emulation than in real hardware.
///
/// Multiplexer logic table:
/// A  B  Switch
///-------------
/// 0  0  Stay
/// 0  1  B
/// 1  0  A
/// 1  1  Stay
///
/// Nodes with Muxes:   CCUControl      CIUConsole          JCUControl / BTCUControl
///                     MBUConsole      PCUPropulsionLine   SDUConsole      xJUCommon
///

// Includes
#include <Windows.h>

#include "HamRTime/Diagnostics/Trace.h"

#include "MuxManager.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Diagnostics;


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

        // The hardware design allows the mux request to be read back (via _requestStatus pin).
        // We do not do that here, as all we would be testing is emulator functionality and not
        // hardware faults, as per the design intent.
        // (The previous Win32 implementation caused "SoftwareTick too long" Trace on calls to `RequestMux()`.
        // In addition, The RACTL implementation's only performs a Trace::WriteLine()- there is
        // no other action to be emulated.)
    }

}
// namespace AVX3
