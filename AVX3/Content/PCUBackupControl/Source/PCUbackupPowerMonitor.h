/// Monitors power supplies on the PCUbackup.
///
/// @file PCUbackupPowerMonitor.h
/// @date 25/10/2016
///

#ifndef __PCUBACKUPPOWERMONITOR__
#define __PCUBACKUPPOWERMONITOR__

#include "PowerMonitor.h"
#include "MonitoredReading.h"

#include "AVX3Types/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"


namespace AVX3
{
class PCUbackupPowerMonitor
{
public:

    static void Init();

    /// Is the monitored power OK? If readIfInvalid is true, if the value of the monitoring variable
    /// is invalid (NotFitted or Error), will attempt to update it before checking.
    //
    /// Discrete::On = OK
    /// Discrete::Off = Not OK
    /// Discrete::NotFitted = Unknown (should never happen for PCUbackup)
    /// Discrete::Error = An error occurred while reading.
    //
    // NOTE: - PCUbackup-v1 ONLY!
    static HamJet::Types::HJTypes::Discrete Power48VOK();
    static HamJet::Types::HJTypes::Discrete Power5VOK();
    // NOTE: - PCUbackup-v2 ONLY!
    static HamJet::Types::HJTypes::Discrete Power5VIAOK();
    // NOTE: - PCUbackup-v2 ONLY!
    static HamJet::Types::HJTypes::Discrete Power5VIBOK();
    static HamJet::Types::HJTypes::Discrete PowerBackupBus48VOK();
    static HamJet::Types::HJTypes::Discrete Power3V3OK();

    // Accessors for the level diagnostics
    // NOTE: - PCUbackup-v1 ONLY!
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power48VDiagnostic();
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VDiagnostic();
    // NOTE: - PCUbackup-v2 ONLY!
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VIADiagnostic();
    // NOTE: - PCUbackup-v2 ONLY!
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VIBDiagnostic();
    static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerBackupBus48VDiagnostic();
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power3V3Diagnostic();

    /// PENDING: NCF: Just made up the tick time
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void Poll();

    static ErrorNo Status;

private:

    /// Private constructor as this is a static class
    PCUbackupPowerMonitor() = delete;

    // Array of functors for reading the monitoring variables
    static HamJet::RTE::Patterns::Function<void> _reads[];
    static const uint32_t _ReadsCount;
    static uint8_t _counter;
};


class PCUbackupPowerMonitorLimits
{
protected:
    // Limits for detecting low and high voltage faults
    // NOTE: - PCUbackup-v1 ONLY!
    static constexpr auto _48VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 32.0f );
    // 65.5 V is the maximum for the Voltage type, so the high limit for MON_48V is the highest possible limit.
    // A fault will still be raised if the voltage goes above this value, because the ADC can read up to 67.925 V,
    // and for readings above Voltage::Maximum (65.5 V) PowerMonitor::ReadVoltage will return Voltage::Error.
    static constexpr auto _48VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 65.5f );
    static constexpr auto _5VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.6f );
    static constexpr auto _5VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 5.5f );
    // NOTE: - PCUbackup-v2 ONLY!
    // PENDING: Currently an unofficial copy-paste guess
    static constexpr auto _5VIALowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.6f );
    static constexpr auto _5VIAHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 5.5f );
    // NOTE: - PCUbackup-v2 ONLY!
    // PENDING: Currently an unofficial copy-paste guess
    static constexpr auto _5VIBLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 4.6f );
    static constexpr auto _5VIBHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 5.5f );
    static constexpr auto _BackupBus48VLowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 45.0f );
    static constexpr auto _BackupBus48VHighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 53.0f );
    static constexpr auto _3V3LowLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.0f );
    static constexpr auto _3V3HighLimit = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 3.6f );

private:
    /// Private constructor as this is a static class
    PCUbackupPowerMonitorLimits() = delete;

};

} // namespace AVX3

#endif //__PCUBACKUPPOWERMONITOR__
