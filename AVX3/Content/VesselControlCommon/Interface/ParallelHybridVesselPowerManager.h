/// The Parallel Hybrid implementation of a Vessel Power Manager.
///
/// This is applicable to both "Parallel Hybrid" and "External Hybrid", as while the actual interface differs,
/// the Vessel Power Modes and behaviours are mostly equivalent.
///

#pragma once

#include "VesselPowerManager.h"

#include "ParallelHybridVesselPowerModeSTM.h"
#include "LatchingButtonReceiver.h"
#include "BatteryStateOfCharge.h"

#include "AVX3Types/Types.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HamRTime/Collections/EnumMap.h"
#include "HamRTime/Utilities/WrapCounter.h"
#include "HamRTime/Timing/ExpiryTimer.h"

namespace AVX3
{
    class ParallelHybridVesselPowerManager : public VesselPowerManager
    {
    public:
        ParallelHybridVesselPowerManager();

        void UpdateESS( HamJet::Types::HJTypes::EnergyStorageSystemStatus status, HamJet::Types::HJTypes::BatteryChargeLevel batteryLevel ) override;

        void HandleButtonInputs( const HamJet::Models::SystemModels::AVX3::OperatorHMI& operatorHMI,
                                 InputSource inputSource ) override;

        void SynchroniseToPeer( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController ) override;

        void Tick() override;

        HamJet::Types::AVX3Types::VesselPowerMode PowerMode() const override;

        uint8_t PowerModeSequence() const override { return _powerModeSequence.Value(); }

        bool InAutomatic() const override;

        // Certain Power Modes may be made unavailable to the Operator in certain circumstances where we must force the selection of certain Power Modes.
        PowerModeInputAvailability InputsAvailableToOperator() const override;

        bool ConserveEnergyInThreeAxisControl() const override;

    private:
        enum class HybridButton
        {
            Automatic = 0,
            Electric,
            Boost,
            Diesel,
            Generation,
            Count
        };

        bool InManualBoost() const;

        bool AutomaticAvailableToOperator() const;
        bool ElectricAvailableToOperator() const;
        bool BoostAvailableToOperator() const;
        bool DieselAvailableToOperator() const;
        bool GenerationAvailableToOperator() const;

        // Buttons identified by UserHMI::GlobalIndex()
        using ButtonID = uint8_t;
        // Button Inputs may either be from a Console, in which case they are the full ButtonState, and are capable of being Held, Stuck, etc...
        void CheckConsoleButtonEvent( const HamJet::Models::SystemModels::AVX3::Source<HamJet::Types::HJTypes::ButtonState>& buttonSource,
                                      ButtonID buttonID, HybridButton button );
        // ...or they are from an OperatorHMI menu, or Associated Operator HMI, in which case they are only the more limited Discrete type.
        void CheckDiscreteButtonEvent( const HamJet::Models::SystemModels::AVX3::Source<HamJet::Types::HJTypes::Discrete>& buttonSource,
                                       ButtonID buttonID, HybridButton button );
        // Both perform the same behaviour on a "Press" event (ShortPress or LongPress for Console Buttons):
        void HandleButtonPress( HybridButton button );

        void SynchroniseTo( HamJet::Types::AVX3Types::PropulsionLinePowerMode powerMode );
        // Returns true only if the state of charge is known to *not* be the given level: ie will always return false if the SOC is Unknown
        // It will also always return true if !HybridPowerModeDependsOnBatterySOC, in which case the check is irrelevant.
        bool AllowHybridPowerModeUnlessBatteryIs( HamJet::Types::HJTypes::BatteryChargeLevel level ) const;

        void HandlePowerModeSTMStateChanged();
        // As this is required for the construction of the PowerModeSTM, it must be initialised first, therefore it appears above the STM here.
        HamJet::RTE::Patterns::Functor<ParallelHybridVesselPowerManager, void> _handlePowerModeSTMStateChanged;

        ParallelHybridVesselPowerModeSTM _powerModeSTM;

        // Button receivers. Although these latch to the buttonID, we need a separate set for input from Console vs non-Console Inputs,
        // due to the different types and capabilities.
        using ConsoleButtonMap = HamJet::RTE::Collections::EnumMap<HybridButton,
            LatchingButtonStateReceiver<ButtonID>,
            HybridButton::Count>;
        ConsoleButtonMap _consoleButtonReceivers;

        // While we do expect input from associated Operator HMIs simultaneously with input from the operating-position OperatorHMI menus,
        // the Latching Button Receiver handles this by blocking multiple inputs from being pressed simultaneously.
        // These will always have a different UserHMI::GlobalIndex, so the ButtonID is sufficient to uniquely identify them.
        // As these buttons are (in current implementations) actually just running simulated presses, this is a very small window as it's
        // not actually possible for an operator to hold a button down.
        // If two people push the same button on different BIUs at the same time, only one event is created and it is only actioned once.
        // From the point of view of the operator, both buttons worked as expected.
        using DiscreteButtonMap = HamJet::RTE::Collections::EnumMap<HybridButton,
            LatchingDiscreteButtonReceiver<ButtonID>,
            HybridButton::Count>;
        DiscreteButtonMap _discreteButtonReceivers;

        bool _userWantsDieselEvenThoughBatteryIsFlat = false;

        // "IsAvailable" in the case of these flags means:
        // We have the Mode Fitted (by Parameter), and at least ONE Propulsion-Line is reporting that the corresponding Mode is available.
        // Nothing more, nothing less.
        ParallelHybridVesselPowerModeSTM::Criteria _powerModeCriteria;
        HamJet::RTE::Utilities::WrapCounter<uint8_t> _powerModeSequence{ HamJet::Protocols::AVX3Protocol::ControlSync::MaxPowerModeSequence };

        // Timer to apply a bit of grace time for the propulsion controller to
        // follow up on a mode change before we start checking for failures to
        // follow up. Note this just has to be long enough for the propulsion
        // controller to start the transition, not complete it.
        static constexpr uint32_t _PropulsionFollowUpTime = 1000;
        HamJet::RTE::Timing::ExpiryTimer _propulsionLineFollowUpGraceTimer{};

        // ChangeDetectors for External Hybrid fail-safe behaviour:
        HamJet::RTE::Utilities::ChangeDetector<bool> _anyInFailsafe{ false };
        HamJet::RTE::Utilities::ChangeDetector<HamJet::Types::AVX3Types::PropulsionLinePowerMode> _portPlinePowerMode{ HamJet::Types::AVX3Types::PropulsionLinePowerMode::Invalid };
        HamJet::RTE::Utilities::ChangeDetector<HamJet::Types::AVX3Types::PropulsionLinePowerMode> _stbdPlinePowerMode{ HamJet::Types::AVX3Types::PropulsionLinePowerMode::Invalid };
    };
}
