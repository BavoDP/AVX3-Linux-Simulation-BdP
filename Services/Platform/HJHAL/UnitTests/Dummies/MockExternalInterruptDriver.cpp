/// A mock implementation of a ExternalInterruptDriver for use in unit tests
///
/// @file   MockExternalInterruptDriver.mock.cpp
/// @date   01/08/2018
///

#include <stdint.h>

#include "HJHAL/Dummies/MockExternalInterruptDriver.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Collections;

bool MockExternalInterruptDriver::Arm( uint32_t channel, const ExternalInterruptFunctor& functor )
{
    if ( channel < _Capacity )
    {
        _pinterruptFunctor[channel] = &functor;
        return true;
    }
    return false;
}

bool MockExternalInterruptDriver::Disarm( uint32_t channel )
{
    if ( channel < _Capacity )
    {
        _pinterruptFunctor[channel] = nullptr;
        return true;
    }
    return false;
}

void MockExternalInterruptDriver::Trigger( uint32_t channel ) const
{
    if ( ( channel < _Capacity ) && ( _pinterruptFunctor[channel] != nullptr ) )
    {
        (*_pinterruptFunctor[channel])( channel );
    }
}
