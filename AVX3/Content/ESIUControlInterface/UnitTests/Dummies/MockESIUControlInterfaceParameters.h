/// Mock the variables for ESIUControlInterfaceParameters.
///

#pragma once

// Includes
#include <stdint.h>
#include "HJTypes/Types.h"

namespace MockParameters
{
    extern HamJet::Types::HJTypes::TimeIntervalUltraHigh ElectricMachineModeChangeWaitTimeParam;
    extern HamJet::Types::HJTypes::TimeIntervalUltraHigh ElectricMachineRPMFollowUpWaitTimeParam;
    extern HamJet::Types::HJTypes::TimeIntervalHighShortFine ElectricalSystemModeCommandAcknowledgeWaitTimeParam;
    extern HamJet::Types::HJTypes::TimeIntervalVeryHighShortFine ElectricalSystemModeCommandCompletionWaitTimeParam;
    extern HamJet::Types::HJTypes::TimeIntervalVeryHighShortFine ElectricalSystemModeCommandAllowedTimeoutParam;
    extern bool ElectricMachineInvertRotationSenseParam;
}
