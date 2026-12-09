#pragma once

#include "HJTypes/Types.h"

namespace HamJet::Models::System
{

/// Enum to indicate the current status of the Source
/// Definition of Status = "the situation at a particular time during a process"
enum class SourceStatus : uint8_t
{
    OK = 0,
    NeverRedundant,
    LostRedundancy,
    NeverFunctional,
    LostFunctionality,
    Disabled,
    Error
};

/// All the things that can happen on a call to Update or Tick
/// Definition of Event = "a thing that happens or takes place, especially one of importance"
struct SourceEvents
{
    // Always start with SourceEvents flags all false
    bool LatchedSourceUpdated = false;
    bool DeputySourceUpdated = false;
    bool LatchedSourceExpired = false;
    bool DeputySourceExpired = false;
    bool LatchedSourceInvalidated = false;
    bool DeputySourceInvalidated = false;

    SourceEvents operator|( const SourceEvents& other )
    {
        SourceEvents merged;

        merged.LatchedSourceUpdated = this->LatchedSourceUpdated || other.LatchedSourceUpdated;
        merged.DeputySourceUpdated = this->DeputySourceUpdated || other.DeputySourceUpdated;
        merged.LatchedSourceExpired = this->LatchedSourceExpired || other.LatchedSourceExpired;
        merged.DeputySourceExpired = this->DeputySourceExpired || other.DeputySourceExpired;
        merged.LatchedSourceInvalidated = this->LatchedSourceInvalidated || other.LatchedSourceInvalidated;
        merged.DeputySourceInvalidated = this->DeputySourceInvalidated || other.DeputySourceInvalidated;

        return merged;
    }
};

HamJet::Types::HJTypes::FailureCode ToFailureCode( SourceStatus status );

}
