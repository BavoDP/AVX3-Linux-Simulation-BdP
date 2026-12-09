/// Monitors power supplies on the MBUmain.
///
/// @file MBUmainPowerMonitor.h
/// @date 11/05/2017
///

#ifndef __MBUMAINPOWERMONITOR__
#define __MBUMAINPOWERMONITOR__

#include "PowerMonitor.h"
#include "MonitoredReading.h"

#include "AVX3Types/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"

namespace AVX3
{
class MBUmainPowerMonitor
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
    static HamJet::Types::HJTypes::Discrete Power5VHandleOK( bool readIfInvalid = false );
    static HamJet::Types::HJTypes::Discrete Power5VSensorOK( bool readIfInvalid = false );
    static HamJet::Types::HJTypes::Discrete Power5VBaseOK( bool readIfInvalid = false );
    static HamJet::Types::HJTypes::Discrete Power3V3OK(bool readIfInvalid = false);

    // Accessors for the level diagnostics
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power48VDiagnostic() { return _48VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VDiagnostic() { return _5VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VHandleDiagnostic() { return _5VHandleDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VSensorDiagnostic() { return _5VSensorDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VBaseDiagnostic() { return _5VBaseDiagnostic; };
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
    static const HamJet::Types::HJTypes::Voltage _5VHandleLowLimit;
    static const HamJet::Types::HJTypes::Voltage _5VHandleHighLimit;
    static const HamJet::Types::HJTypes::Voltage _5VSensorLowLimit;
    static const HamJet::Types::HJTypes::Voltage _5VSensorHighLimit;
    static const HamJet::Types::HJTypes::Voltage _5VBaseLowLimit;
    static const HamJet::Types::HJTypes::Voltage _5VBaseHighLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3LowLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3HighLimit;

    MBUmainPowerMonitor();

    static void Read48V();
    static void Read5V();
    static void Read5VHandle();
    static void Read5VSensor();
    static void Read5VBase();
    static void Read3V3();

    static VoltageReading _48V;
    static VoltageReading _5V;
    static VoltageReading _5VHandle;
    static VoltageReading _5VSensor;
    static VoltageReading _5VBase;
    static VoltageReading _3V3;

    static HamJet::RTE::Diagnostics::LevelDiagnostic _48VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _5VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _5VHandleDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _5VSensorDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _5VBaseDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _3V3Diagnostic;
};

} // namespace AVX3

#endif //__MBUMAINPOWERMONITOR__
