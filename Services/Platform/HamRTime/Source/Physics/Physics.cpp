#include "HamRTime/Math/Math.h"
#include "HamRTime/Physics/Physics.h"

using namespace HamJet::RTE::Math;

namespace HamJet::RTE::Physics
{

float ToTorque( float shaftSpeed, float power )
{
    return ( shaftSpeed == 0 ) ? 0 : ( power * 60.0f ) / ( static_cast< float >( MATH_2PI ) * shaftSpeed );
}

float JetPowerAtRPM( float rpm, float impellerRatingAt1000 )
{
    // ImpellerRatingAt1000 is W @ 1000 RPM, and power scales with the cube of RPM
    return impellerRatingAt1000 * Cube( rpm / 1000 );
}

}

