/// Class to manage the Node Fault List Screen
/// Displays a list of faults (for a previously selected node)
///
/// @file   NodeFaultListScreen.h
/// @date   7/6/2019
///

#pragma once

// Includes
#include "GUI/SingleStringItemListScreen.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "SystemFaultTracker.h"
// Defines

// Types

namespace AVX3
{
    static constexpr uint32_t NodeFaultListScreenCapacity = SystemFaultTracker::MaximumFaultsPerNode;

    class NodeFaultListScreen : public SingleStringItemListScreen
    {
    public:
        NodeFaultListScreen( );

        void Configure( HamJet::Types::HJTypes::GUID28 unitGUID,
                        HamJet::Types::AVX3Types::NodeType nodeType,
                        HamJet::Types::HJTypes::NodeNumber nodeNumber,
                        bool nodeIsRedundant );

        void Populate() override;

    private:
        // Gives the ability to provide overridden Node Type text beyond the normal NodeTypeToString method
        const char* GetNodeFaultListScreenNodeTypeText( HamJet::Types::AVX3Types::NodeType nodeType );

        char _title[MaxTitleSize];

        // Currently selected & displayed node
        HamJet::Types::HJTypes::GUID28 _unitGUID;
        HamJet::Types::AVX3Types::NodeType _nodeType;
        HamJet::Types::HJTypes::NodeNumber _nodeNumber;

        // item buffer passed into the ListScreen base class for its storage
        HamJet::RTE::Collections::FixedSizeArray<TextBuffer, NodeFaultListScreenCapacity> _itemBuffer;
    };

}

// Global data

// Macros

// Functions
