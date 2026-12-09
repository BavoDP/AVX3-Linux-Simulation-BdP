/// Class that models the status of Set Point tracking for display on the GUI
///

#include "VirtualAnchorViewModel.h"

#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Math.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using HamJet::RTE::Math::Magnitude;
using HamJet::RTE::Math::RoundToInt32;

VirtualAnchorViewModel::VirtualAnchorViewModel(const char* pname) :
    AdvancedControlsStatusViewModel( pname ),
    _distanceError( pname, "distance", _InvalidDistance ),
    _yawDelta( pname, "angle", _InvalidAngle )
{}

void AVX3::VirtualAnchorViewModel::Refresh()
{
    AdvancedControlsStatusViewModel::Refresh();
    _distanceError.NotifyChanged();
    _yawDelta.NotifyChanged();
}

bool AVX3::VirtualAnchorViewModel::SetDistanceError( HamJet::Types::HJTypes::DistanceLowBipolar surgeError, HamJet::Types::HJTypes::DistanceLowBipolar swayError )
{
    int32_t distanceError = _InvalidDistance;
    if ( IsInRange( surgeError ) && IsInRange( swayError ) )
    {
        float magnitude = Magnitude( Convert::ToFloat( surgeError ), Convert::ToFloat( swayError ) );
        if ( surgeError < 0 )
        {
            // Maintain the sign so if we're less than 15m away it shows us as inside the circle.
            magnitude *= -1.0f;
        }
        distanceError = RoundToInt32( magnitude * _DistanceScale );
    }
    return _distanceError.SetValue( distanceError );
}

bool AVX3::VirtualAnchorViewModel::SetYawDelta( HamJet::Types::HJTypes::AngleDegreesBipolarShortish angle )
{
    int32_t yawDelta = _InvalidAngle;
    if ( IsInRange( angle ) )
    {
        yawDelta = RoundToInt32( Convert::ToFloat( angle ) * _AngleScale );
    }
    return _yawDelta.SetValue( yawDelta );
}
