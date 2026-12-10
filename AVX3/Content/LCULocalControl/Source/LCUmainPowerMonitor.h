/// Monitors power supplies on the LCUmain.
///
/// @file LCUmainPowerMonitor.h
/// @date 20/11/2018
///

#ifndef __LCUMAINPOWERMONITOR__
#define __LCUMAINPOWERMONITOR__

#include "PowerMonitor.h"
#include "MonitoredReading.h"

#include "AVX3Types/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"


namespace AVX3
{
class LCUmainPowerMonitor
{
public:

    static void Init();

    /// Discrete::On = OK
    /// Discrete::Off = Not OK
    /// Discrete::NotFitted = Unknown (should never happen for PCUbackup)
    /// Discrete::Error = An error occurred while reading.
    //
    static HamJet::Types::HJTypes::Discrete Power5VOK();
    static HamJet::Types::HJTypes::Discrete Power24VOK();
    static HamJet::Types::HJTypes::Discrete PowerBacklight20VOK();
    static HamJet::Types::HJTypes::Discrete Power3V3OK();

    // Accessors for the level diagnostics
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VDiagnostic() { return _5VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power24VDiagnostic() { return _24VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerBacklight20VDiagnostic() { return _backlight20VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power3V3Diagnostic() { return _3V3Diagnostic; };

    /// PENDING: NCF: Just made up the tick time
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void Poll();

    static ErrorNo Status;

private:

    static const HamJet::Types::HJTypes::Voltage _5VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _5VHighLimit;
    static const HamJet::Types::HJTypes::Voltage _24VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _24VHighLimit;
    static const HamJet::Types::HJTypes::Voltage _backlight20VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _backlight20VHighLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3LowLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3HighLimit;

    LCUmainPowerMonitor();

    static void Read5V();
    static void Read24V();
    static void ReadBacklight20V();
    static void Read3V3();

    static VoltageReading _5V;
    static VoltageReading _24V;
    static VoltageReading _backlight20V;
    static VoltageReading _3V3;

    static HamJet::RTE::Diagnostics::LevelDiagnostic _5VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _24VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _backlight20VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _3V3Diagnostic;
};

} // namespace AVX3

#endif //__LCUMAINPOWERMONITOR__
