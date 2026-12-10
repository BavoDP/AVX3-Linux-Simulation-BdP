/// An Indicator is defined as any system element that has two states (Active and Inactive) that indicates some
/// attribute of system state to an operator.
///
/// For example: an Indicator may be a single LED, or a Beeper, or a group of LEDs (as long as they all turn on and
/// off together).
///
/// An Adjustable Indicator is an Indicator that can adjust its output level (go brighter/dimmer, or louder/quieter).
/// It has an extra state variable describing the level of the output. For example, LED brightness or Buzzer volume.
///
/// A Flashable Indicator is an Indicator that can flash (toggle on and off).
/// A Flashable Indicator does not inherit from Indicator. It wraps an Indicator and provides flashing functionality.
///

// Includes
#include "Indicator.h"

using namespace HamJet::RTE;


namespace AVX3
{
    // Class Implementation

    // Systems sez: Start with Indication OFF and wait until we know it's safe to turn ON.
    // It is safe to turn ON when:
    //  - we hit a Critical Fault (we really want to indicate this), OR
    //  - we fail to load a Node Record (un-configured), OR
    //  - our (trusted) Leader tells us we can turn ON, OR
    //  - we cannot find a (trusted) Leader (after a timeout).
    bool Indicator::_indicationIsEnabled = false;

    Patterns::Function<void> Indicator::_enableAtStartupCallback( &Indicator::StartupGraceTimeHasExpired );
    Timing::Timer Indicator::_enableAtStartupTimer( _enableAtStartupCallback );


    void Indicator::HandleOperatingConditionChanged( const OperatingConditionSTM* psignallingSTM,
                                                     OperatingConditionSTM::State previous,
                                                     OperatingConditionSTM::State current )
    {
        // NOTE: These conditions are mutually exclusive - we can't have 'previous' == "Idle" AND current == "Critical Fault"
        // The if / else if / else is purely to make this more obvious and save time by not checking for the second condition if the first is true.

        if ( previous == OperatingConditionSTM::State::Init )
        {
            // H/W Initialised - start the Timer...
            _enableAtStartupTimer.StartOneShot( _StartupGraceTimeout );
        }
        else if ( current == OperatingConditionSTM::State::NonFunctionalWithCriticalFaults )
        {
            // Critical Fault encountered - stop the Timer and turn on Indication so the Status LEDs work...
            EnableIndication( true );
        }
        else
        {

        }
    }

    void Indicator::StartupGraceTimeHasExpired()
    {
        // Couldn't find anything to tell us what to do about Indication - default to ON...
        EnableIndication( true );
    }


    // Global Mask that cycles through the bits of the Patterns for Flashable Indicators.
    uint16_t FlashableIndicator::_currentBit = 0x001;

    FlashableIndicator::FlashableIndicator() :
        _pindicator( nullptr ),
        _currentPattern( FlashPattern::Off )
    {
        const bool added = Flashers().Add( *this );
        _DEBUG_ASSERT_INFO_( added, "ERROR: You're gonna need a bigger boat - for all them FlashableIndicators!" );
    }

    FlashableIndicator::FlashableIndicator( Indicator& indicator ) :
        _pindicator( &indicator ),
        _currentPattern( FlashPattern::Off )
    {
        const bool added = Flashers().Add( *this );
        _DEBUG_ASSERT_INFO_( added, "ERROR: You're gonna need a bigger boat - for all them FlashableIndicators!" );
    }

    void FlashableIndicator::TickPattern( uint_fast16_t patternMask )
    {
        if ( _pindicator != nullptr )
        {
            // We use 'Set()' with NO LOCK so that this can be overridden by things such as Lamp Test...
            _pindicator->Set( ( _currentPattern & patternMask ) != 0u );
        }
    }

    void FlashableIndicator::TickAll()
    {
        if ( _currentBit > FlashPattern::On )
        {
            _currentBit = 0x001;
        }
        for ( auto indicator : Flashers() )
        {
            indicator.Item().TickPattern( _currentBit );
        }
        _currentBit <<= 1;
    }

}
// namespace AVX3
