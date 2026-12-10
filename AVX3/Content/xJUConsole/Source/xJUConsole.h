/// xJUConsole-specific Node application
///

#pragma once

// Includes
#include "Node.h"
#include "AVX3NodeRecords/xJUConsoleNodeRecord.h"
#include "xJUModelManager.h"
#include "Generated/xJUConsoleDiagnostics.h"

namespace AVX3
{
    // Types

    class xJUConsole : public FollowerNode<SingleNetworkMaximumNodes, xJUModelManager, xJUConsoleDiagnostics>
    {
    public:
        /// Initialise the Hardware on this node
        ///
        xJUConsole();

        /// Get a reference to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static xJUConsoleNodeRecord::BindingSection& Binding();

        /// Get a reference to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static xJUConsoleNodeRecord::ConfigurationSection& Configuration();

        /// Get a reference to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static xJUConsoleNodeRecord::ContextSection& Context();

        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

    protected:
        /// @see Node::NodeRecordStructure
        ///
        HamJet::Data::Utilities::IPackable& NodeRecordStructure() override { return _nodeRecord; }

        /// @see Node::CheckNodeRecordContent
        ///
        bool CheckNodeRecordContent() override;

        /// @see Node::NodeRecordVesselKey
        ///
        HamJet::Types::HJTypes::Key32 NodeRecordVesselKey() override;

    private:
        /// @see Node::HandleNewNodeRecord
        ///
        void HandleNewNodeRecord() override;

        /// Node Record
        xJUConsoleNodeRecord _nodeRecord;
        /// Local Context
        HamJet::Models::SystemModels::AVX3::ExtendedControlSetContext _localContext;
    };
}