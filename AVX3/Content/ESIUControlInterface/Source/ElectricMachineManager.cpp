/// Manages the mode and RPM or Power or Torque of the electric machines
/// interfaced by the electrical system interface
/// Most of the actual work is deferred to the Electric Machine Controller
///

#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "HamRTime/Patterns/Functor.h"

#include "ElectricalSystemDirector.h"
#include "ElectricMachineManager.h"
#include "ESIUControlInterface.h"
#include "ESIUControlInterfaceModelManager.h"
#include "ESIUControlInterfaceParameters.h"
#include "MembershipManager.h"
#include "OperatingConditionManager.h"

using namespace AVX3;
using namespace HamJet::Comms::Network;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Protocols::NMEA2000Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

namespace AVX3SystemModel = HamJet::Models::SystemModels::AVX3;

namespace
{
    HJTypes::ElectricMachineModeFlags AvailableElectricMachineModes( PropulsionLineLocation location )
    {
        if ( !ElectricalSystemDirector::Exists() )
        {
            return {};
        }
        return ElectricalSystemDirector::Instance().AvailableElectricMachineModes( location );
    }

    HamJet::RTE::Patterns::Function<HJTypes::ElectricMachineModeFlags, PropulsionLineLocation>
        availableElectricMachineModesFunctor( AvailableElectricMachineModes );

    // 2 second delay arbitrarily chosen to give a solid head-start to the superseding Errors.
    static const uint32_t DelayTime = 2000;

    /// Filter the condition based on functionality of the electrical system comms. Also apply a delay when the
    /// condition first becomes true before we return true. This is applied to handle the race condition
    /// between detecting the ECS going offline and the Source it provides going non-functional.
    /// http://hamctl/trac/ticket/10273
    /// Originally handled at Notification level http://hamctl/trac/ticket/10056
    bool ApplyDelayAndMaskWhenCommsLost( bool condition, HamJet::RTE::Timing::ExpiryTimer& delayTimer )
    {
        if ( ElectricalSystemDirector::ExternalCommunicationsLost() )
        {
            // We have lost Comms entirely to the Electric Machine/ECS.
            // Another Error will handle this.
            return false;
        }

        if ( condition )
        {
            delayTimer.StartIfNotAlreadyRunning( DelayTime );
            return delayTimer.IsExpired();
        }
        else
        {
            delayTimer.Stop();
            return false;
        }
    }
}


void ElectricMachineManager::HandleSystemModelUpdated()
{
    // Clear everything out and start from scratch:
    _propulsionLines.ForAll( [] ( auto& pline ) -> void
    {
        pline.Reset();
    });

    // PropulsionLines will be empty if we are not Bound.
    for ( auto& plineModel : ESIUControlInterfaceModelManager::Instance().SystemModel().PropulsionLines() )
    {
        const auto location = plineModel.Item().BoundLocation();
        _propulsionLines[location].Init( ESIUControlInterfaceParameters::ElectricalSystemInterfaceType(),
                                         location,
                                         availableElectricMachineModesFunctor );
    }
}

void ElectricMachineManager::HandleElectricMachineOutputUpdated( AVX3SystemModel::PropulsionOutputController& propulsionOutputController,
                                                                 const AVX3SystemModel::SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }
    if ( propulsionOutputController.Parent() == nullptr )
    {
        _DEBUG_ASSERT_( false );
        return;
    }
    auto location = propulsionOutputController.Parent()->BoundLocation();
    auto& plineData = _propulsionLines[location];
    if ( !plineData.IsInitialised() )
    {
        _DEBUG_ASSERT_( false );
        return;
    }
    // We assume that SourceManager checks the OperatingCondition is Operational before updating
    // Sources and triggering this Trigger.
    _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

    auto mode = propulsionOutputController.ElectricMachineModeOutput().Value( ElectricMachineMode::NotFitted );
    const auto rpmOutput = propulsionOutputController.ElectricMachineRPMOutput().Value( RPMBipolar::NotFitted );
    const auto powerOutput = propulsionOutputController.ElectricMachinePowerOutput().Value( PowerUltraHighBipolar::NotFitted );
    const auto torqueOutput = propulsionOutputController.ElectricMachineTorqueOutput().Value( TorqueBipolar::NotFitted );

    ElectricMachineModeOutputUpdated( location, mode );
    plineData.Controller().SetOutput( mode, rpmOutput,
                                      propulsionOutputController.ElectricMachinePowerOutput().Value( PowerUltraHighBipolar::NotFitted ),
                                      propulsionOutputController.ElectricMachineTorqueOutput().Value( TorqueBipolar::NotFitted ) );


}

