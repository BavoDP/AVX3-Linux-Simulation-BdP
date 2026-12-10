/// HJ ECS electric machine interface.
///

#pragma once

#include "ElectricMachineInterface.h"

namespace AVX3
{
class HJECSElectricMachineInterface : public ElectricMachineInterface
{
public:
    explicit HJECSElectricMachineInterface( HamJet::Types::HJTypes::PropulsionLineLocation location ) :
        ElectricMachineInterface( location )
    {
    }

    bool SetElectricMachineOutput( HamJet::Types::HJTypes::ElectricMachineMode& mode,
                                   HamJet::Types::HJTypes::RPMBipolar rpm,
                                   HamJet::Types::HJTypes::PowerUltraHighBipolar power,
                                   HamJet::Types::HJTypes::TorqueBipolar torque ) override;

    void PopulateElectricMachineFeedback( HamJet::Protocols::AVX3Protocol::ElectricMachineFeedback& message ) override;

    bool PropulsionPowerLimitIsActive() const override { return false; }
};
}
