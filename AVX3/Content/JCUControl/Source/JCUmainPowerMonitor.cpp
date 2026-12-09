/// JCUmain device specific power monitoring.
///

// Includes
#include "JCUmainPowerMonitor.h"
#include "Generated/HWMap.h"

#include "AVX3Calibration/JCUmainCalibration.h"
#include "AVX3Population/JCUmainPopulation.h"

#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "HJDataUtilities/Convert.h"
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

ErrorNo JCUmainPowerMonitor::Status = ErrorNotInitialised;

// Limits for detecting low and high voltage faults
const Voltage JCUmainPowerMonitor::_48VLowLimit = Convert::FloatTo<Voltage>( 36.0f );
const Voltage JCUmainPowerMonitor::_48VHighLimit = Convert::FloatTo<Voltage>( 53.0f );
const Voltage JCUmainPowerMonitor::_13V6LowLimit = Convert::FloatTo<Voltage>( 12.9f );
const Voltage JCUmainPowerMonitor::_13V6HighLimit = Convert::FloatTo<Voltage>( 14.3f );
const Voltage JCUmainPowerMonitor::_12VLowLimit = Convert::FloatTo<Voltage>( 11.4f );
const Voltage JCUmainPowerMonitor::_12VHighLimit = Convert::FloatTo<Voltage>( 12.6f );
const Voltage JCUmainPowerMonitor::_5VLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage JCUmainPowerMonitor::_5VHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage JCUmainPowerMonitor::_Position5VLowLimit = Convert::FloatTo<Voltage>( 4.725f );
const Voltage JCUmainPowerMonitor::_Position5VHighLimit = Convert::FloatTo<Voltage>( 5.225f );
const Voltage JCUmainPowerMonitor::_Sensor5VLowLimit = Convert::FloatTo<Voltage>( 4.725f );
const Voltage JCUmainPowerMonitor::_Sensor5VHighLimit = Convert::FloatTo<Voltage>( 5.225f );
const Voltage JCUmainPowerMonitor::_JHPU5VLowLimit = Convert::FloatTo<Voltage>( 4.725f );
const Voltage JCUmainPowerMonitor::_JHPU5VHighLimit = Convert::FloatTo<Voltage>( 5.225f );
const Voltage JCUmainPowerMonitor::_FLEX12VLowLimit = Convert::FloatTo<Voltage>( 10.65f );
const Voltage JCUmainPowerMonitor::_FLEX12VHighLimit = Convert::FloatTo<Voltage>( 12.6f );
const Voltage JCUmainPowerMonitor::_RPM12VLowLimit = Convert::FloatTo<Voltage>( 10.65f );
const Voltage JCUmainPowerMonitor::_RPM12VHighLimit = Convert::FloatTo<Voltage>( 12.6f );
const Voltage JCUmainPowerMonitor::_3V3LowLimit = Convert::FloatTo<Voltage>( 3.0f );
const Voltage JCUmainPowerMonitor::_3V3HighLimit = Convert::FloatTo<Voltage>( 3.45f );

