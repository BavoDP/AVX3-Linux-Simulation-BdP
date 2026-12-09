#include "DanfossECSModel/Genset.h"
#include "DanfossECSModel/DanfossECSModel.h"

using namespace HamJet::Models::System::DanfossECS;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::DanfossECSTypes;

using HamJet::Types::HJTypes::OperationalStatus;
using HamJet::Types::HJTypes::MonitoredStatus;

namespace
{
    MonitoredStatus TemperatureStatus( const Genset& genset,
                                       GensetFaultFlagID overTempFault,
                                       GensetWarningFlagID pt100InvalidFault,
                                       GensetWarningFlagID overTempWarning )
    {
        if ( genset.GeneratorFaults().Contains( overTempFault ) ||
             genset.GeneratorWarnings().Contains( pt100InvalidFault ) )
        {
            return MonitoredStatus::Alarm;
        }
        else if ( genset.GeneratorWarnings().Contains( overTempWarning ) )
        {
            return MonitoredStatus::Warning;
        }
        else
        {
            return MonitoredStatus::OK;
        }
    }
}

bool Genset::Host( IVisitor<IModelItem&>& visitor )
{
    bool keepHosting =
        visitor.Visit( _powerFeedback ) &&
        visitor.Visit( _moduleState ) &&
        visitor.Visit( _torque ) &&
        visitor.Visit( _torquePercentage ) &&
        visitor.Visit( _engineStatus ) &&
        visitor.Visit( _engineFaults ) &&
        visitor.Visit( _engineWarnings ) &&
        visitor.Visit( _engineSpeed ) &&
        visitor.Visit( _generatorFaults ) &&
        visitor.Visit( _generatorWarnings ) &&
        visitor.Visit( _resetCommand ) &&
        visitor.Visit( _manualCommand ) &&
        _electricMachine.Host( visitor ) &&
        _controlModule.Host( visitor );

    ISystemFunction::HostInAll( _inverters, visitor, keepHosting );

    return keepHosting;
}

bool Genset::Host( IVisitor<IndexedSystemFunction&>& visitor )
{
    bool keepHosting = visitor.Visit( *this ) &&
                       visitor.Visit( _electricMachine );
    IndexedSystemFunction::HostInAll( _inverters, visitor, keepHosting );

    return keepHosting;
}

void Genset::SetParentSystem( DanfossECSModel& parentSystem )
{
    _pparentSystem = &( parentSystem );
    parentSystem.SetGenset( *this );
}

OperationalStatus Genset::OperationalStatus() const
{
    if ( const auto moduleState = _moduleState.DiscretionaryValue();
         moduleState.HasValue() )
    {
        switch ( moduleState.Value() )
        {
            case GensetModuleState::Offline:
            case GensetModuleState::Tripped:
            case GensetModuleState::ReadyToStart:
                return OperationalStatus::Offline;
            case GensetModuleState::StartingDiesel:
            case GensetModuleState::StartingInverter:
                return OperationalStatus::PendingOnline;
            case GensetModuleState::Online:
                return OperationalStatus::Online;
            case GensetModuleState::RampingDownDiesel:
            case GensetModuleState::StoppingInverter:
            case GensetModuleState::StoppingDiesel:
                return OperationalStatus::PendingOffline;
            case GensetModuleState::Unknown:
                return OperationalStatus::Invalid;
            default:
                _DEBUG_ASSERT_( false );
                return OperationalStatus::Invalid;
        }
    }
    return OperationalStatus::Invalid;
}

OperationalStatus Genset::InverterOperationalStatus() const
{
    // This version of the switch only considers the Inverters, independently of the Diesel
    if ( const auto moduleState = _moduleState.DiscretionaryValue();
         moduleState.HasValue() )
    {
        switch ( moduleState.Value() )
        {
            case GensetModuleState::Offline:
            case GensetModuleState::Tripped:
            case GensetModuleState::ReadyToStart:
            // The inverters are always Offline when the Diesel is being Started/Stopped:
            case GensetModuleState::StartingDiesel:
            case GensetModuleState::StoppingDiesel:
                return OperationalStatus::Offline;
            case GensetModuleState::StartingInverter:
                return OperationalStatus::PendingOnline;
            case GensetModuleState::Online:
            // The inverter is still Online while the Diesel is ramped down:
            case GensetModuleState::RampingDownDiesel:
                return OperationalStatus::Online;
            case GensetModuleState::StoppingInverter:
                return OperationalStatus::PendingOffline;
            case GensetModuleState::Unknown:
                return OperationalStatus::Invalid;
            default:
                _DEBUG_ASSERT_( false );
                return OperationalStatus::Invalid;
        }
    }
    return OperationalStatus::Invalid;
}

