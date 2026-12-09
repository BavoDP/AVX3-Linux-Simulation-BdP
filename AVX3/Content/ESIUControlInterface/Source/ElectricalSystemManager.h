/// Manages the state of the electrical system
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemModel/Layout/ElectricalSystemController.h"

#include "NMEA2000Protocol/Protocol.h"

#include "HJTypes/Flags.h"

#include "OperatingConditionSTM.h"
#include "ResetRequest.h"
#include "StartStopRequest.h"
#include "GensetWarmUpRequest.h"
#include "ExternalSystemInterface.h"

// Types
namespace AVX3
{
    class ElectricalSystemManagerDiagnostics
    {
    public:
        virtual uint16_t ModuleManualEnableRequestCount() const { return 0; }
        virtual uint16_t ModuleManualDisableRequestCount() const { return 0; }

        virtual bool DCLinkLowVoltageWarningIsPresent() const { return false; }
        virtual bool DCLinkLowVoltageIsPresent() const { return false; }
        virtual bool DCLinkHighVoltageWarningIsPresent() const { return false; }
        virtual bool DCLinkHighVoltageIsPresent() const { return false; }
        virtual bool DCLinkVoltageMeasurementFaultIsPresent() const { return false; }
        virtual bool CommandToModeNotAccepted( HamJet::Types::DanfossECSTypes::SeriesMode mode ) const { return false; }
        virtual bool CommandToModeTimedOut( HamJet::Types::DanfossECSTypes::SeriesMode mode ) const { return false; }
        virtual bool ResetToModeNotAccepted( HamJet::Types::DanfossECSTypes::SeriesMode mode ) const { return false; }
        virtual bool ResetToModeTimedOut( HamJet::Types::DanfossECSTypes::SeriesMode mode ) const { return false; }
        virtual bool ChangedToModeUnexpectedly( HamJet::Types::DanfossECSTypes::SeriesMode mode ) const { return false; }
        /// Is the Insulation Monitor currently enabled?
        /// May be NotFitted when the Electrical System Integration does not include the means to detect (or influence) this.
        ///
        virtual HamJet::Types::HJTypes::Discrete InsulationMonitorState() const { return HamJet::Types::HJTypes::Discrete::NotFitted; }
        virtual bool DCLinkFailedToGoOffline() const { return false; }
        virtual bool EnergyStorageSystemFailedToConnect() const { return false; }
        virtual bool EnergyStorageSystemFailedToFullyConnect() const { return false; }
        virtual bool GeneratorFailedToStart() const { return false; }
    };

    static ElectricalSystemManagerDiagnostics DefaultElectricalSystemManagerDiagnostics;

    class BatteryStringCycler;

class ElectricalSystemManager : public ElectricalSystemManagerDiagnostics
{
public:

    virtual ~ElectricalSystemManager() = default;

    /// Tick the manager - expected to be called every 100 ms
    ///
    virtual void Tick() = 0;
    static constexpr uint32_t ExpectedTickRate = 100;

    /// Returns true if the ECS Timeout Fault should be triggered.
    ///
    virtual bool ECSTimeout() const = 0;

    /// Returns the interface used for communicating with the External System
    ///
    virtual ExternalSystemInterface ExternalCommunicationInterface() const = 0;

    /// Is the electrical system ready to use (e.g. we can start using or generating power).
    /// May be NotFitted when the Electrical System Integration does not include the means to detect (or influence) this.
    ///
    virtual HamJet::Types::HJTypes::OperationalStatus DCLinkStatus() const = 0;

    /// Should we expect to see nominal voltage on the DC-Link?
    /// Will return false if the Electrical System Integration does not include the means to detect this
    ///
    virtual bool ExpectNominalDCLinkVoltage() const = 0;

    /// The Status of the House Load Inverter(s) (supplying the Hotel from this Electrical System's DC-Link).
    /// May be NotFitted when the Electrical System has no Hotel Inverter,
    /// or when the Integration does not include the means to detect this.
    ///
    virtual HamJet::Types::HJTypes::OperationalStatus HouseLoadStatus() const = 0;

    /// The Status of the Genset Engine (supplying power to this Electrical System's DC-Link).
    /// May be NotFitted when the Electrical System has no Genset,
    /// or when the Integration does not include the means to detect this.
    /// PendingOnline in this case specifically means that the Engine is running, but not yet ready to load.
    ///
    virtual HamJet::Types::HJTypes::OperationalStatus GensetEngineStatus() const = 0;

    /// The Status of the Genset Inverter(s) (supplying power to this Electrical System's DC-Link)?
    /// May be NotFitted when the Electrical System has no Genset,
    /// or when the Integration does not include the means to detect this.
    ///
    virtual HamJet::Types::HJTypes::OperationalStatus GensetInverterStatus() const = 0;

