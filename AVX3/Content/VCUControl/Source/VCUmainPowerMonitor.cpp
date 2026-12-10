/// VCUmain device specific power monitoring.
///
/// @file VCUmainPowerMonitor.cpp
/// @date 03/10/2016
///

// Includes
#include "VCUmainPowerMonitor.h"
#include "Generated/HWMap.h"
#include "Utilities.h"

#include "AVX3Calibration/VCUmainCalibration.h"

#include "AVX3Population/VCUmainPopulation.h"

#include "HJTypes/Types.h"

#include "AVX3Protocol/Protocol.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Patterns/Functor.h"

#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/DataHelpers.h"

#include "HJNetworkComms/NetworkService.h"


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

ErrorNo VCUmainPowerMonitor::Status = ErrorNotInitialised;

// Limits for detecting low and high voltage faults
const Voltage VCUmainPowerMonitor::_48VLowLimit = Convert::FloatTo<Voltage>( 36.0f );
const Voltage VCUmainPowerMonitor::_48VHighLimit = Convert::FloatTo<Voltage>( 51.0f );
const Voltage VCUmainPowerMonitor::_5VLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage VCUmainPowerMonitor::_5VHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage VCUmainPowerMonitor::_stationBus48VLowLimit = Convert::FloatTo<Voltage>( 44.0f );
const Voltage VCUmainPowerMonitor::_stationBus48VHighLimit = Convert::FloatTo<Voltage>( 53.0f );
const Voltage VCUmainPowerMonitor::_stationBus5VLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage VCUmainPowerMonitor::_stationBus5VHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage VCUmainPowerMonitor::_extensionBus48VLowLimit = Convert::FloatTo<Voltage>( 46.0f );
const Voltage VCUmainPowerMonitor::_extensionBus48VHighLimit = Convert::FloatTo<Voltage>( 51.0f );
const Voltage VCUmainPowerMonitor::_3V3LowLimit = Convert::FloatTo<Voltage>( 3.0f );
const Voltage VCUmainPowerMonitor::_3V3HighLimit = Convert::FloatTo<Voltage>( 3.6f );

VoltageReading VCUmainPowerMonitor::_48V( PowerMonitor::MaxPermittedReadErrors, _48VLowLimit, _48VHighLimit,
                                            PowerMonitor::VoltageFaultHysteresis );
VoltageReading VCUmainPowerMonitor::_5V( PowerMonitor::MaxPermittedReadErrors, _5VLowLimit, _5VHighLimit,
                                            PowerMonitor::VoltageFaultHysteresis  );
VoltageReading VCUmainPowerMonitor::_stationBus48V( PowerMonitor::MaxPermittedReadErrors, _stationBus48VLowLimit, _stationBus48VHighLimit,
                                            PowerMonitor::VoltageFaultHysteresis  );
CurrentReading VCUmainPowerMonitor::_stationBus48VC( PowerMonitor::MaxPermittedReadErrors );
VoltageReading VCUmainPowerMonitor::_stationBus5V( PowerMonitor::MaxPermittedReadErrors, _stationBus5VLowLimit, _stationBus5VHighLimit,
                                            PowerMonitor::VoltageFaultHysteresis  );
TemperatureReading VCUmainPowerMonitor::_stationBusT( PowerMonitor::MaxPermittedReadErrors );
VoltageReading VCUmainPowerMonitor::_extensionBus48V ( PowerMonitor::MaxPermittedReadErrors, _extensionBus48VLowLimit, _extensionBus48VHighLimit,
                                            PowerMonitor::VoltageFaultHysteresis  );
CurrentReading VCUmainPowerMonitor::_extensionBus48VC( PowerMonitor::MaxPermittedReadErrors );
TemperatureReading VCUmainPowerMonitor::_extensionBusT( PowerMonitor::MaxPermittedReadErrors );
VoltageReading VCUmainPowerMonitor::_3V3( PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3HighLimit,
                                            PowerMonitor::VoltageFaultHysteresis  );

LevelDiagnostic VCUmainPowerMonitor::_48VDiagnostic;
LevelDiagnostic VCUmainPowerMonitor::_5VDiagnostic;
LevelDiagnostic VCUmainPowerMonitor::_stationBus48VDiagnostic;
LevelDiagnostic VCUmainPowerMonitor::_stationBus48VCDiagnostic;
LevelDiagnostic VCUmainPowerMonitor::_stationBus5VDiagnostic;
LevelDiagnostic VCUmainPowerMonitor::_stationBusTDiagnostic;
LevelDiagnostic VCUmainPowerMonitor::_extensionBus48VDiagnostic;
LevelDiagnostic VCUmainPowerMonitor::_extensionBus48VCDiagnostic;
LevelDiagnostic VCUmainPowerMonitor::_extensionBusTDiagnostic;
LevelDiagnostic VCUmainPowerMonitor::_3V3Diagnostic;

