#include "DanfossECSModel/ElectricPropulsionLine.h"
#include "HamRTime/Collections/UnorderedFlatMap.h"
#include "DanfossECSModel/DanfossECSModel.h"
#include "DanfossECSModel/Utilities.h"

#include "HJTypes/Utilities.h"

using namespace HamJet::Models::System::DanfossECS;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::DanfossECSTypes;
using namespace HamJet::Types;

using HamJet::Types::HJTypes::Discrete;
using HamJet::Types::HJTypes::OperationalStatus;
using HamJet::Types::HJTypes::MonitoredStatus;
using HamJet::Types::HJTypes::SwitchState;
using HamJet::Types::HJTypes::PropulsionLineLocation;
using HamJet::Types::HJTypes::ElectricMachineMode;
using HamJet::Types::HJTypes::ElectricMachineModeFlags;
using HamJet::RTE::Collections::UnorderedFlatMap;

namespace
{
    MonitoredStatus TemperatureStatus( const ElectricPropulsionLine& pline,
                                       MotorFaultFlagID overTempFault,
                                       MotorWarningFlagID pt100InvalidFault,
                                       MotorWarningFlagID overTempWarning )
    {
        if ( pline.MotorFaults().Contains( overTempFault ) ||
             pline.MotorWarnings().Contains( pt100InvalidFault ) )
        {
            return MonitoredStatus::Alarm;
        }
        else if ( pline.MotorWarnings().Contains( overTempWarning ) )
        {
            return MonitoredStatus::Warning;
        }
        // Either OK, or we don't know
        return MonitoredStatus::OK;
    }
}

bool ElectricPropulsionLine::Host( IVisitor<IModelItem&>& visitor )
{
    bool keepHosting =
        visitor.Visit( _moduleState ) &&
        visitor.Visit( _mode ) &&
        visitor.Visit( _allowedModes ) &&
        visitor.Visit( _vesselRequirements ) &&
        visitor.Visit( _propulsionState ) &&
        visitor.Visit( _remoteControlStatus ) &&
        visitor.Visit( _driveReference ) &&
        visitor.Visit( _torquePercent ) &&
        visitor.Visit( _motorFault ) &&
        visitor.Visit( _motorWarning ) &&
        visitor.Visit( _notification ) &&
        visitor.Visit( _v2ModuleState ) &&
        visitor.Visit( _rcsPropulsionReady ) &&
        visitor.Visit( _rcsPropulsionRunning ) &&
        visitor.Visit( _rcsIsInControl ) &&
        visitor.Visit( _rcsReferenceOut ) &&
        visitor.Visit( _rcsReferenceIn ) &&
        visitor.Visit( _rcsControlStationStatus ) &&
        visitor.Visit( _rcsControlNotification ) &&
        visitor.Visit( _powerFeedback ) &&
        visitor.Visit( _torqueFeedback ) &&
        visitor.Visit( _rpmFeedback ) &&
        visitor.Visit( _modeCommand ) &&
        visitor.Visit( _rpmReference ) &&
        visitor.Visit( _powerReference ) &&
        visitor.Visit( _torqueReference ) &&
        visitor.Visit( _remoteControlRequest ) &&
        visitor.Visit( _rcsStart ) &&
        visitor.Visit( _rcsStop ) &&
        visitor.Visit( _rcsRequestControl ) &&
        visitor.Visit( _liveCounter ) &&
        _controlModule.Host( visitor ) &&
        _electricMachine.Host( visitor );

    for ( auto& iter : _inverters )
    {
        keepHosting = keepHosting && iter.Item().Host( visitor );
    }
    return keepHosting;
}

bool ElectricPropulsionLine::Host( IVisitor<IndexedSystemFunction&>& visitor )
{
    bool keepHosting = visitor.Visit( *this );

    keepHosting = keepHosting && _electricMachine.Host( visitor );

    for ( auto& iter : _inverters )
    {
        keepHosting = keepHosting && iter.Item().Host( visitor );
    }
    return keepHosting;
}

void ElectricPropulsionLine::SetParentSystem( DanfossECSModel& parentSystem )
{
    _pparentSystem = &( parentSystem );
    parentSystem.AddElectricPropulsionLine( *this );
}

bool ElectricPropulsionLine::PowerControlIsFitted() const
{
    return _powerFeedback.IsFitted() && _powerReference.IsFitted();
}