    /// Do we have Switchboard power available to use (to power the ESS controllers)?
    /// May be NotFitted when the Electrical System Integration does not include the means to detect (or influence) this,
    /// or when there is no Switchboard Power fitted.
    ///
    virtual HamJet::Types::HJTypes::Discrete SwitchboardAvailability() const = 0;

    /// Do we have Gensets available to use (including to bring up the DC-Link and Switchboard from a dead-ship scenario)?
    /// May be NotFitted when the Electrical System Integration does not include the means to detect (or influence) this,
    /// or when there are no Gensets fitted.
    ///
    virtual HamJet::Types::HJTypes::Discrete GensetAvailability() const = 0;

    /// Is the electrical system ready to use (e.g. we can start power flow into/out of the batteries).
    /// May be NotFitted when the Energy Storage System Integration does not include the means to detect (or influence) this.
    ///
    virtual HamJet::Types::HJTypes::Discrete EnergyStorageSystemStatus() const = 0;

    /// Reports the status of any in progress Electrical System Start/Stop (either via Switchboard or Genset).
    /// Will be None when no Start/Stop Operation is in progress.
    /// Will be NotFitted when the Electrical System Integration does not include the means to detect (or influence) this.
    /// If there is no Start/Stop Operation in progress, the final state of the Electrical System can be determined by the DC-Link Status.
    ///
    virtual HamJet::Types::AVX3Types::ElectricalSystemStartStopStatus StartStopStatus() const = 0;

    /// The Status of the Genset, specifically as regards to the Warm-Up operation.
    /// Reports whether there is currently a Warm-Up in progress, or if the Genset is Online/Offline.
    ///
    virtual HamJet::Types::HJTypes::Discrete GensetWarmUpStatus() const = 0;

    /// The Scope of the Electrical System managed by this manager
    ///
    virtual HamJet::Types::HJTypes::ElectricalSystemScope Scope() const = 0;

    /// Get whether the Powerplant is currently required.
    /// Does not include the effect of any possible delays on actually enabling or disabling the powerplant,
    /// this represents the simple condition of whether it's required.
    ///
    /// This does not make sense for all Electrical System types, as some do not provide the means to enable or disable the Powerplant.
    /// Therefore there is a default implementation provided, but this is not expected to be needed at runtime.
    ///
    virtual bool PowerplantIsRequired() const { return false; }

    /// Handler for changes to the Operating Condition to clear any commands on existing Stopped
    ///
    virtual void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                          OperatingConditionSTM::State previous,
                                                          OperatingConditionSTM::State current ) = 0;

    /// Handle the Electric Machine Mode Ouput being updated
    ///
    virtual void HandleElectricMachineModeOutputUpdated( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                         HamJet::Types::HJTypes::ElectricMachineMode currentMode ) = 0;

    /// Handle the Electrical System Demand being updated
    ///
    virtual void HandleElectricalSystemDemandUpdated( HamJet::Models::SystemModels::AVX3::ElectricalSystemController& electricalSystemController,
                                                      const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags ) {}

    /// Command Handlers: All named `HandleCommand`, varying only by the Fields type, to create a uniform overload set.
    /// These are all only obeyed when stopped. Not all Electrical Systems will support all commands, so a default
    /// "Nack" implementation is provided here.

    /// Manually control the electrical system requests (e.g. module manual enable/disable, clear faults)
    ///
    virtual bool HandleCommand( const HamJet::Protocols::AVX3Protocol::ElectricalSystemControlOutputParameterPairs& fields,
                                HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack )
    {
        ack.PGNErrorCode = HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement::NotSupported;
        return true;
    }

    /// Manually control the electrical system parameters
    ///
    virtual bool HandleCommand( const HamJet::Protocols::AVX3Protocol::ElectricalSystemParametersOutputParameterPairs& fields,
                                HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack )
    {
        ack.PGNErrorCode = HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement::NotSupported;
        return true;
    }

    /// Manually control the electrical system series hybrid outputs
    ///
    virtual bool HandleCommand( const HamJet::Protocols::AVX3Protocol::ElectricalSystemSeriesHybridOutputParameterPairs& fields,
                                HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack )
    {
        ack.PGNErrorCode = HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement::NotSupported;
        return true;
    }

    /// Manually control individual electrical system module control outputs
    ///
    virtual bool HandleCommand( const HamJet::Protocols::AVX3Protocol::ElectricalSystemModuleManualControlOutputParameterPairs& fields,
                                HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack )
    {
        ack.PGNErrorCode = HamJet::Types::NMEA2000Types::ErrorCodesAcknowledgement::NotSupported;
        return true;
    }

