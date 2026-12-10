/// Monitors power supplies on the VCUmain.
///
/// @file VCUmainPowerMonitor.h
/// @date 25/10/2016
///

#ifndef __VCUMAINPOWERMONITOR__
#define __VCUMAINPOWERMONITOR__

#include "PowerMonitor.h"
#include "MonitoredReading.h"

#include "AVX3Types/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"


namespace AVX3
{
    class VCUmainPowerMonitor
    {
    public:

        static void Init();

        /// Is the monitored power OK? If readIfInvalid is true, if the value of the monitoring variable
        /// is invalid (NotFitted or Error), will attempt to update it before checking.
        //
        /// Discrete::On = OK
        /// Discrete::Off = Not OK
        /// Discrete::NotFitted = Unknown (should never happen for VCUmain)
        /// Discrete::Error = An error occurred while reading.
        //
        static HamJet::Types::HJTypes::Discrete Power48VOK();
        static HamJet::Types::HJTypes::Discrete Power5VOK();
        static HamJet::Types::HJTypes::Discrete PowerStationBus48VOK();
        static HamJet::Types::HJTypes::Discrete PowerStationBus5VOK();
        static HamJet::Types::HJTypes::Discrete PowerExtensionBus48VOK();
        static HamJet::Types::HJTypes::Discrete Power3V3OK();

        // Accessors for the level diagnostics
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power48VDiagnostic() { return _48VDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VDiagnostic() { return _5VDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerStationBus48VDiagnostic() { return _stationBus48VDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerStationBus5VDiagnostic() { return _stationBus5VDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerExtensionBus48VDiagnostic() { return _extensionBus48VDiagnostic; };
        static HamJet::RTE::Diagnostics::LevelDiagnostic& Power3V3Diagnostic() { return _3V3Diagnostic; };

        /// PENDING: NCF: Just made up the tick time
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Poll();

        static ErrorNo Status;

    private:

        static const HamJet::Types::HJTypes::Voltage _48VLowLimit;
        static const HamJet::Types::HJTypes::Voltage _48VHighLimit;
        static const HamJet::Types::HJTypes::Voltage _5VLowLimit;
        static const HamJet::Types::HJTypes::Voltage _5VHighLimit;
        static const HamJet::Types::HJTypes::Voltage _stationBus48VLowLimit;
        static const HamJet::Types::HJTypes::Voltage _stationBus48VHighLimit;
        static const HamJet::Types::HJTypes::Voltage _stationBus5VLowLimit;
        static const HamJet::Types::HJTypes::Voltage _stationBus5VHighLimit;
        static const HamJet::Types::HJTypes::Voltage _extensionBus48VLowLimit;
        static const HamJet::Types::HJTypes::Voltage _extensionBus48VHighLimit;
        static const HamJet::Types::HJTypes::Voltage _3V3LowLimit;
        static const HamJet::Types::HJTypes::Voltage _3V3HighLimit;

        VCUmainPowerMonitor();

        static void Read48V();
        static void Read5V();
        static void ReadStationBus48V();
        static void ReadStationBus48VC();
        static void ReadStationBus5V();
        static void ReadStationBusT();
        static void ReadExtensionBus48V();
        static void ReadExtensionBus48VC();
        static void ReadExtensionBusT();
        static void Read3V3();

        // Callback functions for asynchronous reads
        static void UpdateStationBus48V( bool success, int32_t reading );
        static void UpdateStationBus48VC( bool success, int32_t reading );
        static void UpdateStationBus5V( bool success, int32_t reading );
        static void UpdateStationBusT( bool success, int32_t reading );
        static void UpdateExtensionBus48V( bool success, int32_t reading );
        static void UpdateExtensionBus48VC( bool success, int32_t reading );
        static void UpdateExtensionBusT( bool success, int32_t reading );

        static VoltageReading _48V;
        static VoltageReading _5V;
        static VoltageReading _stationBus48V;
        static CurrentReading _stationBus48VC;
        static VoltageReading _stationBus5V;
        static TemperatureReading _stationBusT;
        static VoltageReading _extensionBus48V;
        static CurrentReading _extensionBus48VC;
        static TemperatureReading _extensionBusT;
        static VoltageReading _3V3;

        static HamJet::RTE::Diagnostics::LevelDiagnostic _48VDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _5VDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _stationBus48VDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _stationBus48VCDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _stationBus5VDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _stationBusTDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _extensionBus48VDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _extensionBus48VCDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _extensionBusTDiagnostic;
        static HamJet::RTE::Diagnostics::LevelDiagnostic _3V3Diagnostic;

        // Array of functors for reading the monitoring variables
        static HamJet::RTE::Patterns::Function<void> _reads[];
        static const uint32_t _readsCount;
        static uint_fast8_t _counter;
    };

} // namespace AVX3

#endif //__VCUMAINPOWERMONITOR__
