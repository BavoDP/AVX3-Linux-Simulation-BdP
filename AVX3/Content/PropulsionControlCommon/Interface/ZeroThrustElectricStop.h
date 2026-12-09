/// State and logic for Zero Thrust Electric Stop.
/// Used by Parallel Hybrid Output Controller and Electric Only Output Controller
///

#pragma once

#include "HamRTime/Timing/ExpiryTimer.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include <optional>

namespace AVX3
{
    class ZeroThrustElectricStop
    {
    public:
        // To avoid boolean soup, this takes an enum of possible cases this class needs to handle:
        enum class AtZeroThrust
        {
            NotApplicable,
            No,
            OutputOnly,
            FeedbackOnly,
            Yes
        };

        ZeroThrustElectricStop() : _stopped( false ) {}

        /// Update the Zero Thrust Electric Stop feature with the information it needs.
        /// Should be called periodically before accessing the other functions,
        /// as while it is timer based, certain state changes only happen on Update.
        ///
        /// The delay is the amount of time required to be at Zero Thrust before becoming Active.
        /// The grace is the amount of time it will report HasBeenActiveRecently after going inactive.
        ///
        void Update( AtZeroThrust atZeroThrust,
                     HamJet::Types::HJTypes::TimeInterval delay,
                     HamJet::Types::HJTypes::TimeInterval grace );

        /// Get whether the Zero Thrust Electric Stop feature is currently Active
        /// (ie, should the Electric Machine be stopped)
        /// It will be active when passed AtZeroThrust::Yes for the duration of the delay.
        /// It will immediately become not Active when passed NotApplicable, No, or FeedbackOnly.
        /// OutputOnly is a special case where it is not sufficient to make it Active, but will
        /// remain active (ie, the Feedback is only taken into account to enter ZTES, a disturbance of the feedback
        /// will not exit ZTES).
        ///
        bool IsActive() const { return _stopped; }

        /// Get whether it is active now, or has been active recently
        ///
        bool HasBeenActiveRecently() const { return IsActive() || _recentlyActiveTimer.IsActive(); }

        /// Get the time remaining before becoming active, in milliseconds.
        /// Returns nullopt if it's not currently counting down
        std::optional<uint32_t> TimeRemaining() const
        {
            if ( _delayTimer.IsActive() )
            {
                return _delayTimer.Remaining();
            }
            else
            {
                return std::nullopt;
            }
        }

    private:
        bool _stopped;
        HamJet::RTE::Timing::ExpiryTimer _delayTimer;
        HamJet::RTE::Timing::ExpiryTimer _recentlyActiveTimer;
    };
}