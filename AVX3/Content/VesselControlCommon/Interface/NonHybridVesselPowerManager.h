/// The Non-Hybrid implementation of a Vessel Power Manager.
///
/// A Non-Hybrid Vessel has a single Power Mode: The one it's designed with.
/// A Vessel Power Manager of this type doesn't do anything at all in response to outside events.
/// It has no mutable state at all, everything except the fixed power mode is hard-coded.
/// The reason the Power Mode isn't fixed is so that this implementation can be re-used for Diesel Only and Electric Only Vessels.
///

#pragma once

#include "VesselPowerManager.h"

namespace AVX3
{
    class NonHybridVesselPowerManager : public VesselPowerManager
    {
    public:
        explicit NonHybridVesselPowerManager( HamJet::Types::AVX3Types::VesselPowerMode powerMode ) : _PowerMode( powerMode ) {}

        // This Vessel Power Manager doesn't do anything at all in response to outside events:
        void UpdateESS( HamJet::Types::HJTypes::EnergyStorageSystemStatus status, HamJet::Types::HJTypes::BatteryChargeLevel batteryLevel ) override {}
        void Tick() override {}
        void HandleButtonInputs( const HamJet::Models::SystemModels::AVX3::OperatorHMI& operatorHMI,
                                         InputSource inputSource ) override {}
        void SynchroniseToPeer( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController ) override {}

        // It is never in Automatic, always in the fixed PowerMode given on construction, never has any available inputs, and always applies gain:
        bool InAutomatic() const override { return false; }
        HamJet::Types::AVX3Types::VesselPowerMode PowerMode() const override { return _PowerMode; }
        uint8_t PowerModeSequence() const override { return 0; }
        PowerModeInputAvailability InputsAvailableToOperator() const override { return {}; }
        bool ConserveEnergyInThreeAxisControl() const override { return false; }

    private:
        const HamJet::Types::AVX3Types::VesselPowerMode _PowerMode;
    };
}
