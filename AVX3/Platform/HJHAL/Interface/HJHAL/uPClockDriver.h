/// Base class definition for uP Clock Driver.
///
/// @file   uPClockDriver.h
/// @date   03/03/2015
///

#ifndef __UPCLOCKDRIVER_H__
#define __UPCLOCKDRIVER_H__

// Includes
#include <stdint.h>

#include "HamRTime/Patterns/Highlander.h"

// Types

namespace HamJet {
namespace Drivers
{
    /// Generic uP Clock Driver interface.
    /// The actual implementation is made available elsewhere.
    /// NOTE that this is a 'Highlander' class.
    ///
    class uPClockDriver : public RTE::Patterns::Highlander<uPClockDriver>
    {
    public:
        virtual uint32_t GetClock(uint32_t clockId) const = 0;

        static const uint32_t UseInternalOsc = 0;

    };
}
}

#endif // __UPCLOCKDRIVER_H__
