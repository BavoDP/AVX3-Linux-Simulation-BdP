#include "CorvusESSModel/BatterySystemController.h"
#include "HJDataUtilities/Convert.h"

#include "CorvusGen1EnergyStorageSystemManager.h"


using namespace AVX3;
using namespace HamJet::Models::System;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;

using HamJet::Types::HJTypes::Signal;

std::optional<float> CorvusGen1EnergyStorageSystemManager::BatteryStringGroupPower( const CorvusESS::BatterySystemController& bsc ) const
{
    auto power = bsc.TotalPower();

    // CorvusTypes::Power does not have any out of range values, so we assume that Corvus has provided us valid data.
    return power.HasValue() ? std::optional<float>( -1 * Convert::ToFloat( power.Value() ) ) : std::nullopt;
}
