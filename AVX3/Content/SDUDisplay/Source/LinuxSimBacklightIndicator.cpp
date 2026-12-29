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
{ }


void BacklightIndicator::SetLevel( uint16_t level, bool calibrated, bool ramped )
{
    (void)calibrated;
    (void)ramped;
}
