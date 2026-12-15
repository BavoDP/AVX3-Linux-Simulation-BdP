/// A class to handle a boolean state, that allows it to be active for a certain time,
/// then hibernate for a certain time, then become active again.
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Timing/ExpiryTimer.h"

// Defines

// Types

namespace HamJet {
namespace RTE {
namespace Timing
{
    /// A polled timer that expires after a given timeout.
    ///
    class Hibernator
    {
    public:
        /// Create a Hibernator with the given cadence.
        ///
        Hibernator( uint32_t msActive, uint32_t msHibernate );

        /// Tick the Hibernator with an input value.
        /// Returns whether the Hibernator is currently active or hibernating.
        /// The Tick rate is not important.
        ///
        bool Tick( bool value );

    private:
        const uint32_t _msActive;
        const uint32_t _msHibernate;
        ExpiryTimer _activeTimer;
        ExpiryTimer _hibernateTimer;
    };
}
}
}
