/// A ViewModel is a QObject that is Populated from IPC message strings.
///
/// @file   ViewModel.cpp
///

#include "ViewModel.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

HamJet::Protocols::GUIProtocol::IPCResult AVX3::ViewModel::PopulateBool( bool& out, char* pstring, bool& changed )
{
    int32_t temp;
    if ( sscanf( pstring, "%d", &temp ) != 1 )
    {
        changed = false;
        return IPCResult::BadInteger;
    }
    else
    {
        bool value = ( temp > 0 );
        changed = ( value != out );
        out = value;
        return IPCResult::OK;
    }
}

IPCResult ViewModel::PopulateInt( int32_t& out, char* pstring, bool& changed )
{
    int32_t temp;
    if ( sscanf( pstring, "%d", &temp ) != 1 )
    {
        changed = false;
        return IPCResult::BadInteger;
    }
    else
    {
        changed = ( temp != out );
        out = temp;
        return IPCResult::OK;
    }
}

IPCResult ViewModel::PopulateQReal( qreal& out, char* pstring, bool& changed )
{
    qreal temp;
    if ( sscanf( pstring, "%lf", &temp ) != 1 )
    {
        changed = false;
        return IPCResult::Error;
    }
    else
    {
        changed = ( temp != out );
        out = temp;
        return IPCResult::OK;
    }
}

IPCResult ViewModel::PopulateQString( QString& out, char *pstring, bool& changed )
{
    changed = ( QString( pstring ) != out );
    out = QString( pstring );
    return IPCResult::OK;
}

QString ViewModel::ToQString( int value, const char* pformat, const char* pinvalid, int minimum, int maximum )
{
    if ( value >= minimum && value <= maximum )
    {
        return QString( pformat ).arg( value );
    }
    else
    {
        return QString( pinvalid );
    }

}
