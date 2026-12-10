#pragma once

#include <stdint.h>
#include "HamRTime/Collections/Flags.h"
#include "HamRTime/Collections/Vector.h"
#include "HJTypes/Types.h"
#include "XCTypes/Types.h"
#include "HJDataUtilities/BaseTypes.h"
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"
#include "HamRTime/Collections/Flags.h"
#include "ResetRequest.h"

namespace AVX3
{
    class ChargeControllerManager;
    class InletDiagnostics
    {
    public:
        InletDiagnostics() : _inlet( 0 ), _pmanager( nullptr ) {}
        InletDiagnostics( const ChargeControllerManager& mgr, const uint32_t inletNo ) :
            _inlet( inletNo ),
            _pmanager( &mgr )
        {
            _actualInletVoltageDiagnostic.Update< HamJet::Types::HJTypes::VoltageVeryHigh >( HamJet::Types::HJTypes::VoltageVeryHigh::NotFitted, HamJet::Types::IsInRange );
            _actualChargeCurrentDiagnostic.Update< HamJet::Types::HJTypes::CurrentBipolarUltraHigh >( HamJet::Types::HJTypes::CurrentBipolarUltraHigh::NotFitted, HamJet::Types::IsInRange );
            _temperatureMeasurementHighSideDiagnostic.Update< HamJet::Types::HJTypes::TemperatureBipolar >( HamJet::Types::HJTypes::TemperatureBipolar::NotFitted, HamJet::Types::IsInRange );
            _temperatureMeasurementLowSideDiagnostic.Update< HamJet::Types::HJTypes::TemperatureBipolar >( HamJet::Types::HJTypes::TemperatureBipolar::NotFitted, HamJet::Types::IsInRange );
        }

        HamJet::RTE::Collections::Flags16<HamJet::Types::HJTypes::ShoreChargingInletStatusFlagID> InletStatus() const;
        HamJet::Types::HJTypes::ShoreChargingChargeState ChargeState() const;
        HamJet::Types::HJTypes::Discrete DisconnectorState() const;
        HamJet::Types::HJTypes::PreChargingState PreChargeState() const;
        void UpdateInletDiagnostics();

        // Accessors for the level diagnostics
        const HamJet::RTE::Diagnostics::LevelDiagnostic& ActualInletVoltageDiagnostic() const { return _actualInletVoltageDiagnostic; }
        const HamJet::RTE::Diagnostics::LevelDiagnostic& ActualChargeCurrentDiagnostic() const { return _actualChargeCurrentDiagnostic; }
        const HamJet::RTE::Diagnostics::LevelDiagnostic& TemperatureMeasurementHighSideDiagnostic() const { return _temperatureMeasurementHighSideDiagnostic; }
        const HamJet::RTE::Diagnostics::LevelDiagnostic& TemperatureMeasurementLowSideDiagnostic() const { return _temperatureMeasurementLowSideDiagnostic; }

    private:
        uint32_t _inlet;
        const ChargeControllerManager* _pmanager;
        HamJet::RTE::Diagnostics::LevelDiagnostic _actualInletVoltageDiagnostic;
        HamJet::RTE::Diagnostics::LevelDiagnostic _actualChargeCurrentDiagnostic;
        HamJet::RTE::Diagnostics::LevelDiagnostic _temperatureMeasurementHighSideDiagnostic;
        HamJet::RTE::Diagnostics::LevelDiagnostic _temperatureMeasurementLowSideDiagnostic;
    };

    class ShoreChargingDiagnostics
    {
    public:
        virtual ~ShoreChargingDiagnostics() = default;
        virtual bool LockPermissionIsGranted() const { return false; }
        virtual bool ChargePermissionIsGranted() const { return false; }


        // Accessors for the level diagnostics
        virtual const HamJet::RTE::Diagnostics::LevelDiagnostic& TotalChargePowerDiagnostic() const = 0;
        virtual const HamJet::RTE::Diagnostics::LevelDiagnostic& InletVoltageDemandDiagnostic() const = 0;
        virtual const HamJet::RTE::Diagnostics::LevelDiagnostic& ChargeCurrentDemandDiagnostic() const = 0;
    };

