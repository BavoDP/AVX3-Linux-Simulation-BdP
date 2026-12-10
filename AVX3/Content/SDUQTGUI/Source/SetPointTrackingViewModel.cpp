/// The ViewModel for the SetPointTracking screen.
///

#include "SetPointTrackingViewModel.h"
#include "IPCServer.h"
#include <qmath.h>

using namespace AVX3;
using SDUGUITypes::GPSState;
using SDUGUITypes::SetPointTrackingZoom;
using SDUGUITypes::ControlModeAndAction;
using HamJet::Protocols::GUIProtocol::IPCResult;

SetPointTrackingViewModel::SetPointTrackingViewModel()
    :
    _gpsState( GPSState::NoFix ),
    _mode( ControlModeAndAction::ThrustManoeuvring ),
    _angle( 0 * _AngleScale ),
    _surge( 0 * _DistanceScale ),
    _sway( 0 * _DistanceScale ),
    _gain( 0 ),
    _zoom( SetPointTrackingZoom::Coarse ),
    _seaRadius( 0.0f ),
    _invertVessel( 0 )
{
    RecalculateZoom();
    IPCServer::RegisterViewModel( "setpoint", this );
}

void SetPointTrackingViewModel::RecalculateZoom()
{
    // Both are now the same radius, but this has been left in to avoid having to change
    // the SDUDisplay, and to allow an easy reversal if required
    switch ( _zoom )
    {
    case SetPointTrackingZoom::Coarse:
        _seaRadius = 15.0f;
        break;
    case SetPointTrackingZoom::Fine:
    default:
        _seaRadius = 15.0f;
        break;
    }
    emit seaRadiusChanged();
}

IPCResult SetPointTrackingViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "gpsState" ) == 0 )
    {
        result = PopulateEnum( _gpsState, value, GPSState::Count, changed );
        if ( changed )
        {
            emit gpsStateChanged();
        }
    }
    else if ( strcmp( attrib, "mode" ) == 0 )
    {
        result = PopulateEnum( _mode, value, SDUGUITypes::ControlModeAndAction::Count, changed );
        if ( changed )
        {
            emit modeChanged();
        }
    }
    else if ( strcmp( attrib, "angle" ) == 0 )
    {
        result = PopulateInt( _angle, value, changed );
        if ( changed )
        {
            emit angleChanged();
        }
    }
    else if ( strcmp( attrib, "surge" ) == 0 )
    {
        result = PopulateInt( _surge, value, changed );
        if ( changed )
        {
            emit surgeChanged();
        }
    }
    else if ( strcmp( attrib, "sway" ) == 0 )
    {
        result = PopulateInt( _sway, value, changed );
        if ( changed )
        {
            emit swayChanged();
        }
    }
    else if ( strcmp( attrib, "gain" ) == 0 )
    {
        result = PopulateInt( _gain, value, changed );
        if ( changed )
        {
            emit gainChanged();
        }
    }
    else if ( strcmp( attrib, "zoom" ) == 0 )
    {
        result = PopulateEnum( _zoom, value, SetPointTrackingZoom::Count, changed );
        if ( changed )
        {
            RecalculateZoom();
        }
    }
    else if ( strcmp( attrib, "invertVessel" ) == 0 )
    {
        result = PopulateInt( _invertVessel, value, changed );
        if ( changed )
        {
            emit invertVesselChanged();
        }
    }
    else
    {
    }

    return result;
}
