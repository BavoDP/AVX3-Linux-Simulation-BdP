/// An Indicator is defined as any system element that has two states (Active and Inactive) that indicates some
/// attribute of system state to an operator.
///
/// For example: an Indicator may be a single LED, or a Beeper, or a group of LEDs (as long as they all turn on and
/// off together).
///
/// An Adjustable Indicator is an Indicator that can adjust its output level (go brighter/dimmer, or louder/quieter).
/// It has an extra state variable describing the level of the output. For example, LED brightness or Buzzer volume.
///
/// A Flashable Indicator is an Indicator that can flash (toggle on and off).
/// A Flashable Indicator does not inherit from Indicator. It wraps an Indicator and provides flashing functionality.
///

#pragma once

// Includes
#include <optional>
#include "OperatingConditionSTM.h"

#include "HamRTime/Patterns/Rampable.h"
#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Timing/Timer.h"
#include "HamRTime/Patterns/Functor.h"


namespace AVX3
{
    // Types

    /// Abstract base class for all Indicators.
    ///
    class Indicator
    {
    public:
        /// Create a new Indicator.
        /// If "always enabled" then it will ignore the global enable / disable flag.
        ///
        explicit Indicator( bool alwaysEnabled ) :
            _alwaysEnabled( alwaysEnabled )
        { }

        /// Attempt to set the state of this Indicator, and optionally lock-out other changes until it is 'unlocked'.
        /// If the Indicator is unlocked OR `lock` has a value the state will be set.
        /// Locking an Indicator can stop other things changing it while it is reserved for a specific thing such as Lamp Test.
        ///
        void Set( bool active, std::optional<bool> lock =std::nullopt )
        {
            if ( !_isLocked || lock.has_value() )
            {
                SetState( active );
                // If `lock` has no value then we must be 'unlocked' (and we should stay that way)
                _isLocked = lock.value_or( false );
            }
        }

        // PENDING: DP: Make this `protected` and change ALL control to be via `Set()`
        /// Set the current physical state of the Indicator.
        ///
        virtual void SetState( bool active ) = 0;


        /// Globally enable / disable ALL of the Indicators of this Node (apart from those that are "always enabled").
        ///
        static void EnableIndication( bool isEnabled )
        {
            _enableAtStartupTimer.Stop();
            _indicationIsEnabled = isEnabled;
        }

        /// Report the current global enable / disable state of Indication for this Node.
        ///
        static bool IndicationIsEnabled()
        {
            return _indicationIsEnabled;
        }

        /// Used for managing the default "Indication Is Enabled" state at startup.
        /// Systems sez: Start with Indication OFF and wait until we know it's safe to turn ON.
        /// It is safe to turn ON when:
        ///  - we hit a Critical Fault (we really want to indicate this), OR
        ///  - we fail to load a Node Record (un-configured), OR
        ///  - our (trusted) Leader tells us we can turn ON, OR
        ///  - we cannot find a (trusted) Leader (after a timeout).
        ///
        /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
        ///
        static void HandleOperatingConditionChanged( const OperatingConditionSTM* psignallingSTM,
                                                     OperatingConditionSTM::State previous,
                                                     OperatingConditionSTM::State current );

    protected:
        const bool _alwaysEnabled;
        bool _isLocked = false;

        // Global "Indication Is Enabled" flag. Affects all Indicators except for those that are "always enabled".
        static bool _indicationIsEnabled;

    private:
        // Timer & callback to enable indication by default if nothing tells us what to do after a timeout.
        // This will enable indication by default if we can't find a Trusted Leader.
        static HamJet::RTE::Patterns::Function<void> _enableAtStartupCallback;
        static HamJet::RTE::Timing::Timer _enableAtStartupTimer;
        // PENDING:-NVIS: Actual Timeout TBD!
        static constexpr uint32_t _StartupGraceTimeout = 5000;

        static void StartupGraceTimeHasExpired();
    };


    /// An Adjustable Indicator is an Indicator that can adjust its output level (go brighter/dimmer, or louder/quieter).
    ///
    class AdjustableIndicator : public Indicator
    {
    public:
        /// Create an AdjustableIndicator.
        /// Must specify whether or not it is affected by the global "Indication Enabled/Disabled".
        ///
        explicit AdjustableIndicator( bool alwaysEnabled ) :
            Indicator( alwaysEnabled )
        { }

        /// Set the initial state of the Indicator. Should be called before use.
        ///
        virtual void Init() = 0;

        /// Set the output level of the Indicator.
        /// Scale is from 0 to UINT16_MAX.
        ///
        virtual void SetLevel( uint16_t level, bool calibrated, bool ramped ) = 0;

