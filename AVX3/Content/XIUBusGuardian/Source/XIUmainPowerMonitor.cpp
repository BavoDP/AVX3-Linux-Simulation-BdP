/// XIUmain device specific power monitoring.
///
/// @file XIUmainPowerMonitor.cpp
/// @date 19/102016
///

// Includes
#include "XIUmainPowerMonitor.h"
#include "Generated/HWMap.h"

#include "AVX3Calibration/XIUmainCalibration.h"
#include "AVX3Population/XIUmainPopulation.h"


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


ErrorNo XIUmainPowerMonitor::Status = ErrorNotInitialised;

// Limits for detecting low and high voltage faults
const Voltage XIUmainPowerMonitor::_48VLowLimit = Convert::FloatTo<Voltage>( 36.0f );
const Voltage XIUmainPowerMonitor::_48VHighLimit = Convert::FloatTo<Voltage>( 53.0f );
const Voltage XIUmainPowerMonitor::_5VLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage XIUmainPowerMonitor::_5VHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage XIUmainPowerMonitor::_5VXLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage XIUmainPowerMonitor::_5VXHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage XIUmainPowerMonitor::_3V3LowLimit = Convert::FloatTo<Voltage>( 3.0f );
const Voltage XIUmainPowerMonitor::_3V3HighLimit = Convert::FloatTo<Voltage>( 3.6f );

VoltageReading XIUmainPowerMonitor::_48V( PowerMonitor::MaxPermittedReadErrors, _48VLowLimit, _48VHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading XIUmainPowerMonitor::_5V( PowerMonitor::MaxPermittedReadErrors, _5VLowLimit, _5VHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading XIUmainPowerMonitor::_5VX( PowerMonitor::MaxPermittedReadErrors, _5VXLowLimit, _5VXHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading XIUmainPowerMonitor::_3V3( PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3HighLimit, PowerMonitor::VoltageFaultHysteresis);

LevelDiagnostic XIUmainPowerMonitor::_48VDiagnostic;
LevelDiagnostic XIUmainPowerMonitor::_5VDiagnostic;
LevelDiagnostic XIUmainPowerMonitor::_5VXDiagnostic;
LevelDiagnostic XIUmainPowerMonitor::_3V3Diagnostic;

void XIUmainPowerMonitor::Init()
{
    PowerMonitor::Init( HWMap::ADCChannel::ADC1_VTS );

    Status = (IsValid( (Voltage)XIUmainCalibration::InternalADCVREF ) &&
              IsValid( (ResistanceHigh)XIUmainPopulation::MON48VRHigh ) &&
              IsValid( (ResistanceHigh)XIUmainPopulation::MON48VRLow ) &&
              IsValid( (ResistanceHigh)XIUmainPopulation::MON5VRHigh ) &&
              IsValid( (ResistanceHigh)XIUmainPopulation::MON5VRLow ) &&
              IsValid( (ResistanceHigh)XIUmainPopulation::MON5VXRHigh ) &&
              IsValid( (ResistanceHigh)XIUmainPopulation::MON5VXRLow )) ? ErrorOK : ErrorInvalid;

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
        _5VX.Update( Voltage::Error );
        _3V3.Update( Voltage::Error );
    }
}

void XIUmainPowerMonitor::Poll()
{
    if (Status == ErrorNo::ErrorOK)
    {
        Read48V();
        Read5V();
        Read5VX();
        Read3V3();
    }
}
Discrete XIUmainPowerMonitor::Power48VOK()
{
    return _48V.IsOk();
}

Discrete XIUmainPowerMonitor::Power5VOK()
{
    return _5V.IsOk();

}
Discrete XIUmainPowerMonitor::Power5VXOK()
{
    return _5VX.IsOk();
}

Discrete XIUmainPowerMonitor::Power3V3OK()
{
    return _3V3.IsOk();
}

void XIUmainPowerMonitor::Read48V()
{
    _48V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_48V, (ResistanceHigh)XIUmainPopulation::MON48VRHigh,
                                                               (ResistanceHigh)XIUmainPopulation::MON48VRLow ) );
    _48VDiagnostic.Update(_48V.Value() , IsInRange);
}

void XIUmainPowerMonitor::Read5V()
{
    _5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V, (ResistanceHigh)XIUmainPopulation::MON5VRHigh,
                                                             (ResistanceHigh)XIUmainPopulation::MON5VRLow ) );
    _5VDiagnostic.Update(_5V.Value() , IsInRange);
}

void XIUmainPowerMonitor::Read5VX()
{
    _5VX.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V_X, (ResistanceHigh)XIUmainPopulation::MON5VXRHigh,
                                                                (ResistanceHigh)XIUmainPopulation::MON5VXRLow ) );
    _5VXDiagnostic.Update(_5VX.Value() , IsInRange);
}

void XIUmainPowerMonitor::Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    _3V3.Update( PowerMonitor::ReadVoltage( HWMap::ADC1_VREFINT, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update(_3V3.Value(), IsInRange);
}
