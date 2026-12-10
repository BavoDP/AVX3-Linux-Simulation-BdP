/// An Adjustable Indicator that wraps any number of PWM channels which have the same state and level.
///

#pragma once

// Includes
#include "Indicator.h"
#include "HamRTime/Collections/List.h"

#include "HJHAL/HAL.h"


namespace AVX3
{
    // Types
    class PWMIndicator : public AdjustableIndicator
    {
    public:
        /// Create a dummy PWMIndicator - only good for a placeholder...
        ///
        PWMIndicator();

        /// Create a PWMIndicator to wrap a single PWM channel, with output varying between 0 and UINT16_MAX
        ///
        explicit PWMIndicator( HamJet::Drivers::HWMap::PWMChannel pwm, bool alwaysEnabled = false );

        /// Create a PWMIndicator to wrap a single PWM channel, with calibrated output
        ///
        PWMIndicator( HamJet::Drivers::HWMap::PWMChannel pwm,
                      uint16_t calibratedLevelMax, uint16_t calibratedLevelMin, bool alwaysEnabled = false );

        /// Create a PWMIndicator to wrap a list of PWM channels with calibrated output
        ///
        PWMIndicator( const HamJet::Drivers::HWMap::PWMChannel* pwms, uint8_t npwms,
                      uint16_t calibratedLevelMax, uint16_t calibratedLevelMin, bool alwaysEnabled = false );

        /// Create a PWMIndicator to wrap a list of n PWN channels with n parallel levels
        ///
        PWMIndicator( const HamJet::Drivers::HWMap::PWMChannel* pwms, uint8_t npwms,
                      uint16_t* pcalibratedLevelsMax, uint16_t* pcalibratedLevelsMin, bool alwaysEnabled = false);

        /// @see AdjustableIndicator::Init
        ///
        /// In the case of a PWMIndicator this sets the level to default.
        /// This way classes that only use the Indicator interface can still use PWMIndicators as binary on/off indicators.
        ///
        void Init() override;

        /// @see Indicator::SetState
        ///
        void SetState( bool active ) override;

        /// @see AdjustableIndicator::SetLevel
        ///
        void SetLevel( uint16_t level, bool calibrated, bool ramped ) override;

        /// @see AdjustableIndicator::TickRamp
        ///
        void TickRamp() override;

    protected:
        struct PWM
        {
            PWM( HamJet::Drivers::HWMap::PWMChannel channel, uint16_t calibratedLevelMax, uint16_t calibratedLevelMin, uint16_t currentLevel ) :
                Channel( channel ),
                CalibratedLevelMax( calibratedLevelMax ),
                CalibratedLevelMin( calibratedLevelMin ),
                CurrentLevel( currentLevel ),
                Ramp()
            { }

            const HamJet::Drivers::HWMap::PWMChannel Channel;
            const uint16_t CalibratedLevelMax;
            const uint16_t CalibratedLevelMin;
            uint16_t CurrentLevel;
            LevelRamp Ramp;
        };

        HamJet::RTE::Collections::List<PWM> _pwms;

    };

}
// namespace AVX3
