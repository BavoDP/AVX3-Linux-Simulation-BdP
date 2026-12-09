/// The ViewModel for the Heading And Velocity screen.
///

#include "HeadingAndVelocityViewModel.h"
#include "IPCServer.h"
#include <qmath.h>

using namespace AVX3;
using SDUGUITypes::GPSState;
using SDUGUITypes::ControlModeAndAction;
using HamJet::Protocols::GUIProtocol::IPCResult;

HeadingAndVelocityViewModel::HeadingAndVelocityViewModel() :
    _gpsState( GPSState::NoFix ),
    _mode( ControlModeAndAction::HeadingAndVelocityManoeuvring ),
    _headingError( 0 * _HeadingErrorScale ),
    _heading( 0 * _HeadingScale ),
    _velocity( 0 * _VelocityScale ),
    _invertVessel( 0 )
{
    IPCServer::RegisterViewModel( "headingandvelocity", this );
}


IPCResult HeadingAndVelocityViewModel::Populate( int32_t argc, char *argv[] )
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
    else if ( strcmp( attrib, "heading" ) == 0 )
    {
        result = PopulateInt( _heading, value, changed );
        if ( changed )
        {
            emit headingChanged();
        }
    }
    else if ( strcmp( attrib, "headingError" ) == 0 )
    {
        result = PopulateInt( _headingError, value, changed );
        if ( changed )
        {
            emit headingErrorChanged();
        }
    }
    else if ( strcmp( attrib, "velocity" ) == 0 )
    {
        result = PopulateInt( _velocity, value, changed );
        if ( changed )
        {
            emit velocityChanged();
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
