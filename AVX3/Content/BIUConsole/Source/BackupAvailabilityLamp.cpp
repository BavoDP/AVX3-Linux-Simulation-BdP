/// Manages the Backup Availability Indicators.
/// Its purpose is to show the Backup Availability state
///

// Includes
#include "BackupAvailabilityLamp.h"
#include "OperatingConditionManager.h"
#include "LampTester.h"
#include "IlluminationManager.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "BIUConsole.h"
#include "TerminatorSetupManager.h"

using namespace AVX3;


// Local data

uint8_t BackupAvailabilityLamp::_coolDownTicks = 0;
BackupAvailabilityLamp::IsAvailable BackupAvailabilityLamp::_isAvailable = {};

Indicator* BackupAvailabilityLamp::_ponOffAvailability = nullptr;
Indicator* BackupAvailabilityLamp::_prpmPlusAvailabilityIndicator = nullptr;
Indicator* BackupAvailabilityLamp::_prpmMinusAvailabilityIndicator = nullptr;
Indicator* BackupAvailabilityLamp::_psteeringPortAvailabilityIndicator = nullptr;
Indicator* BackupAvailabilityLamp::_psteeringStarboardAvailabilityIndicator = nullptr;
Indicator* BackupAvailabilityLamp::_pbucketUpAvailabilityIndicator = nullptr;
Indicator* BackupAvailabilityLamp::_pbucketDownAvailabilityIndicator = nullptr;


void BackupAvailabilityLamp::Init( AdjustableIndicator& onOffAvailabilityIndicator,
                                   AdjustableIndicator& rpmPlusAvailabilityIndicator,
                                   AdjustableIndicator& rpmMinusAvailabilityIndicator,
                                   AdjustableIndicator& steeringLeftAvailabilityIndicator,
                                   AdjustableIndicator& steeringRightAvailabilityIndicator,
                                   AdjustableIndicator& bucketTopAvailabilityIndicator,
                                   AdjustableIndicator& bucketBottomAvailabilityIndicator )
{
    // Store the pointers to the indicators and initialise
    LampTester::AddIndicator( onOffAvailabilityIndicator );
    IlluminationManager::AddIndicator( onOffAvailabilityIndicator );

    LampTester::AddIndicator( rpmPlusAvailabilityIndicator );
    IlluminationManager::AddIndicator( rpmPlusAvailabilityIndicator );

    LampTester::AddIndicator( rpmMinusAvailabilityIndicator );
    IlluminationManager::AddIndicator( rpmMinusAvailabilityIndicator );

    LampTester::AddIndicator( steeringLeftAvailabilityIndicator );
    IlluminationManager::AddIndicator( steeringLeftAvailabilityIndicator );

    LampTester::AddIndicator( steeringRightAvailabilityIndicator );
    IlluminationManager::AddIndicator( steeringRightAvailabilityIndicator );

    LampTester::AddIndicator( bucketTopAvailabilityIndicator );
    IlluminationManager::AddIndicator( bucketTopAvailabilityIndicator );

    LampTester::AddIndicator( bucketBottomAvailabilityIndicator );
    IlluminationManager::AddIndicator( bucketBottomAvailabilityIndicator );

    _ponOffAvailability = &onOffAvailabilityIndicator;
    _prpmPlusAvailabilityIndicator = &rpmPlusAvailabilityIndicator;
    _prpmMinusAvailabilityIndicator = &rpmMinusAvailabilityIndicator;
    // PENDING: NCF: Forward facing only!
    _psteeringPortAvailabilityIndicator = &steeringLeftAvailabilityIndicator;
    _psteeringStarboardAvailabilityIndicator = &steeringRightAvailabilityIndicator;
    _pbucketUpAvailabilityIndicator = &bucketTopAvailabilityIndicator;
    _pbucketDownAvailabilityIndicator = &bucketBottomAvailabilityIndicator;
}

void BackupAvailabilityLamp::Tick()
{
    // If NOT being controlled locally...
    if ( !LampTester::TestInProgress() && !TerminatorSetupManager::InSetup() )
    {
        if ( !OperatingConditionManager::IsOperational() )
        {
            _isAvailable = {};
            _coolDownTicks = 0;
        }
        else if ( _coolDownTicks == 0 )
        {
            _isAvailable = {};
        }
        else
        {
            _coolDownTicks--;
        }

        TickBinary();
    }
}

