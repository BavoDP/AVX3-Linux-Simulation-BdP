/// The class of View Models for the StandardControlSet Screen
///
/// @file   StandardControlSetViewModel.h
///

#include "StandardControlSetViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

StandardControlSetViewModel::StandardControlSetViewModel( const char* pname )
    :
    _steering( INT8_MAX ),
    _reverse0( INT8_MAX ),
    _reverse1( INT8_MAX ),
    _throttle0( INT8_MAX ),
    _throttle1( INT8_MAX ),
    _leverType( SDUGUITypes::LeverType::Unknown ),
     _mixedLeverOrientation( SDUGUITypes::MixedLeverOrientation::Unknown ),
    _combined0( INT8_MAX ),
    _combined1( INT8_MAX )
{
    IPCServer::RegisterViewModel( pname, this );
}

IPCResult StandardControlSetViewModel::Populate( int32_t argc, char* argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "steering" ) == 0 )
    {
        result = PopulateInt( _steering, value, changed );
        if ( changed )
        {
            emit steeringChanged();
        }
    }
    else if ( strcmp( attrib, "reverse_0" ) == 0 )
    {
        result = PopulateInt( _reverse0, value, changed );
        if ( changed )
        {
            emit reverse0Changed();
        }
    }
    else if ( strcmp( attrib, "reverse_1" ) == 0 )
    {
        result = PopulateInt( _reverse1, value, changed );
        if ( changed )
        {
            emit reverse1Changed();
        }
    }
    else if ( strcmp( attrib, "throttle_0" ) == 0 )
    {
        result = PopulateInt( _throttle0, value, changed );
        if ( changed )
        {
            emit throttle0Changed();
        }
    }
    else if ( strcmp( attrib, "throttle_1" ) == 0 )
    {
        result = PopulateInt( _throttle1, value, changed );
        if ( changed )
        {
            emit throttle1Changed();
        }
    }
    else if ( strcmp( attrib, "leverType" ) == 0 )
    {
        result = PopulateEnum( _leverType, value, SDUGUITypes::LeverType::Count, changed );
        if ( changed )
        {
            emit leverTypeChanged();
        }
    }
    else if ( strcmp( attrib, "mixedLeverOrientation" ) == 0 )
    {
        result = PopulateEnum( _mixedLeverOrientation, value, SDUGUITypes::MixedLeverOrientation::Count, changed );
        if ( changed )
        {
            emit leverOrientationChanged();
        }
    }
    else if ( strcmp( attrib, "combined_0" ) == 0 )
    {
        result = PopulateInt( _combined0, value, changed );
        if ( changed )
        {
            emit combined0Changed();
        }
    }
    else if ( strcmp( attrib, "combined_1" ) == 0 )
    {
        result = PopulateInt( _combined1, value, changed );
        if ( changed )
        {
            emit combined1Changed();
        }
    }
    else
    {
    }
    return result;
}
