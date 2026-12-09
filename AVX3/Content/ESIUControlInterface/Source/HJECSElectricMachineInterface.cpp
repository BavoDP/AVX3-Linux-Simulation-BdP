#include "HJECSElectricMachineInterface.h"

using namespace AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Types;

bool HJECSElectricMachineInterface::SetElectricMachineOutput( HJTypes::ElectricMachineMode& mode,
                                                              HJTypes::RPMBipolar rpm,
                                                              HJTypes::PowerUltraHighBipolar power,
                                                              HJTypes::TorqueBipolar torque )
{
    mode = HJTypes::ElectricMachineMode::Off;
    return true;
}

void HJECSElectricMachineInterface::PopulateElectricMachineFeedback( AVX3Protocol::ElectricMachineFeedback& message )
{
    message.Mode = HJTypes::ElectricMachineMode::Off;
    message.RPM = HJTypes::RPMBipolar::NotFitted;
    message.Power = HJTypes::PowerUltraHighBipolar::NotFitted;
    message.Torque = HJTypes::TorqueBipolar::NotFitted;
    message.GearboxInterlock = false;
    message.InLocal = false;
}
