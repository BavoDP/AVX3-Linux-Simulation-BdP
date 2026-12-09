/// xJUmain device specific power monitoring.
///

// Includes
#include "xJUCommon/xJUmainPowerMonitor.h"
#include "xJUCommon/Generated/HWMap.h"

#include "AVX3Calibration/xJUmainCalibration.h"
#include "AVX3Population/xJUmainPopulation.h"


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


ErrorNo xJUmainPowerMonitor::Status = ErrorNotInitialised;

// Limits for detecting low and high voltage faults
const Voltage xJUmainPowerMonitor::_48VLowLimit = Convert::FloatTo<Voltage>( 36.0f );
const Voltage xJUmainPowerMonitor::_48VHighLimit = Convert::FloatTo<Voltage>( 53.0f );
const Voltage xJUmainPowerMonitor::_5VLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage xJUmainPowerMonitor::_5VHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage xJUmainPowerMonitor::_3V3LowLimit = Convert::FloatTo<Voltage>( 3.0f );
const Voltage xJUmainPowerMonitor::_3V3HighLimit = Convert::FloatTo<Voltage>( 3.6f );

VoltageReading xJUmainPowerMonitor::_48V( PowerMonitor::MaxPermittedReadErrors, _48VLowLimit, _48VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading xJUmainPowerMonitor::_5V( PowerMonitor::MaxPermittedReadErrors, _5VLowLimit, _5VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading xJUmainPowerMonitor::_3V3( PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3HighLimit, PowerMonitor::VoltageFaultHysteresis );

LevelDiagnostic xJUmainPowerMonitor::_48VDiagnostic;
LevelDiagnostic xJUmainPowerMonitor::_5VDiagnostic;
LevelDiagnostic xJUmainPowerMonitor::_3V3Diagnostic;

void xJUmainPowerMonitor::Init()
{
    PowerMonitor::Init( HWMap::ADCChannel::ADC1_VTS );

    Status = ( IsValid( (Voltage)xJUmainCalibration::InternalADCVREF ) &&
               IsValid( (ResistanceHigh)xJUmainPopulation::MON48VRHigh ) &&
               IsValid( (ResistanceHigh)xJUmainPopulation::MON48VRLow ) &&
               IsValid( (ResistanceHigh)xJUmainPopulation::MON5VRHigh ) &&
               IsValid( (ResistanceHigh)xJUmainPopulation::MON5VRLow ) ) ? ErrorOK : ErrorInvalid;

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
        _48V.SetError();
        _5V.SetError();
        _3V3.SetError();
    }
}

void xJUmainPowerMonitor::Poll()
{
    if ( Status == ErrorNo::ErrorOK )
    {
        Read48V();
        Read5V();
        Read3V3();
    }
}

Discrete xJUmainPowerMonitor::Power48VOK()
{
    return _48V.IsOk();
}

Discrete xJUmainPowerMonitor::Power5VOK()
{
    return _5V.IsOk();
}

Discrete xJUmainPowerMonitor::Power3V3OK()
{
    return _3V3.IsOk();
}

void xJUmainPowerMonitor::Read48V()
{
    _48V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_48V, (ResistanceHigh)xJUmainPopulation::MON48VRHigh,
                                                               (ResistanceHigh)xJUmainPopulation::MON48VRLow ) );
    _48VDiagnostic.Update( _48V.Value(), IsInRange );
}

void xJUmainPowerMonitor::Read5V()
{
    _5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V, (ResistanceHigh)xJUmainPopulation::MON5VRHigh,
                                                             (ResistanceHigh)xJUmainPopulation::MON5VRLow ) );
    _5VDiagnostic.Update( _5V.Value(), IsInRange );
}

void xJUmainPowerMonitor::Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    _3V3.Update( PowerMonitor::ReadVoltage( HWMap::ADC1_VREFINT, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update( _3V3.Value(), IsInRange );
}