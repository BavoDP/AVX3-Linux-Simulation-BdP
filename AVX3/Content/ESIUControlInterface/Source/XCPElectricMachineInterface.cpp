/// Manages the mode and RPM or Power or Torque of the electric machines
/// interfaced by the electrical system interface
///


#include "HJNetworkComms/NetworkPort.h"

#include "OperatingConditionManager.h"
#include "XCPElectricMachineInterface.h"
#include "XCPElectricalSystemModelManager.h"
#include "ESIUControlInterfaceModelManager.h"
#include "XCPTypeConvert.h"


using namespace AVX3;
using namespace HamJet::Comms::Network;
using namespace HamJet::Protocols;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;

using HamJet::Models::System::PropulsionLineSpecific;
using HamJet::Models::SystemModels::AVX3::ElectricalSystemController;
using HamJet::Models::SystemModels::AVX3::SourceEvents;
using HamJet::RTE::Timing::ExpiryTimer;


BaseXCPElectricMachineInterface::BaseXCPElectricMachineInterface( HJTypes::PropulsionLineLocation location ) :
    ElectricMachineInterface( location ),
    _demandSender{}
{}

void BaseXCPElectricMachineInterface::Tick()
{
    // We send whatever the Operating Condition to ensure that we set the mode to Off when
    // Non-Operational (unless commanded otherwise), and to allow commanding while stopped
    if ( _networkReference != HamJet::Comms::Network::NoNetwork )
    {
        SendDemand();
    }
}

void BaseXCPElectricMachineInterface::PopulateElectricMachineFeedback( AVX3Protocol::ElectricMachineFeedback& message )
{
    XCPElectricalSystemModel::ElectricPropulsionLine* pelectricPropulsionLine = ( XCPElectricalSystemModelManager::Exists() ) ?
        XCPElectricalSystemModelManager::Instance().SystemModel().FindElectricPropulsionLine( _location ) :
        nullptr;
    if ( pelectricPropulsionLine != nullptr )
    {
        PopulateElectricMachineFeedback( *pelectricPropulsionLine, message );
    }
    else
    {
        message.Mode = HJTypes::ElectricMachineMode::Unknown;
        message.RPM = HJTypes::RPMBipolar::Error;
        // Torque and Power control and feedback not supported in XCP
        message.Power = HJTypes::PowerUltraHighBipolar::NotFitted;
        message.Torque = HJTypes::TorqueBipolar::NotFitted;
        message.InLocal = false;
    }
}

bool BaseXCPElectricMachineInterface::PropulsionPowerLimitIsActive() const
{
    const auto* pelectricPropulsionLine = ( XCPElectricalSystemModelManager::Exists() ) ?
        XCPElectricalSystemModelManager::Instance().SystemModel().FindElectricPropulsionLine( _location ) :
        nullptr;
    return ( pelectricPropulsionLine != nullptr ) &&
        pelectricPropulsionLine->Faults().Value( {} ).Contains( XCTypes::ElectricPropulsionFaultFlagID::PropulsionInverterPowerLimit );
}

XCPElectricMachineInterface::XCPElectricMachineInterface( HJTypes::PropulsionLineLocation location ) :
    BaseXCPElectricMachineInterface( location ),
    _demandMessage{ XCPElectricalSystemModelManager::ToAddress( location ), XCTypes::ElectricMachineMode::Off, XCTypes::RPMBipolar::NotFitted }
{}

void XCPElectricMachineInterface::SendDemand()
{
    // Always send immediately
    _demandSender.Send( &_demandMessage, true, _networkReference );
}


bool XCPElectricMachineInterface::SetElectricMachineOutput( HJTypes::ElectricMachineMode& mode, HJTypes::RPMBipolar rpm,
                                                            HJTypes::PowerUltraHighBipolar power, HJTypes::TorqueBipolar torque )
{
    // Torque mode is not supported! We shouldn't ever be asked to set it
    // for an XCP interfaced system, but if we are, we'll set the mode to Unknown
    _DEBUG_ASSERT_( mode != HJTypes::ElectricMachineMode::Torque );

    _demandMessage.OperatingMode = ToElectricMachineMode( mode );
    _demandMessage.RPM = ToNumericXCType<XCTypes::RPMBipolar>( rpm );

    return true;
}

void XCPElectricMachineInterface::PopulateElectricMachineFeedback( XCPElectricalSystemModel::ElectricPropulsionLine& electricPropulsionLine,
                                                                   AVX3Protocol::ElectricMachineFeedback& message )
{
    message.Mode = ToElectricMachineMode( electricPropulsionLine.ElectricMachineModeFeedback().Value( XCTypes::ElectricMachineMode::Unknown ) );
    message.RPM = ToNumericNonXCType<HJTypes::RPMBipolar>( electricPropulsionLine.ElectricMachineRPMFeedback().Value( XCTypes::RPMBipolar::Error ) );
    // Torque and Power control and feedback not supported in XCP
    message.Power = HJTypes::PowerUltraHighBipolar::NotFitted;
    message.Torque = HJTypes::TorqueBipolar::NotFitted;
    message.GearboxInterlock = electricPropulsionLine.GearboxInterlock().Value( false );
    // Not checking the Electric Propulsion Line for ElectricPropulsionFaultFlagID::PropulsionInverterLocalControl.
    // That flag raises the PropulsionInverterInLocalControl Error and Alarm, but is guaranteed by the FD to have no control effects.
    // To implement In Local for XCP, we need to add something new to the Protocol that *does* trigger the standard response.
    // PENDING - Add In-Local to XC Protocol http://hamctl/trac/ticket/9021
    message.InLocal = false;
}


