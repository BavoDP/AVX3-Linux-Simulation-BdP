#include "ISO11783Comms/AddressClaimSTM.h"
#include "ISO11783CommsFunctionTriggerStubs.h"

void HamJet::Comms::ISO11783::AddressClaimSTM::SignalEmitted( ISO11783::AddressClaimSTM const* pclaimStateMachine,
                                               ISO11783::BaseAddressClaimSTM::Signal signal )
{
    (void)pclaimStateMachine;
    switch ( signal )
    {
    case ISO11783::AddressClaimSTM::Signal::GotAddress:
        if ( auto* pcallback = ISO11783CommsFunctionTriggerStubs::pClaimedAddressCallback;
             pcallback != nullptr )
        {
            ( *pcallback )( pclaimStateMachine->ClaimedAddress() );
        }
        break;
    case ISO11783::AddressClaimSTM::Signal::LostAddress:
        if ( auto* pcallback = ISO11783CommsFunctionTriggerStubs::pLostAddressCallback;
             pcallback != nullptr )
        {
            ( *pcallback )();
        }
        break;
    default:
        // Some other signal
        break;
    }
}

void HamJet::Comms::ISO11783::AddressClaimSTM::StateChanged( const AddressClaimSTM* psignallingClaim, State previous, State current )
{
    // PENDING: Add behaviour to StateChanged...
}