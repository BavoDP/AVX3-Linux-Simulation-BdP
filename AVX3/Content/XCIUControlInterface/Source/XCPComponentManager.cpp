/// Management of J1939/ISO11783 Component Nodes in an AVX XCP-based System.
///
/// This class provides basic node functions like reporting CI, SI, and  PGNLists.
/// On going Operational all of the required Identification data is read from relevant Nodes and cached for responding to Requests.
///

// Includes
#include "XCPComponentManager.h"
#include "XCPAddressManager.h"
#include "Generated/NetworkMap.h"

#include "SystemModelManager.h"

#include "XCProtocol/Protocol.h"
#include "XCProtocol/PGNUsageLists.h"
#include "NMEA2000Protocol/PGN.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HJDataUtilities/Packer.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Comms::Network;
using namespace HamJet::Comms::NMEA2000;
using namespace HamJet::Types;
using namespace HamJet::Protocols;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Characteristics;
using HamJet::RTE::Collections::Blob;
using HamJet::RTE::Utilities::StringHelper;
using HamJet::Characteristics::Identity::NodeIdentity;

using namespace HamJet::RTE::Diagnostics;


// External Functions & Data

// Global data

// Local data
namespace
{
    static constexpr NMEA2000Types::PGN::BaseT StandardRxPGNs[] =
    {
        ISO11783Protocol::PGNumber::PGNAddressClaimed,
        ISO11783Protocol::PGNumber::PGNConnectionModeClearToSend,
    };
    static constexpr uint32_t nStandardRxPGNs = NUM_ELEMS( StandardRxPGNs );

    static constexpr NMEA2000Types::PGN::BaseT StandardTxPGNs[] =
    {
        ISO11783Protocol::PGNumber::PGNAcknowledgementMessage,
        ISO11783Protocol::PGNumber::PGNAddressClaimed,
        ISO11783Protocol::PGNumber::PGNConnectionModeRequestToSend,
        ISO11783Protocol::PGNumber::PGNTransportProtocolDataTransfer,
        ISO11783Protocol::PGNumber::PGNTimeDate,
        ISO11783Protocol::PGNumber::PGNComponentIdentification,
        ISO11783Protocol::PGNumber::PGNSoftwareIdentification,
        NMEA2000Protocol::PGNumber::PGNPGNList
    };
    static constexpr uint32_t nStandardTxPGNs = NUM_ELEMS( StandardTxPGNs );

    constexpr uint32_t MaxPGNsToSend = Maximum( XCProtocol::nXCIRxPGNs, XCProtocol::nXCITxPGNs,
                                                XCProtocol::nEngineRxPGNs, XCProtocol::nEngineTxPGNs,
                                                XCProtocol::nWaterjetRxPGNs, XCProtocol::nWaterjetTxPGNs ) +
                                       Maximum( nStandardRxPGNs, nStandardTxPGNs );
}

const NMEA2000Types::PGN::BaseT* XCPComponentManager::_ptxListToSend = nullptr;
uint32_t XCPComponentManager::_ntxListToSend = 0;
Address XCPComponentManager::_txListDestination;
Address XCPComponentManager::_txListSource;

XCPComponentManager::StationIdentificationCacheVector XCPComponentManager::_stations;
XCPComponentManager::WaterjetIdentificationCacheVector XCPComponentManager::_waterjets;
XCPComponentManager::EngineIdentificationCacheVector XCPComponentManager::_engines;
XCPComponentManager::IdentificationCacheVector<XCPComponentManager::_MaxIdentificationCaches> XCPComponentManager::_allIdentificationCaches;

uint8_t XCPComponentManager::_heapMemory[_RequiredIdentificationCacheHeapSize];
HamJet::RTE::Memory::Heap XCPComponentManager::_identificationCacheHeap( _heapMemory, _RequiredIdentificationCacheHeapSize );

uint32_t XCPComponentManager::_identificationToFetchIndex = UINT32_MAX;
Requestor XCPComponentManager::_identificationRequestor;


