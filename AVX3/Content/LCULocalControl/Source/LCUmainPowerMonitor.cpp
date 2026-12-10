/// LCUmain device specific power monitoring.
///
/// @file LCUmainPowerMonitor.cpp
/// @date 20/11/2018
///

// Includes
#include "LCUmainPowerMonitor.h"
#include "Generated/HWMap.h"
#include "AVX3Calibration/LCUmainCalibration.h"
#include "AVX3Population/LCUmainPopulation.h"
#include "AVX3Protocol/Protocol.h"
#include "HJDataUtilities/DataHelpers.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::RTE::Diagnostics;

ErrorNo LCUmainPowerMonitor::Status = ErrorNotInitialised;

// Limits for detecting low and high voltage faults
// PENDING:
   /*
       Please use these values for a first cut:
       -   24V limits - 50V and 14V
       -   +V_BKLIGHT limits - 24V and 19V
       -   5V limits - use what you do now on everything else
   */
const Voltage LCUmainPowerMonitor::_5VLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage LCUmainPowerMonitor::_5VHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage LCUmainPowerMonitor::_24VLowLimit = Convert::FloatTo<Voltage>( 14.0f );
const Voltage LCUmainPowerMonitor::_24VHighLimit = Convert::FloatTo<Voltage>( 50.0f );
const Voltage LCUmainPowerMonitor::_backlight20VLowLimit = Convert::FloatTo<Voltage>( 19.0f );
const Voltage LCUmainPowerMonitor::_backlight20VHighLimit = Convert::FloatTo<Voltage>( 24.0f );
const Voltage LCUmainPowerMonitor::_3V3LowLimit = Convert::FloatTo<Voltage>( 3.0f );
const Voltage LCUmainPowerMonitor::_3V3HighLimit = Convert::FloatTo<Voltage>( 3.6f );

VoltageReading LCUmainPowerMonitor::_5V( PowerMonitor::MaxPermittedReadErrors, _5VLowLimit, _5VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading LCUmainPowerMonitor::_24V( PowerMonitor::MaxPermittedReadErrors, _24VLowLimit, _24VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading LCUmainPowerMonitor::_backlight20V( PowerMonitor::MaxPermittedReadErrors, _backlight20VLowLimit, _backlight20VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading LCUmainPowerMonitor::_3V3( PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3HighLimit, PowerMonitor::VoltageFaultHysteresis );

LevelDiagnostic LCUmainPowerMonitor::_5VDiagnostic;
LevelDiagnostic LCUmainPowerMonitor::_24VDiagnostic;
LevelDiagnostic LCUmainPowerMonitor::_backlight20VDiagnostic;
LevelDiagnostic LCUmainPowerMonitor::_3V3Diagnostic;

void LCUmainPowerMonitor::Init()
{
    PowerMonitor::Init( HWMap::ADCChannel::ADC1_VTS );

    Status = ( IsValid( (Voltage)LCUmainCalibration::InternalADCVREF ) &&
               IsValid( (ResistanceHigh)LCUmainPopulation::MON5VRHigh ) &&
               IsValid( (ResistanceHigh)LCUmainPopulation::MON5VRLow ) &&
               IsValid( (ResistanceHigh)LCUmainPopulation::MON24VRHigh ) &&
               IsValid( (ResistanceHigh)LCUmainPopulation::MON24VRLow ) &&
               IsValid( (ResistanceHigh)LCUmainPopulation::MONBKLIGHTRHigh ) &&
               IsValid( (ResistanceHigh)LCUmainPopulation::MONBKLIGHTRLow ) ) ? ErrorOK : ErrorInvalid;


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

    if (Status != ErrorOK)
    {
        _5V.SetError();
        _24V.SetError();
        _backlight20V.SetError();
        _3V3.SetError();
    }
}

void LCUmainPowerMonitor::Poll()
{
    if (Status == ErrorNo::ErrorOK)
    {
        Read5V();
        Read24V();
        ReadBacklight20V();
        Read3V3();
    }
}

Discrete LCUmainPowerMonitor::Power5VOK()
{
    return _5V.IsOk();
}

Discrete LCUmainPowerMonitor::Power24VOK()
{
    return _24V.IsOk();
}

Discrete LCUmainPowerMonitor::PowerBacklight20VOK()
{
    return _backlight20V.IsOk();
}

Discrete LCUmainPowerMonitor::Power3V3OK()
{
    return _3V3.IsOk();
}


void AVX3::LCUmainPowerMonitor::Read5V()
{
    _5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V, (ResistanceHigh)LCUmainPopulation::MON5VRHigh,
                                                             (ResistanceHigh)LCUmainPopulation::MON5VRLow ) );
    _5VDiagnostic.Update( _5V.Value(), IsInRange );
}

void AVX3::LCUmainPowerMonitor::Read24V()
{
    _24V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_24V, (ResistanceHigh)LCUmainPopulation::MON24VRHigh,
                                                               (ResistanceHigh)LCUmainPopulation::MON24VRLow ) );
    _24VDiagnostic.Update( _24V.Value(), IsInRange );
}

void AVX3::LCUmainPowerMonitor::ReadBacklight20V()
{
    _backlight20V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_BKLIGHT, (ResistanceHigh)LCUmainPopulation::MONBKLIGHTRHigh,
                                                                            (ResistanceHigh)LCUmainPopulation::MONBKLIGHTRLow ) );
    _backlight20VDiagnostic.Update( _backlight20V.Value(), IsInRange );
}


void AVX3::LCUmainPowerMonitor::Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    _3V3.Update( PowerMonitor::ReadVoltage( HWMap::ADC1_VREFINT, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update( _3V3.Value(), IsInRange );
}