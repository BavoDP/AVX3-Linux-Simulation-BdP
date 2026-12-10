/// The Set Point for the Advanced Controller.
/// Used to determine the Error between where we are
/// and where we want to be.
///
/// @file VesselSetPoint.h
/// @date 13/04/2018
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "HamRTime/Utilities/FirstOrderFilter.h"
#include "HamRTime/Math/Math.h"

namespace AVX3
{
    class VesselSetPoint
    {
    public:
        /// Create a Set Point that starts out Invalid until a point is Captured.
        ///
        VesselSetPoint();

        /// Initialise the Error filters with the given time constants and time step.
        /// Before this is called the class will work without any filtering.
        ///
        void InitialiseFilters( HamJet::Types::HJTypes::VesselAxisTimeIntervals timeConstants, float timeStep );

        /// Capture a Set Point from the current location and heading of the Vessel.
        ///
        /// @param type      If Position And Heading, the set point will be exactly the current location.
        ///                  If Mooring, the actual set point will be a set distance in-front
        ///                  of the current location.
        ///
        void Capture( HamJet::Types::HJTypes::SetpointType type );
        
        // Sets Set-point Type to 'PositionAndHeading'
        void CapturePositionAndKeepHeading();
        // Sets Set-point Type to 'HeadingOnly'
        void CaptureHeadingOnly();
        // Sets Set-point Type to 'HeadingOnly'
        void ClearPositionAndKeepHeading();

        /// Move the current set point by the offsets specified.
        ///
        void Move( double surgeOffset, double swayOffset, float headingOffset );

        /// Keep the existing set-point but change its type.
        ///
        void ChangeType( HamJet::Types::HJTypes::SetpointType type );

        /// Clear the Set Point. Marks the Set Point as Invalid until a new point is Captured.
        ///
        void Clear();

        /// Update the Error values to match the current position of the boat.
        /// If any values are not valid, this will invalidate the Errors too.
        /// Automatically steps the Error values, so should be called at regular intervals.
        ///
        void UpdateError();

        /// Check whether the Set Point and the Error values are valid.
        ///
        bool IsValid() const;

        /// Get the Surge Error, that is, the offset (in m) from the current position to the Set Point,
        /// relative to the body frame of the vessel.
        ///
        float SurgeError() const { return _surgeSetPointError; }

        /// Get the Sway Error, that is, the offset (in m) from the current position to the Set Point,
        /// relative to the body frame of the vessel.
        ///
        float SwayError() const { return _swaySetPointError; }

        /// Return the square of the distance error (i.e. the square of the linear distance from the set-point)
        ///
        float DistanceErrorSquared() const
        {
            return ( HamJet::RTE::Math::Square( _swaySetPointError ) + HamJet::RTE::Math::Square( _surgeSetPointError ) );
        }

        /// Get the current captured Heading.
        /// Scale is same as GPSDriver - Heading in radians. 0 is north. Range 0 to 2PI.
        /// 
        float Heading() const { return _headingSetPoint; }

        /// Get the Heading Error, that is, the offset (in radians) from the current heading to the intended heading.
        /// If this set point is not for mooring, the intended heading is always the captured heading.
        /// If this set point is for mooring, the intended heading always points towards the mooring point.
        /// Scale is from -pi to +pi (i.e. -180 to +180 degrees)
        ///
        float HeadingError() const { return _headingSetPointError; }

        /// Get the Heading Delta, that is, the offset (in radians) from the intended heading to the captured heading.
        /// If this set point is not for mooring, this will always be zero as in that mode the intended heading IS
        /// the captured heading.
        /// Scale is from -pi to +pi (i.e. -180 to +180 degrees)
        ///
        float HeadingDelta() const { return _headingSetPointDelta; }

        /// Get the type of the Set-point
        ///
        HamJet::Types::HJTypes::SetpointType Type() const { return _type; }

    private:
        static const bool _Trace = false;

        /// Set a Set Point from the given location and heading.
        ///
        void Set( HamJet::Types::HJTypes::SetpointType type, double northings, double eastings, float heading );

        /// The Length of the "Virtual" Mooring Line, the distance (in m) from the
        /// bow of the vessel to the Mooring point.
        ///
        /// PENDING: This may become an adjustment in future.
        ///          For now this is hard-coded here and in the SDUQTGUI, so be sure to update
        ///          both if this changes.
        ///
        static constexpr float _MooringLineLength = 15.0;

        /// Total Mooring Length, the distance (in m) from the Origin to the Mooring point.
        ///
        float MooringLength();

        /// Step the filters on the stored Error values, in place.
        /// Will have no effect if the stored values are Invalid.
        ///
        void StepError();

        /// Mark the Set Point as Invalid
        ///
        void InvalidateSetPoint();

        /// Mark the Error values as Invalid
        ///
        void InvalidateError();

        /// Reset all the filters when the set point is expected to undergo a step change
        ///
        void ResetFilters();

        /// Set point
        double _northingsSetPoint;
        double _eastingsSetPoint;
        float _headingSetPoint;

        /// Set point error
        float _surgeSetPointError;
        float _swaySetPointError;
        float _headingSetPointError;
        float _headingSetPointDelta;

        HamJet::Types::HJTypes::SetpointType _type;

        // Vessel Axis Position Error Filters
        HamJet::RTE::Utilities::FirstOrderFilter _surgeErrorFilter;
        HamJet::RTE::Utilities::FirstOrderFilter _swayErrorFilter;
        HamJet::RTE::Utilities::FirstOrderFilter _headingErrorFilter;
        HamJet::RTE::Utilities::FirstOrderFilter _headingDeltaFilter;
    };
}
