/// Class that manages the locked / unlocked state of the support functions
/// on the SDU that require the PIN code to be entered to use
///

#include "SupportFunctionsLock.h"
#include "SDUDisplayParameters.h"
#include "MembershipManager.h"
#include "OperatingConditionManager.h"

using namespace AVX3;


bool SupportFunctionsLock::_locked = true;

bool SupportFunctionsLock::_startLockTimer = false;
HamJet::RTE::Timing::ExpiryTimer SupportFunctionsLock::_lockTimer;


void AVX3::SupportFunctionsLock::Tick()
{
    // Lock Timer:
    bool inNormalOperation = ( ( false == MembershipManager::IsOverridden() ) && ( OperatingConditionManager::IsOperational() ) );
    if ( ( false == inNormalOperation ) || ( false == _startLockTimer ) )
    {
        // Cancel the timer while we're not in normal operation or not requested to start the timer
        _lockTimer.Stop();
    }
    else
    {
        // We're in normal operation AND we've been told to start the timer
        _lockTimer.StartIfNotAlreadyRunning( _LockTime );

        if ( _lockTimer.IsExpired() )
        {
            _startLockTimer = false;
            _locked = true;
        }
    }

}

bool SupportFunctionsLock::Unlock( HamJet::Types::HJTypes::FourDigitPIN passcodeAttempt )
{
    // PENDING - Rename the parameter
    if ( ( passcodeAttempt == SDUDisplayParameters::SupportPin() ) ||
         ( passcodeAttempt == HamJet::Types::HJTypes::FourDigitPIN::NotFitted ) )
    {
        _locked = false;
    }
    return ( false == _locked );
}

void SupportFunctionsLock::StartLockTimer()
{
    _startLockTimer = true;
}

void SupportFunctionsLock::CancelLockTimer()
{
    _startLockTimer = false;
}
