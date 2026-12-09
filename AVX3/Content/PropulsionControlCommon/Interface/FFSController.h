/// Class that controls the external Fire-Fighting System (FFS) for a Propulsion-Line.
///

#pragma once

// Includes
#include <optional>

#include "HamRTime/Collections/Span.h"
#include "AVX3SystemModel/SystemModel.h"

#include "FFSInterfaceSTM.h"
#include "DIO.h"


namespace AVX3
{
    // Types

    /// A class that simplifies and consolidates the FFS Interface Output control so that it can be used
    /// by other classes (such as the FFSController or a FFSInterfaceSTM).
    ///
    class FFSOutputController
    {
    public:
        // Internal mapping of DIO Outputs to an internal Array index
        enum class OutputID : uint_fast8_t
        {
            FiFiActive = 0,
            FiFiAvailable,
            FiFiPriming,
            FiFiPumpStationActive,
            FFSPumpClutchInterlock,
            FiFiActivated,
            FFSPumpClutchAlarm,
            OutputCount
            // NOTE that High / Low Ratio Gearbox Control is all handled internally by GearboxManager - not by the FFSController
        };

        static void SetOutput( OutputID output, bool value );
        static void ResetAll();
        static void UpdateAll() { (void)DIO::WriteMultipleOutputsDeferred( _ffsOutputs ); }

    private:
        // Private, deleted constructor / destructor as this is a static class
        FFSOutputController() = delete;
        ~FFSOutputController() = delete;

        static DIO::OutputState _ffsOutputs[(uint_fast8_t)OutputID::OutputCount];

    };


    class FFSController
    {
    public:
        /// If the FFS Controller needs to override the Remote Throttle Demand this will
        /// provide the value. Otherwise it will be null.
        /// This will also turn on throttle ramp if throttle up.
        /// This does NOT turn off the ramp.
        ///
        static std::optional<HamJet::Types::HJTypes::PercentageUnipolar> ThrottleDemandOverride( bool& applyThrottleRamp,
                                                                                                 HamJet::Types::HJTypes::PercentageUnipolar lastThrottle,
                                                                                                 HamJet::Types::HJTypes::PercentageUnipolar idleThrottle );

        static std::optional<HamJet::Types::HJTypes::PercentageUnipolar> PumpClutchThrottleLimit();

        /// @attribute Handler(NewParametersLoaded, Function )
        ///
        static void HandleNewParametersLoaded();

        /// Given the Output and Input Configurations, returns nullptr if the required IOs have been configured,
        /// or a pointer to a diagnostic string if not.
        ///
        static const char* ParametersAreSupported( HamJet::RTE::Collections::Span<const HamJet::Types::HJTypes::OutputFunction*> digitalOutputs,
                                                   HamJet::RTE::Collections::Span<const HamJet::Types::HJTypes::InputFunction*> digitalInputs,
                                                   HamJet::RTE::Collections::Span<const HamJet::Types::HJTypes::AnalogInputFunction*> analogInputs );

        static constexpr uint32_t PollIntervalInMs = 50;
        /// @attribute Handler(CommandTick, 50)
        static void Tick();

        /// @attribute Handler(FiFiDemandUpdated, Function )
        ///
        static void HandleFiFiDemandUpdated( HamJet::Models::SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                             const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(FFSStatusUpdated, Function)
        ///
        static void HandleFFSStatusUpdated( HamJet::Models::SystemModels::AVX3::FFSController& ffsController,
                                            const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(PropulsionLineErrorListUpdated, Function)
        ///
        static void HandlePropulsionLineErrorListUpdated( HamJet::Models::SystemModels::AVX3::PropulsionErrorController& propulsionErrorController,
                                                          const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Returns true if the FFS Controller is in an 'Active' mode - with either Shared or Non-Shared Engines
        /// or in Pump Station Mode.
        ///
        static bool IsActive() { return _ffs.InActive(); }

        /// Returns true if the FFS Controller needs to force the Gearbox to N.
        /// It will do this when 'Active' and the feedback OR output is not N or D.
        /// NOTE that this means specifically N or D - and NOT Auto-N or Auto-D...
        ///
        static bool IsForcingGearboxNeutral();

        /// Returns true if the FFS Controller is forcibly preventing any Gear changes.
        /// It will do this when 'Active' with Non-Shared Engines or in Pump Station Mode.
        ///
        static bool GearboxControlIsProhibited();

        /// Returns true if the FFS Controller needs to inhibit (disallow) the specified Gear change.
        /// This is used to prevent shifting into Backflush when JETfightering.
        ///
        static bool InhibitGearboxShift( HamJet::Types::HJTypes::GearboxState toState );

        /// Returns true if the External Fault Input is set. Used by Error Controller
        ///
        static bool ExternalFaultInputIsActive();

        /// Returns true if JETfighter is not in the ACTIVATED state and the FFS Pump Clutch Engaged signal is active.
        ///
        static bool PumpClutchInputFaultIsActive();

        /// Returns true when pump station throttle demand is too low (leaky bucket applied)
        ///
        static bool PumpStationThrottleDemandTooLow() { return _externalThrottleDemandTooLow; }

        /// Returns true when pump station throttle demand is too high (leaky bucket applied)
        ///
        static bool PumpStationThrottleDemandTooHigh() { return _externalThrottleDemandTooHigh; }

        /// Returns true when pump station throttle demand is invalid: too low, too high or out of range
        static bool PumpStationThrottleDemandIsValid();

        /// Check if the Peer FFSController is Synchronised with us.
        ///
        static bool IsSynchronised();

    private:
        static constexpr bool _Trace = false;

        // Private, deleted constructor / destructor as this is a static class
        FFSController() = delete;
        ~FFSController() = delete;

        static inline bool _fifiIsAllowed = false;
        static inline bool _requestingFiFi = false;

        static inline bool _hasRelevantPropulsionLineError = false;
        static inline bool _pumpClutchErrorIsPresent = false;

        static inline bool _externalThrottleDemandTooLow = false;
        static inline bool _externalThrottleDemandTooHigh = false;
        static inline bool _externalThrottleDemandIsOOR = false;
        static inline HamJet::Types::HJTypes::Signal _pumpStationThrottleDemand = HamJet::Types::HJTypes::Signal::Error;
        // Pump Station Mode must only be triggered on a RISING edge - so we look explicitly for 'Off' -> 'On'...
        static inline HamJet::Types::HJTypes::Discrete _lastPumpStationRequest = HamJet::Types::HJTypes::Discrete::NotFitted;

        static FFSInterfaceSTM _ffs;

    };
}
// namespace AVX3
