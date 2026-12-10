/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#include "XCIUControlInterfaceParameters.h"
#include "XCIUControlInterface.h"
#include "XCPAddressManager.h"

#include "XCTypes/Types.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "HJDataUtilities/Convert.h"
#include "DataItem.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Comms::ISO11783;
using HamJet::Models::SystemModels::AVX3::SystemConstraints;


namespace
{
    // Global Configuration

    DataItem<HJTypes::ControlStationName> xciName( HJTypes::ControlStationName::Unknown );

    DataItem<HJTypes::VesselPropulsionType> propulsionType( HJTypes::VesselPropulsionType::InternalCombustion );

    DataItem<bool> isArbitraryAddressCapable( false );

    constexpr auto DefaultLowestAddress = (Address)XCTypes::Address::First;
    constexpr auto DefaultHighestAddress = (Address)XCTypes::Address::LastAssigned;
    static_assert( AddressClaimSTM::IsValidAddressRange( DefaultLowestAddress, DefaultHighestAddress ),
                   "The AddressClaimSTM will TRACE_ASSERT if given an invalid address range so defaults must avoid irrecoverable boot-loops" );
    DataItem<Address> lowestAddress( DefaultLowestAddress );
    DataItem<Address> highestAddress( DefaultHighestAddress );

    DataItem<Address> preferredXCIAddress( (Address)XCTypes::Address::XCI1 );
    DataItem<HJTypes::Discrete> can1Termination( HJTypes::Discrete::NotFitted );

    DataItem<HJTypes::Discrete> can2Termination( HJTypes::Discrete::NotFitted );

    DataItems<Address, SystemConstraints::MaximumControlStations> preferredStationAddresses( Address::AddressNull );
    DataItems<Address, SystemConstraints::MaximumControlStations> preferredWaterjetAddresses( Address::AddressNull );
    DataItems<Address, SystemConstraints::MaximumControlStations> preferredEngineAddresses( Address::AddressNull );
    DataItem<Address> preferredElectricalSystemAlarmControllerAddress( Address::AddressNull );
    DataItems<Address, SystemConstraints::MaximumOperatingPositions> associatedOperatorHMISourceAddresses( Address::AddressNull );

    DataItems<PercentageUnipolar, SystemConstraints::MaximumPropulsionLines> throttleOutputEngageLimit
                                                                                                ( Convert::IntegerTo<PercentageUnipolar>( 10 ) );
    DataItems<PercentageUnipolar, SystemConstraints::MaximumPropulsionLines> throttleOutputDisengageLimit
                                                                                                ( Convert::IntegerTo<PercentageUnipolar>( 10 ) );

    DataItem<HJTypes::SignalBipolar> zeroInputDeadband( HJTypes::SignalBipolar::NotFitted );

    DataItem<HJTypes::Velocity> ehduInterfaceVesselSpeedThreshold( HJTypes::Velocity::NotFitted );
}


