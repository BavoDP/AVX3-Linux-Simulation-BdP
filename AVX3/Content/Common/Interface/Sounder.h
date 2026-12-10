/// A Sounder that can play simple sounds (sequences of beeps) with optional adjustable volume.
///
/// The Sounder is triggered by calling SetSound().
/// It allows multiple callers to influence the sounder state while taking care of any conflicts.
///

#pragma once

// Includes
#include "GPIOIndicator.h"
#include "Animator.h"
#include "NotificationData.h"

#include "HJTypes/Types.h"
#include "HamRTime/Patterns/Hermit.h"


namespace AVX3
{
    // Types
    class Sounder : public HamJet::RTE::Patterns::Hermit<Sounder>
    {
    public:

        // PENDING - Should the sound type enum be part of notification data? Or more general?
        // The sounder manager doesn't know anything about notifications.
        using SoundType = HamJet::Types::AVX3Types::NotificationSound;

        /// Constructor
        ///
        /// @param onOff    Output pin used to turn the sounder on or off.
        ///                 NOTE that this will NOT be affected by the global Indication Enable / Disable flag - it will ALWAYS be enabled.
        /// @param pvolume  An indicator used to control the sounder volume.
        ///                 May be nullptr if the Sounder does not have a volume control.
        ///
        Sounder( HamJet::Drivers::HWMap::OutputPin onOff, AdjustableIndicator* pvolume = nullptr  );


        /// Instruct the LocalSounder to start playing a new sound.
        /// Any sound in the process of being played will be interrupted on the next Tick.
        /// After finishing a sound the Sounder will revert to Off (unless the requested sound is Repeating).
        ///
        static void SetSound( SoundType sound )
        {
            if ( Exists() )
            {
                Instance().Start( sound );
            }
        }

        /// @attribute Handler(CommandTick, 40)
        ///
        static void Tick()
        {
            if ( Exists() )
            {
                Instance().Poll();
            }
        }
        // Tick period in ms - This class MUST be Ticked with this period
        static const uint32_t TickPeriod = 40;

        /// Re-initialise all internal variables from the current Parameters.
        /// 'volumeRange' may be 'NotFitted' for Sounders of a constant volume.
        ///
        static void HandleParametersUpdated( bool isEnabled, HamJet::Types::HJTypes::PercentageShort volumeRange
                                                                                            = HamJet::Types::HJTypes::PercentageShort::NotFitted );

    private:
        /// The commands for a single step in the sequence
        /// This is intentionally not a strongly typed enum because
        /// the values have to be used as integers a lot, and there would be a lot of
        /// casting otherwise.
        enum SounderStep : uint8_t
        {
            /// Turn the sounder on
            On,
            /// Turn the sounder off
            Off,
        };

        /// A single beep sequence
        struct Sound
        {
            SoundType Type;
            Animation Sequence;
        };

        /// Lengths of "Very Short (VS)", "Short (S)" and "Long (L)" beeps.
        /// The SID doesn't define these. Took the S and L times from bA2.
        /// VS doesn't exist in bA2, but 40 ms is the only time short than 80 ms given our tick time.

        /// Length of a very short step in ms. Chosen to be a multiple of the minimum step time.
        static constexpr uint16_t _VeryShortTime = 40;
        /// Number of ticks in a very short step time
        static constexpr uint8_t _VeryShortDelay = _VeryShortTime / TickPeriod;

        /// Length of a short step in ms. Chosen to be a multiple of the minimum step time.
        static constexpr uint16_t _ShortTime = 80;
        /// Number of constexpr in a short step time
        static constexpr uint8_t _ShortDelay = _ShortTime / TickPeriod;

        /// Length of a long step in ms. Chosen to be a multiple of the minimum step time.
        static constexpr uint16_t _LongTime = 400;
        /// Number of ticks in a long step time
        static constexpr uint8_t _LongDelay = _LongTime / TickPeriod;

        /// Length of the starting silent step in ms. Chosen to be a multiple of the minimum step time.
        /// This is needed to ensure contiguous sounds are discernible
        static constexpr uint16_t _StartDelayTime = 120;
        /// Number of ticks in a start step time
        static constexpr uint8_t _StartDelay = _StartDelayTime / TickPeriod;


        // Animation steps definition
        static const AnimationStep _CountinousSoundSteps[3];
        static const AnimationStep _SilenceSteps[1];
        static const AnimationStep _OneShortBeepSteps[2];
        static const AnimationStep _TwoShortBeepSteps[4];
        static const AnimationStep _OneLongBeepSteps[2];
        static const AnimationStep _TwoLongBeepsSteps[4];
        static const AnimationStep _ThreeVeryShortBeepSteps[6];

        static const Sound _Sounds[(uint8_t)SoundType::Count];

        static constexpr bool _Trace = false;

        /// Poll the Sounder. Will also tick the animator. Period must be equal to TickPeriod.
        ///
        void Poll();

        /// Set whether this sounder is enabled. If not enabled won't make a sound.
        ///
        void SetEnabled( bool enabled ) { _isEnabled = enabled; };

        /// Set the volume range
        ///
        void SetVolumeRange( HamJet::Types::HJTypes::PercentageShort volumeRange ) { _volumeRange = volumeRange; };

        /// Instruct the Sounder to start playing a new sound.
        /// Any sound in the process of being played will be interrupted on the next Tick.
        /// After finishing a sound the Sounder will revert to Off (unless the requested sound is Repeating).
        ///
        void Start( SoundType sound );

        /// Set the sounder state to be ON (making noise) or OFF (silent)
        ///
        void SetState( bool on );

        /// Set the volume to a certain percentage of the Volume Range
        ///
        void SetVolume( HamJet::Types::HJTypes::PercentageShort volume );

        /// Animator callback. Turns the sounder on or off depending on the value of step
        ///
        void Animate( Animator* panimator, uint8_t step );

        GPIOIndicator _onOffControl;
        AdjustableIndicator* _pvolumeControl;

        bool _isEnabled;
        HamJet::Types::HJTypes::PercentageShort _volumeRange;

        HamJet::RTE::Patterns::Functor<Sounder, void, Animator*, uint8_t> _animateCallback;
        Animator _animator;

    };

}
// namespace AVX3
