/// Helper functions for computing jet related quantities
///

#pragma once

#include "HamRTime/ErrorNo.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Utilities/LinearInterpolater2D.h"
#include "HamRTime/Collections/Span.h"
#include <optional>
#include <algorithm>
#include "HJTypes/Types.h"
#include "PropulsionControlTypes.h"
#include "Bounds.h"

namespace AVX3
{
    // Some extra "vocabulary" to deal with Unlimited and Protected Throttle/ShaftSpeed Outputs:

    /// A totally transparent tag alias to declare that T has not had any limits applied.
    /// This will not be enforced by the compiler, it is meant for human consumption only to help
    /// keep track of where limits are/aren't and should/shouldn't be taken into account.
    /// CAUTION: IntelliSense will also see through this type, so don't trust the hover tool-tip.
    ///
    template<typename T>
    using Unlimited = T;

    /// Designed to work with either HamJet Types or any of the types above that define the comparison operators.
    /// Allows a safety limit to be determined (i.e. the output Protected by a limit) but the application of that limit to be deferred.
    /// Note that this limit is only ever an upper limit, so this is not suitable for use by Bipolar types.
    template<typename T>
    struct Protected
    {
        // No Limit (yet):
        constexpr explicit Protected( T value ) :
            Protected( value, T{ T::NotFitted } )
        {}

        // Created with a predefined Limit
        constexpr Protected( T value, T limit ) :
            Ideal{ value },
            _limit( limit )
        {}

        /// Transform to a new type by applying the same transformation to both the Ideal and the Limit
        ///
        template<typename U>
        using Transformation = U( T );

        template<typename U>
        Protected<U> Transform( Transformation<U>* ptransform ) const
        {
            return { ptransform( Ideal ), ptransform( _limit ) };
        }

        /// The "ideal" value is the value without any limits applied.
        /// Not called "Value" to avoid Value.Value chains, as well as to avoid the assumption that Protected::Value is a protected value.
        /// It is not, it is the ideal value we would have were there no Limits applied.
        ///
        /// This is just exposed plainly as there are no invariants to enforce on the Ideal value,
        /// and allowing non-const references to be taken to this field is convenient for already existing code.
        ///
        Unlimited<T> Ideal;

        /// Get the value that is obeying all limits that have been added
        ///
        T Limited() const
        {
            // Preserve OOR Ideal, and nullify OOR Limits
            if ( !HamJet::Types::IsInRange( Ideal ) ||
                 !HamJet::Types::IsInRange( _limit ) )
            {
                return Ideal;
            }
            // Otherwise, apply the Limit to the Ideal value
            return HamJet::RTE::Math::Min( Ideal, _limit );
        }

        /// Clear all limits, so that whatever limits are added start from a clean slate
        ///
        void ClearLimits()
        {
            _limit = T{ T::NotFitted };
        }

        /// Add a limit. Does not affect the Ideal value.
        /// If the limit is higher than the existing limit, or not InRange, this will have no effect.
        ///
        void AddLimit( T limit )
        {
            // Ignore added OOR limits entirely
            if ( HamJet::Types::IsInRange( limit ) )
            {
                if ( HamJet::Types::IsInRange( _limit ) )
                {
                    _limit = HamJet::RTE::Math::Min( _limit, limit );
                }
                else
                {
                    // The original limit was OOR, therefore treat this one as the first
                    _limit = limit;
                }
            }
        }

        /// Whatever Limit is set, it is only considered Active if it actually results in a reduction in the value when applied.
        ///
        bool LimitIsActive() const
        {
            // Following the logic of Limited(), which preserves OOR Ideals, and nullifies OOR Limits,
            // a Limit can only be active if both are InRange.
            return ( HamJet::Types::IsInRange( _limit ) &&
                     HamJet::Types::IsInRange( Ideal ) &&
                     ( _limit < Ideal ) );
        }

    private:
        T _limit;
    };

    /// A helper for selecting the first option out of a set of candidates that matches the given criteria.
    /// If no candidate meets the criteria, returns the first that is at least In Range.
    /// If no candidates are In Range, returns nullopt.
    /// If the criteria includes that the candidate is In Range, then if a value is returned you can be sure it is In Range.
    ///
    template<typename T, typename F>
    std::optional<T> FindFirstOrElseInRange( HamJet::RTE::Collections::Span<const T*> candidates, const F& criteria )
    {
        const auto begin = std::cbegin( candidates );
        const auto end = std::cend( candidates );

        if ( const auto* pmatch = std::find_if( begin, end, criteria );
             pmatch != end )
        {
            // Got the first one that matches the criteria
            return *pmatch;
        }
        else if ( const auto* pinRange = std::find_if( begin, end, &HamJet::Types::IsInRange<T> );
                  pinRange != end )
        {
            // Second best, a value that does not match the criteria but is In Range
            return *pinRange;
        }
        else
        {
            // No value matches the criteria or is In Range, we can't return anything
            return {};
        }
    }

    class JetMechanics
    {

    public:
        static bool IsAtIdle( JetShaftRPM rpm, JetShaftRPM tolerance );

