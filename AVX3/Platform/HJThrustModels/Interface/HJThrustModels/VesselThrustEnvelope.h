/// Vessel Thrust Envelope
///

#pragma once

// Includes
#include "HamRTime/Math/Math.h"

namespace HamJet::Models::Control
{
    // Class that represents the Thrust capabilities for the entire vessel
    class VesselThrustEnvelope
    {
    public:

        VesselThrustEnvelope()
        {
            Reset();
        }

        VesselThrustEnvelope( float surgeAheadMax, float surgeAsternMax, float swayMax, float yawMax )
        {
            Set( surgeAheadMax, surgeAsternMax, swayMax, yawMax );
        }

        // The maximum vessel thrust achievable in the ahead direction
        // This is the maximum thrust achievable for _all_ steering settings (with bucket up)
        // (Full Dead-Ahead Thrust will be greater)
        // in Newtons
        float SurgeAheadMax() const { return _surgeAheadMax; }

        // The maximum vessel thrust in the astern direction (-ve x direction)
        // This is the maximum thrust achievable for _all_ steering settings (with bucket fully down)
        // (Full Dead-Astern Thrust will be greater)
        // This is a positive value
        // in Newtons
        float SurgeAsternMax() const { return _surgeAsternMax; }

        float SurgeMax( const bool aheadNotAstern ) const
        {
            return aheadNotAstern ? SurgeAheadMax() : SurgeAsternMax();
        }

        // The maximum vessel thrust in the port/stbd direction
        // in Newtons
        float SwayMax() const { return _swayMax; }

        // The maximum vessel thrust in rotation
        // in Newtons
        float YawMax() const { return _yawMax; }

        void Set( float surgeAheadMax, float surgeAsternMax, float swayMax, float yawMax )
        {
            if ( ( surgeAheadMax != 0.0f ) &&
                 ( surgeAsternMax != 0.0f ) &&
                 ( swayMax != 0.0f ) &&
                 ( yawMax != 0.0f ) )
            {
                _surgeAheadMax = surgeAheadMax;
                _surgeAsternMax = surgeAsternMax;
                _swayMax = swayMax;
                _yawMax = yawMax;
            }
            else
            {
                Reset();
            }
        }

        bool IsFinite() const
        {
            return HamJet::RTE::Math::IsFinite( _surgeAheadMax ) &&
                   HamJet::RTE::Math::IsFinite( _surgeAsternMax ) &&
                   HamJet::RTE::Math::IsFinite( _swayMax ) &&
                   HamJet::RTE::Math::IsFinite( _yawMax );
        }

        void Reset()
        {
            Set( NAN, NAN, NAN, NAN );
        }

    private:

        float _surgeAheadMax;
        float _surgeAsternMax;
        float _swayMax;
        float _yawMax;
    };

}
