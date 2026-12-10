/// Remote Source Tracker
///
/// Static class to report source dysfunctionality
///

// Includes
#include "ElectricalSystemInterfaceSourceTracker.h"


using namespace AVX3;
using namespace HamJet::Models;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;


System::PropulsionLineSpecific<bool> ElectricalSystemInterfaceSourceTracker::_electricMachineOutputIsDysfunctional( true );


void ElectricalSystemInterfaceSourceTracker::HandleElectricMachineOutputUpdated( SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                                           const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    // Feedback may go OutOfRangeHigh/OutOfRangeLow without the Source being Dysfunctional, so check that too.
    auto location = propulsionOutputController.Parent()->BoundLocation();
    _electricMachineOutputIsDysfunctional[location] = propulsionOutputController.ElectricMachineModeOutput().IsDysfunctional() ||
                                                      propulsionOutputController.ElectricMachinePowerOutput().IsDysfunctional() ||
                                                      propulsionOutputController.ElectricMachineRPMOutput().IsDysfunctional() ||
                                                      propulsionOutputController.ElectricMachineTorqueOutput().IsDysfunctional();
}
