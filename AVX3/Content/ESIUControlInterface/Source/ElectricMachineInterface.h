/// Interface to set the output of an Electric Machine and obtain feedback
///

#pragma once

#include <stdint.h>

#include "HJTypes/Types.h"
#include "AVX3Protocol/Protocol.h"

namespace AVX3
{
    class ElectricMachineInterface
    {
    public:
        ElectricMachineInterface( HamJet::Types::HJTypes::PropulsionLineLocation location ) :
            _location( location ) {}

        virtual ~ElectricMachineInterface() = default;

        /// Determines and applies the appropriate output mode and corresponding reference values( RPM, Power, Torque ) to the electric propulsion line,
        /// based on system readiness and current feedback.
        /// @param mode   Desired electric machine mode. May be modified to Off if conditions are not met
        /// @param rpm    RPM demand
        /// @param power  Power demand
        /// @param torque Torque demand
        ///
        /// @return true if the output was successfully set; false otherwise.

        virtual bool SetElectricMachineOutput( HamJet::Types::HJTypes::ElectricMachineMode& mode,
                                               HamJet::Types::HJTypes::RPMBipolar rpm,
                                               HamJet::Types::HJTypes::PowerUltraHighBipolar power,
                                               HamJet::Types::HJTypes::TorqueBipolar torque ) = 0;

        virtual void PopulateElectricMachineFeedback( HamJet::Protocols::AVX3Protocol::ElectricMachineFeedback& message ) = 0;

        /// Tick the interface
        /// This should be called every 100 ms by the owner of the interface
        ///
        virtual void Tick() {}
        static constexpr uint32_t ExpectedTickRate = 100;

        HamJet::Types::HJTypes::PropulsionLineLocation Location() const { return _location; }
        virtual bool PropulsionPowerLimitIsActive() const = 0;

    protected:
        HamJet::Types::HJTypes::PropulsionLineLocation _location;

    };
}
