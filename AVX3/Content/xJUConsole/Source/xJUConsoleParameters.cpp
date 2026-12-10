/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#include "xJUConsoleParameters.h"
#include "xJUConsole.h"

using namespace AVX3;
using namespace HamJet::Types;

DataItem<bool> xJUConsoleParameters::_virtualAnchorInputIsFitted( false );
DataItem<bool> xJUConsoleParameters::_stationKeepingInputIsFitted( false );
DataItem<bool> xJUConsoleParameters::_surgeInputIsInverted( false );
DataItem<bool> xJUConsoleParameters::_swayInputIsInverted( false );
DataItem<bool> xJUConsoleParameters::_yawInputIsInverted( false );

void xJUConsoleParameters::Init()
{
    if ( xJUConsole::NodeRecordExists() )
    {
        _virtualAnchorInputIsFitted.Set( xJUConsole::Configuration().Local.VirtualAnchorModeInputIsFitted );
        _stationKeepingInputIsFitted.Set( xJUConsole::Configuration().Local.StationKeepingModeInputIsFitted );
        _surgeInputIsInverted.Set( xJUConsole::Configuration().Local.SurgeInputIsInverted );
        _swayInputIsInverted.Set( xJUConsole::Configuration().Local.SwayInputIsInverted );
        _yawInputIsInverted.Set( xJUConsole::Configuration().Local.YawInputIsInverted );
    }
    else
    {
        _virtualAnchorInputIsFitted.ResetToDefault();
        _stationKeepingInputIsFitted.ResetToDefault();
        _surgeInputIsInverted.ResetToDefault();
        _swayInputIsInverted.ResetToDefault();
        _yawInputIsInverted.ResetToDefault();
    }
    NewParametersLoaded();
}

bool xJUConsoleParameters::VirtualAnchorInputIsFitted()
{
    return _virtualAnchorInputIsFitted.Value();
}

bool xJUConsoleParameters::StationKeepingInputIsFitted()
{
    return _stationKeepingInputIsFitted.Value();
}

bool xJUConsoleParameters::SurgeInputIsInverted()
{
    return _surgeInputIsInverted.Value();
}

bool xJUConsoleParameters::SwayInputIsInverted()
{
    return _swayInputIsInverted.Value();
}

bool xJUConsoleParameters::YawInputIsInverted()
{
    return _yawInputIsInverted.Value();
}
