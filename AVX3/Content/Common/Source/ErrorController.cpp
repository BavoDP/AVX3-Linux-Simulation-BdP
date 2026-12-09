/// Generic Error Controller
///
/// Requires an implementation of IErrorControllerData to be defined elsewhere to make this a specific Error Controller.
///

// Includes
#include "ErrorController.h"
#include "ErrorControllerData.h"
#include "OperatingConditionManager.h"
#include "PerformanceMonitor.h"

#include "HJNetworkComms/NetworkService.h"
#include "HJHAL/HAL.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Binary.h"
#include "HJDataUtilities/BitArithmetic.h"

using namespace AVX3;
using namespace HamJet::Comms::Network;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using HamJet::Drivers::HAL;

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data
ErrorNo ErrorController::Status = ErrorNotInitialised;
ErrorController::DataVector ErrorController::_errorControllerData;
Timing::ExpiryTimer ErrorController::_resendExpiryTimers[];

Timing::ExpiryTimer ErrorController::_graceTimer;

NetworkPortReference ErrorController::_networkReference = NoNetwork;

// Constant data

// Local Functions

// Class Implementation

void ErrorController::Init( DataVector data )
{
    _errorControllerData = data;

    // Resend as soon as possible to kick everything off
    for ( uint_fast8_t i = 0; i < _errorControllerData.Count(); i++ )
    {
        _resendExpiryTimers[i].Start( 0 );
    }

    Status = ErrorOK;
}

void ErrorController::ResetAllPrevailingErrors()
{
    if ( _errorControllerData.Count() > 0 )
    {
        for ( auto& data : _errorControllerData )
        {
            data.Item().ResetPrevailingErrors();
        }
    }
}

void ErrorController::RestartErrorGraceTimer()
{
    _graceTimer.Start( _StartupGraceTime );
}

void ErrorController::Poll()
{
    if ( ( Status == ErrorNo::ErrorOK ) &&
         OperatingConditionManager::IsOperational() )
    {
        if ( StartUpGraceTimeHasExpired() )
        {
            Diagnostics::ScopedInterval interval( PerformanceMonitor::Diagnostic( PerformanceMonitor::DedicatedSlot::ErrorPoll ) );
            for ( auto& data : _errorControllerData )
            {
                bool changed = data.Item().UpdatePrevailingErrors();
                // Don't care if it doesn't send, retry it next time.
                SendPrevailingErrors( data.Item(), _resendExpiryTimers[data.Index()], changed );
            }
        }
        else
        {
            for ( auto& data : _errorControllerData )
            {
                // Just send at the default rate while we wait for the grace time to expire
                SendPrevailingErrors( data.Item(), _resendExpiryTimers[data.Index()], false );
            }
        }
    }
}

void ErrorController::HandleSystemNetwork0Established( NetworkPortReference networkReference )
{
    _networkReference |= networkReference;
}

void ErrorController::HandleSystemNetwork1Established( NetworkPortReference networkReference )
{
    _networkReference |= networkReference;
}

void ErrorController::HandleSystemNetworkEstablished( NetworkPortReference networkReference )
{
    _networkReference |= networkReference;
}

void ErrorController::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                                OperatingConditionSTM::State previous,
                                                                OperatingConditionSTM::State current )
{
    if ( psignallingSTM->SubstateOfOperational( current ) && !psignallingSTM->SubstateOfOperational( previous ) )
    {
        // Became Operational. HLDM 760. (Ticket 7955). Delay reporting error for a certain amount of time (currently 4 seconds)
        RestartErrorGraceTimer();
    }

    // Going out of Operational, reset all prevailing errors. This case when it goes into operational, prevailing errors is fresh
    //  from empty. Should be the same for all other nodes with Error Controller.
    if ( !psignallingSTM->SubstateOfOperational( current ) )
    {
        ResetAllPrevailingErrors();
    }
}

void ErrorController::SendPrevailingErrors( IErrorControllerData& data, Timing::ExpiryTimer& resendExpiryTimer, bool changed /* =false */)
{
    static uint_fast8_t lastPageSent = 0;
    int_fast8_t pageToSend = -1;
    bool sent = false;

    const uint32_t errorCount = data.PrevailingErrorCount();
    const uint32_t errorsPerPage = data.ErrorsPerPage();

    if ( !changed &&
         ( errorCount != 0 ) &&
         ( ( ( errorCount - 1 ) / errorsPerPage ) > lastPageSent ) )
    {
        pageToSend = lastPageSent + 1;
    }
    else if ( changed || resendExpiryTimer.IsExpired() )
    {
        pageToSend = 0;
        resendExpiryTimer.Start( _ResendTimeout );
    }
    else
    {
        // Don't have a page to send, leave as default
    }

    if ( pageToSend >= 0 )
    {
        // Only actually send the message if the data says we should
        if ( data.ShouldSend() )
        {
            auto& page = data.ErrorPage( pageToSend );
            if ( sent = NetworkService::Send( &page, _networkReference );
                 sent )
            {
                // Note that the ErrorControllerData has a check so it will fail to compile if the ErrorPage is incompatible with the Loopback port.
                (void)NetworkService::Loopback( page );
            }
        }
        else
        {
            // Let's not and say that we did - this is necessary to make sure that Healed Errors get removed below...
            sent = true;
        }

        if ( sent )
        {
            lastPageSent = pageToSend;

            if ( ( errorCount != 0 ) &&
                 ( ( ( errorCount - 1 ) / errorsPerPage ) == lastPageSent ) )
            {
                // Sent last page, check if anything needs removing
                data.RemoveHealedErrors();
            }
        }
    }
}
