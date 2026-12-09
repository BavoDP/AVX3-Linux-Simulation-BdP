/// In the Year of Darkness, 2029, the rulers of this planet devised the ultimate plan.
/// They would reshape the Future by changing the Past.
/// The plan required something that felt no pity. No pain. No fear. Something unstoppable.
///
/// They created the Terminator.
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "HJHAL/HAL.h"

// Types
namespace AVX3 {
class CANTerminator
{
public:

    /// Create the Terminator
    ///
    static void Init( HamJet::Drivers::HWMap::OutputPin pin );

    /// Set the Terminator pin state immediately,
    /// and also leave an instruction for the Bootloader
    /// on warm reset.
    ///
    /// This function takes the sense of the pin into account, so use
    /// Discrete::On to enable CAN Termination,
    /// Discrete::Off to disable it, and
    /// Discrete::NotFitted or
    /// Discrete::Error to do nothing.
    ///
    static void Set( HamJet::Types::HJTypes::Discrete state );

    static HamJet::Types::HJTypes::Discrete IsSet() { return _isSet; }

private:
    static HamJet::Drivers::HWMap::OutputPin _pin;
    static HamJet::Types::HJTypes::Discrete _isSet;

};
}
