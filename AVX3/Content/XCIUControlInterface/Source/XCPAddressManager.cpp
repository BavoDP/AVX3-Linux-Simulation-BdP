/// Manages the Addresses claimed on the J1939/ISO11783 External Network for use by XCP messages.
///

// Includes
#include "XCPAddressManager.h"

#include "XCIUControlInterface.h"
#include "XCIUControlInterfaceParameters.h"
#include "Generated/NetworkMap.h"

#include "Context.h"
#include "Utilities.h"

#include "HJIdentity/NodeIdentity.h"
#include "XCTypes/Utilities.h"
#include "SystemModelBase/PropulsionLineMap.h"

using namespace AVX3;
using namespace HamJet::Comms;
using namespace HamJet::Comms::ISO11783;
using namespace HamJet::Comms::Network;
using namespace HamJet::Types;
using namespace HamJet::Types::XCTypes;
using namespace HamJet::Protocols;
using namespace HamJet::Models::System;
using HamJet::Models::SystemModels::AVX3::SystemConstraints;
using HamJet::Characteristics::Identity::NodeIdentity;
using HamJet::Types::XCTypes::Utilities::IsUsableAddress;


// External Functions & Data

// Global data

// Local data
uint8_t XCPAddressManager::_addressClaimMemory[_RequiredAddressClaimHeapSize];
HamJet::RTE::Memory::Heap XCPAddressManager::_addressClaimHeap( _addressClaimMemory, _RequiredAddressClaimHeapSize );

uint8_t XCPAddressManager::_nameDataMemory[_RequiredNameDataHeapSize];
HamJet::RTE::Memory::Heap XCPAddressManager::_nameDataHeap( _nameDataMemory, _RequiredNameDataHeapSize );

XCPAddressManager::AddressClaimVector<XCPAddressManager::_MaxAddressClaims> XCPAddressManager::_allAddresses;
XCPAddressManager::StationAddressesVector XCPAddressManager::_stations;
XCPAddressManager::WaterjetAddressesVector XCPAddressManager::_waterjets;
XCPAddressManager::EngineAddressesVector XCPAddressManager::_engines;
ISO11783::AddressClaimSTM* XCPAddressManager::_pelectricalSystemAlarmController;

XCPAddressManager::StationNamesVector XCPAddressManager::_stationNames;
XCPAddressManager::WaterjetNamesVector XCPAddressManager::_waterjetNames;
XCPAddressManager::EngineNamesVector XCPAddressManager::_engineNames;
AddressClaimNameData* XCPAddressManager::_pelectricalSystemAlarmControllerName;


const AddressClaimSTM* XCPAddressManager::_pexternalPortAddressClaim;


// Constant data

// Local Functions

// Class Implementation

void XCPAddressManager::Init()
{
    // NOTE: MUST be called before the 'ExternalNetworkEstablished' or 'NewNodeRecordLoaded' Triggers or you will suffer a _TRACE_ASSERT_()...

    // Create ALL of the possible Station Name Data's - these don't change from now on apart from the Mode...
    for ( uint_fast8_t i = 0; i < _stationNames.Capacity(); i++ )
    {
        auto* pname = new( _nameDataHeap ) AddressClaimNameData( NodeIdentity::UnitGUID(),
                                                                 // Function Instance is 1-based for XCP!
                                                                 (uint8_t)Function::Station, i + 1,
                                                                 AddressClaimSTM::Mode::Suspended );
        if ( pname != nullptr )
        {
            _stationNames.Add( *pname );
        }
    }
    // Create ALL of the possible Waterjet Name Data's - these don't change from now on apart from the Mode...
    for ( uint_fast8_t i = 0; i < _waterjetNames.Capacity(); i++ )
    {
        auto* pname = new( _nameDataHeap ) AddressClaimNameData( NodeIdentity::UnitGUID(),
                                                                 // Function Instance is 1-based for XCP!
                                                                 (uint8_t)Function::WaterjetController, i + 1,
                                                                 AddressClaimSTM::Mode::Suspended );
        if ( pname != nullptr )
        {
            _waterjetNames.Add( *pname );
        }
    }
    // Create ALL of the possible Engine Name Data's - these don't change from now on apart from the Mode...
    for ( uint_fast8_t i = 0; i < _engineNames.Capacity(); i++ )
    {
        auto* pname = new( _nameDataHeap ) AddressClaimNameData( NodeIdentity::UnitGUID(),
                                                                 // Function Instance is 1-based for XCP!
                                                                 (uint8_t)Function::EngineController, i + 1,
                                                                 AddressClaimSTM::Mode::Suspended );
        if ( pname != nullptr )
        {
            _engineNames.Add( *pname );
        }
    }

    _pelectricalSystemAlarmControllerName = new( _nameDataHeap ) AddressClaimNameData( NodeIdentity::UnitGUID(),
                                                                                       // Function Instance is 1-based for XCP!
                                                                                       (uint8_t)Function::ElectricalSystemAlarmController, 1,
                                                                                       AddressClaimSTM::Mode::Suspended );
}