// Constant data

// Local Functions

// Class Implementation

void XCPComponentManager::HandleSystemModelUpdated()
{
    _identificationCacheHeap.Clear();
    _allIdentificationCaches.Clear();
    _stations.Clear();
    _waterjets.Clear();
    _engines.Clear();

    auto& systemModel = SystemModelManager::Instance().SystemModel();

    // Make IdentificationCaches for the Primary SDU at the first Operating Position of all the Stations...
    for ( auto& stationIterator : systemModel.ControlStations() )
    {
        // Only add Remote Stations - not External ones...
        if ( !stationIterator.Item().IsExternal )
        {
            auto* poperatingPosition = stationIterator.Item().OperatingPositions().ItemIfExists( 0 );
            if ( poperatingPosition != nullptr )
            {
                // While an Operating Position can have multiple Operator HMIs, the status quo is a single Primary Operator HMI,
                // which is sufficient to describe the Station for XCP
                // PENDING: this means an Operating Position without a Primary Operator HMI (eg, some EHX Stations) will be invisible to XCP
                if ( const auto* poperatorHMI = poperatingPosition->OperatorHMIWithRole( AVX3Types::OperatorHMIRole::Primary );
                     poperatorHMI != nullptr )
                {
                    // Target the SDUDisplay Node (Node 2) ONLY
                    if ( auto* pnewItem = new( _identificationCacheHeap ) AVXComponentIdentificationCache( *poperatorHMI, 2 );
                         nullptr != pnewItem )
                    {
                        _stations.Add( *pnewItem );
                        _allIdentificationCaches.Add( *pnewItem );
                    }
                }
            }
        }
    }
    // Make IdentificationCaches for all of the Propulsion-Lines...
    // BUT!!! We have to do it in XCP 'Instance' order - not System Model (Node Record?) order!
    for ( uint_fast8_t i = 0; i < systemModel.PropulsionLines().Count(); i++ )
    {
        // Map the XCP 'Instance' to the correct Location...
        HJTypes::PropulsionLineLocation targetLocation = XCPAddressManager::ToLocation( i );
        // Now find that Location in the System Model...
        for ( auto& plineIterator : systemModel.PropulsionLines() )
        {
            if ( plineIterator.Item().BoundLocation() == targetLocation )
            {
                auto& pline = plineIterator.Item();
                // This is the droid we're looking for!
                // Find the first non-null Jet...
                SystemFunction* pjet = ( nullptr != pline.JetSteering() ) ? static_cast<SystemFunction*>( pline.JetSteering() )
                                                                          : static_cast<SystemFunction*>( pline.JetReverse() );
                if ( nullptr != pjet )
                {
                    // Target either JCUControl Node (0 or 1)
                    if ( auto* pnewItem = new( _identificationCacheHeap ) AVXComponentIdentificationCache( *pjet, 0, 1 );
                         nullptr != pnewItem )
                    {
                        _waterjets.Add( *pnewItem );
                        _allIdentificationCaches.Add( *pnewItem );
                    }
                }
                auto* pengine = pline.Engine();
                if ( nullptr != pengine )
                {
                    // Target either PCUPropulsionLine Node (0 or 1)
                    if ( auto* pnewItem = new( _identificationCacheHeap ) AVXComponentIdentificationCache( *pengine, 0, 1 );
                         nullptr != pnewItem )
                    {
                        _engines.Add( *pnewItem );
                        _allIdentificationCaches.Add( *pnewItem );
                    }
                }
                // Stop looking and go on to the next Location in the bA1 order
                break;
            }
        }
    }
    // Start fetching all the Data...
    _identificationToFetchIndex = 0;
    Trace::WriteLine( "%s: Start fetching... Index = %u of %u", __FUNCTION__, _identificationToFetchIndex, _allIdentificationCaches.Count() );
}


