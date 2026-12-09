/// Manages the XCP messages that go out on the NMEA2K external network.
///

#pragma once

// Includes
#include "XIUSourceManager.h"
#include "AVX3Protocol/Protocol.h"
#include "XCProtocol/Protocol.h"
#include "XCTypes/Types.h"
#include "HJNetworkComms/NetworkService.h"
#include "AVX3SystemModel/Layout/RemoteController.h"


// Defines

// Types

/// Manages the axes of this CID.
///
namespace AVX3 {
class XCPManager
{
public:
    /// @attribute Handler(ExternalNetworkEstablished, Function)
    ///
    static void HandleExternalNetworkEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

    /// Handle when a new NodeRecord is Loaded
    ///
    /// @attribute Handler(NewParametersLoaded, Function)
    ///
    static void HandleNewParametersLoaded();

    /// Handle the System Model being updated
    ///
    /// @attribute Handler(SystemModelUpdated, Function )
    ///
    static void HandleSystemModelUpdated();

    /// Handle when the In-Control Set source is updated or expires, etc.
    ///
    /// @attribute Handler(InControlSetUpdated, Function)
    ///
    static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle when the Control Transfer Locked source is updated or expires, etc.
    ///
    /// @attribute Handler(ControlTransferLockedUpdated, Function)
    ///
    static void HandleControlTransferLockedUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Handle when the Notification Level source is updated or expires, etc.
    /// @attribute Handler(RemoteNotificationLevelUpdated, Function)
    ///
    static void HandleRemoteNotificationLevelUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                      const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Send SystemStatus
    ///
    /// @attribute Handler(CommandTick, 1000)
    ///
    static void SendSystemStatus();

    /// Send WaterjetSteeringStatus
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void SendWaterjetSteeringStatus();

    /// Send WaterjetReverseStatus
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void SendWaterjetReverseStatus();

    /// Send HydraulicPowerUnit
    ///
    /// @attribute Handler(CommandTick, 1000)
    ///
    static void SendHydraulicPowerUnit();

    /// Send TransmissionStatus
    ///
    /// @attribute Handler(CommandTick, 1000)
    ///
    static void SendTransmissionStatus();

    /// Send ShaftStatus
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void SendShaftStatus();

    /// Send SupplyStatus
    ///
    /// @attribute Handler(CommandTick, 1000)
    ///
    static void SendSupplyStatus();

private:
    // Private constructor as this is a static class
    XCPManager();
    ~XCPManager();

    // Numeric Type conversions
    template<typename XCT, typename FromT>
    static XCT ToNumericXCTypes( FromT other );

    // Enum Type conversions
    static HamJet::Types::XCTypes::ShaftDirection ToShaftDirection(HamJet::Types::HJTypes::GearboxState gearboxState);
    static HamJet::Types::XCTypes::Discrete ToDiscrete( HamJet::Types::HJTypes::Discrete value );
    static HamJet::Types::XCTypes::Discrete ToDiscrete(bool value);
    static HamJet::Types::XCTypes::TransmissionGear ToTransmissionGear(HamJet::Types::HJTypes::GearboxState gearboxState);
    static HamJet::Types::XCTypes::Address ToAddress(HamJet::Types::HJTypes::ControlStationName controlStationName);
    static HamJet::Protocols::ISO11783Protocol::Address ToAddress(HamJet::Types::HJTypes::PropulsionLineLocation location);

    static HamJet::Comms::Network::NetworkPortReference _networkReference;

    static HamJet::Types::XCTypes::Address _scpInControl;
    static bool _locked;
    static bool _alarmPresent;
    static bool _warningPresent;
    static bool _cautionPresent;

    // The XCPManager will only send messages if the Integrated Bridge System Protocol is set to be HJXCP
    static bool _active;

};
}
