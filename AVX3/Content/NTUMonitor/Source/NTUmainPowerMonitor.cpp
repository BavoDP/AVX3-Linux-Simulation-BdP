/// NTUmain device specific power monitoring.
///
/// @file NTUmainPowerMonitor.cpp
/// @date 08/08/2016
///

// Includes
#include "NTUmainPowerMonitor.h"
#include "Utilities.h"
#include "Generated/HWMap.h"

#include "AVX3Calibration/NTUmainCalibration.h"

#include "AVX3Population/NTUmainPopulation.h"

#include "HJDataUtilities/Convert.h"

#include "HJTypes/Types.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Patterns/Functor.h"

#include "HJDataUtilities/DataHelpers.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::RTE::Diagnostics;

ErrorNo NTUmainPowerMonitor::Status = ErrorNotInitialised;

// Limits for detecting low and high voltage faults
const Voltage NTUmainPowerMonitor::_48VLowLimit = Convert::FloatTo<Voltage>( 36.0f );
const Voltage NTUmainPowerMonitor::_48VHighLimit = Convert::FloatTo<Voltage>( 51.0f );
const Voltage NTUmainPowerMonitor::_5VLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage NTUmainPowerMonitor::_5VHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage NTUmainPowerMonitor::_StnIn48VLowLimit = Convert::FloatTo<Voltage>( 36.0f );
const Voltage NTUmainPowerMonitor::_StnIn48VHighLimit = Convert::FloatTo<Voltage>( 51.0f );
const Voltage NTUmainPowerMonitor::_StnOut48VLowLimit = Convert::FloatTo<Voltage>( 44.0f );
const Voltage NTUmainPowerMonitor::_StnOut48VHighLimit = Convert::FloatTo<Voltage>( 54.0f );
const Voltage NTUmainPowerMonitor::_StnOut5VLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage NTUmainPowerMonitor::_StnOut5VHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage NTUmainPowerMonitor::_3V3LowLimit = Convert::FloatTo<Voltage>( 3.0f );
const Voltage NTUmainPowerMonitor::_3V3HighLimit = Convert::FloatTo<Voltage>( 3.6f );

VoltageReading NTUmainPowerMonitor::_48V( PowerMonitor::MaxPermittedReadErrors, _48VLowLimit, _48VHighLimit,
                                            PowerMonitor::VoltageFaultHysteresis );
VoltageReading NTUmainPowerMonitor::_5V( PowerMonitor::MaxPermittedReadErrors, _5VLowLimit, _5VHighLimit,
                                            PowerMonitor::VoltageFaultHysteresis );
VoltageReading NTUmainPowerMonitor::_stnIn48V( PowerMonitor::MaxPermittedReadErrors, _StnIn48VLowLimit, _StnIn48VHighLimit,
                                            PowerMonitor::VoltageFaultHysteresis );
CurrentReading NTUmainPowerMonitor::_stnIn48VI( PowerMonitor::MaxPermittedReadErrors );
TemperatureReading NTUmainPowerMonitor::_stnInTemp( PowerMonitor::MaxPermittedReadErrors );
VoltageReading NTUmainPowerMonitor::_stnOut48V( PowerMonitor::MaxPermittedReadErrors, _StnOut48VLowLimit, _StnOut48VHighLimit,
                                            PowerMonitor::VoltageFaultHysteresis );
CurrentReading NTUmainPowerMonitor::_stnOut48VI( PowerMonitor::MaxPermittedReadErrors );
VoltageReading NTUmainPowerMonitor::_stnOut5V( PowerMonitor::MaxPermittedReadErrors, _StnOut5VLowLimit, _StnOut5VHighLimit,
                                            PowerMonitor::VoltageFaultHysteresis );
TemperatureReading NTUmainPowerMonitor::_stnOutTemp( PowerMonitor::MaxPermittedReadErrors );
VoltageReading NTUmainPowerMonitor::_3V3( PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3HighLimit,
                                            PowerMonitor::VoltageFaultHysteresis );

LevelDiagnostic NTUmainPowerMonitor::_48VDiagnostic;
LevelDiagnostic NTUmainPowerMonitor::_5VDiagnostic;
LevelDiagnostic NTUmainPowerMonitor::_stnIn48VDiagnostic;
LevelDiagnostic NTUmainPowerMonitor::_stnIn48VIDiagnostic;
LevelDiagnostic NTUmainPowerMonitor::_stnInTempDiagnostic;
LevelDiagnostic NTUmainPowerMonitor::_stnOut48VDiagnostic;
LevelDiagnostic NTUmainPowerMonitor::_stnOut48VIDiagnostic;
LevelDiagnostic NTUmainPowerMonitor::_stnOut5VDiagnostic;
LevelDiagnostic NTUmainPowerMonitor::_stnOutTempDiagnostic;
LevelDiagnostic NTUmainPowerMonitor::_3V3Diagnostic;