void XCPComponentManager::Tick()
{
    if ( _ptxListToSend != nullptr )
    {
        // Someone asked for the PGN Lists!!! Send the Tx one...
        uint8_t packedPGNBuffer[MaxPGNsToSend * NMEA2000Types::PGN::Width];
        Blob txPGNListData;

        Packer pgnPacker( packedPGNBuffer, NUM_ELEMS( packedPGNBuffer ) );
        // EVERYTHING supports the Standard list...
        for ( auto pgn : StandardTxPGNs )
        {
            pgnPacker.Add( pgn, NMEA2000Types::PGN::Width );
        }
        // Now add the Function-specific ones (if any)
        for ( uint32_t i = 0; i < _ntxListToSend; i++ )
        {
            pgnPacker.Add( *(_ptxListToSend + i), NMEA2000Types::PGN::Width );
        }
        txPGNListData.Set( packedPGNBuffer, pgnPacker.Size() );
        // Send the response - from the specified Source, to the specified Destination
        NMEA2000Protocol::PGNList response( NMEA2000Types::TransmittedPGNGroupFunctionCode::TransmitPGNListMessage, &txPGNListData );
        if ( SendResponse( response, _txListSource, _txListDestination ) )
        {
            _ptxListToSend = nullptr;
            _ntxListToSend = 0;
        }
    }
    else if ( ( _identificationToFetchIndex < _allIdentificationCaches.Count() ) && !_identificationRequestor.IsRunning() )
    {
        // If THIS Unit is all done, move on to the next Unit for next time around...
        if ( _allIdentificationCaches.Item( _identificationToFetchIndex ).HasEverything() )
        {
            _identificationToFetchIndex = IndexOfNextIdentificationToFetch();
        }
        else
        {
            // Request the next thing we need from THIS Unit, OR move on to the next Unit for next time around...
            if ( !_allIdentificationCaches.Item( _identificationToFetchIndex ).GetNextData( _identificationRequestor ) )
            {
                _identificationToFetchIndex = IndexOfNextIdentificationToFetch();
            }
        }
    }
    else
    {
        // Nothing to do!!! Take a break...
    }
}


bool XCPComponentManager::HandleComponentIdentificationRequest( NetworkPortReference sourceNetwork, Address sourceAddress,
                                                                Address destinationAddress, AcknowledgementMessage& ack )
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( (externalNetwork == NoNetwork) || (sourceNetwork != externalNetwork) )
    {
        // WTF? Do NOTHING!
        return false;
    }

    char identificationString[_MaxComponentIdentificationSize];
    Blob identification;
    // Default to NOT sending a ACK/NACK (if we don't recognise the Address this will be the default)
    bool gotData = true;
    // Set up the Acknowledgement to be a NACK if the Request fails..
    ack.ControlByte = ISO11783Types::AcknowledgementType::NACK;

    auto* pport = NetworkService::Port( externalNetwork );
    if ( pport->LocalAddress() == destinationAddress )
    {
        // This is targeted at the Local XCIU
        auto count = StringHelper::Format( identificationString, sizeof( identificationString ),
                                           "%s*%sXCIU*%s**", _Make, _ModelPrefix, (const char*)NodeIdentity::UnitSerialNumber() );
        identification.Set( (uint8_t*)identificationString, (uint32_t)count );
        Trace::WriteLineIf( _Trace, "%s: => %s (%d)", __FUNCTION__, identificationString, count );
    }
    else if ( ( Address::AddressGlobal != destinationAddress ) && pport->AddressMatches( destinationAddress ) )
    {
        XCTypes::Function function;
        uint32_t instance = XCPAddressManager::ToFunctionAndInstance( destinationAddress, function );
        AVXComponentIdentificationCache* ptarget = nullptr;

        switch ( function )
        {
        case XCTypes::Function::Station:
            ptarget = _stations.ItemIfExists( instance );
            break;
        case XCTypes::Function::WaterjetController:
            ptarget = _waterjets.ItemIfExists( instance );
            break;
        case XCTypes::Function::EngineController:
            ptarget = _engines.ItemIfExists( instance );
            break;
        default:
            // Unsupported Function - WTF???
            // Leave 'ptarget' as nullptr so we NAK
            break;
        }
        if ( ( ptarget != nullptr) && (StringHelper::Length( ptarget->SerialNumber() ) > 0) )
        {
            auto count = StringHelper::Format( identificationString, sizeof( identificationString ),
                                               "%s*%s%s*%s**", _Make, _ModelPrefix, ptarget->Model(), ptarget->SerialNumber() );
            identification.Set( (uint8_t*)identificationString, (uint32_t)count );
            Trace::WriteLineIf( _Trace, "%s: => %s (%d)", __FUNCTION__, identificationString, count );
        }
        else
        {
            // Please try again later...
            gotData = false;
        }
    }
    else
    {
        // Unrecognised (or Global) Address - WTF??? Ignore...
    }

    if ( !identification.IsEmpty() )
    {
        // Send the response - swapping the Source and Destination...
        ComponentIdentification response( &identification );
        (void)SendResponse( response, destinationAddress, sourceAddress );
    }
    // Request Handlers return "Send ACK" - i.e. 'true' to send an ACK/NACK, 'false' to send nothing beyond what the Handler sends
    // Send a ACK/NACK *IF* we recognised the Address, but we got no data...
    return !gotData;
}

