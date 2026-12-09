/// A basic model of the In-Tech CCL
/// Really just a received message cache with assigned Addresses.
/// If we want to hook these up to Diagnostics then we can make these IModelItems instead.
///

#pragma once

#include "InTechCCLTypes/Types.h"
#include "InTechCCLProtocol/Protocol.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "HamRTime/Utilities/ExpiringCache.h"
#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include <optional>

namespace HamJet::Models::System::InTech
{
    /// Expecting to be Ticked every 100ms
    static constexpr uint32_t ExpectedTickRate = 100;

    struct ChargeController
    {
        ChargeController() = default;

        /// CCLs are given a fixed address with their commissioning tool.
        /// Depending on the Software version and configuration, they may not populate the CRC in the SafePlugStates Parameter Group.
        explicit ChargeController( HamJet::Protocols::ISO11783Protocol::Address address,
                                   bool checkCRCOnSafePlugStates,
                                   std::optional<uint64_t> electricVesselCommunicationControllerID );

        // Copyable, copies everything (required for usage with FixedSizeVector, however this will be reasonably expensive if not elided).
        ChargeController& operator=( const ChargeController& other ) = default;
        ChargeController( const ChargeController& other ) = default;

        HamJet::Protocols::ISO11783Protocol::Address Address() const { return _address; }

        bool CheckCRCOnSafePlugStates() const { return _checkCRCOnSafePlugStates; }
        std::optional<uint64_t> ElectricVesselCommunicationControllerID() const { return _electricVesselCommunicationControllerID; }

        // PENDING: Q19: What does AVX need to do with all the information from the CCL?
        // Can we group into categories: Graphing for commissioning/troubleshooting, logging, Engineer HMI, Standard HMI, Glass bridge HMI,
        // informing Danfoss, internal decision making?
        // Most messages are sent at 100ms, except for the SafePlugStates which is every 20ms(!)
        static constexpr uint32_t ExpectedMessageRate = 100;
        static constexpr uint8_t TicksUntilExpiry = ( ExpectedMessageRate * 3 ) / ExpectedTickRate;

        // For convenience:
        template<typename T>
        using ParameterGroupCache = HamJet::RTE::Utilities::ExpiringCache<T, TicksUntilExpiry>;
        ParameterGroupCache<HamJet::Protocols::InTechCCLProtocol::CCL_ChargingState> ChargingState;
        ParameterGroupCache<HamJet::Protocols::InTechCCLProtocol::CCL_EVSEChargingValues_1> EVSEChargingValues1;
        ParameterGroupCache<HamJet::Protocols::InTechCCLProtocol::CCL_EVSEChargingValues_2> EVSEChargingValues2;
        ParameterGroupCache<HamJet::Protocols::InTechCCLProtocol::CCL_SafePlugStates> SafePlugStates;
        ParameterGroupCache<HamJet::Protocols::InTechCCLProtocol::CCL_Temperature> Temperature;
        ParameterGroupCache<HamJet::Protocols::InTechCCLProtocol::CCL_Shutdown> Shutdown;

        /// Tick all Caches
        ///
        void Tick();

        /// Source inspection:
        bool NoComms() const;

        bool InSafeState() const;

        bool InSafeStateWithNoRecognisedError() const;

        bool PlugFault() const;

        bool LockFault() const;

        bool EVSEFault() const;

    private:
        HamJet::Protocols::ISO11783Protocol::Address _address;
        bool _checkCRCOnSafePlugStates;
        std::optional<uint64_t> _electricVesselCommunicationControllerID;
    };

    // This may be premature as we only need 1 for the first cut, but we are very likely at some point to need multiple.
    // So rather than doing a refactor from 1->N later, support 2 up-front to de-risk the design and implementation.
    constexpr uint32_t MaximumChargeControllerCount = 2;
    using ChargeControllerVector = HamJet::RTE::Collections::FixedSizeVector<ChargeController, MaximumChargeControllerCount>;

    class SystemModel
    {
    public:
        SystemModel() = default;

        bool AddChargeController( HamJet::Protocols::ISO11783Protocol::Address address, bool checkCRCOnSafePlugStates, std::optional<uint64_t> electricVesselCommunicationControllerID );

        ChargeController* FindChargeController( HamJet::Protocols::ISO11783Protocol::Address address );

        void Tick();

        /// Pause the Tick for a short grace period to allow the CCL some time to wake up.
        ///
        void HandleCCLResetStarted();

        const ChargeControllerVector& ChargeControllers() const { return _chargeControllers; }

    private:
        // On resetting the CCL, we need to allow it a short period of time to wake up, otherwise we will get spurious Alarms.
        // During this time, we fail set so that all Sources remain functional (if they were) at their last value.
        // We don't need to do this on AVX power on: the CCL boots fast enough to be captured by the global Notification delay.
        // This time includes the time for the CCL to go to sleep after seeing us go quiet, and wake up again.
        // We don't stop the timer on seeing traffic from the CCL: we can't be sure that it has actually gone to sleep yet.
        // During this period, data will still be updated if it is received but will not expire.
        static constexpr uint32_t _WakeUpGraceTime = 3000;

        ChargeControllerVector _chargeControllers;
        HamJet::RTE::Timing::ExpiryTimer _wakeUpGraceTimer;
    };
}