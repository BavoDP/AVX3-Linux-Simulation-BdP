/// A partial implementation of the Parameters Interface required by the generic GPIU Common library.
/// The actual Parameters are kept in Application specific implementations.
/// This only contains what is common to all implementations.
///

#include "GPIUCommon/GPIUCommonParameters.h"

using namespace HamJet::Types::HJTypes;

using AVX3::GPIUCommonParameters;

bool GPIUCommonParameters::AnalogInputAIsUsed()
{
    return ( ( GPIUCommonParameters::AnalogInputType( 0 ) != AnalogIOType::NotFitted ) ||
             ( GPIUCommonParameters::AnalogInputType( 1 ) != AnalogIOType::NotFitted ) );
}

bool GPIUCommonParameters::AnalogInputBIsUsed()
{
    return ( ( GPIUCommonParameters::AnalogInputType( 2 ) != AnalogIOType::NotFitted ) ||
             ( GPIUCommonParameters::AnalogInputType( 3 ) != AnalogIOType::NotFitted ) );
}

bool GPIUCommonParameters::AnalogOutputAIsUsed()
{
    return ( GPIUCommonParameters::AnalogOutputType( 0 ) != AnalogIOType::NotFitted );
}

bool GPIUCommonParameters::AnalogOutputBIsUsed()
{
    return ( GPIUCommonParameters::AnalogOutputType( 1 ) != AnalogIOType::NotFitted );
}
