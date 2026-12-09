
#pragma once

// Includes

#include "HJTypes/Types.h"
#include "CorvusEnergyStorageSystemManager.h"

// Types
namespace AVX3
{

class CorvusGen1EnergyStorageSystemManager : public CorvusEnergyStorageSystemManager
{
public:
    CorvusGen1EnergyStorageSystemManager() = default;

protected:
    std::optional<float> BatteryStringGroupPower( const HamJet::Models::System::CorvusESS::BatterySystemController& bsc ) const override;
};

}

