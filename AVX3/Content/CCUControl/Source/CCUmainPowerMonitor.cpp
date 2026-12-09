/// CCUmain device specific power monitoring.
///

// Includes
#include "CCUmainPowerMonitor.h"
#include "CCUControl.h"
#include "CCUControlParameters.h"
#include "CCUSensorMap.h"

#include "Generated/HWMap.h"
#include "MuxManager.h"
#include "Utilities.h"

#include "AVX3Calibration/CCUmainCalibration.h"
#include "AVX3Population/CCUmainPopulation.h"

#include "HJTypes/Types.h"
#include "AVX3Protocol/Protocol.h"

#include "HamRTime/Patterns/Functor.h"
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
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::RTE::Diagnostics;


// Local Data
ErrorNo CCUmainPowerMonitor::Status = ErrorNotInitialised;

VoltageReading CCUmainPowerMonitor::_pwrInAV( PowerMonitor::MaxPermittedReadErrors, _PwrIn24VLowLimit, _PwrIn24VHighLimit,
                                            PowerMonitor::VoltageFaultHysteresis );
VoltageReading CCUmainPowerMonitor::_pwrInBV( PowerMonitor::MaxPermittedReadErrors, _PwrIn24VLowLimit, _PwrIn24VHighLimit,
                                            PowerMonitor::VoltageFaultHysteresis );
VoltageReading CCUmainPowerMonitor::_stationA48V( PowerMonitor::MaxPermittedReadErrors, _Station48VLowLimit, _Station48VHighLimit,
                                            PowerMonitor::VoltageFaultHysteresis );
VoltageReading CCUmainPowerMonitor::_stationB48V( PowerMonitor::MaxPermittedReadErrors, _Station48VLowLimit, _Station48VHighLimit,
                                            PowerMonitor::VoltageFaultHysteresis );
VoltageReading CCUmainPowerMonitor::_24V( PowerMonitor::MaxPermittedReadErrors, _24VLowLimit, _24VHighLimit,
                                            PowerMonitor::VoltageFaultHysteresis  );
VoltageReading CCUmainPowerMonitor::_5V( PowerMonitor::MaxPermittedReadErrors, _5VLowLimit, _5VHighLimit,
                                            PowerMonitor::VoltageFaultHysteresis  );
VoltageReading CCUmainPowerMonitor::_3V3( PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3HighLimit,
                                            PowerMonitor::VoltageFaultHysteresis  );

// These sensor powers are configurable via parameters
VoltageReading CCUmainPowerMonitor::_sensorPowerA( PowerMonitor::MaxPermittedReadErrors);
VoltageReading CCUmainPowerMonitor::_sensorPowerB( PowerMonitor::MaxPermittedReadErrors );
VoltageReading CCUmainPowerMonitor::_sensorPowerC( PowerMonitor::MaxPermittedReadErrors );
VoltageReading CCUmainPowerMonitor::_sensorPowerD( PowerMonitor::MaxPermittedReadErrors );
VoltageReading CCUmainPowerMonitor::_positionPower( PowerMonitor::MaxPermittedReadErrors );

VoltageReading CCUmainPowerMonitor::_steering9VPower( PowerMonitor::MaxPermittedReadErrors, _PowerSolenoid9VLowLimit, _PowerSolenoid9VHighLimit,
                                                      PowerMonitor::VoltageFaultHysteresis );
VoltageReading CCUmainPowerMonitor::_reverse9VPower( PowerMonitor::MaxPermittedReadErrors, _PowerSolenoid9VLowLimit, _PowerSolenoid9VHighLimit,
                                                     PowerMonitor::VoltageFaultHysteresis );

VoltageReading CCUmainPowerMonitor::_gbPower3V8InputDrive( PowerMonitor::MaxPermittedReadErrors, _GBPower3V8InputDriveLowLimit, _GBPower3V8InputDriveHighLimit,
                                                           PowerMonitor::VoltageFaultHysteresis );
VoltageReading CCUmainPowerMonitor::_gbPower3V8InputNeutral( PowerMonitor::MaxPermittedReadErrors, _GBPower3V8InputNeutralLowLimit, _GBPower3V8InputNeutralHighLimit,
                                                             PowerMonitor::VoltageFaultHysteresis );
VoltageReading CCUmainPowerMonitor::_gbPower3V8InputBackflush( PowerMonitor::MaxPermittedReadErrors, _GBPower3V8InputBackflushLowLimit, _GBPower3V8InputBackflushHighLimit,
                                                               PowerMonitor::VoltageFaultHysteresis );


