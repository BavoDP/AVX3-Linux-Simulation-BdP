/// A static class to manage the Illumination of Adjustable Indicators on behalf of other Lamp classes.
/// Lamps should add their Indicators on Initialisation, and hand over control of Illumination to this class.
/// It is recommended that classes that wish to hand over control in this way take or create an AdjustableIndicator
/// on Initialisation, but then only store it as a pointer to an Indicator if at all possible.
/// This will avoid any clashes between those classes and this one.
///

// Includes
#include "IlluminationManager.h"
#include "PWMFlusher.h"
#include "Node.h"

#include "AVX3Types/Types.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using HamJet::Types::IsValid;
using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Math;
using HamJet::RTE::Collections::Array;
using HamJet::RTE::Collections::ReferenceVector;


// Local data
ReferenceVector<AdjustableIndicator, IlluminationManager::_MaxIndicatorCount> IlluminationManager::_indicators;

const IlluminationLevel IlluminationManager::_DefaultLevel = IlluminationLevel::Maximum;
// From Systems Team: Initial level should be off, if the illumination is unknown then so is the state and nothing should be shown.
IlluminationLevel IlluminationManager::_level = 0;
ExpiryTimer IlluminationManager::_levelExpiry;


// Class Implementation
void IlluminationManager::Init()
{
    // Illumination behaviour:
    //  * Start off
    //  * If a trusted illumination level is received, action it straight away
    //  * If no trusted illumination levels are received after a timeout use Maximum*
    //    (this allows indication to be shown on a foreign node)
    // PENDING: If Illumination parameter allows off then DON'T use Maximum.
    //          This is often set by military at night who cannot have ANY
    //          light sources! A resetting node must not illuminate in this case!
    // PENDING:-NVIS:(WLF:) - I have made a longer grace period at Startup??? Is that all #8590 needs???
    _levelExpiry.Start( _LevelStartupGraceTimeout );

    // Call flush this first time only to make sure the initial value sticks
    PWMFlusher::RequestFlush( true );
}

void IlluminationManager::Tick()
{
    // IMPORTANT: PENDING: NCF: When 'Off' Illumination parameter is supported then check for that
    // before using the Default level.
    if ( _levelExpiry.IsExpired() )
    {
        SetToDefault();
    }
    else
    {
        for ( auto& iterator : _indicators )
        {
            iterator.Item().TickRamp();
        }
    }
}

void IlluminationManager::HandleNodeRecordLoaded()
{
    if ( !Node::NodeRecordExists() )
    {
        // We have NO Node Record - we will not be trusting ANYONE.
        // Set to Default (REALLY bright) so those things that need to light Indicators can (i.e. for toggling CAN Terminators etc.)...
        SetToDefault();
    }
}


void IlluminationManager::AddIndicators( const Array<AdjustableIndicator*>& indicators )
{
    // Add a series of Indicators to our list by calling AddIndicator()
    for ( auto pindicator : indicators )
    {
        if ( pindicator != nullptr )
        {
            AddIndicator( *pindicator );
        }
    }
}

void IlluminationManager::AddIndicator( AdjustableIndicator& indicator, bool setLevel /*=true*/ )
{
    // Add the indicator to our list. If there are too many it will TRACE ASSERT.
    _indicators.Add( indicator );
    indicator.Init();
    if ( setLevel )
    {
        SetIndicatorLevel( indicator );
    }
}

void IlluminationManager::SetLevel( IlluminationLevel level )
{
    // NOTE that we accept ALL levels - even invalid ones (which includes "Not Fitted" for this type).
    // However an invalid level will result in ALL Indicators being set to absolute '0' with NO RAMP!
    // See SetIndicatorLevel()
    _level = level;

    for ( const auto& iterator : _indicators )
    {
        SetIndicatorLevel( iterator.Item() );
    }

    _levelExpiry.Start( _LevelExpiryTimeout );

    // Note we don't call FlushPWM
    // For Console PWM Indicators there is always something else driving its state that is already doing the flush.
    // For the SDUDisplay Backlight it doesn't need flushing
}

void IlluminationManager::SetIndicatorLevel( AdjustableIndicator& indicator )
{
    if ( IsValid( _level ) )
    {
        // Map max to max or otherwise take the square.
        // This maps maximum to maximum, minimum to minimum and first-step to first-step
        if ( _level == IlluminationLevel::Dazzling )
        {
            indicator.SetLevel( UINT16_MAX, false, true );
        }
        else if ( _level == IlluminationLevel::Maximum )
        {
            indicator.SetLevel( UINT16_MAX, true, true );
        }
        else
        {
            static_assert( IlluminationLevel::Maximum <= UINT8_MAX,
                           "Illumination Manager expects Illumination Level Maximum to be UINT8_MAX or less" );
            indicator.SetLevel( Square( (uint16_t)_level ), true, true );
        }
    }
    else
    {
        indicator.SetLevel( 0, false, false );
    }
}
