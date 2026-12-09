/// Mock the Propulsion Output Controller for Unit Tests.
/// Assumes ALWAYS Remote.
///


// Includes
#include "HamRTime/Diagnostics/Trace.h"

#include "PropulsionOutputController.h"

using namespace HamJet::Types;

// Class Implementation
namespace AVX3
{

    AVX3Types::PropulsionLineMode PropulsionOutputController::Mode()
    {
        return AVX3Types::PropulsionLineMode::Remote;
    }

    bool PropulsionOutputController::GearboxIsInNeutral()
    {
        return true;
    }

    HJTypes::Discrete PropulsionOutputController::ControlMethodIsThrustVector()
    {
        return HJTypes::Discrete::Off;
    }
}
