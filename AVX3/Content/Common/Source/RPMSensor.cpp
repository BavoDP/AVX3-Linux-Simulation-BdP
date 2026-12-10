///  RPM Sensor
///
/// We have abandoned attempts to determine shaft direction measurement as
/// the determination was unreliable at times, and some future jets will not
/// provide support for directional determination
///

// Includes
#include "RPMSensor.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "Utilities.h"
#include "HJDataUtilities/Convert.h"

using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Math;
using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace AVX3;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

PulseSequenceBasedRPMSensor::PulseSequenceBasedRPMSensor() :
    _sensorChannel(static_cast<HWMap::CaptureChannel>( HWMap::ChannelNone ) ),
    _intervalsPerRevolution( 0 )
{
    static_assert((_StoppedThreshold > 0), "StoppedThreshold must be >0");
}

void PulseSequenceBasedRPMSensor::Assign( HWMap::CaptureChannel sensorChannel )
{
    _DEBUG_ASSERT_( sensorChannel != HWMap::ChannelNone );
    _sensorChannel = sensorChannel;

    _hardwareInvalid = ( ( _sensorChannel == HWMap::ChannelNone ) ||
                         ( _intervalsPerRevolution == 0 ) ||
                         ( _intervalsPerRevolution > _MaximumIntervalsPerRevolution ) );
}

void PulseSequenceBasedRPMSensor::Configure( uint_fast8_t intervalsPerRevolution )
{
    _intervalsPerRevolution = intervalsPerRevolution;

    _hardwareInvalid = ( ( _sensorChannel == HWMap::ChannelNone ) ||
                         ( _intervalsPerRevolution == 0 ) ||
                         ( _intervalsPerRevolution > _MaximumIntervalsPerRevolution ) );
}


void PulseSequenceBasedRPMSensor::Update()
{
    // If the hardware is wrong stop everything
    if (_hardwareInvalid)
    {
        Invalidate();
        return;
    }

    // Perform the calculation over a number of single revolutions and average the valid speeds
    static uint_fast8_t stopped = 0;
    static uint32_t prevNumPulses = 0;

    // Dont care if received wraps as its only used to catch a difference from the last update
    uint32_t numPulses = HAL::GetCaptureReceived(_sensorChannel);

    // PENDING:(NE) - At the moment, if there is an error with the sensor it will return 0
    // for numPulses. This code interprets that as a stopped shaft rather than an error
    // state and happily report 0 RPM

    if (numPulses != prevNumPulses)
    {
        prevNumPulses = numPulses;
        stopped = 0;

        // Perform the calculation over a number of single revolutions and average the valid speeds
        uint_fast8_t calculated;
        static const uint_fast8_t calculateOver = 3;
        uint16_t rpms[calculateOver];

        // Read the most recent intervals
        uint16_t intervals[_MaximumIntervalsPerRevolution * calculateOver];
        uint_fast8_t numIntervals = HAL::ReadCapture(_sensorChannel, intervals, _intervalsPerRevolution * calculateOver);

        //Calculate RPM
        // Calculate as much of the read data, per single revolution, as possible
        for (calculated = 0; (calculated < calculateOver) && (numIntervals >= (calculated + 1)*_intervalsPerRevolution); calculated++)
        {
            Calculate(&intervals[calculated * _intervalsPerRevolution], rpms[calculated]);
        }

        // If nothing was calculated, don't bother trying to sum/average
        if (calculated != 0)
        {
            // Average the RPMs
            uint32_t sum = 0;
            for (uint_fast8_t i = 0; i < calculated; i++)
            {
                sum += rpms[i];
            }
            // Set our reported RPM
            _value = (uint16_t)(sum / calculated);
        }
        else
        {
            // Do nothing
        }
    }
    else
    {
        // There isn't any new data to perform a calculation
        if (stopped >= (_StoppedThreshold - 1))
        {
            _value = 0;
        }
        else
        {
            stopped++;
        }
    }
}


void PulseSequenceBasedRPMSensor::Calculate(uint16_t* pintervals, uint16_t& rpm)
{
    // Sum of all current intervals
    uint32_t sumInterval = 0;
    for (uint_fast8_t i = 0; i < _intervalsPerRevolution; i++)
    {
        sumInterval += pintervals[i];
    }

    //Don't divide by zero
    if (sumInterval == 0)
    {
        // Happens only if there is no data in the pulse buffer
        rpm = RPM::Error;
    }
    else
    {
        static constexpr auto minimumRPM = Convert::ConstantTo<RPM>( 50 );
        // Safe to calculate the RPM
        uint_fast16_t calculatedRPM = (60 * CaptureDriver::Frequency + (sumInterval / 2)) / sumInterval;

        // If RPM is too high then we've got a problem, so don't clamp to range
        rpm = Convert::IntegerTo<RPM>( calculatedRPM, false );

        // Set RPM stopped if we're in a deadzone
        if ( rpm < minimumRPM )
        {
            rpm = Convert::IntegerTo<RPM>( 0, false );
        }
    }
}

FrequencyBasedRPMSensor::FrequencyBasedRPMSensor() :
    _sensorChannel( static_cast<HWMap::PulseInChannel>( HWMap::ChannelNone ) ),
    _frequencyToRPMGain( Gain::NotFitted ),
    _rpmOffset( RPMBipolar::NotFitted )
{}

void FrequencyBasedRPMSensor::Update()
{
    // If the hardware is wrong stop everything
    if ( _hardwareInvalid )
    {
        Invalidate();
        return;
    }

    uint32_t frequency = 0;
    if ( HAL::ReadPulseInFrequency( _sensorChannel, frequency ) )
    {
        // If RPM is too high then we've got a problem, so don't clamp to range
        auto rpm = Convert::ApplyGain<RPM>( frequency, _frequencyToRPMGain, false );
        // If RPM is out of range, just pass through that value.
        // Alternatively if the offset is not in Range, just don't apply it
        // (so either way just pass through the value )
        if ( !IsInRange( rpm ) || !IsInRange( _rpmOffset ) )
        {
            _value = rpm;
        }
        else
        {
            // We have a real RPM and an offset to apply:
            static_assert( RPM::Scale == RPMBipolar::Scale, "" );
            if ( ( RPM::Maximum - rpm ) > _rpmOffset )
            {
                _value = rpm + _rpmOffset;
            }
            else
            {
                Invalidate();
            }


        }
    }
    else
    {
        Invalidate();
    }
}

void FrequencyBasedRPMSensor::Assign( HWMap::PulseInChannel sensorChannel )
{
    _DEBUG_ASSERT_( sensorChannel != HWMap::ChannelNone );
    _sensorChannel = sensorChannel;

    // Gain must be an In-Range value, but offset may be NotFitted (treated as 0)
    _hardwareInvalid = ( ( _sensorChannel == HWMap::ChannelNone ) ||
                         ( !IsInRange( _frequencyToRPMGain ) ) ||
                         ( !IsValid( _rpmOffset ) ) );
}

void FrequencyBasedRPMSensor::Configure( Gain frequencyToRPMGain, RPMBipolar rpmOffset )
{
    _frequencyToRPMGain = frequencyToRPMGain;
    _rpmOffset = rpmOffset;
    // Gain must be an In-Range value, but rpmAtZeroHz may be NotFitted (treated as 0)
    _hardwareInvalid = ( ( _sensorChannel == HWMap::ChannelNone ) ||
                         ( !IsInRange( _frequencyToRPMGain ) ) ||
                         ( !IsValid( _rpmOffset ) ) );
}
