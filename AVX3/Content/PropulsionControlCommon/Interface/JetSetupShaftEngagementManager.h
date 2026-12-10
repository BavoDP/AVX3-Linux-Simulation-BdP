
#pragma once

#include "NMEA2000Comms/Commander.h"
#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemModel/Physical/Nodes/Node.h"
#include "AVX3SystemModel/Layout/PropulsionLine/ElectricMachineInterface.h"
#include "AVX3SystemModel/Layout/Source/Source.h"
#include "GearboxSTM.h"
#include "HamRTime/Timing/Timer.h"
#include "OperatingConditionSTM.h"
#include "HamRTime/Patterns/Hermit.h"

namespace AVX3
{
class JetSetupShaftEngagementManager : public HamJet::RTE::Patterns::Hermit<JetSetupShaftEngagementManager>
{
public:
    JetSetupShaftEngagementManager();

    void OnGroupFunctionSuccess( HamJet::Comms::NMEA2000::GroupFunction* pfunction );

    void OnGroupFunctionError( HamJet::Comms::NMEA2000::GroupFunction* pfunction );

    void UpdateElectricMachineFeedback( HamJet::Types::HJTypes::RPMBipolar rpm );

    bool TrySetEngagementTimeout( HamJet::Types::HJTypes::TimeInterval timeout );

    /// @attribute Handler(GroupFunctionSuccess, Function)
    ///
    static void HandleGroupFunctionSuccess( HamJet::Comms::NMEA2000::GroupFunction* pfunction );

    /// @attribute Handler(GroupFunctionError, Function)
    ///
    static void HandleGroupFunctionError( HamJet::Comms::NMEA2000::GroupFunction* pfunction );

    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void TickJetSetupShaftEngagement();

    /// @attribute Handler(ElectricMachineFeedbackUpdated, Function)
    ///
    static void HandleElectricMachineFeedbackUpdated( HamJet::Models::SystemModels::AVX3::ElectricMachineInterface& owner,
                                                      const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// This interface allows FieldSupport, the SDU, or the LCU to control the ShaftEngagement state when stopped.
    ///
    /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetSetupShaftEngagementOutput)
    ///
    static bool HandleJetSetupShaftEngagementOutputCommand(
        const HamJet::Protocols::AVX3Protocol::JetSetupShaftEngagementOutputParameterPairs& fields,
        HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
    ///
    static void HandleOperatingConditionSTMStateChanged( const AVX3::OperatingConditionSTM* psignallingSTM,
            AVX3::OperatingConditionSTM::State previous, AVX3::OperatingConditionSTM::State current );

    // For Diagnostics:
    // Returns an enum indicating the ShaftEngagement state. This is polled by FieldSupport to determine when the
    // transition has completed/failed.
    static HamJet::Types::AVX3Types::JetSetupShaftEngagementState ShaftEngagementState();

    static HamJet::Types::AVX3Types::JetSetupShaftEngagementError GetLastError();

private:
    void Tick();
    void SetTargetState( HamJet::Types::HJTypes::GearboxState state );
    bool IsActive();
    void HandleError( HamJet::Types::AVX3Types::JetSetupShaftEngagementError error );
    HamJet::Types::AVX3Types::JetSetupShaftEngagementState GetShaftEngagementState();

    bool JetShaftIsEngaged();
    bool JetShaftIsDisengaged();

    void CommandShaftEngagementIdle();
    void CommandShaftEngagementDrive();
    void CommandShaftEngagementNeutral();
    void StartGearChangeTimer();
    void StopGearChangeTimer();
    void GearChangeTimerExpired();

    void SetGearboxDemand( HamJet::Types::HJTypes::GearboxState state );
    void CommandElectricMachineToIdle();
    bool ElectricMachineFeedbackIsIdle() const;
    bool ElectricMachineFeedbackIsStopped() const;
    const HamJet::Models::SystemModels::AVX3::NodeNetworkInfo* FindESIUNetworkInfo() const;
    bool GearShiftIsInhibited() const;

    HamJet::Types::HJTypes::GearboxState _targetState;

    HamJet::Comms::NMEA2000::Commander _electricMachineCommander;
    HamJet::Protocols::AVX3Protocol::ElectricMachineOutputParameterPairs _emOutputParameters;

    HamJet::Types::HJTypes::RPMBipolar _rpmDemand;
    HamJet::Types::HJTypes::RPMBipolar _rpmFeedback;

    HamJet::RTE::Patterns::Functor<JetSetupShaftEngagementManager, void> _gearChangeTimerCallback;
    HamJet::RTE::Timing::Timer _gearChangeTimer;
    HamJet::Types::HJTypes::TimeInterval _gearChangeTimeout;

    HamJet::Types::AVX3Types::JetSetupShaftEngagementError _lastError;

    static constexpr HamJet::Types::HJTypes::RPMBipolar _rpmFeedbackTolerance = HamJet::Types::HJTypes::RPMBipolar::FromConstant( 10 );
    static constexpr bool _Trace = false;
};
}
