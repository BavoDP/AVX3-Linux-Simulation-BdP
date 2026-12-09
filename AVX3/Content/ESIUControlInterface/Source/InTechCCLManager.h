#pragma once

#include "ChargeControllerManager.h"

#include "ResetRequest.h"
#include "ShoreChargingInterfaceOverrides.h"

#include "InTechSystemModel/SystemModel.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HamRTime/Timing/DeferredActionTimer.h"
#include "HamRTime/Utilities/SlewRateLimiter.h"


namespace AVX3
{
    class InTechCCLManager : public ChargeControllerManager
    {
    public:
        explicit InTechCCLManager( HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// @see ChargeControllerManager::HandleNewParametersLoaded
        ///
        void HandleNewParametersLoaded() override;

        /// @see ChargeControllerManager::FastTick
        ///
        void FastTick() override;

        /// @see ChargeControllerManager::SlowTick
        ///
        void SlowTick() override;

        /// @see ChargeControllerManager::InletStatus (aggregated)
        ///
        InletStatusFlags InletStatus() const override;

        /// @see ChargeControllerManager::InletStatus (per-Inlet)
        ///
        InletStatusFlags InletStatus( uint32_t inlet ) const override;

        /// @see ChargeControllerManager::FaultSummary (per-Inlet)
        ///
        FaultSummaryFlags FaultSummary( uint32_t inlet ) const override;

        /// @see ChargeControllerManager::TotalChargePower
        ///
        HamJet::Types::HJTypes::PowerUltraHighBipolar TotalChargePower() const override;

        /// @see ChargeControllerManager::TargetCurrent
        ///
        HamJet::Types::HJTypes::CurrentBipolarUltraHigh TargetCurrent() const override;

        /// @see ChargeControllerManager::ChargeState
        ///
        HamJet::Types::HJTypes::ShoreChargingChargeState ChargeState( uint32_t inlet ) const override;

        /// @see ChargeControllerManager::ChargeQuantities
        ///
        ElectricalQuantities ChargeQuantities( uint32_t inlet ) const override;

        /// @see ChargeControllerManager::TemperatureMeasurements
        ///
        Temperatures TemperatureMeasurements( uint32_t inlet ) const override;

        /// @see ChargeControllerManager::DisconnectorState
        ///
        HamJet::Types::HJTypes::Discrete DisconnectorState( uint32_t inlet ) const override;

        /// @see ChargeControllerManager::PreChargeState
        ///
        HamJet::Types::HJTypes::PreChargingState PreChargeState( uint32_t inlet ) const override;

        /// @see ChargeControllerManager::SetLockAndChargePermission
        ///
        void SetLockAndChargePermission( bool permission ) override;

        /// @see ChargeControllerManager::InletCount
        ///
        uint32_t InletCount() const override;

        /// @see ChargeControllerManager::DisableInsulationMonitoring
        ///
        bool DisableInsulationMonitoring() const override;

        /// @see ChargeControllerManager::LockPermissionIsGranted
        ///
        bool LockPermissionIsGranted() const override;

        /// @see ChargeControllerManager::ChargePermissionIsGranted
        ///
        bool ChargePermissionIsGranted() const override;

        HamJet::Types::HJTypes::VoltageVeryHigh InletVoltageDemand() const override;

        /// Current demanded by EV
        ///
        HamJet::Types::HJTypes::CurrentBipolarUltraHigh ChargeCurrentDemand() const override;

        /// The In-Tech CCL is hard-coded to the NMEA B (External Network 1) plug.
        /// @attribute Handler(ExternalNetwork1Established, Function)
        ///
        static void HandleExternalNetwork1Established( HamJet::Comms::Network::NetworkPortReference networkReference )
        {
            _networkReference = networkReference;
        }

        /// @see ChargeControllerManager::HandleCommand
        ///
        void HandleCommand( const HamJet::Protocols::AVX3Protocol::ShoreChargingInterfaceOverridesParameterPairs& fields,
                            HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack ) override;

        /// @see ChargeControllerManager::HandleResetRequest
        ///
        bool HandleResetRequest( const ResetRequest& request ) override;

        /// @see ChargeControllerManager::ResetIsAvailable
        ///
        bool ResetIsAvailable() const override;

        /// @see ChargeControllerManager::ResetIsRequired
        ///
        bool ResetIsRequired() const override;

        const HamJet::RTE::Diagnostics::LevelDiagnostic& TotalChargePowerDiagnostic() const override;
        const HamJet::RTE::Diagnostics::LevelDiagnostic& InletVoltageDemandDiagnostic() const override;
        const HamJet::RTE::Diagnostics::LevelDiagnostic& ChargeCurrentDemandDiagnostic() const override;

        bool ChargingIsInProgress() const override;

        /// @see ChargeControllerManager::HighVoltageContactorsAreUnderconnected();
        ///
        bool HighVoltageContactorsAreUnderconnected() const override
        {
            return _contactorsAreUnderconnected;
        }

        /// @see ChargeControllerManager::EVSEIsActive
        ///
        bool EVSEIsActive() const override;

    private:

        // PENDING - Should be a parameter, and maybe should have an override
        // Note: User Facing SOC
        const HamJet::Types::HJTypes::PercentageUnipolar _StopChargingSOC =
            HamJet::Types::HJTypes::PercentageUnipolar::FromConstant( 100 );

        static constexpr uint32_t MessageSlotPeriod = 1000;
        // Designed to be called, and messageSlot incremented by 1, every ExpectedTickRate.
        // Assumes messageSlot wraps back to 0 at MessageSlotPeriod ms.
        void SendMessagesForSlot( uint_fast8_t messageSlot );
        // Mandatory minimum communication set:
        void SendSafeSignals();
        void SendChargingPermission();
        void SendChargingValues();
        void SendLEDControl( const HamJet::Models::System::InTech::ChargeController& chargeController );
        void SendLimitSettings();
        void SendEVCCIDIfFitted(  const HamJet::Models::System::InTech::ChargeController& chargeController );
        // PENDING: Extra messages:
        // VCU_StateOfCharge
        // PENDING: Q15: What are the consequences of sending/not sending State Of Charge?

        /// Write access to the CCL is guarded by the Ethernet Mux. This is the same strategy that the EHDU interface uses for sharing
        /// an Address with multiple ESIUs, with the redundancy being opaque to the listener. However as this bus does not use
        /// Address Claim, we do not need to deal with claiming and releasing Addresses.
        /// We simply do not send when we don't have the Mux.
        ///
        /// PENDING: This assumes a 1:1 relationship between ECSs and CCL buses. If we are to have multiple CCL buses,
        /// for multiple inlets (more than 2, which is the max a CCL bus can currently support) connecting to the same ECS,
        /// then we will need to change the way this checking works to be compatible with that architecture.
        ///
        /// PENDING: This will have no effect on non-Ethernet-based systems with Shore Charging, if we do offer this feature via an XCP
        /// integration, we will need another solution or forego CCL interface redundancy.
        ///
        bool SendIfWeHaveTheMux( HamJet::Protocols::BaseProtocol::IParameterGroup& message );

        // Send directly to a specific CCL, used to handle the case where multiple CCLs are on the same bus.
        bool SendIfWeHaveTheMux( HamJet::Protocols::BaseProtocol::IParameterGroup& message,
                                 HamJet::Protocols::ISO11783Protocol::Address destinationAddress );

        void UpdateInletStatus();
        void UpdateDiagnostics();
        void UpdateVoltageTarget();
        void UpdateCurrentLimit();
        void DetectUnderconnectedContactors();

        HamJet::Types::HJTypes::ShoreChargingChargeState ChargeStateFromChargeController(
            const HamJet::Models::System::InTech::ChargeController& chargeController ) const;
        bool AnyChargeControllerIsRequestingShutdown() const;
        bool HasLockAndChargePermission() const;

        void StopCharging();

        // Set to 10s, which is longer than the other similar Electrical System related command handlers.
        // The consequence of an override expiring because FST goes out to lunch for a few seconds is likely to be worse than continuing
        // to apply an override for a few seconds longer - especially since if FST shuts down completely then the node will leave Overriden
        // and clear the overrides in 3 (FST does seem to keep the system in Override reliably).
        static constexpr uint32_t _OverrideExpiryTime = 10'000;
        static inline HamJet::Comms::Network::NetworkPortReference _networkReference{ HamJet::Comms::Network::NoNetwork };
        static HamJet::RTE::Diagnostics::LevelDiagnostic _totalChargePowerDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _inletVoltageDemandDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _chargeCurrentDemandDiagnostic;

        // This depends on the External Port being configured for no Address Claim (we are free to send from whatever address we like,
        // without the Network Service second-guessing us).
        HamJet::Protocols::ISO11783Protocol::Address _sourceAddress;

        enum class State
        {
            AwaitingPermission,
            PermissionToCharge,
            ChargingCompleted,
            ChargingStopped,
            RestartCharging
        };
        State _state;
        // This is only the last permission we received externally, via SetLockAndChargePermission.
        // It is only used to track rising edges, and shouldn't be used to determine whether we should act as if we have permission.
        // HasLockAndChargePermission should be used for that, to ignore overrides,
        // or one/both of LockPermissionIsGranted/ChargePermissionIsGranted should be used to honour overrides.
        // Just because this is set, doesn't mean we haven't stopped charging ourselves.
        bool _lastPermission;

        // Aggregated status from all the inlets that we manage
        InletStatusFlags _inletStatus;

        ShoreChargingInterfaceOverrides _overrides;
        HamJet::RTE::Timing::DeferredActionTimer _overridesTimer;
        HamJet::RTE::Patterns::Functor<ShoreChargingInterfaceOverrides, void> _clearOverrides;

        // PENDING: Parameterise?
        // To reset the CCL (get it out of SafeState) we must go quiet on the CAN bus for a period of time.
        // The CCL will then go to sleep after a timeout, assuming no other wakeup source or interlock is present.
        // This means we can only reset all CCLs on a bus, all together.
        // Whether multiple CCLs on a CAN bus will keep each other awake is something else and better left for another day...
        // This also means we must configure the `VCU_CAN` Wakeup Source, and any other configured source will potentially interfere
        // with our resets. IVTs on VCU_CAN will also likely interfere, so this is quite a delicate solution.
        //
        // The time that the CCL requires is parameterisable on their end, so we can probably get away without a Parameter.
        // A different Charge Controller, or improved CCL software, may provision a better reset mechanism,
        // so there is a little motivation to avoid a Parameter leaking this behaviour outside the node, in addition to just saving work.
        // An alternative approach would be to go quiet until we see the CCL go to sleep, but we would probably still want a sanity check here.
        // When we stop sending LEDControl, the Inlet LED will turn off after 1s, so anything longer than 1s will be increasingly visible
        // to the plug operator outside the vessel.
        // For now, assume a 1s timeout as recommended by chargebyte, plus a little extra.
        static constexpr uint32_t _ResetQuietTime = 1200;
        HamJet::RTE::Timing::ExpiryTimer _resetQuietTimer;

        // PENDING: These are here for now, but maybe it belongs somewhere more generic?
        // This is about controlling charging in general, and is not really CCL specific.
        HamJet::RTE::Utilities::SlewRateLimiter<HamJet::Types::HJTypes::VoltageVeryHigh> _voltageTarget;
        HamJet::RTE::Utilities::SlewRateLimiter<HamJet::Types::HJTypes::CurrentBipolarUltraHigh> _currentLimit;

        // To avoid raising an Error based on a temporary race condition on connection/disconnection,
        // we implement a delay on detecting the Contactors Underconnected state.
        // The reduced Maximum Current associated with this state is still instantaneously applied.
        // Fixed delay: 5 seconds to give the contactors a chance to all close.
        static constexpr uint32_t _ContactorsUnderconnectedMaskTime = 5'000;
        HamJet::RTE::Timing::ExpiryTimer _contactorsUnderconnectedMaskTimer;
        bool _contactorsAreUnderconnected;

        // We provide a grace time after the plug has been inserted before we close the lock. If this is not done then the lock
        // will close immediately on insertion, even if the plug is partially inserted. This can cause locking to fail or in the
        // worst case cause damage to the lock mechanism.
        bool _plugWasConnected;
        HamJet::RTE::Timing::ExpiryTimer _lockPermissionDelayTimer;
    };
}
