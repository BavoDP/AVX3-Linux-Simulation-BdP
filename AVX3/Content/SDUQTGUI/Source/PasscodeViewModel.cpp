/// The ViewModel for a Passcode Screen
///

#include "PasscodeViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

PasscodeViewModel::PasscodeViewModel(const char* pname, const int32_t digitCount, const char* title, const char* promptText )
    :
    _cursor(0),
    _prompt(0),
    _DigitCount( digitCount ),
    _Title( title ),
    _PromptText( promptText )
{
    // append takes a reference so copy the value of the inline const here first to avoid undefined reference errors
    int32_t blank = _BlankDigitValue;
    for ( int32_t i = 0; i < _DigitCount; i++ )
    {
        _digit.append( blank );
    }

    IPCServer::RegisterViewModel( pname, this );
}

IPCResult PasscodeViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    int32_t index;
    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "cursor" ) == 0 )
    {
        result = PopulateInt( _cursor, value, changed );
        if ( changed )
        {
            emit cursorChanged();
        }
    }
    else if ( strcmp( attrib, "prompt" ) == 0 )
    {
        result = PopulateInt( _prompt, value, changed );
        if ( changed )
        {
            emit showPromptChanged();
        }
    }
    else if ( ( sscanf( attrib, "digit_%d", &index ) == 1 ) )
    {
        if ( ( index < 0 ) || ( index > _DigitCount ) )
        {
            result = IPCResult::BadInteger;
        }
        else
        {
            result = PopulateInt( _digit[index], value, changed );
            if ( changed )
            {
                emit digitChanged();
            }
        }
    }
    else
    {
        // Not handled
    }

    return result;
}
