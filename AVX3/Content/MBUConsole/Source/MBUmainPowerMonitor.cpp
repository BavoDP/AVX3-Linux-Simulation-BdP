/// MBUmain device specific power monitoring.
///
/// @file MBUmainPowerMonitor.cpp
/// @date 11/05/2017
///

// Includes
#include "MBUmainPowerMonitor.h"
#include "Generated/HWMap.h"

#include "AVX3Calibration/MBUmainCalibration.h"
#include "AVX3Population/MBUmainPopulation.h"

#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJDataUtilities/Convert.h"
#include "HJNetworkComms/NetworkService.h"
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

ErrorNo MBUmainPowerMonitor::Status = ErrorNotInitialised;


// Limits for detecting low and high voltage faults
const Voltage MBUmainPowerMonitor::_48VLowLimit = Convert::FloatTo<Voltage>( 36.0f );
const Voltage MBUmainPowerMonitor::_48VHighLimit = Convert::FloatTo<Voltage>( 53.0f );
const Voltage MBUmainPowerMonitor::_5VLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage MBUmainPowerMonitor::_5VHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage MBUmainPowerMonitor::_5VHandleLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage MBUmainPowerMonitor::_5VHandleHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage MBUmainPowerMonitor::_5VSensorLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage MBUmainPowerMonitor::_5VSensorHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage MBUmainPowerMonitor::_5VBaseLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage MBUmainPowerMonitor::_5VBaseHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage MBUmainPowerMonitor::_3V3LowLimit = Convert::FloatTo<Voltage>( 3.0f );
const Voltage MBUmainPowerMonitor::_3V3HighLimit = Convert::FloatTo<Voltage> ( 3.6f );

