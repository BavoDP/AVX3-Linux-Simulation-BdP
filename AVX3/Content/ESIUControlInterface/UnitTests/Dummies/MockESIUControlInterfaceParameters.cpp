/// Mock the ESIUControlInterfaceParameters for Unit Tests.
///
///

// Includes
#include "MockESIUControlInterfaceParameters.h"
#include "ESIUControlInterfaceParameters.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;


TimeIntervalUltraHigh MockParameters::ElectricMachineModeChangeWaitTimeParam = TimeIntervalUltraHigh::FromConstant( 20 );
TimeIntervalUltraHigh MockParameters::ElectricMachineRPMFollowUpWaitTimeParam = TimeIntervalUltraHigh::FromConstant( 20 );
bool MockParameters::ElectricMachineInvertRotationSenseParam = false;
TimeIntervalHighShortFine MockParameters::ElectricalSystemModeCommandAcknowledgeWaitTimeParam = TimeIntervalHighShortFine::FromConstant( 3 );
TimeIntervalVeryHighShortFine MockParameters::ElectricalSystemModeCommandCompletionWaitTimeParam = TimeIntervalVeryHighShortFine::FromConstant( 40 );
TimeIntervalVeryHighShortFine MockParameters::ElectricalSystemModeCommandAllowedTimeoutParam = TimeIntervalVeryHighShortFine::FromConstant( 30 );

namespace AVX3
{
    using namespace MockParameters;


    TimeIntervalUltraHigh ESIUControlInterfaceParameters::ElectricMachineModeChangeWaitTime()
    {
        return ElectricMachineModeChangeWaitTimeParam;
    }

    TimeIntervalUltraHigh ESIUControlInterfaceParameters::ElectricMachineRPMFollowUpWaitTime()
    {
        return ElectricMachineRPMFollowUpWaitTimeParam;
    }

    bool ESIUControlInterfaceParameters::ElectricMachineInvertRotationSense()
    {
        return ElectricMachineInvertRotationSenseParam;
    }

    TimeIntervalHighShortFine ESIUControlInterfaceParameters::ElectricalSystemModeCommandAcknowledgeWaitTime()
    {
        return ElectricalSystemModeCommandAcknowledgeWaitTimeParam;
    }

    TimeIntervalVeryHighShortFine ESIUControlInterfaceParameters::ElectricalSystemModeCommandCompletionWaitTime()
    {
        return ElectricalSystemModeCommandCompletionWaitTimeParam;
    }

    TimeIntervalVeryHighShortFine ESIUControlInterfaceParameters::ElectricalSystemModeCommandAllowedTimeout()
    {
        return ElectricalSystemModeCommandAllowedTimeoutParam;
    }

    HamJet::RTE::Collections::Span<const PropulsionPowerGensetContributionPair*> ESIUControlInterfaceParameters::GensetContribution( AVX3Types::GensetContributionStrategy strategy )
    {
        // PENDING - Implement mock curve parameter if you need it!
        return HamJet::RTE::Collections::Span{ nullptr, nullptr };
    }

    TimeIntervalHighShortFine ESIUControlInterfaceParameters::HybridModeGensetStartDelayOnEntry()
    {
        // PENDING - Implement mock parameter if you need it!
        return TimeIntervalHighShortFine::NotFitted;
    }

    TimeIntervalHighShortFine ESIUControlInterfaceParameters::HybridModeGensetStartDelayOnPowerChange()
    {
        // PENDING - Implement mock parameter if you need it!
        return TimeIntervalHighShortFine::NotFitted;
    }

    TimeIntervalHighShortFine ESIUControlInterfaceParameters::HybridModeGensetStopDelayOnPowerChange()
    {
        // PENDING - Implement mock parameter if you need it!
        return TimeIntervalHighShortFine::NotFitted;
    }

    PowerUltraHigh ESIUControlInterfaceParameters::HybridModeGensetHysteresis()
    {
        // PENDING - Implement mock parameter if you need it!
        return PowerUltraHigh::NotFitted;
    }

    PowerUltraHigh ESIUControlInterfaceParameters::GensetMinimumPower()
    {
        // PENDING - Implement mock parameter if you need it!
        return PowerUltraHigh::NotFitted;
    }

    PowerUltraHigh ESIUControlInterfaceParameters::GensetStartPower()
    {
        // PENDING - Implement mock parameter if you need it!
        return PowerUltraHigh::NotFitted;
    }

    PowerUltraHigh ESIUControlInterfaceParameters::GensetWarmUpPower()
    {
        // PENDING - Implement mock parameter if you need it!
        return PowerUltraHigh::NotFitted;
    }

    TimeIntervalVeryHighShortFine ESIUControlInterfaceParameters::GensetWarmUpTimeLimit()
    {
        // PENDING - Implement mock parameter if you need it!
        return TimeIntervalVeryHighShortFine::NotFitted;
    }
}
// namespace AVX3