VoltageReading CCUmainPowerMonitor::_pwrPrimaryThrottleRef( PowerMonitor::MaxPermittedReadErrors, _ThrottleRefLowLimit, _ThrottleRefHighLimit,
                                                                PowerMonitor::VoltageFaultHysteresis );
VoltageReading CCUmainPowerMonitor::_pwrSecondaryThrottleRef( PowerMonitor::MaxPermittedReadErrors, _ThrottleRefLowLimit, _ThrottleRefHighLimit,
                                                                  PowerMonitor::VoltageFaultHysteresis );

VoltageReading CCUmainPowerMonitor::_13V2( PowerMonitor::MaxPermittedReadErrors, _13V2LowLimit, _13V2HighLimit,
                                           PowerMonitor::VoltageFaultHysteresis );
VoltageReading CCUmainPowerMonitor::_5VJ( PowerMonitor::MaxPermittedReadErrors, _5VJLowLimit, _5VJHighLimit,
                                           PowerMonitor::VoltageFaultHysteresis );
VoltageReading CCUmainPowerMonitor::_3V3EG( PowerMonitor::MaxPermittedReadErrors, _3V3EGLowLimit, _3V3EGHighLimit,
                                            PowerMonitor::VoltageFaultHysteresis );
VoltageReading CCUmainPowerMonitor::_3V3J( PowerMonitor::MaxPermittedReadErrors, _3V3JLowLimit, _3V3JHighLimit,
                                            PowerMonitor::VoltageFaultHysteresis );

LevelDiagnostic CCUmainPowerMonitor::_pwrInAVDiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_pwrInBVDiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_stationA48VDiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_stationB48VDiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_24VDiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_13V2Diagnostic;
LevelDiagnostic CCUmainPowerMonitor::_5VDiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_5VJDiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_3V3Diagnostic;
LevelDiagnostic CCUmainPowerMonitor::_3V3EGDiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_3V3JDiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_sensorPowerADiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_sensorPowerBDiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_sensorPowerCDiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_sensorPowerDDiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_positionPowerDiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_powerSteering9VDiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_powerReverse9VDiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_gbPower3V8InputDriveDiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_gbPower3V8InputNeutralDiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_gbPower3V8InputBackflushDiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_pwrPrimaryThrottleRefDiagnostic;
LevelDiagnostic CCUmainPowerMonitor::_pwrSecondaryThrottleRefDiagnostic;

const CCUmainPowerMonitor::ReadFunction CCUmainPowerMonitor::_Reads[] =
{
    ReadFunction( [] { return ReadPwrInAV(); } ),
    ReadFunction( [] { return ReadPwrInBV(); } ),
    Read24V,
    ReadStationA48V,
    ReadStationB48V,
    Read13V2,
    Read5V,
    Read5VJ,
    Read3V3,
    Read3V3EG,
    Read3V3J,
    ReadSensorPowerA,
    ReadSensorPowerB,
    ReadSensorPowerC,
    ReadSensorPowerD,
    ReadPositionPower,
    ReadSteering9VPower,
    ReadReverse9VPower,
    ReadGBPower3V8InputDrive,
    ReadGBPower3V8InputNeutral,
    ReadGBPower3V8InputBackflush,
    ReadPowerPrimaryThrottleRef,
    ReadPowerSecondaryThrottleRef
};
const uint_fast8_t CCUmainPowerMonitor::_ReadsCount = NUM_ELEMS(_Reads);
uint8_t CCUmainPowerMonitor::_counter = 0;

PowerMonitor::ADCResult CCUmainPowerMonitor::_positionPowerRawADC = { false, VoltageBipolarLong::Error };


// Local Functions

// Class Implementation

