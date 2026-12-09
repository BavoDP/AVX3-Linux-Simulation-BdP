/// An Adjustable Indicator that wraps any number of PWM channels which have the same state and level.
///

// Includes
#include "PWMIndicator.h"

#include "PWMFlusher.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Collections;
using namespace HamJet::Drivers::HWMap;


// Local Functions

AVX3::PWMIndicator::PWMIndicator() :
    AdjustableIndicator( false ),
    _pwms( List<PWM>( 0 ) )
{ }

AVX3::PWMIndicator::PWMIndicator( PWMChannel pwm, bool alwaysEnabled /*= false*/ ) :
    AdjustableIndicator( alwaysEnabled ),
    _pwms( List<PWM>( 1 ) )
{
    // Assume FULL SCALE (0 - UINT16_MAX) and as always, default to '0'
    _pwms.Add( PWM( pwm, UINT16_MAX, 0u, 0u ) );
}

AVX3::PWMIndicator::PWMIndicator( PWMChannel pwm, uint16_t calibratedLevelMax, uint16_t calibratedLevelMin,
                                  bool alwaysEnabled /*= false*/ ) :
    AdjustableIndicator( alwaysEnabled ),
    _pwms( List<PWM>( 1 ) )
{
    _DEBUG_ASSERT_( calibratedLevelMin <= calibratedLevelMax );
    // As always, default to '0'
    _pwms.Add( PWM( pwm, calibratedLevelMax, calibratedLevelMin, 0u ) );
}

AVX3::PWMIndicator::PWMIndicator( const PWMChannel* pwms, uint8_t npwms, uint16_t calibratedLevelMax, uint16_t calibratedLevelMin,
                                  bool alwaysEnabled /*= false*/ ) :
    AdjustableIndicator( alwaysEnabled ),
    _pwms( List<PWM>( npwms ) )
{
    _DEBUG_ASSERT_( calibratedLevelMin <= calibratedLevelMax );
    for ( uint_fast8_t i = 0; i < npwms; i++ )
    {
        // As always, default to '0'
        _pwms.Add( PWM( pwms[i], calibratedLevelMax, calibratedLevelMin, 0u ) );
    }
}

AVX3::PWMIndicator::PWMIndicator( const PWMChannel* pwms, uint8_t npwms, uint16_t* pcalibratedLevelsMax, uint16_t* pcalibratedLevelsMin,
                                  bool alwaysEnabled /*= false*/ ) :
    AdjustableIndicator( alwaysEnabled ),
    _pwms( List<PWM>( npwms ) )
{
    for ( uint_fast8_t i = 0; i < npwms; i++ )
    {
        _DEBUG_ASSERT_( pcalibratedLevelsMin[i] <= pcalibratedLevelsMax[i] );
        // As always, default to '0'
        _pwms.Add( PWM( pwms[i], pcalibratedLevelsMax[i], pcalibratedLevelsMin[i], 0u ) );
    }
}


void AVX3::PWMIndicator::Init()
{
    SetState( false );
    SetLevel( 0, false, false );
}

void AVX3::PWMIndicator::SetState( bool active )
{
    for ( uint_fast8_t i = 0; i < _pwms.Count(); i++ )
    {
        PWM& pwm = *_pwms.Item(i);
        HamJet::Drivers::HAL::EnablePWM( pwm.Channel, active );
    }
    PWMFlusher::RequestFlush( false );
}

void AVX3::PWMIndicator::SetLevel( uint16_t level, bool calibrated, bool ramped )
{
    for ( uint_fast8_t i = 0; i < _pwms.Count(); i++ )
    {
        PWM& pwm = *_pwms.Item(i);
        auto targetLevel = ( _indicationIsEnabled || _alwaysEnabled ) ? ( calibrated ? CalibrateLevel( level, pwm.CalibratedLevelMax, pwm.CalibratedLevelMin )
                                                                                     : level )
                                                                      : 0u;
        // If we have to start a new Ramp - we want to start it seamlessly from the current position of any existing one...
        pwm.CurrentLevel = pwm.Ramp.Update( pwm.Ramp.Value(), targetLevel, ramped );
        HamJet::Drivers::HAL::SetPWMDutyCycle( pwm.Channel, pwm.CurrentLevel );
    }
    PWMFlusher::RequestFlush( false );
}

void AVX3::PWMIndicator::TickRamp()
{
    bool anyRamping = false;
    for ( uint_fast8_t i = 0; i < _pwms.Count(); i++ )
    {
        PWM& pwm = *_pwms.Item(i);
        auto level = pwm.Ramp.Value();
        if ( level != pwm.CurrentLevel )
        {
            pwm.CurrentLevel = level;
            HamJet::Drivers::HAL::SetPWMDutyCycle( pwm.Channel, pwm.CurrentLevel );
            anyRamping = true;
        }
    }
    if ( anyRamping )
    {
        PWMFlusher::RequestFlush( false );
    }
}