bool XCPAddressManager::ParametersAreSupported( const XCIUControlInterfaceNodeRecord::ParametersSection::J1939InterfaceSection& dataToCheck,
                                                uint_fast8_t propulsionLineCount )
{
    if ( !IsUsableAddress( dataToCheck.Gateway.PreferredAddress ) && ( dataToCheck.Gateway.PreferredAddress != Address::Global ) )
    {
        return false;
    }
    if ( !IsUsableAddress( dataToCheck.Gateway.LowestArbitraryAddress ) )
    {
        return false;
    }
    if ( !IsUsableAddress( dataToCheck.Gateway.HighestArbitraryAddress ) )
    {
        return false;
    }
    if ( dataToCheck.Gateway.LowestArbitraryAddress >= dataToCheck.Gateway.HighestArbitraryAddress )
    {
        return false;
    }
    for ( uint_fast8_t i = 0; i < dataToCheck.StationsCount; i++ )
    {
        if ( !IsUsableAddress( dataToCheck.Stations[i].PreferredAddress ) && ( dataToCheck.Stations[i].PreferredAddress != Address::Global ) )
        {
            return false;
        }
    }

    // PENDING:(WLF:) This check has already been done at a higher level (with a nice error message) - I'm repeating it here 'cos
    // I don't want to remove the `propulsionLineCount` parameter just now. It will be needed in the future, but for now it would
    // otherwise be un-used...
    if ( (propulsionLineCount > dataToCheck.WaterjetsCount) || (propulsionLineCount > dataToCheck.EnginesCount) )
    {
        return false;
    }
    // PENDING: CAP: NOTE that in future the Waterjet and Engine Address Indexing WILL be changing!!!
    // For now they are expected to be in "Left-to-Right across the Back-of-the-Boat" order (which matches XCP-Function-Instance Order!).
    // In the CAP future they will switch to being in `PropulsionLineMap::Index` order (aka "Sparsely-Populated" Order)...
    // Once that happens, these checks should use `PropulsionLineMap::PropulsionLineIndexIsRelevant()` to check the relevant Addresses.
    for ( uint_fast8_t i = 0; i < dataToCheck.WaterjetsCount; i++ )
    {
        if ( !IsUsableAddress( dataToCheck.Waterjets[i].PreferredAddress ) && ( dataToCheck.Waterjets[i].PreferredAddress != Address::Global ) )
        {
            return false;
        }
    }
    for ( uint_fast8_t i = 0; i < dataToCheck.EnginesCount; i++ )
    {
        if ( !IsUsableAddress( dataToCheck.Engines[i].PreferredAddress ) && ( dataToCheck.Engines[i].PreferredAddress != Address::Global ) )
        {
            return false;
        }
    }
    if ( XCIUControlInterface::NodeRecordExists() &&
         AVX3::Utilities::ElectricalSystemControlIsFitted( XCIUControlInterface::Configuration().Vessel.PropulsionType ) )
    {
        if ( !IsUsableAddress( dataToCheck.ElectricalSystemAlarmController.PreferredAddress ) &&
             ( dataToCheck.ElectricalSystemAlarmController.PreferredAddress != Address::Global ) )
        {
            return false;
        }
    }

    return true;
}

