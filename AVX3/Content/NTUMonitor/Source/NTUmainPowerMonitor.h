/// Monitors power supplies on the NTUmain.
///
///

#pragma once

#include "PowerMonitor.h"
#include "MonitoredReading.h"

#include "AVX3Types/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"


namespace AVX3
{
    class NTUmainPowerMonitor
    {
    public:

        static void Init();

        /// Is the monitored power OK? If readIfInvalid is true, if the value of the monitoring variable
        /// is invalid (NotFitted or Error), will attempt to update it before checking.
        ///
        /// Discrete::On = OK
        /// Discrete::Off = Not OK
        /// Discrete::NotFitted = Unknown
        /// Discrete::Error = An error occurred while reading.
        ///
        static HamJet::Types::HJTypes::Discrete Power48VOK();
        static HamJet::Types::HJTypes::Discrete Power5VOK();
        static HamJet::Types::HJTypes::Discrete PowerStnIn48VOK();
        static HamJet::Types::HJTypes::Discrete PowerStnOut48VOK();
        static HamJet::Types::HJTypes::Discrete PowerstnOut5VOK();
        static HamJet::Types::HJTypes::Discrete Power3V3OK();

        // Accessors for the level diagnostics
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power48VDiagnostic() { return _48VDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VDiagnostic() { return _5VDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerStnIn48VDiagnostic() { return _stnIn48VDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerStnOut48VDiagnostic() { return _stnOut48VDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerstnOut5VDiagnostic() { return _stnOut5VDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power3V3Diagnostic() { return _3V3Diagnostic; };

        /// PENDING: NCF: Just made up the tick time
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Poll();

        static ErrorNo Status;

    private:

        // Limits for detecting low and high voltage faults
        static const HamJet::Types::HJTypes::Voltage _48VLowLimit;
        static const HamJet::Types::HJTypes::Voltage _48VHighLimit;
        static const HamJet::Types::HJTypes::Voltage _5VLowLimit;
        static const HamJet::Types::HJTypes::Voltage _5VHighLimit;
        static const HamJet::Types::HJTypes::Voltage _StnIn48VLowLimit;
        static const HamJet::Types::HJTypes::Voltage _StnIn48VHighLimit;
        static const HamJet::Types::HJTypes::Voltage _StnOut48VLowLimit;
        static const HamJet::Types::HJTypes::Voltage _StnOut48VHighLimit;
        static const HamJet::Types::HJTypes::Voltage _StnOut5VLowLimit;
        static const HamJet::Types::HJTypes::Voltage _StnOut5VHighLimit;
        static const HamJet::Types::HJTypes::Voltage _3V3LowLimit;
        static const HamJet::Types::HJTypes::Voltage _3V3HighLimit;

        NTUmainPowerMonitor();

        static void Read48V();
        static void Read5V();
        static void ReadStnIn48V();
        static void ReadStnIn48VI();
        static void ReadStnInTemp();
        static void ReadStnOut48V();
        static void ReadStnOut48VI();
        static void ReadStnOut5V();
        static void ReadStnOutTemp();
        static void Read3V3();

        // Callback functions for asynchronous reads
        static void UpdateStnIn48V( bool success, int32_t reading );
        static void UpdateStnIn48VI( bool success, int32_t reading );
        static void UpdateStnInTemp( bool success, int32_t reading );
        static void UpdateStnOut48V( bool success, int32_t reading );
        static void UpdateStnOut48VI( bool success, int32_t reading );
        static void UpdateStnOut5V( bool success, int32_t reading );
        static void UpdateStnOutTemp( bool success, int32_t reading );

        static VoltageReading _48V;
        static VoltageReading _5V;
        static VoltageReading _stnIn48V;
        static CurrentReading _stnIn48VI;
        static TemperatureReading _stnInTemp;
        static VoltageReading _stnOut48V;
        static CurrentReading _stnOut48VI;
        static VoltageReading _stnOut5V;
        static TemperatureReading _stnOutTemp;
        static VoltageReading _3V3;

        static HamJet::RTE::Diagnostics::LevelDiagnostic _48VDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _5VDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _stnIn48VDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _stnIn48VIDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _stnInTempDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _stnOut48VDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _stnOut48VIDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _stnOut5VDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _stnOutTempDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _3V3Diagnostic;

        // Array of functors for reading the monitoring variables
        static HamJet::RTE::Patterns::Function<void> _reads[];
        static const uint32_t _ReadsCount;
        static uint_fast8_t _counter;

    };

}
