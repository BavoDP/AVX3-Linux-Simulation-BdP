/// A library of mock GPS locations for testing Advanced Controls
///
/// @file MockGPSLocations.h
///
/// @date 19/04/2018

#pragma once

#include "HamRTime/Math/Math.h"

namespace MockGPSLocations
{
    struct ReferencePoint
    {
        double Latitude;
        double Longitude;
    };

    // Zeros, convenient for debugging:
    static const ReferencePoint NorthPole = { 0.0, 0.0 };

    // Where a boat would be going onto/off of a trailer
    static const ReferencePoint LytteltonRampTop = { -43.611407, 172.706101 };
    // Where a boat would approach the ramp before going on to the trailer
    static const ReferencePoint LytteltonRampBottom = { -43.611438, 172.705939 };

    // Hamilton Jet's pool on the corner of Lunns and Annex Rd.
    static const ReferencePoint RoadsidePool = { -43.541156, 172.578285 };
    // The other pool closer to us (approx 164m West)
    static const ReferencePoint TechServicesPool = { -43.541156, 172.576251 };

    // A  point somewhere in Rapaki Bay
    static const ReferencePoint RapakiBay = { -43.608389, 172.681347 };
    // A point about 5m east of the other point
    static const ReferencePoint RapakiBay5mEast = { -43.608389, 172.681408 };

    // A straight line along the ground near the test portacom
    // This heading is what will make the code work out, due to the errors in the approximation.
    // The actual great-circle heading is 215.95 degrees.
    // Using https://www.movable-type.co.uk/scripts/latlong.html
    static const float TestPathwayHeading = HamJet::RTE::Math::DegreesToRadians( 216.0511489f );
    static constexpr ReferencePoint TestPathway[] = { { -43.541200, 172.575767 },
                                                      { -43.541217, 172.575750 },
                                                      { -43.541233, 172.575683 } };
}
