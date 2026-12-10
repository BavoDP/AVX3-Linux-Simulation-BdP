/// Interface to a generic "Output Controller".
/// Spawned from the original 'HybridOutputController' implementation.

#include "OutputController.h"

using namespace AVX3;

bool OutputController::UpdateAndCheckCountout( uint32_t& countout )
{
    if ( countout > 0 )
    {
        countout--;
        return true;
    }
    return false;
}

void OutputController::HandleTransitionFailedToEngageGearbox()
{
    _failedToEngageGearboxCountout = _GearShiftFailedReportCount;
}

void OutputController::HandleTransitionFailedToDisengageGearbox()
{
    _failedToDisengageGearboxCountout = _GearShiftFailedReportCount;
}

void OutputController::HandleTransitionFailedToEngageAuxiliaryClutch()
{
    _failedToEngageAuxiliarlyClutchCountout = _GearShiftFailedReportCount;
}

void OutputController::HandleTransitionFailedToDisengageAuxiliaryClutch()
{
    _failedToDisengageAuxiliarlyClutchCountout = _GearShiftFailedReportCount;
}

