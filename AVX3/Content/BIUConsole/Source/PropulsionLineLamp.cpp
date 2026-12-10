/// Manages the Propulsion-Line Lamps corresponding to the state of the Propulsion-Line.
///
/// Indicators include:
///    InBackup indicator
///    Fault indicator
///    InLocal indicator
///

// Includes
#include "LampTester.h"
#include "IlluminationManager.h"

#include "PropulsionLineLamp.h"

using namespace AVX3;
using namespace HamJet::Protocols;


// Local data
uint8_t PropulsionLineLamp::_coolDownTicks = 0;

Indicator* PropulsionLineLamp::_pinBackup = nullptr;
Indicator* PropulsionLineLamp::_pfault = nullptr;
Indicator* PropulsionLineLamp::_pinLocal = nullptr;

bool PropulsionLineLamp::_inBackupState = false;
bool PropulsionLineLamp::_faultState = false;
bool PropulsionLineLamp::_inLocalState = false;


// Class Implementation

void PropulsionLineLamp::Init( AdjustableIndicator& inBackupIndicator,
                               AdjustableIndicator& faultIndicator,
                               AdjustableIndicator& inLocalIndicator )
{
    // Store the pointers to the indicators and initialise
    LampTester::AddIndicator( inBackupIndicator );
    IlluminationManager::AddIndicator( inBackupIndicator );

    LampTester::AddIndicator( faultIndicator );
    IlluminationManager::AddIndicator( faultIndicator );

    LampTester::AddIndicator( inLocalIndicator );
    IlluminationManager::AddIndicator( inLocalIndicator );

    _pinBackup = &inBackupIndicator;
    _pfault = &faultIndicator;
    _pinLocal = &inLocalIndicator;
}

void PropulsionLineLamp::Tick()
{
    if ( !LampTester::TestInProgress() )
    {
        if ( _coolDownTicks == 0 )
        {
            _inBackupState = false;
            _faultState = false;
            _inLocalState = false;
        }
        else
        {
            _coolDownTicks--;
        }
        TickBinary();
    }
}

void PropulsionLineLamp::Handle( const AVX3Protocol::PropulsionLineIndication& propulsionLineIndication,
                                 ISO11783Protocol::Address sourceAddress )
{
    // Don't need to check for Operational - always show indication if we can see it (confirmed with Systems Team)

    // PENDING: we want to check that the sourceAddress belongs to our trusted Leader
    (void)sourceAddress;

    // Use sourceAddress to lookup whether this is an AFT facing BIU

    // Set state of indicators
    _inBackupState = propulsionLineIndication.RequestingBackup;
    _faultState = propulsionLineIndication.Fault;
    _inLocalState = propulsionLineIndication.InLocal;

    // Reset the cool-down ticks
    static_assert( ( _CoolDownPeriod / _TickPeriod ) <= UINT8_MAX, "Size of PropulsionLineLamp::_coolDownTicks is too small." );
    _coolDownTicks = (uint8_t)( _CoolDownPeriod / _TickPeriod );
}


void PropulsionLineLamp::TickBinary()
{
    if ( _pinBackup != nullptr )
    {
        _pinBackup->SetState( _inBackupState );
    }
    if ( _pfault != nullptr )
    {
        _pfault->SetState( _faultState );
    }
    if ( _pinLocal != nullptr )
    {
        _pinLocal->SetState( _inLocalState );
    }
}
