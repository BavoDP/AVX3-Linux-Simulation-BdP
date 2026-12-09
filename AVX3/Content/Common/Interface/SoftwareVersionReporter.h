/// Sends out the software version when requested.
///
/// Just a temporary implementation for support app testing!
///
/// @file   SoftwareVersionReporter.h
/// @date   18/08/2016
///

#pragma once

// Includes
#include <stdint.h>

#include "ISO11783Protocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"


namespace AVX3
{
    // Types
    class SoftwareVersionReporter
    {
    public:

        // PENDING: Remove this once AVX3Protocol::SoftwareVersion is deprecated and support tool uses HJProtocol::ApplicationVersion
        /// Handle a request for the software version
        ///
        /// @param sourceNetwork    the network on which the request was received
        /// @param sourceAddress    the address from which the request was received
        /// @param ack              an Acknowledgement message that can be filled out by the function
        ///
        /// @return     Whether or not to send the Acknowledgement.
        ///
        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNSoftwareVersion)
        ///
        static bool HandleSoftwareVersionRequest(
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
            HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        // PENDING: Remove this once HJProtocol::ApplicationVersion is deprecated and support tool uses HJProtocol::ApplicationVersionExtended
        /// Handle a request for the application software version
        ///
        /// @param sourceNetwork    the network on which the request was received
        /// @param sourceAddress    the address from which the request was received
        /// @param ack              an Acknowledgement message that can be filled out by the function
        ///
        /// @return     Whether or not to send the Acknowledgement.
        ///
        /// @attribute Handler(Request, HamJet::Protocols::HJProtocol::PGNumber::PGNApplicationVersion)
        ///
        static bool HandleApplicationVersionRequest(
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
            HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        // PENDING: Remove this once HJProtocol::BootloaderVersion is deprecated and support tool uses HJProtocol::BootloaderVersionExtended
        /// Handle a request for the Bootloader Software Version
        ///
        /// @param sourceNetwork    network on which the request was received
        /// @param sourceAddress    address from which the request was received
        /// @param ack              an Acknowledgement message that can be filled out by the function
        ///
        /// @return     Whether or not to send the Acknowledgement.
        ///
        /// @attribute Handler(Request, HamJet::Protocols::HJProtocol::PGNumber::PGNBootloaderVersion)
        ///
        static bool HandleBootloaderVersionRequest(
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
            HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        // PENDING: Remove this once HJProtocol::PackageVersion is deprecated and support tool uses HJProtocol::PackageVersionExtended
        /// Handle a request for the Application Package version
        ///
        /// @param sourceNetwork    network on which the request was received
        /// @param sourceAddress    address from which the request was received
        /// @param ack              an Acknowledgement message that can be filled out by the function
        ///
        /// @return     Whether or not to send the Acknowledgement.
        ///
        /// @attribute Handler(Request, HamJet::Protocols::HJProtocol::PGNumber::PGNPackageVersion)
        ///
        static bool HandlePackageVersionRequest(
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
            HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );


        /// Handle a request for the NEW-STYLE Application Software version
        ///
        /// @attribute Handler(Request, HamJet::Protocols::HJProtocol::PGNumber::PGNApplicationVersionExtended)
        ///
        static bool HandleApplicationVersionExtendedRequest(
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
            HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// Handle a request for the NEW-STYLE Bootloader Software Version
        ///
        /// @attribute Handler(Request, HamJet::Protocols::HJProtocol::PGNumber::PGNBootloaderVersionExtended)
        ///
        static bool HandleBootloaderVersionExtendedRequest(
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
            HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// Handle a request for the NEW-STYLE Application Package version
        ///
        /// @attribute Handler(Request, HamJet::Protocols::HJProtocol::PGNumber::PGNPackageVersionExtended)
        ///
        static bool HandlePackageVersionExtendedRequest(
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
            HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

    };

}
// namespace AVX3
