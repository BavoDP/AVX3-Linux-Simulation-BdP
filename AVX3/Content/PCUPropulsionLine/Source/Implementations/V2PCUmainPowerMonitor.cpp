/// PCUmain v2 device specific power monitoring.
///
///

// Includes
#include "PCUmainPowerMonitor.h"
#include "BatteryInputManager.h"
#include "V2BatteryInputManager.h"
#include "MuxManager.h"
#include "Utilities.h"

#include "Generated/HWMap.h"

#include "AVX3Calibration/PCUmainV2Calibration.h"
#include "AVX3Population/PCUmainV2Population.h"

#include "HJTypes/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Patterns/Functor.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/DataHelpers.h"
#include "HJNetworkComms/NetworkService.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::RTE::Diagnostics;


// Defines & Macros

// Use an anonymous namespace to hide the PCU v2 specific implementation
namespace
{
// Types
class PCUmainPowerReadings : private PCUmainPowerMonitorLimits
{
public:
    // Internal power supply monitoring
    static VoltageReading& Internal5V() { return _5V; }
    static VoltageReading& Internal3V3TC() { return _3V3TC; }
    static VoltageReading& Internal5VIA() { return _5VIA; }
    static VoltageReading& Internal5VIB() { return _5VIB; }
    static VoltageReading& Internal5VM() { return _5VM; }
    static VoltageReading& Internal3V3M() { return _3V3M; }
    static VoltageReading& Internal5VG() { return _5VG; }
    static VoltageReading& Internal3V3G() { return _3V3G; }
    static VoltageReading& Internal3V3() { return _3V3; }

    // Jet Bus A Monitor
    static CurrentReading& JetBusA48VI() { return _jetBusA48VI; }
    static VoltageReading& JetBusA48V() { return _jetBusA48V; }
    static VoltageReading& JetBusA24V() { return _jetBusA24V; }
    static VoltageReading& JetBusA5V() { return _jetBusA5V; }
    static TemperatureReading& JetBusATemp() { return _jetBusATemp; }

    // Jet Bus B Monitor
    static CurrentReading& JetBusB48VI() { return _jetBusB48VI; }
    static VoltageReading& JetBusB48V() { return _jetBusB48V; }
    static VoltageReading& JetBusB24V() { return _jetBusB24V; }
    static VoltageReading& JetBusB5V() { return _jetBusB5V; }
    static TemperatureReading& JetBusBTemp() { return _jetBusBTemp; }

    // Vessel Bus Monitor
    static VoltageReading& VesselBus48V() { return _vesselBus48V; }
    static CurrentReading& VesselBus48VI() { return _vesselBus48VI; }
    static VoltageReading& VesselBus24V() { return _vesselBus24V; }
    static TemperatureReading& VesselBusTemp() { return _vesselBusTemp; }

    // Power In A Monitor
    static VoltageReading& PwrInA24V() { return _pwrInA24V; }
    static VoltageReading& PwrInA24VRaw() { return _pwrInA24VRaw; }
    static VoltageReading& PwrInA3V8() { return _pwrInA3V8; }
    static CurrentReading& PwrInA24VI() { return _pwrInA24VI; }
    static TemperatureReading& PwrInATemp() { return _pwrInATemp; }

    // Power In B Monitor
    static VoltageReading& PwrInB24V() { return _pwrInB24V; }
    static VoltageReading& PwrInB24VRaw() { return _pwrInB24VRaw; }
    static VoltageReading& PwrInB3V8() { return _pwrInB3V8; }
    static CurrentReading& PwrInB24VI() { return _pwrInB24VI; }
    static TemperatureReading& PwrInBTemp() { return _pwrInBTemp; }

    // Gearbox power monitoring
    static VoltageReading& GBPower24VInternal() { return _gbPower24VInternal; }
    static CurrentReading& GBPower24VIInternal() { return _gbPower24VIInternal; }
    static VoltageReading& GBPower24VExternal() { return _gbPower24VExternal; }
    static TemperatureReading& GBPowerTemp() { return _gbPowerTemp; }
    static VoltageReading& GBPower3V8InputDrive() { return _gbPower3V8InputDrive; }
    static VoltageReading& GBPower3V8InputNeutral() { return _gbPower3V8InputNeutral; }
    static VoltageReading& GBPower3V8InputBackflush() { return _gbPower3V8InputBackflush; }

private:
    // Internal power supply monitoring
    static VoltageReading _5V;
    static VoltageReading _3V3TC;
    static VoltageReading _5VIA;
    static VoltageReading _5VIB;
    static VoltageReading _5VM;
    static VoltageReading _3V3M;
    static VoltageReading _5VG;
    static VoltageReading _3V3G;
    static VoltageReading _3V3;

    // Jet Bus A Monitor
    static VoltageReading _jetBusA48V;
    static VoltageReading _jetBusA24V;
    static VoltageReading _jetBusA5V;
    static CurrentReading _jetBusA48VI;
    static TemperatureReading _jetBusATemp;

    // Jet Bus B Monitor
    static VoltageReading _jetBusB48V;
    static VoltageReading _jetBusB24V;
    static VoltageReading _jetBusB5V;
    static CurrentReading _jetBusB48VI;
    static TemperatureReading _jetBusBTemp;

    // Vessel Bus Monitor
    static VoltageReading _vesselBus48V;
    static CurrentReading _vesselBus48VI;
    static VoltageReading _vesselBus24V;
    static TemperatureReading _vesselBusTemp;

    // Power In A Monitor
    static VoltageReading _pwrInA24V;
    static VoltageReading _pwrInA24VRaw;
    static VoltageReading _pwrInA3V8;
    static CurrentReading _pwrInA24VI;
    static TemperatureReading _pwrInATemp;

    // Power In B Monitor
    static VoltageReading _pwrInB24V;
    static VoltageReading _pwrInB24VRaw;
    static VoltageReading _pwrInB3V8;
    static CurrentReading _pwrInB24VI;
    static TemperatureReading _pwrInBTemp;

