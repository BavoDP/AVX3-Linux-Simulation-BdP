/// Manages the Mouse Boat Indicators (Gain and Hold)
///

#pragma once

// Includes
#include "Indicator.h"
#include "OperatingConditionSTM.h"

#include "AVX3Protocol/Protocol.h"
#include "ISO11783Protocol/Protocol.h"
#include "AVX3SystemModel/Layout/RemoteController.h"


// Types

namespace AVX3
{
class MouseBoatLamp
{
public:
    /// Initialise the MouseBoatLamp with pointers to the Indicators that it will use
    ///
    static void Init( AdjustableIndicator& gainDecrementAvailableIndicator,
                      AdjustableIndicator& gainIncrementAvailableIndicator,
                      AdjustableIndicator& holdActiveIndicator );

    /// @attribute Handler(CommandTick, 100)
    ///
    static void Tick();

    /// @attribute Handler(InControlSetUpdated, Function)
    ///
    static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(ControlModeAndActionUpdated, Function)
    ///
    static void HandleControlModeAndActionUpdated( HamJet::Models::SystemModels::AVX3::RemoteController & remoteController,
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
    MouseBoatLamp() = delete;
    ~MouseBoatLamp() = default;

    static Indicator* _pgainDecrementAvailable;
    static Indicator* _pgainIncrementAvailable;
    static Indicator* _pholdActive;

    static bool _inControlState;
    static bool _holdActiveState;

    /// Handle Active and Inactive Indicator states
    static void TickBinary();

    static const HamJet::Models::SystemModels::AVX3::ControlSetContext* _plocalContext;
};

}
// namespace AVX3
