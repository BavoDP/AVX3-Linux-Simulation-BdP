/// A class to manage the Requesting of Unit Replacement Status from the VCU's
/// UnitReplacementReporter and providing that information to the GUI.
///

#pragma once

#include "stdint.h"
#include "NMEA2000Comms/Requestor.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"
#include "UnitReplacementDescription.h"
#include "HamRTime/Utilities/ExpiringCache.h"

namespace AVX3
{
    class UnitReplacementStatusManager
    {
    public:
        enum class RequestType
        {
            None,
            UnitReplacementStatus,
            MissingUnits,
            UnexpectedUnits,
            MovedUnits,
            Confirmations,
            CumulativeRegistrationUpdateData,
        };

        static constexpr uint32_t MaximumMissingUnitCount =
            HamJet::Protocols::AVX3Protocol::MissingUnitList::UnitGUIDCapacity;
        static constexpr uint32_t MaximumUnexpectedUnitCount =
            HamJet::Protocols::AVX3Protocol::UnexpectedUnitList::UnitGUIDCapacity;
        static constexpr uint32_t MaximumMovedUnitCount =
            HamJet::Protocols::AVX3Protocol::MovedUnitList::UnitGUIDCapacity;
        static constexpr uint32_t MaximumAvailableConfirmationCount =
            HamJet::Protocols::AVX3Protocol::UnitReplacementConfirmationList::BoundUnitGUIDCapacity;
        // Worth nothing here that AddedUnitGUIDsCapacity and RemovedUnitGUIDsCapacity must be the same value so we can just pick one
        static constexpr uint32_t MaximumAvailableCRUDCount =
            HamJet::Protocols::AVX3Protocol::CumulativeRegistrationUpdateData::AddedUnitGUIDsCapacity;

        static uint32_t MissingUnitCount();

        static uint32_t UnexpectedUnitCount();

        static uint32_t MovedUnitCount();

        static uint32_t AvailableConfirmationCount();

        static const UnitReplacementDescription& MissingUnitDescription( uint32_t index );

        static const UnitReplacementDescription& UnexpectedUnitDescription( uint32_t index );

        static const UnitReplacementDescription& MovedUnitDescription( uint32_t index );

        static const UnitReplacementDescription& ConfirmationDescription( uint32_t index );

        static const UnitReplacementDescription& AddedUnitDescription( uint32_t index );

        static const UnitReplacementDescription& RemovedUnitDescription( uint32_t index );

        struct ConfirmationData
        {
        public:
            ConfirmationData() = default;
            ConfirmationData( bool isValid,
                              HamJet::Types::HJTypes::GUID28 boundUnitGUID,
                              HamJet::Types::HJTypes::GUID28 replacementUnitGUID,
                              bool isSwap ) :
                IsValid( isValid ),
                BoundUnitGUID( boundUnitGUID ),
                ReplacementUnitGUID( replacementUnitGUID ),
                IsSwap( isSwap )
            { }
            bool IsValid = false;
            HamJet::Types::HJTypes::GUID28 BoundUnitGUID = HamJet::Types::HJTypes::GUID28::None;
            HamJet::Types::HJTypes::GUID28 ReplacementUnitGUID = HamJet::Types::HJTypes::GUID28::None;
            bool IsSwap = false;
            // PENDING: Expose Unit Type (and potentially other metadata) to configure the Replacement/Swap Confirmation HMI
        };

        static ConfirmationData Confirmation( uint32_t index );


        struct CumulativeRegistrationUpdateDataPair
        {
        public:
            CumulativeRegistrationUpdateDataPair() = default;
            CumulativeRegistrationUpdateDataPair( HamJet::Types::HJTypes::GUID28 removedUnitGUID,
                                                  HamJet::Types::HJTypes::GUID28 addedUnitGUID ) :
                RemovedUnitGUID( removedUnitGUID ),
                AddedUnitGUID( addedUnitGUID )
            { }

            HamJet::Types::HJTypes::GUID28 RemovedUnitGUID  = HamJet::Types::HJTypes::GUID28::None;
            HamJet::Types::HJTypes::GUID28 AddedUnitGUID = HamJet::Types::HJTypes::GUID28::None;
        };

