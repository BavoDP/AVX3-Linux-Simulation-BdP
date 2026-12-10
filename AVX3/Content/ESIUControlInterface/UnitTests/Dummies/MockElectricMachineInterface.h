/// A mock Electric Machine Interface for unit tests
///

#pragma once

#include <stdint.h>

#include "HJTypes/Types.h"

#include "OperatingConditionSTM.h"

#include "ElectricMachineInterface.h"

namespace AVX3
{
class MockElectricMachineInterface : public ElectricMachineInterface
{
public:
    explicit MockElectricMachineInterface( HamJet::Types::HJTypes::PropulsionLineLocation location ) :
        ElectricMachineInterface( location ) { }
    ~MockElectricMachineInterface() override = default;

    void Tick() override {}

    bool SetElectricMachineOutput( HamJet::Types::HJTypes::ElectricMachineMode& mode,
                                   HamJet::Types::HJTypes::RPMBipolar rpm,
                                   HamJet::Types::HJTypes::PowerUltraHighBipolar power,
                                   HamJet::Types::HJTypes::TorqueBipolar torque ) override;

    void PopulateElectricMachineFeedback( HamJet::Protocols::AVX3Protocol::ElectricMachineFeedback& message ) override;

    bool PropulsionPowerLimitIsActive() const override { return SetPropulsionPowerLimitIsActive; }

    // The feedback that will be set by PopulateElectricMachineFeedback
    // Set this to whatever you want the UUT to see
    HamJet::Protocols::AVX3Protocol::ElectricMachineFeedback Feedback{};

    // The value that will be returned by SetElectricMachineOutput
    // Set this to whatever you want the UUT to see
    bool SetOutputResult = true;

    // The values from the last call to SetElectricMachineOutput
    HamJet::Protocols::AVX3Protocol::ElectricMachineOutput LastOutput{};

    bool SetPropulsionPowerLimitIsActive = false;


};

}
