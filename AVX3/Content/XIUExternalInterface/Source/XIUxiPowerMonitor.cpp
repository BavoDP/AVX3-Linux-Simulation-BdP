/// XIUxi device specific power monitoring.
///
/// @file XIUxiPowerMonitor.cpp
/// @date 03/10/2016
///

// Includes
#include "XIUxiPowerMonitor.h"
#include "Generated/HWMap.h"

#include "AVX3Calibration/XIUxiCalibration.h"
#include "AVX3Population/XIUxiPopulation.h"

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

ErrorNo XIUxiPowerMonitor::Status = ErrorNotInitialised;

// Limits for detecting low and high voltage faults
const Voltage XIUxiPowerMonitor::_5VXLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage XIUxiPowerMonitor::_5VXHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage XIUxiPowerMonitor::_5VABLowLimit = Convert::FloatTo<Voltage>( 4.6f );
const Voltage XIUxiPowerMonitor::_5VABHighLimit = Convert::FloatTo<Voltage>( 5.5f );
const Voltage XIUxiPowerMonitor::_3V3LowLimit = Convert::FloatTo<Voltage>( 3.0f );
const Voltage XIUxiPowerMonitor::_3V3HighLimit = Convert::FloatTo<Voltage>( 3.6f );
const Voltage XIUxiPowerMonitor::_5VIlluminationReferenceLowLimit = Convert::FloatTo<Voltage>( 4.725f );
const Voltage XIUxiPowerMonitor::_5VIlluminationReferenceHighLimit = Convert::FloatTo<Voltage>( 5.225f );

VoltageReading XIUxiPowerMonitor::_5VX( PowerMonitor::MaxPermittedReadErrors, _5VXLowLimit, _5VXHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading XIUxiPowerMonitor::_5VA( PowerMonitor::MaxPermittedReadErrors, _5VABLowLimit, _5VABHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading XIUxiPowerMonitor::_5VB( PowerMonitor::MaxPermittedReadErrors, _5VABLowLimit, _5VABHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading XIUxiPowerMonitor::_3V3( PowerMonitor::MaxPermittedReadErrors, _3V3LowLimit, _3V3HighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading XIUxiPowerMonitor::_5VIlluminationReference( PowerMonitor::MaxPermittedReadErrors, _5VIlluminationReferenceLowLimit, _5VIlluminationReferenceHighLimit, PowerMonitor::VoltageFaultHysteresis);
VoltageReading XIUxiPowerMonitor::_5VIlluminationInput( PowerMonitor::MaxPermittedReadErrors );

LevelDiagnostic XIUxiPowerMonitor::_5VXDiagnostic;
LevelDiagnostic XIUxiPowerMonitor::_5VADiagnostic;
LevelDiagnostic XIUxiPowerMonitor::_5VBDiagnostic;
LevelDiagnostic XIUxiPowerMonitor::_3V3Diagnostic;
LevelDiagnostic XIUxiPowerMonitor::_5VIlluminationReferenceDiagnostic;
LevelDiagnostic XIUxiPowerMonitor::_5VIlluminationInputDiagnostic;

void XIUxiPowerMonitor::Init()
{
    PowerMonitor::Init( HWMap::ADCChannel::ADC1_VTS );

    Status = (IsValid( (Voltage)XIUxiCalibration::InternalADCVREF ) &&
        IsValid( (ResistanceHigh)XIUxiPopulation::MON5VABRHigh ) &&
        IsValid( (ResistanceHigh)XIUxiPopulation::MON5VABRLow ) &&
        IsValid( (ResistanceHigh)XIUxiPopulation::MON5VXRHigh ) &&
        IsValid( (ResistanceHigh)XIUxiPopulation::MON5VXRLow )) ? ErrorOK : ErrorInvalid;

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
        _5VA.Update( Voltage::Error );
        _5VB.Update( Voltage::Error );
        _5VX.Update( Voltage::Error );
        _3V3.Update( Voltage::Error );
        _5VIlluminationReference.Update( Voltage::Error );
        _5VIlluminationInput.Update( Voltage::Error );
    }
}

void XIUxiPowerMonitor::Poll()
{
    if (Status == ErrorNo::ErrorOK)
    {
        Read5VX();
        Read5VA();
        Read5VB();
        Read3V3();
        Read5VIlluminationReference();
        Read5VIlluminationInput();
    }
}

Discrete XIUxiPowerMonitor::Power5VXOK()
{
    return _5VX.IsOk();
}

Discrete XIUxiPowerMonitor::Power5VAOK()
{
    return _5VA.IsOk();
}

Discrete XIUxiPowerMonitor::Power5VBOK()
{
    return _5VB.IsOk();
}

Discrete XIUxiPowerMonitor::Power3V3OK()
{
    return _3V3.IsOk();
}

Discrete XIUxiPowerMonitor::Power5VIlluminationReferenceOK()
{
    return _5VIlluminationReference.IsOk();
}

Discrete XIUxiPowerMonitor::Power5VIlluminationInputOK()
{
    if (_5VIlluminationInput.IsOk() != Discrete::On)
    {
        return _5VIlluminationInput.IsOk();
    }
    else
    {
        // Illumination input must be less than the illumination reference.
        return (_5VIlluminationInput.Value() <= _5VIlluminationReference.Value()) ? Discrete::On : Discrete::Off;
    }
}

void XIUxiPowerMonitor::Read5VX()
{
    _5VX.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V_X_X, (ResistanceHigh)XIUxiPopulation::MON5VXRHigh,
                                                                  (ResistanceHigh)XIUxiPopulation::MON5VXRLow ) );
    _5VXDiagnostic.Update(_5VX.Value(), IsValid);
}

void XIUxiPowerMonitor::Read5VA()
{
    _5VA.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V_A_X, (ResistanceHigh)XIUxiPopulation::MON5VABRHigh,
                                                                  (ResistanceHigh)XIUxiPopulation::MON5VABRLow ) );
    _5VADiagnostic.Update(_5VA.Value(), IsValid);
}

