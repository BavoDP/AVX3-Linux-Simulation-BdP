/// Monitors power supplies on the EIUmain.
///
#pragma once

#include "PowerMonitor.h"
#include "MonitoredReading.h"

#include "AVX3Types/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"


namespace AVX3
{
    class EIUmainPowerMonitor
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
        static HamJet::Types::HJTypes::Discrete Power3V3EOK( bool readIfInvalid = false );

        // Accessors for the level diagnostics
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power48VDiagnostic( ) { return _48VDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VDiagnostic( ) { return _5VDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power3V3Diagnostic() { return _3V3Diagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power3V3EDiagnostic() { return _3V3EDiagnostic; };

        /// PENDING: NCF: Just made up the tick time
        ///
        /// @attribute Handler(CommandTick, 1000)
        ///
        static void Poll();

        static ErrorNo Status;

    private:

        // Limits for detecting low voltage faults
        static const HamJet::Types::HJTypes::Voltage _48VLowLimit;
        static const HamJet::Types::HJTypes::Voltage _48VHighLimit;
        static const HamJet::Types::HJTypes::Voltage _5VLowLimit;
        static const HamJet::Types::HJTypes::Voltage _5VHighLimit;
        static const HamJet::Types::HJTypes::Voltage _3V3LowLimit;
        static const HamJet::Types::HJTypes::Voltage _3V3HighLimit;
        static const HamJet::Types::HJTypes::Voltage _3V3ELowLimit;
        static const HamJet::Types::HJTypes::Voltage _3V3EHighLimit;

        EIUmainPowerMonitor();

        static void Read48V();
        static void Read5V();
        static void Read3V3();
        static void Read3V3E();

        static VoltageReading _48V;
        static VoltageReading _5V;
        static VoltageReading _3V3;
        static VoltageReading _3V3E;

        static HamJet::RTE::Diagnostics::LevelDiagnostic _48VDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _5VDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _3V3Diagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _3V3EDiagnostic;

    };

}

