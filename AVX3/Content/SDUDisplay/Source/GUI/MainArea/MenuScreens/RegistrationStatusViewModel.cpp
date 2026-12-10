/// Class that models the View of the Registration Status.
///

// Includes
#include "RegistrationStatusViewModel.h"

using namespace HamJet::Types;

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

using namespace AVX3;

RegistrationStatusViewModel::RegistrationStatusViewModel() :
    _status( "registration_status", "status", static_cast<uint32_t>( RegistrationStatus::Unknown ) ),
    _vesselKey( "registration_status", "key", "-" ),
    _lastVesselKey( HJTypes::Key32::None )
{}

void RegistrationStatusViewModel::Refresh()
{
    _status.NotifyChanged();
    _vesselKey.NotifyChanged();
}

bool RegistrationStatusViewModel::SetStatus( RegistrationStatus status )
{
    return _status.SetValue( static_cast<uint32_t>( status ) );
}

bool RegistrationStatusViewModel::SetVesselKey( HJTypes::Key32 vesselKey )
{
    if ( IsInRange( vesselKey ) )
    {
        if ( _lastVesselKey != vesselKey )
        {
            HamJet::RTE::Utilities::CrockfordBase32::Encode( vesselKey, _vesselKeyBuffer );
            _lastVesselKey = vesselKey;
        }

        return _vesselKey.SetValue( _vesselKeyBuffer );
    }
    else
    {
        return _vesselKey.SetValue( "-" );
    }

}
