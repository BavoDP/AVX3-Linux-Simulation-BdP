/// Diagnostic Item classes for manages retrieval and display of various Diagnostic types
///

#include "DiagnosticItem.h"
#include "HJDataUtilities/Convert.h"
#include "AVX3SystemModel/Caster.h"
#include "AVX3Types/Convert.h"
#include "NMEA2000Comms/Requestor.h"
#include "HJNetworkComms/NetworkService.h"
#include "HJProtocol/PGN.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Timing/SystemTick.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Models;
using namespace HamJet::Protocols;
using namespace HamJet::Comms::Network;
using namespace HamJet::Comms::NMEA2000;

// Static data
Convert::UnitsInclusion DiagnosticItemBase::_includedUnitsType = Convert::UnitsInclusion::Include;

uint32_t DiagnosticItemBase::Age()
{
    return HamJet::RTE::Timing::SystemTick::GetTickCount() - _lastUpdate;
}

bool DiagnosticItemBase::IsUpdateDue()
{
    if ( _updateInterval > 0 )
    {
        return Age() > (uint32_t)_updateInterval;
    }
    else
    {
        return false;
    }
}

bool DiagnosticItemBase::IsExpired()
{
    if ( _updateInterval > 0 )
    {
        return Age() > (uint32_t)_updateInterval * ExpiryMultiplier;
    }
    else
    {
        return false;
    }
}

void DiagnosticItemBase::SetValueFromBool( bool value, bool parentValueIsNotFitted /* = false */ )
{
    if ( parentValueIsNotFitted )
    {
        SetValueText( "Not Fitted" );
    }
    else if ( value )
    {
        SetValueText( "OK" );
    }
    else
    {
        SetValueText( "Fault" );
    }
}

void DiagnosticItemBase::SetValueViaFormat( const char* pformat, ... )
{
    _DEBUG_ASSERT_INFO_( false, "SetValueViaFormat() not implemented on DiagnosticItemBase, use DiagnosticTextItem" );
}

void DiagnosticItemBase::SetUnitsInclusion(HamJet::Data::Utilities::Convert::UnitsInclusion unitsInclusion)
{
    _includedUnitsType = unitsInclusion;
}

void DiagnosticTextItem::SetValueText( const char* pvalue )
{
    if ( pvalue == nullptr || *pvalue == '\0' )
    {
        StringHelper::Copy( _value, NUM_ELEMS( _value ), "<empty>" );
    }
    else
    {
        StringHelper::Copy( _value, NUM_ELEMS( _value ), pvalue );
    }

    _lastUpdate = HamJet::RTE::Timing::SystemTick::GetTickCount();
}

void DiagnosticTextItem::ValueText( char* pbuffer, uint32_t bufferSize )
{
    StringHelper::Copy( pbuffer, bufferSize, IsExpired() ? ExpiredSourceValueText() : _value );
    }

void DiagnosticTextItem::SetValueViaFormat( const char* pformat, ... )
{
    va_list args;
    va_start( args, pformat );
    StringHelper::VFormat( _value, NUM_ELEMS( _value ), pformat, args );
    va_end( args );

    _lastUpdate = HamJet::RTE::Timing::SystemTick::GetTickCount();
}
