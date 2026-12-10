/// Class describing node records stored in the node data store.
/// This class provides access to the node record header, and to the actual node record data (which is a different data structure for each node).
///

#pragma once

// Includes
#include <stdint.h>
#include <stddef.h>
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/IPackable.h"
#include "HamRTime/ErrorNo.h"
#include "HJFileSystem/Block.h"
#include "NodeDataStorage.h"

namespace HamJet {
namespace Repositories {
namespace System {
namespace AVX3Node
{

// Types
class NodeRecord
{

public:
    // We are limited by the maximum allowable Node Data Storage Record Size.
    // PENDING: could be reduced to save RAM, or made node-specific
    static const uint32_t MaxNodeRecordLength = NodeDataStorage::MaximumRecordSize;

    NodeRecord();

    HamJet::RTE::Diagnostics::Error Load( HamJet::Types::HJTypes::GUID28 guid, HamJet::Types::HJTypes::NodeNumber nodeNumber, uint_fast8_t expectedVersion, bool ignoreVersion = false );

    HamJet::Types::AVX3Types::NodeType NodeType() const;

    HamJet::Types::HJTypes::Key32 BindingKey() const;

    uint32_t Length() const;

    HamJet::Types::AVX3Types::DesignReference DesignReference() const;

    bool Loaded() const;

    bool UnpackIntoStructure( HamJet::Data::Utilities::IPackable& nodeRecordStructure );


    // For parsing usage only
#pragma pack(push, 1)
    struct NodeRecordHeader
    {
        uint32_t CRC32;
        uint32_t BindingKey;
        uint16_t NodeType;
        uint8_t Version;
        uint8_t DesignReference;
    };
#pragma pack(pop)

    NodeRecordHeader* Header() const;

private:
    static constexpr uint32_t _NodeRecordHeaderLength = sizeof( NodeRecordHeader );
    const uint32_t _HeaderVersionIndex = offsetof( NodeRecordHeader, Version );

    uint8_t _nodeRecordData[MaxNodeRecordLength];
    uint32_t _nodeRecordLength;
    bool _loaded;

};

}
}
}
}