bool XCPComponentManager::HandleSoftwareIdentificationRequest( NetworkPortReference sourceNetwork, Address sourceAddress,
                                                               Address destinationAddress, AcknowledgementMessage& ack )
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( (externalNetwork == NoNetwork) || (sourceNetwork != externalNetwork) )
    {
        // WTF? Do NOTHING!
        return false;
    }

    char identificationString[_MaxSoftwareIdentificationSize];
    Blob identification;
    // Default to NOT sending a ACK/NACK (if we don't recognise the Address this will be the default)
    bool gotData = true;
    // Set up the Acknowledgement to be a NACK if the Request fails..
    ack.ControlByte = ISO11783Types::AcknowledgementType::NACK;

    auto* pport = NetworkService::Port( externalNetwork );
    if ( pport->LocalAddress() == destinationAddress )
    {
        char pkgVerTemp[HamJet::Characteristics::Identity::PackageVersion::MaxStringLength];
        char appVerTemp[HamJet::Characteristics::Identity::Version::MaxStringLength];
        char bootVerTemp[HamJet::Characteristics::Identity::Version::MaxStringLength];

        auto count = StringHelper::Format( identificationString, sizeof( identificationString ),
                                           "%s*%s*%s*%s*", NodeIdentity::PackageVersion().ToString( pkgVerTemp ),
                                                           NodeIdentity::ApplicationVersion().ToString( appVerTemp ),
                                                           NodeIdentity::BootloaderVersion().ToString( bootVerTemp ),
                                                           XCProtocol::Version );
        identification.Set( (uint8_t*)identificationString, (uint32_t)count );
        Trace::WriteLineIf( _Trace, "%s: => %s (%d)", __FUNCTION__, identificationString, count );
    }
    else if ( ( Address::AddressGlobal != destinationAddress ) && pport->AddressMatches( destinationAddress ) )
    {
        XCTypes::Function function;
        uint32_t instance = XCPAddressManager::ToFunctionAndInstance( destinationAddress, function );
        AVXComponentIdentificationCache* ptarget = nullptr;

        switch ( function )
        {
        case XCTypes::Function::Station:
            ptarget = _stations.ItemIfExists( instance );
            break;
        case XCTypes::Function::WaterjetController:
            ptarget = _waterjets.ItemIfExists( instance );
            break;
        case XCTypes::Function::EngineController:
            ptarget = _engines.ItemIfExists( instance );
            break;
        default:
            // Unsupported Function - WTF???
            // Leave 'ptarget' as nullptr so we NAK
            break;
        }
        if ( ( ptarget != nullptr ) && ( StringHelper::Length( ptarget->PackageVersion() ) > 0 ) &&
                                       ( StringHelper::Length( ptarget->ApplicationVersion() ) > 0 ) &&
                                       ( StringHelper::Length( ptarget->BootloaderVersion() ) > 0 ) )
        {
            auto count = StringHelper::Format( identificationString, sizeof( identificationString ),
                                               "%s*%s*%s**", ptarget->PackageVersion(),
                                                             ptarget->ApplicationVersion(), ptarget->BootloaderVersion() );
            identification.Set( (uint8_t*)identificationString, (uint32_t)count );
            Trace::WriteLineIf( _Trace, "%s: => %s (%d)", __FUNCTION__, identificationString, count );
        }
        else
        {
            // Please try again later...
            gotData = false;
        }
    }
    else
    {
        // Unrecognised (or Global) Address - WTF??? Ignore...
    }

    if ( !identification.IsEmpty() )
    {
        // Send the response - swapping the Source and Destination...
        // We always send *4* fields (although some might be empty) => "package-version*application-version*bootloader-version*protocol-version*"
        SoftwareIdentification response( _SoftwareIDFieldCount, &identification );
        (void)SendResponse( response, destinationAddress, sourceAddress );
    }
    // Request Handlers return "Send ACK" - i.e. 'true' to send an ACK/NACK, 'false' to send nothing beyond what the Handler sends
    // Send a ACK/NACK *IF* we recognised the Address, but we got no data...
    return !gotData;
}

