/// The ViewModel for the Propulsion Line Mode Screen
///

#include "PropulsionLineViewModel.h"
#include "IPCServer.h"
#include "string.h"

using HamJet::Protocols::GUIProtocol::IPCResult;
using AVX3::PropulsionLineViewModel;
using SDUGUITypes::PropulsionLineMode;
using SDUGUITypes::JetRole;
using SDUGUITypes::JETfighterStatus;


PropulsionLineViewModel::PropulsionLineViewModel() :
    _count( 0 ),
    _message( "" ),
    _showMessage( false ),
    _invertVessel( false )
{
    IPCServer::RegisterViewModel( "pline", this );

    for ( uint32_t i = 0; i < _MaximumPropulsionLines; i++ )
    {
        _propulsionLineMode.append( (int) PropulsionLineMode::NotFitted );
        _engineLocal.append( false );
        _electricMachineLocal.append( false );
        _hybridFault.append( false );
        _jetFighterStatus.append( (int)JETfighterStatus::NotFitted );
        _role.append( (int)JetRole::Normal );
        _nextMode.append( (int)PropulsionLineMode::NotFitted );
    }
}

IPCResult PropulsionLineViewModel::Populate( int32_t argc, char* argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    uint32_t index;
    if ( strcmp( attrib, "invertVessel" ) == 0 )
    {
        result = PopulateBool( _invertVessel, value, changed );
        if ( changed )
        {
            emit invertVesselChanged();
        }
    }
    else if ( strcmp( attrib, "message" ) == 0 )
    {
        result = PopulateQString( _message, value, changed );
        if ( changed )
        {
            emit messageChanged();

            bool showMessage = _message.length() > 0;
            if ( showMessage != _showMessage )
            {
                _showMessage = showMessage;
                emit showMessageChanged();
            }
        }
    }
    else if ( ( sscanf( attrib, "engineLocal_%u", &index ) == 1 ) &&
              ( index < _MaximumPropulsionLines ) )
    {
        result = PopulateBool( _engineLocal[index], value, changed );
        if ( changed )
        {
            emit engineLocalChanged();
        }
    }
    else if ( ( sscanf( attrib, "electricMachineLocal_%u", &index ) == 1 ) &&
              ( index < _MaximumPropulsionLines ) )
    {
        result = PopulateBool( _electricMachineLocal[index], value, changed );
        if ( changed )
        {
            emit electricMachineLocalChanged();
        }
    }
    else if ( ( sscanf( attrib, "pline_%u", &index ) == 1 ) &&
              ( index < _MaximumPropulsionLines ) )
    {
        result = PopulateEnum( (PropulsionLineMode&) _propulsionLineMode[index], value, PropulsionLineMode::Count, changed );
        if ( changed )
        {
            ReevaluateCount();
            emit propulsionLineModeChanged();
        }
    }
    else if ( ( sscanf( attrib, "fifi_%u", &index ) == 1 ) &&
              ( index < _MaximumPropulsionLines ) )
    {
        result = PopulateEnum( (JETfighterStatus&)_jetFighterStatus[index], value, JETfighterStatus::Count, changed );
        if ( changed )
        {
            emit jetFighterStatusChanged();
        }
    }
    else if ( ( sscanf( attrib, "role_%u", &index ) == 1 ) &&
              ( index < _MaximumPropulsionLines ) )
    {
        result = PopulateEnum( (JetRole&) _role[index], value, JetRole::Count, changed );
        if ( changed )
        {
            emit roleChanged();
        }
    }
    else if ( ( sscanf( attrib, "nextMode_%u", &index ) == 1 ) &&
              ( index < _MaximumPropulsionLines ) )
    {
        result = PopulateEnum( (PropulsionLineMode&)_nextMode[index], value, PropulsionLineMode::Count, changed );
        if (changed)
        {
            emit nextModeChanged();
        }
    }
    else if ( ( sscanf( attrib, "hybridFault_%u", &index ) == 1 ) &&
              ( index < _MaximumPropulsionLines ) )
    {
        result = PopulateBool( _hybridFault[index], value, changed );
        if ( changed )
        {
            emit hybridFaultChanged();
        }
    }

    return result;
}

void PropulsionLineViewModel::ReevaluateCount()
{
    int32_t priorCount = _count;
    _count = 0;

    for ( uint32_t i = 0; i < _MaximumPropulsionLines; i++ )
    {
        if ( _propulsionLineMode[i] != (int) PropulsionLineMode::NotFitted )
        {
            _count++;
        }
    }

    if ( _count != priorCount )
    {
        emit countChanged();
    }
}
