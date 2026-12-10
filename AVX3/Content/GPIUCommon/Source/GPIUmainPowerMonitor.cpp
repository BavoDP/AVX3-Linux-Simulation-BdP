/// GPIUmain device specific power monitoring.
///

// Includes
#include "GPIUCommon/GPIUmainPowerMonitor.h"
#include "GPIUCommon/GPIUCommonParameters.h"
#include "GPIUCommon/Generated/HWMap.h"

#include "AVX3Calibration/GPIUmainCalibration.h"
#include "AVX3Population/GPIUmainPopulation.h"

#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/DataHelpers.h"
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

ErrorNo GPIUmainPowerMonitor::Status = ErrorNotInitialised;

// Limits for detecting low and high voltage faults
const Voltage GPIUmainPowerMonitor::_48VLowLimit = Convert::FloatTo<Voltage>( 36.0f );
const Voltage GPIUmainPowerMonitor::_48VHighLimit = Convert::FloatTo<Voltage>( 53.0f );
const Voltage GPIUmainPowerMonitor::_5VLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage GPIUmainPowerMonitor::_5VHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage GPIUmainPowerMonitor::_3V3LowLimit = Convert::FloatTo<Voltage>( 3.0f );
const Voltage GPIUmainPowerMonitor::_3V3HighLimit = Convert::FloatTo<Voltage>( 3.6f );
const Voltage GPIUmainPowerMonitor::_3V3MLowLimit = Convert::FloatTo<Voltage>( 3.0f );
const Voltage GPIUmainPowerMonitor::_3V3MHighLimit = Convert::FloatTo<Voltage>( 3.6f );
const Voltage GPIUmainPowerMonitor::_5VILowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage GPIUmainPowerMonitor::_5VIHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage GPIUmainPowerMonitor::_14V7ILowLimit = Convert::FloatTo<Voltage>( 13.5f );
const Voltage GPIUmainPowerMonitor::_14V7IHighLimit = Convert::FloatTo<Voltage>( 15.9f );
const Voltage GPIUmainPowerMonitor::_VREFILowLimit = Convert::FloatTo<Voltage>( 3.9f );
const Voltage GPIUmainPowerMonitor::_VREFIHighLimit = Convert::FloatTo<Voltage>( 4.2f );

