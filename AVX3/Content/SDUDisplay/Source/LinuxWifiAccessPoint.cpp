/// Linux Implementation of a static class to configure, enable and disable the Wifi Access Point.
/// Note that this uses shell scripts to achieve its goals
///
/// @file   LinuxWifiAccessPoint.cpp
/// @date   03/10/16
///

// Includes
#include "WifiAccessPoint.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Compatibility.h"
#include "HamRTime/Math/Random.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

// Defines & Macros
using namespace AVX3;
using namespace HamJet::RTE::Diagnostics;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data
const char* wifiStateDir = "/tmp/wifi-properties/state/";
const char* stoppingFile = "/tmp/wifi-properties/state/stopping";
const char* startingFile = "/tmp/wifi-properties/state/starting";
const char* stoppedFile = "/tmp/wifi-properties/state/stopped";
const char* startedFile = "/tmp/wifi-properties/state/running";

const char* configuredESSIDFile = "/tmp/wifi-properties/essid";
const char* configuredAccessCodeFile = "/tmp/wifi-properties/passwd";

// Local Functions

// Class Implementation

void WifiAccessPoint::StartAP()
{
    Trace::WriteLine( "Starting AP" );
    const uint32_t maxCommandLineLength = 255;
    char commandLine[maxCommandLineLength];
    snprintf( commandLine, maxCommandLineLength, "/root/start_ap.sh -e \"%s\" -p \"%s\" -c 1 &", ESSID(), AccessCode() );
    Trace::WriteLine( commandLine );
    system( commandLine );
}

void WifiAccessPoint::StopAP()
{
    Trace::WriteLine( "Stopping AP" );
    system( "/root/stop_ap.sh &" );
}

bool WifiAccessPoint::GetCurrentWifiState()
{
    WifiState previous = _currentState;
    struct stat directoryStat;
    if ( stat( wifiStateDir, &directoryStat ) && S_ISDIR(directoryStat.st_mode ) )
    {
        // State directory doesn't exist, must be stopped
        _currentState = WifiState::Stopped;
    }
    else
    {
        // Note access returns 0 if the file exists, -1 if not
        if ( access( stoppingFile, F_OK ) == 0 )
        {
            _currentState = WifiState::Stopping;
        }
        else if ( access( startingFile, F_OK ) == 0 )
        {
            _currentState = WifiState::Starting;
        }
        else if ( access( stoppedFile, F_OK ) == 0 )
        {
            _currentState = WifiState::Stopped;
        }
        else if ( access( startedFile, F_OK ) == 0 )
        {
            _currentState = WifiState::Started;
        }
        else
        {
            // The state directory is present but empty
            // There's either an error or we've checked in between the clearing
            // of the directory and the current state
            // We could infer the new state from our stored currentState, but this is a little dangerous
            // so we'll do nothing here and leave it for next time
        }
    }
    return (_currentState != previous);
}

void WifiAccessPoint::PopulateStartupConfiguration()
{
    // Read the currently configured ESSID and Access Code if they exist
    int essidHandle = open(configuredESSIDFile, O_RDONLY);
    int accessCodeHandle = open(configuredAccessCodeFile, O_RDONLY);
    if (essidHandle < 0)
    {
        // Do nothing
    }
    else
    {
        read(essidHandle, _startupESSID, MaximumESSIDLength);
    }
    if ( accessCodeHandle < 0 )
    {
        // Do nothing
    }
    else
    {
        read(accessCodeHandle, _startupAccessCode, MaximumAccessCodeLength);
    }
}
