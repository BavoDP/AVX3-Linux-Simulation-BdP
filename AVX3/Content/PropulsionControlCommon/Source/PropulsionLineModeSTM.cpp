/// PropulsionLine Mode state-machine.
///
/// Based on the control requests from various demand sources this state-machine determines the mode of a Propulsion-Line.
/// Modes can be Initial, ThrottleShutdown, Local, Backup, Remote or Direct (1, 2, or 3).
///

//Includes
#include "PropulsionLineModeSTM.h"
#include "PropulsionOutputController.h"
#include "PropulsionControlAdjustments.h"
#include "PowertrainOutput.h"
#include "DPInterface.h"
#include "MembershipManager.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3SystemModel/Caster.h"
#include "Context.h"
#include "EmergencyDisengageMonitor.h"

using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Diagnostics;
using HamJet::Types::AVX3Types::PropulsionLineMode;
using HamJet::Types::AVX3Types::PropulsionLinePowerMode;
using HamJet::Types::AVX3Types::NodeType;


namespace AVX3
{
    /// IStateMachine Changed() function implementation.
    ///
    void PropulsionLineModeSTM::Changed(State previous, State current) const
    {
        StateChanged( previous, current );

        // When in Local, we follow the LCUs Overridden and Stopped states, not our leader's (a VCU)
        MembershipManager::SetIsFollowingLeader( current != PropulsionLineModeSTM::State::Local );
    }

    // This is here to provide a mechanism to override the normal leadership behaviour when the PCU is in Local.
    // When in Local, the PCU will follow the LCU (to facilitate JetSetup)
    void PropulsionLineModeSTM::HandleHeartbeatMessage( const AVX3Protocol::Heartbeat& message,
                                                        ISO11783Protocol::Address sourceAddress,
                                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork )
    {
        // We're only interested in LCU Heartbeats
        if ( message.NodeType == NodeType::LCULocalControl )
        {
            Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
            auto* plcu = Caster::Cast<LocalControlUnit::LCULocalControlNode>( pnode );
            if ( plcu != nullptr )
            {
                bool locationMatch = ( plcu->Unit().ReportedLocation() == Context::PropulsionLineLocation() );
                if ( locationMatch )
                {
                    // It's 'our' LCU, so try and force the stopped/Override states. These will only succeed if we're not following
                    // our true leader (i.e. SetIsFollowingLeader(false) has been run previously)
                    MembershipManager::ForceOverridden( message.IsOverridden );
                    MembershipManager::ForceStopped( message.IsStopped );
                }
            }
        }
    }

    /// IStateMachine Emit() function implementation.
    ///
    void PropulsionLineModeSTM::Emit(Signal signal) const
    {
        SignalEmitted(signal);
    }


    // Guard Functions

    bool PropulsionLineModeSTM::IsStopped()
    {
        return MembershipManager::IsStopped();
    }

    bool PropulsionLineModeSTM::HybridOutputIsFailsafe()
    {
        const auto powerMode = PowertrainOutput::Controller().PowerMode();
        return ( powerMode == PropulsionLinePowerMode::Failsafe ) ||
               ( powerMode == PropulsionLinePowerMode::EngagingFailsafe );
    }

    bool PropulsionLineModeSTM::IsEmergencyDisengageLatched()
    {
        return EmergencyDisengageMonitor::IsDisengageContinuous();
    }

    bool PropulsionLineModeSTM::BackupIsRequesting()
    {
        if ( auto* pcontroller = PropulsionOutputController::BackupDemandController();
             pcontroller != nullptr )
        {
            return pcontroller->RequestingBackup().Equals( true );
        }
        return false;
    }

    bool PropulsionLineModeSTM::Direct1IsAllowed()
    {
        if ( DPInterface::DPIsAvailable() &&
             ( PropulsionControlAdjustments::DPOverride() == Discrete::Off ) &&
             DPInterface::AllowedDPs().Contains( DirectPropulsionControlPriority::One ) )
        {
            // So far so good - Check the Demands are OK
            if ( auto* pcontroller = PropulsionOutputController::DP1Interface();
                 pcontroller != nullptr )
            {
                return !pcontroller->AzimuthDemand().IsDysfunctional() && !pcontroller->MagnitudeDemand().IsDysfunctional();
            }
        }
        return false;
    }

    bool PropulsionLineModeSTM::Direct2IsAllowed()
    {
        if ( DPInterface::DPIsAvailable() &&
             ( PropulsionControlAdjustments::DPOverride() == Discrete::Off ) &&
             DPInterface::AllowedDPs().Contains( DirectPropulsionControlPriority::Two ))
        {
            // So far so good - Check the Demands are OK
            if (auto* pcontroller = PropulsionOutputController::DP2Interface();
                pcontroller != nullptr)
            {
                return !pcontroller->AzimuthDemand().IsDysfunctional() && !pcontroller->MagnitudeDemand().IsDysfunctional();
            }
        }
        return false;
    }