void CCUmainPowerMonitor::Init()
{
    PowerMonitor::Init( HWMap::ADCChannel::ADC1_VTS );

    Status = ( IsValid( CCUmainCalibration::InternalADCVREF ) &&
               IsValid( CCUmainPopulation::MON24VRHigh ) &&
               IsValid( CCUmainPopulation::MON24VRLow ) &&
               IsValid( CCUmainPopulation::MON5VRHigh ) &&
               IsValid( CCUmainPopulation::MON5VRLow ) &&
               IsValid( CCUmainPopulation::MON13V2JRHigh ) &&
               IsValid( CCUmainPopulation::MON13V2JRLow ) &&
               IsValid( CCUmainPopulation::MON5VJRHigh ) &&
               IsValid( CCUmainPopulation::MON5VJRLow ) &&
               IsValid( CCUmainPopulation::MON3V3EGRHigh ) &&
               IsValid( CCUmainPopulation::MON3V3EGRLow ) &&
               IsValid( CCUmainPopulation::MON3V3JRHigh ) &&
               IsValid( CCUmainPopulation::MON3V3JRLow ) &&
               IsValid( CCUmainPopulation::SNSPWRMONRHigh ) &&
               IsValid( CCUmainPopulation::SNSPWRMONRLow )&&
               IsValid( CCUmainPopulation::MONPOSPWRRHigh ) &&
               IsValid( CCUmainPopulation::MONPOSPWRRLow ) &&
               IsValid( CCUmainPopulation::GBDRIVE3V8GIRHigh ) &&
               IsValid( CCUmainPopulation::GBDRIVE3V8GIRLow )&&
               IsValid( CCUmainPopulation::GBNEUTRAL3V8GIRHigh ) &&
               IsValid( CCUmainPopulation::GBNEUTRAL3V8GIRLow )&&
               IsValid( CCUmainPopulation::GBBACKFLUSH3V8GIRHigh ) &&
               IsValid( CCUmainPopulation::GBBACKFLUSH3V8GIRLow ) &&
               IsValid( CCUmainPopulation::MON9VSTRRHigh ) &&
               IsValid( CCUmainPopulation::MON9VSTRRLow ) &&
               IsValid( CCUmainPopulation::MON9VREVRHigh ) &&
               IsValid( CCUmainPopulation::MON9VREVRLow ) ) ? ErrorOK : ErrorInvalid;
    _DEBUG_ASSERT_( Status == ErrorOK );

    // The monitoring variables are set to 'NotFitted' by default, which WON'T cause the fault monitor to fault (the idea being to prevent
    // faulting before we have polled or when we don't have the Mux).
    //
    // If the population values are bad, set the monitoring variables to error so that the fault monitor WILL fault on them - we can't read
    // them, and we're never going to be able to.
    //
    // PENDING - Could make some improvements here by checking the population values for every voltage separately, and only setting the ones
    // we can't read to error, then in Poll read as much we can so that one bad value doesn't prevent us doing *any* monitoring.
    // This would increase code complexity and memory usage so has been deferred for now.
    if ( Status != ErrorOK )
    {
        _pwrInAV.SetError();
        _pwrInBV.SetError();
        _stationA48V.SetError();
        _stationB48V.SetError();
        _24V.SetError();
        _13V2.SetError();
        _5V.SetError();
        _5VJ.SetError();
        _3V3.SetError();
        _3V3EG.SetError();
        _3V3J.SetError();
        _sensorPowerA.SetError();
        _sensorPowerB.SetError();
        _sensorPowerC.SetError();
        _sensorPowerD.SetError();
        _positionPower.SetError();
        _steering9VPower.SetError();
        _reverse9VPower.SetError();
        _gbPower3V8InputDrive.SetError();
        _gbPower3V8InputNeutral.SetError();
        _gbPower3V8InputBackflush.SetError();
        _pwrPrimaryThrottleRef.SetError();
        _pwrSecondaryThrottleRef.SetError();
    }
}

void CCUmainPowerMonitor::HandleNewParametersLoaded()
{
    if ( !CCUControl::NodeRecordExists() )
    {
        return;
    }

    // Set fault limits from power setting parameters
    VoltageReading* sensorPowers[] = { &_sensorPowerA, &_sensorPowerB, &_sensorPowerC, &_sensorPowerD };
    constexpr AVX3Types::JetSensorInput sensorInputs[] = { AVX3Types::JetSensorInput::FILT_A,
                                                           AVX3Types::JetSensorInput::FILT_B,
                                                           AVX3Types::JetSensorInput::FILT_C,
                                                           AVX3Types::JetSensorInput::FILT_D };

     // Figure out the power setting for jet sensor input
    auto powerIs12VLambda = [] ( AVX3Types::JetSensorInput input ) -> bool
    {
        if ( JetControlParameters::HydraulicOilTemperatureInput() == input )
        {
            return CCUControlParameters::HydraulicOilTemperaturePowerIs12V();
        }
        else if ( JetControlParameters::HydraulicOilLevelInput() == input )
        {
            return CCUControlParameters::HydraulicOilLevelPowerIs12V();
        }
        else if ( JetControlParameters::HydraulicOilPressureInput() == input )
        {
            return CCUControlParameters::HydraulicOilPressurePowerIs12V();
        }
        else if ( JetControlParameters::BearingOilTemperatureInput() == input )
        {
            return CCUControlParameters::BearingOilTemperaturePowerIs12V();
        }
        else if ( JetControlParameters::BearingOilLevelInput() == input )
        {
            return CCUControlParameters::BearingOilLevelPowerIs12V();
        }
        else if ( JetControlParameters::BearingOilPressureInput() == input )
        {
            return CCUControlParameters::BearingOilPressurePowerIs12V();
        }
        else
        {
            return false;
        }
    };

    for ( uint_fast8_t i = 0; i < NUM_ELEMS( sensorInputs ); i++ )
    {
        bool powerIs12V = powerIs12VLambda( sensorInputs[i] );
        sensorPowers[i]->SetLimits( powerIs12V ? _Sensor12VLowLimit : _Sensor5VLowLimit,
                                    powerIs12V ? _Sensor12VHighLimit : _Sensor5VHighLimit,
                                    PowerMonitor::VoltageFaultHysteresis );

        Trace::WriteLineIf( _Trace, "%s: %u powerIs12V: %s", __FUNCTION__, i, powerIs12V ? "true" : "false" );
    }

    // Position sensing power
    bool positionPowerIs12V = JetControlParameters::JetPositionSensingPowerIs12V();
    _positionPower.SetLimits( positionPowerIs12V ? _Sensor12VLowLimit : _Sensor5VLowLimit,
                              positionPowerIs12V ? _Sensor12VHighLimit : _Sensor5VHighLimit,
                              PowerMonitor::VoltageFaultHysteresis );

    // RPM sensor power is selectable between 5V and 12V, but no monitoring.
}

