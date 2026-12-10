/// The Vessel Velocity for the Advanced Controller
///

#include "VesselVelocity.h"
#include "VesselKinematicsMonitor.h"
#include "Utilities.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"

using AVX3::VesselVelocity;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE;
using namespace HamJet::Data::Utilities;

VesselVelocity::VesselVelocity()
{
    _surge = NAN;
    _sway = NAN;
    _yaw = NAN;
}

void VesselVelocity::InitialiseFilters( VesselAxisTimeIntervals timeConstants, float timeStep )
{
    _surgeFilter.Init( Convert::ToFloat( timeConstants.Surge ), timeStep );
    _swayFilter.Init( Convert::ToFloat( timeConstants.Sway ), timeStep );
    _yawFilter.Init( Convert::ToFloat( timeConstants.Yaw ), timeStep );
}

void VesselVelocity::Update()
{
    float rawSurgeVelocity = VesselKinematicsMonitor::RawSurgeVelocity();
    float rawSwayVelocity = VesselKinematicsMonitor::RawSwayVelocity();
    float rawYawVelocity = VesselKinematicsMonitor::RawYawVelocity();

    if ( Math::IsFinite( rawSurgeVelocity ) &&
         Math::IsFinite( rawSwayVelocity ) &&
         Math::IsFinite( rawYawVelocity ) )
    {
        _surge = rawSurgeVelocity;
        _sway = rawSwayVelocity;
        _yaw = rawYawVelocity;
    }
    else
    {
        _surge = NAN;
        _sway = NAN;
        _yaw = NAN;
    }

    Step();
}

bool VesselVelocity::IsValid() const
{
    return ( Math::IsFinite( _surge ) &&
             Math::IsFinite( _sway ) &&
             Math::IsFinite( _yaw ) );
}

void AVX3::VesselVelocity::Step()
{
    if ( IsValid() )
    {
        _surge = _surgeFilter.Step( _surge );
        _sway = _swayFilter.Step( _sway );
        _yaw = _yawFilter.Step( _yaw );
    }
}
