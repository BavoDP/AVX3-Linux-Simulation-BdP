/// A lot simpler than the other PowerModeSTMs, manages only the fault response.
/// In the absence of Faults, this STM would be equivalent to always being in Electric:
/// we only ever return Electric or Failsafe as the power mode, although we do model more
/// states internally to assist with detecting when we need to go to failsafe.
///

#pragma once

#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HamRTime/Diagnostics/Debug.h"

namespace AVX3
{
    class ElectricOnlyPowerModeSTM
    {
    public:
        using PowerMode = HamJet::Types::AVX3Types::PropulsionLinePowerMode;

        bool CanDriveElectricMachine() const
        {
            return ( _state != State::Failsafe );
        }

        PowerMode Mode() const
        {
            // We return Elecric for ALL states apart from Failsafe. This is analagous to the Diesel-Only Output Controller -
            // we don't have different modes to transition between, so we're either in Electric, or something is wrong and we're in Failsafe.
            return ( _state == State::Failsafe ) ?
                PowerMode::Failsafe :
                PowerMode::Electric;
        }

        // These events should be called in the same order (or not) as they are declared to proceed through multiple states in one step.
        // If they are not, it may take multiple steps to proceed through the state transitions, which is probably not a big deal.
        // This could be wrapped up into a single Update function with multiple arguments, however it's easier to read and write test cases
        // with single event handlers, as irrelevant combinations of criteria do not need to be tested.

        void ModeOutputIsRPM()
        {
            if ( _state == State::Off || _state == State::DisengagingRPMMode )
            {
                _state = State::EngagingRPMMode;
            }
        }

        void ModeOutputIsNotRPM()
        {
            if ( _state == State::InRPMMode || _state == State::EngagingRPMMode )
            {
                _state = State::DisengagingRPMMode;
            }
        }

        // Electric Machine In Local is not its own event trigger. It only matters when checking whether the Mode Feedback is or is not RPM.
        // If we are in local, do not treat the Mode Feedback following up as us successfully controlling it.
        void ModeFeedbackIsRPM( bool electricMachineInLocal )
        {
            if ( electricMachineInLocal )
            {
                return;
            }
            if ( _state == State::Off )
            {
                // This is unexpected - go to failsafe
                _state = State::Failsafe;
            }
            else if ( _state == State::EngagingRPMMode )
            {
                _state = State::InRPMMode;
            }
            // else:
            // - DisengagingElectric: continue to wait for Disengagement
            // - Electric: all is good!
            // - Failsafe: wait for the criteria to exit Failsafe are met
        }

        // If we are successfully driving the Electric Machine in Electric, and then the Mode Feedback is not RPM, it means the
        // Electric Machine has "dropped out", and we go to Failsafe to force an Emergency Disengage.
        // If the EM is In Local, we may get accurate mode feedback, or we may just get feedback saying it is Off even when running -
        // this is the case on the EVM Danfoss system at least.
        // In either case, we go back to the "Engaging RPM Mode" state, so that we keep on driving the Electric Machine instead.
        // Note that we detect EM Stopped in Local in the ElectricOnlyOutputController based on seeing the jet shaft stop, so it
        // doesn't really matter what the mode feedback is in local.
        // Once the EM exits Local, we will go back to Electric once the Mode Feedback follows up.
        // At all other times, the Electric Machine being In Local has no bearing on our Power Mode.
        //
        void ModeFeedbackIsNotRPM( bool electricMachineInLocal )
        {
            if ( _state == State::InRPMMode )
            {
                _state = electricMachineInLocal ? State::EngagingRPMMode : State::Failsafe;
            }
            else if ( _state == State::DisengagingRPMMode )
            {
                _state = State::Off;
            }
            // else:
            // - EngagingElectric: continue to wait for Engagement
            // - Off: all is good!
            // - Failsafe: wait for the criteria to exit Failsafe are met
        }

        void JetShaftIsStopped()
        {
            if ( _state == State::Failsafe )
            {
                _state = State::Off;
                //_state = State::RPMModeUnavailable;
            }
        }

    private:
        enum class State
        {
            Off,
            EngagingRPMMode,
            InRPMMode,
            DisengagingRPMMode,
            Failsafe
        };
        State _state = State::Off;
    };
}