/// Monitors power supplies on the EIUeth.
///
#pragma once

#include <stdint.h>

#include "PowerMonitor.h"
#include "MonitoredReading.h"

#include "AVX3Types/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"


namespace AVX3
{
class EIUethPowerMonitor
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
    static HamJet::Types::HJTypes::Discrete Power5VEOK(bool blockingReadIfInvalid = false);
    static HamJet::Types::HJTypes::Discrete Power3V3OK(bool blockingReadIfInvalid = false);


    // Accessors for the level diagnostics
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VEDiagnostic() { return _5VEDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power3V3Diagnostic() { return _3V3Diagnostic; };


    /// PENDING: NCF: Just made up the tick time
    ///
    /// @attribute Handler(CommandTick, 1000)
    ///
    static void Poll();

    static ErrorNo Status;

private:

    static const HamJet::Types::HJTypes::Voltage _5VELowLimit;
    static const HamJet::Types::HJTypes::Voltage _5VEHighLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3LowLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3HighLimit;

    EIUethPowerMonitor();

    static void Read5VE();
    static void Read3V3();

    static VoltageReading _5VE;
    static VoltageReading _3V3;

    static HamJet::RTE::Diagnostics::LevelDiagnostic _5VEDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _3V3Diagnostic;

    // Array of functors for reading the monitoring variables
    static HamJet::RTE::Patterns::Function<void> _reads[];
    static const uint32_t _readsCount;

};

}