HamJet::RTE::Patterns::Function<void> NTUmainPowerMonitor::_reads[] =
{
    Read48V,
    Read5V,
    ReadStnIn48V,
    ReadStnIn48VI,
    ReadStnInTemp,
    ReadStnOut48V,
    ReadStnOut48VI,
    ReadStnOut5V,
    ReadStnOutTemp,
    Read3V3
};
const uint32_t NTUmainPowerMonitor::_ReadsCount = NUM_ELEMS( _reads );

uint_fast8_t NTUmainPowerMonitor::_counter = 0;

void NTUmainPowerMonitor::Init()
{
    PowerMonitor::Init( HWMap::ADCChannel::ADC1_VTS );

    Status = (IsValid( (Voltage)NTUmainCalibration::InternalADCVREF ) &&
        IsValid( (ResistanceHigh)NTUmainPopulation::MON48VRHigh ) &&
        IsValid( (ResistanceHigh)NTUmainPopulation::MON48VRLow ) &&
        IsValid( (ResistanceHigh)NTUmainPopulation::MON5VRHigh ) &&
        IsValid( (ResistanceHigh)NTUmainPopulation::MON5VRLow ) &&
        IsValid( (ResistanceSuperLow)NTUmainPopulation::MONSTNIN48VRShunt ) &&
        IsValid( (ResistanceSuperLow)NTUmainPopulation::MONSTNOUT48VRShunt ) &&
        IsValid( (ResistanceHigh)NTUmainPopulation::MONSTNOUT5VRHigh ) &&
        IsValid( (ResistanceHigh)NTUmainPopulation::MONSTNOUT5VRLow )) ? ErrorOK : ErrorInvalid;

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
        _48V.SetError();
        _5V.SetError();
        _stnIn48V.SetError();
        _stnIn48VI.SetError();
        _stnInTemp.SetError();
        _stnOut48V.SetError();
        _stnOut48VI.SetError();
        _stnOut5V.SetError();
        _stnOutTemp.SetError();
        _3V3.SetError();
    }
}

void NTUmainPowerMonitor::Poll()
{
    if (Status == ErrorNo::ErrorOK)
    {
        if (_counter >= _ReadsCount)
        {
            _counter = 0;
        }

        _reads[_counter]();

        _counter++;
    }
}

Discrete NTUmainPowerMonitor::Power48VOK()
{
    return _48V.IsOk();
}

Discrete NTUmainPowerMonitor::Power5VOK()
{

    return _5V.IsOk();
}

Discrete NTUmainPowerMonitor::PowerStnIn48VOK()
{
    return _stnIn48V.IsOk();
}

Discrete NTUmainPowerMonitor::PowerStnOut48VOK()
{
    return _stnOut48V.IsOk();
}

Discrete NTUmainPowerMonitor::PowerstnOut5VOK()
{
    return _stnOut5V.IsOk();
}

Discrete NTUmainPowerMonitor::Power3V3OK()
{
    return _3V3.IsOk();
}

void NTUmainPowerMonitor::Read48V()
{
    _48V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_48V, (ResistanceHigh)NTUmainPopulation::MON48VRHigh,
                                                               (ResistanceHigh)NTUmainPopulation::MON48VRLow ) );
    _48VDiagnostic.Update(_48V.Value(), IsInRange);
}
void NTUmainPowerMonitor::Read5V()
{
    _5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V, (ResistanceHigh)NTUmainPopulation::MON5VRHigh,
                                                             (ResistanceHigh)NTUmainPopulation::MON5VRLow ) );
    _5VDiagnostic.Update(_5V.Value(), IsInRange);

}
void NTUmainPowerMonitor::ReadStnIn48V()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &NTUmainPowerMonitor::UpdateStnIn48V );
    HAL::ReadADCAsync( HWMap::ADCMON_STN_IN_VBUS_48V_P2, callback );
}
void NTUmainPowerMonitor::ReadStnIn48VI()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &NTUmainPowerMonitor::UpdateStnIn48VI );
    HAL::ReadADCAsync( HWMap::ADCMON_STN_IN_VSENSE_48V_P2, callback );
}
void NTUmainPowerMonitor::ReadStnInTemp()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &NTUmainPowerMonitor::UpdateStnInTemp );
    HAL::ReadADCAsync( HWMap::ADCMON_STN_IN_TEMP, callback );
}

