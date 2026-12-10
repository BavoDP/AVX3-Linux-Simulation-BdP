/// An electric propulsion-line in the Danfoss ECS model
/// An electric propulsion-line consists of an electric machine and one or more
/// inverters
///
/// The electric machine may be controlled by specifying either a power,
/// an RPM or a torque reference. In the case of power, positive values
/// indicate PTI (the EM drives the shaft) and negative values PTO (the EM acts
/// as a generator and draws power from the shaft).
///
#pragma once

#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Patterns/Visitor.h"

#include "HJTypes/Flags.h"

#include "SystemModelBase/IndexedSystemFunction.h"

#include "DanfossECSModel/ElectricMachine.h"
#include "DanfossECSTypes/Convert.h"
#include "DanfossECSModel/Inverter.h"
#include "DanfossECSModel/ControlModule.h"

namespace HamJet::Models::System::DanfossECS
{

class DanfossECSModel;
class SystemControl;

class ElectricPropulsionLine : public IndexedSystemFunction
{
public:
    using BindingFields = HamJet::Types::DanfossECSTypes::ElectricPropulsionLineBinding2::Fields;
    using Binder = HamJet::Models::System::IBinder<HamJet::Types::DanfossECSTypes::ElectricPropulsionLineBinding2>;

    ElectricPropulsionLine( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex globalIndex,
                            const HamJet::Types::HJTypes::PropulsionLineLocation location,
                            const Binder& binder,
                            HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex emIndex,
                            const ElectricMachine::Binder& emBinder,
                            HamJet::Comms::Modbus::ModbusTCPClient &client,
                            HamJet::Comms::Modbus::ModbusTCPClient &highRateClient )
        : IndexedSystemFunction{ globalIndex },
          _location{ location },
          _moduleState{ binder.BindRegister( BindingFields::ModuleState ), client },
          _mode{ binder.BindRegister( BindingFields::PropulsionMode ), client },
          _allowedModes{ binder.BindRegister( BindingFields::AllowedPropulsionModes ), client },
          _vesselRequirements{ binder.BindRegister( BindingFields::VesselRequirements ), client },
          _propulsionState{ binder.BindRegister( BindingFields::PropulsionState ), client },
          _remoteControlStatus{ binder.BindRegister( BindingFields::RemoteControlStatus ), client },
          _powerFeedback{ binder.BindRegister( BindingFields::PowerFeedback ), highRateClient },
          _torqueFeedback{ binder.BindRegister( BindingFields::TorqueFeedback ), highRateClient },
          _rpmFeedback{ binder.BindRegister( BindingFields::RPMFeedback ), highRateClient },
          _driveReference{ binder.BindRegister( BindingFields::DriveReference ), client },
          _torquePercent{ binder.BindRegister( BindingFields::TorquePercent ), client },
          _motorFault{ binder.BindRegister( BindingFields::MotorFault ), client },
          _motorWarning{ binder.BindRegister( BindingFields::MotorWarning ), client },
          _notification{ binder.BindRegister( BindingFields::Notification ), client },
          _v2ModuleState{ binder.BindRegister( BindingFields::PropulsionModuleState ), client },
          _rcsPropulsionReady{ binder.BindRegister( BindingFields::RCSPropulsionReady ), client },
          _rcsPropulsionRunning{ binder.BindRegister( BindingFields::RCSPropulsionRunning ), client },
          _rcsIsInControl{ binder.BindRegister( BindingFields::RCSIsInControl ), client },
          _rcsReferenceOut{ binder.BindRegister( BindingFields::RCSReferenceOut ), client },
          _rcsReferenceIn{ binder.BindRegister( BindingFields::RCSReferenceIn ), client },
          _rcsControlStationStatus{ binder.BindRegister( BindingFields::RCSControlStationStatus ), client },
          _rcsControlNotification{ binder.BindRegister( BindingFields::RCSControlStationNotification ), client },
          _remoteControlRequest{ binder.BindRegister( BindingFields::RemoteControlRequest ), client },
          _rcsRequestControl{ binder.BindRegister( BindingFields::RCSRequestControl ), client },
          _modeCommand{ binder.BindRegister( BindingFields::PropulsionModeCommand ), client },
          _rcsStart{ binder.BindRegister( BindingFields::RCSStart ), client },
          _rcsStop{ binder.BindRegister( BindingFields::RCSStop ), client },
          _powerReference{ binder.BindRegister( BindingFields::PowerReference ), client },
          _torqueReference{ binder.BindRegister( BindingFields::TorqueReference ), client },
          _rpmReference{ binder.BindRegister( BindingFields::RPMReference ), client },
          _liveCounter{ binder.BindRegister( BindingFields::LiveCounter ), client },
          _pparentSystem{ nullptr },
          _inverters(),
          _electricMachine{ emIndex, emBinder, client },
            _controlModule{ binder.BindRegister( BindingFields::ModuleManualStatus ),
                            binder.BindRegister( BindingFields::ModuleResetCommand ),
                            binder.BindRegister( BindingFields::ModuleManualCommand ),
                            client }
    {
    }

