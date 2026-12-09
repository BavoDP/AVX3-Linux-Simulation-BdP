
#pragma once

// Includes

#include "HJTypes/Types.h"
#include "CorvusEnergyStorageSystemManager.h"

// Types
namespace AVX3
{

class CorvusGen4EnergyStorageSystemManager : public CorvusEnergyStorageSystemManager
{
public:
    CorvusGen4EnergyStorageSystemManager() = default;

protected:
    std::optional<float> BatteryStringGroupPower( const HamJet::Models::System::CorvusESS::BatterySystemController& bsc ) const override;
};

}

