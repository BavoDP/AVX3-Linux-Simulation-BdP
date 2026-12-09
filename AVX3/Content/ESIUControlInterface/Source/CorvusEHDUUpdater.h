#pragma once

#include "XCProtocol/Protocol.h"
#include "HJTypes/Types.h"
#include "HamRTime/Collections/IncrementIterator.h"

namespace AVX3
{
    struct ESSBatteryStringGroupStatus;
}

namespace AVX3::CorvusEHDUUpdater
{
    template<typename T>
    using InstanceIterator = HamJet::RTE::Collections::Span<HamJet::RTE::Collections::IncrementIterator<T>>;

    void UpdateBatterySystemStatus( HamJet::Protocols::XCProtocol::BatterySystemStatus& message );

    void UpdateBatterySystemPowerStatus( HamJet::Protocols::XCProtocol::BatterySystemPowerStatus& message );

    void UpdateBatterySystemEnvironmentStatus( HamJet::Protocols::XCProtocol::BatterySystemEnvironmentStatus& message );

    InstanceIterator<HamJet::Types::XCTypes::BatteryString> IterateBatteryStrings();

    void UpdateBatteryStringStatus( HamJet::Protocols::XCProtocol::BatteryStringStatus& message, HamJet::Types::XCTypes::BatteryString string );

    void UpdateBatteryStringElectricalStatus( HamJet::Protocols::XCProtocol::BatteryStringElectricalStatus& message, HamJet::Types::XCTypes::BatteryString string );

    void UpdateBatteryCellVoltages( HamJet::Protocols::XCProtocol::BatteryCellVoltages& message, HamJet::Types::XCTypes::BatteryString string );

    void UpdateBatteryCellStatus( HamJet::Protocols::XCProtocol::BatteryCellStatus& message, HamJet::Types::XCTypes::BatteryString string );

    void UpdateBatteryCellTemperatures( HamJet::Protocols::XCProtocol::BatteryCellTemperatures& message, HamJet::Types::XCTypes::BatteryString string );

    void UpdateBatteryStringGroupStatus( ESSBatteryStringGroupStatus& status, HamJet::Types::XCTypes::BatteryStringGroup batteryStringGroup );

    InstanceIterator<HamJet::Types::XCTypes::BatteryStack> IterateBatteryStacks();

    void UpdateBatteryStackStatus( HamJet::Protocols::XCProtocol::BatteryStackStatus& message, HamJet::Types::XCTypes::BatteryStack stack );

    /// Handle new parameters loaded. Initialises battery-level parameters.
    ///
    /// @attribute Handler(NewParametersLoaded, Function)
    ///
    void HandleNewParametersLoaded();
}
