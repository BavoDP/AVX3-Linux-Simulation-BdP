/// An implementation of a control input axis from an external source
///

#include "ExternalAxis.h"

#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Math.h"


using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE;


void ExternalAxis::Update()
{
    if ( _timer.IsExpired() )
    {
        // We are expired...
        if ( (_isConnected == nullptr) || !_isConnected() )
        {
            // Revert to the specified Default value
            // Use 'Set' so all the other condition variables get updated as well...
            Set( _DefaultValue );
        }
        else
        {
            // We should still be getting updated - Use an 'Error' value
            // Use 'Set' so all the other condition variables get updated as well...
            Set( SignalBipolar::Error );
        }
        // Stay expired - this counteracts the use of 'Set()' above, and also an ExpiryTimer will eventually become "un-expired" again
        // if we wait long enough without kicking it...
        _timer.Start( 0 );
    }
}

void ExternalAxis::Set( SignalBipolar value )
{
    if ( IsInRange( value ) != IsInRange( Value ) )
    {
        Changed = true;
    }
    else if ( !IsInRange( value ) && (Value != value) )
    {
        Changed = true;
    }
    else if ( IsInRange( value ) && (Math::Abs( Value - value ) >= _MovedLimit) )
    {
        Changed = true;
    }
    else
    {
        // DO NOTHING!!! A call to 'AcknowledgeChanged' will clear the flag...
    }

    bool fault = false;
    bool oor = false;
    bool overLimit = false;

    if ( IsValid( value ) )
    {
        if ( IsInRange( value ) &&  (_SignalAtWarningThreshold < (Math::Abs( (SignalBipolar::BaseT)value ))) )
        {
            // We are over limit, throw an over limit fault but continue sending the reported read
            overLimit = true;
        }
    }
    else if ( (SignalBipolar::OutOfRangeLow == value) || (SignalBipolar::OutOfRangeHigh == value) )
    {
        // Beyond fault threshold on low or high side = Out-Of-Range
        oor = true;
    }
    else
    {
        // Some other invalid (faulty) value
        fault = true;
    }

    Value = value;
    // For completeness...
    // NOTE that this will preserve 'Not Fitted', and ANYTHING out-of-range will set to 'Error'.
    Field = HamJet::Data::Utilities::Convert::Depolarise<FieldValue>( Value );

    Fault = fault;
    OOR = oor;
    OverLimit = overLimit;

    // Re-start the Expiry Timer
    _timer.Start( _Timeout );
}