void CCUmainPowerMonitor::Poll()
{
    if ( Status == ErrorNo::ErrorOK )
    {
        if ( _counter >= _ReadsCount )
        {
            _counter = 0;
            PowerInValuesUpdated( false );
        }
        _Reads[_counter++]();
    }
}

void CCUmainPowerMonitor::PollMainTickADCs()
{
    // This one is only read on the Main Tick as it is also read by the Jet Hydraulic Control Loop.

    if ( ( CCUmainPopulation::MONPOSPWRRHigh == ResistanceHigh::NotFitted ) ||
         ( CCUmainPopulation::MONPOSPWRRLow == ResistanceHigh::NotFitted ) )
    {
        // We're going to result in "Not Fitted" - so let's save time and NOT do the (potentially lengthy) ADC 'Read' operation.
        // Just feign success (as there is no fault) and set "Not Fitted" now...
        _positionPowerRawADC.Success = true;
        _positionPowerRawADC.Reading = VoltageBipolarLong::NotFitted;
    }
    else
    {
        _positionPowerRawADC.Success = HAL::ReadADC( HWMap::ADCMON_POS_PWR, _positionPowerRawADC.Reading );
    }
}


Discrete CCUmainPowerMonitor::PowerInAVOK( bool blockingReadIfInvalid /* = false */ )
{
    if ( blockingReadIfInvalid && !IsInRange( _pwrInAV.Value() ) )
    {
        ReadPwrInAV( true );
    }
    return _pwrInAV.IsOk();
}

Discrete CCUmainPowerMonitor::PowerInBVOK( bool blockingReadIfInvalid /* = false */ )
{
    if ( blockingReadIfInvalid && !IsInRange( _pwrInBV.Value() ) )
    {
        ReadPwrInBV( true );
    }
    return _pwrInBV.IsOk();
}

Discrete CCUmainPowerMonitor::PowerStationA48VOK()
{
    return _stationA48V.IsOk();
}

Discrete CCUmainPowerMonitor::PowerStationB48VOK()
{
    return _stationB48V.IsOk();
}

Discrete CCUmainPowerMonitor::Power24VOK()
{
    return _24V.IsOk();
}

Discrete CCUmainPowerMonitor::Power13V2OK()
{
    return _13V2.IsOk();
}

Discrete CCUmainPowerMonitor::Power5VOK()
{
    return _5V.IsOk();
}

Discrete CCUmainPowerMonitor::Power5VJOK()
{
    return _5VJ.IsOk();
}

Discrete CCUmainPowerMonitor::Power3V3OK()
{
    return _3V3.IsOk();
}

Discrete CCUmainPowerMonitor::Power3V3EGOK()
{
    return _3V3EG.IsOk();
}

Discrete CCUmainPowerMonitor::Power3V3JOK()
{
    return _3V3J.IsOk();
}

Discrete CCUmainPowerMonitor::PowerSensorAOK()
{
    return _sensorPowerA.IsOk();
}

Discrete CCUmainPowerMonitor::PowerSensorBOK()
{
    return _sensorPowerB.IsOk();
}

Discrete CCUmainPowerMonitor::PowerSensorCOK()
{
    return _sensorPowerC.IsOk();
}

Discrete CCUmainPowerMonitor::PowerSensorDOK()
{
    return _sensorPowerD.IsOk();
}

