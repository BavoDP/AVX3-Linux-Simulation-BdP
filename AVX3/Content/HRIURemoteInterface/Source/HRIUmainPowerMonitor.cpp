/// HRIUmain device specific power monitoring.
///

// Includes
#include "HRIUmainPowerMonitor.h"
#include "Generated/HWMap.h"

#include "AVX3Calibration/HRIUmainCalibration.h"
#include "AVX3Population/HRIUmainPopulation.h"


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

ErrorNo HRIUmainPowerMonitor::Status = ErrorNotInitialised;

// Limits for detecting low and high voltage faults
const Voltage HRIUmainPowerMonitor::_48VLowLimit = Convert::FloatTo<Voltage>( 36.0f );
const Voltage HRIUmainPowerMonitor::_48VHighLimit = Convert::FloatTo<Voltage>( 53.0f );
const Voltage HRIUmainPowerMonitor::_5VLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage HRIUmainPowerMonitor::_5VHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage HRIUmainPowerMonitor::_3V3LowLimit = Convert::FloatTo<Voltage>( 3.0f );
const Voltage HRIUmainPowerMonitor::_3V3HighLimit = Convert::FloatTo<Voltage>( 3.6f );

VoltageReading HRIUmainPowerMonitor::_48V( PowerMonitor::MaxPermittedReadErrors, _48VLowLimit, _48VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading HRIUmainPowerMonitor::_5V( PowerMonitor::MaxPermittedReadErrors, _5VLowLimit, _5VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading HRIUmainPowerMonitor::_3V3( PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3HighLimit, PowerMonitor::VoltageFaultHysteresis );

LevelDiagnostic HRIUmainPowerMonitor::_48VDiagnostic;
LevelDiagnostic HRIUmainPowerMonitor::_5VDiagnostic;
LevelDiagnostic HRIUmainPowerMonitor::_3V3Diagnostic;

void HRIUmainPowerMonitor::Init()
{
    PowerMonitor::Init( HWMap::ADCChannel::ADC1_VTS );

    Status = ( IsValid( (Voltage)HRIUmainCalibration::InternalADCVREF ) &&
               IsValid( (ResistanceHigh)HRIUmainPopulation::MON48VRHigh ) &&
               IsValid( (ResistanceHigh)HRIUmainPopulation::MON48VRLow ) &&
               IsValid( (ResistanceHigh)HRIUmainPopulation::MON5VRHigh ) &&
               IsValid( (ResistanceHigh)HRIUmainPopulation::MON5VRLow ) ) ? ErrorOK : ErrorInvalid;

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

void HRIUmainPowerMonitor::Poll()
{
    if ( Status == ErrorNo::ErrorOK )
    {
        Read48V();
        Read5V();
        Read3V3();
    }
}
Discrete HRIUmainPowerMonitor::Power48VOK()
{
    return _48V.IsOk();
}

Discrete HRIUmainPowerMonitor::Power5VOK()
{
    return _5V.IsOk();
}

Discrete HRIUmainPowerMonitor::Power3V3OK()
{
    return _3V3.IsOk();
}

void HRIUmainPowerMonitor::Read48V()
{
    _48V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_48V, (ResistanceHigh)HRIUmainPopulation::MON48VRHigh,
                                                               (ResistanceHigh)HRIUmainPopulation::MON48VRLow ) );
    _48VDiagnostic.Update( _48V.Value(), IsInRange );
}

void HRIUmainPowerMonitor::Read5V()
{
    _5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V, (ResistanceHigh)HRIUmainPopulation::MON5VRHigh,
                                                             (ResistanceHigh)HRIUmainPopulation::MON5VRLow ) );
    _5VDiagnostic.Update( _5V.Value(), IsInRange );
}

void HRIUmainPowerMonitor::Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    _3V3.Update( PowerMonitor::ReadVoltage( HWMap::ADC1_VREFINT, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update( _3V3.Value(), IsInRange );
}