void BackupAvailabilityLamp::HandleBackupAvailabilityIndicationMessage( HamJet::Protocols::AVX3Protocol::BackupAvailabilityIndication& message,
                                                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
{
    // PENDING - Check from a trusted leader
    (void)sourceAddress;

    if ( OperatingConditionManager::IsOperational() )
    {
        // If we're Operational we MUST have a valid Node Record...
        if ( ( message.Area == BIUConsole::Context().Local.AreaIndex ) &&
                ( message.ControlStation == BIUConsole::Context().Local.ControlStationIndex ) )
        {
            _isAvailable.OnOff = message.OnOffIsAvailable;
            _isAvailable.Input = message.InputIsAvailable;
            _isAvailable.SteeringInput = message.SteeringInputAvailability;
            _isAvailable.ReverseInput = message.ReverseInputAvailability;

            // Reset the cool-down ticks
            static_assert( ( _CoolDownPeriod / _TickPeriod ) <= UINT8_MAX, "Size of BackupAvailabilityLamp::_coolDownTicks is too small." );
            _coolDownTicks = (uint8_t)( _CoolDownPeriod / _TickPeriod );

            if ( message.StationLampTestInProgress )
            {
                // We expect BackupAvailabilityIndication Messages at least every second.
                // If they go missing for the Minimum Test Duration, we cancel any running tests.
                // This aligns with the LampTester behaviour that the CIU/MBU/Helms have
                LampTester::StartTest( LampTester::Duration::Minimum );
            }
            else
            {
                // This has no effect if a test is not running
                LampTester::CancelTest();
            }
        }
    }
    else
    {
        // Not Operational - maybe we don't have a Node Record? Don't light up anything...
    }
}

void BackupAvailabilityLamp::TickBinary()
{
    if ( _ponOffAvailability != nullptr )
    {
        _ponOffAvailability->SetState( _isAvailable.OnOff );
    }
    if ( _prpmPlusAvailabilityIndicator != nullptr )
    {
        _prpmPlusAvailabilityIndicator->SetState( _isAvailable.Input );
    }
    if ( _prpmMinusAvailabilityIndicator != nullptr )
    {
        _prpmMinusAvailabilityIndicator->SetState( _isAvailable.Input );
    }
    if ( _psteeringPortAvailabilityIndicator != nullptr )
    {
        _psteeringPortAvailabilityIndicator->SetState( _isAvailable.SteeringInput );
    }
    if ( _psteeringStarboardAvailabilityIndicator != nullptr )
    {
        _psteeringStarboardAvailabilityIndicator->SetState( _isAvailable.SteeringInput );
    }
    if ( _pbucketUpAvailabilityIndicator != nullptr )
    {
        _pbucketUpAvailabilityIndicator->SetState( _isAvailable.ReverseInput );
    }
    if ( _pbucketDownAvailabilityIndicator != nullptr )
    {
        _pbucketDownAvailabilityIndicator->SetState( _isAvailable.ReverseInput );
    }
}

void BackupAvailabilityLamp::SetIndicators( bool onOffAvailable, bool steeringPortAvailable,
                                            bool steeringStartboardAvailable, bool bucketUpAvailable,
                                            bool bucketDownAvailable )
{
    if ( _ponOffAvailability != nullptr )
    {
        _ponOffAvailability->SetState( onOffAvailable );
    }
    if ( _psteeringPortAvailabilityIndicator != nullptr )
    {
        _psteeringPortAvailabilityIndicator->SetState( steeringPortAvailable );
    }
    if ( _psteeringStarboardAvailabilityIndicator != nullptr )
    {
        _psteeringStarboardAvailabilityIndicator->SetState( steeringStartboardAvailable );
    }
    if ( _pbucketUpAvailabilityIndicator != nullptr )
    {
        _pbucketUpAvailabilityIndicator->SetState( bucketUpAvailable );
    }
    if ( _pbucketDownAvailabilityIndicator != nullptr )
    {
        _pbucketDownAvailabilityIndicator->SetState( bucketDownAvailable );
    }
}
