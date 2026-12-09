/// The Support Operation to identify and program a node in the system
///

#pragma once

// Includes
#include "AVX3Protocol/Protocol.h"
#include "SupportOperation.h"
#include "HJNetworkComms/NetworkStack.h"

// Types
namespace AVX3
{
    class IdentifyAndProgramNode : public SupportOperation
    {
    public:
        IdentifyAndProgramNode( const HamJet::Protocols::AVX3Protocol::SupportOperationsSync& operationData,
                                HamJet::Comms::Network::NetworkPortReference networkReference );

        ~IdentifyAndProgramNode() override;

        HamJet::Types::HJTypes::PercentageShort Poll() override;

    private:
    };
}
