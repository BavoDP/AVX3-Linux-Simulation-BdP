/// Manages the Fire Fighting Indicators
///

#pragma once

// Includes
#include "Indicator.h"
#include "OperatingConditionSTM.h"

#include "AVX3SystemModel/Layout/PropulsionLine/FFSController.h"


// Types

namespace AVX3
{
class FireFightingLamps
{
public:

    /// Initialise the FireFightingLamps with the Indicators that it will use.
    ///
    static void Init( Indicator& pumpStationActive,
                      Indicator& jetfighterMode,
                      Indicator& jetfighterAvailable,
                      Indicator& throttleIdleAvailable );

    /// @attribute Handler(CommandTick, 200)
    ///
    static void Update();

    /// @attribute Handler(FFSStatusUpdated, Function)
    ///
    static void HandleFFSStatusUpdated( HamJet::Models::SystemModels::AVX3::FFSController& ffsController,
                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(JETfighterActivateButtonChanged, Function)
    ///
    static void HandleJETfighterActivateButtonStateChanged( HamJet::Types::HJTypes::ButtonState state );

    /// @attribute Handler(JETfighterIdleThrottleButtonChanged, Function)
    ///
    static void HandleJETfighterIdleThrottleButtonChanged( HamJet::Types::HJTypes::ButtonState state );

private:
    // Private & deleted constructor & destructor as this is a static class
    FireFightingLamps() = delete;
    ~FireFightingLamps() = delete;

    static Indicator* _ppumpStationActive;
    static FlashableIndicator _jetfighterMode;
    static Indicator* _pjetfighterAvailable;
    static Indicator* _pthrottleIdleAvailable;

    static inline bool _activateButtonIsUsable = false;
    static inline bool _throttleIdleButtonIsUsable = false;

    static HamJet::Types::HJTypes::JETfighterState _fifiState;

};

}
