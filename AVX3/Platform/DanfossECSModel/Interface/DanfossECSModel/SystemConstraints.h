/// The constraints on a Danfoss ECS System
/// These are based on what the ESIU code currently supports.
/// In most cases, the models have been designed to support more.
/// There should be statis_asserts to tell you where you have work to do if you want to increase any of these!
///
#pragma once

#include <stdint.h>

namespace HamJet::Models::System::DanfossECS
{

    class SystemConstraints
    {
    public:
        static constexpr uint32_t MaximumElectricalSystemsPerElectricalSystemInterface = 1;
        static constexpr uint32_t MaximumElectricPropulsionLines = 4;
        static constexpr uint32_t MaximumHouseLoads = 1;
        static constexpr uint32_t MaximumEnergyStorageSystems = 1;
        static constexpr uint32_t MaximumEditronControlSystems = 1;
        static constexpr uint32_t MaximumGensets = 1;
        static constexpr uint32_t MaximumPropulsionInvertersPerOwner = 4;
        static constexpr uint32_t MaximumGensetInvertersPerOwner = 4;
        static constexpr uint32_t MaximumHouseInvertersPerOwner = 1;
        static constexpr uint32_t MaximumPropulsionInverters = MaximumPropulsionInvertersPerOwner * MaximumElectricPropulsionLines;
        static constexpr uint32_t MaximumGensetInverters = MaximumGensetInvertersPerOwner * MaximumGensets;
        static constexpr uint32_t MaximumHouseInverters = MaximumHouseInvertersPerOwner * MaximumHouseLoads;
        static constexpr uint32_t MaximumBMSPerEnergyStorageSystem = 2;
        static constexpr uint32_t MaximumBatteryStringGroupsPerEnergyStorageSystem = 12;
        static constexpr uint32_t MaximumInverterOwners = MaximumElectricPropulsionLines + MaximumHouseLoads + MaximumGensets;
        static constexpr uint32_t MaximumControlModules = MaximumElectricPropulsionLines + MaximumHouseLoads + MaximumGensets + MaximumBatteryStringGroupsPerEnergyStorageSystem;
    };

}
