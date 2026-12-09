/// Monitors power supplies on the BIUmain.
///
/// @file BIUmainPowerMonitor.h
/// @date 25/10/2016
///

#ifndef __BIUMAINPOWERMONITOR__
#define __BIUMAINPOWERMONITOR__

#include "PowerMonitor.h"
#include "MonitoredReading.h"

#include "HamRTime/ErrorNo.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"
#include "AVX3Types/Types.h"

namespace AVX3
{
class BIUmainPowerMonitor
{
public:

    static void Init();

    /// Is the monitored power OK? If readIfInvalid is true, if the value of the monitoring variable
    /// is invalid (NotFitted or Error), will attempt to update it before checking.
    //
    /// Discrete::On = OK
    /// Discrete::Off = Not OK
    /// Discrete::NotFitted = Unknown (should never happen for BIU)
    /// Discrete::Error = An error occurred while reading.
    //
    static HamJet::Types::HJTypes::Discrete Power48VOK();
    static HamJet::Types::HJTypes::Discrete Power5VOK();
    static HamJet::Types::HJTypes::Discrete PowerExternal5VOK();
    static HamJet::Types::HJTypes::Discrete Power3V3OK();
    static HamJet::Types::HJTypes::Discrete PowerButtonsOK();

        // Accessors for the level diagnostics
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power48VDiagnostic() { return _48VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VDiagnostic() { return _5VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerExternal5VDiagnostic() { return _external5VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power3V3Diagnostic() { return _3V3Diagnostic; };

    /// PENDING: NCF: Just made up the tick time
    ///
    /// @attribute Handler(CommandTick, 1000)
    ///
    static void Poll();

    static ErrorNo Status;

private:

    static const HamJet::Types::HJTypes::Voltage _48VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _48VHighLimit;
    static const HamJet::Types::HJTypes::Voltage _5VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _5VHighLimit;
    static const HamJet::Types::HJTypes::Voltage _external5VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _external5VHighLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3LowLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3HighLimit;

    BIUmainPowerMonitor();

    static void Read48V();
    static void Read5V();
    static void ReadExternal5V();
    static void Read3V3();

    static VoltageReading _48V;
    static VoltageReading _5V;
    static VoltageReading _external5V;
    static VoltageReading _3V3;

    static HamJet::RTE::Diagnostics::LevelDiagnostic _48VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _5VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _external5VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _3V3Diagnostic;
};

} // namespace AVX3

#endif //__BIUMAINPOWERMONITOR__
