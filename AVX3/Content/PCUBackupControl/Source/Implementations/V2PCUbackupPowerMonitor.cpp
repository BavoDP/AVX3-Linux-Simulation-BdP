/// PCUbackup v2 device specific power monitoring.
///
/// @file V2PCUbackupPowerMonitor.cpp
/// @date 11/12/2018
///

// Includes
#include "PCUbackupPowerMonitor.h"
#include "Generated/HWMap.h"

#include "AVX3Calibration/PCUbackupV2Calibration.h"
#include "AVX3Population/PCUbackupV2Population.h"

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
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::RTE::Diagnostics;


// Defines & Macros

// Use an anonymous namespace to hide the PCU v2 specific implementation
namespace
{

// Types
class PCUbackupPowerReadings : private PCUbackupPowerMonitorLimits
{
public:
    static VoltageReading& Power5V() { return _5V; }
    static VoltageReading& Power5VIA() { return _5VIA; }
    static VoltageReading& Power5VIB() { return _5VIB; }
    static VoltageReading& BackupBus48V() { return _backupBus48V; }
    static VoltageReading& Power3V3() { return _3V3; }

private:
    static VoltageReading _5V;
    static VoltageReading _5VIA;
    static VoltageReading _5VIB;
    static VoltageReading _backupBus48V;
    static VoltageReading _3V3;

};


// Local Data
VoltageReading PCUbackupPowerReadings::_5V( PowerMonitor::MaxPermittedReadErrors, _5VLowLimit, _5VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading PCUbackupPowerReadings::_5VIA( PowerMonitor::MaxPermittedReadErrors, _5VIALowLimit, _5VIAHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading PCUbackupPowerReadings::_5VIB( PowerMonitor::MaxPermittedReadErrors, _5VIBLowLimit, _5VIBHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading PCUbackupPowerReadings::_backupBus48V( PowerMonitor::MaxPermittedReadErrors, _BackupBus48VLowLimit, _BackupBus48VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading PCUbackupPowerReadings::_3V3( PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3HighLimit, PowerMonitor::VoltageFaultHysteresis );


// Diagnostics
LevelDiagnostic _5VDiagnostic;
LevelDiagnostic _5VIADiagnostic;
LevelDiagnostic _5VIBDiagnostic;
LevelDiagnostic _backupBus48VDiagnostic;
LevelDiagnostic _3V3Diagnostic;

// Power 48V Diagnostic is not fitted on PCUbackup v2
LevelDiagnostic _NotFittedDiagnostic;

} // namespace


// Constant Data

// "If a constexpr static data member (since C++11) is odr-used,
//  a definition at namespace scope is still required, but it cannot have an initializer.
//  This definition is deprecated for constexpr data members (since C++17)."
constexpr Voltage PCUbackupPowerMonitorLimits::_48VLowLimit;
constexpr Voltage PCUbackupPowerMonitorLimits::_48VHighLimit;
constexpr Voltage PCUbackupPowerMonitorLimits::_5VLowLimit;
constexpr Voltage PCUbackupPowerMonitorLimits::_5VHighLimit;
constexpr Voltage PCUbackupPowerMonitorLimits::_5VIALowLimit;
constexpr Voltage PCUbackupPowerMonitorLimits::_5VIAHighLimit;
constexpr Voltage PCUbackupPowerMonitorLimits::_5VIBLowLimit;
constexpr Voltage PCUbackupPowerMonitorLimits::_5VIBHighLimit;
constexpr Voltage PCUbackupPowerMonitorLimits::_BackupBus48VLowLimit;
constexpr Voltage PCUbackupPowerMonitorLimits::_BackupBus48VHighLimit;
constexpr Voltage PCUbackupPowerMonitorLimits::_3V3LowLimit;
constexpr Voltage PCUbackupPowerMonitorLimits::_3V3HighLimit;


// Local Functions

// Use an anonymous namespace to hide the PCU v2 specific implementation
namespace
{
// Methods for reading the monitoring variables
void Read5V();
void Read5VIA();
void Read5VIB();
void ReadBackupBus48V();
void Read3V3();

// Callback functions for asynchronous reads
void UpdateBackupBus48V( bool success, int32_t reading );

} // namespace


// Class Implementation

ErrorNo PCUbackupPowerMonitor::Status = ErrorNotInitialised;

HamJet::RTE::Patterns::Function<void> PCUbackupPowerMonitor::_reads[] =
{
    Read5V,
    Read5VIA,
    Read5VIB,
    ReadBackupBus48V,
    Read3V3
};
const uint32_t PCUbackupPowerMonitor::_ReadsCount = NUM_ELEMS( _reads );

uint8_t PCUbackupPowerMonitor::_counter = 0;

void PCUbackupPowerMonitor::Init()
{
    PowerMonitor::Init( HWMap::ADCChannel::ADC1_VTS );

    Status = (IsValid( (Voltage)PCUbackupV2Calibration::InternalADCVREF ) &&
        IsValid( (ResistanceHigh)PCUbackupV2Population::MON5VBKRHigh ) &&
        IsValid( (ResistanceHigh)PCUbackupV2Population::MON5VBKRLow ) &&
        IsValid( (ResistanceHigh)PCUbackupV2Population::MON5VIARHigh ) &&
        IsValid( (ResistanceHigh)PCUbackupV2Population::MON5VIARLow ) &&
        IsValid( (ResistanceHigh)PCUbackupV2Population::MON5VIBRHigh ) &&
        IsValid( (ResistanceHigh)PCUbackupV2Population::MON5VIBRLow ) &&
        IsValid( (ResistanceSuperLow)PCUbackupV2Population::BACKUPBUS48VRShunt ) &&
        IsValid( (ResistanceHigh)PCUbackupV2Population::BACKUPBUS5VBKIRHigh ) &&
        IsValid( (ResistanceHigh)PCUbackupV2Population::BACKUPBUS5VBKIRLow )) ? ErrorOK : ErrorInvalid;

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
        PCUbackupPowerReadings::Power5V().SetError();
        PCUbackupPowerReadings::Power5VIA().SetError();
        PCUbackupPowerReadings::Power5VIB().SetError();
        PCUbackupPowerReadings::BackupBus48V().SetError();
        PCUbackupPowerReadings::Power3V3().SetError();
    }

    // Power 48V Diagnostic is not present on PCU Backup v2
    _NotFittedDiagnostic.Update( Voltage::NotFitted );

}

void PCUbackupPowerMonitor::Poll()
{
    if ( Status == ErrorNo::ErrorOK )
    {
        if ( _counter >= _ReadsCount )
        {
            _counter = 0;
        }

        _reads[_counter]();

        _counter++;
    }
}


// NOTE: - PCUbackup-v1 ONLY!
Discrete PCUbackupPowerMonitor::Power48VOK()
{
    return Discrete::NotFitted;
}

Discrete PCUbackupPowerMonitor::Power5VOK()
{
    return PCUbackupPowerReadings::Power5V().IsOk();
}

// NOTE: - PCUbackup-v2 ONLY!
Discrete PCUbackupPowerMonitor::Power5VIAOK()
{
    return PCUbackupPowerReadings::Power5VIA().IsOk();
}

// NOTE: - PCUbackup-v2 ONLY!
Discrete PCUbackupPowerMonitor::Power5VIBOK()
{
    return PCUbackupPowerReadings::Power5VIB().IsOk();
}

Discrete PCUbackupPowerMonitor::PowerBackupBus48VOK()
{
    return PCUbackupPowerReadings::BackupBus48V().IsOk();
}

Discrete PCUbackupPowerMonitor::Power3V3OK()
{
    return PCUbackupPowerReadings::Power3V3().IsOk();
}



// NOTE: - PCUbackup-v1 ONLY!
LevelDiagnostic& PCUbackupPowerMonitor::Power48VDiagnostic() { return _NotFittedDiagnostic; }
LevelDiagnostic& PCUbackupPowerMonitor::Power5VDiagnostic() { return _5VDiagnostic; }
// NOTE: - PCUbackup-v2 ONLY!
LevelDiagnostic& PCUbackupPowerMonitor::Power5VIADiagnostic() { return _5VIADiagnostic; }
// NOTE: - PCUbackup-v2 ONLY!
LevelDiagnostic& PCUbackupPowerMonitor::Power5VIBDiagnostic() { return _5VIBDiagnostic; }
LevelDiagnostic& PCUbackupPowerMonitor::PowerBackupBus48VDiagnostic() { return _backupBus48VDiagnostic; }
LevelDiagnostic& PCUbackupPowerMonitor::Power3V3Diagnostic() { return _3V3Diagnostic; }



// Use an anonymous namespace to hide the PCU v2 specific implementation
namespace
{

void Read5V()
{
    PCUbackupPowerReadings::Power5V().Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V_BK, (ResistanceHigh)PCUbackupV2Population::MON5VBKRHigh,
                                                                                              (ResistanceHigh)PCUbackupV2Population::MON5VBKRLow ) );
    _5VDiagnostic.Update( PCUbackupPowerReadings::Power5V().Value(), IsInRange );
}

void Read5VIA()
{
    PCUbackupPowerReadings::Power5VIA().Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V_I_A, (ResistanceHigh)PCUbackupV2Population::MON5VIARHigh,
                                                                                                 (ResistanceHigh)PCUbackupV2Population::MON5VIARLow ) );
    _5VIADiagnostic.Update( PCUbackupPowerReadings::Power5VIA().Value(), IsInRange );
}

void Read5VIB()
{
    PCUbackupPowerReadings::Power5VIB().Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V_I_B, (ResistanceHigh)PCUbackupV2Population::MON5VIBRHigh,
                                                                                                 (ResistanceHigh)PCUbackupV2Population::MON5VIBRLow ) );
    _5VIBDiagnostic.Update( PCUbackupPowerReadings::Power5VIB().Value(), IsInRange );
}

void ReadBackupBus48V()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateBackupBus48V );
    HAL::ReadADCAsync( HWMap::ADCBACKUP_BUS_VBUS_48V_BK2, callback );
}

void Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    PCUbackupPowerReadings::Power3V3().Update( PowerMonitor::ReadVoltage( HWMap::ADC1_VREFINT, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update( PCUbackupPowerReadings::Power3V3().Value(), IsInRange );
}

void UpdateBackupBus48V( bool success, int32_t reading )
{
    Voltage voltage = success ? reading : Voltage::Error;
    PCUbackupPowerReadings::BackupBus48V().Update( voltage );
    _backupBus48VDiagnostic.Update( PCUbackupPowerReadings::BackupBus48V().Value(), IsInRange );
}

} // namespace
