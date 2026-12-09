/// The ViewModel for the Three-Axis Feedback Screen
///

#include "ThreeAxisFeedbackViewModel.h"
#include "IPCServer.h"

#include <QtMath>

using namespace AVX3;
using SDUGUITypes::GPSState;
using SDUGUITypes::ControlModeAndAction;
using HamJet::Protocols::GUIProtocol::IPCResult;

ThreeAxisFeedbackViewModel::ThreeAxisFeedbackViewModel()
    :
    _gpsState( GPSState::NotRelevant ),
    _mode( ControlModeAndAction::ThrustManoeuvring ),
    _yaw( 0 ),
    _magnitude( 0 ),
    _angle( 0 ),
    _gain( 0 ),
    _invertVessel( 0 ),
    _surge( 0 ),
    _sway( 0 )
{
    RecalculatePolarVector();
    IPCServer::RegisterViewModel( "threeaxisfeedback", this );
}

IPCResult ThreeAxisFeedbackViewModel::Populate( int32_t argc, char *argv[] )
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
        result = PopulateEnum( _mode, value, ControlModeAndAction::Count, changed );
        if ( changed )
        {
            emit modeChanged();
        }
    }
    else if ( strcmp( attrib, "surge" ) == 0 )
    {
        result = PopulateInt( _surge, value, changed );
        if ( changed )
        {
            RecalculatePolarVector();
        }
    }
    else if ( strcmp( attrib, "sway" ) == 0 )
    {
        result = PopulateInt( _sway, value, changed );
        if ( changed )
        {
            RecalculatePolarVector();
        }
    }
    else if ( strcmp( attrib, "yaw" ) == 0 )
    {
        result = PopulateInt( _yaw, value, changed );
        if ( changed )
        {
            emit yawChanged();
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
        // Unknown attribute - not handled
    }

    return result;
}

void AVX3::ThreeAxisFeedbackViewModel::RecalculatePolarVector()
{
    int magnitude = 0;
    int angle = 0;

    if ( ( _surge < -100 ) ||
         ( _surge > 100 ) ||
         ( _sway < -100 ) ||
         ( _sway > 100 ) )
    {
        magnitude = 0;
        angle = 0;
    }
    else
    {
        // Get magnitude relative to the maximum (100% surge and 100% sway is 141% magnitude)
        magnitude = qSqrt( qPow( _surge, 2 ) + qPow( _sway, 2 ) ) / 1.41f;
        angle = 90 - qRadiansToDegrees( qAtan2( _surge, _sway ) );

        if ( magnitude < _MagnitudeDeadbandPercent )
        {
            magnitude = 0;
        }
    }

    if ( magnitude != _magnitude )
    {
        _magnitude = magnitude;
        emit magnitudeChanged();
    }

    if ( angle != _angle )
    {
        _angle = angle;
        emit angleChanged();
    }
}
