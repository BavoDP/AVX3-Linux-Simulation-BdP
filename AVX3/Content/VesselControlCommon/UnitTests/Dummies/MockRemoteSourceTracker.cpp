/// Mocks the remote source tracker for Unit Tests.
///

#include "RemoteSourceTracker.h"


using namespace AVX3;

bool RemoteSourceTracker::CheckRemoteAdvancedControlSurgeInputFunctionality( bool& isDysfunctional, uint32_t& advancedControllerIndex )
{
    isDysfunctional = true;
    ++advancedControllerIndex;
    return true;
}

bool RemoteSourceTracker::CheckRemoteAdvancedControlSwayInputFunctionality( bool& isDysfunctional, uint32_t& advancedControllerIndex )
{
    isDysfunctional = true;
    ++advancedControllerIndex;
    return true;
}

bool RemoteSourceTracker::CheckRemoteAdvancedControlYawInputFunctionality( bool& isDysfunctional, uint32_t& advancedControllerIndex )
{
    isDysfunctional = true;
    ++advancedControllerIndex;
    return true;
}
