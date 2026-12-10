/// A matrix is a rectangular array of numbers or other mathematical objects
/// for which operations such as addition and multiplication are defined.
///
/// PENDING: This namespace is only in HJThrustModels as this is the lowest level library
/// that needs it, and the only other use is Advanced Controls in the ACU, which uses HJThrustModels.
/// There may be a better place to put this in future.
///
/// @file   Matrices.cpp
/// @date   12/04/2018
///

#include "HJThrustModels/Matrices.h"

using namespace HamJet::Models::Control;

Matrix33 HamJet::Models::Control::ToDirectionCosineMatrix( Vector3 rollPitchYaw )
{
        Matrix33 directionCosines;

        float phi = rollPitchYaw[0];
        float theta = rollPitchYaw[1];
        float psi = rollPitchYaw[2];

        float costheta = HamJet::RTE::Math::Cos( theta );
        float sintheta = HamJet::RTE::Math::Sin( theta );
        float cosphi = HamJet::RTE::Math::Cos( phi );
        float sinphi = HamJet::RTE::Math::Sin( phi );
        float cospsi = HamJet::RTE::Math::Cos( psi );
        float sinpsi = HamJet::RTE::Math::Sin( psi );

        directionCosines[0][0] = costheta * cospsi;
        directionCosines[0][1] = ( sinphi * sintheta * cospsi ) - ( cosphi * sinpsi );
        directionCosines[0][2] = ( cosphi * sintheta * cospsi ) + ( sinphi * sinpsi );

        directionCosines[1][0] = costheta * sinpsi;
        directionCosines[1][1] = ( sinphi * sintheta * sinpsi ) + ( cosphi * cospsi );
        directionCosines[1][2] = ( cosphi * sintheta * sinpsi ) - ( sinphi * cospsi );

        directionCosines[2][0] = -sintheta;
        directionCosines[2][1] = sinphi * costheta;
        directionCosines[2][2] = cosphi * costheta;

        return directionCosines;
}

Matrix33 HamJet::Models::Control::ToInverseDirectionCosineMatrix( Vector3 rollPitchYaw )
{
    /// In the special case of a rotation matrix
    /// the inverse is the same as the much quicker transpose
    return transpose( ToDirectionCosineMatrix( rollPitchYaw ) );
}