// NOTE:- From the NMEA2000 Specification:
// > All [ISO Request (PGN 059904) / NMEA Request group function (PGN 126208)] requests for the PGN List parameter group shall be
// > destination address specific (as opposed to global). Once a node issues an [ISO / NMEA] Request for PGN List, the node shall not
// > issue a subsequent [ISO / NMEA] Request for PGN List until the full response has been received for the first request or the response
// > has timed out in accordance with ISO 11783 - 3, “Controller response time and time out defaults”
//
bool XCPComponentManager::HandlePGNListRequest( NetworkPortReference sourceNetwork, Address sourceAddress,
                                                Address destinationAddress, AcknowledgementMessage& ack )
{
    auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
    if ( (externalNetwork == NoNetwork) || (sourceNetwork != externalNetwork) )
    {
        // WTF? Do NOTHING!
        return false;
    }

    Blob rxPGNListData;
    const NMEA2000Types::PGN::BaseT* prxListToSend = nullptr;
    uint32_t nrxListToSend = 0;

    // Default to NOT sending a ACK/NACK (if we don't recognise the Address this will be the default)
    bool gotData = true;
    // Set up the Acknowledgement to be a NACK if the Request fails..
    ack.ControlByte = ISO11783Types::AcknowledgementType::NACK;

    auto* pport = NetworkService::Port( externalNetwork );
    if ( pport->LocalAddress() == destinationAddress )
    {
        prxListToSend = XCProtocol::XCIRxPGNs;
        nrxListToSend = XCProtocol::nXCIRxPGNs;
        _ptxListToSend = XCProtocol::XCITxPGNs;
        _ntxListToSend = XCProtocol::nXCITxPGNs;
    }
    else if ( ( Address::AddressGlobal != destinationAddress ) && pport->AddressMatches( destinationAddress ) )
    {
        XCTypes::Function function;
        (void)XCPAddressManager::ToFunctionAndInstance( destinationAddress, function );
        switch ( function )
        {
        // NOTE: Will be sent as 'Broadcast' 'cos it's tiny...
        case XCTypes::Function::Station:
            // Station doesn't send or receive ANYTHING - send an empty list
            prxListToSend = XCProtocol::XCIRxPGNs;
            nrxListToSend = 0;
            _ptxListToSend = XCProtocol::XCITxPGNs;
            _ntxListToSend = 0;
            break;
        case XCTypes::Function::WaterjetController:
            prxListToSend = XCProtocol::WaterjetRxPGNs;
            nrxListToSend = XCProtocol::nWaterjetRxPGNs;
            _ptxListToSend = XCProtocol::WaterjetTxPGNs;
            _ntxListToSend = XCProtocol::nWaterjetTxPGNs;
            break;
        case XCTypes::Function::EngineController:
            prxListToSend = XCProtocol::EngineRxPGNs;
            nrxListToSend = XCProtocol::nEngineRxPGNs;
            _ptxListToSend = XCProtocol::EngineTxPGNs;
            _ntxListToSend = XCProtocol::nEngineTxPGNs;
            break;
        default:
            // Something unsupported (yet) - NAK!
            gotData = false;
            break;
        }
    }
    else
    {
        // Unrecognised (or Global) Address - WTF??? Ignore...
    }

    if ( prxListToSend != nullptr )
    {
        uint8_t packedPGNBuffer[MaxPGNsToSend * NMEA2000Types::PGN::Width];
        Packer pgnPacker( packedPGNBuffer, NUM_ELEMS( packedPGNBuffer ) );
        // EVERYTHING supports the Standard list...
        for ( auto pgn : StandardRxPGNs )
        {
            pgnPacker.Add( pgn, NMEA2000Types::PGN::Width );
        }
        // Now add the Function-specific ones (if any)
        for ( uint32_t i = 0; i < nrxListToSend; i++ )
        {
            pgnPacker.Add( prxListToSend[i], NMEA2000Types::PGN::Width );
        }
        rxPGNListData.Set( packedPGNBuffer, pgnPacker.Size() );

        // Send the response(s) - swapping the Source and Destination...
        NMEA2000Protocol::PGNList response( NMEA2000Types::TransmittedPGNGroupFunctionCode::ReceivePGNListMessage, &rxPGNListData );
        (void)SendResponse( response, destinationAddress, sourceAddress );

        _txListDestination = sourceAddress;
        _txListSource = destinationAddress;
    }
    // Request Handlers return "Send ACK" - i.e. 'true' to send an ACK/NACK, 'false' to send nothing beyond what the Handler sends
    // Send a ACK/NACK *IF* we recognised the Address, but we got no data...
    return !gotData;
}


