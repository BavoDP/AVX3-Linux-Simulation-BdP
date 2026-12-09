/// Monitors power supplies on the GPIUmain.
///

#pragma once

#include "PowerMonitor.h"
#include "MonitoredReading.h"

#include "AVX3Types/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"

namespace AVX3
{

class GPIUmainPowerMonitor
{
public:

    static void Init();

    /// Is the monitored power OK? If readIfInvalid is true, if the value of the monitoring variable
    /// is invalid (NotFitted or Error), will attempt to update it before checking.
    //
    /// Discrete::On = OK
    /// Discrete::Off = Not OK
    /// Discrete::NotFitted = Unknown
    /// Discrete::Error = An error occurred while reading.
    //
    static HamJet::Types::HJTypes::Discrete Power48VOK( bool readIfInvalid = false );
    static HamJet::Types::HJTypes::Discrete Power5VOK( bool readIfInvalid = false );
    static HamJet::Types::HJTypes::Discrete Power3V3OK( bool readIfInvalid = false );
    static HamJet::Types::HJTypes::Discrete Power3V3MOK( bool readIfInvalid = false );
    static HamJet::Types::HJTypes::Discrete Power5VIAOK( bool readIfInvalid = false );
    static HamJet::Types::HJTypes::Discrete Power14V7IAOK( bool readIfInvalid = false );
    static HamJet::Types::HJTypes::Discrete PowerVREFIAOK( bool readIfInvalid = false );
    static HamJet::Types::HJTypes::Discrete Power5VIBOK( bool readIfInvalid = false );
    static HamJet::Types::HJTypes::Discrete Power14V7IBOK( bool readIfInvalid = false );
    static HamJet::Types::HJTypes::Discrete PowerVREFIBOK( bool readIfInvalid = false );

    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power48VDiagnostic() { return _48VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VDiagnostic() { return _5VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power3V3Diagnostic() { return _3V3Diagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power3V3MDiagnostic() { return _3V3MDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VIADiagnostic() { return _5VIADiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power14V7IADiagnostic() { return _14V7IADiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerVREFIADiagnostic() { return _VREFIADiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VIBDiagnostic() { return _5VIBDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power14V7IBDiagnostic() { return _14V7IBDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerVREFIBDiagnostic() { return _VREFIBDiagnostic; };


    /// PENDING: NCF: Just made up the tick time
    /// PENDING: FIFI: TODO: Need to confirm if Poll interval is still acceptable for 10 items to poll. ACU has 9-items and polled at the same interval.
    ///
    /// @attribute Handler(CommandTick, 1000)
    ///
    static void Poll();

    /// @attribute Handler(NewParametersLoaded, Function)
    ///
    static void HandleNewParametersLoaded();

    static ErrorNo Status;

private:
    static const HamJet::Types::HJTypes::Voltage _48VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _48VHighLimit;
    static const HamJet::Types::HJTypes::Voltage _5VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _5VHighLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3LowLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3HighLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3MLowLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3MHighLimit;
    static const HamJet::Types::HJTypes::Voltage _5VILowLimit;
    static const HamJet::Types::HJTypes::Voltage _5VIHighLimit;
    static const HamJet::Types::HJTypes::Voltage _14V7ILowLimit;
    static const HamJet::Types::HJTypes::Voltage _14V7IHighLimit;
    static const HamJet::Types::HJTypes::Voltage _VREFILowLimit;
    static const HamJet::Types::HJTypes::Voltage _VREFIHighLimit;

    GPIUmainPowerMonitor();

    static void Read48V();
    static void Read5V();
    static void Read3V3();
    static void Read3V3M();
    static void Read5VIA();
    static void Read14V7IA();
    static void ReadVREFIA();
    static void Read5VIB();
    static void Read14V7IB();
    static void ReadVREFIB();

    static VoltageReading _48V;
    static VoltageReading _5V;
    static VoltageReading _3V3;
    static VoltageReading _3V3M;
    static VoltageReading _5VIA;
    static VoltageReading _14V7IA;
    static VoltageReading _VREFIA;
    static VoltageReading _5VIB;
    static VoltageReading _14V7IB;
    static VoltageReading _VREFIB;

    static HamJet::RTE::Diagnostics::LevelDiagnostic _48VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _5VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _3V3Diagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _3V3MDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _5VIADiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _14V7IADiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _VREFIADiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _5VIBDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _14V7IBDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _VREFIBDiagnostic;

    // Array of functors for reading the monitoring variables
    static HamJet::RTE::Patterns::Function<void> _reads[];
    static const uint32_t _readsCount;

    static bool _analogIOAIsUsed;
    static bool _analogIOBIsUsed;
};

}
// namespace AVX3
