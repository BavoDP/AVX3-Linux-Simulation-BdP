/// Requests a PGN from a target.
///

// Think carefully about the ordering in a looped back request when
// modifying this class.  A loopback may cause a transmission to
// immediately succeed which may change the state of this instance.

// Includes
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "NMEA2000Comms/GroupFunction.h"
#include "NMEA2000Comms/GroupFunctionManager.h"
#include "NMEA2000Types/Types.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Comms;
using namespace HamJet::Comms::NMEA2000;
using namespace HamJet::Types;
using namespace HamJet::RTE::Diagnostics;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

GroupFunction::GroupFunction()
    : _address(HamJet::Protocols::ISO11783Protocol::Address::AddressInvalid), _networkPortReference(UINT32_MAX), _pfields(nullptr),
      _state(Idle), _lastError(ErrorUnknown),
      _functor( this, &GroupFunction::HandleTimeout ), _timer( _functor ),
      _tries(UINT8_MAX)
{
}

GroupFunction::~GroupFunction()
{
    Stop();
}

void GroupFunction::StartInternal( uint32_t pgn, GroupFunctionTarget target,
                                   HamJet::Protocols::BaseProtocol::BaseParameterPairs* pfields /*=nullptr*/,
                                   uint16_t timeout /*=RetransmitTime*/)
{
    Trace::WriteLineIf( _Trace, "%s: pgn=%u to %u.%d", __FUNCTION__, pgn, target.NetworkPortReference, target.Address );
    SetState(Running);

    _pgn = pgn;
    _address = target.Address;
    _networkPortReference = target.NetworkPortReference;
    _pfields = pfields;
    _retransmitTime = timeout;

    // Call OnAdded first as we may get immediately removed by a loopback.
    OnAdded();
    GroupFunctionManager::Add(*this);
}

void GroupFunction::Begin()
{
    Trace::WriteLineIf( _Trace, __FUNCTION__ );
    _tries = 0;
    Advance();
}

void GroupFunction::Done()
{
    Trace::WriteLineIf(_Trace, "%s: on %p", __FUNCTION__, this);

    _lastError = ErrorOK;
    SetState(Succeeded);
    Stop();
}

void GroupFunction::Cancel()
{
    Trace::WriteLineIf(_Trace, "%s: on %p", __FUNCTION__, this);

    _lastError = ErrorOK;
    SetState(Idle);
    Stop();
}

NMEA2000Types::GroupFunction GroupFunction::GroupFunctionType( const ISO11783::PDU& pdu )
{
    // PGNRequestGroupFunction, PGNAcknowledgeGroupFunction and PGNCommandGroupFunction all have the same value.
    // The GroupFunction code is encoded into the first byte of the PG's. This helper method is here to extract it,
    // without having to unpack a PG (which will likely be the wrong type)

    const uint8_t* ppayload = pdu.EncodedParameterGroup();

    // The first payload byte of a GroupFunction PG is the _actual_ group function
    return ( NMEA2000Types::GroupFunction )*ppayload;
}

void GroupFunction::Stop()
{
    Trace::WriteLineIf(_Trace, "%s: on %p", __FUNCTION__, this);

    if (GroupFunctionManager::Remove(*this))
    {
        OnRemoved();
    }

    _address = HamJet::Protocols::ISO11783Protocol::Address::AddressInvalid;
    _timer.Stop();
}

void GroupFunction::Advance()
{
    Trace::WriteLineIf(_Trace, "%s: on %p", __FUNCTION__, this);

    _timer.StartOneShot( _retransmitTime );
    _tries++;

    Send();
}

void GroupFunction::RefreshTimeout()
{
    Trace::WriteLineIf(_Trace, "%s: on %p", __FUNCTION__, this);

    if ( IsRunning() )
    {
        _timer.StartOneShot( _retransmitTime );
    }
}

void GroupFunction::HandleTimeout()
{
    Trace::WriteLineIf(_Trace, "%s: on %p", __FUNCTION__, this);

    if (_tries == _Retries)
    {
        _lastError = ErrorTimeout;
        SetState(TimedOut);
        Stop();
        OnError();
    }
    else
    {
        Advance();
    }
}

void GroupFunction::HandleAcknowledge( const HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& msg )
{
    Trace::WriteLineIf( _Trace, "%s: on %p, ControlByte=%s", __FUNCTION__, this, ToString(msg.ControlByte) );

    Stop();

    if ( msg.ControlByte == ISO11783Types::AcknowledgementType::ACK )
    {
        _lastError = ErrorOK;
        SetState( Succeeded );
        OnSuccess();
    }
    else
    {
        switch ( msg.ControlByte )
        {
            case ISO11783Types::AcknowledgementType::NACK_AD:
                _lastError = ErrorAccess;
                break;

            case ISO11783Types::AcknowledgementType::NACK_Busy:
                _lastError = ErrorAgain;
                break;

            case ISO11783Types::AcknowledgementType::NACK:
            default:
                _lastError = ErrorNotSupported;
        }

        SetState( Error );
        OnError();
    }
}

void GroupFunction::HandleAcknowledge(const HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& msg)
{
    Trace::WriteLineIf(_Trace, "%s: on %p, ErrorCode=%s", __FUNCTION__, this, ToString(msg.PGNErrorCode));

    Stop();

    if (msg.PGNErrorCode == NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK)
    {
        _lastError = ErrorOK;
        SetState(Succeeded);
        OnSuccess();
    }
    else
    {
        switch (msg.PGNErrorCode)
        {
            case NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied:
                _lastError = ErrorAccess;
            break;

            case NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable:
                _lastError = ErrorAgain;
            break;

            case NMEA2000Types::ErrorCodesAcknowledgement::NotSupported:
            case NMEA2000Types::ErrorCodesAcknowledgement::RequestOrCommandNotSupported:
            default:
                _lastError = ErrorNotSupported;
        }

        SetState(Error);
        OnError();
    }
}


void GroupFunction::OnError()
{
    DispatchError(this);
}

void GroupFunction::OnSuccess()
{
    DispatchSuccess(this);
}

void GroupFunction::OnAdded()
{
}

void GroupFunction::OnRemoved()
{
}

void GroupFunction::SetState(StateType value)
{
    _state = value;
}