HamJet::RTE::Patterns::Function<void> VCUmainPowerMonitor::_reads[] =
{
    Read48V,
    Read5V,
    ReadStationBus48V,
    ReadStationBus48VC,
    ReadStationBus5V,
    ReadStationBusT,
    ReadExtensionBus48V,
    ReadExtensionBus48VC,
    ReadExtensionBusT,
    Read3V3
};
const uint32_t VCUmainPowerMonitor::_readsCount = NUM_ELEMS(_reads);

uint_fast8_t VCUmainPowerMonitor::_counter = 0;

void VCUmainPowerMonitor::Init()
{
    PowerMonitor::Init( HWMap::ADCChannel::ADC1_VTS );

    Status = (IsValid( VCUmainCalibration::InternalADCVREF ) &&
        IsValid( VCUmainPopulation::MON48VRHigh ) &&
        IsValid( VCUmainPopulation::MON48VRLow ) &&
        IsValid( VCUmainPopulation::MON5VRHigh ) &&
        IsValid( VCUmainPopulation::MON5VRLow ) &&
        IsValid( VCUmainPopulation::MONSTN48VRShunt ) &&
        IsValid( VCUmainPopulation::MONSTN5VRHigh ) &&
        IsValid( VCUmainPopulation::MONSTN5VRLow ) &&
        IsValid( VCUmainPopulation::MONEXT48VRShunt )) ? ErrorOK : ErrorInvalid;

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
        _stationBus48V.SetError();
        _stationBus48VC.SetError();
        _stationBus5V.SetError();
        _stationBusT.SetError();
        _extensionBus48V.SetError();
        _extensionBus48VC.SetError();
        _extensionBusT.SetError();
        _3V3.SetError();
    }
}

void VCUmainPowerMonitor::Poll()
{
    if (Status == ErrorNo::ErrorOK)
    {
        if (_counter >= _readsCount)
        {
            _counter = 0;
        }

        _reads[_counter]();

        _counter++;
    }
}

Discrete VCUmainPowerMonitor::Power48VOK()
{
    return _48V.IsOk();
}

Discrete VCUmainPowerMonitor::Power5VOK()
{
    return _5V.IsOk();
}

Discrete VCUmainPowerMonitor::PowerStationBus48VOK()
{
    return _stationBus48V.IsOk();
}

Discrete VCUmainPowerMonitor::PowerStationBus5VOK()
{
    return _stationBus5V.IsOk();
}

Discrete VCUmainPowerMonitor::PowerExtensionBus48VOK()
{
    return _extensionBus48V.IsOk();
}

Discrete VCUmainPowerMonitor::Power3V3OK()
{
    return _3V3.IsOk();
}

void VCUmainPowerMonitor::Read48V()
{
    _48V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_48V, (ResistanceHigh)VCUmainPopulation::MON48VRHigh,
                                                               (ResistanceHigh)VCUmainPopulation::MON48VRLow ) );
    _48VDiagnostic.Update(_48V.Value(), IsInRange);
}

void VCUmainPowerMonitor::Read5V()
{
    _5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V, (ResistanceHigh)VCUmainPopulation::MON5VRHigh,
                                                             (ResistanceHigh)VCUmainPopulation::MON5VRLow ) );
    _5VDiagnostic.Update(_5V.Value(), IsInRange);
}

void VCUmainPowerMonitor::ReadStationBus48V()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &VCUmainPowerMonitor::UpdateStationBus48V );
    HAL::ReadADCAsync( HWMap::ADCMON_STN_BUS_VBUS_48V_SM2, callback );
}

void VCUmainPowerMonitor::ReadStationBus48VC()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &VCUmainPowerMonitor::UpdateStationBus48VC );
    HAL::ReadADCAsync( HWMap::ADCMON_STN_BUS_VSENSE_48V_SM2, callback );
}

void VCUmainPowerMonitor::ReadStationBus5V()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &VCUmainPowerMonitor::UpdateStationBus5V );
    HAL::ReadADCAsync( HWMap::ADCMON_STN_BUS_VBUS_MON_5V_SM, callback );
}