bool XCPComponentManager::SendResponse( BaseProtocol::IParameterGroup& response, Address from, Address to )
{
    if ( CANFrame::IsPDU2( response.PGN() ) && response.EncodedSize() <= BaseProtocol::CANFrame::DataCapacity )
    {
        // Single-Frame, PDU2-style - we can't send it to a specific destination - Broadcast instead...
        return NetworkService::SendFrom( &response, from, NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 ) );
    }
    else
    {
        return NetworkService::SendFrom( &response, from, NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 ), to );
    }
}

uint32_t XCPComponentManager::IndexOfNextIdentificationToFetch()
{
    uint32_t start = _identificationToFetchIndex;
    uint32_t next = (start + 1) % _allIdentificationCaches.Count();
    while ( _allIdentificationCaches.Item( next ).HasEverything() && ( next != start ) )
    {
        next = (next + 1) % _allIdentificationCaches.Count();
    }
    if ( _allIdentificationCaches.Item( next ).HasEverything() )
    {
        // WE ARE ALL DONE!!!
        Trace::WriteLine( "%s: WE ARE ALL DONE!!!", __FUNCTION__ );
        return UINT32_MAX;
    }
    Trace::WriteLineIf( _Trace, "%s: Next = %u of %u", __FUNCTION__, next, _allIdentificationCaches.Count() );
    return next;
}


void XCPComponentManager::HandleMessage( const HJProtocol::Label& message,
                                         NetworkPortReference sourceNetwork, Address sourceAddress )
{
    // Is this a response to a running Request???
    if ( _identificationRequestor.IsRunning() && ( _identificationRequestor.PGN() == message.PGN() ) &&
        ( _identificationRequestor.NetworkPortReference() == sourceNetwork ) && ( _identificationRequestor.Address() == sourceAddress ) )
    {
        // This *IS* the droid we're looking for!!!
        _identificationRequestor.Done();

        auto* prequestingCache = _allIdentificationCaches.ItemIfExists( _identificationToFetchIndex );
        if ( prequestingCache != nullptr )
        {
            prequestingCache->SetFrom( message );
        }
    }
}