        static LinearThrottle MinimumAutomaticDieselThrottlePercentage();
        static LinearThrottle MaximumElectricThrottlePercentage();
        static JetShaftRPM ThrottleOutputToShaftRPMLinear( LinearThrottle percentageOutput );
        static JetShaftRPM ThrottleOutputToElectricModeShaftRPM( LinearThrottle percentageOutput );
        static JetShaftRPM LimitToDieselOnlyRPM( JetShaftRPM rpm );
        static LinearThrottle ShaftRPMToLinearThrottle( JetShaftRPM rpm );
        static LinearDieselOnlyThrottle ShaftRPMToLinearDieselOnlyThrottle( JetShaftRPM rpm );
        static HamJet::Types::HJTypes::Signal ShaftRPMToFeedbackLinear( JetShaftRPM rpm );
        static HamJet::Types::HJTypes::Signal ShaftRPMToElectricOnlyFeedback( JetShaftRPM rpm );

        // Get the Throttle Output (as requested by the PropulsionOutputController) that in Diesel mode would
        // result in the given RPM
        static LinearThrottle ToThrottleOutputDiesel( JetShaftRPM rpm );

        // Get the Throttle Output (as requested by the PropulsionOutputController) that in Diesel mode would
        // give the same RPM as the given Throttle Output in electric mode
        static LinearThrottle ToThrottleOutputDiesel( LinearThrottle electricOutput );

        // Scale a Throttle Output in terms of Diesel Idle->Diesel Only Maximum RPM to one in terms of
        // Idle->Maximum RPM. The resulting throttle will always correspond to the same Jet Shaft RPM.
        static LinearThrottle ToThrottleOutputDiesel( LinearDieselOnlyThrottle dieselOnlyThrottle );

        // Scale a Throttle Output in terms of Idle->Maximum RPM to one in terms of Diesel Idle->Diesel Only
        // Maximum RPM. Note that any LinearThrottle above the Diesel Only Maximum RPM will be clamped,
        // and therefore lost in a conversion back to a plain Linear Throttle.
        // Otherwise, the resulting throttle will always correspond to the same Jet Shaft RPM.
        static LinearDieselOnlyThrottle ToThrottleOutputDieselOnly( LinearThrottle fullRangeThrottle );

        // Convert from a PhysicalThrottle (% of Engine Interface Output) to a LinearThrottle (ideal output as % of RPM).
        // For non Hybrid boats this is a simple conversion assuming a linear relationship; this is what AVX
        // has always done until EHX and RPM-based Throttle Control was introduced.
        // For Hybrid boats, the conversion will take into account the engine calibration.
        static LinearThrottle ToLinearThrottle( PhysicalThrottle percentageOutput );

        // Gearbox state need to be considered while calculating power for certain JetShaft RPM. In Neutral state, power consumption is Zero.
        // When Gearbox is in Backflush state, the actual power consumption is not known, hence set the power to NotFitted.
        // If shaftEngagementis NotFitted, we assume that the jet is in engaged state.
        static HamJet::Types::HJTypes::PowerUltraHighBipolar JetShaftPowerAtRPM( JetShaftRPM rpm, HamJet::Types::HJTypes::GearboxState shaftEngagement );
        static HamJet::Types::HJTypes::TorqueBipolar JetShaftTorqueAtRPM( JetShaftRPM rpm );

        // Static cavitation protection
        // If the Limit cannot be calculated, will return Error
        static JetShaftRPM CavitationJetShaftRPMLimit( float vesselSpeed );
        // If the Limit cannot be calculated, will return LinearThrottle{PercentageUnipolar::Maximum}, therefore the result will always be InRange
        static LinearThrottle CavitationThrottleOutputLimit( float vesselSpeed );

        // This is effectively a no-op but converts a LinearThrottle (ideal output as % of RPM) to/from a PhysicalThrottle (% of Engine Interface Output)
        // by assuming a linear relationship. This is what AVX has always done until EHX and RPM-based Throttle Control was introduced.
        // This is equivalent to physical.Value = linear.Value, however using this function should be preferred for documentation and keeping track
        // of where this safe-but-not-type-safe operation is performed.
        static PhysicalThrottle ToPhysicalThrottleWithoutCalibration( LinearThrottle percentageOutput );

        static ErrorNo CalculatePower( float shaftSpeed, float& power );
        static ErrorNo CalculateTorque( float shaftSpeed, float& torque );

        static bool IsWithinBounds( HamJet::Types::HJTypes::GearboxState shaftEngagement,
                                    HamJet::Types::HJTypes::RPMBipolar feedback,
                                    PropulsionControl::Bounds<HamJet::Types::HJTypes::RPM> bounds );

    private:
        template<typename OutT>
        static OutT ShaftRPMTo( JetShaftRPM rpm,
                                JetShaftRPM idle,
                                JetShaftRPM maximum );

        static JetShaftRPM ToShaftRPM( HamJet::Types::HJTypes::PercentageUnipolar throttle, JetShaftRPM idle, JetShaftRPM maximum );

        static HamJet::RTE::Utilities::LinearInterpolater2D<3> GetElectricThrottleCurve();
    };
}