Discrete CCUmainPowerMonitor::PowerPositionOK()
{
    return _positionPower.IsOk();
}

Discrete CCUmainPowerMonitor::PowerSteering9VOK()
{
    return _steering9VPower.IsOk();
}

Discrete CCUmainPowerMonitor::PowerReverse9VOK()
{
    return _reverse9VPower.IsOk();
}

Discrete CCUmainPowerMonitor::PowerGearboxInputDrive3V8OK()
{
    return _gbPower3V8InputDrive.IsOk();
}

Discrete CCUmainPowerMonitor::PowerGearboxInputNeutral3V8OK()
{
    return _gbPower3V8InputNeutral.IsOk();
}

Discrete CCUmainPowerMonitor::PowerGearboxInputBackflush3V8OK()
{
    return _gbPower3V8InputBackflush.IsOk();
}

Discrete CCUmainPowerMonitor::PowerPrimaryThrottleRefOK()
{
    return _pwrPrimaryThrottleRef.IsOk();
}

Discrete CCUmainPowerMonitor::PowerSecondaryThrottleRefOK()
{
    return _pwrSecondaryThrottleRef.IsOk();
}

void CCUmainPowerMonitor::ReadPwrInAV( bool blocking /* = false */ )
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdatePwrInAV );
    if ( MuxManager::HaveMux() )
    {
        if ( blocking )
        {
            _pwrInAV.Update( PowerMonitor::ReadVoltage( HWMap::ADCPWR_BATTERY_A_VBUS ) );
            _pwrInAVDiagnostic.Update( _pwrInAV.Value(), IsInRange );
        }
        else
        {
            HAL::ReadADCAsync( HWMap::ADCPWR_BATTERY_A_VBUS, callback );
        }
    }
    else
    {
        _pwrInAV.Update( Voltage::NotFitted );
        _pwrInAVDiagnostic.Update( _pwrInAV.Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _pwrInAV.Value().BaseValue() );
}

void CCUmainPowerMonitor::ReadPwrInBV( bool blocking /* = false */ )
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdatePwrInBV );
    if ( MuxManager::HaveMux() )
    {
        if ( blocking )
        {
            _pwrInBV.Update( PowerMonitor::ReadVoltage( HWMap::ADCPWR_BATTERY_B_VBUS ) );
            _pwrInBVDiagnostic.Update( _pwrInBV.Value(), IsInRange );
        }
        else
        {
            HAL::ReadADCAsync( HWMap::ADCPWR_BATTERY_B_VBUS, callback );
        }
    }
    else
    {
        _pwrInBV.Update( Voltage::NotFitted );
        _pwrInBVDiagnostic.Update( _pwrInBV.Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _pwrInBV.Value().BaseValue() );
}

void CCUmainPowerMonitor::ReadStationA48V()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateStationA48V );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCPWR_STATION_A_VBUS_48V_SS, callback );
    }
    else
    {
        _stationA48V.Update( Voltage::NotFitted );
        _stationA48VDiagnostic.Update( _stationA48V.Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _stationA48V.Value().BaseValue() );
}

void CCUmainPowerMonitor::ReadStationB48V()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateStationB48V );
    if ( MuxManager::HaveMux() )
    {
        HAL::ReadADCAsync( HWMap::ADCPWR_STATION_B_VBUS_48V_SS, callback );
    }
    else
    {
        _stationB48V.Update( Voltage::NotFitted );
        _stationB48VDiagnostic.Update( _stationB48V.Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _stationB48V.Value().BaseValue() );
}


void CCUmainPowerMonitor::Read24V()
{
    _24V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_24V, (ResistanceHigh)CCUmainPopulation::MON24VRHigh,
                                                               (ResistanceHigh)CCUmainPopulation::MON24VRLow ) );
    _24VDiagnostic.Update(_24V.Value(), IsInRange);
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _24V.Value().BaseValue() );
}

void CCUmainPowerMonitor::Read13V2()
{
    _13V2.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_13V2_J, (ResistanceHigh)CCUmainPopulation::MON13V2JRHigh,
                                                                   (ResistanceHigh) CCUmainPopulation::MON13V2JRLow ) );
    _13V2Diagnostic.Update( _13V2.Value(), IsInRange );
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _13V2.Value().BaseValue() );
}

void CCUmainPowerMonitor::Read5V()
{
    _5V.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V, (ResistanceHigh)CCUmainPopulation::MON5VRHigh,
                                                             (ResistanceHigh)CCUmainPopulation::MON5VRLow ) );
    _5VDiagnostic.Update(_5V.Value(), IsInRange);
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _5V.Value().BaseValue() );
}

