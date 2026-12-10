/// VCUgate device specific power monitoring.
///
/// @file VCUgatePowerMonitor.cpp
/// @date 03/10/2016
///

// Includes
#include "VCUgatePowerMonitor.h"
#include "Generated/HWMap.h"

#include "AVX3Calibration/VCUgateCalibration.h"
#include "AVX3Population/VCUgatePopulation.h"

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

ErrorNo VCUgatePowerMonitor::Status = ErrorNotInitialised;

// Limits for detecting low and high voltage faults
const Voltage VCUgatePowerMonitor::_48VLowLimit = Convert::FloatTo<Voltage>( 36.0f );
const Voltage VCUgatePowerMonitor::_48VHighLimit = Convert::FloatTo<Voltage>( 53.0f );
const Voltage VCUgatePowerMonitor::_5VLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage VCUgatePowerMonitor::_5VHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage VCUgatePowerMonitor::_3V3LowLimit = Convert::FloatTo<Voltage>( 3.0f );
const Voltage VCUgatePowerMonitor::_3V3HighLimit = Convert::FloatTo<Voltage>( 3.6f );

VoltageReading VCUgatePowerMonitor::_48V( PowerMonitor::MaxPermittedReadErrors, _48VLowLimit, _48VHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading VCUgatePowerMonitor::_5V( PowerMonitor::MaxPermittedReadErrors, _5VLowLimit, _5VHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading VCUgatePowerMonitor::_3V3( PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3HighLimit, PowerMonitor::VoltageFaultHysteresis);

LevelDiagnostic VCUgatePowerMonitor::_48VDiagnostic;
LevelDiagnostic VCUgatePowerMonitor::_5VDiagnostic;
LevelDiagnostic VCUgatePowerMonitor::_3V3Diagnostic;

void VCUgatePowerMonitor::Init()
{
    Status = (IsValid( (Voltage)VCUgateCalibration::InternalADCVREF ) &&
              IsValid( (ResistanceHigh)VCUgatePopulation::MON48VRHigh ) &&
              IsValid( (ResistanceHigh)VCUgatePopulation::MON48VRLow ) &&
              IsValid( (ResistanceHigh)VCUgatePopulation::MON5VRHigh ) &&
              IsValid( (ResistanceHigh)VCUgatePopulation::MON5VRLow )) ? ErrorOK : ErrorInvalid;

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
        _3V3.Update( Voltage::Error );
    }
}

void VCUgatePowerMonitor::Poll()
{
    if (Status == ErrorNo::ErrorOK)
    {
        Read48V();
        Read5V();
        Read3V3();
    }
}

Discrete VCUgatePowerMonitor::Power48VOK()
{
    return _48V.IsOk();
}

Discrete VCUgatePowerMonitor::Power5VOK()
{
    return _5V.IsOk();
}

Discrete VCUgatePowerMonitor::Power3V3OK()
{
    return _3V3.IsOk();
}

void VCUgatePowerMonitor::Read48V()
{
    _48V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_48V, (ResistanceHigh)VCUgatePopulation::MON48VRHigh,
                                                               (ResistanceHigh)VCUgatePopulation::MON48VRLow ) );
    _48VDiagnostic.Update(_48V.Value(), IsInRange);
}

void VCUgatePowerMonitor::Read5V()
{
    _5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V, (ResistanceHigh)VCUgatePopulation::MON5VRHigh,
                                                             (ResistanceHigh)VCUgatePopulation::MON5VRLow ) );
    _5VDiagnostic.Update(_5V.Value(), IsInRange);
}

void VCUgatePowerMonitor::Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    _3V3.Update( PowerMonitor::ReadVoltage( HWMap::ADC1_VREFINT, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update(_3V3.Value(), IsInRange);
}
