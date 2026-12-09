/// The interface that Vessel Power Managers must implement. An instance is owned by, and accessed via, the Vessel Power Director.
///
/// Manages the power mode for the vessel - i.e. whether the propulsion power is
/// coming from diesel and/or electric, and if the diesel is generating electric
/// power.
///

#pragma once

#include "HJTypes/Types.h"
#include "AVX3SystemModel/Layout/Area/OperatorHMI.h"

namespace AVX3
{
    class VesselPowerManager
    {
    public:
        enum class InputSource
        {
            OperatorPositionConsole = 0,
            OperatorPositionDisplay,
            Associated,
            Count,
            Invalid
        };

        struct PowerModeInputAvailability
        {
            bool Automatic = false;
            bool Electric = false;
            bool Boost = false;
            bool Diesel = false;
            bool Generation = false;
            // Series-Only Modes aren't included here as they are always available.

            constexpr bool operator==( const PowerModeInputAvailability& other ) const
            {
                return
                    ( Automatic == other.Automatic ) &&
                    ( Electric == other.Electric ) &&
                    ( Boost == other.Boost ) &&
                    ( Diesel == other.Diesel ) &&
                    ( Generation == other.Generation );
            }

            constexpr bool operator!=( const PowerModeInputAvailability& other ) const
            {
                return !( *this == other );
            }
        };

        /// Inform the Vessel Power Manager of the updated status of the Energy Storage System.
        /// This can be used to condition availability or force Power Mode changes based on things like State Of Charge.
        ///
        virtual void UpdateESS( HamJet::Types::HJTypes::EnergyStorageSystemStatus status, HamJet::Types::HJTypes::BatteryChargeLevel batteryLevel ) = 0;

        /// Tick the Vessel Power Manager to handle any time-dependent behaviour.
        /// Expected to be ticked regularly at a "fast enough" rate, but there is no defined tick rate that any implementations depend on.
        ///
        virtual void Tick() = 0;

        /// Handle any button inputs from the OperatorHMI. The InputSource is provided, so that multiple concurrent inputs can be handled.
        ///
        virtual void HandleButtonInputs( const HamJet::Models::SystemModels::AVX3::OperatorHMI& operatorHMI,
                                         InputSource inputSource ) = 0;

        /// The Vessel Power Manager is a dual-redundant, distributed System Function, so the Standby Peer must synchronise with the Leader.
        ///
        virtual void SynchroniseToPeer( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController ) = 0;

        /// Returns whether the Power Mode a result of an Automatic selection (Parallel Hybrid only)
        ///
        virtual bool InAutomatic() const = 0;

        /// Returns the currently selected Power Mode
        ///
        virtual HamJet::Types::AVX3Types::VesselPowerMode PowerMode() const = 0;

        /// Returns a sequence number for the Power Mode. This can be used to signal a re-assertion of the same Power Mode.
        ///
        virtual uint8_t PowerModeSequence() const = 0;

        /// Returns a structure containing the availability of each Power Mode Input, to the Operator.
        /// An Input may occasionally be available internally, but not to the Operator.
        /// Button presses where the Mode is not available to the Operator will be ignored.
        ///
        virtual PowerModeInputAvailability InputsAvailableToOperator() const = 0;

        /// Returns whether to conserve energy by not increasing the Idle RPM based on Gain when in Three Axis Control.
        /// This is only the case when in Parallel Hybrid Electric, to save power, as there is otherwise no way to have Mode-dependent Gain.
        /// Other vessel types have no need for this, and can use Gain as originally designed.
        ///
        virtual bool ConserveEnergyInThreeAxisControl() const = 0;

        /// Returns whether Battery Discharge is Allowed.
        /// This is only relevant for a Series Hybrid, so a default implementation of Not Fitted is provided.
        /// It will usually be Discrete::On for most Vessel Power Modes.
        /// Charging cannot be disallowed by AVX: The Electrical System must always be able to charge the batteries (except
        /// when the batteries are disconnected) to properly balance any power surplus.
        ///
        virtual HamJet::Types::HJTypes::Discrete BatteryDischargeIsAllowed() const
        {
            return HamJet::Types::HJTypes::Discrete::NotFitted;
        }

        /// Returns the Genset Contribution Demand corresponding to the selected Vessel Power Mode.
        /// This is only relevant for a Series Hybrid, so a default implementation of Not Fitted is provided.
        ///
        virtual HamJet::Types::AVX3Types::GensetContributionStrategy GensetContributionDemand() const
        {
            return HamJet::Types::AVX3Types::GensetContributionStrategy::NotFitted;
        }
    };
}
