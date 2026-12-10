/// Manages the XCP messages that go out on the NMEA2K external network.
///

// Includes
#include "XCPManager.h"

#include "XIUExternalInterfaceParameters.h"
#include "XIUModelManager.h"
#include "MembershipManager.h"
#include "OperatingConditionManager.h"

#include "HJDataUtilities/Convert.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "HJNetworkComms/NetworkService.h"

using namespace AVX3;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Comms;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Models;
using namespace HamJet::Data::Utilities::Convert;


// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data
Network::NetworkPortReference XCPManager::_networkReference( Network::NoNetwork );
XCTypes::Address XCPManager::_scpInControl = XCTypes::Address::Null;
bool XCPManager::_locked = false;
bool XCPManager::_alarmPresent = false;
bool XCPManager::_warningPresent = false;
bool XCPManager::_cautionPresent = false;
bool XCPManager::_active = false;


// Constant data

// Local Functions

// Class Implementation

void XCPManager::HandleExternalNetworkEstablished( HamJet::Comms::Network::NetworkPortReference networkReference )
{
    _networkReference = networkReference;
}

void XCPManager::HandleNewParametersLoaded()
{
    _active = ( ( XIUExternalInterfaceParameters::IBSIsFitted() == true ) &&
                ( XIUExternalInterfaceParameters::IBSProtocol() == HJTypes::ExternalProtocolType::HJXCP ) );
}

void XCPManager::HandleSystemModelUpdated()
{
    // We assume that SystemModelManager checks the OperatingCondition is Stopped or Non-Functional
    // before updating the system model.
    _DEBUG_ASSERT_( (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::Stopped) ||
        (OperatingConditionManager::OperatingConditionState() == OperatingConditionSTM::State::FunctionalInitialisation) );

    // Reset all stored System Model attributes, these are now invalid
    _scpInControl = XCTypes::Address::Null;
    _locked = false;
    _alarmPresent = false;
    _warningPresent = false;
    _cautionPresent = false;
}

void XCPManager::HandleInControlSetUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                            const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // The SourceManager should only pull this trigger when we are Operational,
    // OR RemoteController::Tick() called this function following an expiry,
    // in which case the InControlStation will be nullptr
    _DEBUG_ASSERT_( ( OperatingConditionManager::IsOperational() ||
                    ( remoteController.ControlStationInControl() == nullptr ) ) );

    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        if ( remoteController.ControlStationInControl() == nullptr )
        {
            _scpInControl = XCTypes::Address::Null;
        }
        else
        {
            _scpInControl = ToAddress( remoteController.ControlStationInControl()->Name() );
        }
    }
}

void XCPManager::HandleControlTransferLockedUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                     const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        _locked = remoteController.ControlTransferLocked().Value( false );
    }
}

void XCPManager::HandleRemoteNotificationLevelUpdated( SystemModels::AVX3::RemoteController& remoteController,
                                                       const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        // Default all to 'Not Present'
        _alarmPresent = remoteController.AlarmPresent().Value( false );
        _warningPresent = remoteController.WarningPresent().Value( false );
        _cautionPresent = remoteController.CautionPresent().Value( false );
    }
}


/// Called on a Tick
///
void XCPManager::SendSystemStatus()
{
    if (!OperatingConditionManager::IsOperational())
    {
        // Not Operational - don't do anything
        return;
    }

    if ( !_active )
    {
        // Not configured for this Protocol - don't do anything
        return;
    }

    // Determine if a propulsion line is in backup
    bool inBackup = false;
    auto& systemModel = XIUModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        SystemModels::AVX3::PropulsionLine& propulsionLine = iterator.Item();

        if ( propulsionLine.Mode().Equals( AVX3Types::PropulsionLineMode::Backup ) )
        {
            inBackup = true;
            break;
        }
    }

    // PENDING: Waiting for AVX3Protocol implementation
    bool inSetup = false;

    XCProtocol::SystemStatus message(_scpInControl,
                                     _locked,
                                     inBackup,
                                     inSetup,
                                     _alarmPresent,
                                     _warningPresent,
                                     _cautionPresent );

    Network::NetworkService::SendFrom(&message, (HamJet::Protocols::ISO11783Protocol::Address)XCTypes::Address::XCI1, _networkReference);
}