    bool PropulsionLineModeSTM::Direct3IsAllowed()
    {
        if ( DPInterface::DPIsAvailable() &&
             ( PropulsionControlAdjustments::DPOverride() == Discrete::Off ) &&
             DPInterface::AllowedDPs().Contains( DirectPropulsionControlPriority::Three ) )
        {
            // So far so good - Check the Demands are OK
            if ( auto* pcontroller = PropulsionOutputController::DP3Interface();
                 pcontroller != nullptr )
            {
                return !pcontroller->AzimuthDemand().IsDysfunctional() && !pcontroller->MagnitudeDemand().IsDysfunctional();
            }
        }
        return false;
    }

    bool PropulsionLineModeSTM::Direct1IsRequesting()
    {
        if ( auto* pcontroller = PropulsionOutputController::DP1Interface();
            pcontroller != nullptr )
        {
            return pcontroller->Enable().Equals( Discrete::On );
        }
        return false;
    }

    bool PropulsionLineModeSTM::Direct2IsRequesting()
    {
        if ( auto* pcontroller = PropulsionOutputController::DP2Interface();
             pcontroller != nullptr )
        {
            return pcontroller->Enable().Equals( Discrete::On );
        }
        return false;
    }

    bool PropulsionLineModeSTM::Direct3IsRequesting()
    {
        if ( auto* pcontroller = PropulsionOutputController::DP3Interface();
             pcontroller != nullptr )
        {
            return pcontroller->Enable().Equals( Discrete::On );
        }
        return false;
    }

    bool PropulsionLineModeSTM::IdleThrottleOnLossOfJetControl()
    {
        return PropulsionControlParameters::ThrottleShutdownOnLossOfJetControl();
    }

    bool PropulsionLineModeSTM::PropulsionOutputsAreValid()
    {
        return IsValid( PropulsionOutputController::ThrottleOutput() ) &&
               IsValid( PropulsionOutputController::SteeringOutput() ) &&
               IsValid( PropulsionOutputController::ReverseOutput() );
    }

    PropulsionLineMode PropulsionLineModeSTM::Mode()
    {
        if ( !Exists() )
        {
            return PropulsionLineMode::Unknown;
        }
        PropulsionLineModeSTM::State state = Instance().GetState();
        switch ( state )
        {
        case PropulsionLineModeSTM::State::ThrottleShutdownForceIdle:
        case PropulsionLineModeSTM::State::ThrottleShutdownForceZeroThrust:
            return PropulsionLineMode::ThrottleShutdown;
        case PropulsionLineModeSTM::State::Backup:
            return PropulsionLineMode::Backup;
        case PropulsionLineModeSTM::State::RemoteWaitForDemandsChange:
        case PropulsionLineModeSTM::State::RemoteFollowingDemands:
            return PropulsionLineMode::Remote;
        case PropulsionLineModeSTM::State::Local:
            return PropulsionLineMode::Local;
        case PropulsionLineModeSTM::State::Direct1:
        case PropulsionLineModeSTM::State::Direct2:
        case PropulsionLineModeSTM::State::Direct3:
            return PropulsionLineMode::Direct;
        default:
            return PropulsionLineMode::Initial;
        }
    }

    PropulsionLineModeSTM::ModeResult PropulsionLineModeSTM::NextMode( bool remoteThrottleIsAtIdle )
    {
        if (!Exists())
        {
            return { PropulsionLineMode::Unknown, DirectPropulsionControlPriority::None };
        }

        PropulsionLineModeSTM::State state = Instance().GetState();
        switch (state)
        {
            case PropulsionLineModeSTM::State::Local:
                if (Instance().BackupIsRequesting())
                {
                    return { PropulsionLineMode::Backup, DirectPropulsionControlPriority::None };
                }
                [[fallthrough]];
            case PropulsionLineModeSTM::State::Backup:
                if (Instance().Direct1IsRequesting() && Instance().Direct1IsAllowed())
                {
                    return { PropulsionLineMode::Direct, DirectPropulsionControlPriority::One };
                }
                [[fallthrough]];
            case PropulsionLineModeSTM::State::Direct1:
                if (Instance().Direct2IsRequesting() && Instance().Direct2IsAllowed())
                {
                    return { PropulsionLineMode::Direct, DirectPropulsionControlPriority::Two };
                }
                [[fallthrough]];
            case PropulsionLineModeSTM::State::Direct2:
                if (Instance().Direct3IsRequesting() && Instance().Direct3IsAllowed())
                {
                    return { PropulsionLineMode::Direct, DirectPropulsionControlPriority::Three };
                }
                [[fallthrough]];
            case PropulsionLineModeSTM::State::Direct3:
                if ( remoteThrottleIsAtIdle )
                {
                    return  { PropulsionLineMode::Remote, DirectPropulsionControlPriority::None };
                }
                else
                {
                    return  { PropulsionLineMode::ThrottleShutdown, DirectPropulsionControlPriority::None };
                }
                break;
            case PropulsionLineModeSTM::State::RemoteWaitForDemandsChange:
            case PropulsionLineModeSTM::State::RemoteFollowingDemands:
            case PropulsionLineModeSTM::State::ThrottleShutdownForceIdle:
            case PropulsionLineModeSTM::State::ThrottleShutdownForceZeroThrust:
            default:
                return { PropulsionLineMode::Remote, DirectPropulsionControlPriority::None };
        }
    }

} // namespace AVX3
