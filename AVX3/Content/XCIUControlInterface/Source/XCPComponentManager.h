/// Management of J1939/ISO11783 Component Nodes in an AVX XCP-based System.
///
/// This class provides basic node functions like reporting CI, SI, and PGNLists.
/// On going Operational all of the required Identification data is read from relevant Nodes and cached for responding to Requests.
///

#pragma once

// Includes
#include "HamRTime/Memory/Heap.h"
#include "HJNetworkComms/NetworkService.h"
#include "NMEA2000Comms/Requestor.h"
#include "XCTypes/Types.h"
#include "HJDataUtilities/String.h"
#include "HJIdentity/NodeIdentity.h"
#include "AVX3SystemModel/Layout/SystemFunction.h"
#include "AVX3SystemModel/SystemConstraints.h"


// Types
namespace AVX3
{
    /// Management of J1939/ISO11783 Component Nodes in an AVX XCP-based System.
    ///
    class XCPComponentManager
    {
    public:
        /// Get notified when the System Model has been set-up by an attempt to load a NodeRecord
        ///
        /// @attribute Handler(SystemModelUpdated, Function)
        static void HandleSystemModelUpdated();

        /// Perform any queued jobs, such as: getting Serial No.s; sending Tx PGN Lists; etc...
        ///
        /// @attribute Handler(CommandTick, 200)
        static void Tick();


        /// Handle a request for Component Identification from the External Controller (XCP-Side).
        ///
        /// @param sourceNetwork        Network on which the request was received
        /// @param sourceAddress        Address from which the request was received
        /// @param destinationAddress   Address the Request was directed at (must NOT be 'Global')
        /// @param ack                  Acknowledgement message that can be filled out by the function
        ///
        /// @return     Whether or not to send the Acknowledgement ('true' means 'Send ACK/NACK').
        ///
        /// @attribute Handler(Request, HamJet::Protocols::ISO11783Protocol::PGNumber::PGNComponentIdentification)
        static bool HandleComponentIdentificationRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                          HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                          HamJet::Protocols::ISO11783Protocol::Address destinationAddress,
                                                          HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// Handle a request for Software Identification from the External Controller (XCP-Side).
        /// blueARROW format = "normal-version*backup-version*boot-block-version*protocol-version*"
        /// MECS format = "software-version**protocol-version*"
        /// AVX format = "package-version*application-version*bootloader-version*protocol-version*"
        ///
        /// @param sourceNetwork        Network on which the request was received
        /// @param sourceAddress        Address from which the request was received
        /// @param destinationAddress   Address the Request was directed at (must NOT be 'Global')
        /// @param ack                  Acknowledgement message that can be filled out by the function
        ///
        /// @return     Whether or not to send the Acknowledgement ('true' means 'Send ACK/NACK').
        ///
        /// @attribute Handler(Request, HamJet::Protocols::ISO11783Protocol::PGNumber::PGNSoftwareIdentification)
        static bool HandleSoftwareIdentificationRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                         HamJet::Protocols::ISO11783Protocol::Address destinationAddress,
                                                         HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// Handle a request for PGN List from the External Controller (XCP-Side).
        /// If successful, this will result in TWO responses - one for Rx and one for Tx.
        ///
        /// @param sourceNetwork        Network on which the request was received
        /// @param sourceAddress        Address from which the request was received
        /// @param destinationAddress   Address the Request was directed at (must NOT be 'Global')
        /// @param ack                  Acknowledgement message that can be filled out by the function
        ///
        /// @return     Whether or not to send the Acknowledgement ('true' means 'Send ACK/NACK').
        ///
        /// @attribute Handler(Request, HamJet::Protocols::NMEA2000Protocol::PGNumber::PGNPGNList)
        static bool HandlePGNListRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                          HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                          HamJet::Protocols::ISO11783Protocol::Address destinationAddress,
                                          HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );


        /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNLabel)
        static void HandleMessage( const HamJet::Protocols::HJProtocol::Label& message,
                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress );
        /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNPackageVersionExtended)
        static void HandleMessage( const HamJet::Protocols::HJProtocol::PackageVersionExtended& message,
                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress );
        /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNApplicationVersionExtended)
        static void HandleMessage( const HamJet::Protocols::HJProtocol::ApplicationVersionExtended& message,
                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress );
        /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNBootloaderVersionExtended)
        static void HandleMessage( const HamJet::Protocols::HJProtocol::BootloaderVersionExtended& message,
                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(GroupFunctionError, Function)
        static void HandleGroupFunctionError( HamJet::Comms::NMEA2000::GroupFunction* pfunction );

    private:
        // Private constructor as this is a static class
        XCPComponentManager() = delete;
        ~XCPComponentManager() = default;

        static constexpr bool _Trace = true;

        static constexpr const char* _Make = "HAMJT";
        static constexpr const char* _ModelPrefix = "AVX ";

        static constexpr uint32_t _MaxComponentIdentificationSize = HamJet::Data::Utilities::String::Length( _Make ) +
                                                                    HamJet::Data::Utilities::String::Length( _ModelPrefix ) +
                                                                    HamJet::Data::Utilities::String::Length( "XCIU" ) +
                                                                    HamJet::Characteristics::Identity::LabelLength +
                                                                    HamJet::Data::Utilities::String::Length( "****" ) + 1;

        static constexpr uint32_t _MaxSoftwareIdentificationSize = (HamJet::Characteristics::Identity::Version::MaxStringLength * 2) +
                                                                    HamJet::Characteristics::Identity::PackageVersion::MaxStringLength +
                                                                    HamJet::Data::Utilities::String::Length( "1.234" ) +
                                                                    HamJet::Data::Utilities::String::Length( "****" ) + 1;
        // We always send *4* fields( although some might be empty ) => "package-version*application-version*bootloader-version*protocol-version*"
        static constexpr uint8_t _SoftwareIDFieldCount = 4;

        static const HamJet::Types::NMEA2000Types::PGN::BaseT* _ptxListToSend;
        // Yes, this is WAYYYY bigger than it needs to be. But what the hey...
        static uint32_t _ntxListToSend;
        static HamJet::Protocols::ISO11783Protocol::Address _txListDestination;
        static HamJet::Protocols::ISO11783Protocol::Address _txListSource;

        static bool SendResponse( HamJet::Protocols::BaseProtocol::IParameterGroup& response,
                                  HamJet::Protocols::ISO11783Protocol::Address from, HamJet::Protocols::ISO11783Protocol::Address to );

        static uint32_t IndexOfNextIdentificationToFetch();

        class AVXComponentIdentificationCache
        {
        public:
            explicit AVXComponentIdentificationCache( const HamJet::Models::SystemModels::AVX3::ISystemFunction& avxFunction,
                                          HamJet::Types::HJTypes::NodeNumber::BaseT targetNode,
                                          HamJet::Types::HJTypes::NodeNumber::BaseT alternateNode = HamJet::Types::HJTypes::NodeNumber::Invalid ) :
                _avxFunction( avxFunction ),
                _targetNode( targetNode ),
                _alternateNode( alternateNode ),
                _serialNumberLabel{ '\0' },
                _packageVersion{ '\0' },
                _appVersion{ '\0' },
                _bootloaderVersion{ '\0' }
            { }

            const char* Model() const;
            const char* SerialNumber() const { return _serialNumberLabel; }
            const char* PackageVersion() const { return _packageVersion; }
            const char* ApplicationVersion() const { return _appVersion; }
            const char* BootloaderVersion() const { return _bootloaderVersion; }

            void SetFrom( const HamJet::Protocols::HJProtocol::Label& message );
            void SetFrom( const HamJet::Protocols::HJProtocol::PackageVersionExtended& message );
            void SetFrom( const HamJet::Protocols::HJProtocol::ApplicationVersionExtended& message );
            void SetFrom( const HamJet::Protocols::HJProtocol::BootloaderVersionExtended& message );

            bool HasEverything() const;
            bool GetNextData( HamJet::Comms::NMEA2000::Requestor& infoRequestor ) const;

        private:
            const HamJet::Models::SystemModels::AVX3::ISystemFunction& _avxFunction;
            const HamJet::Types::HJTypes::NodeNumber _targetNode;
            const HamJet::Types::HJTypes::NodeNumber _alternateNode;

            char _serialNumberLabel[HamJet::Characteristics::Identity::LabelLength + 1];
            char _packageVersion[HamJet::Characteristics::Identity::PackageVersion::MaxStringLength + 1];
            char _appVersion[HamJet::Characteristics::Identity::Version::MaxStringLength + 1];
            char _bootloaderVersion[HamJet::Characteristics::Identity::Version::MaxStringLength + 1];
        };

        template<uint32_t Capacity>
        using IdentificationCacheVector = HamJet::RTE::Collections::ReferenceVector<AVXComponentIdentificationCache, Capacity>;

        using StationIdentificationCacheVector =
                                        IdentificationCacheVector<HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumControlStations>;
        using WaterjetIdentificationCacheVector =
                                        IdentificationCacheVector<HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines>;
        using EngineIdentificationCacheVector =
                                        IdentificationCacheVector<HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines>;

        // Add up what we need for tracking Stations, Waterjets, and Engines.
        // THIS XCIU is provided by the local Identity...
        static constexpr uint_fast8_t _MaxIdentificationCaches = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumControlStations +
                                                    ( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines * 2 );
        static constexpr uint32_t _RequiredIdentificationCacheHeapSize = sizeof( AVXComponentIdentificationCache ) * _MaxIdentificationCaches;
        static uint8_t _heapMemory[_RequiredIdentificationCacheHeapSize];
        static HamJet::RTE::Memory::Heap _identificationCacheHeap;

        static StationIdentificationCacheVector _stations;
        static WaterjetIdentificationCacheVector _waterjets;
        static EngineIdentificationCacheVector _engines;
        static IdentificationCacheVector<_MaxIdentificationCaches> _allIdentificationCaches;

        static uint32_t _identificationToFetchIndex;
        static HamJet::Comms::NMEA2000::Requestor _identificationRequestor;

    };
}
// namespace AVX3