void NTUmainPowerMonitor::ReadStnOut48V()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &NTUmainPowerMonitor::UpdateStnOut48V );
    HAL::ReadADCAsync( HWMap::ADCMON_STN_OUT_VBUS_48V_X2, callback );
}
void NTUmainPowerMonitor::ReadStnOut48VI()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &NTUmainPowerMonitor::UpdateStnOut48VI );
    HAL::ReadADCAsync( HWMap::ADCMON_STN_OUT_VSENSE_48V_X2, callback );
}

void NTUmainPowerMonitor::ReadStnOut5V()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &NTUmainPowerMonitor::UpdateStnOut5V );
    HAL::ReadADCAsync( HWMap::ADCMON_STN_OUT_VBUS_5V_X, callback );
}

void NTUmainPowerMonitor::ReadStnOutTemp()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &NTUmainPowerMonitor::UpdateStnOutTemp );
    HAL::ReadADCAsync( HWMap::ADCMON_STN_OUT_TEMP, callback );
}

void NTUmainPowerMonitor::Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    _3V3.Update( PowerMonitor::ReadVoltage( HWMap::ADC1_VREFINT, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update(_3V3.Value(), IsInRange);
}

void NTUmainPowerMonitor::UpdateStnIn48V( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    Voltage voltage = success ? reading : Voltage::Error;
    _stnIn48V.Update( reading );
    _stnIn48VDiagnostic.Update( _stnIn48V.Value(), IsInRange );
}

void NTUmainPowerMonitor::UpdateStnIn48VI( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in uV, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from uV ADC reading to VoltageBipolarLong!" );
    VoltageBipolarLong volts = VoltageBipolarLong{ reading };
    CurrentBipolar current = success ? Utilities::VoltageTo<CurrentBipolar>( volts,
                                                                             ResistanceSuperLow{ NTUmainPopulation::MONSTNIN48VRShunt } )
                                     : CurrentBipolar::Error;
    _stnIn48VI.Update( current );
    _stnIn48VIDiagnostic.Update( _stnIn48VI.Value(), IsInRange );
}

void NTUmainPowerMonitor::UpdateStnInTemp( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    TemperatureBipolarShortish temp = success ? Utilities::InterpretADCReadingAsTemperature( reading )
                                    : TemperatureBipolarShortish::Error;
    _stnInTemp.Update( temp );
    _stnInTempDiagnostic.Update( _stnInTemp.Value(), IsInRange );
}

void NTUmainPowerMonitor::UpdateStnOut48V( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    Voltage voltage = success ? reading : Voltage::Error;
    _stnOut48V.Update( reading );
    _stnOut48VDiagnostic.Update( _stnOut48V.Value(), IsInRange );
}

void NTUmainPowerMonitor::UpdateStnOut48VI( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in uV, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from uV ADC reading to VoltageBipolarLong!" );
    VoltageBipolarLong volts = VoltageBipolarLong{ reading };
    CurrentBipolar current = success ? Utilities::VoltageTo<CurrentBipolar>( volts,
                                                                             ResistanceSuperLow{ NTUmainPopulation::MONSTNOUT48VRShunt} )
                                     : CurrentBipolar::Error;
    _stnOut48VI.Update( current );
    _stnOut48VIDiagnostic.Update( _stnOut48VI.Value(), IsInRange );
}

void NTUmainPowerMonitor::UpdateStnOut5V( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in *mV*, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from mV ADC reading to VoltageBipolarLong!" );
    Voltage voltage = success ? PowerMonitor::CalculateVoltage( VoltageBipolarLong{ reading * 1000L },
                                                                (ResistanceHigh)NTUmainPopulation::MONSTNOUT5VRHigh,
                                                                (ResistanceHigh)NTUmainPopulation::MONSTNOUT5VRLow,
                                                                (ResistanceHigh)NTUmainPopulation::MONSTNOUT5VRInput )
                              : Voltage::Error;
    _stnOut5V.Update( voltage );
    _stnOut5VDiagnostic.Update( _stnOut5V.Value(), IsInRange );
}

void NTUmainPowerMonitor::UpdateStnOutTemp( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    TemperatureBipolarShortish temp = success ? Utilities::InterpretADCReadingAsTemperature( reading )
                                    : TemperatureBipolarShortish::Error;
    _stnOutTemp.Update( temp );
    _stnOutTempDiagnostic.Update( _stnOutTemp.Value(), IsInRange );
}