bool ElectricMachineManager::HandleElectricMachineOutputCommand( const ElectricMachineOutputParameterPairs& fields,
                                                                 AcknowledgeGroupFunction& ack )
{
    if ( fields.Number() < fields.MaxNumber() )
    {
        // Incomplete command - not all fields specified
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( !MembershipManager::IsStopped() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( !IsValid( fields.Location.GetValue() ) ||
              !IsAllowedOutputMode( fields.Mode.GetValue() ) )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
    }
    else if ( !ESIUControlInterface::NodeRecordExists() ||
              !_propulsionLines[fields.Location.GetValue()].IsInitialised() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
    }
    else
    {
        // Everything is awesome.
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

        auto location = fields.Location.GetValue();
        auto mode = fields.Mode.GetValue();
        ElectricMachineModeOutputUpdated( location, mode );

        _propulsionLines[location].Controller().SetOutput(mode, fields.RPM.GetValue(),
            fields.Power.GetValue(), fields.Torque.GetValue() );
    }

    // This is a Command - we ALWAYS send an Ack
    return true;
}

void ElectricMachineManager::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
    OperatingConditionSTM::State previous,
    OperatingConditionSTM::State current )
{
    if ( previous == OperatingConditionSTM::State::Stopped && current != OperatingConditionSTM::State::Stopped )
    {
        // Clear any active Output Commands
        for ( const auto& iter : ESIUControlInterfaceModelManager::Instance().SystemModel().PropulsionLines() )
        {
            auto location = iter.Item().BoundLocation();
            if ( auto& plineData = _propulsionLines[location];
                plineData.IsInitialised() )
            {
                plineData.Controller().ClearActiveOutput();
            }

            ElectricMachineModeOutputUpdated( location, ElectricMachineMode::Off );
        }
    }
}

void ElectricMachineManager::Tick()
{
    // Don't do anything if we're not bound
    if ( !ESIUControlInterface::NodeRecordExists() )
    {
        return;
    }

    // Tick the controller even when Stopped, to ensure command outputs are cancelled as appropriate
    for ( const auto& iter : ESIUControlInterfaceModelManager::Instance().SystemModel().PropulsionLines() )
    {
        const auto location = iter.Item().BoundLocation();
        if ( auto& plineData = _propulsionLines[location];
            plineData.IsInitialised() )
        {
            plineData.Controller().Tick();
        }
    }
}

void ElectricMachineManager::HandleAllInternalNetworksEstablished( NetworkPortReference networkReference )
{
    _networkReference = networkReference;
}

bool ElectricMachineManager::RPMChangedUnexpectedly( PropulsionLineLocation location )
{
    if ( auto& plineData = _propulsionLines[location];
        plineData.IsInitialised() )
    {
        return plineData.Controller().RPMChangedUnexpectedly();
    }
    return false;
}

bool ElectricMachineManager::RPMNotFollowingUp( PropulsionLineLocation location )
{
    if ( auto& plineData = _propulsionLines[location];
        plineData.IsInitialised() )
    {
        return plineData.Controller().RPMNotFollowingUp();
    }
    return false;
}

bool ElectricMachineManager::RPMUnknown( PropulsionLineLocation location )
{
    static HamJet::RTE::Timing::ExpiryTimer rpmUnknownTimer;

    if ( !IsValid( location ) )
    {
        return false;
    }

    if ( auto& plineData = _propulsionLines[location];
        plineData.IsInitialised() )
    {
        return ApplyDelayAndMaskWhenCommsLost( plineData.Controller().RPMUnknown(), rpmUnknownTimer );
    }
    return false;
}

bool ElectricMachineManager::PowerChangedUnexpectedly( PropulsionLineLocation location )
{
    if ( auto& plineData = _propulsionLines[location];
        plineData.IsInitialised() )
    {
        return plineData.Controller().PowerChangedUnexpectedly();
    }
    return false;
}

bool ElectricMachineManager::PowerNotFollowingUp( PropulsionLineLocation location )
{
    if ( auto& plineData = _propulsionLines[location];
        plineData.IsInitialised() )
    {
        return plineData.Controller().PowerNotFollowingUp();
    }
    return false;
}

bool ElectricMachineManager::PowerUnknown( PropulsionLineLocation location )
{
    static HamJet::RTE::Timing::ExpiryTimer powerUnknownTimer;

    if ( auto& plineData = _propulsionLines[location];
        plineData.IsInitialised() )
    {
        return ApplyDelayAndMaskWhenCommsLost( plineData.Controller().PowerUnknown(), powerUnknownTimer );
    }
    return false;
}

bool ElectricMachineManager::TorqueChangedUnexpectedly( PropulsionLineLocation location )
{
    if ( !IsValid( location ) )
    {
        return false;
    }

    if ( ElectricalSystemDirector::ExternalCommunicationsLost() )
    {
        // We have lost Comms entirely to the Electric Machine/ECS.
        // Another Error will handle this.
        return false;
    }

    if ( auto& plineData = _propulsionLines[location];
        plineData.IsInitialised() )
    {
        return plineData.Controller().TorqueChangedUnexpectedly();
    }
    return false;
}

bool ElectricMachineManager::TorqueNotFollowingUp( PropulsionLineLocation location )
{
    if ( auto& plineData = _propulsionLines[location];
        plineData.IsInitialised() )
    {
        return plineData.Controller().TorqueNotFollowingUp();
    }
    return false;
}

