/// The ViewModel for the NTU CAN Termination Settings
///

#include "NTUCANTerminationViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

NTUCANTerminationViewModel::NTUCANTerminationViewModel()
    : _canTerminationSetting( "ntu_can_termination_setting")
{
    IPCServer::RegisterViewModel( "ntu_can_termination", this);
}
IPCResult NTUCANTerminationViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "ntusVisible" ) == 0 )
    {
        result = PopulateInt( _ntusVisible, value, changed );
        if ( changed )
        {
            emit ntusVisibleChanged();
        }
    }
    else if ( strcmp( attrib, "updating" ) == 0 )
    {
        result = PopulateInt( _updating, value, changed );
        if ( changed )
        {
            emit updatingChanged();
        }
    }
    else if( strcmp( attrib, "ntu0Label" ) == 0 )
    {
        result = PopulateQString( _ntu0Label, value, changed );
        if ( changed )
        {
            emit ntu0LabelChanged();
        }
    }
    else if( strcmp( attrib, "ntu0CANTerminationState" ) == 0 )
    {
        result = PopulateQString( _ntu0CANTerminationState, value, changed );
        if ( changed )
        {
            emit ntu0CANTerminationStateChanged();
        }
    }
    else if( strcmp( attrib, "ntu1Label" ) == 0 )
    {
        result = PopulateQString( _ntu1Label, value, changed );
        if ( changed )
        {
            emit ntu1LabelChanged();
        }
    }
    else if( strcmp( attrib, "ntu1CANTerminationState" ) == 0 )
    {
        result = PopulateQString( _ntu1CANTerminationState, value, changed );
        if ( changed )
        {
            emit ntu1CANTerminationStateChanged();
        }
    }
    else
    {
    }

    return result;
}
