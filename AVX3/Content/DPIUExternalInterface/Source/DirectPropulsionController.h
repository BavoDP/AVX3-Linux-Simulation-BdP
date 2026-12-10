/// A static class that provides the interface between external equipment and "Direct" control of the Propulsion Controller.
///

#pragma once

// Includes
#include "AVX3SystemModel/SystemModel.h"
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "GPIUCommon/GPIUInputOutputManager.h"


namespace AVX3
{
    class DirectPropulsionController
    {
    public:

        /// Initialise this class - NOT INTENDED FOR MULTIPLE CALLS! Only call it ONCE!
        ///
        static void Init();

        /// Returns the configured DP Priority (1/2/3) by reading it direct from the Node Record.
        /// This could be promoted to 'Context', but it's very specific to DP so I'm reluctant to do that until we HAVE to (i.e. if we
        /// need to access it from some generic code).
        static HamJet::Types::HJTypes::DirectPropulsionControlPriority Priority();

        /// Returns the configured DP Priority (1/2/3) from the Node Record as a Flag.
        static uint_fast8_t PriorityFlag();

        static HamJet::Types::HJTypes::Signal AzimuthDemandInput() { return _rawAzimuthInput; }
        static HamJet::Types::HJTypes::Signal MagnitudeDemandInput() { return _rawMagnitudeInput; }

        static bool ThisDPIsInControl() { return _isInControl; }
        static bool ThisDPIsAvailable() { return _dpIsAvailable && HamJet::Types::IsInRange( _rawAzimuthInput ) &&
                                                                   HamJet::Types::IsInRange( _rawMagnitudeInput ); }
        static bool ThisDPIsOverridden() { return _thisDPIsOverridden; }
        static bool ThisDPIsAllowed() { return _thisDPIsAllowed; }


        /// This Handler gets called whenever the Inputs are updated. This means *ALL* Inputs - Digital, Relay feedback, and Analog.
        /// If any of the Relay feedbacks or Digital I/P's have changed (including being switched to an Output) `dinHasChanged` will
        /// be 'true'.
        /// Analog I/P change is more of a subjective thing (WRT tolerance) so is left up to the Handler code to track and detect.
        ///
        /// @attribute Handler(GPIUInputsUpdated, Function)
        ///
        static void HandleGPIUInputsUpdated( bool dinHasChanged );

        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// @attribute Handler(PropulsionLineModeUpdated, Function)
        ///
        static void HandleModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine & propulsionLine,
                                       const HamJet::Models::SystemModels::AVX3::SourceEvents & eventFlags );

        /// @attribute Handler(DPInterfaceUpdated, Function)
        ///
        static void HandleDPInterfaceUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                              const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle Command messages to this specific Node to manipulate the DP I/O.
        /// Only works when non-Operational (i.e. in Setup) AND if we have a valid Node Record (so the I/O is configured)
        /// AND if we currently have the Mux.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNDirectPropulsionControlSetup)
        ///
        static bool HandleCommand( const HamJet::Protocols::AVX3Protocol::DirectPropulsionControlSetupParameterPairs& fields,
                                   HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    private:
        /// Private / deleted constructor / destructor as this is a static class
        DirectPropulsionController() = delete;
        ~DirectPropulsionController() = delete;

        static constexpr bool _Trace = false;

        // Update internal state from the parent Propulsion Line.
        // Called from "Source Updated" Handlers
        static void UpdateState( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine );

        // Update the 'Available' DOUT.
        // This should be called every time a value changes that might affect the state of the 'Available' output.
        static void UpdateDPAvailableOutput();

        // Un-calibrated signal but has the OOR limits applied
        static HamJet::Types::HJTypes::Signal _rawAzimuthInput;
        static HamJet::Types::HJTypes::Signal _rawMagnitudeInput;

        // Is *THIS* DP in-control of the Propulsion-Line?
        static bool _isInControl;
        // Is the DP function "available" on *THIS* Propulsion-Line? (NOTE: EXCLUDES input in-range checks)
        static bool _dpIsAvailable;
        // Is *THIS* DP overridden by anything? (NOTE: INCLUDES being overridden by another DP)
        static bool _thisDPIsOverridden;
        // Is *THIS* DP allowed (across *ALL* P-Lines) by the state of the Remote System?
        static bool _thisDPIsAllowed;
    };

}
// namespace AVX3
