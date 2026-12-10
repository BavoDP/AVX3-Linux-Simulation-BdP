/// Manages the Input Availability Indicators for an SDU: An array of Soft-key
/// availability indicators and three navigation availability indicators. Its
/// purpose is to show the Input Availability state.
///
/// Consists of an array of adjustable indicators, and a separate adjustable
/// indicator. It needs to know the SDU button mapping so it can determine
/// which soft-key buttons correspond to which function.
///

#pragma once

// Includes
#include "Indicator.h"


namespace AVX3
{
// Types
class InputAvailabilityLamp
{
public:
    static constexpr uint32_t SoftButtonCount = 5;

    /// Initialise the InputAvailabilityLamp with pointers to the Indicators that it will use
    /// SoftkeyAvailabilityIndicators must be an explicitly sized array of pointers, with nullptr for a not present indicator
    /// The soft-keys in this array must be in the same order as they appear in the SDUConsoleInputMap for InputAvailabilityManager to work
    ///
    static void Init( AdjustableIndicator& navigationUpAvailabilityIndicator,
                      AdjustableIndicator& navigationSelectAvailabilityIndicator,
                      AdjustableIndicator& navigationDownAvailabilityIndicator,
                      AdjustableIndicator* (&softkeyAvailabilityIndicators)[SoftButtonCount] );

    /// @attribute Handler(CommandTick, 100)
    ///
    static void Tick();

    /// Set whether NavigateUp is available
    ///
    static void SetNavigateUpAvailable( bool available );

    /// Set whether NavigateSelect is available
    ///
    static void SetNavigateSelectAvailable( bool available );

    /// Set whether Navigate Down is available
    ///
    static void SetNavigateDownAvailable( bool available );

    /// Set whether a soft-key is available
    ///
    static void SetSoftButtonIsAvailable( uint32_t index, bool available );

private:
    // private constructor as this is a static class
    InputAvailabilityLamp() = delete;

    /// Handle Active and Inactive Indicator states
    static void TickBinary();

    static Indicator* _pnavUpIndicator;
    static Indicator* _pnavSelectIndicator;
    static Indicator* _pnavDownIndicator;

    static Indicator* _psoftButtonIndicator[SoftButtonCount];

    static bool _navUpIsAvailable;
    static bool _navSelectIsAvailable;
    static bool _navDownIsAvailable;
    static bool _softButtonIsAvailable[SoftButtonCount];

};

}