bool ElectricPropulsionLine::TorqueControlIsFitted() const
{
    return _torqueFeedback.IsFitted() && _torqueReference.IsFitted();
}

bool ElectricPropulsionLine::RPMControlIsFitted() const
{
    return _rpmFeedback.IsFitted() && _rpmReference.IsFitted();
}

bool ElectricPropulsionLine::ModeAvailabilityFeedbackIsFitted() const
{
    return _allowedModes.IsFitted() || _rcsPropulsionReady.IsFitted();
}

bool ElectricPropulsionLine::RemoteControlStatusIsFitted() const
{
    return _remoteControlStatus.IsFitted() || _rcsIsInControl.IsFitted();
}

Discrete ElectricPropulsionLine::RemoteControlIsActive() const
{
    if ( !RemoteControlStatusIsFitted() )
    {
        return Discrete::NotFitted;
    }

    const uint16_t notInControl = 0;

    // If both of the registers are fitted, require both of them to be true for control to be active
    // If either is not fitted, assume it is true. We already checked at least one is fitted
    bool remoteControlActive = true;
    if ( _remoteControlStatus.IsFitted() )
    {
        remoteControlActive = _remoteControlStatus.Equals( RemoteControlStatus::RemoteControlActive );
    }
    if ( _rcsIsInControl.IsFitted() )
    {
        remoteControlActive = remoteControlActive && ( _rcsIsInControl.Value( notInControl ) != notInControl );
    }

    return remoteControlActive ? Discrete::On : Discrete::Off;
}

OperationalStatus ElectricPropulsionLine::OperationalStatus() const
{
    // V2 Style
    if ( V2ModuleState().HasValue() )
    {
        switch ( V2ModuleState().Value() )
        {
        case PropulsionModuleState::Tripped:
        case PropulsionModuleState::Offline:
        case PropulsionModuleState::ReadyToStart:
            return OperationalStatus::Offline;
        case PropulsionModuleState::Running:
            return OperationalStatus::Online;
        default:
            return OperationalStatus::Invalid;
        }
    }

    // V1 Style
    if ( V1ModuleState().HasValue() )
    {
        return Utilities::GetStatus( V1ModuleState().Value() );
    }

    // No way to tell
    return OperationalStatus::Invalid;
}

bool ElectricPropulsionLine::HasFault() const
{
    // Check sub-systems
    bool anyInverterHasFault = std::any_of( _inverters.begin(), _inverters.end(),
                                            []( const auto& inverter )
                                            {
                                                return inverter.Item().HasFault();
                                            } );

    if ( anyInverterHasFault || ElectricMachineHasFault() )
    {
        return true;
    }

    // V2 Style Local Registers
    if ( V2ModuleState().Equals( PropulsionModuleState::Tripped ) )
    {
        return true;
    }

    // V1 Style Local Registers
    if ( V1ModuleState().Equals( V1ModuleState::Tripped ) ||
         PropulsionState().Contains( PropulsionStateFlagID::PropulsionFailed ) )
    {
        return true;
    }

    // All ok, or don't know
    return false;
}

bool ElectricPropulsionLine::CoolingIsNotOk() const
{
    // V2: We're not responsible for monitoring cooling
    // PENDING - If we know we're on a V2 system, we could early-return here
    // to save time

    // V1: The Danfoss protocol has a "CoolingFlowNotOK" flag in the per
    // Propulsion-Line Vessel Requirement Flags and also  "PropulsionCoolingNotOK" flags
    // in the global Vessel Warning Flags. On Aria only the latter seem to get set.
    // So here we check both and report an error if either is set.

    constexpr Utilities::LocationMap<VesselWarningsFlagID> v1Flags
    {
        { PropulsionLineLocation::PortOuter, VesselWarningsFlagID::ECSPSOuterPropulsionCoolingNotOK },
        { PropulsionLineLocation::StarboardOuter, VesselWarningsFlagID::ECSSBOuterPropulsionCoolingNotOK },
    };
    if ( VesselRequirements().Contains( VesselRequirementsFlagID::CoolingFlowNotOK ) )
    {
        return true;
    }
    if ( const auto* pflagID = v1Flags.At( _location );
         pflagID != nullptr )
    {
        if ( const auto* psystemControl = ParentSystemController();
             psystemControl != nullptr)
        {
            // Note - we can only detect this fault at the Electrical System level - and only for V1
            if( psystemControl->VesselWarnings().Contains( *pflagID ) )
            {
                return true;
            }
        }
    }

    // Don't know
    return false;
}

