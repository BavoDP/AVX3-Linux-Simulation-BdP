/// Class that models the Standard Control Set screens
///

// Includes
#include "StandardControlSetScreenViewModel.h"

#include "SDUDisplayParameters.h"

using namespace AVX3;

// Class Implementation

StandardControlSetScreenViewModel::StandardControlSetScreenViewModel() :
    _swapReverseThrottle( "standardcontrolsetscreen", "swapReverseThrottle", static_cast<uint8_t>( false ) )
{}

void StandardControlSetScreenViewModel::Refresh()
{
    _swapReverseThrottle.SetValue( static_cast<uint8_t>( SDUDisplayParameters::ReverseAndThrottleAreSwapped() ) );

    _swapReverseThrottle.NotifyChanged();
}
