/// The ViewModel for the Registration Status Screen
///

#include "RegistrationStatusViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using SDUGUITypes::RegistrationStatus;
using HamJet::Protocols::GUIProtocol::IPCResult;

RegistrationStatusViewModel::RegistrationStatusViewModel() :
    _status( RegistrationStatus::Unknown ),
    _table( "crud_table" ),
    _key( "-" ),
    _processedVesselKey( "" )
{
    UpdateProcessedVesselKey();
    IPCServer::RegisterViewModel( "registration_status", this );
}

IPCResult RegistrationStatusViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "status" ) == 0 )
    {
        result = PopulateEnum( _status, value, RegistrationStatus::Count, changed );
        if ( changed )
        {
            emit statusChanged();
        }
    }
    if ( strcmp( attrib, "key" ) == 0 )
    {
        result = PopulateQString( _key, value, changed );
        if ( changed )
        {
            UpdateProcessedVesselKey();
            emit vesselKeyChanged();
        }
    }
    else
    {
    }

    return result;
}

void RegistrationStatusViewModel::UpdateProcessedVesselKey()
{
    // _key will be either "-" or a 32 bit integer converted to base32, with a check symbol,
    // ie of the form "D9JP0S23". Process this to something of the form "Vessel Key: D9J-P0S-23"
    constexpr int step = 3;
    _processedVesselKey = _key;
    for ( int i = step; i <= _processedVesselKey.size(); i += step + 1 )
    {
        _processedVesselKey.insert( i, '-' );
    }
    // The name used here must align with the Project Designer name.
    // "Key" was not selected as it may be confused with the Registration Key,
    // and the idea of a "Key" being used as a lookup value is an intuition unique to programmers.
    // We cannot use "GUID" or "ID" as that is already presented to the user of Project Designer
    // (and the vessel GUID is something different to the vessel key).
    // Chose "Vessel Registration Number" as it is a similar concept to a road vehicle's
    // Registration number (ie numberplate).
    _processedVesselKey = QString( "Vessel Registration Number: " ) + _processedVesselKey;
}