bool Genset::HasFault() const
{
    bool anyInverterHasFault = std::any_of( _inverters.begin(), _inverters.end(),
        []( const auto& inverter ) { return inverter.Item().HasFault(); } );

    // Check subsystems
    if ( anyInverterHasFault || EngineHasFault() || ElectricMachineHasFault() )
    {
        return true;
    }

    // No additional registers to check

    // OK or don't know
    return false;
}

bool Genset::IsInLocal() const
{
    // Genset is in local if any inverter is in local
    return std::any_of( _inverters.begin(), _inverters.end(),
                        []( const auto& inverter ) { return inverter.Item().IsInLocal(); } );
}

bool Genset::CanBeStarted() const
{
    const auto moduleState = _moduleState.DiscretionaryValue().ValueOr( GensetModuleState::Unknown );

    static constexpr GensetInverterStatusFlagID converterUnavailableFlags[] =
    {
        GensetInverterStatusFlagID::Tripped,
        GensetInverterStatusFlagID::LocalControl,
    };
    static constexpr GensetInverterStatusFlagID converterRequiredFlags[] =
    {
        GensetInverterStatusFlagID::CommunicationOK,
        GensetInverterStatusFlagID::FuseOK,
    };
    const bool allInvertersCanBeStarted = std::all_of( _inverters.begin(), _inverters.end(), [] ( const auto& inverter )
    {
        return !inverter.Item().GensetInverterStatusIsFitted() ||
               ( inverter.Item().GensetInverterStatus().ContainsAll( converterRequiredFlags ) &&
                 inverter.Item().GensetInverterStatus().ContainsNone( converterUnavailableFlags ) );
    } );

    static constexpr EngineStatusFlagID engineUnavailableFlags[] =
    {
        EngineStatusFlagID::EmergencyStop,
    };
    static constexpr EngineStatusFlagID engineRequiredFlags[] =
    {
        EngineStatusFlagID::RemoteControl
    };

    return ( moduleState == GensetModuleState::Offline ||
             moduleState == GensetModuleState::ReadyToStart ) &&
            allInvertersCanBeStarted &&
            ( !_engineStatus.IsFitted() ||
              ( _engineStatus.Value( {} ).ContainsAll( engineRequiredFlags ) &&
                _engineStatus.Value( {} ).ContainsNone( engineUnavailableFlags ) ) ) &&
            !_controlModule.ManualStatus().Contains(ModuleManualStatusFlagID::ManualControl);
}

bool Genset::ElectricMachineHasFault() const
{
    if ( const auto status = ModuleState();
         status.HasValue() )
    {
        if ( status.Value() == GensetModuleState::Tripped )
        {
            return true;
        }
    }
    if ( !GeneratorFaults().IsEmpty() )
    {
        return true;
    }
    // PENDING: Also treat an invalid temperature measurement as a fault, even though it's in the
    // warnings register?
    constexpr GensetWarningFlags pt100FaultFlags{ { GensetWarningFlagID::UWindingPt100Invalid,
                                                    GensetWarningFlagID::VWindingPt100Invalid,
                                                    GensetWarningFlagID::WWindingPt100Invalid } };
    if ( GeneratorWarnings().ContainsAny( pt100FaultFlags ) )
    {
        return true;
    }
    return false;
}