VoltageReading GPIUmainPowerMonitor::_48V( PowerMonitor::MaxPermittedReadErrors, _48VLowLimit, _48VHighLimit, PowerMonitor::VoltageFaultHysteresis  );
VoltageReading GPIUmainPowerMonitor::_5V( PowerMonitor::MaxPermittedReadErrors, _5VLowLimit, _5VHighLimit, PowerMonitor::VoltageFaultHysteresis  );
VoltageReading GPIUmainPowerMonitor::_3V3( PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3HighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading GPIUmainPowerMonitor::_3V3M( PowerMonitor::MaxPermittedReadErrors, _3V3MLowLimit, _3V3MHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading GPIUmainPowerMonitor::_5VIA( PowerMonitor::MaxPermittedReadErrors, _5VILowLimit, _5VIHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading GPIUmainPowerMonitor::_14V7IA( PowerMonitor::MaxPermittedReadErrors, _14V7ILowLimit, _14V7IHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading GPIUmainPowerMonitor::_VREFIA( PowerMonitor::MaxPermittedReadErrors, _VREFILowLimit, _VREFIHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading GPIUmainPowerMonitor::_5VIB( PowerMonitor::MaxPermittedReadErrors, _5VILowLimit, _5VIHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading GPIUmainPowerMonitor::_14V7IB( PowerMonitor::MaxPermittedReadErrors, _14V7ILowLimit, _14V7IHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading GPIUmainPowerMonitor::_VREFIB( PowerMonitor::MaxPermittedReadErrors, _VREFILowLimit, _VREFIHighLimit, PowerMonitor::VoltageFaultHysteresis );

LevelDiagnostic GPIUmainPowerMonitor::_48VDiagnostic;
LevelDiagnostic GPIUmainPowerMonitor::_5VDiagnostic;
LevelDiagnostic GPIUmainPowerMonitor::_3V3Diagnostic;
LevelDiagnostic GPIUmainPowerMonitor::_3V3MDiagnostic;
LevelDiagnostic GPIUmainPowerMonitor::_5VIADiagnostic;
LevelDiagnostic GPIUmainPowerMonitor::_14V7IADiagnostic;
LevelDiagnostic GPIUmainPowerMonitor::_VREFIADiagnostic;
LevelDiagnostic GPIUmainPowerMonitor::_5VIBDiagnostic;
LevelDiagnostic GPIUmainPowerMonitor::_14V7IBDiagnostic;
LevelDiagnostic GPIUmainPowerMonitor::_VREFIBDiagnostic;

HamJet::RTE::Patterns::Function<void> GPIUmainPowerMonitor::_reads[] =
{
    &Read48V,
    &Read5V,
    &Read3V3,
    &Read3V3M,
    &Read5VIA,
    &Read14V7IA,
    &ReadVREFIA,
    &Read5VIB,
    &Read14V7IB,
    &ReadVREFIB
};
const uint32_t GPIUmainPowerMonitor::_readsCount = NUM_ELEMS( _reads );

bool GPIUmainPowerMonitor::_analogIOAIsUsed( false );
bool GPIUmainPowerMonitor::_analogIOBIsUsed( false );

void GPIUmainPowerMonitor::Init()
{
    PowerMonitor::Init( HWMap::ADCChannel::ADC1_VTS );

    Status = ( IsValid( GPIUmainCalibration::InternalADCVREF ) &&
               IsValid( GPIUmainPopulation::MON48VRHigh ) &&
               IsValid( GPIUmainPopulation::MON48VRLow ) &&
               IsValid( GPIUmainPopulation::MON5VRHigh ) &&
               IsValid( GPIUmainPopulation::MON5VRLow ) &&
               IsValid( GPIUmainPopulation::MON3V3MRHigh ) &&
               IsValid( GPIUmainPopulation::MON3V3MRLow ) &&
               IsValid( GPIUmainPopulation::AIOMON14V7RHigh ) &&
               IsValid( GPIUmainPopulation::AIOMON14V7RLow ) ) ? ErrorOK : ErrorInvalid;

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
        _3V3M.SetError();
        _5VIA.SetError();
        _14V7IA.SetError();
        _VREFIA.SetError();
        _5VIB.SetError();
        _14V7IB.SetError();
        _VREFIB.SetError();
    }
}


void GPIUmainPowerMonitor::Poll()
{
    static uint_fast8_t index = 0;

    if ( Status == ErrorNo::ErrorOK )
    {
        if ( index >= _readsCount )
        {
            index = 0;
        }

        _reads[index]();

        index++;
    }
}

void GPIUmainPowerMonitor::HandleNewParametersLoaded()
{
    _analogIOAIsUsed = ( GPIUCommonParameters::AnalogInputAIsUsed() || GPIUCommonParameters::AnalogOutputAIsUsed() );
    _analogIOBIsUsed = ( GPIUCommonParameters::AnalogInputBIsUsed() || GPIUCommonParameters::AnalogOutputBIsUsed() );
}


Discrete GPIUmainPowerMonitor::Power48VOK( bool readIfInvalid /* = false */ )
{
    if ( readIfInvalid && !IsValid( _48V.Value() ) )
    {
        Read48V();
    }
    return _48V.IsOk();
}

Discrete GPIUmainPowerMonitor::Power5VOK( bool readIfInvalid /* = false */ )
{
    if ( readIfInvalid && !IsValid( _5V.Value() ) )
    {
        Read5V();
    }
    return _5V.IsOk();
}

Discrete GPIUmainPowerMonitor::Power3V3OK( bool readIfInvalid /* = false */ )
{
    if ( readIfInvalid && !IsValid( _3V3.Value() ) )
    {
        Read3V3();
    }
    return _3V3.IsOk();
}

Discrete GPIUmainPowerMonitor::Power3V3MOK( bool readIfInvalid /* = false */ )
{
    if ( readIfInvalid && !IsValid( _3V3M.Value() ) )
    {
        Read3V3M();
    }
    return _3V3M.IsOk();
}

Discrete GPIUmainPowerMonitor::Power5VIAOK( bool readIfInvalid /* = false */ )
{
    if ( readIfInvalid && !IsValid( _5VIA.Value() ) )
    {
        Read5VIA();
    }
    return _5VIA.IsOk();
}

Discrete GPIUmainPowerMonitor::Power14V7IAOK( bool readIfInvalid /* = false */ )
{
    if ( readIfInvalid && !IsValid( _14V7IA.Value() ) )
    {
        Read14V7IA();
    }
    return _14V7IA.IsOk();
}

Discrete GPIUmainPowerMonitor::PowerVREFIAOK( bool readIfInvalid /* = false */ )
{
    if ( readIfInvalid && !IsValid( _VREFIA.Value() ) )
    {
        ReadVREFIA();
    }
    return _VREFIA.IsOk();
}

Discrete GPIUmainPowerMonitor::Power5VIBOK( bool readIfInvalid /* = false */ )
{
    if ( readIfInvalid && !IsValid( _5VIB.Value() ) )
    {
        Read5VIB();
    }
    return _5VIB.IsOk();
}

Discrete GPIUmainPowerMonitor::Power14V7IBOK( bool readIfInvalid /* = false */ )
{
    if ( readIfInvalid && !IsValid( _14V7IB.Value() ) )
    {
        Read14V7IB();
    }
    return _14V7IB.IsOk();
}

Discrete GPIUmainPowerMonitor::PowerVREFIBOK( bool readIfInvalid /* = false */ )
{
    if ( readIfInvalid && !IsValid( _VREFIB.Value() ) )
    {
        ReadVREFIB();
    }
    return _VREFIB.IsOk();
}

void GPIUmainPowerMonitor::Read48V()
{
     _48V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_48V, (ResistanceHigh)GPIUmainPopulation::MON48VRHigh,
                                                                (ResistanceHigh)GPIUmainPopulation::MON48VRLow ) );
    _48VDiagnostic.Update( _48V.Value(), IsInRange );
}

void GPIUmainPowerMonitor::Read5V()
{
    _5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V, (ResistanceHigh)GPIUmainPopulation::MON5VRHigh,
                                                             (ResistanceHigh)GPIUmainPopulation::MON5VRLow ) );
    _5VDiagnostic.Update( _5V.Value(), IsInRange );
}

void GPIUmainPowerMonitor::Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    _3V3.Update( PowerMonitor::ReadVoltage( HWMap::ADC1_VREFINT, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update( _3V3.Value(), IsInRange );
}

void GPIUmainPowerMonitor::Read3V3M()
{
    _3V3M.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_3V3_M, (ResistanceHigh)GPIUmainPopulation::MON3V3MRHigh,
                                                                  (ResistanceHigh)GPIUmainPopulation::MON3V3MRLow ) );
    _3V3MDiagnostic.Update( _3V3M.Value(), IsInRange );
}

void GPIUmainPowerMonitor::Read5VIA()
{
    _5VIA.Update( _analogIOAIsUsed ? ( PowerMonitor::ReadVoltage( HWMap::ADCAIO_A_MON_5V ) )
                                   : Voltage::NotFitted );

    _5VIADiagnostic.Update( _5VIA.Value(), IsInRange );
}

void GPIUmainPowerMonitor::Read14V7IA()
{
    _14V7IA.Update( _analogIOAIsUsed ? ( PowerMonitor::ReadVoltage( HWMap::ADCAIO_A_MON_14V7, (ResistanceHigh)GPIUmainPopulation::AIOMON14V7RHigh,
                                                                                              (ResistanceHigh)GPIUmainPopulation::AIOMON14V7RLow ) )
                                     : Voltage::NotFitted );

    _14V7IADiagnostic.Update( _14V7IA.Value(), IsInRange );
}

void GPIUmainPowerMonitor::ReadVREFIA()
{
    _VREFIA.Update( _analogIOAIsUsed ? ( PowerMonitor::ReadVoltage( HWMap::ADCAIO_A_MON_REF ) )
                                     : Voltage::NotFitted );

    _VREFIADiagnostic.Update( _VREFIA.Value(), IsInRange );
}

void GPIUmainPowerMonitor::Read5VIB()
{
    _5VIB.Update( _analogIOBIsUsed ? ( PowerMonitor::ReadVoltage( HWMap::ADCAIO_B_MON_5V ) )
                                   : Voltage::NotFitted );

    _5VIBDiagnostic.Update( _5VIB.Value(), IsInRange );
}

void GPIUmainPowerMonitor::Read14V7IB()
{
    _14V7IB.Update( _analogIOBIsUsed ? ( PowerMonitor::ReadVoltage( HWMap::ADCAIO_B_MON_14V7, (ResistanceHigh)GPIUmainPopulation::AIOMON14V7RHigh,
                                                                                              (ResistanceHigh)GPIUmainPopulation::AIOMON14V7RLow ) )
                                     : Voltage::NotFitted );

    _14V7IBDiagnostic.Update( _14V7IB.Value(), IsInRange );
}

void GPIUmainPowerMonitor::ReadVREFIB()
{
    _VREFIB.Update( _analogIOBIsUsed ? ( PowerMonitor::ReadVoltage( HWMap::ADCAIO_B_MON_REF ) )
                                     : Voltage::NotFitted );

    _VREFIBDiagnostic.Update( _VREFIB.Value(), IsInRange );
}