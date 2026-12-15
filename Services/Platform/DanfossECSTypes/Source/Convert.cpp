/// Conversion functions for converting between HJ Types.
///

// Includes
#include "DanfossECSTypes/Convert.h"


namespace HamJet::Types::DanfossECSTypes::Convert
{

BatteryConnectionMode ToBatteryConnectionMode( HamJet::Types::HJTypes::BatteryConnectionMode batteryConnectionMode )
{
    switch (  batteryConnectionMode )
    {
    case HamJet::Types::HJTypes::BatteryConnectionMode::Charge:
        return BatteryConnectionMode::Charge;
        break;
    case HamJet::Types::HJTypes::BatteryConnectionMode::Discharge:
        return BatteryConnectionMode::Discharge;
        break;
    default:
    case HamJet::Types::HJTypes::BatteryConnectionMode::Unknown:
    case HamJet::Types::HJTypes::BatteryConnectionMode::NotFitted:
        return BatteryConnectionMode::Unknown;
        break;
    }
}

}