        static CumulativeRegistrationUpdateDataPair CRUD( uint32_t index );

        static RequestType CurrentRequest() { return _currentRequest; }

        static bool HasCRUD();


        /// Start requesting the given Request Type.
        /// Use None to stop requesting.
        ///
        static void SetRequest( RequestType request );

        /// 5 second update rate to keep a reasonable response time without
        /// stressing out the system too much.
        ///
        /// @attribute Handler(CommandTick, 5000)
        ///
        static void Tick();

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNUnitReplacementStatus)
        ///
        static void HandleUnitReplacementStatusMessage( const HamJet::Protocols::AVX3Protocol::UnitReplacementStatus& message,
                                                      HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                      HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNMissingUnitList)
        ///
        static void HandleMissingUnitListMessage( const HamJet::Protocols::AVX3Protocol::MissingUnitList& message,
                                                  HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                  HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNUnexpectedUnitList)
        ///
        static void HandleUnexpectedUnitListMessage( const HamJet::Protocols::AVX3Protocol::UnexpectedUnitList& message,
                                                     HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                     HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNMovedUnitList)
        ///
        static void HandleMovedUnitListMessage( const HamJet::Protocols::AVX3Protocol::MovedUnitList& message,
                                                  HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                  HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNUnitReplacementConfirmationList)
        ///
        static void HandleUnitReplacementConfirmationListMessage( const HamJet::Protocols::AVX3Protocol::UnitReplacementConfirmationList& message,
                                                                  HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                  HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNCumulativeRegistrationUpdateData)
        ///
        static void HandleCumulativeRegistrationUpdateDataMessage( const HamJet::Protocols::AVX3Protocol::CumulativeRegistrationUpdateData& message,
                                                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

    private:
        UnitReplacementStatusManager() = delete;

        static const bool _Trace = false;

        static void Request( bool first );

        static void RequestFromLeaderNode( HamJet::Protocols::AVX3Protocol::PGNumber pgn );

        // Only run one Request at a time.
        // This is driven by user action, so if the screen is changed we can just cancel the outstanding request.
        static HamJet::Comms::NMEA2000::Requestor _requestor;
        static RequestType _currentRequest;

        // The first time the age is advanced is the first tick after having received a response.
        // Expiring on the 3rd tick means at least 10s (if the response comes just before a tick),
        // and at most 15s (if the response comes just after a tick) after the last response we'll expire the cache.
        // This is pretty generous as the Requestor will automatically be retrying for us, even in-between ticks.
        static constexpr uint8_t _TicksUntilExpiry = 3;
        // For convenience:
        template<typename T>
        using ParameterGroupCache = HamJet::RTE::Utilities::ExpiringCache<T, _TicksUntilExpiry>;

        using UnitReplacementStatusCache = ParameterGroupCache<HamJet::Protocols::AVX3Protocol::UnitReplacementStatus>;
        using MissingUnitsCache = ParameterGroupCache<HamJet::Protocols::AVX3Protocol::MissingUnitList>;
        using UnexpectedUnitsCache = ParameterGroupCache<HamJet::Protocols::AVX3Protocol::UnexpectedUnitList>;
        using MovedUnitsCache = ParameterGroupCache<HamJet::Protocols::AVX3Protocol::MovedUnitList>;
        using AvailableConfirmationsCache = ParameterGroupCache<HamJet::Protocols::AVX3Protocol::UnitReplacementConfirmationList>;
        using CRUDCache = ParameterGroupCache<HamJet::Protocols::AVX3Protocol::CumulativeRegistrationUpdateData>;

        static UnitReplacementStatusCache _unitReplacementStatus;
        static MissingUnitsCache _missingUnits;
        static UnexpectedUnitsCache _unexpectedUnits;
        static MovedUnitsCache _movedUnits;
        static AvailableConfirmationsCache _availableConfirmations;
        static CRUDCache _crud;

        // We rely on the value in the description's buffer being copied out before it is reconfigured
        static UnitReplacementDescription _description;
    };
}