    /// Model items must host Visitors of IExternalSourceStatus& for all of the Sources
    /// and other Source Owners they own.
    /// @see HamJet::RTE::Patterns::IHost::Host()
    ///
    bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

    /// Model items must host Visitors of IndexedSystemFunction& for themselves
    /// and other System Function they own.
    /// @see HamJet::RTE::Patterns::IHost::Host()
    ///
    bool Host( HamJet::RTE::Patterns::IVisitor<IndexedSystemFunction&>& visitor ) override;

    // Properties
    HamJet::Types::HJTypes::PropulsionLineLocation Location() const { return _location; }

    // Sources

    // V1 & V2
    auto PowerFeedback() const { return _powerFeedback.DiscretionaryValue(); }
    auto TorqueFeedback() const { return _torqueFeedback.DiscretionaryValue(); }
    auto RPMFeedback() const { return _rpmFeedback.DiscretionaryValue(); }

    // V1 Only
    auto V1ModuleState() const { return _moduleState.DiscretionaryValue(); }
    auto Mode() const { return _mode.DiscretionaryValue(); }
    AllowedPropulsionLineModeFlags AllowedModes() const { return _allowedModes.Value( {} ); }
    VesselRequirementsFlags VesselRequirements() const { return _vesselRequirements.Value( {} ); }
    PropulsionStateFlags PropulsionState() const { return _propulsionState.Value( {} ); }

    // V2 Only
    auto RemoteControlStatus() const { return _remoteControlStatus.DiscretionaryValue(); }
    // "The propulsion ready signal is active only, when the drive is accepting a start signal.
    // After start signal received and propulsion starts running, ready will drop."
    auto RCSPropulsionReady() const { return _rcsPropulsionReady.DiscretionaryValue(); }
    auto RCSPropulsionRunning() const { return _rcsPropulsionRunning.DiscretionaryValue(); }
    auto RCSIsInControl() const { return _rcsIsInControl.DiscretionaryValue(); }
    auto RCSReferenceOut() const { return _rcsReferenceOut.DiscretionaryValue(); }
    auto RCSReferenceIn() const { return _rcsReferenceIn.DiscretionaryValue(); }
    RCSControlStationNotificationFlags RCSControlNotification() const { return _rcsControlNotification.Value( {} ); }
    RCSControlStationStatusFlags RCSControlStationStatus() const { return _rcsControlStationStatus.Value( {} ); }
    auto DriveReference() const { return _driveReference.DiscretionaryValue(); }
    auto TorquePercent() const { return _torquePercent.DiscretionaryValue(); }
    MotorFaultFlags MotorFaults() const { return _motorFault.Value( {} ); }
    MotorWarningFlags MotorWarnings() const { return _motorWarning.Value( {} ); }
    StartInterlockedNotificationFlags Notification() const { return _notification.Value( {} ); }
    auto V2ModuleState() const { return _v2ModuleState.DiscretionaryValue(); }


    // Sinks
    GenericSink<HamJet::Types::DanfossECSTypes::PropulsionMode>& ModeCommand() { return _modeCommand; }

    GenericSink<uint16_t>& RemoteControlRequest() { return _remoteControlRequest; }
    GenericSink<uint16_t>& RCSStart() { return _rcsStart; }
    GenericSink<uint16_t>& RCSStop() { return _rcsStop; }
    GenericSink<uint16_t>& RCSRequestControl() { return _rcsRequestControl; }
    // In addition to the System Controller's global IASLiveCounter, we also provide a per-Propulsion-Line Live Counter
    GenericSink<uint16_t>& LiveCounter() { return _liveCounter; }