/// Called on a Tick
///
void XCPManager::SendWaterjetSteeringStatus()
{
    if (!OperatingConditionManager::IsOperational())
    {
        // Not Operational - don't do anything
        return;
    }

    if ( !_active )
    {
        // Not configured for this Protocol - don't do anything
        return;
    }

    // Send out a WaterjetSteeringStatus message for every Propulsion Line in the System Model
    auto& systemModel = XIUModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        SystemModels::AVX3::PropulsionLine& propulsionLine = iterator.Item();

        const auto steeringFeedback = propulsionLine.IndicationSteeringFeedback().Value( HJTypes::PercentageBipolarShortish::Error );
        const auto sourceAddress = ToAddress( propulsionLine.BoundLocation() );

        XCProtocol::WaterjetSteeringStatus message( ToNumericXCTypes<XCTypes::Percentage>( steeringFeedback ) );
        Network::NetworkService::SendFrom(&message, sourceAddress, _networkReference);
    }
}

/// Called on a Tick
///
void XCPManager::SendWaterjetReverseStatus()
{
    if (!OperatingConditionManager::IsOperational())
    {
        // Not Operational - don't do anything
        return;
    }

    if ( !_active )
    {
        // Not configured for this Protocol - don't do anything
        return;
    }

    // Send out a WaterjetReverseStatus message for every Propulsion Line in the System Model
    auto& systemModel = XIUModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        SystemModels::AVX3::PropulsionLine& propulsionLine = iterator.Item();

        const auto position = ToNumericXCTypes<XCTypes::Percentage>( propulsionLine.IndicationReverseFeedback().Value( HJTypes::PercentageBipolarShortish::Error ) );
        // Not required for RNLI, so copy the position for linear position.
        const auto linearPosition = ToNumericXCTypes<XCTypes::PercentageSingleSided>( position );
        const auto sourceAddress = ToAddress( propulsionLine.BoundLocation() );

        XCProtocol::WaterjetReverseStatus message(position, linearPosition);
        Network::NetworkService::SendFrom(&message, sourceAddress, _networkReference);
    }
}

/// Called on a Tick
///
void XCPManager::SendHydraulicPowerUnit()
{
    if (!OperatingConditionManager::IsOperational())
    {
        // Not Operational - don't do anything
        return;
    }

    if ( !_active )
    {
        // Not configured for this Protocol - don't do anything
        return;
    }

    // Send out a HydraulicPowerUnit message for every Propulsion Line in the System Model
    auto& systemModel = XIUModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        SystemModels::AVX3::PropulsionLine& propulsionLine = iterator.Item();

        HamJet::Protocols::ISO11783Protocol::Address sourceAddress = HamJet::Protocols::ISO11783Protocol::Address::AddressNull;

        XCTypes::PercentageShort oilLevel = XCTypes::PercentageShort::Error;
        XCTypes::Temperature oilTemperature = XCTypes::Temperature::Error;
        XCTypes::Pressure oilPressure = XCTypes::Pressure::Error;
        XCTypes::Discrete oilLevelOK = XCTypes::Discrete::Error;
        XCTypes::Discrete oilTemperatureOK = XCTypes::Discrete::Error;
        XCTypes::Discrete oilPressureOK = XCTypes::Discrete::Error;
        XCTypes::Discrete powerPresent = XCTypes::Discrete::Error;

        // The 'Jet Reverse' System Function provides Hydraulic Oil sources...
        if ( propulsionLine.JetReverse() != nullptr )
        {
            SystemModels::AVX3::JetReverse& jet = *(propulsionLine.JetReverse());

            sourceAddress = ToAddress(propulsionLine.BoundLocation());

            oilLevel = ToNumericXCTypes<XCTypes::PercentageShort>( jet.HydraulicOilLevel().Value( HJTypes::PercentageShort::Error ) );

            oilTemperature = ToNumericXCTypes<XCTypes::Temperature>(jet.HydraulicOilTemperature().Value( HJTypes::TemperatureBipolarShortish::Error ) );

            oilPressure = ToNumericXCTypes<XCTypes::Pressure>(jet.HydraulicOilPressure().Value( HJTypes::PressureShort::Error ) );

            oilLevelOK = ToDiscrete( jet.HydraulicOilLevelOK().Value( false ) );

            oilTemperatureOK = ToDiscrete(jet.HydraulicOilTemperatureOK().Value( false ));

            oilPressureOK = ToDiscrete(jet.HydraulicOilPressureOK().Value( false ));
        }

        // And the PropulsionLine itself reports whether there's power present
        if ( propulsionLine.PropulsionOutputController() != nullptr )
        {
            auto& hydraulicPowerSource = propulsionLine.PropulsionOutputController()->HydraulicPowerIsPresent();
            powerPresent = ToDiscrete( hydraulicPowerSource.Value( false ) );
        }

        XCProtocol::HydraulicPowerUnit message(oilLevel, oilTemperature, oilPressure, oilLevelOK, oilTemperatureOK, oilPressureOK, powerPresent);
        Network::NetworkService::SendFrom(&message, sourceAddress, _networkReference);
    }
}