bool XCPAddressManager::AnyAddressClaimHasFailed()
{
    if ( _pexternalPortAddressClaim != nullptr )
    {
        bool failDetected = _pexternalPortAddressClaim->GetState() == AddressClaimSTM::State::CouldntClaim;
        if ( !failDetected )
        {
            for ( auto& iterator : _allAddresses )
            {
                if ( iterator.Item().GetState() == AddressClaimSTM::State::CouldntClaim )
                {
                    failDetected = true;
                    break;
                }
            }
        }
        return failDetected;
    }
    return false;
}


/// Translate a Propulsion-Line Location to an XCP 'Instance' (which is XCP 'Number' - 1)
/// See PropulsionLineMap::PortStarboardIndex for details about how this mapping works.
///
uint32_t XCPAddressManager::ToInstance( HJTypes::PropulsionLineLocation location )
{
    std::optional<uint32_t> instance = PropulsionLineMap::PortStarboardIndex( location, Context::PropulsionLineCount() );
    return instance.has_value() ?  *instance : UINT32_MAX;
}

HJTypes::PropulsionLineLocation XCPAddressManager::ToLocation( uint_fast8_t instance )
{
    //   NJets 1   2   3   4   5   6
    // Inst.
    //  0      C   PO  PO  PO  PO  PO
    //  1      x   SO  C   PI  PI  PI
    //  2      x   x   SO  SI  C   CP
    //  3      x   x   x   SO  SI  CS
    //  4      x   x   x   x   SO  SI
    //  5      x   x   x   x   x   SO
    static constexpr HJTypes::PropulsionLineLocation LookupMatrix[SystemConstraints::MaximumPropulsionLines]
                                                                 [SystemConstraints::MaximumPropulsionLines] =
    {
        { HJTypes::PropulsionLineLocation::Centre, HJTypes::PropulsionLineLocation::PortOuter, HJTypes::PropulsionLineLocation::PortOuter,
            HJTypes::PropulsionLineLocation::PortOuter, HJTypes::PropulsionLineLocation::PortOuter, HJTypes::PropulsionLineLocation::PortOuter },
        { HJTypes::PropulsionLineLocation::Unknown, HJTypes::PropulsionLineLocation::StarboardOuter, HJTypes::PropulsionLineLocation::Centre,
            HJTypes::PropulsionLineLocation::PortInner, HJTypes::PropulsionLineLocation::PortInner, HJTypes::PropulsionLineLocation::PortInner },
        { HJTypes::PropulsionLineLocation::Unknown, HJTypes::PropulsionLineLocation::Unknown, HJTypes::PropulsionLineLocation::StarboardOuter,
            HJTypes::PropulsionLineLocation::StarboardInner, HJTypes::PropulsionLineLocation::Centre, HJTypes::PropulsionLineLocation::CentrePort },
        { HJTypes::PropulsionLineLocation::Unknown, HJTypes::PropulsionLineLocation::Unknown, HJTypes::PropulsionLineLocation::Unknown,
            HJTypes::PropulsionLineLocation::StarboardOuter, HJTypes::PropulsionLineLocation::StarboardInner,
            HJTypes::PropulsionLineLocation::CentreStarboard },
        { HJTypes::PropulsionLineLocation::Unknown, HJTypes::PropulsionLineLocation::Unknown, HJTypes::PropulsionLineLocation::Unknown,
            HJTypes::PropulsionLineLocation::Unknown, HJTypes::PropulsionLineLocation::StarboardOuter,
            HJTypes::PropulsionLineLocation::StarboardInner },
        { HJTypes::PropulsionLineLocation::Unknown, HJTypes::PropulsionLineLocation::Unknown, HJTypes::PropulsionLineLocation::Unknown,
            HJTypes::PropulsionLineLocation::Unknown, HJTypes::PropulsionLineLocation::Unknown, HJTypes::PropulsionLineLocation::StarboardOuter },
    };
    auto npropulsionLines = Context::PropulsionLineCount();
    if ( npropulsionLines <= instance )
    {
        // Not enough Jets - Maybe not Bound
        return HJTypes::PropulsionLineLocation::Unknown;
    }
    return LookupMatrix[instance][npropulsionLines - 1];
}


