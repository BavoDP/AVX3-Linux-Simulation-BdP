/// Definitions of functors that send IParameterGroups from a given Source Address.
/// Returns whether the IParameterGroup was successfully sent.
///

#pragma once

#include "HamRTime/Patterns/Functor.h"
#include "BaseProtocol/IParameterGroup.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"

namespace HamJet::Comms::ISO11783
{
    /// A functor that satisfies this interface will send the given Parameter Group if possible,
    /// to the Destination Address given, from the Source Address given (or the claimed Address if this is AddressGlobal).
    /// NOTE that the Source Address should be one that has been claimed by the Port (or AddressGlobal).
    ///
    /// Signature = bool Function( IParameterGroup& toSend, Address destination, Address source );
    ///
    using IParameterGroupSendFunctor = HamJet::RTE::Patterns::IFunctor<bool, HamJet::Protocols::BaseProtocol::IParameterGroup&,
                                                                             HamJet::Protocols::ISO11783Protocol::Address,
                                                                             HamJet::Protocols::ISO11783Protocol::Address>;

    /// A functor that satisfies this interface will be notified when the Connected Mode Receiver
    /// successfully sends a CTS while receiving a packeted PGN from the given peer address.
    ///
    /// Signature = void Function( uint32_t packetedPgn, Address peerAddress );
    ///
    using IConnectedModeActivityFunctor = HamJet::RTE::Patterns::IFunctor<void, uint32_t,
                                                                                HamJet::Protocols::ISO11783Protocol::Address>;

    /// A functor that satisfies this interface will send the given Parameter Group if possible,
    /// using the Source Address Given, to the Global Destination Address.
    ///
    /// Signature = bool Function( IParameterGroup& toSend, Address source );
    ///
    using IParameterGroupBroadcastFunctor = HamJet::RTE::Patterns::IFunctor<bool, HamJet::Protocols::BaseProtocol::IParameterGroup&,
                                                                                  HamJet::Protocols::ISO11783Protocol::Address>;

}