OperationalStatus Genset::EngineOperationalStatus() const
{
    // This version of the switch only considers the Engine, independently of the Inverters
    if ( const auto moduleState = _moduleState.DiscretionaryValue();
         moduleState.HasValue() )
    {
        switch ( moduleState.Value() )
        {
            case GensetModuleState::Offline:
            case GensetModuleState::Tripped:
            case GensetModuleState::ReadyToStart:
                // Normally the Engine would be Offline in these states.
                // However if the Engine is started independently of Danfoss, we would see the Ready To Load signal unexpectedly.
                // If we do, the Engine is definitely running, so we should report it as Online.
                // This is important so we can detect uncommanded Engine Starts.
                return EngineStatus().Contains( EngineStatusFlagID::ReadyToLoad ) ?
                    OperationalStatus::Online : OperationalStatus::Offline;
            case GensetModuleState::StartingDiesel:
                return OperationalStatus::PendingOnline;
            // The Inverter is only started once the Diesel is running and Ready to Load:
            case GensetModuleState::StartingInverter:
            case GensetModuleState::Online:
            // The Engine is still running while ramping down and stopping the Inverter:
            case GensetModuleState::RampingDownDiesel:
            case GensetModuleState::StoppingInverter:
                return OperationalStatus::Online;
            case GensetModuleState::StoppingDiesel:
                return OperationalStatus::PendingOffline;
            case GensetModuleState::Unknown:
                return OperationalStatus::Invalid;
            default:
                _DEBUG_ASSERT_( false );
                return OperationalStatus::Invalid;
        }
    }
    return OperationalStatus::Invalid;
}

bool HamJet::Models::System::DanfossECS::Genset::EngineHasFault() const
{
    if ( !EngineFaults().IsEmpty() )
    {
        return true;
    }
    // ReadyToLoadDropped and the NotFollowingReference Warning flags only raise AVX Warnings, so we exclude them even though under the hood
    // they are actually the same signal from the Engine that raises the ReadyToLoadLost and NotFollowingReference Alarms.
    // The difference is just whether the time has exceeded Danfoss' tolerance.
    if ( EngineRPMFeedbackSignalIsInvalid() )
    {
        return true;
    }
    return false;
}

bool Genset::EngineIsInLocal() const
{
    // PENDING - Assuming not-int-remote implies local. Is this valid?
    return !EngineStatus().Contains( EngineStatusFlagID::RemoteControl );
}

MonitoredStatus Genset::EMUWindingTemperatureStatus() const
{
    return TemperatureStatus( *this,
                              GensetFaultFlagID::UWindingOverTemperatureFault,
                              GensetWarningFlagID::UWindingPt100Invalid,
                              GensetWarningFlagID::UWindingOverTemperatureWarning );
}

MonitoredStatus Genset::EMVWindingTemperatureStatus() const
{
    return TemperatureStatus( *this,
                              GensetFaultFlagID::VWindingOverTemperatureFault,
                              GensetWarningFlagID::VWindingPt100Invalid,
                              GensetWarningFlagID::VWindingOverTemperatureWarning );
}

MonitoredStatus Genset::EMWWindingTemperatureStatus() const
{
    return TemperatureStatus( *this,
                              GensetFaultFlagID::WWindingOverTemperatureFault,
                              GensetWarningFlagID::WWindingPt100Invalid,
                              GensetWarningFlagID::WWindingOverTemperatureWarning );
}

bool Genset::RedundantPowerSupplyFailure() const
{
    return std::any_of( _inverters.begin(), _inverters.end(),
                        []( const auto& iter )
                        {
                            return iter.Item().RedundantPowerSupplyFailure();
                        } );
}

bool Genset::EngineRPMFeedbackSignalIsInvalid() const
{
    if ( _pparentSystem != nullptr )
    {
        static_assert( SystemConstraints::MaximumEditronControlSystems == 1 );
        const auto* pecs = _pparentSystem->EditronControlSystems().ItemIfExists( 0 );
        if ( ( pecs != nullptr ) &&
             pecs->IOWarningWord1().Contains( IOWarningWord1FlagID::GeneratorEngineRPMFeedbackSignalInvalid ) )
        {
            return true;
        }
    }
    return false;
}

bool Genset::DCCurrentSensorSignalIsInvalid() const
{
    return std::any_of( _inverters.begin(), _inverters.end(),
                        []( const auto& iter )
                        {
                            return iter.Item().DCCurrentSensorSignalIsInvalid();
                        } );
}