    // Gearbox power monitoring
    static VoltageReading _gbPower24VInternal;
    static CurrentReading _gbPower24VIInternal;
    static VoltageReading _gbPower24VExternal;
    static TemperatureReading _gbPowerTemp;
    static VoltageReading _gbPower3V8InputDrive;
    static VoltageReading _gbPower3V8InputNeutral;
    static VoltageReading _gbPower3V8InputBackflush;

};


// Local Data
VoltageReading PCUmainPowerReadings::_5V( PowerMonitor::MaxPermittedReadErrors, _5VLowLimit, _5VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading PCUmainPowerReadings::_3V3TC( PowerMonitor::MaxPermittedReadErrors, _3V3TCLowLimit, _3V3TCHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading PCUmainPowerReadings::_5VIA( PowerMonitor::MaxPermittedReadErrors, _5VIALowLimit, _5VIAHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading PCUmainPowerReadings::_5VIB( PowerMonitor::MaxPermittedReadErrors, _5VIBLowLimit, _5VIBHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading PCUmainPowerReadings::_5VM( PowerMonitor::MaxPermittedReadErrors, _5VMLowLimit, _5VMHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading PCUmainPowerReadings::_3V3M( PowerMonitor::MaxPermittedReadErrors, _3V3MLowLimit, _3V3MHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading PCUmainPowerReadings::_5VG( PowerMonitor::MaxPermittedReadErrors, _5VGLowLimit, _5VGHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading PCUmainPowerReadings::_3V3G( PowerMonitor::MaxPermittedReadErrors, _3V3GLowLimit, _3V3GHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading PCUmainPowerReadings::_3V3( PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3HighLimit, PowerMonitor::VoltageFaultHysteresis );
CurrentReading PCUmainPowerReadings::_jetBusA48VI( PowerMonitor::MaxPermittedReadErrors );
VoltageReading PCUmainPowerReadings::_jetBusA48V( PowerMonitor::MaxPermittedReadErrors, _JetBusA48VLowLimit, _JetBusA48VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading PCUmainPowerReadings::_jetBusA24V( PowerMonitor::MaxPermittedReadErrors, _JetBusA24VLowLimit, _JetBusA24VHighLimit, PowerMonitor::VoltageFaultHysteresis );
TemperatureReading PCUmainPowerReadings::_jetBusATemp( PowerMonitor::MaxPermittedReadErrors );
VoltageReading PCUmainPowerReadings::_jetBusB48V( PowerMonitor::MaxPermittedReadErrors, _JetBusB48VLowLimit, _JetBusB48VHighLimit, PowerMonitor::VoltageFaultHysteresis );
CurrentReading PCUmainPowerReadings::_jetBusB48VI( PowerMonitor::MaxPermittedReadErrors );
VoltageReading PCUmainPowerReadings::_jetBusB24V( PowerMonitor::MaxPermittedReadErrors, _JetBusB24VLowLimit, _JetBusB24VHighLimit, PowerMonitor::VoltageFaultHysteresis );
TemperatureReading PCUmainPowerReadings::_jetBusBTemp( PowerMonitor::MaxPermittedReadErrors );
VoltageReading PCUmainPowerReadings::_jetBusA5V( PowerMonitor::MaxPermittedReadErrors, _JetBusA5VLowLimit, _JetBusA5VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading PCUmainPowerReadings::_jetBusB5V( PowerMonitor::MaxPermittedReadErrors, _JetBusB5VLowLimit, _JetBusB5VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading PCUmainPowerReadings::_vesselBus48V( PowerMonitor::MaxPermittedReadErrors, _VesselBus48VLowLimit, _VesselBus48VHighLimit, PowerMonitor::VoltageFaultHysteresis );
CurrentReading PCUmainPowerReadings::_vesselBus48VI( PowerMonitor::MaxPermittedReadErrors );
VoltageReading PCUmainPowerReadings::_vesselBus24V( PowerMonitor::MaxPermittedReadErrors, _VesselBus24VLowLimit, _VesselBus24VHighLimit, PowerMonitor::VoltageFaultHysteresis );
TemperatureReading PCUmainPowerReadings::_vesselBusTemp( PowerMonitor::MaxPermittedReadErrors );
// The fault low limit for the PwrInA the same as the battery switch threshold
VoltageReading PCUmainPowerReadings::_pwrInA24V( PCUmainPowerMonitor::MaxPermittedReadErrorsHighPriority, BatteryInputManager::BatterySwitchThreshold, _PwrInA24VHighLimit, PowerMonitor::VoltageFaultHysteresis );
// No fault is raised on raw reading. This is mainly for logging purpose.
VoltageReading PCUmainPowerReadings::_pwrInA24VRaw( PowerMonitor::MaxPermittedReadErrors, Voltage::Minimum, Voltage::Maximum, PowerMonitor::VoltageFaultHysteresis );
VoltageReading PCUmainPowerReadings::_pwrInA3V8( PowerMonitor::MaxPermittedReadErrors, _PwrInA3V8LowLimit, _PwrInA3V8HighLimit, PowerMonitor::VoltageFaultHysteresis );
CurrentReading PCUmainPowerReadings::_pwrInA24VI( PowerMonitor::MaxPermittedReadErrors );
TemperatureReading PCUmainPowerReadings::_pwrInATemp( PowerMonitor::MaxPermittedReadErrors );
// The fault low limit for the PwrInB the same as the battery switch threshold
VoltageReading PCUmainPowerReadings::_pwrInB24V( PCUmainPowerMonitor::MaxPermittedReadErrorsHighPriority, BatteryInputManager::BatterySwitchThreshold, _PwrInB24VHighLimit, PowerMonitor::VoltageFaultHysteresis );
// No fault is raised on raw reading. This is mainly for logging purpose.
VoltageReading PCUmainPowerReadings::_pwrInB24VRaw( PowerMonitor::MaxPermittedReadErrors, Voltage::Minimum, Voltage::Maximum, PowerMonitor::VoltageFaultHysteresis );
VoltageReading PCUmainPowerReadings::_pwrInB3V8( PowerMonitor::MaxPermittedReadErrors, _PwrInB3V8LowLimit, _PwrInB3V8HighLimit, PowerMonitor::VoltageFaultHysteresis );
CurrentReading PCUmainPowerReadings::_pwrInB24VI( PowerMonitor::MaxPermittedReadErrors );
TemperatureReading PCUmainPowerReadings::_pwrInBTemp( PowerMonitor::MaxPermittedReadErrors );
VoltageReading PCUmainPowerReadings::_gbPower24VInternal( PowerMonitor::MaxPermittedReadErrors, _GBPower24VInternalLowLimit, _GBPower24VInternalHighLimit, PowerMonitor::VoltageFaultHysteresis );
CurrentReading PCUmainPowerReadings::_gbPower24VIInternal( PowerMonitor::MaxPermittedReadErrors );
VoltageReading PCUmainPowerReadings::_gbPower24VExternal( PowerMonitor::MaxPermittedReadErrors, _GBPower24VExternalLowLimit, _GBPower24VExternalHighLimit, PowerMonitor::VoltageFaultHysteresis );
TemperatureReading PCUmainPowerReadings::_gbPowerTemp( PowerMonitor::MaxPermittedReadErrors );
VoltageReading PCUmainPowerReadings::_gbPower3V8InputDrive( PowerMonitor::MaxPermittedReadErrors, _GBPower3V8InputDriveLowLimit, _GBPower3V8InputDriveHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading PCUmainPowerReadings::_gbPower3V8InputNeutral( PowerMonitor::MaxPermittedReadErrors, _GBPower3V8InputNeutralLowLimit, _GBPower3V8InputNeutralHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading PCUmainPowerReadings::_gbPower3V8InputBackflush( PowerMonitor::MaxPermittedReadErrors, _GBPower3V8InputBackflushLowLimit, _GBPower3V8InputBackflushHighLimit, PowerMonitor::VoltageFaultHysteresis );


// Diagnostics
LevelDiagnostic _5VDiagnostic;
LevelDiagnostic _3V3TCDiagnostic;
LevelDiagnostic _5VIADiagnostic;
LevelDiagnostic _5VIBDiagnostic;
LevelDiagnostic _5VMDiagnostic;
LevelDiagnostic _3V3MDiagnostic;
LevelDiagnostic _5VGDiagnostic;
LevelDiagnostic _3V3GDiagnostic;
LevelDiagnostic _3V3Diagnostic;
LevelDiagnostic _jetBusA48VDiagnostic;
LevelDiagnostic _jetBusA48VIDiagnostic;
LevelDiagnostic _jetBusA5VDiagnostic;
LevelDiagnostic _jetBusA24VDiagnostic;
LevelDiagnostic _jetBusATempDiagnostic;
LevelDiagnostic _jetBusB48VDiagnostic;
LevelDiagnostic _jetBusB48VIDiagnostic;
LevelDiagnostic _jetBusB5VDiagnostic;
LevelDiagnostic _jetBusB24VDiagnostic;
LevelDiagnostic _jetBusBTempDiagnostic;
LevelDiagnostic _vesselBus48VDiagnostic;
LevelDiagnostic _vesselBus48VIDiagnostic;
LevelDiagnostic _vesselBus24VDiagnostic;
LevelDiagnostic _vesselBusTempDiagnostic;
LevelDiagnostic _pwrInA24VDiagnostic;
LevelDiagnostic _pwrInA24VRawDiagnostic;
LevelDiagnostic _pwrInA3V8Diagnostic;
LevelDiagnostic _pwrInA24VIDiagnostic;
LevelDiagnostic _pwrInATempDiagnostic;
LevelDiagnostic _pwrInB24VDiagnostic;
LevelDiagnostic _pwrInB24VRawDiagnostic;
LevelDiagnostic _pwrInB3V8Diagnostic;
LevelDiagnostic _pwrInB24VIDiagnostic;
LevelDiagnostic _pwrInBTempDiagnostic;
LevelDiagnostic _gbPower24VInternalDiagnostic;
LevelDiagnostic _gbPower24VIInternalDiagnostic;
LevelDiagnostic _gbPower24VExternalDiagnostic;
LevelDiagnostic _gbPowerTempDiagnostic;
LevelDiagnostic _gbPower3V8InputDriveDiagnostic;
LevelDiagnostic _gbPower3V8InputNeutralDiagnostic;
LevelDiagnostic _gbPower3V8InputBackflushDiagnostic;

// Power 5VS Diagnostic is not fitted on PCUmain v2
LevelDiagnostic _NotFittedDiagnostic;

}
// namespace


// Constant Data

// "If a constexpr static data member (since C++11) is odr-used,
//  a definition at namespace scope is still required, but it cannot have an initializer.
//  This definition is deprecated for constexpr data members (since C++17)."
constexpr Voltage PCUmainPowerMonitorLimits::_PwrInA24VHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_PwrInB24VHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_PwrInA3V8HighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_PwrInA3V8LowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_PwrInB3V8HighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_PwrInB3V8LowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_5VLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_5VHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_5VSLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_5VSHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_3V3TCLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_3V3TCHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_5VIALowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_5VIAHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_5VIBLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_5VIBHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_5VMLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_5VMHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_3V3MLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_3V3MHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_5VGLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_5VGHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_3V3GLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_3V3GHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_3V3LowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_3V3HighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_JetBusA48VLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_JetBusA48VHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_JetBusA24VLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_JetBusA24VHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_JetBusA5VLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_JetBusA5VHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_JetBusB48VLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_JetBusB48VHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_JetBusB24VLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_JetBusB24VHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_JetBusB5VLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_JetBusB5VHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_VesselBus48VLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_VesselBus48VHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_VesselBus24VLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_VesselBus24VHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_GBPower24VInternalLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_GBPower24VInternalHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_GBPower24VExternalLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_GBPower24VExternalHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_GBPower3V8InputDriveLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_GBPower3V8InputDriveHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_GBPower3V8InputNeutralLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_GBPower3V8InputNeutralHighLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_GBPower3V8InputBackflushLowLimit;
constexpr Voltage PCUmainPowerMonitorLimits::_GBPower3V8InputBackflushHighLimit;


// Local Functions

// Use an anonymous namespace to hide the PCU v2 specific implementation
namespace
{
const bool _Trace = false;

// Methods for reading the monitoring variables
void Read5V();
void Read3V3TC();
void Read5VIA( bool blocking = false );
void Read5VIB( bool blocking = false );
void Read5VM();
void Read3V3M();
void Read5VG();
void Read3V3G();
void ReadJetBusA48V( bool blocking = false );
void ReadJetBusA48VI();
void ReadJetBusA24V();
void ReadJetBusA5V();
void ReadJetBusATemp();
void ReadJetBusB48V( bool blocking = false );
void ReadJetBusB48VI();
void ReadJetBusB24V();
void ReadJetBusB5V();
void ReadJetBusBTemp();
void ReadVesselBus48V();
void ReadVesselBus48VI();
void ReadVesselBus24V();
void ReadVesselBusTemp();
void ReadPwrInA24V( bool blocking = false );
void ReadPwrInA24VRaw();
void ReadPwrInA3V8();
void ReadPwrInA24VI();
void ReadPwrInATemp();
void ReadPwrInB24V( bool blocking = false );
void ReadPwrInB24VRaw();
void ReadPwrInB3V8();
void ReadPwrInB24VI();
void ReadPwrInBTemp();
void ReadGBPower24VInternal();
void ReadGBPower24VIInternal();
void ReadGBPower24VExternal();
void ReadGBPowerTemp();
void ReadGBPower3V8InputDrive();
void ReadGBPower3V8InputNeutral();
void ReadGBPower3V8InputBackflush();
void Read3V3();

void UpdateJetBusA48V( bool success, int32_t reading );
void UpdateJetBusA48VI( bool success, int32_t reading );
void UpdateJetBusA24V( bool success, int32_t reading );
void UpdateJetBusA5V( bool success, int32_t reading );
void UpdateJetBusATemp( bool success, int32_t reading );
void UpdateJetBusB48V( bool success, int32_t reading );
void UpdateJetBusB48VI( bool success, int32_t reading );
void UpdateJetBusB24V( bool success, int32_t reading );
void UpdateJetBusB5V( bool success, int32_t reading );
void UpdateJetBusBTemp( bool success, int32_t reading );
void UpdateVesselBus48V( bool success, int32_t reading );
void UpdateVesselBus48VI( bool success, int32_t reading );
void UpdateVesselBus24V( bool success, int32_t reading );
void UpdateVesselBusTemp( bool success, int32_t reading );
void UpdatePwrInA24V( bool success, int32_t reading );
void UpdatePwrInA24VRaw( bool success, int32_t reading );
void UpdatePwrInA3V8( bool success, int32_t reading );
void UpdatePwrInA24VI( bool success, int32_t reading );
void UpdatePwrInATemp( bool success, int32_t reading );
void UpdatePwrInB24V( bool success, int32_t reading );
void UpdatePwrInB24VRaw( bool success, int32_t reading );
void UpdatePwrInB3V8( bool success, int32_t reading );
void UpdatePwrInB24VI( bool success, int32_t reading );
void UpdatePwrInBTemp( bool success, int32_t reading );
void UpdateGBPower24VInternal( bool success, int32_t reading );
void UpdateGBPower24VIInternal( bool success, int32_t reading );
void UpdateGBPower24VExternal( bool success, int32_t reading );
void UpdateGBPowerTemp( bool success, int32_t reading );
void UpdateGBPower3V8InputDrive( bool success, int32_t reading );
void UpdateGBPower3V8InputNeutral( bool success, int32_t reading );
void UpdateGBPower3V8InputBackflush( bool success, int32_t reading );
void UpdateMicroPowerA5VI( bool success, int32_t reading );
void UpdateMicroPowerB5VI( bool success, int32_t reading );


static HamJet::RTE::Patterns::Function<void, bool> _highPriorityReads[] =
{
    // These are monitored at high priority because
    // we do software battery switching base on their status.
    Read5VIA,
    Read5VIB
};

static HamJet::RTE::Patterns::Function<void> _lowPriorityReads1[] =
{
    // These are separated from the rest of the low priority reads
    // because we need to report their status to the outside world.
    // Both low priority sets are polled at the same rate, but since
    // there are less items in set 1 each item gets polled more often.
    Function<void>( [] { return ReadPwrInA24V(); } ),
    Function<void>( [] { return ReadPwrInB24V(); } )
};

static HamJet::RTE::Patterns::Function<void> _lowPriorityReads2[] =
{
    Read5V,
    Read3V3TC,
    Read5VM,
    Read3V3M,
    Read5VG,
    Read3V3G,
    Read3V3,
    Function<void>( [] { return ReadJetBusA48V(); } ),
    ReadJetBusA48VI,
    ReadJetBusA24V,
    ReadJetBusA5V,
    ReadJetBusATemp,
    Function<void>( [] { return ReadJetBusB48V(); } ),
    ReadJetBusB48VI,
    ReadJetBusB24V,
    ReadJetBusB5V,
    ReadJetBusBTemp,
    ReadVesselBus48V,
    ReadVesselBus48VI,
    ReadVesselBus24V,
    ReadVesselBusTemp,
    ReadPwrInA24VRaw,
    ReadPwrInA3V8,
    ReadPwrInA24VI,
    ReadPwrInATemp,
    ReadPwrInB24VRaw,
    ReadPwrInB3V8,
    ReadPwrInB24VI,
    ReadPwrInBTemp,
    ReadGBPower24VInternal,
    ReadGBPower24VIInternal,
    ReadGBPower24VExternal,
    ReadGBPowerTemp,
    ReadGBPower3V8InputDrive,
    ReadGBPower3V8InputNeutral,
    ReadGBPower3V8InputBackflush
};

static WrapCounter<uint_fast8_t> _highPriorityCounter( NUM_ELEMS( _highPriorityReads ) - 1 );
static WrapCounter<uint_fast8_t> _lowPriority1Counter( NUM_ELEMS( _lowPriorityReads1 ) - 1 );
static WrapCounter<uint_fast8_t> _lowPriority2Counter( NUM_ELEMS( _lowPriorityReads2 ) - 1 );

}
// namespace


// Class Implementation

ErrorNo PCUmainPowerMonitor::Status = ErrorNotInitialised;


void PCUmainPowerMonitor::Init()
{
    PowerMonitor::Init( HWMap::ADCChannel::ADC1_VTS );

    Status = ( IsInRange( (Voltage)PCUmainV2Calibration::InternalADCVREF ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::MON5VRHigh ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::MON5VRLow ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::MON3V3TCRHigh ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::MON3V3TCRLow ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::MON5VIARHigh ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::MON5VIARLow ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::MON5VIBRHigh ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::MON5VIBRLow ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::MON5VMRHigh ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::MON5VMRLow ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::MON3V3MRHigh ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::MON3V3MRLow ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::MON5VGRHigh ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::MON5VGRLow ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::MON3V3GRHigh ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::MON3V3GRLow ) &&
        IsInRange( (ResistanceSuperLow)PCUmainV2Population::JETBUSA48VRShunt ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::JETBUSA24VRHigh ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::JETBUSA24VRLow ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::JETBUSA5VRHigh ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::JETBUSA5VRLow ) &&
        IsInRange( (ResistanceSuperLow)PCUmainV2Population::JETBUSB48VRShunt ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::JETBUSB24VRHigh ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::JETBUSB24VRLow ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::JETBUSB5VRHigh ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::JETBUSB5VRLow ) &&
        IsInRange( (ResistanceSuperLow)PCUmainV2Population::VESSELBUS48VRShunt ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::VESSELBUS24VRHigh ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::VESSELBUS24VRLow ) &&
        IsInRange( (ResistanceSuperLow)PCUmainV2Population::PWRINA24VRShunt ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::PWRINA24VS4RHigh ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::PWRINA24VS4RLow ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::PWRINA3V8PWRRHigh ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::PWRINA3V8PWRRLow ) &&
        IsInRange( (ResistanceSuperLow)PCUmainV2Population::PWRINB24VRShunt ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::PWRINB24VS4RHigh ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::PWRINB24VS4RLow ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::PWRINB3V8PWRRHigh ) &&
        IsInRange( (ResistanceHigh)PCUmainV2Population::PWRINB3V8PWRRLow ) &&

        IsInRange( (ResistanceSuperLow)PCUmainV2Population::GBDRIVERShunt ) &&
        IsInRange( (ResistanceSuperLow)PCUmainV2Population::GBNEUTRALRShunt ) &&
        IsInRange( (ResistanceSuperLow)PCUmainV2Population::GBBACKFLUSHRShunt ) &&

        IsInRange( (Voltage)PCUmainV2Calibration::MicroPowerMonitorADCVREF ) &&
        IsInRange( (Voltage)PCUmainV2Calibration::GBMonitorControlADCVREF ) &&

        // These can legitimately be "Not Fitted"
        IsValid( (ResistanceSuperLow)PCUmainV2Population::GBPOWER24VINTRShunt ) &&
        IsValid( (ResistanceHigh)PCUmainV2Population::GBPOWER24VERHigh ) &&
        IsValid( (ResistanceHigh)PCUmainV2Population::GBPOWER24VERLow ) ) ? ErrorOK : ErrorInvalid;

    _DEBUG_ASSERT_( Status == ErrorOK );

    // The monitoring variables are set to NotFitted by default,
    // which WON'T cause the fault monitor to fault (the idea being to prevent
    // faulting before we have polled or when we don't have the Mux).
    //
    // If the population values are bad, set the monitoring variables to error so
    // that the fault monitor WILL fault on them - we can't read them, and we're never
    // going to be able to.
    //
    // PENDING - Could make some improvements here by checking the population values for every
    // voltage separately, and only setting the ones we can't read to error, then in Poll
    // read as much we can so that one bad value doesn't prevent us doing *any* monitoring.
    // This would increase code complexity and memory usage so has been deferred for now.
    if ( Status != ErrorOK )
    {
        PCUmainPowerReadings::Internal5V().SetError();
        PCUmainPowerReadings::Internal3V3TC().SetError();
        PCUmainPowerReadings::Internal5VIA().SetError();
        PCUmainPowerReadings::Internal5VIB().SetError();
        PCUmainPowerReadings::Internal5VM().SetError();
        PCUmainPowerReadings::Internal3V3M().SetError();
        PCUmainPowerReadings::Internal5VG().SetError();
        PCUmainPowerReadings::Internal3V3G().SetError();
        PCUmainPowerReadings::Internal3V3().SetError();
        PCUmainPowerReadings::JetBusA48V().SetError();
        PCUmainPowerReadings::JetBusA48VI().SetError();
        PCUmainPowerReadings::JetBusA24V().SetError();
        PCUmainPowerReadings::JetBusA5V().SetError();
        PCUmainPowerReadings::JetBusATemp().SetError();
        PCUmainPowerReadings::JetBusB48V().SetError();
        PCUmainPowerReadings::JetBusB48VI().SetError();
        PCUmainPowerReadings::JetBusB24V().SetError();
        PCUmainPowerReadings::JetBusB5V().SetError();
        PCUmainPowerReadings::JetBusBTemp().SetError();
        PCUmainPowerReadings::VesselBus48V().SetError();
        PCUmainPowerReadings::VesselBus48VI().SetError();
        PCUmainPowerReadings::VesselBus24V().SetError();
        PCUmainPowerReadings::VesselBusTemp().SetError();
        PCUmainPowerReadings::PwrInA24V().SetError();
        PCUmainPowerReadings::PwrInA24VRaw().SetError();
        PCUmainPowerReadings::PwrInA3V8().SetError();
        PCUmainPowerReadings::PwrInA24VI().SetError();
        PCUmainPowerReadings::PwrInATemp().SetError();
        PCUmainPowerReadings::PwrInB24V().SetError();
        PCUmainPowerReadings::PwrInB24VRaw().SetError();
        PCUmainPowerReadings::PwrInB3V8().SetError();
        PCUmainPowerReadings::PwrInB24VI().SetError();
        PCUmainPowerReadings::PwrInBTemp().SetError();
        PCUmainPowerReadings::GBPower24VInternal().SetError();
        PCUmainPowerReadings::GBPower24VIInternal().SetError();
        PCUmainPowerReadings::GBPower24VExternal().SetError();
        PCUmainPowerReadings::GBPowerTemp().SetError();
        PCUmainPowerReadings::GBPower3V8InputDrive().SetError();
        PCUmainPowerReadings::GBPower3V8InputNeutral().SetError();
        PCUmainPowerReadings::GBPower3V8InputBackflush().SetError();
    }

    // Power 5VS Diagnostic is not fitted on PCUmain v2
    _NotFittedDiagnostic.Update( Voltage::NotFitted );
}

void PCUmainPowerMonitor::Reset()
{
    // Internal power supply monitoring
    PCUmainPowerReadings::Internal5V().Update( Voltage::NotFitted );
    PCUmainPowerReadings::Internal3V3TC().Update( Voltage::NotFitted );
    PCUmainPowerReadings::Internal5VIA().Update( Voltage::NotFitted );
    PCUmainPowerReadings::Internal5VIB().Update( Voltage::NotFitted );
    PCUmainPowerReadings::Internal5VM().Update( Voltage::NotFitted );
    PCUmainPowerReadings::Internal3V3M().Update( Voltage::NotFitted );
    PCUmainPowerReadings::Internal5VG().Update( Voltage::NotFitted );
    PCUmainPowerReadings::Internal3V3G().Update( Voltage::NotFitted );
    PCUmainPowerReadings::Internal3V3().Update( Voltage::NotFitted );
    // Jet Bus A Monitor
    PCUmainPowerReadings::JetBusA48V().Update( Voltage::NotFitted );
    PCUmainPowerReadings::JetBusA48VI().Update( CurrentBipolar::NotFitted );
    PCUmainPowerReadings::JetBusA24V().Update( Voltage::NotFitted );
    PCUmainPowerReadings::JetBusA5V().Update( Voltage::NotFitted );
    PCUmainPowerReadings::JetBusATemp().Update( TemperatureBipolarShortish::NotFitted );
    // Jet Bus B Monitor
    PCUmainPowerReadings::JetBusB48V().Update( Voltage::NotFitted );
    PCUmainPowerReadings::JetBusB48VI().Update( CurrentBipolar::NotFitted );
    PCUmainPowerReadings::JetBusB24V().Update( Voltage::NotFitted );
    PCUmainPowerReadings::JetBusB5V().Update( Voltage::NotFitted );
    PCUmainPowerReadings::JetBusBTemp().Update( TemperatureBipolarShortish::NotFitted );
    // Vessel Bus Monitor
    PCUmainPowerReadings::VesselBus48V().Update( Voltage::NotFitted );
    PCUmainPowerReadings::VesselBus48VI().Update( CurrentBipolar::NotFitted );
    PCUmainPowerReadings::VesselBus24V().Update( Voltage::NotFitted );
    PCUmainPowerReadings::VesselBusTemp().Update( TemperatureBipolarShortish::NotFitted );
    // Power In A Monitor
    PCUmainPowerReadings::PwrInA24V().Update( Voltage::NotFitted );
    PCUmainPowerReadings::PwrInA24VRaw().Update( Voltage::NotFitted );
    PCUmainPowerReadings::PwrInA3V8().Update( Voltage::NotFitted );
    PCUmainPowerReadings::PwrInA24VI().Update( CurrentBipolar::NotFitted );
    PCUmainPowerReadings::PwrInATemp().Update( TemperatureBipolarShortish::NotFitted );
    // Power In B Monitor
    PCUmainPowerReadings::PwrInB24V().Update( Voltage::NotFitted );
    PCUmainPowerReadings::PwrInB24VRaw().Update( Voltage::NotFitted );
    PCUmainPowerReadings::PwrInB3V8().Update( Voltage::NotFitted );
    PCUmainPowerReadings::PwrInB24VI().Update( CurrentBipolar::NotFitted );
    PCUmainPowerReadings::PwrInBTemp().Update( TemperatureBipolarShortish::NotFitted );
    // Gearbox power monitoring
    PCUmainPowerReadings::GBPower24VInternal().Update( Voltage::NotFitted );
    PCUmainPowerReadings::GBPower24VIInternal().Update( CurrentBipolar::NotFitted );
    PCUmainPowerReadings::GBPower24VExternal().Update( Voltage::NotFitted );
    PCUmainPowerReadings::GBPowerTemp().Update( TemperatureBipolarShortish::NotFitted );
    PCUmainPowerReadings::GBPower3V8InputDrive().Update( Voltage::NotFitted );
    PCUmainPowerReadings::GBPower3V8InputNeutral().Update( Voltage::NotFitted );
    PCUmainPowerReadings::GBPower3V8InputBackflush().Update( Voltage::NotFitted );
}

void PCUmainPowerMonitor::Poll()
{
    // Below is how the 3 power read sets are scheduled:
    //
    //     SW&L1     SW&L2     SW&L1     SW&L2
    //  |----|----|----|----|----|----|----|----|
    // 5VA       5VB       5VA       5VB       5VA
    //
    // The longest delay on battery switching is less than 250ms (assuming 5VA is faulty right after it is read).
    // PowerInValuesUpdated is called every 200ms.

    if ( Status == ErrorNo::ErrorOK )
    {
        static bool lastReadWasHighPriority = false;
        static bool lastLowPriorityReadWasOn1 = false;

        if ( !lastReadWasHighPriority )
        {
            _highPriorityReads[ _highPriorityCounter.Value() ]( false );
            _highPriorityCounter.Increment();

            if ( lastLowPriorityReadWasOn1 )
            {
                // One of the Power In 24 V values have been recently updated.
                // Let other things know - e.g. the code responsible for battery monitoring.
                // NOTE: PCU V2 does not switch battery base on Power In 24 V!
                PowerInValuesUpdated( false );
            }
        }
        else
        {
            // ONE the internal power 5 V values have been recently updated.
            // Check if we need to switch battery now! #5826
            V2BatteryInputManager::CheckBatterySwitchingCondition( _highPriorityCounter.Value() == 0 );

            // Now read the low priority ones...
            // Which set are we reading this time?
            auto* plowPriorityReads = lastLowPriorityReadWasOn1 ? _lowPriorityReads2 : _lowPriorityReads1 ;
            auto* plowPriorityCounter = lastLowPriorityReadWasOn1 ? &_lowPriority2Counter : &_lowPriority1Counter;

            // Read!
            plowPriorityReads[ plowPriorityCounter->Value() ]();
            plowPriorityCounter->Increment();

            // Alternate between the two low priority sets
            lastLowPriorityReadWasOn1 = !lastLowPriorityReadWasOn1;
        }

        // Alternate between the high and low priority sets
        lastReadWasHighPriority = !lastReadWasHighPriority;
    }
}

Discrete PCUmainPowerMonitor::Power5VOK()
{
    return PCUmainPowerReadings::Internal5V().IsOk();
}

// NOTE:- PCUmain-v1 ONLY!
Discrete PCUmainPowerMonitor::Power5VSOK()
{
    return Discrete::NotFitted;
}

// NOTE:- PCUmain-v2 ONLY!
Discrete PCUmainPowerMonitor::Power3V3TCOK()
{
    return PCUmainPowerReadings::Internal3V3TC().IsOk();
}

Discrete PCUmainPowerMonitor::Power5VIAOK()
{
    return PCUmainPowerReadings::Internal5VIA().IsOk();
}

Discrete PCUmainPowerMonitor::Power5VIBOK()
{
    return PCUmainPowerReadings::Internal5VIB().IsOk();
}

Discrete PCUmainPowerMonitor::Power5VMOK()
{
    return PCUmainPowerReadings::Internal5VM().IsOk();
}

Discrete PCUmainPowerMonitor::Power3V3MOK()
{
    return PCUmainPowerReadings::Internal3V3M().IsOk();
}

// NOTE:- PCUmain-v2 ONLY!
Discrete PCUmainPowerMonitor::Power5VGOK()
{
    return PCUmainPowerReadings::Internal5VG().IsOk();
}

// NOTE:- PCUmain-v2 ONLY!
Discrete PCUmainPowerMonitor::Power3V3GOK()
{
    return PCUmainPowerReadings::Internal3V3G().IsOk();
}

Discrete PCUmainPowerMonitor::Power3V3OK()
{
    return PCUmainPowerReadings::Internal3V3().IsOk();
}

Discrete PCUmainPowerMonitor::PowerJetBusA48VOK( bool blockingReadIfInvalid /* = false */ )
{
    if ( blockingReadIfInvalid && !IsInRange( PCUmainPowerReadings::JetBusA48V().Value() ) )
    {
        ReadJetBusA48V( true );
    }
    return PCUmainPowerReadings::JetBusA48V().IsOk();
}

Discrete PCUmainPowerMonitor::PowerJetBusA24VOK()
{
    return PCUmainPowerReadings::JetBusA24V().IsOk();
}

Discrete PCUmainPowerMonitor::PowerJetBusA5VOK()
{
    return PCUmainPowerReadings::JetBusA5V().IsOk();
}

Discrete PCUmainPowerMonitor::PowerJetBusB48VOK( bool blockingReadIfInvalid /* = false */ )
{
    if ( blockingReadIfInvalid && !IsInRange( PCUmainPowerReadings::JetBusB48V().Value() ) )
    {
        ReadJetBusB48V( true );
    }
    return PCUmainPowerReadings::JetBusB48V().IsOk();
}

Discrete PCUmainPowerMonitor::PowerJetBusB24VOK()
{
    return PCUmainPowerReadings::JetBusB24V().IsOk();
}

Discrete PCUmainPowerMonitor::PowerJetBusB5VOK()
{
    return PCUmainPowerReadings::JetBusB5V().IsOk();
}

Discrete PCUmainPowerMonitor::PowerVesselBus48VOK()
{
    return PCUmainPowerReadings::VesselBus48V().IsOk();
}

Discrete PCUmainPowerMonitor::PowerVesselBus24VOK()
{
    return PCUmainPowerReadings::VesselBus24V().IsOk();
}

Discrete PCUmainPowerMonitor::PowerInA24VOK( bool blockingReadIfInvalid /* = false */ )
{
    if ( blockingReadIfInvalid && !IsInRange( PCUmainPowerReadings::PwrInA24V().Value() ) )
    {
        ReadPwrInA24V( true );
    }
    return PCUmainPowerReadings::PwrInA24V().IsOk();
}

Discrete PCUmainPowerMonitor::PowerInA3V8OK()
{
    return PCUmainPowerReadings::PwrInA3V8().IsOk();
}

Discrete PCUmainPowerMonitor::PowerInB24VOK( bool blockingReadIfInvalid /* = false */ )
{
    if ( blockingReadIfInvalid && !IsInRange( PCUmainPowerReadings::PwrInB24V().Value() ) )
    {
        ReadPwrInB24V( true );
    }
    return PCUmainPowerReadings::PwrInB24V().IsOk();
}

Discrete PCUmainPowerMonitor::PowerInB3V8OK()
{
    return PCUmainPowerReadings::PwrInB3V8().IsOk();
}

Discrete PCUmainPowerMonitor::PowerGearboxInternal24VOK()
{
    return PCUmainPowerReadings::GBPower24VInternal().IsOk();
}

Discrete PCUmainPowerMonitor::PowerGearboxExternal24VOK()
{
    return PCUmainPowerReadings::GBPower24VExternal().IsOk();
}

Discrete PCUmainPowerMonitor::PowerGearboxInputDrive3V8OK()
{
    return PCUmainPowerReadings::GBPower3V8InputDrive().IsOk();
}

Discrete PCUmainPowerMonitor::PowerGearboxInputNeutral3V8OK()
{
    return PCUmainPowerReadings::GBPower3V8InputNeutral().IsOk();
}

Discrete PCUmainPowerMonitor::PowerGearboxInputBackflush3V8OK()
{
    return PCUmainPowerReadings::GBPower3V8InputBackflush().IsOk();
}



LevelDiagnostic& PCUmainPowerMonitor::Power5VDiagnostic() { return _5VDiagnostic; }
// NOTE:- PCUmain-v1 ONLY!
LevelDiagnostic& PCUmainPowerMonitor::Power5VSDiagnostic() { return _NotFittedDiagnostic; }
// NOTE:- PCUmain-v2 ONLY!
LevelDiagnostic& PCUmainPowerMonitor::Power3V3TCDiagnostic() { return _3V3TCDiagnostic; }
LevelDiagnostic& PCUmainPowerMonitor::Power5VIADiagnostic() { return _5VIADiagnostic; }
LevelDiagnostic& PCUmainPowerMonitor::Power5VIBDiagnostic() { return _5VIBDiagnostic; }
LevelDiagnostic& PCUmainPowerMonitor::Power5VMDiagnostic() { return _5VMDiagnostic; }
LevelDiagnostic& PCUmainPowerMonitor::Power3V3MDiagnostic() { return _3V3MDiagnostic; }
// NOTE:- PCUmain-v2 ONLY!
LevelDiagnostic& PCUmainPowerMonitor::Power5VGDiagnostic() { return _5VGDiagnostic; }
// NOTE:- PCUmain-v2 ONLY!
LevelDiagnostic& PCUmainPowerMonitor::Power3V3GDiagnostic() { return _3V3GDiagnostic; }
LevelDiagnostic& PCUmainPowerMonitor::PowerJetBusA48VDiagnostic() { return _jetBusA48VDiagnostic; }
LevelDiagnostic& PCUmainPowerMonitor::PowerJetBusA24VDiagnostic() { return _jetBusA24VDiagnostic; }
// NOTE:- PCUmain-v2 ONLY!
LevelDiagnostic& PCUmainPowerMonitor::PowerJetBusA5VDiagnostic() { return _jetBusA5VDiagnostic; }
LevelDiagnostic& PCUmainPowerMonitor::PowerJetBusB48VDiagnostic() { return _jetBusB48VDiagnostic; }
LevelDiagnostic& PCUmainPowerMonitor::PowerJetBusB24VDiagnostic() { return _jetBusB24VDiagnostic; }
// NOTE:- PCUmain-v2 ONLY!
LevelDiagnostic& PCUmainPowerMonitor::PowerJetBusB5VDiagnostic() { return _jetBusB5VDiagnostic; }
LevelDiagnostic& PCUmainPowerMonitor::PowerVesselBus48VDiagnostic() { return _vesselBus48VDiagnostic; }
LevelDiagnostic& PCUmainPowerMonitor::PowerVesselBus24VDiagnostic() { return _vesselBus24VDiagnostic; }
LevelDiagnostic& PCUmainPowerMonitor::PowerInA24VDiagnostic() { return _pwrInA24VDiagnostic; }
LevelDiagnostic& PCUmainPowerMonitor::PowerInB24VDiagnostic() { return _pwrInB24VDiagnostic; }
// NOTE:- PCUmain-v2 ONLY!
LevelDiagnostic& PCUmainPowerMonitor::PowerInA24VRawDiagnostic() { return _pwrInA24VRawDiagnostic; }
LevelDiagnostic& PCUmainPowerMonitor::PowerInB24VRawDiagnostic() { return _pwrInB24VRawDiagnostic; }
LevelDiagnostic& PCUmainPowerMonitor::PowerInA3V8Diagnostic() { return _pwrInA3V8Diagnostic; }
LevelDiagnostic& PCUmainPowerMonitor::PowerInB3V8Diagnostic() { return _pwrInB3V8Diagnostic; }
// *** PCUmain-v2 ONLY! ends here.
LevelDiagnostic& PCUmainPowerMonitor::PowerGearboxInternal24VDiagnostic() { return _gbPower24VInternalDiagnostic; }
LevelDiagnostic& PCUmainPowerMonitor::PowerGearboxExternal24VDiagnostic() { return _gbPower24VExternalDiagnostic; }
// NOTE:- PCUmain-v2 ONLY!
LevelDiagnostic& PCUmainPowerMonitor::PowerGearboxInputDrive3V8Diagnostic() { return _gbPower3V8InputDriveDiagnostic; }
LevelDiagnostic& PCUmainPowerMonitor::PowerGearboxInputNeutral3V8Diagnostic() { return _gbPower3V8InputNeutralDiagnostic; }
LevelDiagnostic& PCUmainPowerMonitor::PowerGearboxInputBackflush3V8Diagnostic() { return _gbPower3V8InputBackflushDiagnostic; }
// *** PCUmain-v2 ONLY! ends here.
LevelDiagnostic& PCUmainPowerMonitor::Power3V3Diagnostic() { return _3V3Diagnostic; }



Voltage PCUmainPowerMonitor::PowerInA24V( bool readIfInvalid /* = false */, bool readNow /* = false */ )
{
    if ( (readNow) || (readIfInvalid && !IsInRange( PCUmainPowerReadings::PwrInA24V().Value() )) )
    {
        ReadPwrInA24V( readNow );
    }
    return PCUmainPowerReadings::PwrInA24V().Value();
}

Voltage PCUmainPowerMonitor::PowerInB24V( bool readIfInvalid /* = false */, bool readNow /* = false */ )
{
    if ( (readNow) || (readIfInvalid && !IsInRange( PCUmainPowerReadings::PwrInB24V().Value() )) )
    {
        ReadPwrInB24V( readNow );
    }
    return PCUmainPowerReadings::PwrInB24V().Value();
}



// Use an anonymous namespace to hide the PCU v2 specific implementation
namespace
{

void Read5V()
{
    PCUmainPowerReadings::Internal5V().Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V, (ResistanceHigh)PCUmainV2Population::MON5VRHigh,
                                                                                            (ResistanceHigh)PCUmainV2Population::MON5VRLow ) );
    Trace::WriteLineIf( _Trace, " 5V %u", PCUmainPowerReadings::Internal5V().Value().BaseValue() );
    _5VDiagnostic.Update( PCUmainPowerReadings::Internal5V().Value(), IsInRange );
}

void Read3V3TC()
{
    PCUmainPowerReadings::Internal3V3TC().Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_3V3_T_C, (ResistanceHigh)PCUmainV2Population::MON3V3TCRHigh,
                                                                                                    (ResistanceHigh)PCUmainV2Population::MON3V3TCRLow ) );
    Trace::WriteLineIf( _Trace, " 5VS %u", PCUmainPowerReadings::Internal3V3TC().Value().BaseValue() );
    _3V3TCDiagnostic.Update( PCUmainPowerReadings::Internal3V3TC().Value(), IsInRange );
}

void Read5VIA( bool blocking /*= false*/ )
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateMicroPowerA5VI );
    if ( blocking )
    {
        PCUmainPowerReadings::Internal5VIA().Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V_I_A, ( ResistanceHigh )PCUmainV2Population::MON5VIARHigh,
                                                                                                      ( ResistanceHigh )PCUmainV2Population::MON5VIARLow ) );
        Trace::WriteLineIf( _Trace, " 5VIA %u", PCUmainPowerReadings::Internal5VIA().Value().BaseValue() );
        _5VIADiagnostic.Update( PCUmainPowerReadings::Internal5VIA().Value(), IsInRange );
    }
    else
    {
        HAL::ReadADCAsync( HWMap::ADCMON_5V_I_A, callback );
    }
}

void Read5VIB( bool blocking /*= false*/ )
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateMicroPowerB5VI );
    if ( blocking )
    {
        PCUmainPowerReadings::Internal5VIB().Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V_I_B, ( ResistanceHigh )PCUmainV2Population::MON5VIBRHigh,
                                                                                                      ( ResistanceHigh )PCUmainV2Population::MON5VIBRLow ) );
        Trace::WriteLineIf( _Trace, " 5VIB %u", PCUmainPowerReadings::Internal5VIB().Value().BaseValue() );
        _5VIBDiagnostic.Update( PCUmainPowerReadings::Internal5VIB().Value(), IsInRange );
    }
    else
    {
        HAL::ReadADCAsync( HWMap::ADCMON_5V_I_B, callback );
    }
}

void Read5VM()
{
    PCUmainPowerReadings::Internal5VM().Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V_M, (ResistanceHigh)PCUmainV2Population::MON5VMRHigh,
                                                                                               (ResistanceHigh)PCUmainV2Population::MON5VMRLow ) );
    Trace::WriteLineIf( _Trace, " 5VM %u", PCUmainPowerReadings::Internal5VM().Value().BaseValue() );
    _5VMDiagnostic.Update( PCUmainPowerReadings::Internal5VM().Value(), IsInRange );
}

