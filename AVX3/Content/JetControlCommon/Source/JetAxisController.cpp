/// A position control loop that controls hydraulics.
/// Imported from bA2 AxisController
///

// Includes
#include "JetAxisController.h"

#include "HJDataUtilities/DataHelpers.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Drivers;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Math;


// Defines & Macros

// Class Implementation
namespace AVX3
{
    /// Create a new JetAxisController.
    ///
    JetAxisController::JetAxisController( uint_fast8_t dt, HWMap::ConstantCurrentChannel plusChannel, HWMap::ConstantCurrentChannel minusChannel ) :
        _plusChannel( plusChannel ),
        _minusChannel( minusChannel ),
        _dt( dt ),
        _running( false ),
        _solenoidPolarityInversion( Discrete::Error ),
        _driveOverride( CurrentBipolar::NotFitted ),
        _x( 0 )
    {
        // PENDING:(WLF:) These values are correct for AVX3 Simulation and JetSims and Unit Tests.
        // Is that what we want to do???
        Kp = Convert::ConstantTo<Gain>( 10 );
        Kd = Convert::ConstantTo<Gain>( 0 );
        N = Convert::ConstantTo<Gain>( 40 );

        Imax = Convert::ConstantTo<Current>( 1.5f );
        Ithreshold = Convert::ConstantTo<Current>( 0.0f );
        PlusIdeadband = Convert::ConstantTo<Current>( 0.7f );
        MinusIdeadband = Convert::ConstantTo<Current>( 0.7f );
        // Turn this OFF for now...
        IslewLimit = Current::NotFitted;
    }


    /// Step along the position controller.
    /// Call periodically with 'dt' ms interval.
    /// Behaviour with OOR 'sp' or 'pv' values results in '0' current drive (unless overridden).
    ///
    void JetAxisController::Step( Position sp, Position pv, bool dummyStep /*=false*/ )
    {
        // PENDING:(CHL) There is a lot of 64bit fixed-point math in here, we should consider moving to floating-point math.

        bool inOverride = IsInRange( _driveOverride );
        int32_t drive = inOverride ? (int32_t)_driveOverride.BaseValue() : 0;

        if ( pv == Position::OutOfRangeHigh )
        {
            pv = Position::Maximum;
        }
        else if ( pv == Position::OutOfRangeLow )
        {
            pv = Position::Minimum;
        }

        if ( IsInRange( sp ) && IsInRange( pv ) )
        {
            // err in the nominal range of -1.0 .. +1.0 (can exceed slightly due to PV overshoot)
            int64_t err = sp - pv;

            // Run the derivative filter

            // Fixed-point overflow check...
            // This one is tricky.  x is the maximum error times the maximum
            // frequency in radians per second.
            // Upper limits:  N=200, err=5e4, f=100*2*pi, x=1.26e9
            // NE - I get Upper limits:
            //      N=6e4 uint16(100*GainScale), err=6e4
            //      f=100*2*pi = 630
            //      => x= 3.78e7 (no idea where 1.26e9 comes from?)
            //      => xdot = 2.3e12
            //      => errdot = -1.4e17
            // Use 64 bit math instead of being clever
            int64_t xdot = -1*N*_x + pv;
            int64_t errdot = -1*N*N*_x + N*pv;
            // _dt is in ms, convert to seconds and rearrange for fixed point maths
            // _x = xdot * dt => xdot * (_dt/1000) => xdot / (1000/_dt)
            _x += xdot / (1000 / _dt);

            if ( !inOverride )
            {
                // Fixed-point overflow check...
                // |Kp| = 30 * GainScale = 3e4 // NE: 15*GainScale = 1.5e4
                // |Kd| = 10 * GainScale = 1e4 // NE: 0.15*GainScale = 150
                // |err| = 1 * PositionScale = 5e4
                // |errdot| = 2 * PositionScale / dt = 2*PostionScale / 0.01 = 1e7
                // |Kp*err| = 3e4 * 5e4 = 1.5e9 // NE 1.5e4 * 5e4 = 7.5e8
                // |Kd*errdot| = 1e4 * 1e7 = 1e11 // NE 150 * 1e7 = 1.5e9

                // calculate the derivative contribution to the drive level (Kd*errdot)
                // Care must be taken with the derivative term as it can exceed
                // 2^31 (2.14e9), calculate in int64_t and clamp to Imax

                int64_t dotdrive64 = -(Kd*errdot) / Gain::Scale;
                /// dotdrive is in Amps with fixed point scale factor of PositionScale
                /// Convert to CurrentScale (mA)
                dotdrive64 /= (Position::Scale / Current::Scale);
                /// clamp to Imax to ensure we can safely cast to 32bit
                if (dotdrive64 > (int64_t)Imax)
                {
                    dotdrive64 = (int64_t)Imax;
                }
                else if (dotdrive64 < (int64_t)-Imax)
                {
                    dotdrive64 = (int64_t)-Imax;
                }
                else
                {
                    // Do nothing...
                }

                // drive is in Amps with fixed point scale factor of PositionScale
                // Convert to CurrentScale (mA)
                static const int32_t sf = (Position::Scale / Current::Scale);

                // calculate the error contribution to the drive level (Kp*err)
                // Need to use int64 for the numerator as can overflow int32, but after dividing is OK
                drive = (int32_t) ( (err*Kp) / Gain::Scale );
                drive /= sf;

                drive += (int32_t) dotdrive64;

                // Apply the dead-band eliminator
                if ( ((0 - Ithreshold) <= drive) && (drive <= Ithreshold) )
                {
                    drive = 0;
                }
                else if ( drive < (0 - Ithreshold) )
                {
                    drive = (drive + Ithreshold) - MinusIdeadband;
                }
                else
                {
                    // MUST be > Ithreshold
                    drive = (drive - Ithreshold) + PlusIdeadband;
                }

                // Limit the maximum drive
                if ( Imax < drive )
                {
                    drive = Imax;
                }
                else if ( drive < (0 - Imax) )
                {
                    drive = (0 - Imax);
                }
                else
                {
                    // Do nothing... 'drive' is just fine
                }
            }
        }

        // Apply slew rate limiter - `drive` is effectively 'Current' type, so Slew Limit is "Current per dt Step"
        drive = _driveLimiter.Update( drive, IsInRange( IslewLimit ) ? (int32_t)IslewLimit.BaseValue()
                                                                     : (int32_t)Current::Maximum,
                                        (int32_t)(0 - MinusIdeadband.BaseValue()), (int32_t)(PlusIdeadband.BaseValue()) );

        Current plusCurrent = 0;
        Current minusCurrent = 0;
        if ( inOverride || _running )
        {
            // Allocate the drive across the valves
            // NOTE: Inversion (if required) is handled at the point the Constant Current Drivers themselves are set...
            if ( drive < 0 )
            {
                plusCurrent = 0;
                minusCurrent = Abs(drive);
            }
            else
            {
                plusCurrent = drive;
                minusCurrent = 0;
            }
        }
        else
        {
             // Controller has been stopped - leave currents set to '0'
        }

        if ( !dummyStep )
        {
            // Invert the solenoid drive if required, and/or handle misconfiguration
            switch ( _solenoidPolarityInversion )
            {
            case Discrete::On:
                // INVERT!
                (void)HAL::SetConstantCurrent( _plusChannel, minusCurrent );
                (void)HAL::SetConstantCurrent( _minusChannel, plusCurrent );
                break;
            case Discrete::Off:
                // No inversion required
                (void)HAL::SetConstantCurrent( _plusChannel, plusCurrent );
                (void)HAL::SetConstantCurrent( _minusChannel, minusCurrent );
                break;
            case Discrete::Error:
            case Discrete::NotFitted:
            default:
                // Set everything to '0' - NEVER drive anywhere...
                (void)HAL::SetConstantCurrent( _plusChannel, 0 );
                (void)HAL::SetConstantCurrent( _minusChannel, 0 );
                break;
            }
        }
    }


