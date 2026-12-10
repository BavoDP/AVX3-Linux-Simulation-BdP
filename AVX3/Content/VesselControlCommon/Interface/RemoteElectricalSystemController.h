/// Manages the Clear Faults Sequence sent to the ESIU to trigger an Electrical
/// System Fault Reset on change. Responds to a change in the Clear Electrical
/// System Faults Input sent from the SDU.
/// Additionally determines whether it is permitted to Lock any shore charging inlets.
/// Sends Remote Electrical System Demand and Electrical System Operation messages,
/// but only if Electrical System Control Is Fitted (see AVX3::Utilities).
///

#pragma once

#include <stdint.h>
#include "BurstOnChangeSender.h"
#include "BurstEventSender.h"
#include "LatchingButtonReceiver.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3SystemModel/Layout/Area/OperatorHMI.h"
#include "HamRTime/Collections/EnumMap.h"
#include "ElectricalSystemOperationController.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"

namespace AVX3
{
class RemoteElectricalSystemController
{
public:
    // Note: Really only a 12 bit Flag type, but we have to round up to a native integer width
    using InletStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::HJTypes::ShoreChargingInletStatusFlagID>;

    // PENDING: Only supports up to 2 electrical systems:
    static constexpr uint32_t MaximumElectricalSystemCount = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystems;

    /// @attribute Handler(SystemModelUpdated, Function)
    ///
    static void HandleSystemModelUpdated();

    /// Tick - send the next message if required
    ///
    /// @attribute Handler(CommandTick, 50)
    static void Tick();

    /// @attribute Handler(ElectricalSystemControlInputUpdated, Function)
    ///
    static void HandleElectricalSystemControlInputUpdated( HamJet::Models::SystemModels::AVX3::OperatorHMI& operatorHMI,
                                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(AlarmResetUpdated, Function)
    ///
    static void HandleAlarmResetUpdated( HamJet::Models::SystemModels::AVX3::OperatorHMI& operatorHMI,
                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    static void UpdateAndSendAggregatedElectricalSystemStatus();

    static bool ShoreChargingStartButtonIsAvailable() { return !_lockAndChargePermissionGranted; }
    static bool ShoreChargingStopButtonIsAvailable() { return _lockAndChargePermissionGranted; }

    static bool StopIsInProgress();

    static ElectricalSystemOperationController::StartStopInputAvailability ElectricalSystemStartStopInputsAvailable( HamJet::Types::HJTypes::ElectricalSystemScope scope )
    {
        const auto* pcontroller = _operationControllers.At( scope );
        return ( pcontroller != nullptr ) ? pcontroller->StartStopAvailability() : ElectricalSystemOperationController::StartStopInputAvailability{};
    }

    static ElectricalSystemOperationController::GensetWarmUpInputAvailability GensetWarmUpInputsAvailable( HamJet::Types::HJTypes::ElectricalSystemScope scope )
    {
        const auto* pcontroller = _operationControllers.At( scope );
        return ( pcontroller != nullptr ) ? pcontroller->GensetWarmUpAvailability() : ElectricalSystemOperationController::GensetWarmUpInputAvailability{};
    }

private:
    // PENDING: As per-Scope is now the majority here, if we ever need to support more than 2 scopes
    // it might be worth making the ButtonMap a MultiMap rather than extending it with more hand-coded indices.
    // For now an explicit 1, 2 here isn't so bad IMO.
    enum class ButtonFunction
    {
        ClearElectricalSystemFaults1 = 0,
        ClearElectricalSystemFaults2,
        ShoreChargingStart,
        ShoreChargingStop,
        ElectricalSystemStop1,
        ElectricalSystemStop2,
        ElectricalSystemSwitchboardStart1,
        ElectricalSystemSwitchboardStart2,
        ElectricalSystemGensetStart1,
        ElectricalSystemGensetStart2,
        BeginGensetWarmUp1,
        BeginGensetWarmUp2,
        CancelGensetWarmUp1,
        CancelGensetWarmUp2,
        Count,
        Invalid
    };

    enum class InputSource
    {
        OperatingPosition = 0,
        Associated,
        Count
    };

    struct ControlInputSource
    {
        InputSource Source;
        bool IsAtInControlOperatingPosition;
        bool IsAtInControlStation;
    };

    struct AggregatedElectricalSystem
    {
        using ElectricalSystemSpan = HamJet::RTE::Collections::Span<HamJet::Models::SystemModels::AVX3::ElectricalSystemLookup::ElectricalSystemMap::const_iterator>;

        AggregatedElectricalSystem();

        // Add a single Electrical System, represented by a collection of Electrical System models (one per Interface to the same Electrical System),
        // and whether charge permission has expired for that System.
        void AddElectricalSystem( ElectricalSystemSpan electricalSystems, bool chargePermissionHasExpired );

        HamJet::Types::HJTypes::ShoreChargingChargeState ChargeState() const;
        // These functions exist just to provide an easier to read interpretation of the various internal _any... flags:
        bool ChargePermissionHasBeenUsed() const { return _anyChargingComplete; }
        bool ChargePermissionIsStillRequired() const
        {
            return _anyWaitingToBePluggedIn ||
                StatusFlags.Contains( InletStatusFlags::EnumT::PlugConnected );
        }
        bool AllChargePermissionHasExpired() const { return !_anyNotExpired; }
        bool AllSourcesAreDysfunctional() const { return !_anySourceFunctional; }

        InletStatusFlags StatusFlags = {};
        HamJet::Types::HJTypes::PowerUltraHighBipolar TotalChargePower = HamJet::Types::HJTypes::PowerUltraHighBipolar::Error;

    private:
        uint32_t _currentChargeStateIndex;
        bool _anyWaitingToBePluggedIn = false;
        bool _anyChargingComplete = false;
        bool _anySourceFunctional = false;
        bool _anyNotExpired = false;
    };

    // Button receivers. Although these latch to the buttonID, we need a separate set for input from
    // associated Operator HMIs because we expect that simultaneously with input from the operating-position OperatorHMI
    // Buttons identified by UserHMI::GlobalIndex()
    using ButtonID = uint8_t;
    using ButtonMap = HamJet::RTE::Collections::EnumMap<ButtonFunction, LatchingDiscreteButtonReceiver<ButtonID>, ButtonFunction::Count>;
    using InputSourceMap = HamJet::RTE::Collections::EnumMap<InputSource, ButtonMap, InputSource::Count>;

    static void UpdateShoreChargingControl( const AggregatedElectricalSystem& aggregatedSystem );

    static void SendDemand();

    static ControlInputSource DetermineControlInputSource( HamJet::Models::SystemModels::AVX3::OperatorHMI& operatorHMI );

    static void UpdateElectricalSystemOperationControllers();

    static bool TryStartNextElectricalSystemOperation();

    static inline InputSourceMap _buttonReceivers;
    // For the Burst On Change sender, all time values in milliseconds.
    // Normally a slow rate PG (and treated as such by the System Model), but bursts 3x50ms on change.
    static constexpr uint32_t _BurstSendRate = 50;
    static constexpr uint32_t _NormalSendRate = 1000;
    static const uint32_t _OnChangeSends = 3;
    static BurstOnChangeSender _demandSender;
    // We only have one Sender, so can only burst one thing at a time. But we queue all Operations on a per-System basis, rather than dropping.
    static BurstEventSender<HamJet::Protocols::AVX3Protocol::ElectricalSystemOperation> _operationSender;

    static inline bool _lockAndChargePermissionGranted = false;
    static ElectricalSystemOperationControllerMap _operationControllers;
};
}
