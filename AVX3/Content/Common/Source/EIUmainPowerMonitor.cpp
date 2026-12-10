/// EIUmain device specific power monitoring.
///

// Includes
#include "EIUmainPowerMonitor.h"
#include "Generated/HWMap.h"

#include "AVX3Calibration/EIUmainCalibration.h"
#include "AVX3Population/EIUmainPopulation.h"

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


ErrorNo EIUmainPowerMonitor::Status = ErrorNotInitialised;

// Limits for detecting low and high voltage faults
const Voltage EIUmainPowerMonitor::_48VLowLimit =   Convert::FloatTo<Voltage>( 36.0f );
const Voltage EIUmainPowerMonitor::_48VHighLimit =  Convert::FloatTo<Voltage>( 53.0f );
const Voltage EIUmainPowerMonitor::_5VLowLimit =    Convert::FloatTo<Voltage>( 4.6f );
const Voltage EIUmainPowerMonitor::_5VHighLimit =   Convert::FloatTo<Voltage>( 5.5f );
const Voltage EIUmainPowerMonitor::_3V3LowLimit =   Convert::FloatTo<Voltage>( 3.0f );
const Voltage EIUmainPowerMonitor::_3V3HighLimit =  Convert::FloatTo<Voltage>( 3.6f );
const Voltage EIUmainPowerMonitor::_3V3ELowLimit =   Convert::FloatTo<Voltage>( 3.0f );
const Voltage EIUmainPowerMonitor::_3V3EHighLimit =  Convert::FloatTo<Voltage>( 3.6f );

VoltageReading EIUmainPowerMonitor::_48V( PowerMonitor::MaxPermittedReadErrors, _48VLowLimit, _48VHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading EIUmainPowerMonitor::_5V( PowerMonitor::MaxPermittedReadErrors, _5VLowLimit, _5VHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading EIUmainPowerMonitor::_3V3(PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3EHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading EIUmainPowerMonitor::_3V3E(PowerMonitor::MaxPermittedReadErrors, _3V3ELowLimit, _3V3EHighLimit, PowerMonitor::VoltageFaultHysteresis);

LevelDiagnostic EIUmainPowerMonitor::_48VDiagnostic;
LevelDiagnostic EIUmainPowerMonitor::_5VDiagnostic;
LevelDiagnostic EIUmainPowerMonitor::_3V3Diagnostic;
LevelDiagnostic EIUmainPowerMonitor::_3V3EDiagnostic;

void EIUmainPowerMonitor::Init()
{
    Status = (IsValid((Voltage)EIUmainCalibration::InternalADCVREF) &&
              IsValid((ResistanceHigh)EIUmainPopulation::MON48VRLow) &&
              IsValid((ResistanceHigh)EIUmainPopulation::MON48VRHigh) &&
              IsValid((ResistanceHigh)EIUmainPopulation::MON3V3ERLow) &&
              IsValid((ResistanceHigh)EIUmainPopulation::MON3V3ERHigh) &&
              IsValid((ResistanceHigh)EIUmainPopulation::MON5VRLow) &&
              IsValid((ResistanceHigh)EIUmainPopulation::MON5VRHigh)) ? ErrorOK : ErrorInvalid;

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
        _3V3E.Update(Voltage::Error);
    }
}


void EIUmainPowerMonitor::Poll()
{
    if (Status == ErrorNo::ErrorOK)
    {
        Read48V();
        Read5V();
        Read3V3();
        Read3V3E();
    }
}

Discrete EIUmainPowerMonitor::Power48VOK(bool readIfInvalid /* = false */)
{
    if (readIfInvalid && !IsValid(_48V.Value()))
    {
        Read48V();
    }
    return _48V.IsOk();
}

Discrete EIUmainPowerMonitor::Power5VOK(bool readIfInvalid /* = false */)
{
    if (readIfInvalid && !IsValid(_5V.Value()))
    {
        Read5V();
    }
    return _5V.IsOk();
}

Discrete EIUmainPowerMonitor::Power3V3OK(bool readIfInvalid /* = false */)
{
    if (readIfInvalid && !IsValid(_3V3E.Value()))
    {
        Read3V3();
    }
    return _3V3.IsOk();
}

Discrete EIUmainPowerMonitor::Power3V3EOK(bool readIfInvalid /* = false */)
{
    if (readIfInvalid && !IsValid(_3V3E.Value()))
    {
        Read3V3E();
    }
    return _3V3E.IsOk();
}

void EIUmainPowerMonitor::Read48V()
{
    _48V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_48V, (ResistanceHigh)EIUmainPopulation::MON48VRHigh,
                                                               (ResistanceHigh)EIUmainPopulation::MON48VRLow ) );
    _48VDiagnostic.Update(_48V.Value(), IsValid);
}

void EIUmainPowerMonitor::Read5V()
{
    _5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V, (ResistanceHigh)EIUmainPopulation::MON5VRHigh,
                                                             (ResistanceHigh)EIUmainPopulation::MON5VRLow ) );
    _5VDiagnostic.Update(_5V.Value(), IsValid);
}

void EIUmainPowerMonitor::Read3V3E()
{
    _3V3E.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_3V3_E, (ResistanceHigh)EIUmainPopulation::MON3V3ERHigh,
                                                                  (ResistanceHigh)EIUmainPopulation::MON3V3ERLow ) );
    _3V3EDiagnostic.Update(_3V3E.Value(), IsValid);
}

void EIUmainPowerMonitor::Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    _3V3.Update( PowerMonitor::ReadVoltage(HWMap::ADC1_VREFINT, ResistanceHigh{ 10 } , ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update(_3V3.Value(), IsInRange);
}