uint32_t XCPAddressManager::ToFunctionAndInstance( ISO11783Protocol::Address address, Function& function )
{
    uint32_t result = UINT32_MAX;
    function = Function::Invalid;

    for ( uint32_t i = 0; ( i < _stations.Count()) && ( UINT32_MAX == result); i++ )
    {
        if ( _stations.Item( i ).ClaimedAddress() == address )
        {
            function = Function::Station;
            result = i;
        }
    }
    for ( uint32_t i = 0; ( i < _waterjets.Count() ) && ( UINT32_MAX == result ); i++ )
    {
        if ( _waterjets.Item( i ).ClaimedAddress() == address )
        {
            function = Function::WaterjetController;
            result = i;
        }
    }
    for ( uint32_t i = 0; ( i < _engines.Count() ) && ( UINT32_MAX == result ); i++ )
    {
        if ( _engines.Item( i ).ClaimedAddress() == address )
        {
            function = Function::EngineController;
            result = i;
        }
    }
    return result;
}

ISO11783Protocol::Address XCPAddressManager::ToAddress( Function function, uint_fast8_t instance )
{
    ISO11783Protocol::Address result = ISO11783Protocol::Address::AddressNull;
    switch ( function )
    {
    case Function::ExternalControlInterface:
    {
        if ( auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
             NoNetwork != externalNetwork )
        {
            result = NetworkService::Port( externalNetwork )->LocalAddress();
        }
        break;
    }
    case Function::Station:
    {
        if ( instance == _stations.Count() )
        {
            // This is actually the "External Station" - use the XCI Address...
            if ( auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
                 NoNetwork != externalNetwork )
            {
                result = NetworkService::Port( externalNetwork )->LocalAddress();
            }
        }
        else
        {
            // An actual "physical" Station...
            auto* pclaim = _stations.ItemIfExists( instance );
            if ( pclaim != nullptr )
            {
                result = pclaim->ClaimedAddress();
            }
        }
        break;
    }
    case Function::WaterjetController:
    {
        auto* pclaim = _waterjets.ItemIfExists( instance );
        if ( pclaim != nullptr )
        {
            result = pclaim->ClaimedAddress();
        }
        break;
    }
    case Function::EngineController:
    {
        auto* pclaim = _engines.ItemIfExists( instance );
        if ( pclaim != nullptr )
        {
            result = pclaim->ClaimedAddress();
        }
        break;
    }
    case Function::ElectricalSystemAlarmController:
    {
        if ( _pelectricalSystemAlarmController != nullptr )
        {
            result = _pelectricalSystemAlarmController->ClaimedAddress();
        }
        break;
    }
    default:
        // Leave as 'Address Null'
        break;
    }
    return result;
}

ISO11783Protocol::Address XCPAddressManager::ToAddress( uint_fast8_t globalControlStationIndex )
{
    return ToAddress( Function::Station, globalControlStationIndex );
}

ISO11783Protocol::Address XCPAddressManager::ToAddress( HJTypes::PropulsionLineLocation location )
{
    return ToAddress( Function::WaterjetController, ToInstance( location ) );
}

ISO11783Protocol::Address XCPAddressManager::ToEngineAddress( HJTypes::PropulsionLineLocation location )
{
    return ToAddress( Function::EngineController, ToInstance( location ) );
}


