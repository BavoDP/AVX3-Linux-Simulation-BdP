/// Win32 Implementation of a static class to configure, enable and disable the Wifi Access Point.
/// Note that this does not really start an access point, rather it uses Trace::WriteLine to show
/// what commands are being run.
/// This is just to allow testing of Wifi Menu Screens and Indicators in Simulation.
///
/// @file   Win32WifiAccessPoint.cpp
/// @date   03/10/16
///

// Includes
#include "WifiAccessPoint.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HamRTime/Math/Random.h"
#include "HamRTime/Timing/SystemTick.h"

#include <stdio.h>

// Defines & Macros
using namespace AVX3;
using namespace HamJet::RTE::Diagnostics;

// Types

// External Functions & Data

// Global data

// Local data

// Simulate a 5 second delay between the call to Start and the Wifi script ending
static const uint32_t SimulatedWifiStartupTime = 5000;
// Simulate a 2 second delay between the call to Stop and the Wifi script ending
static const uint32_t SimulatedWifiStopTime = 2000;
static uint32_t _transitionStartTicks = 0;

// Constant data

// Local Functions

// Class Implementation

void WifiAccessPoint::StartAP()
{
    Trace::WriteLine( "Starting AP" );
    _transitionStartTicks = HamJet::RTE::Timing::SystemTick::GetTickCount();
    _currentState = WifiState::Starting;
}

void WifiAccessPoint::StopAP()
{
    Trace::WriteLine( "Stopping AP" );
    _transitionStartTicks = HamJet::RTE::Timing::SystemTick::GetTickCount();
    _currentState = WifiState::Stopping;
}

bool WifiAccessPoint::GetCurrentWifiState()
{
    // We are generating our own feedback in this implementation:
    uint32_t delta = HamJet::RTE::Timing::SystemTick::GetTickCount() - _transitionStartTicks;
    WifiState previous = _currentState;

    if ( !_configured )
    {
        // Turn off on startup
        _currentState = WifiState::Stopped;
    }

    if ( _currentState == WifiState::Starting )
    {
        if ( delta >= SimulatedWifiStartupTime )
        {
            // Done!
            _currentState = WifiState::Started;
        }
    }
    else if ( _currentState == WifiState::Stopping )
    {
        if ( delta >= SimulatedWifiStopTime )
        {
            // Done!
            _currentState = WifiState::Stopped;
        }
    }
    else
    {
        // Stay the same
    }
    return ( _currentState != previous );
}

void WifiAccessPoint::PopulateStartupConfiguration()
{
    // Set dummy currently configured ESSID and Access Code
    HamJet::RTE::Utilities::StringHelper::Format( _startupESSID, MaximumESSIDLength, "SDU-Simulation" );
    HamJet::RTE::Utilities::StringHelper::Format( _startupAccessCode, MaximumAccessCodeLength, "StartupAccessCode" );
}