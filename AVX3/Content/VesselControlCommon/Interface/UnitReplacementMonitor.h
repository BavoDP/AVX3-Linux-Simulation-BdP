/// Gathers the lists of Not OK Units to determine the overall System-wide Unit Replacement Status.
/// Reports this state when Requested.
///

#pragma once

#include "ISO11783Protocol/Protocol.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "SystemUnitMonitor.h"

namespace AVX3
{
    class UnitReplacementMonitor
    {
    public:

        /// Polls the System Model's Unit Monitors to determine the overall state.
        ///
        /// PENDING: This may be an expensive operation. Keep an eye on it when
        /// adding new functionality and make sure that it's sensibly optimised
        /// when required.
        ///
        /// @attribute Handler(CommandTick, 1000)
        ///
        static void Tick();

        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNUnitReplacementStatus)
        ///
        static bool HandleUnitReplacementStatusRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                        HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNMissingUnitList)
        ///
        static bool HandleMissingUnitListRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                  HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                  HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNUnexpectedUnitList)
        ///
        static bool HandleUnexpectedUnitListRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                     HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                     HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNMovedUnitList)
        ///
        static bool HandleMovedUnitListRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNUnitReplacementConfirmationList)
        ///
        static bool HandleUnitReplacementConfirmationListRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                  HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                                  HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );
    private:

        UnitReplacementMonitor() = delete;

        static void PollSystemUnitMonitor();

        static void CheckForMovedUnits();

        static void FinaliseUnitStatusLists();

        static void FinaliseSwaps();

        static void FinaliseReplacements();

        static void FinaliseStatus();

        static void AddMissingUnitToList( const MissingUnit& missing );

        static void AddUnexpectedUnitToList( const UnexpectedUnit& unexpected );

        static void AddMoveToList( MissingUnit& missing, UnexpectedUnit& unexpected );

        static void AddReplacementToList( const MissingUnit& missing, const UnexpectedUnit& unexpected );

        static void AddSwappedUnitsToList( uint32_t movedUnitIndexA, uint32_t movedUnitIndexB );

        static SystemUnitMonitor _systemUnitMonitor;
        static HamJet::Protocols::AVX3Protocol::UnitReplacementStatus _unitReplacementStatus;
        static HamJet::Protocols::AVX3Protocol::MissingUnitList _missingUnitList;
        static HamJet::Protocols::AVX3Protocol::UnexpectedUnitList _unexpectedUnitList;
        static HamJet::Protocols::AVX3Protocol::MovedUnitList _movedUnitList;
        static HamJet::Protocols::AVX3Protocol::UnitReplacementConfirmationList _confirmationList;
    };
}