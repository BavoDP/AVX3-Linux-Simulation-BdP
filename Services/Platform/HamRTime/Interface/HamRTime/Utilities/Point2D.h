/// A pair of floats representing a point on a 2D plane. That's seriously it.
/// Note that this is used as part of a SWIG interface, so change it at your own risk.
///

#pragma once

namespace HamJet::RTE::Utilities
{
    struct Point2D
    {
        float X;
        float Y;
    };
}