bool ElectricPropulsionLine::DBearingTemperatureIsInvalid() const
{
    // Check the Electric Machine for faults
    constexpr Utilities::LocationMap<VesselWarningsFlagID> v1Flags
    {
        { PropulsionLineLocation::PortOuter, VesselWarningsFlagID::ECSPSOuterMotorDBearingTempInvalid },
        { PropulsionLineLocation::StarboardOuter, VesselWarningsFlagID::ECSSBOuterMotorDBearingTempInvalid },
    };
    if ( _motorWarning.IsFitted() )
    {
        return MotorWarnings().Contains( DanfossECSTypes::MotorWarningFlagID::DEndBearingPt100Invalid );
    }
    if ( const auto* pflagID = v1Flags.At( _location );
         pflagID != nullptr )
    {
        if ( const auto* psystemControl = ParentSystemController();
             psystemControl != nullptr )
        {
            return psystemControl->VesselWarnings().Contains( *pflagID );
        }
    }
    // Don't know
    return false;

}

bool ElectricPropulsionLine::NBearingTemperatureIsInvalid() const
{
    // Check the Electric Machine for faults
    constexpr Utilities::LocationMap<DanfossECSTypes::VesselWarningsFlagID> v1Flags
    {
        { PropulsionLineLocation::PortOuter, DanfossECSTypes::VesselWarningsFlagID::ECSPSOuterMotorNBearingTempInvalid },
        { PropulsionLineLocation::StarboardOuter, DanfossECSTypes::VesselWarningsFlagID::ECSSBOuterMotorNBearingTempInvalid },
    };
    if ( _motorWarning.IsFitted() )
    {
        return MotorWarnings().Contains( DanfossECSTypes::MotorWarningFlagID::NEndBearingPt100Invalid );
    }
    if ( const auto* pflagID = v1Flags.At( _location );
         pflagID != nullptr )
    {
        if ( const auto* psystemControl = ParentSystemController();
             psystemControl != nullptr )
        {
            return psystemControl->VesselWarnings().Contains( *pflagID );
        }
    }
    // Don't know
    return false;

}

bool ElectricPropulsionLine::IsInLocal() const
{
    // According to Danfoss, there is no way to tell that the local panel is active, only each individual inverter
    // In most cases, once local control is activated on the panel ALL inverters would enter local - if not something is wrong
    // and things will most likely trip off anyway.
    // So here we assume that if ANY inverter is in local control then, then the electric machine itself is under local control.
    const auto isInLocal = [] (const auto& inverter)
    {
            return inverter.Item().IsInLocal();
    };
    return std::any_of( _inverters.begin(), _inverters.end(), isInLocal ) ||
           RemoteControlStatus().Equals( DanfossECSTypes::RemoteControlStatus::LocalControlActive );
}

ElectricMachineModeFlags ElectricPropulsionLine::ControllableElectricMachineModes() const
{
    // Off is always allowed
    ElectricMachineModeFlags controllableModes{ ElectricMachineMode::Off };

    if ( RPMControlIsFitted() )
    {
        controllableModes.Add( ElectricMachineMode::RPM );
    }
    if ( PowerControlIsFitted() )
    {
        controllableModes.Add( ElectricMachineMode::Power );
    }
    if ( TorqueControlIsFitted() )
    {
        controllableModes.Add( ElectricMachineMode::Torque );
    }

    return controllableModes;
}

