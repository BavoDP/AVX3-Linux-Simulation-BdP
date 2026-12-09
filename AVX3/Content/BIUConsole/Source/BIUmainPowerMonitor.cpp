/// BIUmain device specific power monitoring.
///
/// @file BIUmainPowerMonitor.cpp
/// @date 03/10/2016
///

// Includes
#include "BIUmainPowerMonitor.h"
#include "Generated/HWMap.h"

#include "AVX3Calibration/BIUmainCalibration.h"
#include "AVX3Population/BIUmainPopulation.h"

#include "AVX3Types/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::RTE::Diagnostics;

ErrorNo BIUmainPowerMonitor::Status = ErrorNotInitialised;

// Limits for detecting low and high voltage faults
const Voltage BIUmainPowerMonitor::_48VLowLimit = Convert::FloatTo<Voltage>( 36.0f );
const Voltage BIUmainPowerMonitor::_48VHighLimit = Convert::FloatTo<Voltage>( 53.0f );
const Voltage BIUmainPowerMonitor::_5VLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage BIUmainPowerMonitor::_5VHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage BIUmainPowerMonitor::_external5VLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage BIUmainPowerMonitor::_external5VHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage BIUmainPowerMonitor::_3V3LowLimit = Convert::FloatTo<Voltage>( 3.0f );
const Voltage BIUmainPowerMonitor::_3V3HighLimit = Convert::FloatTo<Voltage>( 3.6f );

VoltageReading BIUmainPowerMonitor::_48V( PowerMonitor::MaxPermittedReadErrors, _48VLowLimit, _48VHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading BIUmainPowerMonitor::_5V( PowerMonitor::MaxPermittedReadErrors, _5VLowLimit, _5VHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading BIUmainPowerMonitor::_external5V( PowerMonitor::MaxPermittedReadErrors, _external5VLowLimit, _external5VHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading BIUmainPowerMonitor::_3V3( PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3HighLimit, PowerMonitor::VoltageFaultHysteresis);

LevelDiagnostic BIUmainPowerMonitor::_48VDiagnostic;
LevelDiagnostic BIUmainPowerMonitor::_5VDiagnostic;
LevelDiagnostic BIUmainPowerMonitor::_external5VDiagnostic;
LevelDiagnostic BIUmainPowerMonitor::_3V3Diagnostic;

void BIUmainPowerMonitor::Init()
{
    PowerMonitor::Init( HWMap::ADCChannel::ADC1_VTS );

    Status = (IsValid((Voltage)BIUmainCalibration::InternalADCVREF) &&
              IsValid((ResistanceHigh)BIUmainPopulation::MON48VRHigh) &&
              IsValid((ResistanceHigh)BIUmainPopulation::MON48VRLow) &&
              IsValid((ResistanceHigh)BIUmainPopulation::MON5VRHigh) &&
              IsValid((ResistanceHigh)BIUmainPopulation::MON5VRLow) &&
              IsValid((ResistanceHigh)BIUmainPopulation::MON5VEXTRHigh) &&
              IsValid((ResistanceHigh)BIUmainPopulation::MON5VEXTRLow)) ? ErrorOK : ErrorInvalid;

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
        _48V.Update( Voltage::Error );
        _5V.Update( Voltage::Error );
        _external5V.Update( Voltage::Error );
        _3V3.Update( Voltage::Error );
    }
}

void BIUmainPowerMonitor::Poll()
{
    if (Status == ErrorNo::ErrorOK)
    {
        Read48V();
        Read5V();
        ReadExternal5V();
        Read3V3();
    }
}

Discrete BIUmainPowerMonitor::Power48VOK()
{
    return _48V.IsOk();
}

Discrete BIUmainPowerMonitor::Power5VOK()
{
    return _5V.IsOk();
}

Discrete BIUmainPowerMonitor::PowerExternal5VOK()
{
    return _external5V.IsOk();
}

Discrete BIUmainPowerMonitor::Power3V3OK()
{
    return _3V3.IsOk();
}

Discrete BIUmainPowerMonitor::PowerButtonsOK()
{
    // The External 5V is what comes back from the button board. If we lose connection with the buttons 5V will still be OK,
    // but 5VS will be 0V. If we haven't lost connection then External 5V == 5V, so it's fine to just check this one.
    // The Button Power Supply is only unreliable if it's low
    Discrete isOk = _external5V.IsOk();
    return ( _external5V.IsOk(true) );
}

void BIUmainPowerMonitor::Read48V()
{
    _48V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_48V, (ResistanceHigh)BIUmainPopulation::MON48VRHigh,
                                                               (ResistanceHigh)BIUmainPopulation::MON48VRLow ) );
    _48VDiagnostic.Update(_48V.Value() , IsInRange);
}

void BIUmainPowerMonitor::Read5V()
{
    _5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V, (ResistanceHigh)BIUmainPopulation::MON5VRHigh,
                                                            (ResistanceHigh)BIUmainPopulation::MON5VRLow ) );
    _5VDiagnostic.Update(_5V.Value() , IsInRange);
}

void BIUmainPowerMonitor::ReadExternal5V()
{
    _external5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V_EXT, (ResistanceHigh)BIUmainPopulation::MON5VEXTRHigh,
                                                                        (ResistanceHigh)BIUmainPopulation::MON5VEXTRLow ) );
    _external5VDiagnostic.Update(_external5V.Value() , IsInRange);
}

void BIUmainPowerMonitor::Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    _3V3.Update( PowerMonitor::ReadVoltage( HWMap::ADC1_VREFINT, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update(_3V3.Value(), IsInRange);
}