void XCPAddressManager::HandleNewParametersLoaded()
{
    for ( auto& iterator : _stationNames )
    {
        iterator.Item().Mode = XCIUControlInterfaceParameters::AddressClaimMode();
    }
    for ( auto& iterator : _waterjetNames )
    {
        iterator.Item().Mode = XCIUControlInterfaceParameters::AddressClaimMode();
    }
    for ( auto& iterator : _engineNames )
    {
        iterator.Item().Mode = XCIUControlInterfaceParameters::AddressClaimMode();
    }
    if ( _pelectricalSystemAlarmControllerName != nullptr )
    {
        _pelectricalSystemAlarmControllerName->Mode = XCIUControlInterfaceParameters::AddressClaimMode();
    }

}

void XCPAddressManager::HandleExternalNetwork0Established( NetworkPortReference networkReference )
{
    // Initial call to Configure() made at start-up
    // NOTE that this Trigger is pulled AFTER the Node Record has been loaded - this is important as Configure() relies on 'Context'...
    Configure();
}

void XCPAddressManager::HandleNewNodeRecordLoaded()
{
    if ( NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 ) != NoNetwork )
    {
        // This is a new Binding attempt - Re-configure
        Configure();
    }
    // else - this is the initial load of a Node Record at start-up
    // We need to delay the first call to Configure() until AFTER the External Network has been built.
}

void XCPAddressManager::Configure()
{
    // At this point we have attempted to load a Node Record AND the External Network has been established - guaranteed
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );

    // Clear out anything from a previous Binding
    for ( auto& addressIterator : _allAddresses )
    {
        auto& addressClaim = addressIterator.Item();
        addressClaim.Stop();
        addressClaim.ReleaseClaimedAddress();
    }
    _allAddresses.Clear();
    _stations.Clear();
    _waterjets.Clear();
    _engines.Clear();
    _addressClaimHeap.Clear();

    // If we don't have a valid Node Record - don't do ANY of this - don't even try...
    if ( !XCIUControlInterface::NodeRecordExists() )
    {
        // Attach the EMPTY list of extra Address Claims, then bang out...
        auto* pport = NetworkService::Port( externalNetwork );
        pport->AttachAddressClaims( _allAddresses );
        return;
    }

    AddressClaimSTM* pclaim;

    // PENDING: CAP: NOTE that in future the Waterjet and Engine Address Indexing WILL be changing!!!
    // For now they are expected to be in "Left-to-Right across the Back-of-the-Boat" order (which matches XCP-Function-Instance Order!).
    // In the CAP future they will switch to being in `PropulsionLineMap::Index` order...

    uint_fast8_t index = 0;
    // First do all the Stations (by XCP-Index <=-> Global Index - which we treat as the same thing)
    // For Stations we go until we see a Null Address in the Parameters...
    ISO11783Protocol::Address preferredAddress = XCIUControlInterfaceParameters::PreferredStationAddress( index );
    while ( ( preferredAddress != ISO11783Protocol::Address::AddressNull ) && (index < SystemConstraints::MaximumControlStations) )
    {
        pclaim = new( _addressClaimHeap ) AddressClaimSTM( _stationNames.Item( index ), preferredAddress,
                                                           XCIUControlInterfaceParameters::LowestAddress(),
                                                           XCIUControlInterfaceParameters::HighestAddress() );
        if ( pclaim != nullptr )
        {
            _stations.Add( *pclaim );
            _allAddresses.Add( *pclaim );
        }
        preferredAddress = XCIUControlInterfaceParameters::PreferredStationAddress( ++index );
    }
    // Now do all the Waterjets and Engines, mapping the XCP-Index to Location
    index = 0;
    while ( index < Context::PropulsionLineCount() )
    {
        if ( preferredAddress = XCIUControlInterfaceParameters::PreferredWaterjetAddress( ToLocation( index ) );
             preferredAddress != ISO11783Protocol::Address::AddressNull )
        {
            pclaim = new( _addressClaimHeap ) AddressClaimSTM( _waterjetNames.Item( index ), preferredAddress,
                                                               XCIUControlInterfaceParameters::LowestAddress(),
                                                               XCIUControlInterfaceParameters::HighestAddress() );
            if ( pclaim != nullptr )
            {
                _waterjets.Add( *pclaim );
                _allAddresses.Add( *pclaim );
            }
        }
        if ( preferredAddress = XCIUControlInterfaceParameters::PreferredEngineAddress( ToLocation( index ) );
             preferredAddress != ISO11783Protocol::Address::AddressNull )
        {
            pclaim = new( _addressClaimHeap ) AddressClaimSTM( _engineNames.Item( index ), preferredAddress,
                                                               XCIUControlInterfaceParameters::LowestAddress(),
                                                               XCIUControlInterfaceParameters::HighestAddress() );
            if ( pclaim != nullptr )
            {
                _engines.Add( *pclaim );
                _allAddresses.Add( *pclaim );
            }
        }
        ++index;
    }
    if ( AVX3::Utilities::ElectricalSystemControlIsFitted( XCIUControlInterface::Configuration().Vessel.PropulsionType ) )
    {
        _DEBUG_ASSERT_( _pelectricalSystemAlarmControllerName != nullptr );
        if ( preferredAddress = XCIUControlInterfaceParameters::PreferredElectricalSystemAlarmControllerAddress();
             preferredAddress != ISO11783Protocol::Address::AddressNull &&
             _pelectricalSystemAlarmControllerName != nullptr )
        {
            _pelectricalSystemAlarmController = new( _addressClaimHeap ) AddressClaimSTM( *_pelectricalSystemAlarmControllerName, preferredAddress,
                                                                                          XCIUControlInterfaceParameters::LowestAddress(),
                                                                                          XCIUControlInterfaceParameters::HighestAddress() );
            if ( _pelectricalSystemAlarmController != nullptr )
            {
                _allAddresses.Add( *_pelectricalSystemAlarmController );
            }
        }
    }

    auto* pport = NetworkService::Port( externalNetwork );
    pport->AttachAddressClaims( _allAddresses );
    pport->StopAddressClaim();

    // Don't check for XCIUControlInterface::NodeRecordExists() - if we don't have a Node Record, all Parameters will have reverted to defaults...
    auto* pxciName = NetworkStack::NameData( externalNetwork );
    if ( pxciName != nullptr )
    {
        pxciName->FunctionInstance = XCIUControlInterfaceParameters::XCIInstance();
        pxciName->Mode = XCIUControlInterfaceParameters::AddressClaimMode();
    }
    if ( pport->SetLocalAddressRange( XCIUControlInterfaceParameters::LowestAddress(), XCIUControlInterfaceParameters::HighestAddress() ) &&
         pport->SetLocalAddress( XCIUControlInterfaceParameters::PreferredXCIAddress() ) )
    {
        // Claim our base XCI Address...
        pport->StartAddressClaim();
    }
}

