///
/// A Datablock Buffer of a fixed size for use by the Comms Stack.
///

#pragma once

// Includes
#include "HamRTime/Collections/Buffer.h"
#include "HamRTime/Collections/Datablock.h"


// Defines & Macros

namespace HamJet {
namespace Comms {
namespace DataLink
{
    // Types

    /// Non-templated interface so that users of datablocks can have
    /// a pointer to a datablock buffer of unknown size
    ///
    struct IDatablockBuffer : public HamJet::RTE::Collections::Buffer
    {
    public:
        virtual HamJet::RTE::Collections::IDatablock& DataContent() = 0;

    };

    /// A datablock of size 'N'. Derived from Buffer so it can be stored in
    /// buffer queues and buffer pools.
    ///
    template<uint32_t N>
    struct DatablockBuffer : IDatablockBuffer
    {

        HamJet::RTE::Collections::IDatablock& DataContent() override { return _dataContent; }

    private:
        HamJet::RTE::Collections::Datablock<N> _dataContent;
    };

    /// A basic datablock of size 223 for NMEA2000 Fast-Packets.
    using FastPacketDatablockBuffer = DatablockBuffer<223> ;

    /// A basic datablock of size 1785 for ISO17783 Connected Mode
    using ConnectedModeDatablockBuffer = DatablockBuffer<1785> ;
}
}
}
