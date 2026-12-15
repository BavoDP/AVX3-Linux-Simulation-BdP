/// A buffer containing a ISO11783 PDU (Protocol Data Unit) for use by the
/// Comms Stack.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Collections/Buffer.h"
#include "HamRTime/Collections/BufferQueue.h"

#include "PDU.h"


// Defines & Macros

namespace HamJet {
namespace Comms {
namespace ISO11783
{
    // Types

    /// A PDU (Protocol Data Unit) contains a ParameterGroup and
    /// meta data that describes how to send the data to its destination.
    /// Derived from Buffer so it can be stored in buffer queues and
    /// buffer pools.
    ///
    class PDUBuffer : public HamJet::RTE::Collections::Buffer
    {
    public:
        PDU PDUContent;

        /// Override the default 'Release' so we can also release the Datablock
        /// used if there is one.
        ///
        bool ReleaseClaim() override;
    };

    // This is defined here so that dependent libraries can use it
    // PENDING: Ideally we would use a "using" alias here but this class is
    // SWIGed and the version of SWIG we use at the moment (3.0.8) doesn't
    // support those (3.0.11 does).
    typedef HamJet::RTE::Collections::BufferQueue<PDUBuffer> PDUBufferQueue;


    // Global data

    // Functions

}
}
}