ElectricMachineModeFlags ElectricPropulsionLine::AllowedElectricMachineModes() const
{
    ElectricMachineModeFlags allowedModes{};

    if ( _allowedModes.IsFitted() )
    {
        // V1 Style
        const auto allowedDanfossModes = AllowedModes();
        if ( allowedDanfossModes.Contains( AllowedPropulsionModesFlagID::PropOff ) )
        {
            allowedModes.Add( ElectricMachineMode::Off );
        }
        // If Control of a Mode is Not Fitted, then we can't really say that the Mode is Available, even
        // if the Electrical System says they are. The "Electric Machine Feedback" Propulsion-Line Error
        // requires that Feedback is In-Range if the Mode is allowed, so these checks also prevent this
        // Error being fired when the Source is Disabled.
        if ( PowerControlIsFitted() &&
             allowedDanfossModes.Contains( AllowedPropulsionModesFlagID::PropPTO ) )
        {
            allowedModes.Add( ElectricMachineMode::Power );
        }
        if ( RPMControlIsFitted() &&
             allowedDanfossModes.Contains( AllowedPropulsionModesFlagID::PropPTI ) )
        {
            allowedModes.Add( ElectricMachineMode::RPM );
        }
        if ( TorqueControlIsFitted() &&
             allowedDanfossModes.Contains( AllowedPropulsionModesFlagID::PropPTIBoost ) )
        {
            allowedModes.Add( ElectricMachineMode::Torque );
        }
    }
    else if ( !RCSPropulsionReady().IsNotFitted() )
    {
        // V2 Style

        // Propulsion is ready, or already running (if that register is fitted).
        // Note that "Ready" returns to false when the Propulsion is Running.
        // Defer to AssumedAllowedElectricMachineModes to figure out which modes we have
        // PENDING: These are uint16_t Registers but are being treated as booleans.
        // The .Equals() functions therefore work in terms of bool -> uint16_t conversions, but to treat this register
        // as "truthy" we instead want to use the uint16_t -> bool conversion, by getting the .Value().
        // .Equals( true ) or .Equals( 1 ) are not strictly equivalent if the value is non-zero but not exactly 1.
        // If these can be confirmed to be boolean registers (the signal list has them as uint16_t) then we can do away with this
        // hoop-jumping.
        if ( ( RCSPropulsionReady().HasValue() && RCSPropulsionReady().Value() ) ||
             ( RCSPropulsionRunning().HasValue() && RCSPropulsionRunning().Value() ) )
        {
            allowedModes.Add( ControllableElectricMachineModes() );
        }
        else
        {
            // Not ready nor already running, or the source is unavailable
            allowedModes.Add( ElectricMachineMode::Off );
        }
    }
    else
    {
        // We should check we're able to determine mode from the ECS before coming in here
        // Leave empty
        _DEBUG_ASSERT_( false );
    }

    return allowedModes;
}

HJTypes::ElectricMachineMode ElectricPropulsionLine::ModeFeedback() const
{
    auto mode = ElectricMachineMode::Unknown;

    if ( Mode().HasValue() )
    {
        switch ( Mode().ValueOr( DanfossECSTypes::PropulsionMode::Unknown ) )
        {
        case DanfossECSTypes::PropulsionMode::PropOff:
            mode = HJTypes::ElectricMachineMode::Off;
            break;
        case DanfossECSTypes::PropulsionMode::PropPTI:
            mode = HJTypes::ElectricMachineMode::RPM;
            break;
        case DanfossECSTypes::PropulsionMode::PropPTO:
            mode = HJTypes::ElectricMachineMode::Power;
            break;
        case DanfossECSTypes::PropulsionMode::PropPTIBoost:
            mode = HJTypes::ElectricMachineMode::Torque;
            break;
        default:
        case DanfossECSTypes::PropulsionMode::Unknown:
            // Leave at Unknown
            break;
        }
    }
    else if ( RCSPropulsionRunning().HasValue() )
    {
        mode = ( RCSPropulsionRunning().Value() != 0 ) ?
            HJTypes::ElectricMachineMode::RPM :
            HJTypes::ElectricMachineMode::Off;
    }
    else
    {
        // Leave at unknown
    }
    return mode;
}

bool ElectricPropulsionLine::AnyACIsolatorClosedOrNotFitted() const
{
    return std::any_of( _inverters.begin(), _inverters.end(),
                        []( const auto& inverter )
                        {
                            return HJTypes::Utilities::IsClosedOrNotFitted( inverter.Item().DisconnectorState() );
                        } );
}

bool ElectricPropulsionLine::ElectricMachineHasFault() const
{
    // V2 Style
    if ( !MotorFaults().IsEmpty() )
    {
        return true;
    }

    if ( std::any_of( _inverters.begin(), _inverters.end(),
                      []( const auto& inverter )
                      {
                          return inverter.Item().Faults1().ContainsAny( Inverter::V1MotorFaults1 ) &&
                              inverter.Item().Faults2().ContainsAny( Inverter::V1MotorFaults2 );
                      } ) )
    {
        return true;
    }

    // All OK or we don't know
    return false;
}

