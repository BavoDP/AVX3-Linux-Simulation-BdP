/// Manages the state of a Danfoss electrical system
///

#pragma once

// Includes
#include <stdint.h>

#include "DanfossECSTypes/Types.h"

#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Timing/DeferredActionTimer.h"

#include "ElectricalSystemManager.h"
#include "DanfossModuleManager.h"
#include "DanfossECSModelManager.h"

// Types
namespace AVX3
{
class DanfossElectricalSystemManager : public ElectricalSystemManager
{
public:

    DanfossElectricalSystemManager();
    ~DanfossElectricalSystemManager() override = default;

    /// Tick the manager
    /// Inheriting classes should implement TickInstance if they want to be ticked too - it
    /// will be called at the end of this method
    ///
    void Tick() override final;

    /// Has the ECS live counter expired (i.e. not been updated for longer than the timeout)
    ///
    /// @return bool  True on expiry
    ///
    bool ECSTimeout() const override
    {
        return DanfossECSModelManager::Instance().HasTimeoutFault();
    }

    ExternalSystemInterface ExternalCommunicationInterface() const override
    {
        return ExternalSystemInterface::Ethernet;
    }

    /// @see ElectricalSystemManager::StartStopStatus
    ///
    HamJet::Types::AVX3Types::ElectricalSystemStartStopStatus StartStopStatus() const override;

    /// The Scope of the Electrical System managed by this manager
    ///
    HamJet::Types::HJTypes::ElectricalSystemScope Scope() const override;

    /// Is the Insulation Monitor currently enabled?
    ///
    HamJet::Types::HJTypes::Discrete InsulationMonitorState() const override;

    /// Handler for changes to the Operating Condition to clear any commands on existing Stopped
    ///
    /// @param psignallingSTM    Pointer to the OperatingConditionSTM
    /// @param previous          Previous state of the state machine
    /// @param current           Current (new) state of the state machine
    ///
    ///
    void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                  OperatingConditionSTM::State previous,
                                                  OperatingConditionSTM::State current ) override;

    /// Handle change in Electric Machine Mode Output
    ///
    void HandleElectricMachineModeOutputUpdated( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                 HamJet::Types::HJTypes::ElectricMachineMode currentMode ) override {};

    /// Handle change in Electrical System Demand
    ///
    void HandleElectricalSystemDemandUpdated( HamJet::Models::SystemModels::AVX3::ElectricalSystemController& electricalSystemController,
                                              const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags ) override;

    /// Manually control the electrical system requests (e.g. module manual enable/disable, clear faults)
    /// Only obeyed when stopped
    ///
    bool HandleCommand( const HamJet::Protocols::AVX3Protocol::ElectricalSystemControlOutputParameterPairs& fields,
                        HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack ) override;

    /// Manually control the electrical system parameters
    /// Only obeyed when stopped
    ///
    bool HandleCommand( const HamJet::Protocols::AVX3Protocol::ElectricalSystemParametersOutputParameterPairs& fields,
                        HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack ) override;

    /// Manually control individual electrical system component outputs
    /// Only obeyed when overridden
    ///
    bool HandleCommand( const HamJet::Protocols::AVX3Protocol::ElectricalSystemModuleManualControlOutputParameterPairs& fields,
                        HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack ) override;

    /// Handle an Electrical System Reset
    ///
    bool HandleResetRequest( const ResetRequest& request ) override;

    /// Handle Electrical System Start/Stop Requests
    ///
    void HandleStartStopRequest( const StartStopRequest& request ) override;

    /// @see ElectricalSystemManager::SystemResetIsRequired
    ///
    bool SystemResetIsRequired() const override;

    /// @see ElectricalSystemManager::AvailableElectricMachineModes
    ///
    HamJet::Types::HJTypes::ElectricMachineModeFlags AvailableElectricMachineModes( HamJet::Types::HJTypes::PropulsionLineLocation location ) override;

    /// Low and high DC-Link voltage faults
    /// Faults are only flagged as present if we expect nominal DC-Link voltage
    /// but aren't getting it - e.g. battery connected and DC-DC converter online
    /// If the battery disconnects or the converter goes offline these faults WON'T
    /// be reported - we have other fault responses for those cases.
    /// Additionally if the corresponding limit parameter is out of range, or
    /// the DC-Link voltage rise time parameter is out of range, the fault will
    /// never be flagged.
    /// Also note that there are NO leaky buckets applied here. Those are applied at the level of Errors.
    /// PENDING - Add node record checks for these parameters
    ///
    bool DCLinkLowVoltageWarningIsPresent() const override;
    bool DCLinkLowVoltageIsPresent() const override;
    bool DCLinkHighVoltageWarningIsPresent() const override;
    bool DCLinkHighVoltageIsPresent() const override;
    bool DCLinkVoltageMeasurementFaultIsPresent() const override;
    bool ExpectNominalDCLinkVoltage() const override;