        /// Adjustable Indicators must be able to 'ramp' nicely from one level to the next.
        /// Functionality depends on the actual type of Indicator.
        /// For Indicators that are added to the IlluminationManager this is ticked by that class (every 10 ms at time of writing).
        ///
        virtual void TickRamp() = 0;

    protected:
        /// Specialization of Rampable to control Indicator Level.
        ///
        class LevelRamp : public HamJet::RTE::Patterns::Rampable<int32_t>
        {
        public:
            // PENDING:-NVIS:(WLF:) Change this to have a fixed RAMP TIME instead of a fixed SLOPE!!! See #5409...
            /// Construct a Level Ramp instance
            LevelRamp() : Rampable( 0, UINT16_MAX, _DefaultFullRampTime ) { }

            /// Update and return the ramped demand based on ordinary demand input.
            ///
            /// @param current  the current value of the demand being applied
            /// @param demand   the target demand for the ramp (if any)
            /// @param withRamp update with ramping
            /// @return         the resulting demand from the ramp
            ///
            uint16_t Update( uint16_t current, uint16_t demand, bool withRamp )
            {
                return (uint16_t)Rampable::Update( current, demand, withRamp );
            }

            uint16_t Target() { return _target; }
        };

        uint16_t CalibrateLevel(uint16_t level, uint16_t calibratedLevelMax, uint16_t calibratedLevelMin)
        {
            return ((uint32_t)level * (calibratedLevelMax - calibratedLevelMin) / UINT16_MAX) + calibratedLevelMin;
        }

    private:
        static const uint32_t _DefaultFullRampTime = 2000;
    };


    /// A Flashable Indicator is an Indicator that can flash (toggle on and off).
    /// They are constructed as "wrappers" around a base Indicator so that ANY Indicator type can be made to flash.
    ///
    class FlashableIndicator
    {
    public:
        /// Create a default FlashableIndicator with no indicator to flash (it must be added later).
        ///
        FlashableIndicator();

        /// Create a FlashableIndicator wrap around another indicator.
        ///
        explicit FlashableIndicator( Indicator& indicator );

        /// Set the indicator that will be flashed.
        ///
        void SetIndicator( Indicator& indicator ) { _pindicator = &indicator; };

        /// We use a 12-bit repeating pattern so we can divide it into quarters or thirds.
        /// This gives more flexibility than a 10-bit pattern. If we want this to be closer to a 1 second cycle we
        /// should make the Tick period 83 or 84 ms instead of 100.
        ///
        enum FlashPattern : uint16_t
        {
            Off = 0x000,
            On = 0xFFF,
            OnOff = 0b0000'0011'1111,
            OffOn = 0b1111'1100'0000,
            FastOnOff = 0b0001'1100'0111,
            FastOffOn = 0b1110'0011'1000,
        };

        /// Set the Indicator flashing a pattern (which may be a constant state repeated).
        /// NOTE that a flashing pattern may start at any point of the cycle. So it may start with a very short flash before
        /// settling into its regular cycle. This is the trade-off that allows us to keep all Flashers synchronised.
        /// If this is a problem for anyone I suggest keeping a separate "reload register" value of the new Pattern and only
        /// starting it at the start of the next cycle.
        ///
        void Set( FlashPattern pattern ) { _currentPattern = pattern; }
        // PENDING: DP: Does this also need a 'Lock' value? It will only be needed if we need to "lock" a flashing pattern - which we
        // currently can get away without (the only use is handling it manually...)

        /// This will tick ALL of the current Flashable Indicators and advance their pattern.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void TickAll();

    private:
        Indicator* _pindicator;
        FlashPattern _currentPattern;

        void TickPattern( uint_fast16_t patternMask );

        // Global Mask that cycles through the bits of the Patterns.
        static uint16_t _currentBit;

        // Privately managed vector of all of the FlashableIndicators used.
        // This means no-one else has to write a 'Tick' function (so we only end up with ONE of them) and everything is synchronised.
        // So far (02 Sep 2024) the thing with the most "Flashers" is the DPIU with 6.
        static constexpr uint_fast8_t _MaxFlashableIndicators = 8;
        using VectorOfFlashers = HamJet::RTE::Collections::ReferenceVector<FlashableIndicator, _MaxFlashableIndicators>;

        // Getting around the C++ "Static initialization order is undefined" problem...
        static VectorOfFlashers& Flashers()
        {
            static VectorOfFlashers theFlashers;
            return theFlashers;
        }

    };

}
// namespace AVX3
