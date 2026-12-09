/// Mock the Shaft Brake Manager for Unit Tests.
///


// Includes
#include "MockShaftBrakeManager.h"

#include "ShaftBrakeManager.h"

bool MockShaftBrakeManager::ShiftInhibit = false;

// Class Implementation
namespace AVX3
{
    bool ShaftBrakeManager::GearShiftInhibit()
    {
        return MockShaftBrakeManager::ShiftInhibit;
    }
}
