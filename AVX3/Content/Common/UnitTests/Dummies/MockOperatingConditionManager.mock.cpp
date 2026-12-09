/// Mock the Operating Condition Manager for Unit Tests.
/// Assumes ALWAYS Operational.
///

// Includes
#include "HamRTime/Diagnostics/Trace.h"

#include "OperatingConditionManager.h"


// Class Implementation
namespace AVX3
{

bool OperatingConditionManager::IsOperational()
{
    return true;
}

OperatingConditionSTM::State OperatingConditionManager::OperatingConditionState()
{
    return OperatingConditionSTM::State::FunctionalInitialisation;
};

HamJet::Types::AVX3Types::OperatingCondition OperatingConditionManager::OperatingCondition()
{
    return HamJet::Types::AVX3Types::OperatingCondition::FullyOperational;
}

} // namespace AVX3