    GenericSink<HamJet::Types::DanfossECSTypes::Power>& PowerReference() { return _powerReference; }
    GenericSink<HamJet::Types::DanfossECSTypes::Torque>& TorqueReference() { return _torqueReference; }
    GenericSink<HamJet::Types::DanfossECSTypes::RPM>& RPMReference() { return _rpmReference; }

    // Model

    void SetParentSystem( DanfossECSModel& parentSystem );
    const DanfossECSModel* ParentSystem() const { return _pparentSystem; }
    void AddInverter( PropulsionInverter& inverter ) { _inverters.Add( inverter ); }

    // According to AM @ Danfoss, the references not appropriate to a mode are
    // ignored, but should be set to safe values anyway. Safe values could be:
    //  - speed reference = current speed
    //  - torque reference = 0 (or current torque)
    //  - power reference = 0 (or current power)
    // Have chosen to set the torque and power references to current values, as this
    // avoids any potential odd behaviour if the mode change is written before the reference
    // is updated. Default to zero if the Modbus sources are unavailable for any reason (Dysfunctional or NotFitted)
    auto SafePowerReference() const { return _powerFeedback.Value( HamJet::Data::Utilities::Zero<HamJet::Types::DanfossECSTypes::Power> ); }
    auto SafeTorqueReference() const { return _torqueFeedback.Value( HamJet::Data::Utilities::Zero<HamJet::Types::DanfossECSTypes::Torque> ); }
    auto SafeRPMReference() const { return _rpmFeedback.Value( HamJet::Data::Utilities::Zero<HamJet::Types::DanfossECSTypes::RPM> ); }

    const PropulsionInverterVector& Inverters() const { return _inverters; }
    DanfossECS::ElectricMachine& ElectricMachine() { return _electricMachine; }
    const DanfossECS::ElectricMachine& ElectricMachine() const { return _electricMachine; }
    const DanfossECS::ControlModule& ControlModule() const { return _controlModule; }
    DanfossECS::ControlModule& ControlModule() { return _controlModule; }

    bool PowerControlIsFitted() const;
    bool TorqueControlIsFitted() const;
    bool RPMControlIsFitted() const;

    /// Is there some way of determining mode availability?
    ///
    bool ModeAvailabilityFeedbackIsFitted() const;

    /// Is there some way of determining remote control status?
    ///
    bool RemoteControlStatusIsFitted() const;

    /// Is Remote Control Active at the moment
    ///
    /// @return    NotFitted if we don't have registers fitted to tell,
    ///            On if Remote Control is active, Off otherwise
    ///
    HamJet::Types::HJTypes::Discrete RemoteControlIsActive() const;

    /// Operational Status of the Electric Propulsion Line
    ///
    HamJet::Types::HJTypes::OperationalStatus OperationalStatus() const;

    /// Does the Electric Propulsion Line have a fault?
    ///
    /// @return  True if either the system as a whole, the Electric Machine or
    ///          any of the Inverters have a fault
    ///
    bool HasFault() const;

    /// Does the Electric Propulsion Line have a cooling fault?
    ///
    bool CoolingIsNotOk() const;

    /// Has a fault been detected with the D-End Bearing temperature sensor?
    ///
    /// @return  True if the D-End Bearing temperature sensor has a fault,
    ///          false if not or if the required registers to determine this are not fitted.
    ///
    bool DBearingTemperatureIsInvalid() const;

    /// Has a fault been detected with the N-End Bearing temperature sensor?
    ///
    /// @return  True if the N-End Bearing temperature sensor has a fault,
    ///          false if not or if the required registers to determine this are not fitted.
    ///
    bool NBearingTemperatureIsInvalid() const;

    /// Is the Electric Propulsion Line under local control
    ///
    /// @return  True if any Inverter is under local control
    ///
    bool IsInLocal() const;

    /// Does the Electric Machine have a fault?
    ///
    bool ElectricMachineHasFault() const;

    /// Which Electric Machine modes is this Electric Propulsion Line configured
    /// to control, based on the bound registers?
    ///
    HamJet::Types::HJTypes::ElectricMachineModeFlags ControllableElectricMachineModes() const;

    /// Which Electric Machine modes is the ECS reporting as allowed at the present time?
    ///
    HamJet::Types::HJTypes::ElectricMachineModeFlags AllowedElectricMachineModes() const;

    HamJet::Types::HJTypes::ElectricMachineMode ModeFeedback() const;

    /// Are any of the AC-Isolators Closed?
    ///
    /// @return  True if any AC-Isolator is closed or not fitted
    ///
    bool AnyACIsolatorClosedOrNotFitted() const;