MonitoredStatus ElectricPropulsionLine::EMDEndBearingTemperatureStatus() const
{
    return TemperatureStatus( *this,
                              MotorFaultFlagID::DEndBearingOverTemperatureFault,
                              MotorWarningFlagID::DEndBearingPt100Invalid,
                              MotorWarningFlagID::DEndBearingOverTemperatureWarning );
}

MonitoredStatus ElectricPropulsionLine::EMNEndBearingTemperatureStatus() const
{
    return TemperatureStatus( *this,
                              MotorFaultFlagID::NEndBearingOverTemperatureFault,
                              MotorWarningFlagID::NEndBearingPt100Invalid,
                              MotorWarningFlagID::NEndBearingOverTemperatureWarning );
}

MonitoredStatus DanfossECS::ElectricPropulsionLine::EMUWindingTemperatureStatus() const
{
    return TemperatureStatus( *this,
                              MotorFaultFlagID::UWindingOverTemperatureFault,
                              MotorWarningFlagID::UWindingPt100Invalid,
                              MotorWarningFlagID::UWindingOverTemperatureWarning );
}

MonitoredStatus DanfossECS::ElectricPropulsionLine::EMVWindingTemperatureStatus() const
{
    return TemperatureStatus( *this,
                              MotorFaultFlagID::VWindingOverTemperatureFault,
                              MotorWarningFlagID::VWindingPt100Invalid,
                              MotorWarningFlagID::VWindingOverTemperatureWarning );
}

MonitoredStatus DanfossECS::ElectricPropulsionLine::EMWWindingTemperatureStatus() const
{
    return TemperatureStatus( *this,
                              MotorFaultFlagID::WWindingOverTemperatureFault,
                              MotorWarningFlagID::WWindingPt100Invalid,
                              MotorWarningFlagID::WWindingOverTemperatureWarning );
}

MonitoredStatus DanfossECS::ElectricPropulsionLine::EMWindingTemperatureStatus() const
{
    if ( _inverters.Any( []( const auto& inverter )
         {
             return inverter.Faults2().Contains( InverterFault2FlagID::MotorWindingOverTemperatureFault );
         } ) )
    {
        return MonitoredStatus::Alarm;
    }
    else if ( _inverters.Any( []( const auto& inverter )
              {
                  return inverter.V1InverterWarnings().Contains( V1InverterWarningFlagID::MotorWindingOverTemperatureWarning );
              } ) )
    {
        return MonitoredStatus::Warning;
    }
    // Either OK, or we don't know
    return MonitoredStatus::OK;
}

bool DanfossECS::ElectricPropulsionLine::RedundantPowerSupplyFailure() const
{
    return std::any_of( _inverters.begin(), _inverters.end(),
                        []( const auto& iter )
                        {
                            return iter.Item().RedundantPowerSupplyFailure();
                        } );
}

bool DanfossECS::ElectricPropulsionLine::EmergencyStopInputFailure() const
{
    return std::any_of( _inverters.begin(), _inverters.end(),
                        []( const auto& iter )
                        {
                            return iter.Item().EmergencyStopInputFailure();
                        } );
}

bool DanfossECS::ElectricPropulsionLine::PropulsionPowerLimitIsActive() const
{
    const auto* pparentECS = ParentEditronControlSystem();
    return std::any_of( _inverters.begin(), _inverters.end(),
                        []( const auto& iter )
                        {
                            return iter.Item().PropulsionPowerLimitIsActive();
                        } ) ||
         ( ( pparentECS != nullptr ) &&
           pparentECS->ECSStatusWord().ValueOr( {} ).Contains( DanfossECSTypes::ECSStatusFlagID::PropulsionPowerLimitActive ) );
}

const SystemControl* DanfossECS::ElectricPropulsionLine::ParentSystemController() const
{
    if ( _pparentSystem != nullptr )
    {
        return _pparentSystem->SystemControl();
    }
    return nullptr;
}

const EditronControlSystem* DanfossECS::ElectricPropulsionLine::ParentEditronControlSystem() const
{
    static_assert( SystemConstraints::MaximumEditronControlSystems == 1,
                   "This function assumes there is only one EditronControlSystem in the system." );
    if ( _pparentSystem != nullptr )
    {
        return _pparentSystem->FindEditronControlSystem( 0 );
    }
    return nullptr;
}
