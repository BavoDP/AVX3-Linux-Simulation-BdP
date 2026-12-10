/// The Support Operation to wait for network exit boot

// Includes
#include "WaitForNetworkExitBoot.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Diagnostics;

// Class Implementation
WaitForNetworkExitBoot::WaitForNetworkExitBoot():
    _waitTimer( _WaitTime )
{
    Trace::WriteLine( __FUNCTION__ );
}

WaitForNetworkExitBoot::~WaitForNetworkExitBoot()
{
    Trace::WriteLine( __FUNCTION__ );
}

PercentageShort WaitForNetworkExitBoot::Poll()
{
    return Progress( _WaitTime - _waitTimer.Remaining(), _WaitTime );
}
