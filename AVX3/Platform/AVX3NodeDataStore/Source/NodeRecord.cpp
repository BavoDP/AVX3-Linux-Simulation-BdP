/// Class describing node records stored in the node data store.
/// This class provides access to the node record header, and to the actual node record data (which is a different data structure for each node).
///

// Includes
#include "AVX3NodeDataStore/NodeRecord.h"
#include "AVX3NodeDataStore/NodeDataStorage.h"
#include "AVX3NodeDataStore/NodeDataManager.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;


namespace HamJet {
namespace Repositories {
namespace System {
namespace AVX3Node
{

    // Local Functions

    // Zero-initialise the node record data so that any calls to Count will return zero.
    // Have to silence an annoying warning saying that the compiler is going to do what it is meant to
    // https://msdn.microsoft.com/en-us/library/1ywe7hcy.aspx
    #if defined(_MSC_VER)
    #pragma warning(push)
    #pragma warning(disable: 4351)
    #endif
    NodeRecord::NodeRecord() :
        _nodeRecordData{}, _nodeRecordLength(0), _loaded(false)
    {}
    #if defined(_MSC_VER)
    #pragma warning(pop)
    #endif

    Error NodeRecord::Load( GUID28 guid, NodeNumber nodeNumber, uint_fast8_t expectedVersion, bool ignoreVersion /*=false*/ )
    {
        Error result = NodeDataStorage::RetrieveNodeRecord( guid, nodeNumber, MaxNodeRecordLength, _nodeRecordData, &_nodeRecordLength );

        if ( result.IsOK() )
        {
            // Check retrieved node record version against expected node record version
            if ( !ignoreVersion && _nodeRecordData[NodeRecord::_HeaderVersionIndex] != expectedVersion )
            {
                Debug::WriteLine( "%s: WRONG version. Expected = %u, Actual = %u", __FUNCTION__, expectedVersion,
                                                                                   _nodeRecordData[NodeRecord::_HeaderVersionIndex] );
                result = { ErrorNo::ErrorVersion, "Incorrect Node Record Version" };
                _loaded = false;
            }
            else if ( _nodeRecordLength <= _NodeRecordHeaderLength )
            {
                Debug::WriteLine( "%s: Invalid Size. Expected > %u, Actual = %u", __FUNCTION__, _NodeRecordHeaderLength,
                                                                                  _nodeRecordLength );

                result = { ErrorNo::ErrorInvalid, "Node Record length is less than the expected Header length" };
                _loaded = false;
            }
            else
            {
                Debug::WriteLine( "%s: Version OK. Version = %u", __FUNCTION__, _nodeRecordData[NodeRecord::_HeaderVersionIndex] );
                _loaded = true;
            }
        }
        else
        {
            Debug::WriteLine( "%s: Unable to load Node Record (%d: %s)", __FUNCTION__, result.Value(), result.What() );
        }
        return result;
    }

    NodeRecord::NodeRecordHeader* NodeRecord::Header() const
    {
        NodeRecordHeader* pheader = nullptr;
        if ( !_loaded )
        {
            // Don't assert - this will happen on nodes
            // that don't have a node record yet.
        }
        else
        {
            pheader = (NodeRecord::NodeRecordHeader*) &_nodeRecordData;
        }
        return pheader;
    }

    Key32 NodeRecord::BindingKey() const
    {
        if ( !_loaded )
        {
            return Key32::None;
        }
        Key32 key = Key32::None;
        NodeRecordHeader* pheader = Header();
        if ( pheader == nullptr )
        {
            // This *is* a problem - we have loaded OK
            // but the header pointer is null!
            _DEBUG_ASSERT_( true );
        }
        else
        {
            key = static_cast<Key32>( pheader->BindingKey );
        }
        return key;
    }

    NodeType NodeRecord::NodeType() const
    {
        if ( !_loaded )
        {
            return AVX3Types::NodeType::Unknown;
        }
        AVX3Types::NodeType result = AVX3Types::NodeType::Unknown;
        NodeRecordHeader* pheader = Header();
        if ( pheader == nullptr )
        {
            // This *is* a problem - we have loaded OK
            // but the header pointer is null!
            _DEBUG_ASSERT_( true );
        }
        else
        {
            result = static_cast<AVX3Types::NodeType>( pheader->NodeType );
        }
        return result;
    }

    uint32_t NodeRecord::Length() const
    {
        return _nodeRecordLength;
    }

    DesignReference NodeRecord::DesignReference() const
    {
        if ( !_loaded )
        {
            return 0xFF;
        }
        AVX3Types::DesignReference designReference( AVX3Types::DesignReference::Invalid );
        NodeRecordHeader* pheader = Header();
        if ( pheader == nullptr )
        {
            // This *is* a problem - we have loaded OK
            // but the header pointer is null!
            _DEBUG_ASSERT_( true );
        }
        else
        {
            designReference = pheader->DesignReference;
        }
        return designReference;
    }

    bool NodeRecord::Loaded() const
    {
        return _loaded;
    }

    bool NodeRecord::UnpackIntoStructure( HamJet::Data::Utilities::IPackable& nodeRecordStructure )
    {
        if ( !_loaded )
        {
            return false;
        }
        uint8_t* pdataStart = &_nodeRecordData[_NodeRecordHeaderLength];
        uint32_t dataLength = _nodeRecordLength - _NodeRecordHeaderLength;

        return nodeRecordStructure.UnpackFromBytes( pdataStart, dataLength );
    }

}
}
}
}
