#include "MockElectricMachineInterface.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols::AVX3Protocol;

bool MockElectricMachineInterface::SetElectricMachineOutput( ElectricMachineMode& mode, RPMBipolar rpm, PowerUltraHighBipolar power, TorqueBipolar torque )
{
    LastOutput = { power, torque, rpm, _location, mode };
    return SetOutputResult;
}

void MockElectricMachineInterface::PopulateElectricMachineFeedback( ElectricMachineFeedback& message )
{
    message = Feedback;
}
