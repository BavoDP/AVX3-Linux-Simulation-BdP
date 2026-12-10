/// Handler for requests for node addresses recorded by NodeMonitor
///

#pragma once

// Includes
#include <stdint.h>

#include "NMEA2000Protocol/Protocol.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HamRTime/Patterns/Functor.h"
#include "AVX3SystemModel/SystemConstraints.h"


namespace AVX3
{

    class RecordedAddressesReporter
    {
    public:

        // If memory becomes an issue can reduce this to 32 bytes by sending a bit array instead of a list of
        // addresses.
        using AddressArray = HamJet::Protocols::ISO11783Protocol::Address[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNodeAddressesPerBus];
        using GetRecordedAddressesFunction = HamJet::RTE::Patterns::Function<bool,
            HamJet::Drivers::HWMap::CANPort,
            uint8_t,
            HamJet::Comms::Network::NetworkPortReference,
            AddressArray&,
            uint8_t&>;

        /// Initialise with a CAN Port count.
        /// Optionally provide a Function to get the Recorded Addresses on the given CANPort.
        /// If this isn't provided, it will rely on the built-in Address Recording of Monitoring Bus Bridges.
        ///
        static void Init( uint8_t canPortCount, GetRecordedAddressesFunction* pgetRecordedAddresses=nullptr );

        /// Handle a request for the recorded addresses
        ///
        /// @param fields           const reference to the Parameter Pairs defining the request
        /// @param sourceNetwork    the network on which the request was received
        /// @param ack              acknowledgement message that can be filled out by the function
        ///
        /// @return                 whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexRequest, HamJet::Protocols::AVX3Protocol::PGNumber::PGNRecordedAddresses)
        ///
        static bool HandleRecordedAddressesRequest( const HamJet::Protocols::AVX3Protocol::RecordedAddressesParameterPairs& fields,
                                                    HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                    HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    private:
        static uint8_t _canPortCount;
        static GetRecordedAddressesFunction* _pgetRecordedAddresses;
    };
}