void XCPAddressManager::HandleAddressClaimSignal( const AddressClaimSTM* psignaller, AddressClaimSTM::Signal signal )
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( ( externalNetwork != NoNetwork ) &&
         ( ( signal == AddressClaimSTM::Signal::GotAddress ) || ( signal == AddressClaimSTM::Signal::CouldntClaimAddress ) ) )
    {
        // Address Claim is finished!!! See if it was an XCP one and if so, kick off the next (if any)...
        // We don't care about any other Signals - losing the Address is handled by us always reading it from the STM when we want to send...
        auto* pport = NetworkService::Port( externalNetwork );
        uint32_t next = UINT32_MAX;
        if ( pport->IsThisPortsMachine( psignaller ) )
        {
            // This value will NEVER change for as long as this software is running - we never tear-down and re-create the Network Ports...
            _pexternalPortAddressClaim = psignaller;
            next = 0;
        }
        else
        {
            for ( auto& iterator : _allAddresses )
            {
                if ( &( iterator.Item() ) == psignaller )
                {
                    next = iterator.Index() + 1;
                    break;
                }
            }
        }
        if ( next < _allAddresses.Count() && ( _allAddresses.Item( next ).GetState() == AddressClaimSTM::State::Idle ) )
        {
            _allAddresses.Item( next ).Start();
        }
    }
}
