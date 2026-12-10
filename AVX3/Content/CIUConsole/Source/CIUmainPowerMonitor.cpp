/// CIUmain device specific power monitoring.
///
/// @file CIUmainPowerMonitor.cpp
/// @date 03/10/2016
///

// Includes
#include "CIUmainPowerMonitor.h"
#include "Generated/HWMap.h"

#include "AVX3Calibration/CIUmainCalibration.h"
#include "AVX3Population/CIUmainPopulation.h"

#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::RTE::Diagnostics;

ErrorNo CIUmainPowerMonitor::Status = ErrorNotInitialised;

// Limits for detecting low and high voltage faults
const Voltage CIUmainPowerMonitor::_48VLowLimit = Convert::FloatTo<Voltage>( 36.0f );
const Voltage CIUmainPowerMonitor::_48VHighLimit = Convert::FloatTo<Voltage>( 53.0f );
const Voltage CIUmainPowerMonitor::_5VLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage CIUmainPowerMonitor::_5VHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage CIUmainPowerMonitor::_5VSLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage CIUmainPowerMonitor::_5VSHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage CIUmainPowerMonitor::_3V3LowLimit = Convert::FloatTo<Voltage>( 3.0f );
const Voltage CIUmainPowerMonitor::_3V3HighLimit = Convert::FloatTo<Voltage>( 3.6f );

VoltageReading CIUmainPowerMonitor::_48V( PowerMonitor::MaxPermittedReadErrors, _48VLowLimit, _48VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading CIUmainPowerMonitor::_5V( PowerMonitor::MaxPermittedReadErrors, _5VLowLimit, _5VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading CIUmainPowerMonitor::_5VS( PowerMonitor::MaxPermittedReadErrors, _5VSLowLimit, _5VSHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading CIUmainPowerMonitor::_3V3( PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3HighLimit, PowerMonitor::VoltageFaultHysteresis );

LevelDiagnostic CIUmainPowerMonitor::_48VDiagnostic;
LevelDiagnostic CIUmainPowerMonitor::_5VDiagnostic;
LevelDiagnostic CIUmainPowerMonitor::_5VSDiagnostic;
LevelDiagnostic CIUmainPowerMonitor::_3V3Diagnostic;

void CIUmainPowerMonitor::Init()
{
    PowerMonitor::Init( HWMap::ADCChannel::ADC1_VTS );

    Status = (IsValid((Voltage)CIUmainCalibration::InternalADCVREF) &&
              IsValid((ResistanceHigh)CIUmainPopulation::MON48VRHigh) &&
              IsValid((ResistanceHigh)CIUmainPopulation::MON48VRLow) &&
              IsValid((ResistanceHigh)CIUmainPopulation::MON5VRHigh) &&
              IsValid((ResistanceHigh)CIUmainPopulation::MON5VRLow) &&
              IsValid((ResistanceHigh)CIUmainPopulation::MON5VSRHigh) &&
              IsValid((ResistanceHigh)CIUmainPopulation::MON5VSRLow)) ? ErrorOK : ErrorInvalid;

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
        _5VS.Update( Voltage::Error );
        _3V3.Update( Voltage::Error );
    }
}

void CIUmainPowerMonitor::Poll()
{
    if (Status == ErrorNo::ErrorOK)
    {
        Read48V();
        Read5V();
        Read5VS();
        Read3V3();
    }
}

Discrete CIUmainPowerMonitor::Power48VOK()
{
    return _48V.IsOk();
}

Discrete CIUmainPowerMonitor::Power5VOK()
{
    return _5V.IsOk();
}

Discrete CIUmainPowerMonitor::Power5VSOK()
{
    return _5VS.IsOk();
}

Discrete CIUmainPowerMonitor::Power3V3OK()
{
    return _3V3.IsOk();
}

Discrete CIUmainPowerMonitor::PowerButtonsOK()
{
    // The Button Power Supply is only unreliable if it's low
    return _5VS.IsOk(true);
}

void CIUmainPowerMonitor::Read48V()
{
    _48V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_48V, (ResistanceHigh)CIUmainPopulation::MON48VRHigh,
                                                               (ResistanceHigh)CIUmainPopulation::MON48VRLow) );
    _48VDiagnostic.Update(_48V.Value(), IsInRange);
}

void CIUmainPowerMonitor::Read5V()
{
    _5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V, (ResistanceHigh)CIUmainPopulation::MON5VRHigh,
                                                             (ResistanceHigh)CIUmainPopulation::MON5VRLow) );
    _5VDiagnostic.Update(_5V.Value(), IsInRange);
}

void CIUmainPowerMonitor::Read5VS()
{
    _5VS.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5VS, (ResistanceHigh)CIUmainPopulation::MON5VSRHigh,
                                                               (ResistanceHigh)CIUmainPopulation::MON5VSRLow) );
    _5VSDiagnostic.Update(_5VS.Value(), IsInRange);
}

void CIUmainPowerMonitor::Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    _3V3.Update( PowerMonitor::ReadVoltage( HWMap::ADC1_VREFINT, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update( _3V3.Value(), IsInRange );
}
