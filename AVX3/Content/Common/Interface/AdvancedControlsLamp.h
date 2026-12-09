/// Manages the Advanced Control (JETanchor) Indicators
///

#pragma once

// Includes
#include <stdint.h>

#include "Indicator.h"
#include "OperatingConditionSTM.h"

#include "AVX3SystemModel/Layout/RemoteController.h"


// Defines

// Types

namespace AVX3
{
class AdvancedControlsLamp
{
public:
    using IndicatorsEnabledFunction = bool();

    /// Initialise the AdvancedControlsLamp with pointers to the Indicators that it will use.
    /// If the 'indicatorsEnabled' function pointer is supplied, all Indicators will be set to Off when DISABLED (the function returns 'false').
    ///
    static void Init( Indicator& virtualAnchorAvailableIndicator,
                      Indicator& stationKeepingAvailableIndicator,
                      Indicator& virtualAnchorActiveIndicator,
                      Indicator& stationKeepingActiveIndicator,
                      Indicator& vesselIndicator,
                      Indicator& textIndicator,
                      IndicatorsEnabledFunction* pindicatorsEnabled = nullptr );

    /// @attribute Handler(CommandTick, 100)
    ///
    static void Tick();

    /// Call this when the Parameters change
    ///
    static void HandleParametersUpdated( bool stationKeepingInputIsFitted,
                                         bool virtualAnchorInputIsFitted );

    /// @attribute Handler(InControlSetUpdated, Function)
    ///
    static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(RemoteAvailabilityUpdated, Function)
    ///
    static void HandleRemoteAvailabilityUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(ControlModeAndActionUpdated, Function)
    ///
    static void HandleControlModeAndActionUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
    ///
    static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                         OperatingConditionSTM::State previous, OperatingConditionSTM::State current );

    /// Set the local context. This is used to determine whether the local node is in control.
    ///
    static void SetLocalContext( HamJet::Models::SystemModels::AVX3::ControlSetContext* plocalContext );

private:
    // Private constructor as this is a static class
    AdvancedControlsLamp() = delete;
    ~AdvancedControlsLamp() = default;

    static Indicator* _pvirtualAnchorAvailable;
    static Indicator* _pstationKeepingAvailable;
    static Indicator* _pvirtualAnchorActive;
    static Indicator* _pstationKeepingActive;
    static Indicator* _pvessel;
    static Indicator* _ptext;
    static IndicatorsEnabledFunction* _pindicatorsEnabled;

    static bool _virtualAnchorInputIsFitted;
    static bool _stationKeepingInputIsFitted;

    static bool _virtualAnchorAvailableState;
    static bool _stationKeepingAvailableState;
    static bool _virtualAnchorActiveState;
    static bool _stationKeepingActiveState;

    static bool _inControlState;

    /// Handle Active and Inactive Indicator states
    static void TickBinary();

    static const HamJet::Models::SystemModels::AVX3::ControlSetContext* _plocalContext;
};

}
// namespace AVX3

// Global data

// Macros

// Functions
