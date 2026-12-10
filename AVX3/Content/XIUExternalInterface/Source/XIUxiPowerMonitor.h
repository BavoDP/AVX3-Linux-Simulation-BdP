/// Monitors power supplies on the XIUxi.
///
/// @file XIUxiPowerMonitor.h
/// @date 25/10/2016
///

#ifndef __XIUXIPOWERMONITOR__
#define __XIUXIPOWERMONITOR__

#include "PowerMonitor.h"
#include "MonitoredReading.h"

#include "AVX3Types/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"


namespace AVX3
{
class XIUxiPowerMonitor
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
    static HamJet::Types::HJTypes::Discrete Power5VXOK();
    static HamJet::Types::HJTypes::Discrete Power5VAOK();
    static HamJet::Types::HJTypes::Discrete Power5VBOK();
    static HamJet::Types::HJTypes::Discrete Power3V3OK();
    static HamJet::Types::HJTypes::Discrete Power5VIlluminationReferenceOK();
    static HamJet::Types::HJTypes::Discrete Power5VIlluminationInputOK();

    // Accessors for the level diagnostics
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VXDiagnostic( ) { return _5VXDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VADiagnostic( ) { return _5VADiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VBDiagnostic() { return _5VBDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power3V3Diagnostic() { return _3V3Diagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VIlluminationReferenceDiagnostic( ) { return _5VIlluminationReferenceDiagnostic; };
    static HamJet::RTE::Diagnostics::LevelDiagnostic& Power5VIlluminationInputDiagnostic( ) { return _5VIlluminationInputDiagnostic; };

    /// PENDING: NCF: Just made up the tick time
    ///
    /// @attribute Handler(CommandTick, 1000)
    ///
    static void Poll();

    static ErrorNo Status;

private:

    static const HamJet::Types::HJTypes::Voltage _5VXLowLimit;
    static const HamJet::Types::HJTypes::Voltage _5VXHighLimit;
    static const HamJet::Types::HJTypes::Voltage _5VABLowLimit;
    static const HamJet::Types::HJTypes::Voltage _5VABHighLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3LowLimit;
    static const HamJet::Types::HJTypes::Voltage _3V3HighLimit;
    static const HamJet::Types::HJTypes::Voltage _5VIlluminationReferenceLowLimit;
    static const HamJet::Types::HJTypes::Voltage _5VIlluminationReferenceHighLimit;

    XIUxiPowerMonitor();

    static void Read5VX();
    static void Read5VA();
    static void Read5VB();
    static void Read3V3();
    static void Read5VIlluminationReference();
    static void Read5VIlluminationInput();

    static VoltageReading _5VX;
    static VoltageReading _5VA;
    static VoltageReading _5VB;
    static VoltageReading _3V3;
    static VoltageReading _5VIlluminationReference;
    static VoltageReading _5VIlluminationInput;

    static HamJet::RTE::Diagnostics::LevelDiagnostic _5VXDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _5VADiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _5VBDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _3V3Diagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _5VIlluminationReferenceDiagnostic;
    static HamJet::RTE::Diagnostics::LevelDiagnostic _5VIlluminationInputDiagnostic;
};

} // namespace AVX3

#endif //__XIUxiPOWERMONITOR__
