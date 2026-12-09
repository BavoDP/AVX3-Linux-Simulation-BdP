/// Class that models the status of Heading And Velocity for display on the GUI
///

#include "HeadingAndVelocityViewModel.h"

#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Math.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using HamJet::RTE::Math::RoundToInt32;


HeadingAndVelocityViewModel::HeadingAndVelocityViewModel( const char* pname ) :
    AdvancedControlsStatusViewModel( pname ),
    _heading( pname, "heading", _InvalidHeading ),
    _headingError( pname, "headingError", _InvalidHeading ),
    _velocity( pname, "velocity", _InvalidVelocity )
{ }

void AVX3::HeadingAndVelocityViewModel::Refresh()
{
    AdvancedControlsStatusViewModel::Refresh();
    _heading.NotifyChanged();
    _headingError.NotifyChanged();
    _velocity.NotifyChanged();
}

bool AVX3::HeadingAndVelocityViewModel::SetHeading( HamJet::Types::HJTypes::AngleDegreesShortish heading )
{
    int32_t value = _InvalidHeading;
    if ( IsInRange( heading ) )
    {
        value = RoundToInt32( Convert::ToFloat( heading ) * _HeadingScale );
    }
    return _heading.SetValue( value );
}

bool AVX3::HeadingAndVelocityViewModel::SetHeadingError( HamJet::Types::HJTypes::AngleDegreesBipolarShortish headingError )
{
    int32_t value = _InvalidHeadingError;
    if ( IsInRange( headingError ) )
    {
        value = RoundToInt32( Convert::ToFloat( headingError ) * _HeadingErrorScale );
    }
    return _headingError.SetValue( value );
}

bool AVX3::HeadingAndVelocityViewModel::SetVelocity( HamJet::Types::HJTypes::VelocityBipolar velocity )
{
    int32_t value = _InvalidVelocity;
    if ( IsInRange( velocity ) )
    {
        value = RoundToInt32( Convert::ToFloat( velocity ) * _VelocityScale );
    }
    return _velocity.SetValue( value );
}
