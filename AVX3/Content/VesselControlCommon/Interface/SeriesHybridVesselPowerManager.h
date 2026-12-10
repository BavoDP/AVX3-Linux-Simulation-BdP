/// The Series Hybrid implementation of a Vessel Power Manager.
///

#pragma once

#include "VesselPowerManager.h"

#include "SeriesHybridVesselPowerModeSTM.h"
#include "LatchingButtonReceiver.h"

#include "AVX3Types/Types.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HamRTime/Collections/EnumMap.h"
#include "HamRTime/Utilities/WrapCounter.h"

namespace AVX3
{
    class SeriesHybridVesselPowerManager : public VesselPowerManager
    {
    public:
        SeriesHybridVesselPowerManager();

        void UpdateESS( HamJet::Types::HJTypes::EnergyStorageSystemStatus status, HamJet::Types::HJTypes::BatteryChargeLevel batteryLevel ) override {}

        void HandleButtonInputs( const HamJet::Models::SystemModels::AVX3::OperatorHMI& operatorHMI,
                                 InputSource inputSource ) override;

        void SynchroniseToPeer( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController ) override;

        /// Nothing to do on Tick
        ///
        void Tick() override {}

        HamJet::Types::AVX3Types::VesselPowerMode PowerMode() const override { return  _powerModeSTM.PowerMode(); }

        uint8_t PowerModeSequence() const override { return _powerModeSequence.Value(); }

        bool InAutomatic() const override { return false; }

        PowerModeInputAvailability InputsAvailableToOperator() const override;

        bool ConserveEnergyInThreeAxisControl() const override { return false; }

        HamJet::Types::HJTypes::Discrete BatteryDischargeIsAllowed() const override;

        HamJet::Types::AVX3Types::GensetContributionStrategy GensetContributionDemand() const override;

    private:
        // Buttons identified by UserHMI::GlobalIndex()
        using ButtonID = uint8_t;
        void CheckButtonEvent( const HamJet::Models::SystemModels::AVX3::Source<HamJet::Types::HJTypes::Discrete>& buttonSource,
                               ButtonID buttonID, InputSource source, SeriesHybridVesselPowerModeSTM::Button button );

        void HandlePowerModeSTMStateChanged();
        // As this is required for the construction of the PowerModeSTM, it must be initialised first, therefore it appears above the STM here.
        HamJet::RTE::Patterns::Functor<SeriesHybridVesselPowerManager, void> _handlePowerModeSTMStateChanged;

        SeriesHybridVesselPowerModeSTM _powerModeSTM;

        // Button receivers. Although these latch to the buttonID, we need a separate set for input from
        // associated Operator HMIs because we expect that simultaneously with input from the operating-position OperatorHMI
        using ButtonMap = HamJet::RTE::Collections::EnumMap2D<
            InputSource, SeriesHybridVesselPowerModeSTM::Button,
            LatchingDiscreteButtonReceiver<ButtonID>,
            InputSource::Count, SeriesHybridVesselPowerModeSTM::Button::Count>;
        ButtonMap _buttonReceivers;
        HamJet::RTE::Utilities::WrapCounter<uint8_t> _powerModeSequence{ HamJet::Protocols::AVX3Protocol::ControlSync::MaxPowerModeSequence };
    };
}

