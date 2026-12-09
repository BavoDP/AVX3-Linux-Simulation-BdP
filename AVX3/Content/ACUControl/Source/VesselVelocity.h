/// The Vessel Velocity for the Advanced Controller.
///

#pragma once

// Includes
#include "HamRTime/Utilities/FirstOrderFilter.h"
#include "HamRTime/Math/Math.h"
#include "HJTypes/Types.h"

namespace AVX3
{
    class VesselVelocity
    {
    public:
        /// Create a filtered tracker of the vessel velocity.
        ///
        VesselVelocity();

        /// Initialise the velocity filters with the given time constants and time step.
        /// Before this is called the class will work without any filtering.
        ///
        void InitialiseFilters( HamJet::Types::HJTypes::VesselAxisTimeIntervals timeConstants, float timeStep );

        /// Update the stored values with the current Velocity of the Vessel,
        /// and step the filters.
        ///
        void Update();

        /// Check whether the stored values are Valid.
        ///
        bool IsValid() const;

        /// The current Surge velocity, in m/s.
        ///
        float Surge() const { return _surge; }

        bool IsAhead() const { return _surge > 0.0f; }
        bool IsAstern() const { return !IsAhead(); }

        /// The current Sway velocity, in m/s.
        ///
        float Sway() const { return _sway; }

        /// The current Yaw velocity, in rad/s.
        ///
        float Yaw() const { return _yaw; }

        float SpeedOverWater() const { return HamJet::RTE::Math::Magnitude( _surge, _sway ); }

    private:
        /// Step the filters on the stored values, in place.
        /// Will have no effect if the stored values are Invalid.
        ///
        void Step();

        float _surge;
        float _sway;
        float _yaw;

        // Vessel Axis Velocity Filters
        HamJet::RTE::Utilities::FirstOrderFilter _surgeFilter;
        HamJet::RTE::Utilities::FirstOrderFilter _swayFilter;
        HamJet::RTE::Utilities::FirstOrderFilter _yawFilter;
    };
}
