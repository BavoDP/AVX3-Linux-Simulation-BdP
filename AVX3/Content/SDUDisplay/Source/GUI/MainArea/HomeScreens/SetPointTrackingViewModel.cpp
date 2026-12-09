/// Class that models the status of Set Point tracking for display on the GUI
///

#include "SetPointTrackingViewModel.h"

#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Math.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using HamJet::RTE::Math::RoundToInt32;

SetPointTrackingViewModel::SetPointTrackingViewModel(const char* pname) :
    AdvancedControlsStatusViewModel( pname ),
    _surgeError( pname, "surge", _InvalidDistance ),
    _swayError( pname, "sway", _InvalidDistance ),
    _yawError( pname, "angle", _InvalidAngle ),
    _zoom( pname, "zoom", static_cast<int32_t>( SetPointTrackingZoom::Coarse ) )
{}

void AVX3::SetPointTrackingViewModel::Refresh()
{
    AdvancedControlsStatusViewModel::Refresh();
    _surgeError.NotifyChanged();
    _swayError.NotifyChanged();
    _yawError.NotifyChanged();
    _zoom.NotifyChanged();
}

bool AVX3::SetPointTrackingViewModel::SetSurgeError( HamJet::Types::HJTypes::DistanceLowBipolar distance )
{
    int32_t value = _InvalidDistance;
    if ( IsInRange( distance ) )
    {
        value = RoundToInt32( Convert::ToFloat( distance ) * _DistanceScale );
    }
    return _surgeError.SetValue( value );
}

bool AVX3::SetPointTrackingViewModel::SetSwayError( HamJet::Types::HJTypes::DistanceLowBipolar distance )
{
    int32_t value = _InvalidDistance;
    if ( IsInRange( distance ) )
    {
        value = RoundToInt32( Convert::ToFloat( distance ) * _DistanceScale );
    }
    return _swayError.SetValue( value );
}

bool AVX3::SetPointTrackingViewModel::SetYawError( HamJet::Types::HJTypes::AngleDegreesBipolarShortish angle )
{
    int32_t value = _InvalidAngle;
    if ( IsInRange( angle ) )
    {
        value = RoundToInt32( Convert::ToFloat( angle ) * _AngleScale );
    }
    return _yawError.SetValue( value );
}

bool AVX3::SetPointTrackingViewModel::SetZoom( SetPointTrackingZoom zoom )
{
    return _zoom.SetValue( static_cast<int32_t>( zoom ) );
}
