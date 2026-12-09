/// ControlSync Client for anything that needs to be synchronised to Control Sync messages.
///
/// Runs a periodic Timer that provides regular app-wide Triggers that will gradually be synchronised to incoming message
/// events (Control Sync message reception).
/// Once synchronised, the Triggers should stay regular and on-time in the absence of several synchronising messages.
///
/// There are 2 basic types of Sync that alternate: Input; and Demand.
/// The full chain is: Input -> Demand -> Output -> Feedback.
/// But that would take 4 cycles which is too slow. So we group Input and Feedback so that Demands can be calculated from
/// the desired position vs the current one; and we generate and send Outputs directly on receipt of Demands. I.e.:
/// Input + (existing) Feedback = > Demand + Output = > Input + Feedback => etc.
///


#pragma once

// Includes
#include "HamRTime/Timing/SynchronisingTimer.h"


// Types

namespace AVX3
{
    class ControlSyncClient
    {
    public:

        /// Call this function when a valid Control Sync message is received from the appropriate Leader.
        /// Each Node App decides for itself what type of Control Sync message to use; and what makes a Leader the appropriate one.
        ///
        static void Synchronise( uint_fast8_t syncCount );

        static uint_fast8_t Count() { return _count; }

    private:
        // Private, deleted constructor and destructor as this is a static class
        ControlSyncClient() = delete;
        ~ControlSyncClient() = delete;

        // If this ever needs to be different, I suggest making this class a Highlander and passing it into a constructor...
        static constexpr uint32_t _SyncPeriod = 50;
        // Divide the Count evenly over a 1 s period.
        // E.g. for 20 x 50 ms chunks, 'Count' goes from 0-19
        static constexpr uint32_t _MaxCount = ( 1000 / _SyncPeriod ) - 1;

        static HamJet::RTE::Timing::SynchronisingTimer _syncTimer;
        static const HamJet::RTE::Patterns::Function<void> _Callback;
        static uint8_t _count;

        static void TimerCallback();

        /// There are 2 basic types of Sync that alternate: Input; and Demand.
        /// The full chain is: Input -> Demand -> Output -> Feedback.
        /// But that would take 4 cycles which is too slow. So we group Input and Feedback so that Demands can be calculated from
        /// the desired position vs the current one; and we generate and send Outputs directly on receipt of Demands. I.e.:
        /// Input & (existing) Feedback => Demand + Output => Input & Feedback => etc.
        ///
        /// @attribute Trigger(SyncDemandAndOutput, Function)
        static void SyncDemandAndOutput();

        /// There are 2 basic types of Sync that alternate: Input; and Demand.
        /// The full chain is: Input -> Demand -> Output -> Feedback.
        /// But that would take 4 cycles which is too slow. So we group Input and Feedback so that Demands can be calculated from
        /// the desired position vs the current one; and we generate and send Outputs directly on receipt of Demands. I.e.:
        /// Input & (existing) Feedback => Demand + Output => Input & Feedback => etc.
        ///
        /// @attribute Trigger(SyncInputAndFeedback, Function)
        static void SyncInputAndFeedback();

    };

}
// namespace AVX3