void XCIUControlInterfaceParameters::Init()
{
    if ( XCIUControlInterface::NodeRecordExists() )
    {
        // Load parameters
        if ( XCIUControlInterface::Configuration().ExternalControlStationIsFitted )
        {
            xciName.Set( XCIUControlInterface::Configuration().ExternalControlStation.Name );
        }
        else
        {
            xciName.ResetToDefault();
        }
        propulsionType.Set( XCIUControlInterface::Configuration().Vessel.PropulsionType );

        auto& j1939section = XCIUControlInterface::Parameters().J1939Interface;
        isArbitraryAddressCapable.Set( j1939section.Gateway.ArbitraryAddressCapable );
        preferredXCIAddress.Set( (Address)j1939section.Gateway.PreferredAddress.BaseValue() );
        lowestAddress.Set( (Address)j1939section.Gateway.LowestArbitraryAddress.BaseValue() );
        highestAddress.Set( (Address)j1939section.Gateway.HighestArbitraryAddress.BaseValue() );
        can1Termination.Set( j1939section.Gateway.CAN1Termination );

        auto& can2section = XCIUControlInterface::Parameters().CAN2Interface;
        can2Termination.Set( can2section.Gateway.CAN2Termination );

        // Before setting these up, reset any existing values from previous Binding...
        preferredStationAddresses.ResetToDefault();
        preferredWaterjetAddresses.ResetToDefault();
        preferredEngineAddresses.ResetToDefault();
        for ( uint_fast8_t i = 0; i < j1939section.StationsCount; i++ )
        {
            preferredStationAddresses.Set( i, (Address)j1939section.Stations[i].PreferredAddress.BaseValue() );
        }
        for ( uint_fast8_t i = 0; i < j1939section.WaterjetsCount; i++ )
        {
            preferredWaterjetAddresses.Set( i, (Address)j1939section.Waterjets[i].PreferredAddress.BaseValue() );
        }
        for ( uint_fast8_t i = 0; i < j1939section.EnginesCount; i++ )
        {
            preferredEngineAddresses.Set( i, (Address)j1939section.Engines[i].PreferredAddress.BaseValue() );
        }
        preferredElectricalSystemAlarmControllerAddress.Set( (Address) j1939section.ElectricalSystemAlarmController.PreferredAddress.BaseValue() );

        associatedOperatorHMISourceAddresses.ResetToDefault();
        for ( uint_fast8_t i = 0; i < j1939section.AssociatedHMIsCount; i++ )
        {
            associatedOperatorHMISourceAddresses.Set( i, (Address)j1939section.AssociatedHMIs[i].SourceAddress.BaseValue() );
        }

        throttleOutputEngageLimit.ResetToDefault();
        throttleOutputDisengageLimit.ResetToDefault();
        auto& gearboxInterface = XCIUControlInterface::Parameters().GearboxInterface;
        for ( uint_fast8_t i = 0; i < gearboxInterface.LimitsCount; i++ )
        {
            throttleOutputEngageLimit.Set( i, gearboxInterface.Limits[i].ThrottleOutputEngageLimit );
            throttleOutputDisengageLimit.Set( i, gearboxInterface.Limits[i].ThrottleOutputDisengageLimit );
        }

        zeroInputDeadband.Set( XCIUControlInterface::Parameters().ControlInterface.ThreeAxisControl.ZeroInputDeadband );

        ehduInterfaceVesselSpeedThreshold.Set( XCIUControlInterface::Parameters().ExternalInterface.RangeFeedback.VesselSpeedThreshold );
    }
    else
    {
        // Reset parameters to defaults
        xciName.ResetToDefault();
        propulsionType.ResetToDefault();
        isArbitraryAddressCapable.ResetToDefault();
        lowestAddress.ResetToDefault();
        highestAddress.ResetToDefault();
        preferredXCIAddress.ResetToDefault();
        preferredStationAddresses.ResetToDefault();
        preferredWaterjetAddresses.ResetToDefault();
        preferredEngineAddresses.ResetToDefault();
        preferredElectricalSystemAlarmControllerAddress.ResetToDefault();
        associatedOperatorHMISourceAddresses.ResetToDefault();
        throttleOutputEngageLimit.ResetToDefault();
        throttleOutputDisengageLimit.ResetToDefault();
        zeroInputDeadband.ResetToDefault();
        can1Termination.ResetToDefault();
        can2Termination.ResetToDefault();
        ehduInterfaceVesselSpeedThreshold.ResetToDefault();
    }

    // NOTE: Dependent classes expect this to be called EVEN if the parameters are all left at their default values.
    NewParametersLoaded();
}


uint_fast8_t XCIUControlInterfaceParameters::XCIInstance()
{
    // NOTE that all Function Instances are 1-based for XCP!
    if ( xciName.Value() == HJTypes::ControlStationName::JETlink2 )
    {
        return 2;
    }
    // For ALL other names, assume there is only ONE (and it's us!)
    return 1;
}

HJTypes::ControlStationName XCIUControlInterfaceParameters::XCIName()
{
    return xciName.Value();
}

HJTypes::VesselPropulsionType XCIUControlInterfaceParameters::PropulsionType()
{
    return propulsionType.Value();
}

bool XCIUControlInterfaceParameters::IsArbitraryAddressCapable()
{
    return isArbitraryAddressCapable.Value();
}