void XCPComponentManager::HandleMessage( const HJProtocol::PackageVersionExtended& message,
                                         NetworkPortReference sourceNetwork, Address sourceAddress )
{
    // Is this a response to a running Request???
    if ( _identificationRequestor.IsRunning() && ( _identificationRequestor.PGN() == message.PGN() ) &&
        ( _identificationRequestor.NetworkPortReference() == sourceNetwork ) && ( _identificationRequestor.Address() == sourceAddress ) )
    {
        // This *IS* the droid we're looking for!!!
        _identificationRequestor.Done();

        auto* prequestingCache = _allIdentificationCaches.ItemIfExists( _identificationToFetchIndex );
        if ( prequestingCache != nullptr )
        {
            prequestingCache->SetFrom( message );
        }
    }
}

void XCPComponentManager::HandleMessage( const HJProtocol::ApplicationVersionExtended& message,
                                         NetworkPortReference sourceNetwork, Address sourceAddress )
{
    // Is this a response to a running Request???
    if ( _identificationRequestor.IsRunning() && ( _identificationRequestor.PGN() == message.PGN() ) &&
        ( _identificationRequestor.NetworkPortReference() == sourceNetwork ) && ( _identificationRequestor.Address() == sourceAddress ) )
    {
        // This *IS* the droid we're looking for!!!
        _identificationRequestor.Done();

        auto* prequestingCache = _allIdentificationCaches.ItemIfExists( _identificationToFetchIndex );
        if ( prequestingCache != nullptr )
        {
            prequestingCache->SetFrom( message );
        }
    }
}

void XCPComponentManager::HandleMessage( const HJProtocol::BootloaderVersionExtended& message,
                                         NetworkPortReference sourceNetwork, Address sourceAddress )
{
    // Is this a response to a running Request???
    if ( _identificationRequestor.IsRunning() && ( _identificationRequestor.PGN() == message.PGN() ) &&
        ( _identificationRequestor.NetworkPortReference() == sourceNetwork ) && ( _identificationRequestor.Address() == sourceAddress ) )
    {
        // This *IS* the droid we're looking for!!!
        _identificationRequestor.Done();

        auto* prequestingCache = _allIdentificationCaches.ItemIfExists( _identificationToFetchIndex );
        if ( prequestingCache != nullptr )
        {
            prequestingCache->SetFrom( message );
        }
    }
}

void XCPComponentManager::HandleGroupFunctionError( GroupFunction* pfunction )
{
    // If it was us, simply cancel the request and move on...
    if ( &_identificationRequestor == pfunction )
    {
        _identificationRequestor.Cancel();
        // Move on to the next victim...
        _identificationToFetchIndex = IndexOfNextIdentificationToFetch();
    }
}


const char* XCPComponentManager::AVXComponentIdentificationCache::Model() const
{
    if ( _avxFunction.BoundUnit() == nullptr )
    {
        return "None";
    }
    // This Should-Just-Work(TM) for CCUs??? Automagically???
    return ToString( _avxFunction.BoundUnit()->Type() );
}

bool XCPComponentManager::AVXComponentIdentificationCache::HasEverything() const
{
    return ( StringHelper::Length( _serialNumberLabel ) > 0 ) &&
           ( StringHelper::Length( _packageVersion ) > 0 ) &&
           ( StringHelper::Length( _appVersion ) > 0 ) &&
           ( StringHelper::Length( _bootloaderVersion ) > 0 );
}

