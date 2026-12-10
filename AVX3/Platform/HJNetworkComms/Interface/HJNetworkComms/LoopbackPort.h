/// Defines a LoopbackPort - a special kind of PDUBuffer Port that allows sending PDUs to ourselves
///
/// @file   LoopbackPort.h
/// @date   07/04/2019
///

#pragma once

// Includes
#include "ISO11783Comms/IPDUBufferPort.h"
#include "HamRTime/Blocking/ISettable.h"
#include "HamRTime/Collections/BufferPool.h"
#include "HamRTime/Collections/BufferQueue.h"


namespace HamJet {
namespace Comms {
namespace Network
{
// Types

/// Defines a LoopbackPort - a special kind of PDUBuffer Port that allows sending PDUs to ourselves
///
class LoopbackPort : public HamJet::Comms::ISO11783::IPDUBufferPort
{
public:
    LoopbackPort( uint_fast8_t capacity, HamJet::RTE::Blocking::ISettable* ploopbacksWaitingEvent );

    bool HasDataToFetch() override;

    // ALWAYS connected
    bool HasCommsConnected() override
    {
        return true;
    }

    HamJet::Comms::ISO11783::PDUBuffer* Fetch() override;

    bool Send( HamJet::Comms::ISO11783::PDUBuffer& pduBuffer ) override;

    // NEVER allow to send from a specific Address - just use 'Send'
    bool SendFrom( HamJet::Comms::ISO11783::PDUBuffer& pduBuffer,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress ) override
    {
        return false;
    }

private:
    HamJet::RTE::Collections::BufferPool<HamJet::Comms::ISO11783::PDUBuffer> _pduPool;
    HamJet::RTE::Collections::BufferQueue<HamJet::Comms::ISO11783::PDUBuffer> _pduQueue;
};


// Global data

// Macros

// Functions

}
}
}
// namespace HamJet::Comms::Network