void Read3V3M()
{
    PCUmainPowerReadings::Internal3V3M().Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_3V3_M, (ResistanceHigh)PCUmainV2Population::MON3V3MRHigh,
                                                                                                 (ResistanceHigh)PCUmainV2Population::MON3V3MRLow ) );
    Trace::WriteLineIf( _Trace, " 3V3M %u", PCUmainPowerReadings::Internal3V3M().Value().BaseValue() );
    _3V3MDiagnostic.Update( PCUmainPowerReadings::Internal3V3M().Value(), IsInRange );
}

void Read5VG()
{
    PCUmainPowerReadings::Internal5VG().Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V_G, (ResistanceHigh)PCUmainV2Population::MON5VGRHigh,
                                                                                               (ResistanceHigh)PCUmainV2Population::MON5VGRLow ) );
    Trace::WriteLineIf( _Trace, " 5VG %u", PCUmainPowerReadings::Internal5VG().Value().BaseValue() );
    _5VGDiagnostic.Update( PCUmainPowerReadings::Internal5VG().Value(), IsInRange );
}

void Read3V3G()
{
    PCUmainPowerReadings::Internal3V3G().Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_3V3_G, (ResistanceHigh)PCUmainV2Population::MON3V3GRHigh,
                                                                                                 (ResistanceHigh)PCUmainV2Population::MON3V3GRLow ) );
    Trace::WriteLineIf( _Trace, " 3V3G %u", PCUmainPowerReadings::Internal3V3G().Value().BaseValue() );
    _3V3GDiagnostic.Update( PCUmainPowerReadings::Internal3V3G().Value(), IsInRange );
}

void Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    PCUmainPowerReadings::Internal3V3().Update( PowerMonitor::ReadVoltage( HWMap::ADC1_VREFINT, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update( PCUmainPowerReadings::Internal3V3().Value(), IsInRange );
}

void ReadJetBusA48V( bool blocking /*= false*/ )
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateJetBusA48V );
    if ( MuxManager::HaveMux() )
    {
        if ( blocking )
        {
            PCUmainPowerReadings::JetBusA48V().Update( PowerMonitor::ReadVoltage( HWMap::ADCJET_BUS_A_VBUS_48V_J2 ) );
            _jetBusA48VDiagnostic.Update( PCUmainPowerReadings::JetBusA48V().Value(), IsInRange );
        }
        else
        {
            HAL::ReadADCAsync( HWMap::ADCJET_BUS_A_VBUS_48V_J2, callback );
        }
    }
    else
    {
        PCUmainPowerReadings::JetBusA48V().Update( Voltage::NotFitted );
        _jetBusA48VDiagnostic.Update( PCUmainPowerReadings::JetBusA48V().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " JetBusA48V %u", PCUmainPowerReadings::JetBusA48V().Value().BaseValue() );
}

void ReadJetBusA48VI()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateJetBusA48VI );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCJET_BUS_A_VSENSE_48V_J3, callback );
    }
    else
    {
        PCUmainPowerReadings::JetBusA48VI().Update( CurrentBipolar::NotFitted );
        _jetBusA48VIDiagnostic.Update( PCUmainPowerReadings::JetBusA48VI().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " JetBusA48VI %d", PCUmainPowerReadings::JetBusA48VI().Value().BaseValue() );
}

