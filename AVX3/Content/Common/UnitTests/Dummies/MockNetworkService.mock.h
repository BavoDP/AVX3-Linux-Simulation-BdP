/// A Mock of enough of the Network Service to allow Unit Tests to run.
/// This just provides the NetworkService::Send() function, with the ability to examine what has just been sent (if anything).
///

#pragma once

#include "BaseProtocol/IParameterGroup.h"


namespace MockNetworkService
{

    /// Get the last sent PGN (if any). Also clears the value automagically.
    uint32_t LastSentPGN();

    /// Get the last sent Parameter Group (if any). Also clears the value automagically.
    const HamJet::Protocols::BaseProtocol::IParameterGroup* LastSentPG();

}

