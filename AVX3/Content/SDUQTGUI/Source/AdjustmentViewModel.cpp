/// The ViewModel for the currently adjusting Adjustment
///
/// @file   AdjustmentViewModel.h
///

#include "AdjustmentViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using SDUGUITypes::AdjustmentType;
using HamJet::Protocols::GUIProtocol::IPCResult;

AdjustmentViewModel::AdjustmentViewModel()
    :
    _title( "" ),
    _type( AdjustmentType::Unknown ),
    _value( INT8_MAX ),
    _text( "" ),
    _plusText( "" ),
    _minusText( "" )
{
    IPCServer::RegisterViewModel( "adjustment", this );
}

IPCResult AdjustmentViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "title" ) == 0 )
    {
        result = PopulateQString( _title, value, changed );
        if ( changed )
        {
            emit titleChanged();
        }
    }
    else if ( strcmp( attrib, "type" ) == 0 )
    {
        result = PopulateEnum( _type, value, AdjustmentType::Count, changed );
        if ( changed )
        {
            emit typeChanged();
        }
    }
    else if ( strcmp( attrib, "value" ) == 0 )
    {
        result = PopulateInt( _value, value, changed );
        if ( changed )
        {
            emit valueChanged();
        }
    }
    else if ( strcmp( attrib, "text" ) == 0 )
    {
        result = PopulateQString( _text, value, changed );
        if ( changed )
        {
            emit textChanged();
        }
    }
    else if ( strcmp( attrib, "plus" ) == 0 )
    {
        result = PopulateQString( _plusText, value, changed );
        if ( changed )
        {
            emit plusTextChanged();
        }
    }
    else if ( strcmp( attrib, "minus" ) == 0 )
    {
        result = PopulateQString( _minusText, value, changed );
        if ( changed )
        {
            emit minusTextChanged();
        }
    }
    else
    {
    }

    return result;
}
