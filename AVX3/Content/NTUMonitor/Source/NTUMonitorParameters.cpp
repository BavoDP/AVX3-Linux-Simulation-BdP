/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///
/// @file   NTUMonitorParameters.cpp
/// @date   01/03/19
///

#include "NTUMonitorParameters.h"
#include "NTUMonitor.h"

using namespace AVX3;
using namespace HamJet::Types;

DataItem<HJTypes::Discrete> NTUMonitorParameters::_canTermination( HJTypes::Discrete::NotFitted );

void NTUMonitorParameters::Init()
{
    if ( NTUMonitor::NodeRecordExists() )
    {
        _canTermination.Set( NTUMonitor::Configuration().Local.CANTermination );
    }
    else
    {
        _canTermination.ResetToDefault();
    }
    NewParametersLoaded();
}

HJTypes::Discrete NTUMonitorParameters::CANTermination()
{
    return _canTermination.Value();
}