void ReadJetBusA24V()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateJetBusA24V );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCJET_BUS_A_VBUS_24V_S, callback );
    }
    else
    {
        PCUmainPowerReadings::JetBusA24V().Update( Voltage::NotFitted );
        _jetBusA24VDiagnostic.Update( PCUmainPowerReadings::JetBusA24V().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " JetBusA24V %u", PCUmainPowerReadings::JetBusA24V().Value().BaseValue() );
}

void ReadJetBusA5V()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateJetBusA5V );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCJET_BUS_A_VSENSE_5V_J, callback );
    }
    else
    {
        PCUmainPowerReadings::JetBusA5V().Update( Voltage::NotFitted );
        _jetBusA5VDiagnostic.Update( PCUmainPowerReadings::JetBusA5V().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " JetBusA5V %u", PCUmainPowerReadings::JetBusA5V().Value().BaseValue() );
}

void ReadJetBusATemp()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateJetBusATemp );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCJET_BUS_A_TEMP, callback );
    }
    else
    {
        PCUmainPowerReadings::JetBusATemp().Update( TemperatureBipolarShortish::NotFitted );
        _jetBusATempDiagnostic.Update( PCUmainPowerReadings::JetBusATemp().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " JetBusATemp %d", PCUmainPowerReadings::JetBusATemp().Value().BaseValue() );
}

void ReadJetBusB48V( bool blocking /*= false*/ )
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateJetBusB48V );
    if ( MuxManager::HaveMux() )
    {
        if ( blocking )
        {
            PCUmainPowerReadings::JetBusB48V().Update( PowerMonitor::ReadVoltage( HWMap::ADCJET_BUS_B_VBUS_48V_J2 ) );
            _jetBusB48VDiagnostic.Update( PCUmainPowerReadings::JetBusB48V().Value(), IsInRange );
        }
        else
        {
            HAL::ReadADCAsync( HWMap::ADCJET_BUS_B_VBUS_48V_J2, callback );
        }
    }
    else
    {
        PCUmainPowerReadings::JetBusB48V().Update( Voltage::NotFitted );
        _jetBusB48VDiagnostic.Update( PCUmainPowerReadings::JetBusB48V().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " JetBusB48V %u", PCUmainPowerReadings::JetBusB48V().Value().BaseValue() );
}

void ReadJetBusB48VI()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateJetBusB48VI );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCJET_BUS_B_VSENSE_48V_J3, callback );
    }
    else
    {
        PCUmainPowerReadings::JetBusB48VI().Update( CurrentBipolar::NotFitted );
        _jetBusB48VIDiagnostic.Update( PCUmainPowerReadings::JetBusB48VI().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " JetBusB48VI %d", PCUmainPowerReadings::JetBusB48VI().Value().BaseValue() );
}

void ReadJetBusB24V()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateJetBusB24V );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCJET_BUS_B_VBUS_24V_S, callback );
    }
    else
    {
        PCUmainPowerReadings::JetBusB24V().Update( Voltage::NotFitted );
        _jetBusB24VDiagnostic.Update( PCUmainPowerReadings::JetBusB24V().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " JetBusB24V %u", PCUmainPowerReadings::JetBusB24V().Value().BaseValue() );
}

void ReadJetBusB5V()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateJetBusB5V );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCJET_BUS_B_VSENSE_5V_J, callback );
    }
    else
    {
        PCUmainPowerReadings::JetBusB5V().Update( Voltage::NotFitted );
        _jetBusB5VDiagnostic.Update( PCUmainPowerReadings::JetBusB5V().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " JetBusB5V %u", PCUmainPowerReadings::JetBusB5V().Value().BaseValue() );
}

void ReadJetBusBTemp()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateJetBusBTemp );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCJET_BUS_B_TEMP, callback );
    }
    else
    {
        PCUmainPowerReadings::JetBusBTemp().Update( TemperatureBipolarShortish::NotFitted );
        _jetBusBTempDiagnostic.Update( PCUmainPowerReadings::JetBusBTemp().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " JetBusBTemp %d", PCUmainPowerReadings::JetBusBTemp().Value().BaseValue() );
}

