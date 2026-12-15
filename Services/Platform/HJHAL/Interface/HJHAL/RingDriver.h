/// Base class definition for  Ring Driver.
///
/// @file   RingDriver.h
/// @date   01/06/2017
///

#pragma once

// Includes
#include "RingDriverDiagnostics.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
/// The RingDriver base class is for any driver that exhibits the Ring behaviour.
/// Currently this is only implemented over CAN, however this doesn't inherit from CANDriver
/// as there's nothing in this class that is CAN specific, and doing so can cause classes to inherit
/// CANDriverDiagnostics from two places.
///
class RingDriver : public RingDriverDiagnostics
{
    public:

        /// Update the ring status, incrementing the ring broken counter
        /// if appropriate.
        ///
        virtual void SetRingStatus( RingStatus status );

};


}
}