XCPElectricMachineInterfaceFlagBased::XCPElectricMachineInterfaceFlagBased( HJTypes::PropulsionLineLocation location ) :
    BaseXCPElectricMachineInterface( location ),
    _demandMessage{ XCPElectricalSystemModelManager::ToAddress( location ), false, false, true, true, 0, XCTypes::RPMBipolar::NotFitted }
{}

void AVX3::XCPElectricMachineInterfaceFlagBased::HandleElectricalSystemOperationUpdated( ElectricalSystemController& electricalSystemController,
                                                                                         const SourceEvents& eventFlags )
{
    // For XCP, we only support resetting the whole system - even though the flag is sent in the Electric Machine Demand message
    if ( XCPElectricalSystemModelManager::Exists() &&
         IsValid( XCPElectricalSystemModelManager::Instance().SystemModel().Scope() ) &&
         electricalSystemController.Operation().Equals( AVX3Types::ElectricalSystemOperation::Reset ) &&
         electricalSystemController.OperationComponent().Equals( HJTypes::ElectricalSystemComponent::ElectricalSystem ) &&
         electricalSystemController.OperationScope().Equals( XCPElectricalSystemModelManager::Instance().SystemModel().Scope() ) )
    {
        if ( !_resetActiveLastTime )
        {
            _clearFaultsSequence.Increment();
        }
        _resetActiveLastTime = true;
    }
    else
    {
        _resetActiveLastTime = false;
    }
}

void XCPElectricMachineInterfaceFlagBased::SendDemand()
{
    // Always send immediately
    _demandSender.Send( &_demandMessage, true, _networkReference );
}

bool XCPElectricMachineInterfaceFlagBased::SetElectricMachineOutput( HJTypes::ElectricMachineMode& mode, HJTypes::RPMBipolar rpm,
                                                                     HJTypes::PowerUltraHighBipolar power, HJTypes::TorqueBipolar torque )
{
    switch ( mode )
    {
    case HJTypes::ElectricMachineMode::RPM:
        _demandMessage.PTIModeRequest = true;
        _demandMessage.PTOModeRequest = false;
        _demandMessage.PTIModeStop = false;
        _demandMessage.PTOModeStop = true;
        break;
    case HJTypes::ElectricMachineMode::Power:
        _demandMessage.PTIModeRequest = false;
        _demandMessage.PTOModeRequest = true;
        _demandMessage.PTIModeStop = true;
        _demandMessage.PTOModeStop = false;
        break;
    case HJTypes::ElectricMachineMode::Torque:
        // Not supported
        _DEBUG_ASSERT_( false );
        // Fall-through to Off
    case HJTypes::ElectricMachineMode::Off:
    case HJTypes::ElectricMachineMode::Unknown:
    case HJTypes::ElectricMachineMode::NotFitted:
        _demandMessage.PTIModeRequest = false;
        _demandMessage.PTOModeRequest = false;
        _demandMessage.PTIModeStop = true;
        _demandMessage.PTOModeStop = true;
        break;
    }

    _demandMessage.ResetFaultsSequence = _clearFaultsSequence.Value();

    _demandMessage.RPM = ToNumericXCType<XCTypes::RPMBipolar>( rpm );

    return true;
}

void XCPElectricMachineInterfaceFlagBased::PopulateElectricMachineFeedback( XCPElectricalSystemModel::ElectricPropulsionLine& electricPropulsionLine,
                                                                              AVX3Protocol::ElectricMachineFeedback& message )
{

    HJTypes::ElectricMachineMode mode = HJTypes::ElectricMachineMode::Unknown;
    // These sources belong to the same group so will go dysfunctional together
    // Default to true, so that if they are dysfunctional we report "Unknown"
    bool ptiIsActive = electricPropulsionLine.PTIModeActive().Value( true );
    bool ptoIsActive = electricPropulsionLine.PTOModeActive().Value( true );
    if ( ptiIsActive && ptoIsActive )
    {
        // PTI AND PTO being active doesn't make sense
        // Leave at unknown
    }
    else if ( ptiIsActive )
    {
        mode = HJTypes::ElectricMachineMode::RPM;
    }
    else if ( ptoIsActive )
    {
        mode = HJTypes::ElectricMachineMode::Power;
    }
    else
    {
        mode = HJTypes::ElectricMachineMode::Off;
    }

    message.Mode = mode;
    message.RPM = ToNumericNonXCType<HJTypes::RPMBipolar>( electricPropulsionLine.ElectricMachineRPMFeedback().Value( XCTypes::RPMBipolar::Error ) );
    // Torque and Power control and feedback not supported in XCP
    message.Power = HJTypes::PowerUltraHighBipolar::NotFitted;
    message.Torque = HJTypes::TorqueBipolar::NotFitted;
    // Not supported with the Alternative PGNs
    message.GearboxInterlock = false;
    // Not checking the Electric Propulsion Line for ElectricPropulsionFaultFlagID::PropulsionInverterLocalControl.
    // That flag raises the PropulsionInverterInLocalControl Error and Alarm, but is guaranteed by the FD to have no control effects.
    // To implement In Local for XCP, we need to add something new to the Protocol that *does* trigger the standard response.
    // PENDING - Add In-Local to XC Protocol http://hamctl/trac/ticket/9021
    message.InLocal = false;
}