void ReadVesselBus48V()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateVesselBus48V );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCVESSEL_BUS_VBUS_48V_V2, callback );
    }
    else
    {
        PCUmainPowerReadings::VesselBus48V().Update( Voltage::NotFitted );
        _vesselBus48VDiagnostic.Update( PCUmainPowerReadings::VesselBus48V().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " VesselBus48V %u", PCUmainPowerReadings::VesselBus48V().Value().BaseValue() );
}

void ReadVesselBus48VI()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateVesselBus48VI );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCVESSEL_BUS_VSENSE_48V_V3, callback );
    }
    else
    {
        PCUmainPowerReadings::VesselBus48VI().Update( CurrentBipolar::NotFitted );
        _vesselBus48VIDiagnostic.Update( PCUmainPowerReadings::VesselBus48VI().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " VesselBus48VI %d", PCUmainPowerReadings::VesselBus48VI().Value().BaseValue() );
}

void ReadVesselBus24V()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateVesselBus24V );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCVESSEL_BUS_VBUS_24V_S, callback );
    }
    else
    {
        PCUmainPowerReadings::VesselBus24V().Update( Voltage::NotFitted );
        _vesselBus24VDiagnostic.Update( PCUmainPowerReadings::VesselBus24V().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " VesselBus24V %u", PCUmainPowerReadings::VesselBus24V().Value().BaseValue() );
}

void ReadVesselBusTemp()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateVesselBusTemp );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCVESSEL_BUS_TEMP, callback );
    }
    else
    {
        PCUmainPowerReadings::VesselBusTemp().Update( TemperatureBipolarShortish::NotFitted );
        _vesselBusTempDiagnostic.Update( PCUmainPowerReadings::VesselBusTemp().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " VesselBusTemp %d", PCUmainPowerReadings::VesselBusTemp().Value().BaseValue() );
}

void ReadPwrInA24VRaw()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdatePwrInA24VRaw );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCPWR_IN_A_VBUS_24V_S4, callback );
    }
    else
    {
        PCUmainPowerReadings::PwrInA24VRaw().Update( Voltage::NotFitted );
        _pwrInA24VRawDiagnostic.Update( PCUmainPowerReadings::PwrInA24VRaw().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " PwrInA24VRaw %u", PCUmainPowerReadings::PwrInA24VRaw().Value().BaseValue() );
}

void ReadPwrInA3V8()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdatePwrInA3V8 );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCPWR_IN_A_VSENSE_3V8_PWR, callback );
    }
    else
    {
        PCUmainPowerReadings::PwrInA3V8().Update( Voltage::NotFitted );
        _pwrInA3V8Diagnostic.Update( PCUmainPowerReadings::PwrInA3V8().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " PwrInA3V8 %u", PCUmainPowerReadings::PwrInA3V8().Value().BaseValue() );
}

void ReadPwrInA24VI()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdatePwrInA24VI );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCPWR_IN_A_VSENSE_24V_S3, callback );
    }
    else
    {
        PCUmainPowerReadings::PwrInA24VI().Update( CurrentBipolar::NotFitted );
        _pwrInA24VIDiagnostic.Update( PCUmainPowerReadings::PwrInA24VI().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " PwrInA24VI %d", PCUmainPowerReadings::PwrInA24VI().Value().BaseValue() );
}

void ReadPwrInATemp()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdatePwrInATemp );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCPWR_IN_A_TEMP, callback );
    }
    else
    {
        PCUmainPowerReadings::PwrInATemp().Update( TemperatureBipolarShortish::NotFitted );
        _pwrInATempDiagnostic.Update( PCUmainPowerReadings::PwrInATemp().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " PwrInATemp %d", PCUmainPowerReadings::PwrInATemp().Value().BaseValue() );
}

void ReadPwrInB24VRaw()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdatePwrInB24VRaw );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCPWR_IN_B_VBUS_24V_S4, callback );
    }
    else
    {
        PCUmainPowerReadings::PwrInB24VRaw().Update( Voltage::NotFitted );
        _pwrInB24VRawDiagnostic.Update( PCUmainPowerReadings::PwrInB24VRaw().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " PwrInB24VRaw %u", PCUmainPowerReadings::PwrInB24VRaw().Value().BaseValue() );
}

void ReadPwrInB3V8()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdatePwrInB3V8 );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCPWR_IN_B_VSENSE_3V8_PWR, callback );
    }
    else
    {
        PCUmainPowerReadings::PwrInB3V8().Update( Voltage::NotFitted );
        _pwrInB3V8Diagnostic.Update( PCUmainPowerReadings::PwrInB3V8().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " PwrInB3V8 %u", PCUmainPowerReadings::PwrInB3V8().Value().BaseValue() );
}

void ReadPwrInB24VI()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdatePwrInB24VI );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCPWR_IN_B_VSENSE_24V_S3, callback );
    }
    else
    {
        PCUmainPowerReadings::PwrInB24VI().Update( CurrentBipolar::NotFitted );
        _pwrInB24VIDiagnostic.Update( PCUmainPowerReadings::PwrInB24VI().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " PwrInB24VI %d", PCUmainPowerReadings::PwrInB24VI().Value().BaseValue() );
}

void ReadPwrInBTemp()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdatePwrInBTemp );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCPWR_IN_B_TEMP, callback );
    }
    else
    {
        PCUmainPowerReadings::PwrInBTemp().Update( TemperatureBipolarShortish::NotFitted );
        _pwrInBTempDiagnostic.Update( PCUmainPowerReadings::PwrInBTemp().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " PwrInBTemp %d", PCUmainPowerReadings::PwrInBTemp().Value().BaseValue() );
}

void ReadGBPower24VInternal()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateGBPower24VInternal );
    // Not all board revisions have Gearbox Power monitoring hardware.
    // If the shunt resistor value is "Not Fitted", take this to mean
    // the board can't monitor any of the GBPower24VInternal stuff.
    if ( MuxManager::HaveMux() && (PCUmainV2Population::GBPOWER24VINTRShunt != ResistanceSuperLow::NotFitted) )
    {
        HAL::ReadADCAsync( HWMap::ADCGB_POWER_VBUS_24V_G_INT, callback );
    }
    else
    {
        PCUmainPowerReadings::GBPower24VInternal().Update( Voltage::NotFitted );
        _gbPower24VInternalDiagnostic.Update( PCUmainPowerReadings::GBPower24VInternal().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " GBPower24VInternal %u", PCUmainPowerReadings::GBPower24VInternal().Value().BaseValue() );
}

void ReadGBPower24VIInternal()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateGBPower24VIInternal );
    // Not all board revisions have Gearbox Power monitoring hardware.
    // If the shunt resistor value is "Not Fitted", take this to mean
    // the board can't monitor any of the GBPower24VInternal stuff.
    if ( MuxManager::HaveMux() && (PCUmainV2Population::GBPOWER24VINTRShunt != ResistanceSuperLow::NotFitted) )
    {
        HAL::ReadADCAsync( HWMap::ADCGB_POWER_VSENSE_24V_G_INT, callback );
    }
    else
    {
        PCUmainPowerReadings::GBPower24VIInternal().Update( CurrentBipolar::NotFitted );
        _gbPower24VIInternalDiagnostic.Update( PCUmainPowerReadings::GBPower24VIInternal().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " GBPower24VIInternal %d", PCUmainPowerReadings::GBPower24VIInternal().Value().BaseValue() );
}

void ReadGBPower24VExternal()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateGBPower24VExternal );
    // Not all board revisions have Gearbox Power monitoring hardware.
    // If either of the resistor values are "Not Fitted", take this to mean
    // the board can't monitor the GBPower24VExternal.
    if ( MuxManager::HaveMux() && (PCUmainV2Population::GBPOWER24VERHigh != ResistanceHigh::NotFitted)
        && (PCUmainV2Population::GBPOWER24VERLow != ResistanceHigh::NotFitted) )
    {
        HAL::ReadADCAsync( HWMap::ADCGB_POWER_VBUS_24V_G_E, callback );
    }
    else
    {
        PCUmainPowerReadings::GBPower24VExternal().Update( Voltage::NotFitted );
        _gbPower24VExternalDiagnostic.Update( PCUmainPowerReadings::GBPower24VExternal().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " GBPower24VExternal %u", PCUmainPowerReadings::GBPower24VExternal().Value().BaseValue() );
}

void ReadGBPowerTemp()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateGBPowerTemp );
    // Not all board revisions have Gearbox Power monitoring hardware.
    // If the shunt resistor value is "Not Fitted", take this to mean
    // the board can't monitor any of the GBPowerTemp stuff.
    if ( MuxManager::HaveMux() && (PCUmainV2Population::GBPOWER24VINTRShunt != ResistanceSuperLow::NotFitted) )
    {
        HAL::ReadADCAsync( HWMap::ADCGB_POWER_TEMP, callback );
    }
    else
    {
        PCUmainPowerReadings::GBPowerTemp().Update( TemperatureBipolarShortish::NotFitted );
        _gbPowerTempDiagnostic.Update( PCUmainPowerReadings::GBPowerTemp().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " GBPowerTemp %d", PCUmainPowerReadings::GBPowerTemp().Value().BaseValue() );
}

void ReadGBPower3V8InputDrive()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateGBPower3V8InputDrive );
    // Not all board revisions have Gearbox Power monitoring hardware.
    // If either of the resistor values are "Not Fitted", take this to mean
    // the board can't monitor the GBPower3V8InputDrive.
    if ( MuxManager::HaveMux() && ( PCUmainV2Population::GBDRIVE3V8GIRHigh != ResistanceHigh::NotFitted )
        && ( PCUmainV2Population::GBDRIVE3V8GIRLow != ResistanceHigh::NotFitted ) )
    {
        HAL::ReadADCAsync( HWMap::ADCGB_DRIVE_VBUS_3V8_GI, callback );
    }
    else
    {
        PCUmainPowerReadings::GBPower3V8InputDrive().Update( Voltage::NotFitted );
        _gbPower3V8InputDriveDiagnostic.Update( PCUmainPowerReadings::GBPower3V8InputDrive().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " GBPower3V8InputDrive %u", PCUmainPowerReadings::GBPower3V8InputDrive().Value().BaseValue() );
}

void ReadGBPower3V8InputNeutral()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateGBPower3V8InputNeutral );
    // Not all board revisions have Gearbox Power monitoring hardware.
    // If either of the resistor values are "Not Fitted", take this to mean
    // the board can't monitor the GBPower3V8InputNeutral.
    if ( MuxManager::HaveMux() && ( PCUmainV2Population::GBNEUTRAL3V8GIRHigh != ResistanceHigh::NotFitted )
        && ( PCUmainV2Population::GBNEUTRAL3V8GIRLow != ResistanceHigh::NotFitted ) )
    {
        HAL::ReadADCAsync( HWMap::ADCGB_NEUTRAL_VBUS_3V8_GI, callback );
    }
    else
    {
        PCUmainPowerReadings::GBPower3V8InputNeutral().Update( Voltage::NotFitted );
        _gbPower3V8InputNeutralDiagnostic.Update( PCUmainPowerReadings::GBPower3V8InputNeutral().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " GBPower3V8InputNeutral %u", PCUmainPowerReadings::GBPower3V8InputNeutral().Value().BaseValue() );
}

