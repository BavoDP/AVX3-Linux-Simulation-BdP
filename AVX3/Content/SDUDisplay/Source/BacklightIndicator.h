/// An adjustable indicator that controls the Backlight.
///

#pragma once

// Includes
#include "Indicator.h"
#include "HJDataUtilities/Enum.h"


namespace AVX3
{
// Types
class BacklightIndicator : public AdjustableIndicator
{
public:
    /// Create a BacklightIndicator to control the Backlight. Note there is only one backlight, so there
    /// should only be one instance of this class.
    ///
    BacklightIndicator();

    /// @see AdjustableIndicator::Init
    ///
    /// In the case of a BacklightIndicator this does nothing, as the hardware is already set up with the
    /// restored Backlight level.
    ///
    void Init() override { }

    /// @see Indicator::SetState
    ///
    /// It is not possible to turn off the Backlight.
    ///
    void SetState( bool active ) override { };

    /// @see AdjustableIndicator::SetLevel
    ///
    /// Note that this level will be rounded quite significantly as the backlight only has 'BacklightLevelCount' actual levels.
    /// This will attempt to round to match the other PWM Indicators running at the same level.
    ///
    void SetLevel( uint16_t level, bool calibrated, bool ramped ) override;

    /// @see AdjustableIndicator::TickRamp
    ///
    /// Nothing to do for the Backlight.
    ///
    void TickRamp() override { }

private:
    enum class BacklightLevel : uint8_t
    {
        Lowest = 0,
        Highest = 6,
        BacklightLevelCount
    };
    static constexpr auto _BacklightLevelCount = HamJet::Data::Utilities::Enum::Value( BacklightLevel::BacklightLevelCount );

    BacklightLevel ConvertLevelToBacklightLevel( uint16_t level );

    BacklightLevel _currentLevel;
};

}
