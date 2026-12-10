/// Class that models the status of Advanced Controls for display on the GUI
///

// Includes
#include "VesselViewModel.h"

#include "SDUDisplayParameters.h"

using namespace AVX3;

// Class Implementation

VesselViewModel::VesselViewModel( const char* pname ) :
    _invertVessel( pname, "invertVessel", static_cast<uint8_t>( false ) )
{}

void VesselViewModel::Refresh()
{
    _invertVessel.SetValue( static_cast<uint8_t>( SDUDisplayParameters::VesselDisplayOrientationIsInverted() ) );
    _invertVessel.NotifyChanged();
}
