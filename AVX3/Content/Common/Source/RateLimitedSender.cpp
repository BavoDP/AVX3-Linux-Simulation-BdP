/// Manages the sending of a ParameterGroup message at a certain rate.
/// Send will only send if:
///    More than the RegularUpdateTime has elapsed or,
///    More than the OnChangeUpdateTime has elapsed AND the changed flag is set
///    More than the OnChangeUpdateTime has elapsed AND a prior "changed" send failed
///
/// Rates may be reconfigured on the fly, for example to allow different rates depending on InControl status.
///

// Includes
#include "RateLimitedSender.h"
#include "HamRTime/Timing/SystemTick.h"

using AVX3::RateLimitedSender;
using namespace HamJet::Comms;
using namespace HamJet::Protocols;


// Class Implementation

RateLimitedSender::RateLimitedSender( bool useSuperSlowTimes ) :
    _lastSent( HamJet::RTE::Timing::SystemTick::GetTickCount() ),
    _changeNotSent( false ),
    _isUsingFasterRates( false ),
    _defaultIsSuperSlow( useSuperSlowTimes )
{ }

void RateLimitedSender::Reset()
{
    _lastSent = HamJet::RTE::Timing::SystemTick::GetTickCount();
    _changeNotSent = false;
    _isUsingFasterRates = false;
}


bool RateLimitedSender::Send( BaseProtocol::IParameterGroup* parameterGroup, bool changed,
                              Network::NetworkPortReference networkReference, /* = Network::NetworkService::AllNetworks */
                              ISO11783Protocol::Address destinationAddress, /* = ISO11783Protocol::AddressGlobal */
                              uint32_t additionalGrace /* = 0 */)
{
    return Send( parameterGroup, ISO11783Protocol::AddressGlobal, changed, networkReference, destinationAddress, additionalGrace );
}

bool RateLimitedSender::SendFrom( BaseProtocol::IParameterGroup* parameterGroup,
                                  ISO11783Protocol::Address sourceAddress, bool changed,
                                  Network::NetworkPortReference networkReference, /* = Network::NetworkService::AllNetworks */
                                  ISO11783Protocol::Address destinationAddress, /* = ISO11783Protocol::AddressGlobal */
                                  uint32_t additionalGrace /* = 0 */)
{
    return Send( parameterGroup, sourceAddress, changed, networkReference, destinationAddress, additionalGrace );
}

bool RateLimitedSender::SendImmediately( BaseProtocol::IParameterGroup* parameterGroup,
                                         Network::NetworkPortReference networkReference,
                                         ISO11783Protocol::Address destinationAddress,
                                         uint32_t additionalGrace /* = 0 */ )
{
    bool sent = Network::NetworkService::Send( parameterGroup, networkReference, destinationAddress );
    if ( sent )
    {
        RegisterSent( additionalGrace );
    }
    else
    {
        HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: Failed", __FUNCTION__ );
    }
    return sent;
}

bool RateLimitedSender::SendAsRequired( BaseProtocol::IParameterGroup* parameterGroup, bool sendImmediately, bool changed,
                                        Network::NetworkPortReference networkReference, /* = Network::NetworkService::AllNetworks */
                                        ISO11783Protocol::Address destinationAddress, /* = ISO11783Protocol::AddressGlobal */
                                        uint32_t additionalGrace /* = 0 */ )
{
    if ( sendImmediately )
    {
        return SendImmediately( parameterGroup, networkReference, destinationAddress, additionalGrace );
    }
    else
    {
        return Send( parameterGroup, changed, networkReference, destinationAddress, additionalGrace );
    }
}

void RateLimitedSender::RegisterSent( uint32_t additionalGrace )
{
    _lastSent = HamJet::RTE::Timing::SystemTick::GetTickCount() + additionalGrace;
    _changeNotSent = false;
}

bool RateLimitedSender::Send( BaseProtocol::IParameterGroup* parameterGroup,
                              ISO11783Protocol::Address sourceAddress,
                              bool changed,
                              Network::NetworkPortReference networkReference,
                              ISO11783Protocol::Address destinationAddress,
                              uint32_t additionalGrace )
{
    bool doSend = false;
    bool sent = false;
    // elapsed needs to be signed because _lastSent can be greater than GetTickCount() (in instances where additionalGrace has been added)
    // so, when we add say 30ms of additionalGrace, _lastSend is > GetTickCount() and 'elapsed' is negative for the next 30ms ...
    int32_t elapsed = HamJet::RTE::Timing::SystemTick::GetTickCount() - _lastSent;
    const RateLimits::UpdateTimes& limits = _defaultIsSuperSlow ? _isUsingFasterRates ? RateLimits::NormalUpdateTimes
                                                                                      : RateLimits::SuperSlowUpdateTimes
                                                                : _isUsingFasterRates ? RateLimits::SuperFastUpdateTimes
                                                                                      : RateLimits::NormalUpdateTimes;
    if ( changed || _changeNotSent )
    {
        if ( elapsed >= limits.OnChangeUpdateTime )
        {
            doSend = true;
        }
    }
    else
    {
        if ( elapsed >= limits.RegularUpdateTime )
        {
            doSend = true;
        }
    }

    if ( doSend )
    {
        if ( sourceAddress == ISO11783Protocol::Address::AddressGlobal )
        {
            // We *could* just call NetworkService::SendFrom here and avoid the conditional as
            // NetworkService::Send defers to  that anyway, however that would skip the "HasCommsEstablished" check.
            sent = Network::NetworkService::Send( parameterGroup, networkReference, destinationAddress );
        }
        else
        {
            sent = Network::NetworkService::SendFrom( parameterGroup, sourceAddress, networkReference, destinationAddress );
        }
        HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace && !sent, "%s: Failed", __FUNCTION__ );
    }

    if ( sent )
    {
        RegisterSent( additionalGrace );
    }
    else if ( changed )
    {
        _changeNotSent = true;
    }
    else
    {
        // do nothing
    }
    return sent;
}

