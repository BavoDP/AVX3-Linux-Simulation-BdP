/// Output Monitor Manager
///
/// Static class for monitoring output channels
///
#pragma once

// Includes
#include <stdint.h>
#include "OutputMonitor.h"
#include "HamRTime/Collections/UnorderedFlatMap.h"

// Defines & Macros

// Types

namespace AVX3
{
    class OutputMonitorManager
    {
    public:

        /// Set the hardware to be used for output monitoring, as well as the shunt
        /// resistance, and the output pin which enables or disables the output channel.
        ///
        static void Init( HamJet::Drivers::HWMap::ADCChannel driveOutputMonitor,
                          HamJet::Types::HJTypes::ResistanceSuperLow driveOutputShunt,
                          HamJet::Drivers::HWMap::OutputPin driveEnablePin,
                          HamJet::Drivers::HWMap::ADCChannel neutralOutputMonitor,
                          HamJet::Types::HJTypes::ResistanceSuperLow neutralOutputShunt,
                          HamJet::Drivers::HWMap::OutputPin neutralEnablePin,
                          HamJet::Drivers::HWMap::ADCChannel backflushOutputMonitor,
                          HamJet::Types::HJTypes::ResistanceSuperLow backflushOutputShunt,
                          HamJet::Drivers::HWMap::OutputPin backflushEnablePin );

        /// Handle when new Parameters are loaded
        ///
        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// Updates ONE of the Output Monitors, in a round-robin fashion.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

        /// Reset the fault flag and the Diagnostic associated with the monitoring channel
        /// configured with the given OutputFunction, and "pauses" monitoring for that channel.
        /// While paused, the output current will not be read, and the leaky buckets will not be updated.
        /// To resume monitoring, call SetIsPaused with false.
        /// This should be done when the Output ADC cannot be read.
        /// If the specified OutputFunction is not configured to a channel which can be monitored, does nothing.
        ///
        static void ResetAndPause( HamJet::Types::HJTypes::OutputFunction functionToMonitor );

        /// Pause or resume monitoring for the channel configured with the given OutputFunction.
        /// While paused, the output current will not be read, and the leaky buckets will not be updated.
        /// If the specified OutputFunction is not configured to a channel which can be monitored, does nothing.
        /// May safely be called multiple times with the same isPaused value.
        ///
        static void SetIsPaused( HamJet::Types::HJTypes::OutputFunction functionToMonitor, bool isPaused );

        /// Returns whether a fault has been detected on any output channel associated with the given OutputFunction.
        /// If no output channels are associated with functionToMonitor, returns NotFitted
        /// If any of the channels associated with functionToMonitor have a fault, returns On
        /// If all of the channels associated with functionToMonitor are fault free, returns Off
        /// Does not currently return Error
        ///
        static HamJet::Types::HJTypes::Discrete HasFault( HamJet::Types::HJTypes::OutputFunction functionToMonitor );

        /// The Diagnostic for the Current on the Output, as measured by the ADC.
        ///
        static HamJet::RTE::Diagnostics::LevelDiagnostic& DriveCurrentDiagnostic() { return _driveOutputMonitor.CurrentDiagnostic(); }
        static HamJet::RTE::Diagnostics::LevelDiagnostic& NeutralCurrentDiagnostic() { return _neutralOutputMonitor.CurrentDiagnostic(); }
        static HamJet::RTE::Diagnostics::LevelDiagnostic& BackflushCurrentDiagnostic() { return _backflushOutputMonitor.CurrentDiagnostic(); }

    private:

        static OutputMonitor _driveOutputMonitor;
        static OutputMonitor _neutralOutputMonitor;
        static OutputMonitor _backflushOutputMonitor;

        using MonitorMapping = HamJet::RTE::Collections::Pair<HamJet::Types::HJTypes::OutputFunction, OutputMonitor*>;
        // PENDING - This could use FlatMultiMap<OutputFunction, OutputMonitor*>
        // Consider changing if more entries are added here
        static inline HamJet::RTE::Collections::FixedSizeVector<MonitorMapping, 3> _monitors;
    };

}
