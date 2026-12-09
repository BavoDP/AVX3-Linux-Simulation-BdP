/// Monitors the Shaft Speed Sensor on a Jet.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Diagnostics/LevelDiagnostic.h"
#include "HJHAL/HAL.h"

#include "RPMSensor.h"


// Types
namespace AVX3
{
class JetShaftSpeedMonitor
{
public:
    /// Initialise the JetShaftSpeedMonitor.
    ///
    static void Init( HamJet::Drivers::HWMap::CaptureChannel inputChannel,
                      HamJet::Drivers::HWMap::OutputPin sensorPower);

    /// Configure the JetShaftSpeedMonitor.
    ///
    static void Configure( bool isFitted, uint_fast8_t featureCount, bool select12VPower=false );

    /// Check that raw Parameters are valid and supported.
    ///
    static bool ParametersAreSupported( bool isFitted, HamJet::Types::HJTypes::ValidatedUInt8 featureCount );


    static ErrorNo Status() { return _status; }

    /// Check the status of Jet Shaft Speed Sensor.
    ///
    /// Returns False if the sensor is fitted AND has an error, True otherwise
    ///
    static bool SensorIsOK();

    /// Get the RPM Diagnostics
    ///
    static HamJet::RTE::Diagnostics::LevelDiagnostic& RPMDiagnostic()
    {
        return _rpmDiagnostic;
    }

    /// @attribute Handler(CommandTick, 100)
    ///
    static void Update();

private:
    /// Private constructor as this is a static class
    JetShaftSpeedMonitor() = delete;
    ~JetShaftSpeedMonitor() = default;

    static const bool _Trace = false;

    static ErrorNo _status;

    static bool _isFitted;

    // Raw RPM Sensor
    static AVX3::PulseSequenceBasedRPMSensor _rpmSensor;
    // Sensor Power. When fitted: True = 12V, False = 5V
    static HamJet::Drivers::HWMap::OutputPin _sensor12VPowerSelect;
    // RPM Diagnostic
    static HamJet::RTE::Diagnostics::LevelDiagnostic _rpmDiagnostic;

};

}
// namespace AVX3