void XIUxiPowerMonitor::Read5VB()
{
    _5VB.Update( PowerMonitor::ReadVoltage( HWMap::ADCMON_5V_B_X, (ResistanceHigh)XIUxiPopulation::MON5VABRHigh,
                                                                  (ResistanceHigh)XIUxiPopulation::MON5VABRLow ) );
    _5VBDiagnostic.Update(_5VB.Value(), IsValid);
}

void XIUxiPowerMonitor::Read3V3()
{
    // Our VREFINT Channel pretends to be VDDA / 2
    _3V3.Update( PowerMonitor::ReadVoltage( HWMap::ADC1_VREFINT, ResistanceHigh{ 10 }, ResistanceHigh{ 10 } ) );
    _3V3Diagnostic.Update(_3V3.Value(), IsValid);
}

void XIUxiPowerMonitor::Read5VIlluminationReference()
{
    _5VIlluminationReference.Update( PowerMonitor::ReadVoltage( HWMap::ADCILLUM_VBUS_5V_I ) );
    _5VIlluminationReferenceDiagnostic.Update(_5VIlluminationReference.Value(), IsInRange);
}

void XIUxiPowerMonitor::Read5VIlluminationInput()
{
    _5VIlluminationInput.Update( PowerMonitor::ReadVoltage( HWMap::ADCILLUM_VBUS_ILLUMINATION_AIN, (ResistanceHigh)XIUxiPopulation::ILLUMINATIONAINRHigh,
                                                                                                   (ResistanceHigh)XIUxiPopulation::ILLUMINATIONAINRLow,
                                                                                                   (ResistanceHigh)XIUxiPopulation::ILLUMINATIONAINRInput ) );
    _5VIlluminationInputDiagnostic.Update(_5VIlluminationInput.Value(), IsInRange);
}
