/// Electrical System Interface Source Tracker
///
/// Static class to report Source Dysfunctionality to the ElectricalSystemErrorController.
///

#pragma once

//Includes
#include "AVX3SystemModel/SystemModel.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "HJTypes/Types.h"

namespace AVX3
{

class ElectricalSystemInterfaceSourceTracker
{
public:
    /// Handlers:

    /// @attribute Handler(ElectricMachineOutputUpdated, Function)
    ///
    static void HandleElectricMachineOutputUpdated( HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );


    /// Source Functionality Checkers:

    /// Is the Jet Steering Feedback Dysfunctional
    ///
    static bool IsElectricMachineOutputDysfunctional( HamJet::Types::HJTypes::PropulsionLineLocation location )
    {
        if ( !HamJet::Types::IsValid( location ) )
        {
            return false;
        }
        return _electricMachineOutputIsDysfunctional[location];
    }


private:
    // Private constructor as static class
    ElectricalSystemInterfaceSourceTracker() = delete;

    // Output Dysfunctional trackers:
    static HamJet::Models::System::PropulsionLineSpecific<bool> _electricMachineOutputIsDysfunctional;
};

}