Address XCIUControlInterfaceParameters::LowestAddress()
{
    return lowestAddress.Value();
}

Address XCIUControlInterfaceParameters::HighestAddress()
{
    return highestAddress.Value();
}

Address XCIUControlInterfaceParameters::PreferredXCIAddress()
{
    return preferredXCIAddress.Value();
}

HJTypes::Discrete XCIUControlInterfaceParameters::CAN1Termination()
{
    return can1Termination.Value();
}

HJTypes::Discrete XCIUControlInterfaceParameters::CAN2Termination()
{
    return can2Termination.Value();
}

Address XCIUControlInterfaceParameters::PreferredStationAddress( uint_fast8_t globalIndex )
{
    // This will automagically return the default value (AddressNull) for out-of-range index...
    return preferredStationAddresses.Value( globalIndex );
}


// PENDING: CAP: NOTE that in future the Waterjet and Engine Address Indexing WILL be changing!!!
// For now they are expected to be in "Left-to-Right across the Back-of-the-Boat" order (which matches XCP-Function-Instance Order!).
// In the CAP future they will switch to being in `PropulsionLineMap::Index` order (aka "Sparsely-Populated" Order)...

Address XCIUControlInterfaceParameters::PreferredWaterjetAddress( HJTypes::PropulsionLineLocation location )
{
    uint_fast8_t index = XCPAddressManager::ToInstance( location );
    // This will automagically return the default value (AddressNull) for out-of-range index...
    return preferredWaterjetAddresses.Value( index );
}

Address XCIUControlInterfaceParameters::PreferredEngineAddress( HJTypes::PropulsionLineLocation location )
{
    uint_fast8_t index = XCPAddressManager::ToInstance( location );
    // This will automagically return the default value (AddressNull) for out-of-range index...
    return preferredEngineAddresses.Value( (uint8_t)index );
}

Address XCIUControlInterfaceParameters::AssociatedOperatorHMISourceAddress( uint_fast8_t globalOperatingPositionIndex )
{
    if ( globalOperatingPositionIndex < associatedOperatorHMISourceAddresses.Count )
    {
        return associatedOperatorHMISourceAddresses.Value( globalOperatingPositionIndex );
    }
    return Address::AddressNull;
}

Address XCIUControlInterfaceParameters::PreferredElectricalSystemAlarmControllerAddress()
{
    return preferredElectricalSystemAlarmControllerAddress.Value();
}


AddressClaimSTM::Mode XCIUControlInterfaceParameters::AddressClaimMode()
{
    // Determine from Parameters
    return isArbitraryAddressCapable.Value() ? AddressClaimSTM::Mode::SelfConfigurable : AddressClaimSTM::Mode::NonConfigurable;
}


// PENDING: CAP: NOTE that in future the Gearbox Interface Throttle Limits Indexing WILL be changing!!!
// For now they are expected to be in "Left-to-Right across the Back-of-the-Boat" order (which matches XCP-Function-Instance Order!).
// In the CAP future they will switch to being in `PropulsionLineMap::Index` order (aka "Sparsely-Populated" Order)...

HJTypes::PercentageUnipolar XCIUControlInterfaceParameters::ThrottleOutputEngageLimit( HJTypes::PropulsionLineLocation location )
{
    uint_fast8_t index = XCPAddressManager::ToInstance( location );
    return throttleOutputEngageLimit.Value( index );
}

HJTypes::PercentageUnipolar XCIUControlInterfaceParameters::ThrottleOutputDisengageLimit( HJTypes::PropulsionLineLocation location )
{
    uint_fast8_t index = XCPAddressManager::ToInstance( location );
    return throttleOutputDisengageLimit.Value( index );
}

HJTypes::SignalBipolar XCIUControlInterfaceParameters::ZeroInputDeadband()
{
    return zeroInputDeadband.Value();
}

HamJet::Types::HJTypes::Velocity AVX3::XCIUControlInterfaceParameters::EHDUInterfaceVesselSpeedThreshold()
{
    return ehduInterfaceVesselSpeedThreshold.Value();
}
