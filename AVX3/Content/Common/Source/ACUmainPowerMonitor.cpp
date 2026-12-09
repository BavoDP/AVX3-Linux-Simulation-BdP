/// ACUmain device specific power monitoring.
///
/// @file ACUmainPowerMonitor.cpp
/// @date 08/01/2018
///

// Includes
#include "ACUmainPowerMonitor.h"
#include "Generated/HWMap.h"

#include "AVX3Calibration/ACUmainCalibration.h"
#include "AVX3Population/ACUmainPopulation.h"

#include "HamRTime/Diagnostics/Debug.h"

#include "HJDataUtilities/Convert.h"

#include "HJTypes/Types.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::RTE::Diagnostics;

using namespace HamJet::RTE::Diagnostics;


ErrorNo ACUmainPowerMonitor::Status = ErrorNotInitialised;

// Limits for detecting low and high voltage faults
const Voltage ACUmainPowerMonitor::_48VLowLimit =   Convert::FloatTo<Voltage>( 36.0f );
const Voltage ACUmainPowerMonitor::_48VHighLimit =  Convert::FloatTo<Voltage>( 53.0f );
const Voltage ACUmainPowerMonitor::_5VLowLimit =    Convert::FloatTo<Voltage>( 4.6f );
const Voltage ACUmainPowerMonitor::_5VHighLimit =   Convert::FloatTo<Voltage>( 5.5f );
const Voltage ACUmainPowerMonitor::_3V3LowLimit =   Convert::FloatTo<Voltage>( 3.0f );
const Voltage ACUmainPowerMonitor::_3V3HighLimit =  Convert::FloatTo<Voltage>( 3.6f );

VoltageReading ACUmainPowerMonitor::_48V( PowerMonitor::MaxPermittedReadErrors, _48VLowLimit, _48VHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading ACUmainPowerMonitor::_5V( PowerMonitor::MaxPermittedReadErrors, _5VLowLimit, _5VHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading ACUmainPowerMonitor::_3V3(PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3HighLimit, PowerMonitor::VoltageFaultHysteresis);

LevelDiagnostic ACUmainPowerMonitor::_48VDiagnostic;
LevelDiagnostic ACUmainPowerMonitor::_5VDiagnostic;
LevelDiagnostic ACUmainPowerMonitor::_3V3Diagnostic;

void ACUmainPowerMonitor::Init()
{
    PowerMonitor::Init( HWMap::ADCChannel::ADC1_VTS );

    Status = (IsValid((Voltage)ACUmainCalibration::InternalADCVREF) &&
              IsValid((ResistanceHigh)ACUmainPopulation::MON48VRLow) &&
              IsValid((ResistanceHigh)ACUmainPopulation::MON48VRHigh) &&
              IsValid((ResistanceHigh)ACUmainPopulation::MON5VRLow) &&
              IsValid((ResistanceHigh)ACUmainPopulation::MON5VRHigh)) ? ErrorOK : ErrorInvalid;

    _DEBUG_ASSERT_(Status == ErrorOK);

    // The monitoring variables are set to NotFitted by default,
    // which WON'T cause the fault monitor to fault (the idea being to prevent
    // faulting before we have polled).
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
        _48V.Update(Voltage::Error);
        _5V.Update(Voltage::Error);
        _3V3.Update(Voltage::Error);
    }
}


void ACUmainPowerMonitor::Poll()
{
    if (Status == ErrorNo::ErrorOK)
    {
        Read48V();
        Read5V();
        Read3V3();
    }
}

Discrete ACUmainPowerMonitor::Power48VOK(bool readIfInvalid /* = false */)
{
    if (readIfInvalid && !IsValid(_48V.Value()))
    {
        Read48V();
    }
    return _48V.IsOk();
}

Discrete ACUmainPowerMonitor::Power5VOK(bool readIfInvalid /* = false */)
{
    if (readIfInvalid && !IsValid(_5V.Value()))
    {
        Read5V();
    }
    return _5V.IsOk();
}

Discrete ACUmainPowerMonitor::Power3V3OK(bool readIfInvalid /* = false */)
{
    if (readIfInvalid && !IsValid(_3V3.Value()))
    {
        Read3V3();
    }
    return _3V3.IsOk();
}

void ACUmainPowerMonitor::Read48V()
{
    _48V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_48V, (ResistanceHigh)ACUmainPopulation::MON48VRHigh,
                                                               (ResistanceHigh)ACUmainPopulation::MON48VRLow ) );
    _48VDiagnostic.Update(_48V.Value(), IsValid);
}

void ACUmainPowerMonitor::Read5V()
{
    _5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V, (ResistanceHigh)ACUmainPopulation::MON5VRHigh,
                                                             (ResistanceHigh)ACUmainPopulation::MON5VRLow ) );
    _5VDiagnostic.Update(_5V.Value(), IsValid);
}

void ACUmainPowerMonitor::Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    _3V3.Update( PowerMonitor::ReadVoltage( HWMap::ADC1_VREFINT, ResistanceHigh{ 10 } , ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update(_3V3.Value(), IsInRange);
}
