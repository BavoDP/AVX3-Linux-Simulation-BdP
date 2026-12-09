/// Monitors the Vessel Controller to determine the Unit Replacement Status of the function provider.
/// Reports this state when Requested.
/// NOTE: Currently supports single CCU replacement ONLY!
///

#pragma once

// Includes
#include "BusStatus.h"

namespace AVX3
{
    class VesselControllerReplacementMonitor
    {
    public:
        /// Enable/Disable the monitor
        ///
        static void SetEnabled( HamJet::Types::HJTypes::Discrete unitReplacementDataIsOK );

        /// Initialise the monitor
        ///
        static void Init();

        /// Handle a new NodeRecord loaded.
        ///
        /// @attribute Handler(NewNodeRecordLoaded, Function )
        ///
        static void HandleNewNodeRecordLoaded();

        /// @attribute Handler(CommandTick, 1000)
        ///
        static void UpdateStatus();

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

        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNUnitReplacementConfirmationList)
        ///
        static bool HandleUnitReplacementConfirmationListRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                  HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                                  HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        static HamJet::Types::HJTypes::GUID28 OurBoundSingleCCULeaderGUID() { return _expectedVesselControllers[0].UnitGUID; }
        static HamJet::Types::HJTypes::Key32 OurBoundSingleCCULeaderKey() { return _ourLeaderKey; }

        /// Returns
        /// Error = Cannot be determined
        /// NotFitted = We are not supposed to store Unit Replacement Data
        /// Off = We have data but it does not match the discovered system
        /// On = We have data and it matches the discovered system
        ///
        static HamJet::Types::HJTypes::Discrete UnitReplacementDataIsOK();

    private:
        /// Private constructor as this is a static class
        VesselControllerReplacementMonitor() = delete;
        ~VesselControllerReplacementMonitor() = default;

        static const BusStatus::GetAddressesFunction _GetVesselControllerAddressesFunction;
        static const BusStatus::FindNodeFunction _FindNodeFunction;

        // Bus status
        static constexpr uint32_t _ExpectedCrossBusUnitTypesCount = 1;
        using ExpectedCrossBusUnitTypes = BusStatus::ExpectedUnitTypeFixedSizeArray<_ExpectedCrossBusUnitTypesCount>;
        static const ExpectedCrossBusUnitTypes _ExpectedCrossBusUnitTypes;

        /// NOTE: Currently supports single CCU replacement ONLY!
        static constexpr uint32_t _MaximumMonitoredVesselControllerCount = 1;
        static BusStatus::ExpectedUnit _expectedVesselControllers[_MaximumMonitoredVesselControllerCount];
        static BusStatus _crossBusStatus;

        static bool _enabled;
        static HamJet::Types::HJTypes::Key32 _ourLeaderKey;

        static HamJet::Protocols::AVX3Protocol::UnitReplacementStatus _unitReplacementStatus;
        static HamJet::Protocols::AVX3Protocol::MissingUnitList _missingUnitList;
        static HamJet::Protocols::AVX3Protocol::UnexpectedUnitList _unexpectedUnitList;
        static HamJet::Protocols::AVX3Protocol::UnitReplacementConfirmationList _confirmationList;
    };

}
