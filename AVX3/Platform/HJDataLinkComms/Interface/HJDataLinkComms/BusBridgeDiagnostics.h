///
/// Diagnostics interface for a BusBridge.
/// Note this is in addition to the Diagnostics interface it inherits through ICANFrameBufferPort.
/// @file   BusBridgeDiagnostics.h
/// @date   07/06/2017
///

#ifndef __BUSBRIDGEDIAGNOSTICS_H__
#define __BUSBRIDGEDIAGNOSTICS_H__

// Includes
#include <stdint.h>

// Defines

class TestBusBridge;

namespace HamJet {
namespace Comms {
namespace DataLink
{
// Constant data

// Types

class BusBridgeDiagnostics
{
public:
    /// Supply the default values for initialisation and for the default instance returned
    /// when this diagnostic isn't supported.
    ///
    BusBridgeDiagnostics() : 
        _bridged( 0 ), 
        _bridgingErrors( 0 ) 
    {
    }

    /// The number of frames bridged
    ///
    uint32_t FramesBridged() const { return _bridged; }

    /// The number of times a frame failed to bridge
    ///
    uint16_t FramesUnbridged() const { return _bridgingErrors; }

protected:
    /// Number of 'Sends' that were actually bridges
    uint32_t _bridged;
    /// Number of times an attempt to bridge to a Port has failed
    uint16_t _bridgingErrors;

};


// Global data

// Macros

// Functions

} // DataLink
} // Comms
} // HamJet

#endif // __BUSBRIDGEDIAGNOSTICS_H__