void ReadGBPower3V8InputBackflush()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateGBPower3V8InputBackflush );
    // Not all board revisions have Gearbox Power monitoring hardware.
    // If either of the resistor values are "Not Fitted", take this to mean
    // the board can't monitor the GBPower3V8InputBackflush.
    if ( MuxManager::HaveMux() && ( PCUmainV2Population::GBBACKFLUSH3V8GIRHigh != ResistanceHigh::NotFitted )
        && ( PCUmainV2Population::GBBACKFLUSH3V8GIRLow != ResistanceHigh::NotFitted ) )
    {
        HAL::ReadADCAsync( HWMap::ADCGB_BACKFLUSH_VBUS_3V8_GI, callback );
    }
    else
    {
        PCUmainPowerReadings::GBPower3V8InputBackflush().Update( Voltage::NotFitted );
        _gbPower3V8InputBackflushDiagnostic.Update( PCUmainPowerReadings::GBPower3V8InputBackflush().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " GBPower3V8InputBackflush %u", PCUmainPowerReadings::GBPower3V8InputBackflush().Value().BaseValue() );
}

void ReadPwrInA24V( bool blocking /*=false*/ )
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdatePwrInA24V );
    if ( MuxManager::HaveMux() )
    {
        if ( blocking )
        {
            PCUmainPowerReadings::PwrInA24V().Update( PowerMonitor::ReadVoltage( HWMap::ADCPWR_IN_A_VBUS_24V_S2 ) );
            _pwrInA24VDiagnostic.Update( PCUmainPowerReadings::PwrInA24V().Value(), IsInRange );
        }
        else
        {
            HAL::ReadADCAsync( HWMap::ADCPWR_IN_A_VBUS_24V_S2, callback );
        }
    }
    else
    {
        PCUmainPowerReadings::PwrInA24V().Update( Voltage::NotFitted );
        _pwrInA24VDiagnostic.Update( PCUmainPowerReadings::PwrInA24V().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " PwrInA24V %u", PCUmainPowerReadings::PwrInA24V().Value().BaseValue() );
}

void ReadPwrInB24V( bool blocking /*=false*/ )
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdatePwrInB24V );
    if ( MuxManager::HaveMux() )
    {
        if ( blocking )
        {
            PCUmainPowerReadings::PwrInB24V().Update( PowerMonitor::ReadVoltage( HWMap::ADCPWR_IN_B_VBUS_24V_S2 ) );
            _pwrInB24VDiagnostic.Update( PCUmainPowerReadings::PwrInB24V().Value(), IsInRange );
        }
        else
        {
            HAL::ReadADCAsync( HWMap::ADCPWR_IN_B_VBUS_24V_S2, callback );
        }
    }
    else
    {
        PCUmainPowerReadings::PwrInB24V().Update( Voltage::NotFitted );
        _pwrInB24VDiagnostic.Update( PCUmainPowerReadings::PwrInB24V().Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, " PwrInB24V %u", PCUmainPowerReadings::PwrInB24V().Value().BaseValue() );
}



void UpdateJetBusA48V( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    Voltage voltage = success ? reading : Voltage::Error;
    PCUmainPowerReadings::JetBusA48V().Update( voltage );
    _jetBusA48VDiagnostic.Update( PCUmainPowerReadings::JetBusA48V().Value(), IsInRange );
}

void UpdateJetBusA48VI( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in uV, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from uV ADC reading to VoltageBipolarLong!" );
    VoltageBipolarLong volts = VoltageBipolarLong{ reading };
    CurrentBipolar current = success ? Utilities::VoltageTo<CurrentBipolar>( volts,
                                                                             ResistanceSuperLow{ PCUmainV2Population::JETBUSA48VRShunt } )
                                     : CurrentBipolar::Error;
    PCUmainPowerReadings::JetBusA48VI().Update( current );
    _jetBusA48VIDiagnostic.Update( PCUmainPowerReadings::JetBusA48VI().Value(), IsInRange );
}

void UpdateJetBusA24V( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in *mV*, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from mV ADC reading to VoltageBipolarLong!" );
    Voltage voltage = success ? PowerMonitor::CalculateVoltage( VoltageBipolarLong{ reading * 1000L },
                                                                (ResistanceHigh)PCUmainV2Population::JETBUSA24VRHigh,
                                                                (ResistanceHigh)PCUmainV2Population::JETBUSA24VRLow,
                                                                // PENDING:(WLF:) To Be Removed!!! See HLDM:#337...
                                                                // For now, hard-coded to 200KOhm
                                                                (ResistanceHigh)20000 )
                              : Voltage::Error;
    PCUmainPowerReadings::JetBusA24V().Update( voltage );
    _jetBusA24VDiagnostic.Update( PCUmainPowerReadings::JetBusA24V().Value(), IsInRange );
}

void UpdateJetBusA5V( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // This channel reads in micro volts
    // WE know the reading is directly in *uV*, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from uV ADC reading to VoltageBipolarLong!" );
    Voltage voltage = success ? PowerMonitor::CalculateVoltage( VoltageBipolarLong{ reading },
                                                                ( ResistanceHigh )PCUmainV2Population::JETBUSA5VRHigh,
                                                                ( ResistanceHigh )PCUmainV2Population::JETBUSA5VRLow,
                                                                // PENDING:(WLF:) To Be Removed!!! See HLDM:#337...
                                                                // For now, hard-coded to 200KOhm
                                                                ( ResistanceHigh )20000 )
                              : Voltage::Error;
    PCUmainPowerReadings::JetBusA5V().Update( voltage );
    _jetBusA5VDiagnostic.Update( PCUmainPowerReadings::JetBusA5V().Value(), IsInRange );
}

void UpdateJetBusATemp( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    TemperatureBipolarShortish temp = success ? Utilities::InterpretADCReadingAsTemperature( reading )
                                    : TemperatureBipolarShortish::Error;
    PCUmainPowerReadings::JetBusATemp().Update( temp );
    _jetBusATempDiagnostic.Update( PCUmainPowerReadings::JetBusATemp().Value(), IsInRange );
}

void UpdateJetBusB48V( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    Voltage voltage = success ? reading : Voltage::Error;
    PCUmainPowerReadings::JetBusB48V().Update( voltage );
    _jetBusB48VDiagnostic.Update( PCUmainPowerReadings::JetBusB48V().Value(), IsInRange );
}

void UpdateJetBusB48VI( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in uV, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from uV ADC reading to VoltageBipolarLong!" );
    VoltageBipolarLong volts = VoltageBipolarLong{ reading };
    CurrentBipolar current = success ? Utilities::VoltageTo<CurrentBipolar>( volts,
                                                                             ResistanceSuperLow{ PCUmainV2Population::JETBUSB48VRShunt } )
                                     : CurrentBipolar::Error;
    PCUmainPowerReadings::JetBusB48VI().Update( current );
    _jetBusB48VIDiagnostic.Update( PCUmainPowerReadings::JetBusB48VI().Value(), IsInRange );
}

void UpdateJetBusB24V( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in *mV*, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from mV ADC reading to VoltageBipolarLong!" );
    Voltage voltage = success ? PowerMonitor::CalculateVoltage( VoltageBipolarLong{ reading * 1000L },
                                                                (ResistanceHigh)PCUmainV2Population::JETBUSB24VRHigh,
                                                                (ResistanceHigh)PCUmainV2Population::JETBUSB24VRLow,
                                                                // PENDING:(WLF:) To Be Removed!!! See HLDM:#337...
                                                                // For now, hard-coded to 200KOhm
                                                                (ResistanceHigh)20000 )
                              : Voltage::Error;
    PCUmainPowerReadings::JetBusB24V().Update( voltage );
    _jetBusB24VDiagnostic.Update( PCUmainPowerReadings::JetBusB24V().Value(), IsInRange );
}

void UpdateJetBusB5V( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in *uV*, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from uV ADC reading to VoltageBipolarLong!" );
    Voltage voltage = success ? PowerMonitor::CalculateVoltage( VoltageBipolarLong{ reading },
                                                                ( ResistanceHigh )PCUmainV2Population::JETBUSB5VRHigh,
                                                                ( ResistanceHigh )PCUmainV2Population::JETBUSB5VRLow,
                                                                // PENDING:(WLF:) To Be Removed!!! See HLDM:#337...
                                                                // For now, hard-coded to 200KOhm
                                                                ( ResistanceHigh )20000 )
                              : Voltage::Error;
    PCUmainPowerReadings::JetBusB5V().Update( voltage );
    _jetBusB5VDiagnostic.Update( PCUmainPowerReadings::JetBusB5V().Value(), IsInRange );
}

void UpdateJetBusBTemp( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    TemperatureBipolarShortish temp = success ? Utilities::InterpretADCReadingAsTemperature( reading )
                                    : TemperatureBipolarShortish::Error;
    PCUmainPowerReadings::JetBusBTemp().Update( temp );
    _jetBusBTempDiagnostic.Update( PCUmainPowerReadings::JetBusBTemp().Value(), IsInRange );
}

void UpdateVesselBus48V( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    Voltage voltage = success ? reading : Voltage::Error;
    PCUmainPowerReadings::VesselBus48V().Update( voltage );
    _vesselBus48VDiagnostic.Update( PCUmainPowerReadings::VesselBus48V().Value(), IsInRange );
}

void UpdateVesselBus48VI( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in uV, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from uV ADC reading to VoltageBipolarLong!" );
    VoltageBipolarLong volts = VoltageBipolarLong{ reading };
    CurrentBipolar current = success ? Utilities::VoltageTo<CurrentBipolar>( volts,
                                                                             ResistanceSuperLow{ PCUmainV2Population::VESSELBUS48VRShunt } )
                                     : CurrentBipolar::Error;
    PCUmainPowerReadings::VesselBus48VI().Update( current );
    _vesselBus48VIDiagnostic.Update( PCUmainPowerReadings::VesselBus48VI().Value(), IsInRange );
}

void UpdateVesselBus24V( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in *mV*, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from mV ADC reading to VoltageBipolarLong!" );
    Voltage voltage = success ? PowerMonitor::CalculateVoltage( VoltageBipolarLong{ reading * 1000L },
                                                                (ResistanceHigh)PCUmainV2Population::VESSELBUS24VRHigh,
                                                                (ResistanceHigh)PCUmainV2Population::VESSELBUS24VRLow,
                                                                // PENDING:(WLF:) To Be Removed!!! See HLDM:#337...
                                                                // For now, hard-coded to 200KOhm
                                                                (ResistanceHigh)20000 )
                              : Voltage::Error;
    PCUmainPowerReadings::VesselBus24V().Update( voltage );
    _vesselBus24VDiagnostic.Update( PCUmainPowerReadings::VesselBus24V().Value(), IsInRange );
}

void UpdateVesselBusTemp( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    TemperatureBipolarShortish temp = success ? Utilities::InterpretADCReadingAsTemperature( reading )
                                    : TemperatureBipolarShortish::Error;
    PCUmainPowerReadings::VesselBusTemp().Update( temp );
    _vesselBusTempDiagnostic.Update( PCUmainPowerReadings::VesselBusTemp().Value(), IsInRange );
}

void UpdatePwrInA24V( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    Voltage voltage = success ? reading : Voltage::Error;
    PCUmainPowerReadings::PwrInA24V().Update( voltage );
    _pwrInA24VDiagnostic.Update( PCUmainPowerReadings::PwrInA24V().Value(), IsInRange );
}

void UpdatePwrInA24VRaw( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    Voltage voltage = success ? reading : Voltage::Error;
    PCUmainPowerReadings::PwrInA24VRaw().Update( voltage );
    _pwrInA24VRawDiagnostic.Update( PCUmainPowerReadings::PwrInA24VRaw().Value(), IsInRange );
}

