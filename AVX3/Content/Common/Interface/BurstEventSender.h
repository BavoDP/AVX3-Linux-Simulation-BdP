/// A sender for cases where we want to send a specific message following an event,
/// but the rest of the time send a fixed 'nominal' message at a slow rate.
/// When the event occurs the BurstEventSender will send the given message for burstCount messages at burstInterval.
/// In the absence of any event it will send the nominal message at the slowInterval.
///
#pragma once

#include <stdint.h>
#include "BurstOnChangeSender.h"
#include "HJNetworkComms/NetworkService.h"

namespace AVX3
{
    template<typename MessageT>
    class BurstEventSender
    {
    public:
        /// Construct a BurstEventSender.
        /// burstInterval and slowInterval specified in milliseconds
        ///
        BurstEventSender( MessageT nominalMessage, uint32_t burstInterval, uint32_t slowInterval, uint8_t burstCount = 4,
                          HamJet::Comms::Network::NetworkPortReference networkReference = HamJet::Comms::Network::NetworkService::AllNetworks,
                          HamJet::Protocols::ISO11783Protocol::Address destinationAddress = HamJet::Protocols::ISO11783Protocol::AddressGlobal ) :
            _nominalMessage{ nominalMessage },
            _eventMessage{ nominalMessage },
            _networkReference{ networkReference },
            _destinationAddress{ destinationAddress },
            _sender{ burstInterval, slowInterval, burstCount }
        {}

        bool SendEvent( MessageT message )
        {
            _eventMessage = message;
            return _sender.SendAsRequired( &_eventMessage, true, _networkReference, _destinationAddress );
        }

        /// Should be called at an interval equal to burstInterval
        ///
        void Tick()
        {
            _sender.SendAsRequired( ( _sender.PendingBurstMessages() > 0 ) ? &_eventMessage : &_nominalMessage,
                                    false, _networkReference, _destinationAddress );
        }

        /// If a Send is already in progress, calling SendEvent with a new message will cancel the in-progress Send and replace it.
        /// This may or may not result in the original event being dropped, depending on how many Ticks have passed and whether the
        /// receiver was able to receive any of the sent messages.
        /// The BurstEventSender does not support queueing up events, but callers that do wish to implement some sort of queueing can
        /// check this function to determine whether they are clear to Send the next event, without interfering with any in-flight bursts.
        ///
        bool SendIsInProgress() const
        {
            return _sender.PendingBurstMessages() > 0;
        }

    private:
        MessageT _nominalMessage;
        MessageT _eventMessage;
        HamJet::Comms::Network::NetworkPortReference _networkReference;
        HamJet::Protocols::ISO11783Protocol::Address _destinationAddress;
        BurstOnChangeSender _sender;
    };
}