/// Called on a Tick
///
void XCPManager::SendTransmissionStatus()
{
    if (!OperatingConditionManager::IsOperational())
    {
        // Not Operational - don't do anything
        return;
    }

    if ( !_active )
    {
        // Not configured for this Protocol - don't do anything
        return;
    }

    // Send out a TransmissionStatus message for every Propulsion Line in the System Model
    auto& systemModel = XIUModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        SystemModels::AVX3::PropulsionLine& propulsionLine = iterator.Item();

        HamJet::Protocols::ISO11783Protocol::Address sourceAddress = HamJet::Protocols::ISO11783Protocol::Address::AddressNull;

        XCTypes::TransmissionGear gear = XCTypes::TransmissionGear::Error;
        XCTypes::Discrete shiftInhibit = XCTypes::Discrete::Error;
        // Not doing ShiftOK for RNLI
        bool shiftOK = false;
        XCTypes::ShiftDetail shiftDetail = XCTypes::ShiftDetail::Unknown;

        // PENDING: bA2 uses TransmissionStatus.Demand. Should we use the Gearbox Demand here?
        const auto gearboxState = propulsionLine.ControlShaftEngagementFeedback().Latched();
        if ( gearboxState.has_value() )
        {
            gear = ToTransmissionGear( gearboxState.value() );
            shiftInhibit = XCTypes::Discrete::NotFitted;
            shiftDetail = XCTypes::ShiftDetail::NotInControl;
        }

        sourceAddress = ToAddress(propulsionLine.BoundLocation());

        XCProtocol::TransmissionStatus message(gear, shiftInhibit, shiftOK, shiftDetail);
        Network::NetworkService::SendFrom(&message, sourceAddress, _networkReference);
    }
}

/// Called on a Tick
///
void XCPManager::SendShaftStatus()
{
    if (!OperatingConditionManager::IsOperational())
    {
        // Not Operational - don't do anything
        return;
    }

    if ( !_active )
    {
        // Not configured for this Protocol - don't do anything
        return;
    }

    // Send out a ShaftStatus message for every Propulsion Line in the System Model
    auto& systemModel = XIUModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        SystemModels::AVX3::PropulsionLine& propulsionLine = iterator.Item();
        const auto rpmXC = ToNumericXCTypes<XCTypes::RPM>( propulsionLine.IndicationJetShaftSpeedFeedback().Value( HJTypes::RPM::Error ) );
        const auto shaftDirection = ToShaftDirection( propulsionLine.ControlShaftEngagementFeedback().Value( HJTypes::GearboxState::Unknown ) );
        const auto sourceAddress = ToAddress(propulsionLine.BoundLocation());

        // PENDING: http://hamctl/trac/ticket/10605 ShaftBrakeStatus and PowerLimitIsActive are not currently implemented in the XIU:
        // it does not populate the Shaft Status Sources.
        // There is no fundamental reason support for this couldn't be added if required.
        XCProtocol::ShaftStatus message( rpmXC, shaftDirection, XCTypes::ShaftBrakeStatus::NotFitted, XCTypes::Discrete::NotFitted );
        Network::NetworkService::SendFrom(&message, sourceAddress, _networkReference);
    }
}