    void JetAxisController::Override( CurrentBipolar driveCurrent, bool slewRateLimited )
    {
        _driveOverride = driveCurrent;
        if ( IsInRange( driveCurrent ) && !slewRateLimited )
        {
            // Bypass the slew-rate limiting - we do this by forcing the limiter to match the specified value - ALWAYS & RFN...
            _driveLimiter.Update( driveCurrent, CurrentBipolar::Maximum );
        }
    }

    void JetAxisController::Override( PercentageShortBipolar driveCurrent )
    {
        static_assert( PercentageShortBipolar::Scale == 1, "Invalid assumption that 'Percentage, Short Bipolar' has resolution of 1" );
        if ( !IsInRange( driveCurrent ) )
        {
            // Cancel Overriding...
            Override( CurrentBipolar::NotFitted, true );
        }
        else if ( driveCurrent < 0 )
        {
            // -ve current - Whether this drives the Solenoid actually labelled as the 'Minus' one depends on Solenoid Polarity Inversion...
            Current desiredOutput = MinusIdeadband + ((Imax - MinusIdeadband) * Abs(driveCurrent) / 100);
            Override( 0 - Convert::TypeTo<CurrentBipolar>( desiredOutput ), true );
        }
        else if ( driveCurrent > 0 )
        {
            // +ve current - Whether this drives the Solenoid actually labelled as the 'Plus' one depends on Solenoid Polarity Inversion...
            Current desiredOutput = PlusIdeadband + ((Imax - PlusIdeadband) * driveCurrent / 100);
            Override( Convert::TypeTo<CurrentBipolar>( desiredOutput ), true );
        }
        else
        {
            // `driveCurrent` == 0
            Override( Convert::ConstantTo<CurrentBipolar>( 0 ), true );
        }
    }

}
// namespace AVX3
