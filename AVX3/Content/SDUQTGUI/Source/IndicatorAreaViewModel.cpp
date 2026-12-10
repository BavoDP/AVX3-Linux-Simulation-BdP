/// The ViewModel for the Indicator Area
///
/// @file   IndicatorArea.h
/// @date 30/04/2019
///

#include "IndicatorAreaViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using SDUGUITypes::InputType;
using SDUGUITypes::LockState;
using SDUGUITypes::JETfighterStatus;
using HamJet::Protocols::GUIProtocol::IPCResult;

IndicatorAreaViewModel::IndicatorAreaViewModel()
    :
    _showAlarm( 0 ),
    _showInControl( 0 ),
    _showThrottleShutdown( 0 ),
    _showBackupControl( 0 ),
    _showLocalControl( 0 ),
    _showEmergencyDisengage( 0 ),
    _inControlInputType( InputType::Unknown ),
    _lockState( LockState::NotLockable ),
    _jetFighterStatus( JETfighterStatus::NotFitted ),
    _inControlStationName( "" ),
    _directPropulsionPriority( 0 )
{
    IPCServer::RegisterViewModel( "indicator", this );
}

IPCResult IndicatorAreaViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "alarm" ) == 0 )
    {
        result = PopulateInt( _showAlarm, value, changed );
        if ( changed )
        {
            emit showAlarmChanged();
        }
    }
    else if (strcmp(attrib, "inputtype") == 0)
    {
        result = PopulateEnum( _inControlInputType, value, InputType::Count, changed );
        if ( changed )
        {
            emit inControlInputTypeChanged();
        }
    }
    else if ( strcmp( attrib, "lockState" ) == 0 )
    {
        result = PopulateEnum( _lockState, value, LockState::Count, changed );
        if ( changed )
        {
            emit lockStateChanged();
        }
    }
    else if ( strcmp( attrib, "incontrol" ) == 0 )
    {
        result = PopulateInt( _showInControl, value, changed );
        if ( changed )
        {
            emit showInControlChanged();
        }
    }
    else if ( strcmp( attrib, "backup" ) == 0 )
    {
        result = PopulateInt( _showBackupControl, value, changed );
        if ( changed )
        {
            emit showBackupControlChanged();
        }
    }
    else if ( strcmp( attrib, "localcontrol" ) == 0 )
    {
        result = PopulateInt( _showLocalControl, value, changed );
        if ( changed )
        {
            emit showLocalControlChanged();
        }
    }
    else if ( strcmp( attrib, "emergency" ) == 0 )
    {
        result = PopulateInt( _showEmergencyDisengage, value, changed );
        if ( changed )
        {
            emit showEmergencyDisengageChanged();
        }
    }
    else if ( strcmp( attrib, "lowrevs" ) == 0 )
    {
        result = PopulateInt( _showThrottleShutdown, value, changed );
        if ( changed )
        {
            emit showThrottleShutdownChanged();
        }
    }
    else if ( strcmp( attrib, "fifi" ) == 0 )
    {
        result = PopulateEnum( _jetFighterStatus, value, JETfighterStatus::Count, changed );
        if ( changed )
        {
            emit jetFighterStatusChanged();
        }
    }
    else if ( strcmp( attrib, "station" ) == 0 )
    {
        result = PopulateQString( _inControlStationName, value, changed );
        if ( changed )
        {
            emit inControlStationNameChanged();
        }
    }
    else if ( strcmp( attrib, "directPropulsionPriority" ) == 0 )
    {
        result = PopulateInt( _directPropulsionPriority, value, changed );
        if ( changed )
        {
            emit directPropulsionPriorityChanged();
        }
    }
    else
    {
    }

    return result;
}