/// Called on a Tick
///
void XCPManager::SendSupplyStatus()
{
    if (!OperatingConditionManager::IsOperational())
    {
        // Not Operational - don't do anything
        return;
    }

    if ( !_active )
    {
        // Not configured for this Protocol - don't do anything
        return;
    }

    // Send out a ShaftStatus message for every Propulsion Line in the System Model
    auto& systemModel = XIUModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        SystemModels::AVX3::PropulsionLine& propulsionLine = iterator.Item();

        const auto supplyAVoltage = ToNumericXCTypes<XCTypes::Voltage>( propulsionLine.SupplyAVoltage().Value( HJTypes::Voltage::Error ) );
        const auto supplyBVoltage = ToNumericXCTypes<XCTypes::Voltage>( propulsionLine.SupplyBVoltage().Value( HJTypes::Voltage::Error ) );

        const auto supplyAStatus = ToDiscrete( propulsionLine.SupplyAStatus().Value( HJTypes::Discrete::Error ) );
        const auto supplyBStatus = ToDiscrete( propulsionLine.SupplyBStatus().Value( HJTypes::Discrete::Error ) );

        const auto sourceAddress = ToAddress( propulsionLine.BoundLocation() );

        XCProtocol::SupplyStatus primaryMessage(supplyAVoltage, XCTypes::SupplySource::A, supplyAStatus);
        Network::NetworkService::SendFrom(&primaryMessage, sourceAddress, _networkReference);

        XCProtocol::SupplyStatus secondaryMessage(supplyBVoltage, XCTypes::SupplySource::B, supplyBStatus);
        Network::NetworkService::SendFrom(&secondaryMessage, sourceAddress, _networkReference);
    }
}


// Type conversions

template<typename XCT, typename FromT>
XCT XCPManager::ToNumericXCTypes( FromT other )
{
    if ( other == FromT::NotFitted )
    {
        return XCT::NotFitted;
    }
    else
    {
        return TypeTo<XCT>( other );
    }
}

XCTypes::ShaftDirection XCPManager::ToShaftDirection(HJTypes::GearboxState gearboxState)
{
    switch (gearboxState)
    {
    case HJTypes::GearboxState::Backflush:
        return XCTypes::ShaftDirection::Reverse;
    case HJTypes::GearboxState::Drive:
        return XCTypes::ShaftDirection::Forward;
    case HJTypes::GearboxState::Neutral:
        return XCTypes::ShaftDirection::Stopped;
    case HJTypes::GearboxState::Unknown:
        return XCTypes::ShaftDirection::Unknown;
    default:
        return XCTypes::ShaftDirection::Error;
    }

}

XCTypes::Discrete XCPManager::ToDiscrete( HamJet::Types::HJTypes::Discrete value )
{
    switch ( value )
    {
        case HamJet::Types::HJTypes::Discrete::Off:
            return XCTypes::Discrete::Off;
            break;
        case HamJet::Types::HJTypes::Discrete::On:
            return XCTypes::Discrete::On;
            break;
        case HamJet::Types::HJTypes::Discrete::NotFitted:
            return XCTypes::Discrete::NotFitted;
            break;
        case HamJet::Types::HJTypes::Discrete::Error:
        default:
            return XCTypes::Discrete::Error;
            break;
    }
}

XCTypes::Discrete XCPManager::ToDiscrete(bool value)
{
    return value ? XCTypes::Discrete::On : XCTypes::Discrete::Off;

}

XCTypes::TransmissionGear XCPManager::ToTransmissionGear(HJTypes::GearboxState gearboxState)
{
    switch (gearboxState)
    {
    case HJTypes::GearboxState::Backflush:
        return XCTypes::TransmissionGear::Reverse;
    case HJTypes::GearboxState::Drive:
        return XCTypes::TransmissionGear::Drive;
    case HJTypes::GearboxState::Neutral:
        return XCTypes::TransmissionGear::Neutral;
    case HJTypes::GearboxState::Unknown:
        return XCTypes::TransmissionGear::Unknown;
    default:
        return XCTypes::TransmissionGear::Error;
    }

}

XCTypes::Address XCPManager::ToAddress(HJTypes::ControlStationName controlStationName)
{
    // PENDING: This translation should be configurable from Parameters
    switch (controlStationName)
    {
    case HJTypes::ControlStationName::Main:
        return XCTypes::Address::Station2;
    case HJTypes::ControlStationName::UpperStrPos:
        return XCTypes::Address::Station1;
    default:
        return XCTypes::Address::Null;
    }

}

HamJet::Protocols::ISO11783Protocol::Address XCPManager::ToAddress(HJTypes::PropulsionLineLocation location)
{
    // PENDING: This translation should be configurable from Parameters
    switch (location)
    {
    case HJTypes::PropulsionLineLocation::PortOuter:
        return (HamJet::Protocols::ISO11783Protocol::Address)XCTypes::Address::Waterjet1;
    case HJTypes::PropulsionLineLocation::StarboardOuter:
        return (HamJet::Protocols::ISO11783Protocol::Address)XCTypes::Address::Waterjet2;
    default:
        return (HamJet::Protocols::ISO11783Protocol::Address)XCTypes::Address::Null;
    }
}
