/// Monitors power supplies on the SDUmain.
///
/// @file SDUmainPowerMonitor.h
/// @date 25/10/2016
///

#ifndef __SDUMAINPOWERMONITOR__
#define __SDUMAINPOWERMONITOR__

#include "PowerMonitor.h"
#include "MonitoredReading.h"

#include "AVX3Types/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"


namespace AVX3
{
class SDUmainPowerMonitor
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
    static HamJet::Types::HJTypes::Discrete Power48VOK();
    static HamJet::Types::HJTypes::Discrete Power5VOK();
    static HamJet::Types::HJTypes::Discrete Power5VSOK();
    static HamJet::Types::HJTypes::Discrete Power3V3OK();
    static HamJet::Types::HJTypes::Discrete PowerButtonsOK();

    // Accessors for the level diagnostics
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power48VDiagnostic( ) { return _48VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VDiagnostic( ) { return _5VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VSDiagnostic() { return _5VSDiagnostic; };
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
    static const HamJet::Types::HJTypes::Voltage _5VSLowLimit;
    static const HamJet::Types::HJTypes::Voltage _5VSHighLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3LowLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3HighLimit;

    SDUmainPowerMonitor();

    static void Read48V();
    static void Read5V();
    static void Read5VS();
    static void Read3V3();

    static VoltageReading _48V;
    static VoltageReading _5V;
    static VoltageReading _5VS;
    static VoltageReading _3V3;

    static HamJet::RTE::Diagnostics::LevelDiagnostic _48VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _5VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _5VSDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _3V3Diagnostic;
};

} // namespace AVX3

#endif //__SDUMAINPOWERMONITOR__
