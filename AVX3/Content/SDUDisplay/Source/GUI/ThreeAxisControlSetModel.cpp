/// Class that helps the GUI to model yaw, surge and sway state (input/demand/feedback/output)
/// Gets the data we want for the ViewModel out of the System Model ThreeAxisControlSet Layout element.
///

// Includes
#include "ThreeAxisControlSetModel.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "Utilities.h"

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;

HJTypes::SignalBipolar ThreeAxisControlSetModel::GetYawInput( ThreeAxisControlSet* pthreeAxisControlSet)
{
    HJTypes::SignalBipolar yaw = HJTypes::SignalBipolar::Error;

    if ( pthreeAxisControlSet != nullptr )
    {
        yaw = pthreeAxisControlSet->YawInput().Value( HJTypes::SignalBipolar::Error );
    }

    return yaw;
}

HJTypes::SignalBipolar ThreeAxisControlSetModel::GetSurgeInput( ThreeAxisControlSet* pthreeAxisControlSet)
{
    HJTypes::SignalBipolar surge = HJTypes::Signal::Error;

    if ( pthreeAxisControlSet != nullptr )
    {
        surge = pthreeAxisControlSet->SurgeInput().Value( HJTypes::Signal::Error );
    }

    return surge;
}

HJTypes::SignalBipolar ThreeAxisControlSetModel::GetSwayInput( ThreeAxisControlSet* pthreeAxisControlSet )
{
    HJTypes::SignalBipolar sway = HJTypes::SignalBipolar::Error;

    if ( pthreeAxisControlSet != nullptr )
    {
        sway = pthreeAxisControlSet->SwayInput().Value( HJTypes::SignalBipolar::Error );
    }

    return sway;
}