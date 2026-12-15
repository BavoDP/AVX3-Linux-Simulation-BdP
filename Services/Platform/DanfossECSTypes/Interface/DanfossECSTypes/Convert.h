/// Conversion functions for converting between HJ Types.
///

#pragma once

// Includes
#include <stdint.h>
#include "DanfossECSTypes/Types.h"
#include "HJTypes/Types.h"


namespace HamJet::Types::DanfossECSTypes::Convert
{
    /// Translation from AVX3 to Danfoss ECS Types Battery Connection Mode to
    ///
    BatteryConnectionMode ToBatteryConnectionMode( HamJet::Types::HJTypes::BatteryConnectionMode batteryConnectionMode );
}
