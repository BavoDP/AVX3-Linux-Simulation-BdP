/// A helper class to mock the required System Model for StandardControlSetProcessor, ThreeAxisControlSetProcessor, and AdvancedControlProcessor
/// Unit Tests.
///

#include "SystemModelMocks.h"


SystemModelMocks& Mocks()
{
    static SystemModelMocks theInstance;
    return theInstance;
}