    HamJet::Types::HJTypes::MonitoredStatus EMNEndBearingTemperatureStatus() const;
    HamJet::Types::HJTypes::MonitoredStatus EMDEndBearingTemperatureStatus() const;
    HamJet::Types::HJTypes::MonitoredStatus EMUWindingTemperatureStatus() const;
    HamJet::Types::HJTypes::MonitoredStatus EMVWindingTemperatureStatus() const;
    HamJet::Types::HJTypes::MonitoredStatus EMWWindingTemperatureStatus() const;
    // Note - This will always return OK if we monitor the status of the U/V/W winding temperatures
    // separately, which is the case for V2
    HamJet::Types::HJTypes::MonitoredStatus EMWindingTemperatureStatus() const;
    bool RedundantPowerSupplyFailure() const;
    bool EmergencyStopInputFailure() const;

    /// Is a propulsion power limit in force?
    /// This may be either due to an inverter imposed limit (e.g. due to over-temperature or under-voltage derating)
    /// or a limit imposed by the ECS (e.g. to prevent battery discharge in Diesel-Electric mode)..
    /// For the latter case, the flag is system wide, so this particular propulsion-line may not be experiencing the limit
    /// right now.
    ///
    bool PropulsionPowerLimitIsActive() const;

private:
    const SystemControl* ParentSystemController() const;
    const EditronControlSystem* ParentEditronControlSystem() const;

    // Properties

    const HamJet::Types::HJTypes::PropulsionLineLocation _location;

    // Sources
    EnumModbusSource<HamJet::Types::DanfossECSTypes::V1ModuleState> _moduleState;
    EnumModbusSource<HamJet::Types::DanfossECSTypes::PropulsionMode> _mode;
    FlagsModbusSource<AllowedPropulsionLineModeFlags> _allowedModes;
    FlagsModbusSource<VesselRequirementsFlags> _vesselRequirements;
    FlagsModbusSource<PropulsionStateFlags> _propulsionState;
    EnumModbusSource<HamJet::Types::DanfossECSTypes::RemoteControlStatus> _remoteControlStatus;
    NumericModbusSource<HamJet::Types::DanfossECSTypes::Power> _powerFeedback;
    NumericModbusSource<HamJet::Types::DanfossECSTypes::Torque> _torqueFeedback;
    NumericModbusSource<HamJet::Types::DanfossECSTypes::RPM> _rpmFeedback;
    Int16ModbusSource _driveReference;
    NumericModbusSource<HamJet::Types::DanfossECSTypes::Percentage> _torquePercent;
    FlagsModbusSource<MotorFaultFlags> _motorFault;
    FlagsModbusSource<MotorWarningFlags> _motorWarning;
    FlagsModbusSource<StartInterlockedNotificationFlags> _notification;
    EnumModbusSource<HamJet::Types::DanfossECSTypes::PropulsionModuleState> _v2ModuleState;
    UInt16ModbusSource _rcsPropulsionReady;
    UInt16ModbusSource _rcsPropulsionRunning;
    UInt16ModbusSource _rcsIsInControl;
    Int16ModbusSource _rcsReferenceOut;
    Int16ModbusSource _rcsReferenceIn;
    FlagsModbusSource<RCSControlStationStatusFlags> _rcsControlStationStatus;
    FlagsModbusSource<RCSControlStationNotificationFlags> _rcsControlNotification;

    // Sinks
    WriteableUInt16ModbusSource _remoteControlRequest;
    WriteableUInt16ModbusSource _rcsRequestControl;
    WriteableEnumModbusSource<HamJet::Types::DanfossECSTypes::PropulsionMode> _modeCommand;
    WriteableUInt16ModbusSource _rcsStart;
    WriteableUInt16ModbusSource _rcsStop;
    WriteableNumericModbusSource<HamJet::Types::DanfossECSTypes::Power> _powerReference;
    WriteableNumericModbusSource<HamJet::Types::DanfossECSTypes::Torque> _torqueReference;
    WriteableNumericModbusSource<HamJet::Types::DanfossECSTypes::RPM> _rpmReference;
    WriteableUInt16ModbusSource _liveCounter;

    // Model
    DanfossECSModel* _pparentSystem;
    PropulsionInverterVector _inverters;
    DanfossECS::ElectricMachine _electricMachine;
    DanfossECS::ControlModule _controlModule;
};

}