void CCUmainPowerMonitor::Read5VJ()
{
    _5VJ.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V_J, (ResistanceHigh)CCUmainPopulation::MON5VJRHigh,
                                                                (ResistanceHigh)CCUmainPopulation::MON5VJRLow ) );
    _5VDiagnostic.Update( _5VJ.Value(), IsInRange );
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _5VJ.Value().BaseValue() );
}

void CCUmainPowerMonitor::Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    _3V3.Update( PowerMonitor::ReadVoltage( HWMap::ADC1_VREFINT, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update(_3V3.Value(), IsInRange);
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _3V3.Value().BaseValue() );
}

void CCUmainPowerMonitor::Read3V3EG()
{
    _3V3EG.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_3V3_EG, (ResistanceHigh)CCUmainPopulation::MON3V3EGRHigh,
                                                                    (ResistanceHigh)CCUmainPopulation::MON3V3EGRLow ) );
    _3V3EGDiagnostic.Update( _3V3EG.Value(), IsInRange );
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _3V3EG.Value().BaseValue() );
}

void CCUmainPowerMonitor::Read3V3J()
{
    _3V3J.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_3V3_J, (ResistanceHigh)CCUmainPopulation::MON3V3JRHigh,
                                                                  (ResistanceHigh) CCUmainPopulation::MON3V3JRLow ) );
    _3V3JDiagnostic.Update( _3V3J.Value(), IsInRange );
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _3V3J.Value().BaseValue() );
}

void CCUmainPowerMonitor::ReadSensorPowerA()
{
    _sensorPowerA.Update( PowerMonitor::ReadVoltage( HWMap::ADCSNS_PWR_MON_A, (ResistanceHigh)CCUmainPopulation::SNSPWRMONRHigh,
                                                                              (ResistanceHigh)CCUmainPopulation::SNSPWRMONRLow ) );
    _sensorPowerADiagnostic.Update( _sensorPowerA.Value(), IsInRange );
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _sensorPowerA.Value().BaseValue() );
}

void CCUmainPowerMonitor::ReadSensorPowerB()
{
    _sensorPowerB.Update( PowerMonitor::ReadVoltage( HWMap::ADCSNS_PWR_MON_B, (ResistanceHigh)CCUmainPopulation::SNSPWRMONRHigh,
                                                                              (ResistanceHigh)CCUmainPopulation::SNSPWRMONRLow ) );
    _sensorPowerBDiagnostic.Update( _sensorPowerB.Value(), IsInRange );
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _sensorPowerB.Value().BaseValue() );
}

void CCUmainPowerMonitor::ReadSensorPowerC()
{
    _sensorPowerC.Update( PowerMonitor::ReadVoltage( HWMap::ADCSNS_PWR_MON_C, (ResistanceHigh)CCUmainPopulation::SNSPWRMONRHigh,
                                                                              (ResistanceHigh)CCUmainPopulation::SNSPWRMONRLow ) );
    _sensorPowerCDiagnostic.Update( _sensorPowerC.Value(), IsInRange );
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _sensorPowerC.Value().BaseValue() );
}

void CCUmainPowerMonitor::ReadSensorPowerD()
{
    _sensorPowerD.Update( PowerMonitor::ReadVoltage( HWMap::ADCSNS_PWR_MON_D, (ResistanceHigh)CCUmainPopulation::SNSPWRMONRHigh,
                                                                              (ResistanceHigh)CCUmainPopulation::SNSPWRMONRLow ) );
    _sensorPowerDDiagnostic.Update( _sensorPowerD.Value(), IsInRange );
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _sensorPowerD.Value().BaseValue() );
}

void CCUmainPowerMonitor::ReadPositionPower()
{
    // This one is only read on the Main Tick as it is also read by the Jet Hydraulic Control Loop.
    _positionPower.Update( _positionPowerRawADC.Success ? Utilities::ScaleToVoltage( _positionPowerRawADC.Reading,
                                                                                    (ResistanceHigh)CCUmainPopulation::MONPOSPWRRHigh,
                                                                                    (ResistanceHigh)CCUmainPopulation::MONPOSPWRRLow )
                                                        : Voltage::Error );
    _positionPowerDiagnostic.Update( _positionPower.Value(), IsInRange );
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _positionPower.Value().BaseValue() );
}

void CCUmainPowerMonitor::ReadSteering9VPower()
{
    _steering9VPower.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_9V_STR, (ResistanceHigh)CCUmainPopulation::MON9VSTRRHigh,
                                                                              (ResistanceHigh)CCUmainPopulation::MON9VSTRRLow ) );
    _powerSteering9VDiagnostic.Update( _steering9VPower.Value(), IsInRange );
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _steering9VPower.Value().BaseValue() );
}