VoltageReading JCUmainPowerMonitor::_48V( PowerMonitor::MaxPermittedReadErrors, _48VLowLimit, _48VHighLimit, PowerMonitor::VoltageFaultHysteresis  );
VoltageReading JCUmainPowerMonitor::_position5V( PowerMonitor::MaxPermittedReadErrors, _Position5VLowLimit, _Position5VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading JCUmainPowerMonitor::_5V( PowerMonitor::MaxPermittedReadErrors, _5VLowLimit, _5VHighLimit, PowerMonitor::VoltageFaultHysteresis  );
VoltageReading JCUmainPowerMonitor::_13V6( PowerMonitor::MaxPermittedReadErrors, _13V6LowLimit, _13V6HighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading JCUmainPowerMonitor::_12V( PowerMonitor::MaxPermittedReadErrors, _12VLowLimit, _12VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading JCUmainPowerMonitor::_sensor5V( PowerMonitor::MaxPermittedReadErrors, _Sensor5VLowLimit, _Sensor5VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading JCUmainPowerMonitor::_jhpu5V( PowerMonitor::MaxPermittedReadErrors, _JHPU5VLowLimit, _JHPU5VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading JCUmainPowerMonitor::_flex12V( PowerMonitor::MaxPermittedReadErrors, _FLEX12VLowLimit, _FLEX12VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading JCUmainPowerMonitor::_rpm12V( PowerMonitor::MaxPermittedReadErrors, _RPM12VLowLimit, _RPM12VHighLimit, PowerMonitor::VoltageFaultHysteresis );
VoltageReading JCUmainPowerMonitor::_3V3( PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3HighLimit, PowerMonitor::VoltageFaultHysteresis );

LevelDiagnostic JCUmainPowerMonitor::_48VDiagnostic;
LevelDiagnostic JCUmainPowerMonitor::_13V6Diagnostic;
LevelDiagnostic JCUmainPowerMonitor::_12VDiagnostic;
LevelDiagnostic JCUmainPowerMonitor::_5VDiagnostic;
LevelDiagnostic JCUmainPowerMonitor::_position5VDiagnostic;
LevelDiagnostic JCUmainPowerMonitor::_sensor5VDiagnostic;
LevelDiagnostic JCUmainPowerMonitor::_jhpu5VDiagnostic;
LevelDiagnostic JCUmainPowerMonitor::_flex12VDiagnostic;
LevelDiagnostic JCUmainPowerMonitor::_rpm12VDiagnostic;
LevelDiagnostic JCUmainPowerMonitor::_3V3Diagnostic;

void JCUmainPowerMonitor::Init()
{
    PowerMonitor::Init( HWMap::ADCChannel::ADC1_VTS );

    Status = ( IsValid( JCUmainCalibration::InternalADCVREF ) &&
               IsValid( JCUmainPopulation::MON48VRHigh ) &&
               IsValid( JCUmainPopulation::MON48VRLow ) &&
               IsValid( JCUmainPopulation::MON13V6RHigh ) &&
               IsValid( JCUmainPopulation::MON13V6RLow ) &&
               IsValid( JCUmainPopulation::MON12VRHigh ) &&
               IsValid( JCUmainPopulation::MON12VRLow ) &&
               IsValid( JCUmainPopulation::MON5VRHigh ) &&
               IsValid( JCUmainPopulation::MON5VRLow ) &&
               IsValid( JCUmainPopulation::MONPOS5VRHigh ) &&
               IsValid( JCUmainPopulation::MONPOS5VRLow ) &&
               IsValid( JCUmainPopulation::MONSNS5VRHigh ) &&
               IsValid( JCUmainPopulation::MONSNS5VRLow ) &&
               IsValid( JCUmainPopulation::MONJHPU5VRHigh ) &&
               IsValid( JCUmainPopulation::MONJHPU5VRLow ) &&
               IsValid( JCUmainPopulation::MONFLEX12VRHigh ) &&
               IsValid( JCUmainPopulation::MONFLEX12VRLow ) &&
               IsValid( JCUmainPopulation::MONRPM12VRHigh ) &&
               IsValid( JCUmainPopulation::MONRPM12VRLow )) ? ErrorOK : ErrorInvalid;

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
        _48V.Update( Voltage::Error );
        _13V6.Update( Voltage::Error );
        _12V.Update( Voltage::Error );
        _5V.Update( Voltage::Error );
        _position5V.Update( Voltage::Error );
        _sensor5V.Update( Voltage::Error );
        _jhpu5V.Update( Voltage::Error );
        _flex12V.Update( Voltage::Error );
        _rpm12V.Update( Voltage::Error );
        _3V3.Update( Voltage::Error );
    }
    else
    {
        // Do a first read of ALL of the "Critical Fault" Channels - they are all internal ADCs so this should be fine.
        // This lets us read them before we do our initial "Critical Fault" checks (as Poll() is normally called on a Command Tick).
        Poll( true );
    }
}

void JCUmainPowerMonitor::Poll( bool criticalOnly /*= false*/ )
{
    if ( Status == ErrorNo::ErrorOK )
    {
        Read5V();
        ReadPosition5V();
        Read13V6();
        if ( !criticalOnly )
        {
            Read48V();
            ReadSensor5V();
            ReadJHPU5V();
            Read12V();
            ReadFlex12V();
            ReadRPM12V();
            Read3V3();
        }
    }
}

Discrete JCUmainPowerMonitor::Power48VOK( bool blockingReadIfInvalid /* = false */ )
{
    if (blockingReadIfInvalid && !IsValid( _48V.Value() ))
    {
        Read48V();
    }

    return _48V.IsOk();
}

Discrete JCUmainPowerMonitor::Power5VOK( bool blockingReadIfInvalid /* = false */ )
{
    if (blockingReadIfInvalid && !IsValid( _5V.Value() ))
    {
        Read5V();
    }
    return _5V.IsOk();
}

Discrete JCUmainPowerMonitor::PowerPosition5VOK( bool blockingReadIfInvalid /* = false */ )
{
    if (blockingReadIfInvalid && !IsValid( _position5V.Value() ))
    {
        ReadPosition5V();
    }
    return _position5V.IsOk();
}

Discrete JCUmainPowerMonitor::PowerSensor5VOK()
{
    return _sensor5V.IsOk();
}

Discrete JCUmainPowerMonitor::PowerJHPU5VOK()
{
    return _jhpu5V.IsOk();
}

Discrete JCUmainPowerMonitor::Power13V6OK( bool blockingReadIfInvalid /* = false */ )
{
    if (blockingReadIfInvalid && !IsValid( _13V6.Value() ))
    {
        Read13V6();
    }
    return _13V6.IsOk();
}

Discrete JCUmainPowerMonitor::Power12VOK()
{
    return _12V.IsOk();
}

Discrete JCUmainPowerMonitor::PowerFlex12VOK()
{
    return _flex12V.IsOk();
}

Discrete JCUmainPowerMonitor::PowerRPM12VOK()
{
    return _rpm12V.IsOk();
}

Discrete JCUmainPowerMonitor::Power3V3OK()
{
    return _3V3.IsOk();
}

void JCUmainPowerMonitor::Read48V()
{
    _48V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_48V, (ResistanceHigh)JCUmainPopulation::MON48VRHigh,
                                                               (ResistanceHigh)JCUmainPopulation::MON48VRLow ) );
    _48VDiagnostic.Update( _48V.Value(), IsInRange );
}

void JCUmainPowerMonitor::Read13V6()
{
    _13V6.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_13V6, (ResistanceHigh)JCUmainPopulation::MON13V6RHigh,
                                                                 (ResistanceHigh)JCUmainPopulation::MON13V6RLow ) );
    _13V6Diagnostic.Update( _13V6.Value(), IsInRange );
}

void JCUmainPowerMonitor::Read12V()
{
    _12V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_12V, (ResistanceHigh)JCUmainPopulation::MON12VRHigh,
                                                               (ResistanceHigh)JCUmainPopulation::MON12VRLow ) );
    _12VDiagnostic.Update( _12V.Value(), IsInRange );
}