    /// Handlers for Electrical System Operations.
    /// Expected to be called ONCE per new request. Simply ignored if not supported.
    /// HandleResetRequest will only be called for components relevant to the Electrical System,
    /// and returns true if the request was handled
    ///
    virtual bool HandleResetRequest( const ResetRequest& request ) { return false; }
    virtual void HandleStartStopRequest( const StartStopRequest& request ) {}
    virtual void HandleGensetWarmUpRequest( const GensetWarmUpRequest& request ) {}

    /// Inform the Electrical System Manager that a Reset has been handled.
    /// This may or may not have been for a component related to the Electrical System
    ///
    virtual void AnyResetRequestHandled() {};

    /// Returns true if we expect that a system-level reset can be asserted.
    /// A system level reset is available if any latched fault has occurred which can potentially be cleared
    /// via a reset.
    ///
    virtual bool SystemResetIsRequired() const { return false; }

    /// Determine which Electric Machine Modes are currently available based on
    /// the state of the Electrical System
    ///
    virtual HamJet::Types::HJTypes::ElectricMachineModeFlags AvailableElectricMachineModes( HamJet::Types::HJTypes::PropulsionLineLocation location ) = 0;

    virtual HamJet::Types::HJTypes::VoltageVeryHigh DCLinkVoltage() const = 0;

    /// Is the Electrical System ready for Shore Charging?
    /// At a minimum, requires the Energy Storage System to be connected and the DC-Link voltage to be nominal.
    /// Depending on the integration this may also involve interlocks on other producers/consumers, or transitioning to the correct
    /// mode to be ready to accept power from the shore. These conditions may be satisfied by user actions, or performed autonomously
    /// in response to the Plug being Locked.
    ///
    /// This is used to report the "HV Ready" status flag to the charge controller, which triggers the Shore side to pre-charge.
    ///
    /// This does not include the Insulation Monitor State, which is used later in the sequence for "Charge Permission",
    /// triggering the Charge Controller to close to contactors between the vessel DC-Link and the Shore supply.
    ///
    /// If this becomes false during Shore Charging, the charge sequence will be stopped by the controller as an E-Stop.
    ///
    virtual bool IsReadyForShoreCharging() const = 0;

    /// Does the Electrical System currently allow shore charging?
    /// An Electrical System can be ready for shore charging, but still need to prevent it.
    /// For example, it may need to not allow it temporarily while it is disabling the insulation monitor.
    /// It may also wish to stop Shore Charging from continuing due to a fault.
    ///
    /// This is used to condition the "Charge Permission" status flag to the charge controller,
    /// which allows the transition from pre-charge to charge.
    ///
    /// If this becomes false during Shore Charging, the charge sequence will be stopped by the controller using a normal stop.
    ///
    virtual bool AllowShoreCharging() const { return false; }

    virtual HamJet::Types::HJTypes::CurrentBipolarUltraHigh ShoreChargingCurrentLimit() const = 0;

    /// Returns the currently active power mode, i.e., the active energy source.
    ///
    virtual HamJet::Types::AVX3Types::ElectricalSystemPowerMode ElectricalSystemPowerModeFeedback() const = 0;

    virtual bool EnergyStorageSystemHasFault() const { return false; }

    /// Return true if the Battery String referred to by the cycler has SOC at or below
    /// the "dead flat" limit, and the Generator has been started to prevent further discharge
    /// Once true, this will latch until the SOC is above the "flat" limit again
    ///
    virtual bool BatteryStringIsDeadFlatAndGeneratorStarted( const BatteryStringCycler& cycler ) const { return false; }

    /// Return true if the Battery String referred to by the cycler has SOC at or below
    /// the "dead flat" limit, but the Generator has not been started - either because
    /// it failed to start, or because it was already running.
    /// Once true, this will latch until the SOC is above the "flat" limit again
    ///
    virtual bool BatteryStringIsDeadFlatAndGeneratorAlreadyRunningOrFailedToStart( const BatteryStringCycler& cycler ) const { return false; }

    /// Return true if the Battery String referred to by the cycler has SOC at or below
    /// the "flat" limit.
    /// Will return false if either of the DeadFlat methods return true.
    ///
    virtual bool BatteryStringIsFlat( const BatteryStringCycler& cycler ) const { return false; }

    /// This is used to trigger AlarmGeneratorStartedUnexpectedly.
    ///
    virtual bool GeneratorStartedUnexpectedly() const { return false; }

    /// This is used to trigger AlarmGeneratorStoppedUnexpectedly.
    ///
    virtual bool GeneratorStoppedUnexpectedly() const { return false; }

    /// This is used to trigger AlarmGeneratorEmergencyStart.
    ///
    virtual bool GeneratorStartedDueToBatteryFault() const { return false; }

protected:

    /// Signal, to anyone that cares, that a Start/Stop operation has been concluded
    /// either successfully or unsuccessfully.
    ///
    /// @attribute Trigger(StartStopOperationConcluded, Function)
    ///
    static void StartStopOperationConcluded( bool operationSucceeded );
};

}