void CCUmainPowerMonitor::ReadReverse9VPower()
{
    _reverse9VPower.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_9V_REV, (ResistanceHigh)CCUmainPopulation::MON9VREVRHigh,
                                                                             (ResistanceHigh)CCUmainPopulation::MON9VREVRLow) );
    _powerReverse9VDiagnostic.Update( _reverse9VPower.Value(), IsInRange );
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _reverse9VPower.Value().BaseValue() );
}

void CCUmainPowerMonitor::ReadGBPower3V8InputDrive()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateGBPower3V8InputDrive );
    if ( MuxManager::HaveMux() && ( CCUmainPopulation::GBDRIVE3V8GIRHigh != ResistanceHigh::NotFitted ) &&
                                  ( CCUmainPopulation::GBDRIVE3V8GIRLow != ResistanceHigh::NotFitted ) )
    {
        HAL::ReadADCAsync( HWMap::ADCEG_DRIVE_VBUS_3V8_GI, callback );
    }
    else
    {
        _gbPower3V8InputDrive.Update( Voltage::NotFitted );
        _gbPower3V8InputDriveDiagnostic.Update( _gbPower3V8InputDrive.Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _gbPower3V8InputDrive.Value().BaseValue() );
}

void CCUmainPowerMonitor::ReadGBPower3V8InputNeutral()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateGBPower3V8InputNeutral );
    if ( MuxManager::HaveMux() && ( CCUmainPopulation::GBNEUTRAL3V8GIRHigh != ResistanceHigh::NotFitted ) &&
                                  ( CCUmainPopulation::GBNEUTRAL3V8GIRLow != ResistanceHigh::NotFitted ) )
    {
        HAL::ReadADCAsync( HWMap::ADCEG_NEUTRAL_VBUS_3V8_GI, callback );
    }
    else
    {
        _gbPower3V8InputNeutral.Update( Voltage::NotFitted );
        _gbPower3V8InputNeutralDiagnostic.Update( _gbPower3V8InputNeutral.Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _gbPower3V8InputNeutral.Value().BaseValue() );
}

void CCUmainPowerMonitor::ReadGBPower3V8InputBackflush()
{
    static Function<void, bool, int32_t> callback = Function<void, bool, int32_t>( &UpdateGBPower3V8InputBackflush );
    if ( MuxManager::HaveMux() && ( CCUmainPopulation::GBBACKFLUSH3V8GIRHigh != ResistanceHigh::NotFitted )
                               && ( CCUmainPopulation::GBBACKFLUSH3V8GIRLow != ResistanceHigh::NotFitted ) )
    {
        HAL::ReadADCAsync( HWMap::ADCEG_BACKFLUSH_VBUS_3V8_GI, callback );
    }
    else
    {
        _gbPower3V8InputBackflush.Update( Voltage::NotFitted );
        _gbPower3V8InputBackflushDiagnostic.Update( _gbPower3V8InputBackflush.Value(), IsInRange );
    }
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _gbPower3V8InputBackflush.Value().BaseValue() );
}

void CCUmainPowerMonitor::ReadPowerPrimaryThrottleRef()
{
    if ( MuxManager::HaveMux() )
    {
        _pwrPrimaryThrottleRef.Update( PowerMonitor::ReadVoltage( HWMap::ADCT_P_MON_REF ) );
    }
    else
    {
        _pwrPrimaryThrottleRef.Update( Voltage::NotFitted );
    }
    _pwrPrimaryThrottleRefDiagnostic.Update( _pwrPrimaryThrottleRef.Value(), IsInRange );
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _pwrPrimaryThrottleRef.Value().BaseValue() );
}

void CCUmainPowerMonitor::ReadPowerSecondaryThrottleRef()
{
    if ( MuxManager::HaveMux() )
    {
        _pwrSecondaryThrottleRef.Update( PowerMonitor::ReadVoltage( HWMap::ADCT_S_MON_REF ) );
    }
    else
    {
        _pwrSecondaryThrottleRef.Update( Voltage::NotFitted );
    }
    _pwrSecondaryThrottleRefDiagnostic.Update( _pwrSecondaryThrottleRef.Value(), IsInRange );
    Trace::WriteLineIf( _Trace, "%s: %u", __FUNCTION__, _pwrSecondaryThrottleRef.Value().BaseValue() );
}

void CCUmainPowerMonitor::UpdatePwrInAV( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    Voltage voltage = success ? reading : Voltage::Error;
    _pwrInAV.Update( voltage );
    _pwrInAVDiagnostic.Update( _pwrInAV.Value(), IsInRange );
}