    HamJet::Types::HJTypes::VoltageVeryHigh DCLinkVoltage() const override;

    bool AllowShoreCharging() const override;
    HamJet::Types::HJTypes::CurrentBipolarUltraHigh ShoreChargingCurrentLimit() const override;
    HamJet::Types::HJTypes::Discrete EnergyStorageSystemStatus() const override;

    HamJet::Types::AVX3Types::ElectricalSystemPowerMode ElectricalSystemPowerModeFeedback() const override
    {
        return HamJet::Types::AVX3Types::ElectricalSystemPowerMode::NotFitted;
    }
    bool EnergyStorageSystemHasFault() const override;
protected:
    static constexpr bool _Debug = false;

    /// Internal tracking for the status of the Start/Stop operation
    /// Derived classes are responsible for calling BeganStartStopCommand when they
    /// begin a mode transition (or other command) to action it, and ConcludedStartStopCommand
    /// when that has concluded - successfully or otherwise. For Genset starts, we also need
    /// to wait for the House Load to start-up before calling the operation complete.
    /// On Fullers, this happens automatically after the mode command has completed.
    ///
    enum class StartStopOperationStatus
    {
        None,
        Pending,
        CommandInProgress,
        WaitingForHouse
    };

    void BeganStartStopCommand();
    void EndedStartStopCommand( bool completed );

    StartStopOperationStatus GetStartStopOperationStatus() const { return _startStopStatus; }
    std::optional<StartStopType> CurrentStartStopOperation() const { return _currentlyActiveStartStop; }

    bool DCLinkHasFollowedUp( StartStopType operation ) const;

    bool ParametersAreSet() const;

    virtual void TickInstance() {};

    virtual void SetEnableDisableOverride( uint16_t enableRequest, uint16_t disableRequest ) {};
    virtual void ClearEnableDisableOverride() {};

    virtual void HandleEnteredOperational() {};
    virtual void HandleExitedOperational() {};
    virtual void HandleExitedStopped() {};

    virtual void HandleEnergyStorageSystemReset() {};

    // Latch to the last-updated Electrical System Controller. As this can be either from a Propulsion-Line or Remote Controller,
    // this saves an exhaustive lookup.
    const HamJet::Models::SystemModels::AVX3::ElectricalSystemController* _pelectricalSystemController;

private:
    // This is intentionally quite long. It used to be shorter, but there's no
    // real safety need for commands to be cleared within a few seconds of the command expiring.
    // The expectation is that the user would normally command back to a safe state (e.g. Off)
    // when they're done. Also, we clear commands when leaving Stopped which covers the case of FST dropping out.
    // In an emergency, there are other means to disconnect the DC-Link (such as E-Stops).
    // The consequence of incorrectly clearing a command due to flaky commanding is worse than not clearing a command promptly when it stops being sent
    static constexpr uint32_t _CommandExpiryTime = 10'000;

    void IncrementAVXLiveCounter();

    void WriteParameters();

    void ClearElectricalSystemControlOutputCommand();

    void UpdateChargingRegisters();

    void CheckDCLinkStatus();

    HamJet::RTE::Timing::DeferredActionTimer _controlOutputCommandTimer;
    HamJet::RTE::Patterns::Functor<DanfossElectricalSystemManager, void> _clearControlOutputCommand;

    HamJet::RTE::Timing::DeferredActionTimer _parametersOutputCommandTimer;
    HamJet::RTE::Patterns::Functor<DanfossElectricalSystemManager, void> _clearParametersOutputCommand;

    // When this timer is expired, we expect nominal DC-Link voltage
    HamJet::RTE::Timing::ExpiryTimer _expectNominalDCLinkVoltageTimer;

    HamJet::RTE::Timing::ExpiryTimer _waitingForHouseLoad;

    // Our live counter (heartbeat) that we send to the ECS
    uint16_t _avxLiveCounter;

    DanfossControlModuleManager _moduleManager;
    // Null for no Start/Stop currently active:
    std::optional<StartStopType> _currentlyActiveStartStop;
    StartStopOperationStatus _startStopStatus;
};

}

