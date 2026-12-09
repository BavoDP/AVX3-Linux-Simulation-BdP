/// An implementation of a rate-of-change control input axis using another axis
///

#pragma once

// Includes
#include "Axis.h"
#include "HJTypes/Types.h"


// Types
class TestRateOfChangeAxis;

namespace AVX3
{
    class RateOfChangeAxis : public Axis
    {
    public:

        /// Construct a Rate-Of-Change Axis around another Axis
        ///
        RateOfChangeAxis( Axis& axis  ) :
            _pAxis( &axis )
        { }

        /// Default constructor
        /// Only to be used for creating dummy axes for allocating arrays before initialisation.
        /// A Rate-Of-Change Axis constructed with this constructor will only ever return SignalBipolar::NotFitted.
        ///
        RateOfChangeAxis() = default;


        /// Simple used to trigger a read of the underlying Axis.
        ///
        /// @see Axis::Read
        ///
        void Read() override
        {
            if ( _pAxis != nullptr )
            {
                _pAxis->Read();
            }
        }

        /// @see Axis::Update
        ///
        void Update() override;

        /// @see Axis::AcknowledgeChanged
        ///
        void AcknowledgeChanged() override;


        // This is `static constexpr` for now, but if we ever need different variants we can make it a simple `const uint8_t` and
        // add it to the constructor.
        // I thought about making all of these template parameters, but that comes with some baggage and the RAM/Code size is the same
        // and we would've ended up in the same place if we needed different variants within an application anyway...
        //
        // Public for use in `static_assert()`'s
        //
        // The expected period in ms between `Update()`s.
        static constexpr uint_fast8_t UpdatePeriod = 10;

    private:
        // 1% Rate Of Change counts as "Changed" ( not 1% of the span )
        // NOTE: This is different to other axes. The reported value is a rate of change, not a position.
        //       For position, we normally mark it as "Changed" if the difference between values is greater than the threshold.
        //       For rate of change, we mark it as "Changed" if the value is greater than the threshold.
        static constexpr auto _ChangedThreshold = HamJet::Types::HJTypes::SignalBipolar::FromConstant( 1 );

        // These are `static constexpr` for now, but if we ever need different variants we can make them simple `const uint8_t` and
        // add them to the constructor.
        // HOWEVER if we ever do that we only need to store ONE of them...
        // I thought about making these template parameters, but that comes with some baggage and the RAM/Code size is the same
        // and we would've ended up in the same place if we needed different variants within an application anyway...

        // The period in ms over which the 'Rate' is calculated.
        static constexpr uint_fast8_t _RatePeriod = 100;
        static constexpr uint_fast8_t _OneFullRatePeriodOfUpdates = _RatePeriod / UpdatePeriod;

        // Unfortunately this can't be a reference as the default constructor would then need a default instance to initialise to.
        Axis* const _pAxis = nullptr;

        int32_t _accumulatedPositionDelta = 0;
        uint8_t _accumulatedDeltaTicks = 0;
        uint8_t _readFailureCount = 0;

        friend class ::TestRateOfChangeAxis;

    };

}
// namespace AVX3
