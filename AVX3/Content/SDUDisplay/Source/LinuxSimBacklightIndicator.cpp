/// The Linux Simulation stub implementation of an adjustable indicator that controls the Backlight.
///

// Includes
#include "BacklightIndicator.h"
#include "HJConsoleApp/Configuration.h"
#include "HamRTime/Diagnostics/Trace.h"
#include <cstdio>
#include <fstream>

using namespace AVX3;
using namespace HamJet::RTE::Diagnostics;


// Local Functions
BacklightIndicator::BacklightIndicator() :
    // It is not possible to turn off the Backlight (although this is actually managed elsewhere - see SetState() and SetLevel() overrides)
    AdjustableIndicator( true ),
    // Set the current level to an out of range value so that the first SetLevel always counts as a change.
    _currentLevel( BacklightLevel::BacklightLevelCount )
{ }


void BacklightIndicator::SetLevel( uint16_t level, bool calibrated, bool ramped )
{
    (void)calibrated;
    (void)ramped;
}
