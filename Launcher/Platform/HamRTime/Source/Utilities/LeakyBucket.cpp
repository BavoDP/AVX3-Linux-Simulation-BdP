/// A leaky bucket that can be filled up and drips away over time,
/// to provide filtering of transient occurrences.
///
// Includes
#include "HamRTime/Utilities/LeakyBucket.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::RTE::Math;
// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions
namespace HamJet::RTE::Utilities
{
    LeakyBucket::LeakyBucket( uint_fast8_t faultLevel, uint_fast8_t healLevel,
                              uint_fast8_t increment, uint_fast8_t decrement ) :
        _FaultLevel( faultLevel ),
        _HealLevel( healLevel ),
        _Increment( increment ),
        _Decrement( decrement ),
        _isFaulty( false ),
        _isFrozen( false ),
        _level( _MinimumLevel )
    {
        // If the FaultLevel is the _MinimumLevel then this Bucket will always be Faulty.
        // This is a weird edge case but it would be weirder to not check it here and have a bucket
        // that is not faulty until the first call to Increment or Decrement.
        UpdateIsFaulty();
    }

    void LeakyBucket::Increment()
    {
        if ( !_isFrozen )
        {
            uint_fast8_t increment = Min<uint_fast8_t>( _Increment, _MaximumLevel - _level );
            _level += increment;
        }

        UpdateIsFaulty();
    }

    void LeakyBucket::Decrement()
    {
        if ( !_isFrozen )
        {
            uint_fast8_t decrement = Min<uint_fast8_t>( _Decrement, _level - _MinimumLevel );
            _level -= decrement;
        }

        UpdateIsFaulty();
    }

    bool LeakyBucket::IsFaulty() const
    {
        return _isFaulty;
    }

    void LeakyBucket::Reset()
    {
        _isFrozen = false;
        _isFaulty = false;
        _level = _MinimumLevel;

        // If the FaultLevel is the _MinimumLevel then this Bucket will always be Faulty.
        // This is a weird edge case but it would be weirder to not check it here and have a bucket
        // that is not faulty until the first call to Increment or Decrement.
        UpdateIsFaulty();
    }

    void LeakyBucket::Freeze()
    {
        _isFrozen = true;
    }

    void LeakyBucket::UpdateIsFaulty()
    {
        // Note that healing occurs only when the level is strictly less than the Heal Level while
        // faulting occurs when the level is equal to or greater than the Fault Level.
        // This works as !(a >= b) is equivalent to (a < b).
        uint_fast8_t faultThreshold = ( _isFaulty ) ? _HealLevel : _FaultLevel;
        _isFaulty = ( _level >= faultThreshold );
    }
}
// namespace HamJet::RTE::Utilities
