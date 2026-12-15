/// A leaky bucket that can be filled up and drips away over time,
/// to provide filtering of transient occurrences.
///

#pragma once

// Includes
#include <stdint.h>

// Defines

// Types

namespace HamJet::RTE::Utilities
{
    class LeakyBucket
    {
    public:
        /// Construct a leaky bucket.
        /// The bucket will fault when the level is greater than or equal to
        /// the fault level.
        /// It will heal when the level is strictly less than the heal level.
        /// Each step of Increment will increase the level by the increment,
        /// and each step of Decrement will decrease the level by the decrement.
        ///
        /// The Minimum Level is fixed at 0, and the Maximum Level is fixed at 255.
        ///
        LeakyBucket( uint_fast8_t faultLevel, uint_fast8_t healLevel,
                     uint_fast8_t increment, uint_fast8_t decrement );

        /// Add an increment to this bucket.
        ///
        void Increment();

        /// Remove a decrement from this bucket.
        ///
        void Decrement();

        /// A shorthand function to increment or decrement based on one boolean, to save typing.
        /// Returns whether the Bucket is Faulty to save even more typing.
        ///
        bool Update( bool increment )
        {
            if ( increment )
            {
                Increment();
            }
            else
            {
                Decrement();
            }
            return IsFaulty();
        }

        /// Get whether this bucket is faulty.
        ///
        bool IsFaulty() const;

        /// Empty the bucket back to the Minimum Level.
        /// Unfreezes the bucket and will clear the fault condition,
        /// even if the healLevel is Minimum and would normally latch.
        ///
        void Reset();

        /// Freeze the bucket to the current level.
        /// Can only unfreeze by Resetting the bucket,
        /// as while the bucket is frozen it will not be
        /// Incremented or Decremented.
        ///
        void Freeze();

    protected:
        static constexpr uint_fast8_t _MaximumLevel = UINT8_MAX;
        static constexpr uint_fast8_t _MinimumLevel = 0;

    private:
        void UpdateIsFaulty();

        const uint8_t _FaultLevel;
        const uint8_t _HealLevel;
        const uint8_t _Increment;
        const uint8_t _Decrement;

        bool _isFaulty;
        bool _isFrozen;
        uint8_t _level;
    };

    class LatchingLeakyBucket : public LeakyBucket
    {
    public:
        /// A Latching Leaky Bucket will never Heal, due to the Heal Level being the Minimum Level.
        ///
        LatchingLeakyBucket( uint_fast8_t faultLevel, uint_fast8_t increment, uint_fast8_t decrement ) :
            LeakyBucket( faultLevel, _MinimumLevel, increment, decrement )
        {}
    };

    class SimpleLeakyBucket : public LeakyBucket
    {
    public:
        /// A Simple Leaky Bucket will Fault only when it is completely full,
        /// and Heal only when it is completely empty.
        /// Only the increment and decrement need specifying.
        ///
        /// NOTE: conversion from "fault after N faults/heal after N successes",
        /// into increment/decrement values is not as straightforward as you might think.
        /// Only some values of N are valid, with the set getting more sparse as N increases.
        /// Eg N=18 is impossible as 18*14=252 (too low), 18*15 = 270 (good), but 17*15 = 255 (exactly good!)
        ///
        SimpleLeakyBucket( uint_fast8_t increment, uint_fast8_t decrement ) :
            LeakyBucket( _MaximumLevel, _MinimumLevel + 1, increment, decrement )
        {}
    };

    class InstantlyHealingLeakyBucket : public LeakyBucket
    {
    public:
        /// Instantly Heal, due to the decrement being the Maximum Level
        ///
        InstantlyHealingLeakyBucket( uint_fast8_t faultLevel, uint_fast8_t increment ) :
            LeakyBucket( faultLevel, _MinimumLevel + 1, increment, _MaximumLevel )
        {}
    };
}
// namespace HamJet::RTE::Utilities
