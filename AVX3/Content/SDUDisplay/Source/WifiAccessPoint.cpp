/// Common implementation of a static class to configure, enable and disable the Wifi Access Point.
/// Note that this uses Linux and Win32 specific implementation files for StartAP, StopAP and GetCurrentWifiState
///

// Includes
#include "WifiAccessPoint.h"
#include "SupportFunctionsLock.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HamRTime/Math/Random.h"

#include <stdio.h>
#include <stdlib.h>

// Defines & Macros
using namespace AVX3;
using namespace HamJet::RTE::Diagnostics;
using HamJet::RTE::Math::Random;

// Types

// External Functions & Data

// Global data

// Local data

bool WifiAccessPoint::_initialised = false;
bool WifiAccessPoint::_configured = false;
WifiAccessPoint::WifiState WifiAccessPoint::_demandedState;
WifiAccessPoint::WifiState WifiAccessPoint::_currentState;
bool WifiAccessPoint::_waitingForScriptToStart = false;

bool WifiAccessPoint::_randomAccessCode = true;
char WifiAccessPoint::_essid[MaximumESSIDLength] = { '\0' };
char WifiAccessPoint::_accessCode[MaximumAccessCodeLength] = { '\0' };

bool WifiAccessPoint::_runningWithStartupValues = false;
char WifiAccessPoint::_startupESSID[MaximumESSIDLength] = { '\0' };
char WifiAccessPoint::_startupAccessCode[MaximumAccessCodeLength] = { '\0' };


// Constant data

// Local Functions

// Class Implementation
void WifiAccessPoint::Init( HamJet::Types::HJTypes::GUID28 unitGUID, HamJet::Types::AVX3Types::UnitType unitType )
{
    HamJet::RTE::Utilities::StringHelper::Format( _essid, MaximumESSIDLength, "%s-%08u", HamJet::Types::AVX3Types::ToString( unitType ), (uint32_t)unitGUID );
    PopulateStartupConfiguration();

    GetCurrentWifiState();
    if ( ( _currentState == WifiState::Started ) )
    {
        // PENDING: What to do if on startup the Wifi is also starting up?
        _runningWithStartupValues = true;
        // Restart the AP so we know the AP is actually up (it may have been killed along with the process that started it)
        StartAP();
        _demandedState = WifiState::Started;
        // The WiFi was on before so Support Functions must have been unlocked too
        // Unlock them again now - this is necessary otherwise the next Tick will turn the WiFi off
        SupportFunctionsLock::Unlock( HamJet::Types::HJTypes::FourDigitPIN::NotFitted );
    }
    else
    {
        // Leave things as they are on Init
        _demandedState = _currentState;
    }
    _initialised = true;
}

void WifiAccessPoint::Tick()
{
    if ( _initialised )
    {
        if ( SupportFunctionsLock::IsLocked() )
        {
            _demandedState = WifiState::Stopped;
        }

        // Wifi State:
        bool changed = GetCurrentWifiState();

        if ( changed )
        {
            // If we saw a state change then the script must either be running, or
            // has just finished running
            _waitingForScriptToStart = false;
        }

        // Change state if the current state isn't what we want and we're not already changing
        // and we're not already waiting for a script to start
        if ( ( _currentState != _demandedState ) &&
             ( _currentState != WifiState::Starting ) &&
             ( _currentState != WifiState::Stopping ) &&
             ( _waitingForScriptToStart == false ) )
        {
            if ( _demandedState == WifiState::Started )
            {
                if ( _randomAccessCode )
                {
                    GenerateRandomAccessCode();
                }
                _waitingForScriptToStart = true;
                StartAP();
            }
            else if ( _demandedState == WifiState::Stopped )
            {
                _waitingForScriptToStart = true;
                StopAP();
            }
            else
            {
                // Demanded a not possible state
                _DEBUG_ASSERT_( false );
                _demandedState = WifiState::Stopped;
            }
        }
        else
        {
            // Nothing to do
        }
    }
}

void WifiAccessPoint::Configure( const char* essid /*= nullptr*/, const char* accessCode /*= nullptr*/ )
{
    if ( _initialised == false )
    {
        _DEBUG_ASSERT_( false );
    }
    if ( essid != nullptr )
    {
        HamJet::RTE::Utilities::StringHelper::Format( _essid, MaximumESSIDLength, "%s", essid );
    }
    if ( accessCode == nullptr )
    {
        _randomAccessCode = true;
    }
    else
    {
        HamJet::RTE::Utilities::StringHelper::Format( _accessCode, MaximumAccessCodeLength, "%s", accessCode );
        _randomAccessCode = false;
    }
    _configured = true;
}

/// Start the Wifi Access Point.
/// Will return true on success
///
bool WifiAccessPoint::Start()
{
    if ( SupportFunctionsLock::IsLocked() || !_configured || !_initialised )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    else
    {
        _demandedState = WifiState::Started;
        _runningWithStartupValues = false;
        // Do a Tick now so we respond to the new demand
        Tick();
        return true;
    }
}

/// Stop the Wifi Access Point.
/// Will return true on success
///
bool WifiAccessPoint::Stop()
{
    if ( SupportFunctionsLock::IsLocked() )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }
    else
    {
        _demandedState = WifiState::Stopped;
        // Do a Tick now so we respond to the new demand
        Tick();
        return true;
    }
}

const char* WifiAccessPoint::ESSID()
{
    if ( _runningWithStartupValues )
    {
        return _startupESSID;
    }
    else
    {
        return _essid;
    }
}

const char* WifiAccessPoint::AccessCode()
{
    if ( _runningWithStartupValues )
    {
        return _startupAccessCode;
    }
    else
    {
        return _accessCode;
    }
}

HamJet::Types::HJTypes::Discrete WifiAccessPoint::State()
{
    // PENDING: Only reporting On or Off at this point.
    // In future we may want to disallow Wifi at certain SDUs, in which case this
    // (and other classes) will need to handle the NotFitted case.
    HamJet::Types::HJTypes::Discrete apState = HamJet::Types::HJTypes::Discrete::Error;
    switch ( _currentState )
    {
        case WifiState::Stopped:
        case WifiState::Starting:
            apState = HamJet::Types::HJTypes::Discrete::Off;
            break;
        case WifiState::Started:
        case WifiState::Stopping:
            apState = HamJet::Types::HJTypes::Discrete::On;
            break;
        default:
            apState = HamJet::Types::HJTypes::Discrete::Error;
            break;
    }

    return apState;
}

void WifiAccessPoint::GenerateRandomAccessCode()
{
    // We need a random-ish 5-digit number
    // Note that while it doesn't need to be truly random, it shouldn't be predictable
    // So we use a new Random seeded with SystemTick every time.
    // If we stored this Random and only seeded it once then the password would be predictable
    Random random( Random::SystemTickSeed );
    HamJet::RTE::Utilities::StringHelper::Format( _accessCode, MaximumAccessCodeLength, "%05u",
                                                  random.Next( MaximumRandomAccessCodeValue + 1 ) );
}
