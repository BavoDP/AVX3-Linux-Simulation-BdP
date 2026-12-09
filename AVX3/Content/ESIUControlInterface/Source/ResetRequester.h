#pragma once

#include "HamRTime/Timing/ExpiryTimer.h"

namespace AVX3
{
    class ResetRequester
    {
    public:
        ResetRequester() = default;

        void RequestReset();
        void Tick();

        bool CommandReset() const
        {
            return _state == State::WritingRequest || _state == State::HoldingHigh;
        }

        void NotifyResetCommandWritten();

    private:
        // Resets follow a simple state machine. A request can only be started
        // if the state is NoRequest. Once a request is started, we wait for the reset command write
        // to be actioned, then we hold the request high for a period of time before
        // before clearing the request. After this, there is a standoff period before
        // we allow another request to start,
        enum class State : uint8_t
        {
            NoRequest,
            WritingRequest,
            HoldingHigh,
            Standoff
        };

        HamJet::RTE::Timing::ExpiryTimer _timer;
        State _state = State::NoRequest;

        // How long we have to hold the clear faults flag high for before resetting
        // to 0 - Agreed with AM@Danfoss via email that 1 s is sufficient
        static constexpr uint32_t _ResetFaultsRequestHighTime = 1000;

        // PENDING - Make a parameter
        static constexpr uint32_t _StandOffTime = 2000;
    };

}
