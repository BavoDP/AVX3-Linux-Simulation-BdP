/// A Mock of enough of the Network Service to allow Unit Tests to run.
/// This just provides the NetworkService::Send() function, with the ability to examine what has just been sent (if anything).
///

#include "MockNetworkService.mock.h"

#include "AVX3Protocol/PGN.h"
#include "AVX3Types/Types.h"
#include "HJNetworkComms/NetworkService.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"

using namespace HamJet::Protocols;
using namespace HamJet::Comms;
using namespace HamJet::Comms::Network;

namespace
{
    uint32_t lastSentPGN = AVX3Protocol::PGNumberInvalid;
    const BaseProtocol::IParameterGroup* plastSentPG = nullptr;
}

bool NetworkService::Send( const BaseProtocol::IParameterGroup* pparameterGroup,
                           NetworkPortReference networkReference /* =AllNetworks */,
                           ISO11783Protocol::Address destinationAddress  /* =ISO11783Protocol::AddressGlobal */ )
{
    lastSentPGN = pparameterGroup->PGN();
    plastSentPG = pparameterGroup;
    (void)networkReference;
    (void)destinationAddress;

    return true;
}

bool NetworkService::SendFrom( const BaseProtocol::IParameterGroup* pparameterGroup,
                               ISO11783Protocol::Address sourceAddress,
                               NetworkPortReference networkReference /* = AllNetworks */,
                               ISO11783Protocol::Address destinationAddress /* = HamJet::Protocols::ISO11783Protocol::AddressGlobal */ )
{
    lastSentPGN = pparameterGroup->PGN();
    plastSentPG = pparameterGroup;
    (void)sourceAddress;
    (void)networkReference;
    (void)destinationAddress;
    return true;
}

uint32_t MockNetworkService::LastSentPGN()
{
    uint32_t result = lastSentPGN;
    // Automagically clear on read...
    lastSentPGN = AVX3Protocol::PGNumberInvalid;

    return result;
}

const HamJet::Protocols::BaseProtocol::IParameterGroup* MockNetworkService::LastSentPG()
{
    auto* result = plastSentPG;
    plastSentPG = nullptr;
    return result;
}
