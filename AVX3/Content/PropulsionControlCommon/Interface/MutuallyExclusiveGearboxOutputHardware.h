/// Both the PCUv2 and CCU have 3-solenoid Gearbox Output Hardware where only one of the Outputs may be driven at any given time.
/// If multiple Outputs are driven, only one will actually be achieved.
/// This means that both PCU and CCU Parameters need some common validation to ensure that what is requested does not conflict with this
/// hardware design.
/// This name is a bit of a mouthful but it's deliberate, it should stand out as this is quite an unintuitive and complex set of requirements.
/// This does not really belong anywhere else either: This is a requirement of the Hardware, not of any Manager or Actuator class.
///

#pragma once

#include "HamRTime/Collections/Span.h"
#include "HJTypes/Types.h"

namespace AVX3::MutuallyExclusiveGearboxOutputHardware
{
    struct OutputConfiguration
    {
        HamJet::Types::HJTypes::OutputFunction Function;
        HamJet::Types::HJTypes::SwitchState ActiveState;
        HamJet::Types::HJTypes::TimeIntervalVeryHigh PulseTime;

        bool IsFitted() const { return ( Function != HamJet::Types::HJTypes::OutputFunction::NotFitted ); }
        bool IsPulsed() const { return HamJet::Types::IsInRange( PulseTime ); }
    };

    /// Given the Output Configurations for the set of mutually exclusive Outputs, returns nullptr if they're all OK,
    /// or a pointer to a diagnostic string if not.
    ///
    const char* ParametersAreSupported( HamJet::RTE::Collections::Span<const OutputConfiguration*> outputs );
}