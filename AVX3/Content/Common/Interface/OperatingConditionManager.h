/// Manages the Operating Condition of a node.
///
/// The operating condition describes the state of a node and effects
/// what the node is both capable of and permitted to do. It is used to
/// drive a lot of other processes including the leader-member model,
/// unit indication and creating and actioning external requests.
///

#pragma once

//Includes
#include "OperatingConditionSTM.h"

#include "AVX3Types/Types.h"

namespace AVX3
{
    class OperatingConditionManager
    {
    public:
        static void Init();

        /// Accessor of the current Operating Condition translated into an AVX3 Operating Condition Type
        ///
        /// @return  The current operating condition as an AVX3 Operating Condition Type
        ///
        static HamJet::Types::AVX3Types::OperatingCondition OperatingCondition();

        /// Accessor of the current Operating Condition as an OperatingConditionSTM State
        ///
        /// @return  The current operating condition as an AVX3 OperatingConditionSTM State
        ///
        static OperatingConditionSTM::State OperatingConditionState();

        /// Is the current Operating Condition a sub-state of Operational?
        ///
        /// @return  True if the current Operating Condition is a sub-state of Operational
        ///
        static bool IsOperational();

        /// State transitional events

        /// Notify once the hardware has been initialised.
        ///
        static void HardwareInitialised();

        /// Notify once the functions of the node have been initialised.
        ///
        static void FunctionsInitialised();

        /// @attribute Handler(CriticalFault, Function)
        ///
        static void HandleCriticalFault();

        /// @attribute Handler(CriticalFaultsHealed, Function)
        ///
        static void HandleCriticalFaultsHealed();

        /// @attribute Handler(NonCriticalFault, Function)
        ///
        static void HandleNonCriticalFault();

        /// @attribute Handler(NonCriticalFaultsHealed, Function)
        ///
        static void HandleNonCriticalFaultsHealed();

        /// @attribute Handler(CommsEstablished, Function)
        ///
        static void HandleCommsEstablished();

        /// @attribute Handler(CommsLost, Function)
        ///
        static void HandleCommsLost();

        /// @attribute Handler(MembershipEstablished, Function)
        ///
        static void HandleMembershipEstablished();

        /// Note this is a _following_ node event that occurs when the leader goes missing
        /// @attribute Handler(LeaderMissing, Function)
        ///
        static void HandleLeaderMissing();

        /// @attribute Handler(StoppedActive, Function)
        ///
        static void HandleStoppedActive();

        /// @attribute Handler(StoppedCancelled, Function)
        ///
        static void HandleStoppedCancelled();

        /// NEVER called for non-Leader Node Apps.
        /// @attribute Handler(LeadershipEstablished, Function)
        ///
        static void HandleLeadershipEstablished();

        /// NEVER called for non-Leader Node Apps.
        /// @attribute Handler(AllMembersLostTrust, Function)
        ///
        static void HandleAllMembersLostTrust();

    private:
        /// Private constructor as this is a static class
        OperatingConditionManager() {}

        static OperatingConditionSTM _operatingConditionSTM;

        // Turn on/off trace messages for this class
        static constexpr bool _Trace = false;

    };

}