void CCUmainPowerMonitor::UpdatePwrInBV( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    Voltage voltage = success ? reading : Voltage::Error;
    _pwrInBV.Update( voltage );
    _pwrInBVDiagnostic.Update( _pwrInBV.Value(), IsInRange );
}

void CCUmainPowerMonitor::UpdateStationA48V( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    Voltage voltage = success ? reading : Voltage::Error;
    _stationA48V.Update( voltage );
    _stationA48VDiagnostic.Update( _stationA48V.Value(), IsInRange );
}

void CCUmainPowerMonitor::UpdateStationB48V( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    Voltage voltage = success ? reading : Voltage::Error;
    _stationB48V.Update( voltage );
    _stationB48VDiagnostic.Update( _stationB48V.Value(), IsInRange );
}

Voltage CCUmainPowerMonitor::PowerInAV( bool readIfInvalid /* = false */, bool readNow /* = false */ )
{
    if ( ( readNow ) || ( readIfInvalid && !IsInRange( _pwrInAV.Value() ) ) )
    {
        ReadPwrInAV( readNow );
    }
    return _pwrInAV.Value();
}

Voltage CCUmainPowerMonitor::PowerInBV( bool readIfInvalid /* = false */, bool readNow /* = false */ )
{
    if ( ( readNow ) || ( readIfInvalid && !IsInRange( _pwrInBV.Value() ) ) )
    {
        ReadPwrInBV( readNow );
    }
    return _pwrInBV.Value();
}

void CCUmainPowerMonitor::UpdateGBPower3V8InputDrive( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in *mV*, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from mV ADC reading to VoltageBipolarLong!" );
    Voltage voltage = success ? PowerMonitor::CalculateVoltage( VoltageBipolarLong{ reading * 1000L },
                                                                (ResistanceHigh) CCUmainPopulation::GBDRIVE3V8GIRHigh,
                                                                (ResistanceHigh) CCUmainPopulation::GBDRIVE3V8GIRLow,
                                                                // PENDING:(WLF:) To Be Removed!!! See HLDM:#337...
                                                                // For now, hard-coded to 200KOhm
                                                                (ResistanceHigh) 20000 )
                              : Voltage::Error;
    _gbPower3V8InputDrive.Update( voltage );
    _gbPower3V8InputDriveDiagnostic.Update( _gbPower3V8InputDrive.Value(), IsInRange );
}

void CCUmainPowerMonitor::UpdateGBPower3V8InputNeutral( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in *mV*, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from mV ADC reading to VoltageBipolarLong!" );
    Voltage voltage = success ? PowerMonitor::CalculateVoltage( VoltageBipolarLong{ reading * 1000L },
                                                                (ResistanceHigh) CCUmainPopulation::GBNEUTRAL3V8GIRHigh,
                                                                (ResistanceHigh) CCUmainPopulation::GBNEUTRAL3V8GIRLow,
                                                                // PENDING:(WLF:) To Be Removed!!! See HLDM:#337...
                                                                // For now, hard-coded to 200KOhm
                                                                (ResistanceHigh) 20000 )
                              : Voltage::Error;
    _gbPower3V8InputNeutral.Update( voltage );
    _gbPower3V8InputNeutralDiagnostic.Update( _gbPower3V8InputNeutral.Value(), IsInRange );
}

void CCUmainPowerMonitor::UpdateGBPower3V8InputBackflush( bool success, int32_t reading )
{
    // WARNING: This is called from an ISR
    // WE know the reading is directly in *mV*, but we shouldn't have to - the ISL28023 should know for us.
    // See Ticket #6686
    static_assert( VoltageBipolarLong::Scale == 1'000'000, "ERROR: Cannot translate directly from mV ADC reading to VoltageBipolarLong!" );
    Voltage voltage = success ? PowerMonitor::CalculateVoltage( VoltageBipolarLong{ reading * 1000L },
                                                                (ResistanceHigh) CCUmainPopulation::GBBACKFLUSH3V8GIRHigh,
                                                                (ResistanceHigh) CCUmainPopulation::GBBACKFLUSH3V8GIRLow,
                                                                // PENDING:(WLF:) To Be Removed!!! See HLDM:#337...
                                                                // For now, hard-coded to 200KOhm
                                                                (ResistanceHigh) 20000 )
                              : Voltage::Error;
    _gbPower3V8InputBackflush.Update( voltage );
    _gbPower3V8InputBackflushDiagnostic.Update( _gbPower3V8InputBackflush.Value(), IsInRange );
}