void JCUmainPowerMonitor::Read5V()
{
    _5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V, (ResistanceHigh)JCUmainPopulation::MON5VRHigh,
                                                             (ResistanceHigh)JCUmainPopulation::MON5VRLow ) );
    _5VDiagnostic.Update( _5V.Value(), IsInRange );
}

void JCUmainPowerMonitor::ReadPosition5V()
{
    _position5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_POS_5V, (ResistanceHigh)JCUmainPopulation::MONPOS5VRHigh,
                                                                         (ResistanceHigh)JCUmainPopulation::MONPOS5VRLow ) );
    _position5VDiagnostic.Update( _position5V.Value(), IsInRange );
}

void JCUmainPowerMonitor::ReadSensor5V()
{
    _sensor5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_SNS_5V, (ResistanceHigh)JCUmainPopulation::MONSNS5VRHigh,
                                                                       (ResistanceHigh)JCUmainPopulation::MONSNS5VRLow ) );
    _sensor5VDiagnostic.Update( _sensor5V.Value(), IsInRange );
}

void JCUmainPowerMonitor::ReadJHPU5V()
{
    _jhpu5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_JHPU_5V, (ResistanceHigh)JCUmainPopulation::MONJHPU5VRHigh,
                                                                      (ResistanceHigh)JCUmainPopulation::MONJHPU5VRLow ) );
    _jhpu5VDiagnostic.Update( _jhpu5V.Value(), IsInRange );
}

void JCUmainPowerMonitor::ReadFlex12V()
{
    _flex12V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_FLEX_12V, (ResistanceHigh)JCUmainPopulation::MONFLEX12VRHigh,
                                                                        (ResistanceHigh)JCUmainPopulation::MONFLEX12VRLow ) );
    _flex12VDiagnostic.Update( _flex12V.Value(), IsInRange );
}

void JCUmainPowerMonitor::ReadRPM12V()
{
    _rpm12V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_RPM_12V, (ResistanceHigh)JCUmainPopulation::MONRPM12VRHigh,
                                                                      (ResistanceHigh)JCUmainPopulation::MONRPM12VRLow ) );
    _rpm12VDiagnostic.Update( _rpm12V.Value(), IsInRange );
}

void JCUmainPowerMonitor::Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    _3V3.Update( PowerMonitor::ReadVoltage( HWMap::ADC1_VREFINT, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update( _3V3.Value(), IsInRange );
}
