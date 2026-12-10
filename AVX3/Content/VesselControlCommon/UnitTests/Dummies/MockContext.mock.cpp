/// Mocks the Context for Unit Tests.
///

#include "Context.h"
#include "MockContext.mock.h"

using namespace AVX3;

uint_fast8_t MockContext::PropulsionLineCountContext = 2;

uint_fast8_t Context::PropulsionLineCount()
{
    return MockContext::PropulsionLineCountContext;
}

HamJet::Types::HJTypes::PropulsionLineLocation Context::PropulsionLineLocation()
{
    // The VCU isn't bound to a Location
    return HamJet::Types::HJTypes::PropulsionLineLocation::Unknown;
}