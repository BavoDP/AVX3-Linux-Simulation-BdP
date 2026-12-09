#include "VesselKinematicsMonitor.h"
#include "MockACUControlParameters.h"

void AVX3::VesselKinematicsMonitor::VesselKinematicsUpdated()
{
}

void AVX3::VesselKinematicsMonitor::LocalGPSStatusUpdated( HamJet::Types::HJTypes::PositionFixStatus positionFixStatus,
                                                           HamJet::Types::HJTypes::CountShorter satellites,
                                                           HamJet::Types::HJTypes::PercentageLowShort hdop,
                                                           HamJet::Types::HJTypes::TimeIntervalUltraHigh fixStatusTime,
                                                           HamJet::Types::HJTypes::HeadingMode headingMode )
{
}

void AVX3::ACUControlParameters::NewParametersLoaded()
{
    VesselKinematicsMonitor::HandleNewParametersLoaded();
}
