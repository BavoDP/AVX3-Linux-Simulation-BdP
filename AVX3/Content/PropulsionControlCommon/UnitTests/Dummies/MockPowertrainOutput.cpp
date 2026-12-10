/// Mock JUST ENOUGH of the Powertrain Output for Unit Tests.
///


// Includes
#include "PowertrainOutput.h"
#include "MockHybridOutputController.h"

// Class Implementation
namespace AVX3
{

static MockHybridOutputController::MockOutputController mockController;

OutputController& PowertrainOutput::Controller()
{
    return mockController;
}

}
