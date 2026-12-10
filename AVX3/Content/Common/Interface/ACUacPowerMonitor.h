/// Monitors power supplies on the ACUac.
///
/// @file ACUacPowerMonitor.h
/// @date 09/01/2018
///

#ifndef __ACUACPOWERMONITOR__
#define __ACUACPOWERMONITOR__

#include <stdint.h>

#include "PowerMonitor.h"
#include "MonitoredReading.h"

#include "AVX3Types/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"


namespace AVX3
{
class ACUacPowerMonitor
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
    static HamJet::Types::HJTypes::Discrete Power48VCOK(bool blockingReadIfInvalid = false);
    static HamJet::Types::HJTypes::Discrete Power5VCOK(bool blockingReadIfInvalid = false);
    // NOTE: Not supporting Power5VM, add it as soon as there is a need.
    static HamJet::Types::HJTypes::Discrete Power3V3OK(bool blockingReadIfInvalid = false);

    static HamJet::Types::HJTypes::Discrete PowerExternalCAN12VOK(bool blockingReadIfInvalid = false);
    static HamJet::Types::HJTypes::Discrete PowerExternalCAN5VOK(bool blockingReadIfInvalid = false);

    static HamJet::Types::HJTypes::Discrete PowerExternalSerial12VOK(bool blockingReadIfInvalid = false);
    static HamJet::Types::HJTypes::Discrete PowerExternalSerial5VOK(bool blockingReadIfInvalid = false);

    // Accessors for the level diagnostics
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power48VCDiagnostic() { return _48VCDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VCDiagnostic() { return _5VCDiagnostic; };
    // NOTE: Not supporting Power5VM, add it as soon as there is a need.
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power3V3Diagnostic() { return _3V3Diagnostic; };

    static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerExternalCAN12VDiagnostic() { return _externalCAN12VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerExternalCAN12VIDiagnostic() { return _externalCAN12VIDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerExternalCAN5VDiagnostic() { return _externalCAN5VDiagnostic; };

    static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerExternalSerial12VDiagnostic() { return _externalSerial12VDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerExternalSerial12VIDiagnostic() { return _externalSerial12VIDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& PowerExternalSerial5VDiagnostic() { return _externalSerial5VDiagnostic; };

    /// PENDING: NCF: Just made up the tick time
    ///
    /// @attribute Handler(CommandTick, 1000)
    ///
    static void Poll();

    static ErrorNo Status;

private:

    static const HamJet::Types::HJTypes::Voltage _48VCLowLimit;
    static const HamJet::Types::HJTypes::Voltage _48VCHighLimit;
    static const HamJet::Types::HJTypes::Voltage _5VCLowLimit;
    static const HamJet::Types::HJTypes::Voltage _5VCHighLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3LowLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3HighLimit;

    static const HamJet::Types::HJTypes::Voltage _externalCAN12VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _externalCAN12VHighLimit;
    static const HamJet::Types::HJTypes::CurrentBipolar _externalCAN12VILowLimit;
    static const HamJet::Types::HJTypes::CurrentBipolar _externalCAN12VIHighLimit;
    static const HamJet::Types::HJTypes::Voltage _externalCAN5VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _externalCAN5VHighLimit;

    static const HamJet::Types::HJTypes::Voltage _externalSerial12VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _externalSerial12VHighLimit;
    static const HamJet::Types::HJTypes::CurrentBipolar _externalSerial12VILowLimit;
    static const HamJet::Types::HJTypes::CurrentBipolar _externalSerial12VIHighLimit;
    static const HamJet::Types::HJTypes::Voltage _externalSerial5VLowLimit;
    static const HamJet::Types::HJTypes::Voltage _externalSerial5VHighLimit;

    ACUacPowerMonitor();

    static void Read48VC();
    static void Read5VC();
    // NOTE: Not supporting 5VM, add it as soon as there is a need.
    static void Read3V3();
    static void ReadExternalCAN12V(bool blocking = false);
    static void ReadExternalCAN12VI(bool blocking = false);
    static void ReadExternalCAN5V(bool blocking = false);
    static void ReadExternalSerial12V(bool blocking = false);
    static void ReadExternalSerial12VI(bool blocking = false);
    static void ReadExternalSerial5V(bool blocking = false);

    static void UpdateExternalCAN12V(bool success, int32_t reading);
    static void UpdateExternalCAN12VI(bool success, int32_t reading);
    static void UpdateExternalCAN5V(bool success, int32_t reading);
    static void UpdateExternalSerial12V(bool success, int32_t reading);
    static void UpdateExternalSerial12VI(bool success, int32_t reading);
    static void UpdateExternalSerial5V(bool success, int32_t reading);

    static VoltageReading _48VC;
    static VoltageReading _5VC;
    // NOTE: Not supporting _5VM, add it as soon as there is a need.
    static VoltageReading _3V3;
    static VoltageReading _externalCAN12V;
    static CurrentReading _externalCAN12VI;
    static VoltageReading _externalCAN5V;
    static VoltageReading _externalSerial12V;
    static CurrentReading _externalSerial12VI;
    static VoltageReading _externalSerial5V;

    static HamJet::RTE::Diagnostics::LevelDiagnostic _48VCDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _5VCDiagnostic;
    // NOTE: Not supporting _5VM, add it as soon as there is a need.
    static HamJet::RTE::Diagnostics::LevelDiagnostic _3V3Diagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _externalCAN12VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _externalCAN12VIDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _externalCAN5VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _externalSerial12VDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _externalSerial12VIDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _externalSerial5VDiagnostic;

    // Array of functors for reading the monitoring variables
    static HamJet::RTE::Patterns::Function<void> _reads[];
    static const uint32_t _readsCount;

};

} // namespace AVX3

#endif //__ACUacPOWERMONITOR__
