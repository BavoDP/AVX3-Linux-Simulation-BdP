/// Interface to an electric machine over XCP
///

#pragma once

#include <stdint.h>

#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Utilities/WrapCounter.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "XCProtocol/Protocol.h"

#include "XCPElectricalSystemModel.h"
#include "RateLimitedSender.h"
#include "ElectricMachineInterface.h"

namespace AVX3
{

class BaseXCPElectricMachineInterface : public ElectricMachineInterface
{
public:
    explicit BaseXCPElectricMachineInterface( HamJet::Types::HJTypes::PropulsionLineLocation location );

    ~BaseXCPElectricMachineInterface() override = default;

    /// Tick - send the demands
    ///
    void Tick() override final;

    /// XCP is hard-coded to the NMEA A (Network 0) plug.
    /// @attribute Handler(ExternalNetwork0Established, Function)
    ///
    static void HandleExternalNetwork0Established( HamJet::Comms::Network::NetworkPortReference networkReference )
    {
        _networkReference = networkReference;
    }

    void PopulateElectricMachineFeedback( HamJet::Protocols::AVX3Protocol::ElectricMachineFeedback& message ) override final;

    bool PropulsionPowerLimitIsActive() const override;

protected:
    static constexpr uint32_t _FeedbackExpiryTime = 3000;

    RateLimitedSender _demandSender;
    static inline HamJet::Comms::Network::NetworkPortReference _networkReference{ HamJet::Comms::Network::NoNetwork };

private:
    virtual void SendDemand() = 0;
    virtual void PopulateElectricMachineFeedback( XCPElectricalSystemModel::ElectricPropulsionLine& electricPropulsionLine,
                                                  HamJet::Protocols::AVX3Protocol::ElectricMachineFeedback& message ) = 0;
};

class XCPElectricMachineInterface : public BaseXCPElectricMachineInterface
{
public:
    explicit XCPElectricMachineInterface( HamJet::Types::HJTypes::PropulsionLineLocation location );

    ~XCPElectricMachineInterface() override = default;

private:

    void SendDemand() override;

    bool SetElectricMachineOutput( HamJet::Types::HJTypes::ElectricMachineMode& mode,
                                   HamJet::Types::HJTypes::RPMBipolar rpm,
                                   HamJet::Types::HJTypes::PowerUltraHighBipolar power,
                                   HamJet::Types::HJTypes::TorqueBipolar torque ) override;

    void PopulateElectricMachineFeedback( XCPElectricalSystemModel::ElectricPropulsionLine& electricPropulsionLine,
                                          HamJet::Protocols::AVX3Protocol::ElectricMachineFeedback& message ) override;

    HamJet::Protocols::XCProtocol::ElectricMachineDemand _demandMessage;
};

class XCPElectricMachineInterfaceFlagBased : public BaseXCPElectricMachineInterface
{
public:
    explicit XCPElectricMachineInterfaceFlagBased( HamJet::Types::HJTypes::PropulsionLineLocation location );

    ~XCPElectricMachineInterfaceFlagBased() override = default;

    /// @attribute Handler(ElectricalSystemOperationUpdated, Function)
    ///
    static void HandleElectricalSystemOperationUpdated( HamJet::Models::SystemModels::AVX3::ElectricalSystemController& electricalSystemController,
                                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

private:
    void SendDemand() override;

    bool SetElectricMachineOutput( HamJet::Types::HJTypes::ElectricMachineMode& mode,
                                   HamJet::Types::HJTypes::RPMBipolar rpm,
                                   HamJet::Types::HJTypes::PowerUltraHighBipolar power,
                                   HamJet::Types::HJTypes::TorqueBipolar torque ) override;

    void PopulateElectricMachineFeedback( XCPElectricalSystemModel::ElectricPropulsionLine& electricPropulsionLine,
                                          HamJet::Protocols::AVX3Protocol::ElectricMachineFeedback& message ) override;


    HamJet::Protocols::XCProtocol::ElectricMachineDemandFlagBased _demandMessage;
    static inline HamJet::RTE::Utilities::WrapCounter<uint32_t> _clearFaultsSequence{ HamJet::Protocols::XCProtocol::ElectricMachineDemandFlagBased::MaxResetFaultsSequence, 0 };
    static inline bool _resetActiveLastTime = false;
};

}