bool XCPComponentManager::AVXComponentIdentificationCache::GetNextData( Requestor& infoRequestor ) const
{
    auto* punit = _avxFunction.BoundUnit();
    if ( HasEverything() ||
         (  punit == nullptr ) ||
         ( ( punit->NodeByNumber( _targetNode )->FirstPresentNetworkInfo() == nullptr ) &&
           ((punit->NodeByNumber( _alternateNode ) == nullptr) || (punit->NodeByNumber( _alternateNode )->FirstPresentNetworkInfo() == nullptr)) ) )
    {
        // No Unit bound to this System Function yet (please try again later)... OR we already have everything...
        return false;
    }
    static HJProtocol::LabelParameterPairs labelRequest;
    labelRequest.LabelType.SetValue( HJTypes::LabelType::IdentityUnitSerialNumber );

    uint32_t pgnToGet;
    BaseProtocol::BaseParameterPairs* pfieldsToUse = nullptr;
    // If we can't see the primary Target Node, the alternate MUST be visible (due to the check above)
    HJTypes::NodeNumber nodeToUse = ( punit->NodeByNumber( _targetNode )->FirstPresentNetworkInfo() != nullptr ) ? _targetNode
                                                                                                                 : _alternateNode;

    if ( StringHelper::Length( _serialNumberLabel ) == 0 )
    {
        // Start a Request for Serial Number
        pgnToGet = HJProtocol::PGNLabel;
        pfieldsToUse = &labelRequest;
    }
    else if ( StringHelper::Length( _packageVersion ) == 0 )
    {
        // Start a Request for Package Version
        pgnToGet = HJProtocol::PGNPackageVersionExtended;
    }
    else if ( StringHelper::Length( _appVersion ) == 0 )
    {
        // Start a Request for Application Version
        pgnToGet = HJProtocol::PGNApplicationVersionExtended;
    }
    else if ( StringHelper::Length( _bootloaderVersion ) == 0 )
    {
        // Start a Request for Bootloader Version
        pgnToGet = HJProtocol::PGNBootloaderVersionExtended;
    }
    else
    {
        // Not possible...
        return false;
    }
    auto* pnetworkInfo = _avxFunction.BoundUnit()->NodeByNumber( nodeToUse )->FirstPresentNetworkInfo();
    auto* pport = NetworkService::Port( pnetworkInfo->NetworkID );
    infoRequestor.Start( pgnToGet, *pport, pnetworkInfo->NetworkID, pnetworkInfo->Address, pfieldsToUse );

    return true;
}

void XCPComponentManager::AVXComponentIdentificationCache::SetFrom( const HJProtocol::Label& message )
{
    // +1 as StringHelper::Copy() ALWAYS Null-Terminates...
    StringHelper::Copy( _serialNumberLabel, message.Text.Count() + 1, (const char*)message.Text.Data() );
    Trace::WriteLineIf( _Trace, "%s: Serial Number => %s", __FUNCTION__, _serialNumberLabel );
}

void XCPComponentManager::AVXComponentIdentificationCache::SetFrom( const HJProtocol::PackageVersionExtended& message )
{
    Identity::PackageVersion version{ message.Set, message.Build, message.Patch, message.Stage };
    (void)version.ToString( _packageVersion );
    Trace::WriteLineIf( _Trace, "%s: Package Version => %s", __FUNCTION__, _packageVersion );
}

void XCPComponentManager::AVXComponentIdentificationCache::SetFrom( const HJProtocol::ApplicationVersionExtended& message )
{
    Identity::Version version{ message.Major, message.Minor, message.Build, message.Patch, message.Stage };
    (void)version.ToString( _appVersion );
    Trace::WriteLineIf( _Trace, "%s: App Version => %s", __FUNCTION__, _appVersion );
}

void XCPComponentManager::AVXComponentIdentificationCache::SetFrom( const HJProtocol::BootloaderVersionExtended& message )
{
    Identity::Version version{ message.Major, message.Minor, message.Build, message.Patch, message.Stage };
    (void)version.ToString( _bootloaderVersion );
    Trace::WriteLineIf( _Trace, "%s: Bootloader Version => %s", __FUNCTION__, _bootloaderVersion );
}
