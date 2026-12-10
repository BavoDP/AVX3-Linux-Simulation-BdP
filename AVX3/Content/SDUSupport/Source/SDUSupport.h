/// SDUSupport specific Node App

#pragma once

// Includes
#include "Node.h"
#include "BusStatus.h"

namespace AVX3
{
    // Types
    class SDUSupport : public SupportNode<DualNetworkMaximumNodes>
    {
    public:
        /// Initialise node specific behaviour and HMI
        ///
        SDUSupport();

        static uint8_t GetCCUControlAddresses( BusStatus::AddressArray& recordedAddresses );

    protected:
        /// @see Node::NodeRecordStructure
        ///
        HamJet::Data::Utilities::IPackable& NodeRecordStructure() override { return _nodeRecord; }

        /// @see Node::CheckNodeRecordContent
        ///
        bool CheckNodeRecordContent() override { return true; }

    private:
        // SDUSupport doesn't have a Node Record
        Node::DummyNodeRecord _nodeRecord;
    };

}
