/// Diagnostics interface for NIL Driver.
///
/// @file   NILDriverDiagnostics.h
/// @date   01/06/2017
///

#ifndef __NILDRIVERDIAGNOSTICS_H__
#define __NILDRIVERDIAGNOSTICS_H__

// Includes
#include <stdint.h>

// Defines

// Types

namespace HamJet {
namespace Drivers
{
class NILDriverDiagnostics
{
public:

    NILDriverDiagnostics() :
        Received( 0 ),
        ReceiveErrors( UINT16_MAX ),
        Sent( 0 ),
        SendErrors( UINT16_MAX )

    {
    }

    /// Check whether the NIL device has a fault or not. Implemented in the
    /// driver if needed.
    ///
    virtual bool HasFault() const { return false; }

    // Diagnostic Attributes
    //
    /// Total number of frames that have been received and queued.
    uint32_t Received;
    /// Number of times a receive has failed in some way
    uint16_t ReceiveErrors;
    /// Total number of frames that have been successfully fetched.
    uint32_t Sent;
    /// Number of times a send has failed in some way
    uint16_t SendErrors;
    /// Number of times a frame was received while the Rx queue was full
};

}   // namespace Drivers
}   // namespace HamJet


#endif // __NILDRIVERDIAGNOSTICS_H__
