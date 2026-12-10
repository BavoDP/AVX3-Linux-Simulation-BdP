/// Manages the sending of a ParameterGroup message at a certain rate.
/// When a change occurs BurstOnChangeSender will send burstCount messages at burstInterval
/// before dropping back to the slowInterval.
///

// Includes
#include "BurstOnChangeSender.h"
#include "HamRTime/Timing/SystemTick.h"

using namespace AVX3;
using namespace HamJet::Comms;
using namespace HamJet::Protocols;


// Defines

// Types

// Class Implementation

BurstOnChangeSender::BurstOnChangeSender( uint32_t burstInterval, uint32_t slowInterval, uint8_t burstCount /* = 4 */) :
    _burstInterval( burstInterval ),
    _slowInterval( slowInterval ),
    _burstCount( burstCount ),
    _pendingBurstMessages( 0 )
{
    _lastSent = HamJet::RTE::Timing::SystemTick::GetTickCount();
}

bool BurstOnChangeSender::SendAsRequired( BaseProtocol::IParameterGroup* pparameterGroup, bool changed,
                                          Network::NetworkPortReference networkReference, /* = Network::NetworkService::AllNetworks */
                                          ISO11783Protocol::Address destinationAddress /* = ISO11783Protocol::AddressGlobal */ )
{
    if ( changed )
    {
        _pendingBurstMessages = _burstCount;
    }

    uint32_t elapsed = HamJet::RTE::Timing::SystemTick::GetTickCount() - _lastSent;
    uint32_t interval = ( _pendingBurstMessages > 0 ) ? _burstInterval : _slowInterval;
    if ( elapsed > interval )
    {
        // We're due to send a message
        if ( Network::NetworkService::Send( pparameterGroup, networkReference, destinationAddress ) )
        {
            // and we successfully sent it ...
            _lastSent = HamJet::RTE::Timing::SystemTick::GetTickCount();

            // Bump the _pendingBurstMessages towards 0
            if ( _pendingBurstMessages > 0 )
            {
                --_pendingBurstMessages;
            }

            return true;
        }
    }
    else
    {
        // Message not due yet ... wait until next time ...
    }

    return false;
}