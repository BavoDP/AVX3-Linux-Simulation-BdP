/// Output Monitor is used to monitor currents on output channels.
/// Will raise faults a current is seen when the output is disabled,
/// or if insufficient current is sent when the output is enabled.
/// Also provides diagnostic access to the measured current values.
///

#pragma once

// Includes
#include "HJHAL/HAL.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"
#include "HamRTime/Utilities/LeakyBucket.h"
#include "PowerMonitor.h"
#include "HamRTime/Patterns/Functor.h"

// Defines & Macros

// Types

namespace AVX3
{
    class OutputMonitor
    {
    public:
        /// Construct a Gearbox Output Monitor.
        /// Will be faulty until both the Hardware and Threshold have been set properly.
        ///
        OutputMonitor();

        /// Set the hardware that this Gearbox Output Monitor will use.
        /// The channel should not be None, and shunt should be InRange.
        /// Automatically calls Reset as the Diagnostic and the Fault
        /// may be stale otherwise.
        ///
        void SetHardware( HamJet::Drivers::HWMap::ADCChannel channel,
                          HamJet::Types::HJTypes::ResistanceSuperLow shunt,
                          HamJet::Drivers::HWMap::OutputPin enablingPin );

        /// Set the Threshold for testing whether the Output is Engaged or Disengaged.
        /// May be set to NotFitted to never raise a Fault (but still provide Diagnostics).
        /// Automatically calls Reset as the Fault may be stale otherwise.
        ///
        void SetThreshold( HamJet::Types::HJTypes::Current threshold );

        /// Reset the fault flag and the Diagnostic.
        /// This should be done when the Output ADC cannot be read,
        /// for example when the unit does not have the Mux.
        ///
        void Reset();

        /// Check that the Output is Engaged or Disengaged based on the state of the
        /// "enabling" pin - i.e. if the last write to the pin was logical-true,
        /// we expect the output to be engaged, otherwise we expect disengaged.
        /// Updates the Diagnostic with the latest measured Current.
        /// Sets the fault flag for subsequent calls to IsFaulty.
        /// When the output is 'NotFitted' no  action is taken
        ///
        void CheckOutput();

        /// Get whether the last call to CheckOutputIsEngaged or CheckOutputIsDisengaged
        /// had the expected result or not.
        ///
        bool HasFault() const;

        void SetPaused( bool isPaused ) { _isPaused = isPaused; }

        /// The Diagnostic for the Current on the Output, as measured by the ADC.
        ///
        HamJet::RTE::Diagnostics::LevelDiagnostic& CurrentDiagnostic();

    private:
        // The ADC this sits on experiences transient read failures,
        // so make sure the fault is persistent before flagging a fault with the output monitoring.
        // Five faults in a row cause a fault. Healed instantly on success.
        static constexpr uint8_t _ADCErrorIncrement = 52;
        static constexpr uint8_t _ADCErrorDecrement = UINT8_MAX;

        // We are reading asynchronously, and acting on a physical solenoid.
        // So make sure the fault is persistent before flagging a fault with the output monitoring.
        // Three faults in a row cause a fault. Healed instantly on success.
        static constexpr uint8_t _StateIncrement = 85;
        static constexpr uint8_t _StateDecrement = UINT8_MAX;

        // This is a similar solution as defined by PowerMonitor::MaxPermittedReadErrors,
        // but with a higher number of maximum faults in a row because
        // we are polling faster than even the high-priority reads in the PCU
        // which poll once every 150 ms and are allowed 2 read errors in a row.
        //
        // PENDING - May be better to slow down the poll on the gearbox output current.
        static_assert( PowerMonitor::MaxPermittedReadErrors == 1,
                       "This should be kept synchronised with the PowerMonitor." );

        /// Check whether the Initialisation is complete and valid.
        /// Set the status flag.
        ///
        void CheckInitialisation();

        /// Read the Output Current and determine whether it is:
        /// Above the threshold: Engaged (Discrete::On)
        /// Below the threshold: Disengaged (Discrete::Off)
        /// NotFitted threshold: Discrete::NotFitted
        /// Bad configuration: Discrete::Error
        /// Failed to read: Discrete::NotFitted on first attempt.
        ///                 Discrete::Error on second attempt
        /// Updates the Diagnostic if it succeeded in reading,
        /// even if the threshold is NotFitted.
        ///
        /// The intent is to raise a fault if this returns Error or
        /// a value that doesn't match the expected On/Off state.
        /// NotFitted is therefore used as a no-fault state.
        ///
        HamJet::Types::HJTypes::Discrete OutputState();

        /// Callback function for updating the monitored output reading.
        ///
        void UpdateMonitoredOutput( bool success, int32_t reading );

        int32_t _reading;
        HamJet::RTE::Patterns::Functor<OutputMonitor, void, bool, int32_t> _callback;

        HamJet::Drivers::HWMap::ADCChannel _channel;
        HamJet::Drivers::HWMap::OutputPin _enablingPin;
        HamJet::Types::HJTypes::ResistanceSuperLow _shunt;
        HamJet::Types::HJTypes::Current _threshold;
        ErrorNo _status;
        bool _hasFault;
        bool _lastReadOK;
        bool _isPaused;
        HamJet::RTE::Utilities::SimpleLeakyBucket _adcErrorLeakyBucket;
        HamJet::RTE::Utilities::SimpleLeakyBucket _stateNotExpectedLeakyBucket;
        HamJet::RTE::Diagnostics::LevelDiagnostic _currentDiagnostic;
    };

}

// Global data

// Functions
