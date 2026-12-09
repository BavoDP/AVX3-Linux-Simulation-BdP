#pragma once

#include "XCProtocol/Protocol.h"
#include "HJTypes/Types.h"
#include "HamRTime/Collections/IncrementIterator.h"

namespace AVX3
{
    struct ECSBatteryStringGroupStatus;
    struct ECSBatterySystemStatus;
}

namespace AVX3::DanfossEHDUUpdater
{

    template<typename T>
    using InstanceIterator = HamJet::RTE::Collections::Span<HamJet::RTE::Collections::IncrementIterator<T>>;

    InstanceIterator<HamJet::Types::XCTypes::Genset> IterateGensets();

    void UpdateGensetElectricMachineStatus( HamJet::Protocols::XCProtocol::GensetElectricMachineStatus& message, HamJet::Types::XCTypes::Genset genset );

    void UpdateGensetEngineStatus( HamJet::Protocols::XCProtocol::GensetEngineStatus& message, HamJet::Types::XCTypes::Genset genset );

    void UpdateGensetStatus( HamJet::Protocols::XCProtocol::GensetStatus& message, HamJet::Types::XCTypes::Genset genset );

    InstanceIterator<HamJet::Types::XCTypes::ElectricConverter> IterateGensetConverters( HamJet::Types::XCTypes::Genset genset );

    void UpdateGensetConverterStatus( HamJet::Protocols::XCProtocol::ElectricConverterStatus& message, HamJet::Types::XCTypes::Genset genset, HamJet::Types::XCTypes::ElectricConverter converter );

    InstanceIterator<HamJet::Types::XCTypes::HouseLoad> IterateHouseLoads();

    void UpdateHouseLoadStatus( HamJet::Protocols::XCProtocol::HouseLoadStatus& message, HamJet::Types::XCTypes::HouseLoad houseLoad );

    void UpdateHouseLoadTransformerStatus( HamJet::Protocols::XCProtocol::HouseLoadTransformerStatus& message, HamJet::Types::XCTypes::HouseLoad houseLoad );

    void UpdateHouseLoadFeedback( HamJet::Protocols::XCProtocol::HouseLoadFeedback& message, HamJet::Types::XCTypes::HouseLoad houseLoad );

    InstanceIterator<HamJet::Types::XCTypes::ElectricConverter> IterateHouseConverters( HamJet::Types::XCTypes::HouseLoad houseLoad );

    void UpdateHouseLoadConverterStatus( HamJet::Protocols::XCProtocol::ElectricConverterStatus& message, HamJet::Types::XCTypes::HouseLoad houseLoad, HamJet::Types::XCTypes::ElectricConverter converter );

    InstanceIterator<HamJet::Types::XCTypes::ElectricConverter> IteratePropulsionInverters( HamJet::Types::HJTypes::PropulsionLineLocation location );

    void UpdatePropulsionInverterStatus( HamJet::Protocols::XCProtocol::ElectricConverterStatus& message, HamJet::Types::HJTypes::PropulsionLineLocation location, HamJet::Types::XCTypes::ElectricConverter converter );

    void UpdateElectricMachineFeedback( HamJet::Protocols::XCProtocol::ElectricMachineFeedback& message, HamJet::Types::HJTypes::PropulsionLineLocation location );

    void UpdateElectricMachineStatus( HamJet::Protocols::XCProtocol::ElectricMachineStatus& message, HamJet::Types::HJTypes::PropulsionLineLocation location );

    void UpdateElectricMachineTemperatures( HamJet::Protocols::XCProtocol::ElectricMachineTemperatures& message, HamJet::Types::HJTypes::PropulsionLineLocation location );

    void UpdateElectricPropulsionStatus( HamJet::Protocols::XCProtocol::HybridPowertrainStatus& message, HamJet::Types::HJTypes::PropulsionLineLocation location );

    void UpdateDCLinkStatus( HamJet::Protocols::XCProtocol::DCLinkStatus& message );

    InstanceIterator<HamJet::Types::XCTypes::ElectricConverter> IterateBatteryConverters();

    void UpdateBatteryConverterStatus( HamJet::Protocols::XCProtocol::ElectricConverterStatus& message, HamJet::Types::XCTypes::ElectricConverter converter );

    InstanceIterator<HamJet::Types::XCTypes::BatteryStringGroup> IterateBatteryStringGroups();

    void UpdateBatteryStringGroupStatus( ECSBatteryStringGroupStatus& status, HamJet::Types::XCTypes::BatteryStringGroup batteryStringGroup );

    void UpdateBatterySystemStatus( ECSBatterySystemStatus& status );

    void UpdateBatteryStringGroupFilterStatus( HamJet::Protocols::XCProtocol::BatteryStringGroupFilterStatus& message, HamJet::Types::XCTypes::BatteryStringGroup batteryStringGroup );

}