VoltageReading MBUmainPowerMonitor::_48V( PowerMonitor::MaxPermittedReadErrors, _48VLowLimit, _48VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading MBUmainPowerMonitor::_5V( PowerMonitor::MaxPermittedReadErrors, _5VLowLimit, _5VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading MBUmainPowerMonitor::_5VHandle( PowerMonitor::MaxPermittedReadErrors, _5VHandleLowLimit, _5VHandleHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading MBUmainPowerMonitor::_5VSensor( PowerMonitor::MaxPermittedReadErrors, _5VSensorLowLimit, _5VSensorHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading MBUmainPowerMonitor::_5VBase( PowerMonitor::MaxPermittedReadErrors, _5VBaseLowLimit, _5VBaseHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading MBUmainPowerMonitor::_3V3( PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3HighLimit, PowerMonitor::VoltageFaultHysteresis);

LevelDiagnostic MBUmainPowerMonitor::_48VDiagnostic;
LevelDiagnostic MBUmainPowerMonitor::_5VDiagnostic;
LevelDiagnostic MBUmainPowerMonitor::_5VHandleDiagnostic;
LevelDiagnostic MBUmainPowerMonitor::_5VSensorDiagnostic;
LevelDiagnostic MBUmainPowerMonitor::_5VBaseDiagnostic;
LevelDiagnostic MBUmainPowerMonitor::_3V3Diagnostic;

void MBUmainPowerMonitor::Init()
{
    PowerMonitor::Init( HWMap::ADCChannel::ADC1_VTS );

    Status = ( IsValid( ( Voltage )MBUmainCalibration::InternalADCVREF ) &&
               IsValid( (ResistanceHigh)MBUmainPopulation::MON48VRHigh ) &&
               IsValid( (ResistanceHigh)MBUmainPopulation::MON48VRLow ) &&
               IsValid( (ResistanceHigh)MBUmainPopulation::MON5VRHigh ) &&
               IsValid( (ResistanceHigh)MBUmainPopulation::MON5VRLow ) &&
               IsValid( (ResistanceHigh)MBUmainPopulation::MON5VMHRHigh ) &&
               IsValid( (ResistanceHigh)MBUmainPopulation::MON5VMHRLow ) &&
               IsValid( (ResistanceHigh)MBUmainPopulation::MON5VMSRHigh ) &&
               IsValid( (ResistanceHigh)MBUmainPopulation::MON5VMSRLow ) &&
               IsValid( (ResistanceHigh)MBUmainPopulation::MON5VMBRHigh ) &&
               IsValid( (ResistanceHigh)MBUmainPopulation::MON5VMBRLow ) ) ? ErrorOK : ErrorInvalid;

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
        _5VHandle.Update( Voltage::Error );
        _5VSensor.Update( Voltage::Error );
        _5VBase.Update( Voltage::Error );
        _3V3.Update( Voltage::Error );
    }
}

void MBUmainPowerMonitor::Poll()
{
    if (Status == ErrorNo::ErrorOK)
    {
        Read48V();
        Read5V();
        Read5VHandle();
        Read5VSensor();
        Read5VBase();
        Read3V3();
    }
}

Discrete MBUmainPowerMonitor::Power48VOK( bool readIfInvalid /*= false*/ )
{
    if (readIfInvalid && !IsValid( _48V.Value() ))
    {
        Read48V();
    }
    return _48V.IsOk();
}

Discrete MBUmainPowerMonitor::Power5VOK( bool readIfInvalid /*= false*/ )
{
    if (readIfInvalid && !IsValid( _5V.Value() ))
    {
        Read5V();
    }
    return _5V.IsOk();
}

Discrete MBUmainPowerMonitor::Power5VHandleOK( bool readIfInvalid /*= false*/ )
{
    if (readIfInvalid && !IsValid( _5VHandle.Value() ))
    {
        Read5VHandle();
    }
    return _5VHandle.IsOk();
}

Discrete MBUmainPowerMonitor::Power5VSensorOK( bool readIfInvalid /*= false*/ )
{
    if (readIfInvalid && !IsValid( _5VSensor.Value() ))
    {
        Read5VSensor();
    }
    return _5VSensor.IsOk();
}

Discrete MBUmainPowerMonitor::Power5VBaseOK( bool readIfInvalid /*= false*/ )
{
    if (readIfInvalid && !IsValid( _5VBase.Value() ))
    {
        Read5VBase();
    }
    return _5VBase.IsOk();
}

Discrete MBUmainPowerMonitor::Power3V3OK(bool readIfInvalid /*= false*/)
{
    if (readIfInvalid && !IsValid(_3V3.Value()))
    {
        Read3V3();
    }
    return _3V3.IsOk();
}

void MBUmainPowerMonitor::Read48V()
{
    _48V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_48V, (ResistanceHigh)MBUmainPopulation::MON48VRHigh,
                                                               (ResistanceHigh)MBUmainPopulation::MON48VRLow ) );
    _48VDiagnostic.Update( _48V.Value(), IsInRange );
}

void MBUmainPowerMonitor::Read5V()
{
    _5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V, (ResistanceHigh)MBUmainPopulation::MON5VRHigh,
                                                             (ResistanceHigh)MBUmainPopulation::MON5VRLow ) );
    _5VDiagnostic.Update( _5V.Value(), IsInRange );
}

void MBUmainPowerMonitor::Read5VHandle()
{
    _5VHandle.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V_MH, (ResistanceHigh)MBUmainPopulation::MON5VMHRHigh,
                                                                      (ResistanceHigh)MBUmainPopulation::MON5VMHRLow ) );
    _5VHandleDiagnostic.Update( _5VHandle.Value(), IsInRange );
}

void MBUmainPowerMonitor::Read5VSensor()
{
    _5VSensor.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V_MS, (ResistanceHigh)MBUmainPopulation::MON5VMSRHigh,
                                                                      (ResistanceHigh)MBUmainPopulation::MON5VMSRLow ) );
    _5VSensorDiagnostic.Update( _5VSensor.Value(), IsInRange );
}

void MBUmainPowerMonitor::Read5VBase()
{
    _5VBase.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V_MB, (ResistanceHigh)MBUmainPopulation::MON5VMBRHigh,
                                                                    (ResistanceHigh)MBUmainPopulation::MON5VMBRLow ) );
    _5VBaseDiagnostic.Update( _5VBase.Value(), IsInRange );
}

void MBUmainPowerMonitor::Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    _3V3.Update( PowerMonitor::ReadVoltage( HWMap::ADC1_VREFINT, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update( _3V3.Value(), IsInRange );
}