void VCUmainPowerMonitor::ReadStationBusT()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &VCUmainPowerMonitor::UpdateStationBusT );
    HAL::ReadADCAsync( HWMap::ADCMON_STN_BUS_TEMP, callback );
}

void VCUmainPowerMonitor::ReadExtensionBus48V()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &VCUmainPowerMonitor::UpdateExtensionBus48V );
    HAL::ReadADCAsync( HWMap::ADCMON_EXT_BUS_VBUS_48V_E2, callback );
}
void VCUmainPowerMonitor::ReadExtensionBus48VC()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &VCUmainPowerMonitor::UpdateExtensionBus48VC );
    HAL::ReadADCAsync( HWMap::ADCMON_EXT_BUS_VSENSE_48V_E2, callback );
}

void VCUmainPowerMonitor::ReadExtensionBusT()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &VCUmainPowerMonitor::UpdateExtensionBusT );
    HAL::ReadADCAsync( HWMap::ADCMON_EXT_BUS_TEMP, callback );
}

void VCUmainPowerMonitor::Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    _3V3.Update( PowerMonitor::ReadVoltage( HWMap::ADC1_VREFINT, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update(_3V3.Value(), IsInRange);
}

void VCUmainPowerMonitor::UpdateStationBus48V( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    Voltage voltage = success ? reading : Voltage::Error;
    _stationBus48V.Update( reading );
    _stationBus48VDiagnostic.Update( _stationBus48V.Value(), IsInRange );
}

void VCUmainPowerMonitor::UpdateStationBus48VC( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in uV, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from uV ADC reading to VoltageBipolarLong!" );
    VoltageBipolarLong volts = VoltageBipolarLong{ reading };
    CurrentBipolar current = success ? Utilities::VoltageTo<CurrentBipolar>( volts,
                                                                             ResistanceSuperLow{ VCUmainPopulation::MONSTN48VRShunt } )
                                     : CurrentBipolar::Error;
    _stationBus48VC.Update( current );
    _stationBus48VCDiagnostic.Update( _stationBus48VC.Value(), IsInRange );
}

void VCUmainPowerMonitor::UpdateStationBus5V( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in *mV*, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from mV ADC reading to VoltageBipolarLong!" );
    Voltage voltage = success ? PowerMonitor::CalculateVoltage( VoltageBipolarLong{ reading * 1000L },
                                                                (ResistanceHigh)VCUmainPopulation::MONSTN5VRHigh,
                                                                (ResistanceHigh)VCUmainPopulation::MONSTN5VRLow,
                                                                (ResistanceHigh)VCUmainPopulation::MONSTN5VRInput )
                              : Voltage::Error;
    _stationBus5V.Update( voltage );
    _stationBus5VDiagnostic.Update( _stationBus5V.Value(), IsInRange );
}

void VCUmainPowerMonitor::UpdateStationBusT( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    TemperatureBipolarShortish temp = success ? Utilities::InterpretADCReadingAsTemperature( reading )
                                    : TemperatureBipolarShortish::Error;
    _stationBusT.Update( temp );
    _stationBusTDiagnostic.Update( _stationBusT.Value(), IsInRange );
}

void VCUmainPowerMonitor::UpdateExtensionBus48V( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    Voltage voltage = success ? reading : Voltage::Error;
    _extensionBus48V.Update( voltage );
    _extensionBus48VDiagnostic.Update( _extensionBus48V.Value(), IsInRange );
}

void VCUmainPowerMonitor::UpdateExtensionBus48VC( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in uV, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from uV ADC reading to VoltageBipolarLong!" );
    VoltageBipolarLong volts = VoltageBipolarLong{ reading };
    CurrentBipolar current = success ? Utilities::VoltageTo<CurrentBipolar>( volts,
                                                                             ResistanceSuperLow{ VCUmainPopulation::MONEXT48VRShunt } )
                                     : CurrentBipolar::Error;
    _extensionBus48VC.Update( current );
    _extensionBus48VCDiagnostic.Update( _extensionBus48VC.Value(), IsInRange );
}

void VCUmainPowerMonitor::UpdateExtensionBusT( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    TemperatureBipolarShortish temp = success ? Utilities::InterpretADCReadingAsTemperature( reading )
                                    : TemperatureBipolarShortish::Error;
    _extensionBusT.Update( temp );
    _extensionBusTDiagnostic.Update( _extensionBusT.Value(), IsInRange );
}
