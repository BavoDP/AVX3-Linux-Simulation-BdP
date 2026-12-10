/// The ViewModel for the Virtual Anchor screen.
///

#include "VirtualAnchorViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using SDUGUITypes::GPSState;
using SDUGUITypes::ControlModeAndAction;
using HamJet::Protocols::GUIProtocol::IPCResult;

VirtualAnchorViewModel::VirtualAnchorViewModel()
    :
    _gpsState( GPSState::NoFix ),
    _mode( ControlModeAndAction::VirtualAnchorHold ),
    _angle( 0 * _AngleScale ),
    _distance( 0 * _DistanceScale ),
    _gain( 0 ),
    _invertVessel( 0 )
{
    IPCServer::RegisterViewModel( "anchor", this );
}

IPCResult VirtualAnchorViewModel::Populate( int32_t argc, char *argv[] )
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
    else if ( strcmp( attrib, "distance" ) == 0 )
    {
        result = PopulateInt( _distance, value, changed );
        if ( changed )
        {
            emit distanceChanged();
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