void UpdatePwrInA3V8( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in *uV*, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from uV ADC reading to VoltageBipolarLong!" );
    Voltage voltage = success ? PowerMonitor::CalculateVoltage( VoltageBipolarLong{ reading },
                                                                ( ResistanceHigh )PCUmainV2Population::PWRINA3V8PWRRHigh,
                                                                ( ResistanceHigh )PCUmainV2Population::PWRINA3V8PWRRLow,
                                                                // PENDING:(WLF:) To Be Removed!!! See HLDM:#337...
                                                                // For now, hard-coded to 200KOhm
                                                                ( ResistanceHigh )20000 )
                              : Voltage::Error;
    PCUmainPowerReadings::PwrInA3V8().Update( voltage );
    _pwrInA3V8Diagnostic.Update( PCUmainPowerReadings::PwrInA3V8().Value(), IsInRange );
}

void UpdatePwrInA24VI( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in uV, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from uV ADC reading to VoltageBipolarLong!" );
    VoltageBipolarLong volts = VoltageBipolarLong{ reading };
    CurrentBipolar current = success ? Utilities::VoltageTo<CurrentBipolar>( volts,
                                                                             ResistanceSuperLow{ PCUmainV2Population::PWRINA24VRShunt } )
                                     : CurrentBipolar::Error;
    PCUmainPowerReadings::PwrInA24VI().Update( current );
    _pwrInA24VIDiagnostic.Update( PCUmainPowerReadings::PwrInA24VI().Value(), IsInRange );
}

void UpdatePwrInATemp( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    TemperatureBipolarShortish temp = success ? Utilities::InterpretADCReadingAsTemperature( reading )
                                    : TemperatureBipolarShortish::Error;
    PCUmainPowerReadings::PwrInATemp().Update( temp );
    _pwrInATempDiagnostic.Update( PCUmainPowerReadings::PwrInATemp().Value(), IsInRange );
}

void UpdatePwrInB24V( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    Voltage voltage = success ? reading : Voltage::Error;
    PCUmainPowerReadings::PwrInB24V().Update( voltage );
    _pwrInB24VDiagnostic.Update( PCUmainPowerReadings::PwrInB24V().Value(), IsInRange );
}

void UpdatePwrInB24VRaw( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    Voltage voltage = success ? reading : Voltage::Error;
    PCUmainPowerReadings::PwrInB24VRaw().Update( voltage );
    _pwrInB24VRawDiagnostic.Update( PCUmainPowerReadings::PwrInB24VRaw().Value(), IsInRange );
}

void UpdatePwrInB3V8( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in *uV*, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from uV ADC reading to VoltageBipolarLong!" );
    Voltage voltage = success ? PowerMonitor::CalculateVoltage( VoltageBipolarLong{ reading },
                                                                ( ResistanceHigh )PCUmainV2Population::PWRINB3V8PWRRHigh,
                                                                ( ResistanceHigh )PCUmainV2Population::PWRINB3V8PWRRLow,
                                                                // PENDING:(WLF:) To Be Removed!!! See HLDM:#337...
                                                                // For now, hard-coded to 200KOhm
                                                                ( ResistanceHigh )20000 )
                              : Voltage::Error;
    PCUmainPowerReadings::PwrInB3V8().Update( voltage );
    _pwrInB3V8Diagnostic.Update( PCUmainPowerReadings::PwrInB3V8().Value(), IsInRange );
}

void UpdatePwrInB24VI( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in uV, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from uV ADC reading to VoltageBipolarLong!" );
    VoltageBipolarLong volts = VoltageBipolarLong{ reading };
    CurrentBipolar current = success ? Utilities::VoltageTo<CurrentBipolar>( volts,
                                                                             ResistanceSuperLow{ PCUmainV2Population::PWRINB24VRShunt } )
                                     : CurrentBipolar::Error;
    PCUmainPowerReadings::PwrInB24VI().Update( current );
    _pwrInB24VIDiagnostic.Update( PCUmainPowerReadings::PwrInB24VI().Value(), IsInRange );
}

void UpdatePwrInBTemp( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    TemperatureBipolarShortish temp = success ? Utilities::InterpretADCReadingAsTemperature( reading )
                                    : TemperatureBipolarShortish::Error;
    PCUmainPowerReadings::PwrInBTemp().Update( temp );
    _pwrInBTempDiagnostic.Update( PCUmainPowerReadings::PwrInBTemp().Value(), IsInRange );
}

void UpdateGBPower24VInternal( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    Voltage voltage = success ? reading : Voltage::Error;
    PCUmainPowerReadings::GBPower24VInternal().Update( voltage );
    _gbPower24VInternalDiagnostic.Update( PCUmainPowerReadings::GBPower24VInternal().Value(), IsInRange );
}

void UpdateGBPower24VIInternal( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in uV, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from uV ADC reading to VoltageBipolarLong!" );
    VoltageBipolarLong volts = VoltageBipolarLong{ reading };
    CurrentBipolar current = success ? Utilities::VoltageTo<CurrentBipolar>( volts,
                                                                             ResistanceSuperLow{ PCUmainV2Population::GBPOWER24VINTRShunt } )
                                     : CurrentBipolar::Error;
    PCUmainPowerReadings::GBPower24VIInternal().Update( current );
    _gbPower24VIInternalDiagnostic.Update( PCUmainPowerReadings::GBPower24VIInternal().Value(), IsInRange );
}

void UpdateGBPower24VExternal( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in *mV*, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from mV ADC reading to VoltageBipolarLong!" );
    Voltage voltage = success ? PowerMonitor::CalculateVoltage( VoltageBipolarLong{ reading * 1000L },
                                                                (ResistanceHigh)PCUmainV2Population::GBPOWER24VERHigh,
                                                                (ResistanceHigh)PCUmainV2Population::GBPOWER24VERLow,
                                                                // PENDING:(WLF:) To Be Removed!!! See HLDM:#337...
                                                                // For now, hard-coded to 200KOhm
                                                                (ResistanceHigh)20000 )
                              : Voltage::Error;
    PCUmainPowerReadings::GBPower24VExternal().Update( voltage );
    _gbPower24VExternalDiagnostic.Update( PCUmainPowerReadings::GBPower24VExternal().Value(), IsInRange );
}

void UpdateGBPowerTemp( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    TemperatureBipolarShortish temp = success ? Utilities::InterpretADCReadingAsTemperature( reading )
                                    : TemperatureBipolarShortish::Error;
    PCUmainPowerReadings::GBPowerTemp().Update( temp );
    _gbPowerTempDiagnostic.Update( PCUmainPowerReadings::GBPowerTemp().Value(), IsInRange );
}

void UpdateGBPower3V8InputDrive( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in *mV*, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from mV ADC reading to VoltageBipolarLong!" );
    Voltage voltage = success ? PowerMonitor::CalculateVoltage( VoltageBipolarLong{ reading * 1000L },
                                                                ( ResistanceHigh )PCUmainV2Population::GBDRIVE3V8GIRHigh,
                                                                ( ResistanceHigh )PCUmainV2Population::GBDRIVE3V8GIRLow,
                                                                // PENDING:(WLF:) To Be Removed!!! See HLDM:#337...
                                                                // For now, hard-coded to 200KOhm
                                                                ( ResistanceHigh )20000 )
                              : Voltage::Error;
    PCUmainPowerReadings::GBPower3V8InputDrive().Update( voltage );
    _gbPower3V8InputDriveDiagnostic.Update( PCUmainPowerReadings::GBPower3V8InputDrive().Value(), IsInRange );
}

void UpdateGBPower3V8InputNeutral( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in *mV*, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from mV ADC reading to VoltageBipolarLong!" );
    Voltage voltage = success ? PowerMonitor::CalculateVoltage( VoltageBipolarLong{ reading * 1000L },
                                                                ( ResistanceHigh )PCUmainV2Population::GBNEUTRAL3V8GIRHigh,
                                                                ( ResistanceHigh )PCUmainV2Population::GBNEUTRAL3V8GIRLow,
                                                                // PENDING:(WLF:) To Be Removed!!! See HLDM:#337...
                                                                // For now, hard-coded to 200KOhm
                                                                ( ResistanceHigh )20000 )
                              : Voltage::Error;
    PCUmainPowerReadings::GBPower3V8InputNeutral().Update( voltage );
    _gbPower3V8InputNeutralDiagnostic.Update( PCUmainPowerReadings::GBPower3V8InputNeutral().Value(), IsInRange );
}

void UpdateGBPower3V8InputBackflush( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in *mV*, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from mV ADC reading to VoltageBipolarLong!" );
    Voltage voltage = success ? PowerMonitor::CalculateVoltage( VoltageBipolarLong{ reading * 1000L },
                                                                ( ResistanceHigh )PCUmainV2Population::GBBACKFLUSH3V8GIRHigh,
                                                                ( ResistanceHigh )PCUmainV2Population::GBBACKFLUSH3V8GIRLow,
                                                                // PENDING:(WLF:) To Be Removed!!! See HLDM:#337...
                                                                // For now, hard-coded to 200KOhm
                                                                ( ResistanceHigh )20000 )
                              : Voltage::Error;
    PCUmainPowerReadings::GBPower3V8InputBackflush().Update( voltage );
    _gbPower3V8InputBackflushDiagnostic.Update( PCUmainPowerReadings::GBPower3V8InputBackflush().Value(), IsInRange );
}

void UpdateMicroPowerA5VI( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // Convert the sensorField to a VoltageBipolarLong (uV)
    // The ADCVREF Calibration value is in 'Voltage' BaseT so we can directly calculate a Voltage, then convert to VoltageBipolarLong
    // NOTE: THIS IS TEMPORARY until EVERYTHING works in VoltageBipolarLong direct from the ADC...
    const auto readingAsV = Convert::TypeTo<VoltageBipolarLong>(
                                    Voltage{ static_cast<Voltage::BaseT>( reading * PCUmainV2Calibration::MicroPowerMonitorADCVREF /
                                                                            ADCDriver::BaseFSD ) } );

    Voltage voltage = success ? PowerMonitor::CalculateVoltage( readingAsV,
                                                                ( ResistanceHigh )PCUmainV2Population::MON5VIARHigh,
                                                                ( ResistanceHigh )PCUmainV2Population::MON5VIARLow )
                              : Voltage::Error;
    PCUmainPowerReadings::Internal5VIA().Update( voltage );
    _5VIADiagnostic.Update( PCUmainPowerReadings::Internal5VIA().Value(), IsInRange );

    Trace::WriteLineIf( _Trace, " 5VIA %u", PCUmainPowerReadings::Internal5VIA().Value().BaseValue() );
}

void UpdateMicroPowerB5VI( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // Convert the sensorField to a VoltageBipolarLong (uV)
    // The ADCVREF Calibration value is in 'Voltage' BaseT so we can directly calculate a Voltage, then convert to VoltageBipolarLong
    // NOTE: THIS IS TEMPORARY until EVERYTHING works in VoltageBipolarLong direct from the ADC...
    const auto readingAsV = Convert::TypeTo<VoltageBipolarLong>(
                                    Voltage{ static_cast<Voltage::BaseT>( reading * PCUmainV2Calibration::MicroPowerMonitorADCVREF /
                                                                          ADCDriver::BaseFSD ) } );
    Voltage voltage = success ? PowerMonitor::CalculateVoltage( readingAsV,
                                                                ( ResistanceHigh )PCUmainV2Population::MON5VIBRHigh,
                                                                ( ResistanceHigh )PCUmainV2Population::MON5VIBRLow )
                              : Voltage::Error;
    PCUmainPowerReadings::Internal5VIB().Update( voltage );
    _5VIBDiagnostic.Update( PCUmainPowerReadings::Internal5VIB().Value(), IsInRange );

    Trace::WriteLineIf( _Trace, " 5VIB %u", PCUmainPowerReadings::Internal5VIB().Value().BaseValue() );
}


}
