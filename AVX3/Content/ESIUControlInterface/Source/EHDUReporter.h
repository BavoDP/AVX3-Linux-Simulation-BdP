/// EHDUReporter. This reports data over XC Protocol pertaining to electrical/hybrid
/// vessel systems so that it can be displayed on the EHDU HMI.
///

#pragma once

#include "HJTypes/Types.h"
#include "XCProtocol/Protocol.h"

#include "HJNetworkComms/NetworkPort.h"
#include "RateLimitedSender.h"

namespace AVX3
{
    struct ECSBatteryStringGroupStatus
    {
        HamJet::Types::XCTypes::BatteryStringGroupStatus Status = HamJet::Types::XCTypes::BatteryStringGroupStatus::NotFitted;
        bool HasFault = false;
        bool InLocal = false;
        HamJet::Types::XCTypes::MonitoredPowerBipolar Power;
        HamJet::Types::XCTypes::MonitoredVoltageShortish BusVoltage;
        HamJet::Types::XCTypes::MonitoredCurrentBipolarVeryHighShortish Current;
    };

    struct ESSBatteryStringGroupStatus
    {
        bool HasFault = false;
        bool InLocal = false;
    };

    struct ECSBatterySystemStatus
    {
        HamJet::Types::HJTypes::OperationalStatus OperationalStatus = HamJet::Types::HJTypes::OperationalStatus::NotFitted;
        bool HasFault = false;
        bool InLocal = false;
    };

    class EHDUReporter
    {
    public:

        /// Handle new parameters loaded. Populates implementation-specific (Danfoss, Corvus, etc) Updater callbacks.
        ///
        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// The reporter is emitting XCP, so is attached to the same port as the other XCP interfaces.
        /// Those are hard-coded to use the NMEA A (Network 0) plug.
        ///
        /// @attribute Handler(ExternalNetwork0Established, Function)
        ///
        static void HandleExternalNetwork0Established( HamJet::Comms::Network::NetworkPortReference networkReference )
        {
            _networkReference = networkReference;
        }

        /// Send one of the messages in the queue.
        ///
        /// @attribute Handler(CommandTick, 50)
        ///
        static void Tick();

        static void SendPropulsionLinePG( HamJet::Protocols::BaseProtocol::IParameterGroup& pg,
                                          HamJet::Types::HJTypes::PropulsionLineLocation pline );
        static void SendPropulsionLinePGOnChange( AVX3::RateLimitedSender& sender, bool changed,
                                                  HamJet::Protocols::BaseProtocol::IParameterGroup& pg,
                                                  HamJet::Types::HJTypes::PropulsionLineLocation pline );
        static void SendHVSystemPG( HamJet::Protocols::BaseProtocol::IParameterGroup& pg,
                                    HamJet::Types::HJTypes::ElectricalSystemScope scope );
        // Nothing here sends from the Local Address: with multiple ESIUs feeding into the same EHDU, we'd need some
        // tracking in the EHDU first. We have avoided the need for that by putting some vessel-wide status into the XCIU
        // instead.

    private:
        static inline HamJet::Comms::Network::NetworkPortReference _networkReference = HamJet::Comms::Network::NoNetwork;
    };
}
