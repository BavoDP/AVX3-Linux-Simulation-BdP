/// ControlModeSTM state machine implementation.  Implements all
/// of the transitions and state changes for this state machine.


///


/// Automagically generated - Do not edit!


///


/// Generator:


///     BuildTools/CodeGen/FSMGen/Source/FSMGen.py


/// XML Model:


///     BuildTools/CodeGen/FSMGen/Source/FSMModel.py


/// Generator Command Line:


///     -m ControlModeSTM -Dpower_2_states=1 -o Source/Generated/BaseControlModeSTM.cpp -t ../../BuildTools/CodeGen/FSMGen/Templates/FlatFSM.cpp.tmpl Source/ControlModeSTM.mdxml


///


/// $generated


///


//Includes


#include <stdint.h>
#include "BaseControlModeSTM.h"
// Defines


namespace AVX3 {
    // Types


    // External data


    // Local data


    // Constant data


    // Global data


    // Macros


    // External Functions


    // Local Functions


    void BaseControlModeSTM::ThreeAxisControlSetInControl()

    {
        if (InStandard())

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else if (InStandardThrustVector() && (IsLeading()))

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else if (InHeadingAndVelocity())

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::StandardControlSetInControl()

    {
        if (InThreeAxisThrustHolding() && (IsLeading()))

        {
            SetState(State::StandardThrustManoeuvringWithNonZeroInput);
        }
        else if (InThreeAxisExternal() && (IsLeading()))

        {
            SetState(State::StandardThrustManoeuvringWithNonZeroInput);
        }
        else if (InThreeAxis())

        {
            SetState(State::StandardThrustManoeuvringWithNonZeroInput);
        }
        else if (InThreeAxisThrustVector() && (IsLeading()))

        {
            SetState(State::StandardThrustManoeuvringWithNonZeroInput);
        }
        else if (InHeadingAndVelocity())

        {
            SetState(State::StandardThrustManoeuvringWithNonZeroInput);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::InControlSetTakeControlButtonPress()

    {
        if (InThreeAxisThrustHolding() && (IsLeading()))

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else if (InThreeAxisThrustVector() && (IsLeading()))

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else if (InThreeAxisExternal() && (IsLeading()))

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::HoldButtonPress()

    {
        if (_state == State::StationKeepingWithNonZeroInput && (IsLeading()))

        {
            SetVelocityHoldingExitToStationKeeping();
            SetState(State::VelocityHoldWaitingForZeroInput);
        }
        else if (_state == State::VirtualAnchorWithNonZeroInput && (IsLeading()))

        {
            SetVelocityHoldingExitToVirtualAnchor();
            SetState(State::VelocityHoldWaitingForZeroInput);
        }
        else if (_state == State::ThreeAxisThrustManoeuvringWithNonZeroInput && (IsLeading()))

        {
            if (StandardControlCriteriaIsMet())
            {
                SetState(State::ThreeAxisThrustHoldingWaitingForZeroInput);
            }
            else
            {
                NotifyThreeAxisThrustHoldingDenied();
                SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
            }
        }
        else if (InThreeAxisThrustHolding() && (IsLeading()))

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else if (InVelocityHolding() && (IsLeading()))

        {
            if (VelocityHoldingExitToStationKeeping())
            {
                SetState(State::StationKeepingWithNonZeroInput);
            }
            else
            {
                if (VelocityHoldingExitToVirtualAnchor())
                {
                    SetState(State::VirtualAnchorWithNonZeroInput);
                }
                else
                {
                    SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
                }
            }
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::VirtualAnchorButtonPress()

    {
        if (_state == State::ThreeAxisThrustManoeuvringWithNonZeroInput)

        {
            NotifyVirtualAnchorDenied();
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else if (_state == State::StationKeepingWithNonZeroInput && (IsLeading()))

        {
            SetState(State::VirtualAnchorWithNonZeroInput);
        }
        else if (_state == State::StationKeepingWithZeroInput && (IsLeading()))

        {
            SetState(State::VirtualAnchorWithZeroInput);
        }
        else if (_state == State::StationKeepingHolding && (IsLeading()))

        {
            SetState(State::VirtualAnchorHolding);
        }
        else if (_state == State::ThreeAxisThrustManoeuvringWithZeroInput && (IsLeading()))

        {
            if (AdvancedControlCriteriaIsMet() && AutoTuneHasCompleted())
            {
                SetState(State::VirtualAnchorWithNonZeroInput);
            }
            else
            {
                NotifyVirtualAnchorDenied();
                SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
            }
        }
        else if (InVirtualAnchor() && (IsLeading()))

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::StationKeepingButtonPress()

    {
        if (_state == State::ThreeAxisThrustManoeuvringWithNonZeroInput)

        {
            NotifyStationKeepingDenied();
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else if (_state == State::VirtualAnchorWithZeroInput && (IsLeading()))

        {
            SetState(State::StationKeepingWithZeroInput);
        }
        else if (_state == State::VirtualAnchorWithNonZeroInput && (IsLeading()))

        {
            SetState(State::StationKeepingWithNonZeroInput);
        }
        else if (_state == State::VirtualAnchorHolding && (IsLeading()))

        {
            SetState(State::StationKeepingHolding);
        }
        else if (_state == State::ThreeAxisThrustManoeuvringWithZeroInput && (IsLeading()))

        {
            if (AdvancedControlCriteriaIsMet() && AutoTuneHasCompleted())
            {
                SetState(State::StationKeepingWithNonZeroInput);
            }
            else
            {
                NotifyStationKeepingDenied();
                SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
            }
        }
        else if (InStationKeeping() && (IsLeading()))

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::InputReturnedToZero()

    {
        if (_state == State::HeadingAndVelocityHoldingZeroThrust && (AdvancedControlCriteriaIsMet() && AutoTuneHasCompleted()))

        {
            SetState(State::HeadingAndVelocityManoeuvring);
        }
        else if (_state == State::StabilisedHelmWithZeroHelmInput)

        {
            SetState(State::StabilisedHelmWithZeroInput);
        }
        else if (_state == State::StabilisedHelmTransitingWithNonZeroInput)

        {
            SetState(State::StabilisedHelmTransitingWithZeroInput);
        }
        else if (_state == State::StandardThrustManoeuvringWithNonZeroInput)

        {
            SetState(State::StandardThrustManoeuvringWithZeroInput);
        }
        else if (_state == State::StabilisedHelmWithNonZeroInput)

        {
            SetState(State::StabilisedHelmWithZeroInput);
        }
        else if (_state == State::ThreeAxisExternalWaitingForZeroInput)

        {
            SetState(State::FollowingThreeAxisExternalInput);
        }
        else if (_state == State::AdvancedControlExternalWaitingForZeroInput)

        {
            SetState(State::FollowingAdvancedControlExternalInput);
        }
        else if (_state == State::ThreeAxisThrustManoeuvringWithNonZeroInput)

        {
            SetState(State::ThreeAxisThrustManoeuvringWithZeroInput);
        }
        else if (_state == State::VelocityHoldWaitingForZeroInput)

        {
            SetState(State::HoldingVelocity);
        }
        else if (_state == State::VirtualAnchorWithNonZeroInput)

        {
            SetState(State::VirtualAnchorWithZeroInput);
        }
        else if (_state == State::StationKeepingWithNonZeroInput)

        {
            SetState(State::StationKeepingWithZeroInput);
        }
        else if (_state == State::ThreeAxisThrustHoldingWaitingForZeroInput)

        {
            SetState(State::ThreeAxisThrustHoldingWithZeroInput);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::InputMovedToNonZero()

    {
        if (_state == State::StandardThrustManoeuvringWithZeroInput)

        {
            SetState(State::StandardThrustManoeuvringWithNonZeroInput);
        }
        else if (_state == State::FollowingThreeAxisExternalInput && (IsLeading()))

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else if (_state == State::FollowingAdvancedControlExternalInput && (IsLeading()))

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else if (_state == State::ThreeAxisThrustManoeuvringWithZeroInput)

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else if (_state == State::HoldingVelocity && (IsLeading()))

        {
            if (VelocityHoldingExitToStationKeeping())
            {
                SetState(State::StationKeepingWithNonZeroInput);
            }
            else
            {
                if (VelocityHoldingExitToVirtualAnchor())
                {
                    SetState(State::VirtualAnchorWithNonZeroInput);
                }
                else
                {
                    SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
                }
            }
        }
        else if (_state == State::StationKeepingHolding && (IsLeading()))

        {
            SetState(State::StationKeepingWithNonZeroInput);
        }
        else if (_state == State::VirtualAnchorHolding && (IsLeading()))

        {
            SetState(State::VirtualAnchorWithNonZeroInput);
        }
        else if (_state == State::VirtualAnchorWithZeroInput)

        {
            SetState(State::VirtualAnchorWithNonZeroInput);
        }
        else if (_state == State::StationKeepingWithZeroInput)

        {
            SetState(State::StationKeepingWithNonZeroInput);
        }
        else if (_state == State::ThreeAxisThrustHoldingWithZeroInput && (IsLeading()))

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::StandardControlCriteriaIsNoLongerMet()

    {
        if (InThreeAxisThrustHolding() && (IsLeading()))

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else if (InThreeAxisThrustVector() && (IsLeading()))

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else if (InThreeAxisExternal() && (IsLeading()))

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::Timeout()

    {
        if (_state == State::StabilisedHelmTransitingWithZeroInput && (IsLeading()))

        {
            SetState(State::StabilisedHelmHolding);
        }
        else if (_state == State::StabilisedHelmWithZeroHelmInput && (IsLeading()))

        {
            SetState(State::StabilisedHelmTransitingWithNonZeroInput);
        }
        else if (_state == State::StabilisedHelmWithZeroInput && (IsLeading()))

        {
            SetState(State::StabilisedHelmHolding);
        }
        else if (_state == State::StationKeepingWithZeroInput && (IsLeading()))

        {
            SetState(State::StationKeepingHolding);
        }
        else if (_state == State::VirtualAnchorWithZeroInput && (IsLeading()))

        {
            SetState(State::VirtualAnchorHolding);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::EnterAdvancedControlExternalMode()

    {
        if (_state == State::ThreeAxisThrustManoeuvringWithZeroInput && (AdvancedControlCriteriaIsMet() && IsLeading()))

        {
            SetState(State::AdvancedControlExternalWaitingForZeroInput);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::ExitAdvancedControlExternalMode()

    {
        if (InAdvancedControlExternal() && (IsLeading()))

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::SystemNotOverridden()

    {
        if (InAdvancedControlExternal() && (IsLeading()))

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else if (InThreeAxisExternal() && (IsLeading()))

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::AdvancedControlCriteriaIsNoLongerMet()

    {
        if (_state == State::HeadingAndVelocityManoeuvring)

        {
            SetState(State::HeadingAndVelocityHoldingZeroThrust);
        }
        else if (InThreeAxisThrustVector() && (IsLeading()))

        {
            NotifyJETanchorAlarm();
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::EnterThreeAxisExternalMode()

    {
        if (_state == State::ThreeAxisThrustManoeuvringWithZeroInput && (IsLeading() && StandardControlCriteriaIsMet()))

        {
            SetState(State::ThreeAxisExternalWaitingForZeroInput);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::ExitThrustExternalMode()

    {
        if (InThreeAxisExternal() && (IsLeading()))

        {
            SetState(State::ThreeAxisThrustManoeuvringWithNonZeroInput);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::StabilisedHelmButtonPress()

    {
        if (_state == State::StandardThrustManoeuvringWithZeroInput && (IsLeading()))

        {
            if (AdvancedControlCriteriaIsMet() && AutoTuneHasCompleted())
            {
                SetState(State::StabilisedHelmWithNonZeroInput);
            }
            else
            {
                SetState(State::StandardThrustManoeuvringWithNonZeroInput);
            }
        }
        else if (InStabilisedHelm() && (IsLeading()))

        {
            SetState(State::StandardThrustManoeuvringWithNonZeroInput);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::HelmInputReturnedToZero()

    {
        if (_state == State::StabilisedHelmWithNonZeroInput)

        {
            SetState(State::StabilisedHelmWithZeroHelmInput);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::HelmInputMovedToNonZero()

    {
        if (_state == State::StabilisedHelmWithZeroHelmInput)

        {
            SetState(State::StabilisedHelmWithNonZeroInput);
        }
        else if (_state == State::StabilisedHelmHolding && (IsLeading()))

        {
            SetState(State::StabilisedHelmWithNonZeroInput);
        }
        else if (_state == State::StabilisedHelmWithZeroInput)

        {
            SetState(State::StabilisedHelmWithNonZeroInput);
        }
        else if (InStabilisedHelmTransiting() && (IsLeading()))

        {
            SetState(State::StabilisedHelmWithNonZeroInput);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::TransitingInputMovedToNonZero()

    {
        if (_state == State::StabilisedHelmTransitingWithZeroInput)

        {
            SetState(State::StabilisedHelmTransitingWithNonZeroInput);
        }
        else if (_state == State::StabilisedHelmWithZeroInput)

        {
            SetState(State::StabilisedHelmWithZeroHelmInput);
        }
        else if (_state == State::StabilisedHelmHolding && (IsLeading()))

        {
            SetState(State::StabilisedHelmTransitingWithNonZeroInput);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::VesselIsStationary()

    {
        if (_state == State::StabilisedHelmTransitingWithZeroInput && (IsLeading()))

        {
            SetState(State::StabilisedHelmHolding);
        }
        else if (_state == State::StationKeepingWithZeroInput && (IsLeading()))

        {
            SetState(State::StationKeepingHolding);
        }
        else if (_state == State::VirtualAnchorWithZeroInput && (IsLeading()))

        {
            SetState(State::VirtualAnchorHolding);
        }
        else if (_state == State::StabilisedHelmWithZeroInput && (IsLeading()))

        {
            SetState(State::StabilisedHelmHolding);
        }
        else
        {
            // In some other state


        }
    }
    void BaseControlModeSTM::NavigationControlSetInControl()

    {
        if (InControlModeSTM())

        {
            if (AdvancedControlCriteriaIsMet() && AutoTuneHasCompleted())
            {
                SetState(State::HeadingAndVelocityManoeuvring);
            }
            else
            {
                SetState(State::HeadingAndVelocityHoldingZeroThrust);
            }
        }
        else
        {
            // In some other state


        }
    }
    /// Returns true if the given state is a substate of the Control Mode STM region


    bool BaseControlModeSTM::SubstateOfControlModeSTM(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::StabilisedHelmWithNonZeroInput)
        | static_cast<uint32_t>(State::StabilisedHelmWithZeroInput)
        | static_cast<uint32_t>(State::StabilisedHelmWithZeroHelmInput)
        | static_cast<uint32_t>(State::StabilisedHelmHolding)
        | static_cast<uint32_t>(State::StabilisedHelmTransitingWithNonZeroInput)
        | static_cast<uint32_t>(State::StabilisedHelmTransitingWithZeroInput)
        | static_cast<uint32_t>(State::VelocityHoldWaitingForZeroInput)
        | static_cast<uint32_t>(State::HoldingVelocity)
        | static_cast<uint32_t>(State::VirtualAnchorWithNonZeroInput)
        | static_cast<uint32_t>(State::VirtualAnchorWithZeroInput)
        | static_cast<uint32_t>(State::VirtualAnchorHolding)
        | static_cast<uint32_t>(State::AdvancedControlExternalWaitingForZeroInput)
        | static_cast<uint32_t>(State::FollowingAdvancedControlExternalInput)
        | static_cast<uint32_t>(State::StationKeepingWithNonZeroInput)
        | static_cast<uint32_t>(State::StationKeepingWithZeroInput)
        | static_cast<uint32_t>(State::StationKeepingHolding)
        | static_cast<uint32_t>(State::HeadingAndVelocityManoeuvring)
        | static_cast<uint32_t>(State::HeadingAndVelocityHoldingZeroThrust)
        | static_cast<uint32_t>(State::StandardThrustManoeuvringWithNonZeroInput)
        | static_cast<uint32_t>(State::StandardThrustManoeuvringWithZeroInput)
        | static_cast<uint32_t>(State::FollowingThreeAxisExternalInput)
        | static_cast<uint32_t>(State::ThreeAxisExternalWaitingForZeroInput)
        | static_cast<uint32_t>(State::ThreeAxisThrustManoeuvringWithNonZeroInput)
        | static_cast<uint32_t>(State::ThreeAxisThrustManoeuvringWithZeroInput)
        | static_cast<uint32_t>(State::ThreeAxisThrustHoldingWithZeroInput)
        | static_cast<uint32_t>(State::ThreeAxisThrustHoldingWaitingForZeroInput)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Control Mode STM region


    bool BaseControlModeSTM::InControlModeSTM() const
    {
        return SubstateOfControlModeSTM(_state);
    }
    /// Returns true if the given state is a substate of the Thrust Vector region


    bool BaseControlModeSTM::SubstateOfThrustVector(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::StabilisedHelmWithNonZeroInput)
        | static_cast<uint32_t>(State::StabilisedHelmWithZeroInput)
        | static_cast<uint32_t>(State::StabilisedHelmWithZeroHelmInput)
        | static_cast<uint32_t>(State::StabilisedHelmHolding)
        | static_cast<uint32_t>(State::StabilisedHelmTransitingWithNonZeroInput)
        | static_cast<uint32_t>(State::StabilisedHelmTransitingWithZeroInput)
        | static_cast<uint32_t>(State::VelocityHoldWaitingForZeroInput)
        | static_cast<uint32_t>(State::HoldingVelocity)
        | static_cast<uint32_t>(State::VirtualAnchorWithNonZeroInput)
        | static_cast<uint32_t>(State::VirtualAnchorWithZeroInput)
        | static_cast<uint32_t>(State::VirtualAnchorHolding)
        | static_cast<uint32_t>(State::AdvancedControlExternalWaitingForZeroInput)
        | static_cast<uint32_t>(State::FollowingAdvancedControlExternalInput)
        | static_cast<uint32_t>(State::StationKeepingWithNonZeroInput)
        | static_cast<uint32_t>(State::StationKeepingWithZeroInput)
        | static_cast<uint32_t>(State::StationKeepingHolding)
        | static_cast<uint32_t>(State::HeadingAndVelocityManoeuvring)
        | static_cast<uint32_t>(State::HeadingAndVelocityHoldingZeroThrust)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Thrust Vector region


    bool BaseControlModeSTM::InThrustVector() const
    {
        return SubstateOfThrustVector(_state);
    }
    /// Returns true if the given state is a substate of the Standard Thrust Vector region


    bool BaseControlModeSTM::SubstateOfStandardThrustVector(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::StabilisedHelmWithNonZeroInput)
        | static_cast<uint32_t>(State::StabilisedHelmWithZeroInput)
        | static_cast<uint32_t>(State::StabilisedHelmWithZeroHelmInput)
        | static_cast<uint32_t>(State::StabilisedHelmHolding)
        | static_cast<uint32_t>(State::StabilisedHelmTransitingWithNonZeroInput)
        | static_cast<uint32_t>(State::StabilisedHelmTransitingWithZeroInput)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Standard Thrust Vector region


    bool BaseControlModeSTM::InStandardThrustVector() const
    {
        return SubstateOfStandardThrustVector(_state);
    }
    /// Returns true if the given state is a substate of the Stabilised Helm region


    bool BaseControlModeSTM::SubstateOfStabilisedHelm(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::StabilisedHelmWithNonZeroInput)
        | static_cast<uint32_t>(State::StabilisedHelmWithZeroInput)
        | static_cast<uint32_t>(State::StabilisedHelmWithZeroHelmInput)
        | static_cast<uint32_t>(State::StabilisedHelmHolding)
        | static_cast<uint32_t>(State::StabilisedHelmTransitingWithNonZeroInput)
        | static_cast<uint32_t>(State::StabilisedHelmTransitingWithZeroInput)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Stabilised Helm region


    bool BaseControlModeSTM::InStabilisedHelm() const
    {
        return SubstateOfStabilisedHelm(_state);
    }
    /// Returns true if the given state is a substate of the Stabilised Helm Manoeuvring region


    bool BaseControlModeSTM::SubstateOfStabilisedHelmManoeuvring(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::StabilisedHelmWithNonZeroInput)
        | static_cast<uint32_t>(State::StabilisedHelmWithZeroInput)
        | static_cast<uint32_t>(State::StabilisedHelmWithZeroHelmInput)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Stabilised Helm Manoeuvring region


    bool BaseControlModeSTM::InStabilisedHelmManoeuvring() const
    {
        return SubstateOfStabilisedHelmManoeuvring(_state);
    }
    /// Returns true if the given state is a substate of the Stabilised Helm Transiting region


    bool BaseControlModeSTM::SubstateOfStabilisedHelmTransiting(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::StabilisedHelmTransitingWithNonZeroInput)
        | static_cast<uint32_t>(State::StabilisedHelmTransitingWithZeroInput)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Stabilised Helm Transiting region


    bool BaseControlModeSTM::InStabilisedHelmTransiting() const
    {
        return SubstateOfStabilisedHelmTransiting(_state);
    }
    /// Returns true if the given state is a substate of the Three Axis Thrust Vector region


    bool BaseControlModeSTM::SubstateOfThreeAxisThrustVector(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::VelocityHoldWaitingForZeroInput)
        | static_cast<uint32_t>(State::HoldingVelocity)
        | static_cast<uint32_t>(State::VirtualAnchorWithNonZeroInput)
        | static_cast<uint32_t>(State::VirtualAnchorWithZeroInput)
        | static_cast<uint32_t>(State::VirtualAnchorHolding)
        | static_cast<uint32_t>(State::AdvancedControlExternalWaitingForZeroInput)
        | static_cast<uint32_t>(State::FollowingAdvancedControlExternalInput)
        | static_cast<uint32_t>(State::StationKeepingWithNonZeroInput)
        | static_cast<uint32_t>(State::StationKeepingWithZeroInput)
        | static_cast<uint32_t>(State::StationKeepingHolding)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Three Axis Thrust Vector region


    bool BaseControlModeSTM::InThreeAxisThrustVector() const
    {
        return SubstateOfThreeAxisThrustVector(_state);
    }
    /// Returns true if the given state is a substate of the Velocity region


    bool BaseControlModeSTM::SubstateOfVelocity(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::VelocityHoldWaitingForZeroInput)
        | static_cast<uint32_t>(State::HoldingVelocity)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Velocity region


    bool BaseControlModeSTM::InVelocity() const
    {
        return SubstateOfVelocity(_state);
    }
    /// Returns true if the given state is a substate of the Velocity Holding region


    bool BaseControlModeSTM::SubstateOfVelocityHolding(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::VelocityHoldWaitingForZeroInput)
        | static_cast<uint32_t>(State::HoldingVelocity)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Velocity Holding region


    bool BaseControlModeSTM::InVelocityHolding() const
    {
        return SubstateOfVelocityHolding(_state);
    }
    /// Returns true if the given state is a substate of the Virtual Anchor region


    bool BaseControlModeSTM::SubstateOfVirtualAnchor(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::VirtualAnchorWithNonZeroInput)
        | static_cast<uint32_t>(State::VirtualAnchorWithZeroInput)
        | static_cast<uint32_t>(State::VirtualAnchorHolding)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Virtual Anchor region


    bool BaseControlModeSTM::InVirtualAnchor() const
    {
        return SubstateOfVirtualAnchor(_state);
    }
    /// Returns true if the given state is a substate of the Virtual Anchor Manoeuvring region


    bool BaseControlModeSTM::SubstateOfVirtualAnchorManoeuvring(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::VirtualAnchorWithNonZeroInput)
        | static_cast<uint32_t>(State::VirtualAnchorWithZeroInput)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Virtual Anchor Manoeuvring region


    bool BaseControlModeSTM::InVirtualAnchorManoeuvring() const
    {
        return SubstateOfVirtualAnchorManoeuvring(_state);
    }
    /// Returns true if the given state is a substate of the Advanced Control External region


    bool BaseControlModeSTM::SubstateOfAdvancedControlExternal(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::AdvancedControlExternalWaitingForZeroInput)
        | static_cast<uint32_t>(State::FollowingAdvancedControlExternalInput)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Advanced Control External region


    bool BaseControlModeSTM::InAdvancedControlExternal() const
    {
        return SubstateOfAdvancedControlExternal(_state);
    }
    /// Returns true if the given state is a substate of the Station Keeping region


    bool BaseControlModeSTM::SubstateOfStationKeeping(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::StationKeepingWithNonZeroInput)
        | static_cast<uint32_t>(State::StationKeepingWithZeroInput)
        | static_cast<uint32_t>(State::StationKeepingHolding)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Station Keeping region


    bool BaseControlModeSTM::InStationKeeping() const
    {
        return SubstateOfStationKeeping(_state);
    }
    /// Returns true if the given state is a substate of the Station Keeping Manoeuvring region


    bool BaseControlModeSTM::SubstateOfStationKeepingManoeuvring(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::StationKeepingWithNonZeroInput)
        | static_cast<uint32_t>(State::StationKeepingWithZeroInput)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Station Keeping Manoeuvring region


    bool BaseControlModeSTM::InStationKeepingManoeuvring() const
    {
        return SubstateOfStationKeepingManoeuvring(_state);
    }
    /// Returns true if the given state is a substate of the Navigation Thrust Vector region


    bool BaseControlModeSTM::SubstateOfNavigationThrustVector(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::HeadingAndVelocityManoeuvring)
        | static_cast<uint32_t>(State::HeadingAndVelocityHoldingZeroThrust)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Navigation Thrust Vector region


    bool BaseControlModeSTM::InNavigationThrustVector() const
    {
        return SubstateOfNavigationThrustVector(_state);
    }
    /// Returns true if the given state is a substate of the Heading And Velocity region


    bool BaseControlModeSTM::SubstateOfHeadingAndVelocity(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::HeadingAndVelocityManoeuvring)
        | static_cast<uint32_t>(State::HeadingAndVelocityHoldingZeroThrust)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Heading And Velocity region


    bool BaseControlModeSTM::InHeadingAndVelocity() const
    {
        return SubstateOfHeadingAndVelocity(_state);
    }
    /// Returns true if the given state is a substate of the Direct Surface region


    bool BaseControlModeSTM::SubstateOfDirectSurface(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::StandardThrustManoeuvringWithNonZeroInput)
        | static_cast<uint32_t>(State::StandardThrustManoeuvringWithZeroInput)
        | static_cast<uint32_t>(State::FollowingThreeAxisExternalInput)
        | static_cast<uint32_t>(State::ThreeAxisExternalWaitingForZeroInput)
        | static_cast<uint32_t>(State::ThreeAxisThrustManoeuvringWithNonZeroInput)
        | static_cast<uint32_t>(State::ThreeAxisThrustManoeuvringWithZeroInput)
        | static_cast<uint32_t>(State::ThreeAxisThrustHoldingWithZeroInput)
        | static_cast<uint32_t>(State::ThreeAxisThrustHoldingWaitingForZeroInput)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Direct Surface region


    bool BaseControlModeSTM::InDirectSurface() const
    {
        return SubstateOfDirectSurface(_state);
    }
    /// Returns true if the given state is a substate of the Standard region


    bool BaseControlModeSTM::SubstateOfStandard(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::StandardThrustManoeuvringWithNonZeroInput)
        | static_cast<uint32_t>(State::StandardThrustManoeuvringWithZeroInput)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Standard region


    bool BaseControlModeSTM::InStandard() const
    {
        return SubstateOfStandard(_state);
    }
    /// Returns true if the given state is a substate of the Standard Thrust region


    bool BaseControlModeSTM::SubstateOfStandardThrust(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::StandardThrustManoeuvringWithNonZeroInput)
        | static_cast<uint32_t>(State::StandardThrustManoeuvringWithZeroInput)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Standard Thrust region


    bool BaseControlModeSTM::InStandardThrust() const
    {
        return SubstateOfStandardThrust(_state);
    }
    /// Returns true if the given state is a substate of the Standard Thrust Manoeuvring region


    bool BaseControlModeSTM::SubstateOfStandardThrustManoeuvring(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::StandardThrustManoeuvringWithNonZeroInput)
        | static_cast<uint32_t>(State::StandardThrustManoeuvringWithZeroInput)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Standard Thrust Manoeuvring region


    bool BaseControlModeSTM::InStandardThrustManoeuvring() const
    {
        return SubstateOfStandardThrustManoeuvring(_state);
    }
    /// Returns true if the given state is a substate of the Three Axis region


    bool BaseControlModeSTM::SubstateOfThreeAxis(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::FollowingThreeAxisExternalInput)
        | static_cast<uint32_t>(State::ThreeAxisExternalWaitingForZeroInput)
        | static_cast<uint32_t>(State::ThreeAxisThrustManoeuvringWithNonZeroInput)
        | static_cast<uint32_t>(State::ThreeAxisThrustManoeuvringWithZeroInput)
        | static_cast<uint32_t>(State::ThreeAxisThrustHoldingWithZeroInput)
        | static_cast<uint32_t>(State::ThreeAxisThrustHoldingWaitingForZeroInput)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Three Axis region


    bool BaseControlModeSTM::InThreeAxis() const
    {
        return SubstateOfThreeAxis(_state);
    }
    /// Returns true if the given state is a substate of the Three Axis External region


    bool BaseControlModeSTM::SubstateOfThreeAxisExternal(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::FollowingThreeAxisExternalInput)
        | static_cast<uint32_t>(State::ThreeAxisExternalWaitingForZeroInput)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Three Axis External region


    bool BaseControlModeSTM::InThreeAxisExternal() const
    {
        return SubstateOfThreeAxisExternal(_state);
    }
    /// Returns true if the given state is a substate of the Three Axis Thrust region


    bool BaseControlModeSTM::SubstateOfThreeAxisThrust(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::ThreeAxisThrustManoeuvringWithNonZeroInput)
        | static_cast<uint32_t>(State::ThreeAxisThrustManoeuvringWithZeroInput)
        | static_cast<uint32_t>(State::ThreeAxisThrustHoldingWithZeroInput)
        | static_cast<uint32_t>(State::ThreeAxisThrustHoldingWaitingForZeroInput)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Three Axis Thrust region


    bool BaseControlModeSTM::InThreeAxisThrust() const
    {
        return SubstateOfThreeAxisThrust(_state);
    }
    /// Returns true if the given state is a substate of the Three Axis Thrust Manoeuvring region


    bool BaseControlModeSTM::SubstateOfThreeAxisThrustManoeuvring(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::ThreeAxisThrustManoeuvringWithNonZeroInput)
        | static_cast<uint32_t>(State::ThreeAxisThrustManoeuvringWithZeroInput)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Three Axis Thrust Manoeuvring region


    bool BaseControlModeSTM::InThreeAxisThrustManoeuvring() const
    {
        return SubstateOfThreeAxisThrustManoeuvring(_state);
    }
    /// Returns true if the given state is a substate of the Three Axis Thrust Holding region


    bool BaseControlModeSTM::SubstateOfThreeAxisThrustHolding(State state) const
    {     // remove compiler warning for potentially unused variable


        (void)state;
        static const uint32_t mask =
        static_cast<uint32_t>(State::ThreeAxisThrustHoldingWithZeroInput)
        | static_cast<uint32_t>(State::ThreeAxisThrustHoldingWaitingForZeroInput)
        ;
        return (static_cast<uint32_t>(state) & mask) != 0;
    }
    /// Returns true if the current state is part of the Three Axis Thrust Holding region


    bool BaseControlModeSTM::InThreeAxisThrustHolding() const
    {
        return SubstateOfThreeAxisThrustHolding(_state);
    }
    /// Performs a state change by moving from the current state to the


    /// new given state.


    ///


    void BaseControlModeSTM::SetState(State state)
    {
        State previous = _state;
        ExitTo(state);
        _state = state;
        EnterFrom(previous);
        Changed(previous, state);
    }
    /// Performs any actions on exiting a state.


    void BaseControlModeSTM::ExitTo(State next)
    {
        // remove compiler warning for potentially unused variable


        (void)next;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::StabilisedHelmWithNonZeroInput:
            break;
        case State::StabilisedHelmWithZeroInput:
            break;
        case State::StabilisedHelmWithZeroHelmInput:
            break;
        case State::StabilisedHelmHolding:
            break;
        case State::StabilisedHelmTransitingWithNonZeroInput:
            break;
        case State::StabilisedHelmTransitingWithZeroInput:
            break;
        case State::VelocityHoldWaitingForZeroInput:
            break;
        case State::HoldingVelocity:
            break;
        case State::VirtualAnchorWithNonZeroInput:
            break;
        case State::VirtualAnchorWithZeroInput:
            break;
        case State::VirtualAnchorHolding:
            break;
        case State::AdvancedControlExternalWaitingForZeroInput:
            break;
        case State::FollowingAdvancedControlExternalInput:
            break;
        case State::StationKeepingWithNonZeroInput:
            break;
        case State::StationKeepingWithZeroInput:
            break;
        case State::StationKeepingHolding:
            break;
        case State::HeadingAndVelocityManoeuvring:
            break;
        case State::HeadingAndVelocityHoldingZeroThrust:
            break;
        case State::StandardThrustManoeuvringWithNonZeroInput:
            break;
        case State::StandardThrustManoeuvringWithZeroInput:
            break;
        case State::FollowingThreeAxisExternalInput:
            break;
        case State::ThreeAxisExternalWaitingForZeroInput:
            break;
        case State::ThreeAxisThrustManoeuvringWithNonZeroInput:
            break;
        case State::ThreeAxisThrustManoeuvringWithZeroInput:
            break;
        case State::ThreeAxisThrustHoldingWithZeroInput:
            break;
        case State::ThreeAxisThrustHoldingWaitingForZeroInput:
            break;
        case State::Invalid:
        default:
            break;
        }
        if (InVelocityHolding() && !SubstateOfVelocityHolding(next))
        {
            ClearVelocityHoldingExitMode();
        }
    }
    /// Performs any actions on entering a state


    void BaseControlModeSTM::EnterFrom(State previous)
    {
        // remove compiler warning for potentially unused variable


        (void)previous;
        // NOTE this switches on the CURRENT '_state'


        switch (_state)
        {
        case State::StabilisedHelmWithNonZeroInput:
            StopTimer();
            break;
        case State::StabilisedHelmWithZeroInput:
            StartTimer();
            break;
        case State::StabilisedHelmWithZeroHelmInput:
            StartTimer();
            break;
        case State::StabilisedHelmHolding:
            StopTimer();
            break;
        case State::StabilisedHelmTransitingWithNonZeroInput:
            StopTimer();
            break;
        case State::StabilisedHelmTransitingWithZeroInput:
            StartTimer();
            break;
        case State::VelocityHoldWaitingForZeroInput:
            break;
        case State::HoldingVelocity:
            break;
        case State::VirtualAnchorWithNonZeroInput:
            StopTimer();
            break;
        case State::VirtualAnchorWithZeroInput:
            StartTimer();
            break;
        case State::VirtualAnchorHolding:
            StopTimer();
            break;
        case State::AdvancedControlExternalWaitingForZeroInput:
            break;
        case State::FollowingAdvancedControlExternalInput:
            break;
        case State::StationKeepingWithNonZeroInput:
            StopTimer();
            break;
        case State::StationKeepingWithZeroInput:
            StartTimer();
            break;
        case State::StationKeepingHolding:
            StopTimer();
            break;
        case State::HeadingAndVelocityManoeuvring:
            break;
        case State::HeadingAndVelocityHoldingZeroThrust:
            break;
        case State::StandardThrustManoeuvringWithNonZeroInput:
            break;
        case State::StandardThrustManoeuvringWithZeroInput:
            break;
        case State::FollowingThreeAxisExternalInput:
            break;
        case State::ThreeAxisExternalWaitingForZeroInput:
            break;
        case State::ThreeAxisThrustManoeuvringWithNonZeroInput:
            break;
        case State::ThreeAxisThrustManoeuvringWithZeroInput:
            break;
        case State::ThreeAxisThrustHoldingWithZeroInput:
            break;
        case State::ThreeAxisThrustHoldingWaitingForZeroInput:
            break;
        case State::Invalid:
        default:
            break;
        }
    }
    /// Call to initialize the state machine including moving to the


    /// initial state.


    ///


    void BaseControlModeSTM::StartMachine()
    {
        _state = State::Invalid;
        SetState(State::StandardThrustManoeuvringWithNonZeroInput);
    }
}
