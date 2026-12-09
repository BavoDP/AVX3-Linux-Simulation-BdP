/// Monitors the Shaft Speed Sensor on a Jet.
///

// Includes
#include "JetShaftSpeedMonitor.h"

#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Diagnostics/Trace.h"


using namespace HamJet::RTE;
using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Diagnostics;


// Defines & Macros

namespace AVX3
{
// Types

// Local data
ErrorNo JetShaftSpeedMonitor::_status = ErrorNo::ErrorNotInitialised;
bool JetShaftSpeedMonitor::_isFitted = false;

PulseSequenceBasedRPMSensor JetShaftSpeedMonitor::_rpmSensor;
HWMap::OutputPin JetShaftSpeedMonitor::_sensor12VPowerSelect;
LevelDiagnostic JetShaftSpeedMonitor::_rpmDiagnostic;


// Constant data

// Local Functions

// Class Implementation

void JetShaftSpeedMonitor::Init( HWMap::CaptureChannel inputChannel, HWMap::OutputPin sensor12VPowerSelect )
{
    _rpmSensor.Assign( inputChannel );
    _sensor12VPowerSelect = sensor12VPowerSelect;
    _rpmDiagnostic.Update( (RPM)RPM::OutOfRange, IsInRange );
}

void JetShaftSpeedMonitor::Configure( bool isFitted, uint_fast8_t featureCount, bool select12VPower/*=false*/ )
{
    // Setup the Jet Shaft Speed sensing
    _isFitted = isFitted;
    if ( isFitted )
    {
        _rpmSensor.Configure( featureCount );
        _status = ErrorOK;
    }
    else
    {
        // Deliberately invalidate the RPM Sensor
        _rpmSensor.Configure( 0 );
    }

    if ( _sensor12VPowerSelect != HWMap::ChannelNone )
    {
        HAL::WritePin( _sensor12VPowerSelect, select12VPower, true );
    }
}

bool JetShaftSpeedMonitor::ParametersAreSupported( bool isFitted, HJTypes::ValidatedUInt8 featureCount )
{
    bool parametersAreSupported = true;
    if ( isFitted )
    {
        parametersAreSupported &= ( featureCount.IsInRange() && ( featureCount != 0 ) );
    }
    return parametersAreSupported;
}


bool JetShaftSpeedMonitor::SensorIsOK()
{
    return ( !_isFitted || ( _rpmSensor.Value() != _rpmSensor.ErrorValue() ) );
}


// Periodic - Called on CommandTick
//
void JetShaftSpeedMonitor::Update()
{
    HJTypes::RPM value = HJTypes::RPM::NotFitted;

    if ( _isFitted )
    {
        _rpmSensor.Update();
        value = _rpmSensor.Value();
    }
    _rpmDiagnostic.Update( value, IsInRange );
}

}
// namespace AVX3
