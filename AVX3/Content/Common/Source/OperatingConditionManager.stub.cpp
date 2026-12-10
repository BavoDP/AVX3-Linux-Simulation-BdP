/// Manages the Operating Condition of a node.
///
/// @file OperatingConditionManager.cpp
/// @date 16/09/2016
///

// Includes
#include "OperatingConditionManager.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Types;

namespace AVX3
{
    // Class Implementation
    void OperatingConditionManager::Init()
    {
    }

    void OperatingConditionManager::HardwareInitialised()
    {
    }

    void OperatingConditionManager::FunctionsInitialised()
    {
    }

    void OperatingConditionManager::HandleCriticalFault()
    {
    }

    void OperatingConditionManager::HandleCriticalFaultsHealed()
    {
    }

    void OperatingConditionManager::HandleNonCriticalFault()
    {
    }

    void OperatingConditionManager::HandleNonCriticalFaultsHealed()
    {
    }

    void OperatingConditionManager::HandleCommsEstablished()
    {
    }

    void OperatingConditionManager::HandleCommsLost()
    {
    }

    void OperatingConditionManager::HandleLeadershipEstablished()
    {
    }

    void OperatingConditionManager::HandleAllMembersLostTrust()
    {
    }

    void OperatingConditionManager::HandleStoppedActive()
    {
    }

    void OperatingConditionManager::HandleStoppedCancelled()
    {
    }

    AVX3Types::OperatingCondition OperatingConditionManager::OperatingCondition()
    {
        return AVX3Types::OperatingCondition::NonFunctional;
    }

    OperatingConditionSTM::State OperatingConditionManager::OperatingConditionState()
    {
        return OperatingConditionSTM::State::Invalid;
    }


    bool OperatingConditionManager::IsOperational()
    {
        return false;
    }

} // namespace AVX3
