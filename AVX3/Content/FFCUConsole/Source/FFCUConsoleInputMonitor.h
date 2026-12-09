/// Sends ALL FFCUConsole inputs - both Throttle-Dial (as rate-of-change) and Buttons - in a 'Secondary Control Input' message.
///

#pragma once

// Includes
#include "AVX3Protocol/Protocol.h"
#include "RateLimitedSender.h"
#include "Button.h"
#include "AngularOrthogonalADCAxis.h"
#include "RateOfChangeAxis.h"

#include "AVX3SystemModel/Layout/PropulsionLine/FFSController.h"


namespace AVX3
{

class FFCUConsoleInputMonitor
{

public:
    /// Initialise the inputs for this node
    ///
    static void Init( ButtonVector& buttons, AngularOrthogonalADCAxis& throttleDial );

    /// @attribute Handler(FFSStatusUpdated, Function)
    ///
    static void HandleFFSStatusUpdated( HamJet::Models::SystemModels::AVX3::FFSController& ffsController,
                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Poll the inputs to see if anything has changed and send the appropriate message if necessary.
    /// NOTE: Period must match `RateOfChangeAxis::UpdatePeriod`.
    ///
    /// @attribute Handler(CommandTick, 10)
    ///
    static void Tick();
    static_assert( 10 == RateOfChangeAxis::UpdatePeriod, "FFCUConsoleInputMonitor::Tick() period must match RateOfChangeAxis::UpdatePeriod" );

    /// Return true if faults, out of range, and over limit flags are not set for the axis.
    ///
    static bool AxisIsOK();

private:
    // Private / Deleted constructor as this is a static class
    FFCUConsoleInputMonitor() = delete;
    ~FFCUConsoleInputMonitor() = delete;

    /// The state of "JETfighterActivate" Button has changed
    ///
    /// @attribute Trigger(JETfighterActivateButtonChanged, Function)
    ///
    static void JETfighterActivateButtonStateChanged( HamJet::Types::HJTypes::ButtonState state );

    /// The state of "JETfighterIdleThrottle" Button has changed
    ///
    /// @attribute Trigger(JETfighterIdleThrottleButtonChanged, Function)
    ///
    static void JETfighterIdleThrottleButtonStateChanged( HamJet::Types::HJTypes::ButtonState state );

    /// Update a Secondary Control Input message for a single Button
    ///
    static bool Update( HamJet::Protocols::AVX3Protocol::SecondaryControlInput& message, Button& button );

    static inline bool _forceFastRate;
    static inline RateLimitedSender _sender;

    static inline ButtonVector* _pbuttons = nullptr;
    static inline AngularOrthogonalADCAxis* _pthrottleDial = nullptr;
    static inline RateOfChangeAxis* _pdialRateOfChange = nullptr;

};

}
// namespace AVX3