    class DefaultShoreChargingDiagnostics : public ShoreChargingDiagnostics
    {
    public:
        const HamJet::RTE::Diagnostics::LevelDiagnostic& TotalChargePowerDiagnostic() const override { return _emptyChargePowerDiagnostic; }
        const HamJet::RTE::Diagnostics::LevelDiagnostic& InletVoltageDemandDiagnostic() const override { return _emptyInletVoltageDiagnostic; }
        const HamJet::RTE::Diagnostics::LevelDiagnostic& ChargeCurrentDemandDiagnostic() const override { return _emptyChargeCurrentDiagnostic; }
    private:
        HamJet::RTE::Diagnostics::LevelDiagnostic _emptyChargePowerDiagnostic{};
        HamJet::RTE::Diagnostics::LevelDiagnostic _emptyInletVoltageDiagnostic{};
        HamJet::RTE::Diagnostics::LevelDiagnostic _emptyChargeCurrentDiagnostic{};
    };

    static DefaultShoreChargingDiagnostics DefaultShoreChargingDiagnostic;

    class ChargeControllerManager : public ShoreChargingDiagnostics
    {
    public:
        using InletStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::HJTypes::ShoreChargingInletStatusFlagID>;
        using FaultSummaryFlags = HamJet::RTE::Collections::Flags8<HamJet::Types::XCTypes::ShoreChargingFaultsFlagID>;

        // PENDING: Consider moving this definition to SystemConstraints?
        static constexpr uint32_t MaximumInletsPerChargeController = 1;

        /// Handle new parameters loaded
        ///
        virtual void HandleNewParametersLoaded() = 0;

        /// Director must provide a FastTick every 10ms.
        /// This is fast, so Charge Controller implementations shouldn't be doing much work on every FastTick.
        static constexpr uint32_t ExpectedFastTickRate = 10;
        virtual void FastTick() = 0;

        /// The Director must also provide a SlowTick every 100ms,
        /// for tasks with a slower (but still pretty fast) periodic requirement.
        ///
        static constexpr uint32_t ExpectedSlowTickRate = 100;
        virtual void SlowTick() = 0;

        /// Get the Status of the Shore Charging Inlet(s)
        /// If multiple Inlets are fitted, this will be the aggregate (via bit-field union)
        ///
        virtual InletStatusFlags InletStatus() const = 0;

        /// Get the Status of the specified inlet.
        /// If the inlet instance is Not Fitted, the result will be an empty set.
        ///
        virtual InletStatusFlags InletStatus( uint32_t inlet ) const = 0;

        /// Get a Summary of the Faults observed at the specified inlet.
        /// If the inlet instance is Not Fitted, the result will be an empty set.
        ///
        virtual FaultSummaryFlags FaultSummary( uint32_t inlet ) const = 0;

        /// Get the total instantaneous power across all inlets
        ///
        virtual HamJet::Types::HJTypes::PowerUltraHighBipolar TotalChargePower() const = 0;

        /// The Target Current is what is being demanded from the EVSE by the Charge Controller, which may match the ChargeCurrentDemand but may also be independently de-rated.
        /// In the case of multiple inlets, this current is the total amount, summed over each inlet.
        ///
        virtual HamJet::Types::HJTypes::CurrentBipolarUltraHigh TargetCurrent() const = 0;

        /// Voltage Requested from EV
        ///
        virtual HamJet::Types::HJTypes::VoltageVeryHigh InletVoltageDemand() const = 0;

        /// Current Requested from EV
        ///
        virtual HamJet::Types::HJTypes::CurrentBipolarUltraHigh ChargeCurrentDemand() const = 0;


        /// Get the Charging State for the specified inlet
        ///
        virtual HamJet::Types::HJTypes::ShoreChargingChargeState ChargeState( uint32_t inlet ) const = 0;

        struct ElectricalQuantities
        {
            HamJet::Types::HJTypes::VoltageVeryHigh Voltage = HamJet::Types::HJTypes::VoltageVeryHigh::Error;
            HamJet::Types::HJTypes::CurrentBipolarUltraHigh Current = HamJet::Types::HJTypes::CurrentBipolarUltraHigh::Error;
            HamJet::Types::HJTypes::PowerUltraHighBipolar Power = HamJet::Types::HJTypes::PowerUltraHighBipolar::Error;
        };