bool ElectricMachineManager::TorqueUnknown( PropulsionLineLocation location )
{
    static HamJet::RTE::Timing::ExpiryTimer torqueUnknownTimer;

    if ( auto& plineData = _propulsionLines[location];
        plineData.IsInitialised() )
    {
        return ApplyDelayAndMaskWhenCommsLost( plineData.Controller().TorqueUnknown(), torqueUnknownTimer );
    }
    return false;
}

bool ElectricMachineManager::ModeUnknown( PropulsionLineLocation location )
{
    static HamJet::RTE::Timing::ExpiryTimer modeUnknownTimer;

    if ( auto& plineData = _propulsionLines[location];
        plineData.IsInitialised() )
    {
        return ApplyDelayAndMaskWhenCommsLost( plineData.Controller().ModeUnknown(), modeUnknownTimer );
    }
    return false;
}

bool ElectricMachineManager::EnteredModeUnexpectedly( PropulsionLineLocation location,
                                                      ElectricMachineMode mode )
{
    if ( !IsValid( location ) )
    {
        return false;
    }

    if ( ElectricalSystemDirector::ExternalCommunicationsLost() )
    {
        // We have lost Comms entirely to the Electric Machine/ECS.
        // Another Error will handle this.
        return false;
    }

    if ( auto& plineData = _propulsionLines[location];
        plineData.IsInitialised() )
    {
        return plineData.Controller().EnteredModeUnexpectedly( mode );
    }
    return false;
}

bool ElectricMachineManager::FailedToEnterMode( PropulsionLineLocation location,
                                                ElectricMachineMode mode )
{

    if ( !IsValid( location ) )
    {
        return false;
    }

    if ( ElectricalSystemDirector::ExternalCommunicationsLost() )
    {
        // We have lost Comms entirely to the Electric Machine/ECS.
        // Another Error will handle this.
        return false;
    }

    if ( auto& plineData = _propulsionLines[location];
        plineData.IsInitialised() )
    {
        return plineData.Controller().FailedToEnterMode( mode );
    }
    return false;
}

bool ElectricMachineManager::PowerLimitIsReducingRPM( HamJet::Types::HJTypes::PropulsionLineLocation location )
{
    if ( auto& plineData = _propulsionLines[location];
         plineData.IsInitialised() )
    {
        return plineData.Controller().PowerLimitIsReducingRPM();
    }
    return false;
}

constexpr bool ElectricMachineManager::IsAllowedOutputMode( ElectricMachineMode mode )
{
    return ( ( mode == ElectricMachineMode::Off ) ||
             ( mode == ElectricMachineMode::Power ) ||
             ( mode == ElectricMachineMode::RPM ) ||
             ( mode == ElectricMachineMode::Torque ) );
}

void ElectricMachineManager::SendFeedback()
{
    // NOTE that we send feedback even when Stopped as this is useful for debugging during commissioning. And we ALWAYS send at 100 ms period.
    // BUT we don't send feedback unless we're bound...
    if ( !ESIUControlInterface::NodeRecordExists() ||
         !ElectricalSystemDirector().Exists() ||
         ( _networkReference == NoNetwork ) )
    {
        // Not bound or networks not established
        return;
    }

    for ( const auto& iter : ESIUControlInterfaceModelManager::Instance().SystemModel().PropulsionLines() )
    {
        if ( auto& plineData = _propulsionLines[iter.Item().BoundLocation()];
            plineData.IsInitialised() )
        {
            plineData.Controller().SendFeedback( _networkReference );
        }
    }
}

void ElectricMachineManager::PropulsionLineData::Init( ElectricalSystemInterfaceType interfaceType, PropulsionLineLocation location,
                                                       ElectricMachineController::AvailableElectricMachineModesFunctor& availableElectricMachineModes )
{
    switch ( ESIUControlInterfaceParameters::ElectricalSystemInterfaceType() )
    {
    case ElectricalSystemInterfaceType::DanfossEditronControlSystem:
        _electricMachineInterface.Emplace<DanfossElectricMachineInterface>( location );
        break;
    case ElectricalSystemInterfaceType::XCP:
        _electricMachineInterface.Emplace<XCPElectricMachineInterface>( location );
        break;
    case ElectricalSystemInterfaceType::XCPFlagBased:
        _electricMachineInterface.Emplace<XCPElectricMachineInterfaceFlagBased>( location );
        break;
    case ElectricalSystemInterfaceType::HJECS:
        _electricMachineInterface.Emplace<HJECSElectricMachineInterface>( location );
        break;
    default:
        // No electric machine interface
        break;
    }
    _controller.emplace( _electricMachineInterface.Get(), availableElectricMachineModesFunctor );
}

void ElectricMachineManager::PropulsionLineData::Reset()
{
    _controller.reset();
    _electricMachineInterface.Destroy();
}
