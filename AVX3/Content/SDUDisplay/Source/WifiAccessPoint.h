/// A static class to configure, enable and disable the Wifi Access Point.
/// Note that this uses Linux and Win32 specific implementation files for StartAP, StopAP and GetCurrentWifiState
///

#pragma once

// Includes
#include <stdint.h>
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HamRTime/Timing/ExpiryTimer.h"

// Defines

// Types

namespace AVX3
{
class WifiAccessPoint
{
public:

    enum class WifiState
    {
        Stopped,
        Started,
        Stopping,
        Starting
    };

    /// Initialise the Wifi Access point with a Unit GUID and Unit Type
    /// This will initialise the ESSID as type-guid
    /// This may be reconfigured later, or left as is with a call to configure with default arguments
    ///
    static void Init( HamJet::Types::HJTypes::GUID28 unitGUID, HamJet::Types::AVX3Types::UnitType unitType );

    /// Tick the WifiAccessPoint
    /// Used to check the current Wifi state and run scripts
    /// so that it matches the demand, and to check the LockTimer.
    ///
    /// @attribute Handler(CommandTick, 500)
    ///
    static void Tick();

    /// Configure the Wifi Access Point with the given essid and access code
    /// If essid is nullptr, the last essid will be used.
    /// If access code is nullptr, a random code will be generated every time the access point starts
    ///
    /// Note that the access code is NOT the WPA2 Passkey. The access code will be processed in
    /// linux by AVX3PasskeyGenerator to generate the secure WPA2 Passkey.
    ///
    /// Configure must be called before attempting to Start an access point,
    /// if only to guarantee that the default ESSID and random access code are what you want
    ///
    static void Configure( const char* essid = nullptr, const char* accessCode = nullptr );

    /// Start the Wifi Access Point.
    /// Will return false if there was an error.
    /// Must be configured beforehand (even with nullptr arguments).
    /// Will not start the wifi, and will debug assert and return false if
    /// the functionality has not been Unlocked with a valid PIN.
    /// Unlocked with a valid PIN.
    ///
    static bool Start();

    /// Stop the Wifi Access Point.
    /// Will return false if there was an error.
    /// Will not stop the wifi, and will debug assert and return false if
    /// the functionality has not been Unlocked with a valid PIN.
    ///
    static bool Stop();

    /// The ESSID of the WifiAccessPoint that is currently running
    /// If the AccessPoint is not running, will return an empty string
    ///
    static const char* ESSID();

    /// The Access Code of the WifiAccessPoint that is currently running
    /// If the AccessPoint is not running, will return an empty string.
    /// Note that the access code is NOT the WPA2 Passkey.
    ///
    static const char* AccessCode();

    /// Get the current state of the Wifi Access Point
    ///
    static HamJet::Types::HJTypes::Discrete State();

    /// Get whether we're currently demanding enabled
    ///
    static bool DemandingEnabled() { return ( _demandedState == WifiState::Started ); }

    static const uint32_t MaximumESSIDLength = 30;
    static const uint32_t MaximumAccessCodeLength = 64;

private:
    // Private constructor as this is a static class
    WifiAccessPoint() = delete;
    ~WifiAccessPoint() = delete;

    static void GenerateRandomAccessCode();

    // The functions below have different implementations for Linux and Windows:

    /// Run the script to start the AccessPoint
    static void StartAP();

    /// Run the script to stop the AccessPoint
    ///
    static void StopAP();

    /// Update _currentState to reflect the actual state of Wifi.
    /// Returns whether the state has changed since the last call.
    ///
    static bool GetCurrentWifiState();

    /// Populate the _startupESSID and _startupAccessCode fields with the currently configured
    /// values if any
    ///
    static void PopulateStartupConfiguration();

    static bool _initialised;
    static bool _configured;

    static WifiState _demandedState;
    static WifiState _currentState;

    /// We need to wait for the script to start before assuming that it has failed
    static bool _waitingForScriptToStart;

    static bool _randomAccessCode;

    // The ESSID and access code this class will configure the AP to
    static char _essid[MaximumESSIDLength];
    static char _accessCode[MaximumAccessCodeLength];

    static bool _runningWithStartupValues;
    // If the Wifi is on at startup, the initial ESSID and access code
    // will be stored here
    static char _startupESSID[MaximumESSIDLength];
    static char _startupAccessCode[MaximumAccessCodeLength];

    // 5 digit random access code
    static constexpr uint32_t MaximumRandomAccessCodeValue = 99999;
};
}

// Global data

// Macros

// Functions

