/// Provides RGB Colours corresponding to the Inlet Status and Indication.
/// Some colour combinations will have a time component, so this should be used to
/// update the LED regularly (not just on change of status).
///

#include "InletLED.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HamRTime/Math/PeriodicWaveform.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace AVX3;
using HamJet::Types::HJTypes::ShoreChargingChargeState;
using namespace HamJet::RTE::Math;

namespace
{
    PeriodicWaveform::Time Now()
    {
        return static_cast<PeriodicWaveform::Time>( HamJet::RTE::Timing::SystemTick::GetTickCount() ) /
            HamJet::RTE::Timing::SystemTick::TicksPerSec;
    }

    constexpr float Full = 100.0f;
    constexpr float None = 0.0f;
    // Cycles (if applicable) are every 2s:
    static constexpr PeriodicWaveform::Time CyclePeriod = 2.0f;
    static constexpr PeriodicWaveform::AngularFrequency Frequency = PeriodicWaveform::FullPeriod / CyclePeriod;
    // Generate values between 0 and +100:
    static constexpr PeriodicWaveform::Amplitude Amplitude = Full / 2.0f;
    static constexpr PeriodicWaveform::Offset Offset = Amplitude;

    // Palette:
    constexpr InletLED::Colour Off = InletLED::FromHex( 0x000000 );

    constexpr InletLED::Colour Red = InletLED::FromHex( 0xFF0000 );

    // Would like more control over these colours to match SDU/EHDU, but that would involve parameterising based on the LED characteristics...
    // For now, revert to pure primary colours (except orange which remains taken as a mix).
    constexpr InletLED::Colour Blue = InletLED::FromHex( 0x0000FF );

    constexpr InletLED::Colour Green = InletLED::FromHex( 0x00FF00 );

    // PENDING: Orange is actually a tricky colour to get on a 3-channel LED. Some LEDs have a 4th Amber channel to achieve this.
    // We may need a Parameter for this. This value works OK on the test box LED, but may appear more Red on other LEDs.
    constexpr InletLED::Colour Orange = InletLED::FromHex(0xFF0A00);

    // PENDING: White is also a bit tricky. It appears a little biased towards Blue at full amplitude.
    constexpr InletLED::Colour White = InletLED::FromHex( 0xFFFFFF );

    // Actions:
    InletLED::Colour Pulse( const InletLED::Colour& colour )
    {
        const PeriodicWaveform::Time t = Now();
        // Generate values between 0 and +1, to scale the given colour by:
        const PeriodicWaveform::Amplitude amplitude = PeriodicWaveform::SineWave( 0.5f, 0.5f, Frequency, 0.0, t );
        return
        {
            amplitude * colour.Red,
            amplitude * colour.Green,
            amplitude * colour.Blue
        };
    }

    InletLED::Colour Alternate( const InletLED::Colour& colourA, const InletLED::Colour& colourB )
    {
        const PeriodicWaveform::Time t = Now();
        // Generate values between 0 and +1, to scale the given colour by:
        const PeriodicWaveform::Amplitude amplitudeA = PeriodicWaveform::SineWave( 0.5f, 0.5f, Frequency, 0.0, t );
        const PeriodicWaveform::Amplitude amplitudeB = PeriodicWaveform::SineWave( 0.5f, 0.5f, Frequency, PeriodicWaveform::HalfPeriod, t );
        return
        {
            ( amplitudeA * colourA.Red ) + ( amplitudeB * colourB.Red ),
            ( amplitudeA * colourA.Green ) + ( amplitudeB * colourB.Green ),
            ( amplitudeA * colourA.Blue ) + ( amplitudeB * colourB.Blue ),
        };
    }

    InletLED::Colour Cycle()
    {
        const PeriodicWaveform::Time t = Now();
        // Generate values between 0 and +100:
        return
        {
            PeriodicWaveform::SquareWave( Amplitude, Offset, Frequency, PeriodicWaveform::None, t ),
            PeriodicWaveform::SquareWave( Amplitude, Offset, Frequency, PeriodicWaveform::OneThirdPeriod, t ),
            PeriodicWaveform::SquareWave( Amplitude, Offset, Frequency, 2.0f * PeriodicWaveform::OneThirdPeriod, t ),
        };
    }
}

InletLED::Colour InletLED::TestPattern( uint8_t pattern )
{
    // The mapping is arbitrary (but is commented in AVX3Protocol xml as an example,
    // it just needs to be able to troubleshoot any issues with the LED or wiring:
    switch ( pattern )
    {
        case 0: return Pulse( Red );
        case 1: return Pulse( Green );
        case 2: return Pulse( Blue );
        default: return Off;
    }
}

InletLED::Colour InletLED::FromShoreChargeState( ShoreChargingChargeState state )
{
    switch ( state )
    {
        case ShoreChargingChargeState::IdlePreCharge:
        case ShoreChargingChargeState::IdlePostCharge:
            return Off;
        case ShoreChargingChargeState::SignalToConnectPlug:
            return Blue;
        case ShoreChargingChargeState::ConnectedWithPermissionToCharge:
            return Pulse( Green );
        case ShoreChargingChargeState::LockedAndStartCharging:
        case ShoreChargingChargeState::LockedAndCharging:
        case ShoreChargingChargeState::LockedAndChargingComplete:
        case ShoreChargingChargeState::LockedAndStopCharging:
            return Green;
        case ShoreChargingChargeState::SignalToRemovePlugAndChargingComplete:
        case ShoreChargingChargeState::SignalToRemovePlugAndChargingStopped:
        case ShoreChargingChargeState::ConnectedAwaitingPermissionToCharge:
            return Pulse( Blue );
        case ShoreChargingChargeState::ChargingFault:
        case ShoreChargingChargeState::Error:
            return Red;
        case ShoreChargingChargeState::NotFitted:
            return Off;
        // No default: we want the compiler to help us detect unhandled enum states
    }
    // Otherwise... there is an unhandled flag, this is a programming error
    _DEBUG_ASSERT_( false );
    return Off;
}
