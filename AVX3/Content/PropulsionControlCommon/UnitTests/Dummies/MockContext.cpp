#include "Context.h"

using namespace AVX3;

uint_fast8_t Context::PropulsionLineCount()
{
    // The PCU Propulsion-Line is bound to one propulsion line
    return 1;
}

HamJet::Types::HJTypes::PropulsionLineLocation Context::PropulsionLineLocation()
{
    return HamJet::Types::HJTypes::PropulsionLineLocation::Unknown;
}
