/// A set of Overrides, representing the ShoreChargingInterfaceOverrides Parameter Pairs as a set of optional values.
/// Split out from any one Charge Controller Manager as this can be common, and it's a bit bulky to be left inline.
///

#pragma once

#include <optional>
#include "AVX3Protocol/Protocol.h"


namespace AVX3
{
    struct ShoreChargingInterfaceOverrides
    {
        ShoreChargingInterfaceOverrides() = default;

        explicit ShoreChargingInterfaceOverrides( const HamJet::Protocols::AVX3Protocol::ShoreChargingInterfaceOverridesParameterPairs& fields ) :
            LockPermission( ToOptional( fields.LockPermission ) ),
            UnlockPermission( ToOptional( fields.UnlockPermission ) ),
            ChargePermission( ToOptional( fields.ChargePermission ) ),
            RenegotiateSignal( ToOptional( fields.RenegotiateSignal ) ),
            InletLEDTestPattern( ToOptional( fields.InletLEDTestPattern ) ),
            PauseRestartAbortSignal( ToOptional( fields.PauseRestartAbortSignal ) ),
            VoltageLimit( ToOptional( fields.VoltageLimit ) ),
            CurrentLimit( ToOptional( fields.CurrentLimit ) ),
            PowerLimit( ToOptional( fields.PowerLimit ) ),
            VoltageTarget( ToOptional( fields.VoltageTarget ) ),
            CurrentTarget( ToOptional( fields.CurrentTarget ) ),
            EmergencyStop( ToOptional( fields.EmergencyStop ) ),
            DisableInsulationMonitoring( ToOptional( fields.DisableInsulationMonitoring ) )
        {
        }

        /// A constructor cannot have its address taken, which is required for a DeferredActionTimer.
        /// So the next best thing:
        ///
        void Clear() { *this = {}; }

        std::optional<bool> LockPermission;
        std::optional<bool> UnlockPermission;
        std::optional<bool> ChargePermission;
        std::optional<bool> RenegotiateSignal;
        std::optional<uint8_t> InletLEDTestPattern;
        std::optional<HamJet::Types::HJTypes::Discrete> PauseRestartAbortSignal;
        std::optional<HamJet::Types::HJTypes::VoltageVeryHigh> VoltageLimit;
        std::optional<HamJet::Types::HJTypes::CurrentBipolarUltraHigh> CurrentLimit;
        std::optional<HamJet::Types::HJTypes::PowerUltraHigh> PowerLimit;
        std::optional<HamJet::Types::HJTypes::VoltageVeryHigh> VoltageTarget;
        std::optional<HamJet::Types::HJTypes::CurrentBipolarUltraHigh> CurrentTarget;
        std::optional<bool> EmergencyStop;
        std::optional<bool> DisableInsulationMonitoring;

    private:
        // A little helper to convert a ParameterPairs Field (which may or may not be relevant) into a std::optional.
        template<typename FieldT>
        static auto ToOptional( const FieldT& field ) -> std::optional<decltype( field.GetValue() )>
        {
            if ( field.IsRelevant() )
            {
                return field.GetValue();
            }
            else
            {
                return std::nullopt;
            }
        }
    };
}
