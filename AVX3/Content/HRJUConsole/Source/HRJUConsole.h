/// HRJUConsole-specific Node application
///

#pragma once

// Includes
#include "Node.h"
#include "HRJUConsoleUnitHeap.h"


namespace AVX3
{
    // Types
    // The only thing the HRJU needs to see is the connected HRIU
    class HRJUConsole : public UnboundNode<HamJet::Models::SystemModels::AVX3::SystemConstraints::HRIUNodesPerUnit,
                                           HamJet::Types::AVX3Types::Group::Private,
                                           HRJUConsoleUnitHeap>
    {
    public:
        /// Initialise the Hardware on this node
        ///
        HRJUConsole();

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemoteJoystickIndication)
        static void HandleRemoteJoystickIndication( const HamJet::Protocols::AVX3Protocol::RemoteJoystickIndication& message );

    protected:
        /// @see Node::NodeRecordStructure
        ///
        HamJet::Data::Utilities::IPackable& NodeRecordStructure() override { return _nodeRecord; }

        /// @see Node::CheckNodeRecordContent
        ///
        bool CheckNodeRecordContent() override { return true; }

    private:
        // HRJUConsole doesn't have a Node Record
        Node::DummyNodeRecord _nodeRecord;

    };

}