        /// Get the instantaneous Voltage/Current/Power for the specified inlet
        ///
        virtual ElectricalQuantities ChargeQuantities( uint32_t inlet ) const = 0;

        struct Temperatures
        {
            HamJet::Types::HJTypes::TemperatureBipolar DCInletHighSide = HamJet::Types::HJTypes::TemperatureBipolar::Error;
            HamJet::Types::HJTypes::TemperatureBipolar DCInletLowSide = HamJet::Types::HJTypes::TemperatureBipolar::Error;
        };

        /// Get the measured Temperature at certain points of interest
        ///
        virtual Temperatures TemperatureMeasurements( uint32_t inlet ) const = 0;

        /// Get Pre-Charge state for a specific inlet
        ///
        virtual HamJet::Types::HJTypes::PreChargingState PreChargeState( uint32_t inlet ) const = 0;

        /// Get the state of the High Voltage Disconnecter
        /// The convention here is that Discrete::On = Closed (current flowing), Discrete::Off = Open
        ///
        virtual HamJet::Types::HJTypes::Discrete DisconnectorState( uint32_t inlet ) const = 0;

        /// Set whether it is Ok to lock the inlet and charge
        /// Setting to false while charging indicates that charging should stop as soon as possible
        ///
        virtual void SetLockAndChargePermission( bool lockIsAllowed ) = 0;

        /// Handled only when Overridden
        ///
        virtual void HandleCommand( const HamJet::Protocols::AVX3Protocol::ShoreChargingInterfaceOverridesParameterPairs& fields,
                                    HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack ) = 0;

        /// Resets the requested component/system, with the goal of restoring functionality from a fail-safe state.
        /// If the request is more fine-grained than is supported by the implementation, the implementation will still
        /// attempt to reset that component/system using a broader reset than what was requested.
        /// Will always perform a reset, even if there are no fault flags that require it.
        ///
        virtual bool HandleResetRequest( const ResetRequest& request ) { return false; }

        /// Is a reset operation currently available?
        ///
        virtual bool ResetIsAvailable() const = 0;

        /// Is a reset operation currently required (and available), to clear faults, safe states,
        /// and potentially retry opening a stuck lock?
        ///
        virtual bool ResetIsRequired() const = 0;

        /// How many inlets are fitted?
        ///
        virtual uint32_t InletCount() const = 0;

        /// Whether to Disable Insulation Monitoring. If not Disabled, it should always be enabled by default.
        ///
        virtual bool DisableInsulationMonitoring() const = 0;

        /// Charging is in Progress, on any inlet
        ///
        virtual bool ChargingIsInProgress() const = 0;

        /// Whether the High Voltage Contactors are underconnected.
        /// This means that at least one Contactor has failed to close, but at the same time at least one pair (DC+/DC-) has closed.
        /// In this scenario, charging will be able to proceed, potentially (but not necessarily) limited by a reduced maximum current.
        ///
        virtual bool HighVoltageContactorsAreUnderconnected() const = 0;

        /// An EVSE is "active" when its internal High Voltage Contactor(s) that connect the DC supply to the EV are closed.
        /// These are closed during Pre-Charge and Charging, and open otherwise.
        /// In the case of multiple Inlets, this returns whether any inlet is connected to an active EVSE.
        ///
        virtual bool EVSEIsActive() const = 0;

        void InitInlets( uint32_t inletCount )
        {
            for ( uint32_t i = 0; i < inletCount; i++ )
            {
                InletDiagnostics inlets = InletDiagnostics( *this, i );
                _inletDiagnostics.Add( inlets );
            }

        }

        /// Instance based diagnostic
        const InletDiagnostics* Diagnostics ( HamJet::Types::HJTypes::DiagnosticInstance instance ) const
        {
            if ( !instance.IsInRange() )
            {
                return nullptr;
            }
            return _inletDiagnostics.ItemIfExists( instance );
        }

        void UpdateInletDiagnostics( uint32_t inlet )
        {
            _inletDiagnostics.ItemIfExists( inlet )->UpdateInletDiagnostics();
        }

    private:
        static inline HamJet::RTE::Collections::FixedSizeVector<InletDiagnostics, MaximumInletsPerChargeController> _inletDiagnostics;
    };
}
