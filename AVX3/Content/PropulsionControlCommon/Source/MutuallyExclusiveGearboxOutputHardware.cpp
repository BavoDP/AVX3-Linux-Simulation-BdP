/// Both the PCUv2 and CCU have 3-solenoid Gearbox Output Hardware where only one of the Outputs may be driven at any given time.
/// If multiple Outputs are driven, only one will actually be achieved.
/// This means that both PCU and CCU Parameters need some common validation to ensure that what is requested does not conflict with this
/// hardware design.
/// This name is a bit of a mouthful but it's deliberate, it should stand out as this is quite an unintuitive and complex set of requirements.
/// This does not really belong anywhere else either: This is a requirement of the Hardware, not of any Manager or Actuator class.
///

#include "MutuallyExclusiveGearboxOutputHardware.h"
#include "Utilities.h"
#include <algorithm>

using namespace AVX3;
using namespace HamJet::RTE::Collections;

namespace
{
    bool IsFitted( const MutuallyExclusiveGearboxOutputHardware::OutputConfiguration& output )
    {
        return output.IsFitted();
    }

    bool IsGearboxFunctionIfFitted( const MutuallyExclusiveGearboxOutputHardware::OutputConfiguration& output )
    {
        return ( !output.IsFitted() ||
                 Utilities::IsGearboxOutputFunction( output.Function ) );
    }

    bool IsAuxiliaryClutchFunctionIfFitted( const MutuallyExclusiveGearboxOutputHardware::OutputConfiguration& output )
    {
        return ( !output.IsFitted() ||
                 Utilities::IsAuxiliaryClutchOutputFunction( output.Function ) );
    }

    bool IsGearboxOrAuxiliaryClutchFunctionIfFitted( const MutuallyExclusiveGearboxOutputHardware::OutputConfiguration& output )
    {
        return ( !output.IsFitted() ||
                 Utilities::IsGearboxOutputFunction( output.Function ) ||
                 Utilities::IsAuxiliaryClutchOutputFunction( output.Function ) );
    }

    bool IsPulsedIfFitted( const MutuallyExclusiveGearboxOutputHardware::OutputConfiguration& output )
    {
        return ( !output.IsFitted() || output.IsPulsed() );
    }

    bool IsFittedAndNotClosed( const MutuallyExclusiveGearboxOutputHardware::OutputConfiguration& output )
    {
        return ( output.IsFitted() && ( output.ActiveState != HamJet::Types::HJTypes::SwitchState::Closed ) );
    }
}

const char* MutuallyExclusiveGearboxOutputHardware::ParametersAreSupported( Span<const OutputConfiguration*> outputs )
{
    // Hardware limitation: The 3 Gearbox Outputs are hard-wired so that only one can be Active (Closed) at a time.
    // The Priority is N, then D, then B. Any lower priority outputs will not be driven while a higher priority output is being driven.
    // Therefore...
    const auto numberOfOutputsWithFittedFunctions = std::count_if( std::begin( outputs ),
                                                                   std::end( outputs ),
                                                                   IsFitted );
    if ( numberOfOutputsWithFittedFunctions >= 2 )
    {
        // There is the possibility that one or more of these Outputs may be rendered non-functional by mutual exclusion.
        // We need to ensure that the combination of functions for these pins is acceptable.
        // PENDING: We could choose to limit the combinations as well so that whatever config respects the hard-wired priority.

        const bool allGearboxOrAuxClutchFunctions = std::all_of( std::begin( outputs ), std::end( outputs ),
                                                                 IsGearboxOrAuxiliaryClutchFunctionIfFitted );

        if ( !allGearboxOrAuxClutchFunctions )
        {
            return "Unsupported: If more than one Gearbox Output is fitted, all must be Gearbox or Aux Clutch Functions";
        }

        const bool allGearboxFunctions = std::all_of( std::begin( outputs ), std::end( outputs ),
                                                      IsGearboxFunctionIfFitted );

        const bool allAuxClutchFunctions = std::all_of( std::begin( outputs ), std::end( outputs ),
                                                        IsAuxiliaryClutchFunctionIfFitted );

        const bool allPulsed = std::all_of( std::begin( outputs ), std::end( outputs ),
                                            IsPulsedIfFitted );

        if ( !( allGearboxFunctions || allAuxClutchFunctions || allPulsed ) )
        {
            return "Unsupported: A mix of Gearbox and Auxiliary Clutch Functions on Gearbox Outputs must be pulsed";
        }

        // Even with mutually exclusive Functions, the Active State must also be Closed, as only one may be Closed at a time.
        if ( std::any_of( std::begin( outputs ), std::end( outputs ), IsFittedAndNotClosed ) )
        {
            return "Unsupported: If more than one Gearbox Output is fitted, all must have ActiveState::Closed";
        }
    }
    // Else: We're OK, only one of these Outputs is being driven so there's no mutual exclusion to worry about
    return nullptr;
}