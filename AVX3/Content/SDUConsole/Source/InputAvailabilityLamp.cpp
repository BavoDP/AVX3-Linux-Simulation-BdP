/// Manages the Input Availability Indicators for an SDU: An array of Softkey availability indicators and a navigation availability indicator
/// Its purpose is to show the Backup Availability state.
///
/// Consists of an array of adjustable indicators, and a separate adjustable indicator.
/// It has been written to use the SDU button mapping so it can determine which softkey buttons correspond to which
/// function
///

// Includes
#include "InputAvailabilityLamp.h"
#include "LampTester.h"
#include "IlluminationManager.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "AVX3Types/Types.h"

using namespace AVX3;
using namespace HamJet::Types;

// Defines

// Types

// External data

// Local data
Indicator* InputAvailabilityLamp::_pnavUpIndicator = nullptr;
Indicator* InputAvailabilityLamp::_pnavSelectIndicator = nullptr;
Indicator* InputAvailabilityLamp::_pnavDownIndicator = nullptr;
Indicator* InputAvailabilityLamp::_psoftButtonIndicator[SoftButtonCount] = { nullptr, nullptr, nullptr, nullptr, nullptr };

bool InputAvailabilityLamp::_navUpIsAvailable = false;
bool InputAvailabilityLamp::_navSelectIsAvailable = false;
bool InputAvailabilityLamp::_navDownIsAvailable = false;
bool InputAvailabilityLamp::_softButtonIsAvailable[SoftButtonCount] = { false, false, false, false, false };

void InputAvailabilityLamp::Init( AdjustableIndicator& navigationUpAvailabilityIndicator,
                                  AdjustableIndicator& navigationSelectAvailabilityIndicator,
                                  AdjustableIndicator& navigationDownAvailabilityIndicator,
                                  AdjustableIndicator* (&softkeyAvailabilityIndicators)[SoftButtonCount] )
{

    LampTester::AddIndicator( navigationUpAvailabilityIndicator );
    IlluminationManager::AddIndicator( navigationUpAvailabilityIndicator );

    LampTester::AddIndicator( navigationSelectAvailabilityIndicator );
    IlluminationManager::AddIndicator( navigationSelectAvailabilityIndicator );

    LampTester::AddIndicator( navigationDownAvailabilityIndicator );
    IlluminationManager::AddIndicator( navigationDownAvailabilityIndicator );


    _pnavUpIndicator = &navigationUpAvailabilityIndicator;
    _pnavSelectIndicator = &navigationSelectAvailabilityIndicator;
    _pnavDownIndicator = &navigationDownAvailabilityIndicator;


    for ( uint32_t i = 0; i < SoftButtonCount; i++ )
    {
        if ( softkeyAvailabilityIndicators[i] != nullptr )
        {
            LampTester::AddIndicator( *softkeyAvailabilityIndicators[i] );
            IlluminationManager::AddIndicator( *softkeyAvailabilityIndicators[i] );
            _psoftButtonIndicator[i] = softkeyAvailabilityIndicators[i];
        }
    }
}

void InputAvailabilityLamp::Tick()
{
    if ( !LampTester::TestInProgress() )
    {
        TickBinary();
    }
}

void InputAvailabilityLamp::SetNavigateUpAvailable( bool available )
{
    _navUpIsAvailable = available;
}

void InputAvailabilityLamp::SetNavigateSelectAvailable( bool available )
{
    _navSelectIsAvailable = available;
}

void InputAvailabilityLamp::SetNavigateDownAvailable( bool available )
{
    _navDownIsAvailable = available;
}

void InputAvailabilityLamp::SetSoftButtonIsAvailable( uint32_t index, bool available )
{
    if ( index >= SoftButtonCount )
    {
        _DEBUG_ASSERT_( false );
    }
    else
    {
        _softButtonIsAvailable[index] = available;
    }
}

void InputAvailabilityLamp::TickBinary()
{
    if ( _pnavUpIndicator != nullptr )
    {
        _pnavUpIndicator->SetState( _navUpIsAvailable );
    }

    if ( _pnavSelectIndicator != nullptr )
    {
        _pnavSelectIndicator->SetState( _navSelectIsAvailable );
    }

    if ( _pnavDownIndicator != nullptr )
    {
        _pnavDownIndicator->SetState( _navDownIsAvailable );
    }

    for ( uint32_t i = 0; i < SoftButtonCount; i++ )
    {
        if ( _psoftButtonIndicator[i] != nullptr )
        {
            _psoftButtonIndicator[i]->SetState( _softButtonIsAvailable[i] );
        }
    }
}
