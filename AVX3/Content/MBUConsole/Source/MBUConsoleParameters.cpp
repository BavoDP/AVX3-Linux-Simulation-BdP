/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#include "MBUConsoleParameters.h"
#include "MBUConsole.h"

using namespace AVX3;
using namespace HamJet::Types;

DataItem<bool> MBUConsoleParameters::_gainInputsAreFitted( true );
DataItem<bool> MBUConsoleParameters::_thrustHoldModeInputIsFitted( true );
DataItem<bool> MBUConsoleParameters::_virtualAnchorInputIsFitted( false );
DataItem<bool> MBUConsoleParameters::_stationKeepingInputIsFitted( false );
DataItem<bool> MBUConsoleParameters::_surgeAndSwayInputsAreInverted( false );

void MBUConsoleParameters::Init()
{
    if ( MBUConsole::NodeRecordExists() )
    {
        _gainInputsAreFitted.Set( MBUConsole::Configuration().Local.GainInputsAreFitted );
        _thrustHoldModeInputIsFitted.Set( MBUConsole::Configuration().Local.ThrustHoldModeInputIsFitted );
        _virtualAnchorInputIsFitted.Set( MBUConsole::Configuration().Local.VirtualAnchorModeInputIsFitted );
        _stationKeepingInputIsFitted.Set( MBUConsole::Configuration().Local.StationKeepingModeInputIsFitted );
        _surgeAndSwayInputsAreInverted.Set( MBUConsole::Configuration().Local.SurgeAndSwayInputsAreInverted );
    }
    else
    {
        _gainInputsAreFitted.ResetToDefault();
        _thrustHoldModeInputIsFitted.ResetToDefault();
        _virtualAnchorInputIsFitted.ResetToDefault();
        _stationKeepingInputIsFitted.ResetToDefault();
        _surgeAndSwayInputsAreInverted.ResetToDefault();
    }
    NewParametersLoaded();
}

bool MBUConsoleParameters::GainInputsAreFitted()
{
    return _gainInputsAreFitted.Value();
}

bool MBUConsoleParameters::ThrustHoldModeInputIsFitted()
{
    return _thrustHoldModeInputIsFitted.Value();
}

bool MBUConsoleParameters::VirtualAnchorInputIsFitted()
{
    return _virtualAnchorInputIsFitted.Value();
}

bool MBUConsoleParameters::StationKeepingInputIsFitted()
{
    return _stationKeepingInputIsFitted.Value();
}

bool MBUConsoleParameters::SurgeAndSwayInputsAreInverted()
{
    return _surgeAndSwayInputsAreInverted.Value();
}