#include "CorvusESSModel/BatterySystemController.h"
#include "HJDataUtilities/Convert.h"

#include "CorvusGen4EnergyStorageSystemManager.h"
#include "ESIUControlInterfaceParameters.h"

using namespace AVX3;
using namespace HamJet::Models::System;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;

using HamJet::Types::HJTypes::Signal;

std::optional<float> CorvusGen4EnergyStorageSystemManager::BatteryStringGroupPower( const CorvusESS::BatterySystemController& bsc ) const
{
    auto voltage = bsc.BusVoltage();
    auto currentToBattery = bsc.TotalCurrent();

    // These Corvus types do not have any out of range values, so we assume that Corvus has provided us valid data.
    if ( voltage.HasValue() && currentToBattery.HasValue() )
    {
        // Corvus reports positive current *into* the battery, we want positive current to be into the bus.
        return -1 * Convert::ToFloat( voltage.Value() ) * Convert::ToFloat( currentToBattery.Value() );
    }

    return {};
}
