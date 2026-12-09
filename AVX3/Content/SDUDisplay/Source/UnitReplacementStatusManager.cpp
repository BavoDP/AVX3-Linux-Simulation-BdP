/// A class to manage the Requesting of Unit Replacement Status from the VCU's
/// UnitReplacementReporter and providing that information to the GUI.
///

#include "UnitReplacementStatusManager.h"
#include "MembershipManager.h"
#include "AVX3SystemModel/Caster.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "DisplayModelManager.h"
#include "RemoteElectionMonitor.h"

#include "SupportOperationsController.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Comms::Network;
using namespace HamJet::Types;
using namespace HamJet::Protocols;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Models::SystemModels::AVX3;

using namespace HamJet::RTE::Diagnostics;

HamJet::Comms::NMEA2000::Requestor UnitReplacementStatusManager::_requestor;
UnitReplacementStatusManager::RequestType UnitReplacementStatusManager::_currentRequest( RequestType::None );
UnitReplacementStatusManager::UnitReplacementStatusCache UnitReplacementStatusManager::_unitReplacementStatus;
UnitReplacementStatusManager::MissingUnitsCache UnitReplacementStatusManager::_missingUnits;
UnitReplacementStatusManager::UnexpectedUnitsCache UnitReplacementStatusManager::_unexpectedUnits;
UnitReplacementStatusManager::MovedUnitsCache UnitReplacementStatusManager::_movedUnits;
UnitReplacementStatusManager::AvailableConfirmationsCache UnitReplacementStatusManager::_availableConfirmations;
UnitReplacementStatusManager::CRUDCache UnitReplacementStatusManager::_crud;
UnitReplacementDescription UnitReplacementStatusManager::_description;

uint32_t UnitReplacementStatusManager::MissingUnitCount()
{
    if ( _missingUnits.IsFunctional() )
    {
        return _missingUnits.Value().Count;
    }
    else if ( _unitReplacementStatus.IsFunctional() )
    {
        return _unitReplacementStatus.Value().MissingUnitCount;
    }
    else
    {
        return 0;
    }
}

uint32_t UnitReplacementStatusManager::UnexpectedUnitCount()
{
    if ( _unexpectedUnits.IsFunctional() )
    {
        return _unexpectedUnits.Value().Count;
    }
    else if ( _unitReplacementStatus.IsFunctional() )
    {
        return _unitReplacementStatus.Value().UnexpectedUnitCount;
    }
    else
    {
        return 0;
    }
}

uint32_t UnitReplacementStatusManager::MovedUnitCount()
{
    if ( _movedUnits.IsFunctional() )
    {
        return _movedUnits.Value().Count;
    }
    else if ( _unitReplacementStatus.IsFunctional() )
    {
        return _unitReplacementStatus.Value().MovedUnitCount;
    }
    else
    {
        return 0;
    }
}

uint32_t UnitReplacementStatusManager::AvailableConfirmationCount()
{
    if ( _availableConfirmations.IsFunctional() )
    {
        return _availableConfirmations.Value().Count;
    }
    else if ( _unitReplacementStatus.IsFunctional() )
    {
        return _unitReplacementStatus.Value().AvailableConfirmationCount;
    }
    else
    {
        return 0;
    }
}

const UnitReplacementDescription& UnitReplacementStatusManager::MissingUnitDescription( uint32_t index )
{
    if ( ( !_missingUnits.IsFunctional() ) ||
         ( index >= _missingUnits.Value().Count ) )
    {
        _description.SetToDefault();
    }
    else
    {
        AVX3Types::UnitType unitType = _missingUnits.Value().UnitType[index];
        AVX3Types::UnitFunction unitFunction = _missingUnits.Value().UnitFunction[index];
        HJTypes::GUID28 unitGUID = _missingUnits.Value().UnitGUID[index];
        AVX3Types::SystemContext systemContext = _missingUnits.Value().SystemContext[index];
        AVX3Types::NetworkContext networkContext = _missingUnits.Value().NetworkContext[index];

        _description.ConfigureForMissingUnit( unitType, unitFunction, unitGUID, systemContext, networkContext );
    }

    return _description;
}

const UnitReplacementDescription& UnitReplacementStatusManager::UnexpectedUnitDescription( uint32_t index )
{
    if ( ( !_unexpectedUnits.IsFunctional() ) ||
         ( index >= _unexpectedUnits.Value().Count ) )
    {
        _description.SetToDefault();
    }
    else
    {
        AVX3Types::UnitType unitType = _unexpectedUnits.Value().UnitType[index];
        HJTypes::GUID28 unitGUID = _unexpectedUnits.Value().UnitGUID[index];
        AVX3Types::NetworkContext networkContext = _unexpectedUnits.Value().NetworkContext[index];

        _description.ConfigureForUnexpectedUnit( unitType, unitGUID, networkContext );
    }

    return _description;
}

const UnitReplacementDescription& UnitReplacementStatusManager::MovedUnitDescription( uint32_t index )
{
    if ( ( !_movedUnits.IsFunctional() ) ||
         ( index >= _movedUnits.Value().Count ) )
    {
        _description.SetToDefault();
    }
    else
    {
        AVX3Types::UnitType unitType = _movedUnits.Value().UnitType[index];
        AVX3Types::UnitFunction unitFunction = _movedUnits.Value().UnitFunction[index];
        HJTypes::GUID28 unitGUID = _movedUnits.Value().UnitGUID[index];
        AVX3Types::SystemContext fromSystemContext = _movedUnits.Value().FromSystemContext[index];
        AVX3Types::NetworkContext fromNetworkContext = _movedUnits.Value().FromNetworkContext[index];
        AVX3Types::NetworkContext toNetworkContext = _movedUnits.Value().ToNetworkContext[index];

        _description.ConfigureForMovedUnit( unitType, unitFunction, unitGUID, fromSystemContext, fromNetworkContext, toNetworkContext );
    }

    return _description;
}

const UnitReplacementDescription& UnitReplacementStatusManager::ConfirmationDescription( uint32_t index )
{
    if ( ( !_availableConfirmations.IsFunctional() ) ||
         ( index >= _availableConfirmations.Value().Count ) )
    {
        _description.SetToDefault();
    }
    else
    {
        AVX3Types::UnitType unitType = _availableConfirmations.Value().UnitType[index];
        AVX3Types::UnitFunction unitFunction = _availableConfirmations.Value().UnitFunction[index];
        HJTypes::GUID28 boundUnitGUID = _availableConfirmations.Value().BoundUnitGUID[index];
        HJTypes::GUID28 replacementUnitGUID = _availableConfirmations.Value().ReplacementUnitGUID[index];
        AVX3Types::SystemContext boundSystemContext = _availableConfirmations.Value().BoundSystemContext[index];
        AVX3Types::SystemContext swappedSystemContext = _availableConfirmations.Value().SwappedSystemContext[index];
        AVX3Types::NetworkContext boundNetworkContext = _availableConfirmations.Value().BoundNetworkContext[index];
        AVX3Types::NetworkContext swappedNetworkContext = _availableConfirmations.Value().SwappedNetworkContext[index];

        if ( swappedSystemContext == AVX3Types::SystemContext::NotFitted )
        {
            _description.ConfigureForReplacedUnit( unitType, unitFunction, boundUnitGUID, replacementUnitGUID,
                                                   boundSystemContext, boundNetworkContext );
        }
        else
        {
            _description.ConfigureForSwappedUnits( unitType, unitFunction, boundUnitGUID, replacementUnitGUID,
                                                   boundSystemContext, swappedSystemContext,
                                                   boundNetworkContext, swappedNetworkContext );
        }
    }

    return _description;
}

const UnitReplacementDescription& UnitReplacementStatusManager::AddedUnitDescription( uint32_t index )
{
    if ( ( !_crud.IsFunctional() ) ||
        ( index >= _crud.Value().AddedUnitGUIDsCapacity ) )
    {
        _description.SetToDefault();
    }
    else
    {
        HJTypes::GUID28 unitGUID = _crud.Value().AddedUnitGUIDs[index];

        _description.ConfigureForAddedOrRemovedUnit( unitGUID );
    }

    return _description;
}

const UnitReplacementDescription& UnitReplacementStatusManager::RemovedUnitDescription( uint32_t index )
{
    if ( ( !_crud.IsFunctional() ) ||
        ( index >= _crud.Value().RemovedUnitGUIDsCapacity ) )
    {
        _description.SetToDefault();
    }
    else
    {
        HJTypes::GUID28 unitGUID = _crud.Value().RemovedUnitGUIDs[index];

        _description.ConfigureForAddedOrRemovedUnit( unitGUID );
    }

    return _description;
}

UnitReplacementStatusManager::ConfirmationData UnitReplacementStatusManager::Confirmation( uint32_t index )
{
    if ( ( !_availableConfirmations.IsFunctional() ) ||
         ( index >= _availableConfirmations.Value().Count ) )
    {
        ConfirmationData result;
        return result;
    }
    else
    {
        ConfirmationData result
        (
            true,
            _availableConfirmations.Value().BoundUnitGUID[index],
            _availableConfirmations.Value().ReplacementUnitGUID[index],
            ( _availableConfirmations.Value().SwappedSystemContext[index] != AVX3Types::SystemContext::NotFitted )
        );
        return result;
    }
}

UnitReplacementStatusManager::CumulativeRegistrationUpdateDataPair UnitReplacementStatusManager::CRUD( uint32_t index )
{
    if ( ( !_crud.IsFunctional() ) || ( !_crud.Value().IsValid ) || ( index >= MaximumAvailableCRUDCount ) )
    {
        CumulativeRegistrationUpdateDataPair emptyRegistrationData;
        return emptyRegistrationData;
    }
    else
    {
        CumulativeRegistrationUpdateDataPair registrationData
        (
            _crud.Value().RemovedUnitGUIDs[index],
            _crud.Value().AddedUnitGUIDs[index]
        );
        return registrationData;
    }
}

bool UnitReplacementStatusManager::HasCRUD()
{
    // CRUD Cache is set and valid, CRUDCache's PG is valid, and we have at least one valid GUID in both added and removed
    // as they should be pairs

    return ( _crud.IsFunctional() &&
             _crud.Value().IsValid &&
             HamJet::Types::IsInRange( _crud.Value().RemovedUnitGUIDs[0] ) &&
             HamJet::Types::IsInRange( _crud.Value().AddedUnitGUIDs[0] ) );
}

void UnitReplacementStatusManager::SetRequest( RequestType request )
{
    if ( _currentRequest != request )
    {
        _currentRequest = request;
        Request( true );
    }
}

void UnitReplacementStatusManager::Tick()
{
    _unitReplacementStatus.Tick();
    _missingUnits.Tick();
    _unexpectedUnits.Tick();
    _movedUnits.Tick();
    _availableConfirmations.Tick();
    _crud.Tick();
    Request( false );
}

void UnitReplacementStatusManager::HandleUnitReplacementStatusMessage( const UnitReplacementStatus& message,
                                                                       NetworkPortReference sourceNetwork,
                                                                       ISO11783Protocol::Address sourceAddress )
{
    _unitReplacementStatus.Set( message );

    if ( _currentRequest == RequestType::UnitReplacementStatus )
    {
        _requestor.Done();
    }
}

void UnitReplacementStatusManager::HandleMissingUnitListMessage( const MissingUnitList& message,
                                                                 NetworkPortReference sourceNetwork,
                                                                 ISO11783Protocol::Address sourceAddress )
{
    _missingUnits.Set( message );

    if ( _currentRequest == RequestType::MissingUnits )
    {
        _requestor.Done();
    }
}

void UnitReplacementStatusManager::HandleUnexpectedUnitListMessage( const UnexpectedUnitList& message,
                                                                    NetworkPortReference sourceNetwork,
                                                                    ISO11783Protocol::Address sourceAddress )
{
    _unexpectedUnits.Set( message );

    if ( _currentRequest == RequestType::UnexpectedUnits )
    {
        _requestor.Done();
    }
}

void UnitReplacementStatusManager::HandleMovedUnitListMessage( const MovedUnitList& message,
                                                               NetworkPortReference sourceNetwork,
                                                               ISO11783Protocol::Address sourceAddress )
{
    _movedUnits.Set( message );

    if ( _currentRequest == RequestType::MovedUnits )
    {
        _requestor.Done();
    }
}

void UnitReplacementStatusManager::HandleUnitReplacementConfirmationListMessage( const UnitReplacementConfirmationList& message,
                                                                                 NetworkPortReference sourceNetwork,
                                                                                 ISO11783Protocol::Address sourceAddress )
{
    _availableConfirmations.Set( message );

    if ( _currentRequest == RequestType::Confirmations )
    {
        _requestor.Done();
    }
}

void UnitReplacementStatusManager::HandleCumulativeRegistrationUpdateDataMessage( const CumulativeRegistrationUpdateData& message,
                                                                                  NetworkPortReference sourceNetwork,
                                                                                  ISO11783Protocol::Address sourceAddress )
{
    _crud.Set( message );

    if ( _currentRequest == RequestType::CumulativeRegistrationUpdateData )
    {
        _requestor.Done();
    }
}

void UnitReplacementStatusManager::Request( bool first )
{
    if ( first )
    {
        _requestor.Cancel();
    }

    switch ( _currentRequest )
    {
    case RequestType::UnitReplacementStatus:
        if ( first )
        {
            _unitReplacementStatus.Reset();
        }
        RequestFromLeaderNode( PGNumber::PGNUnitReplacementStatus );
        break;
    case RequestType::MissingUnits:
        if ( first )
        {
            _missingUnits.Reset();
        }
        RequestFromLeaderNode( PGNumber::PGNMissingUnitList );
        break;
    case RequestType::UnexpectedUnits:
        if ( first )
        {
            _unexpectedUnits.Reset();
        }
        RequestFromLeaderNode( PGNumber::PGNUnexpectedUnitList );
        break;
    case RequestType::MovedUnits:
        if ( first )
        {
            _movedUnits.Reset();
        }
        RequestFromLeaderNode( PGNumber::PGNMovedUnitList );
        break;
    case RequestType::Confirmations:
        if ( first )
        {
            _availableConfirmations.Reset();
        }
        RequestFromLeaderNode( PGNumber::PGNUnitReplacementConfirmationList );
        break;
    case RequestType::CumulativeRegistrationUpdateData:
        if ( first )
        {
            _crud.Reset();
        }
        RequestFromLeaderNode( PGNumber::PGNCumulativeRegistrationUpdateData );
        break;
    case RequestType::None:
    default:
        // Do nothing
        break;
    }
}

void UnitReplacementStatusManager::RequestFromLeaderNode( PGNumber pgn )
{
    // Use the Remote Election Monitor so even if we're the replacement we can still pick the best Leader to ask
    const Node* pnode = RemoteElectionMonitor::TrustworthyRightfulLeaderNode();

    // Ask the leader if we have one, otherwise ask our local Support node to check missing leader.
    if ( pnode != nullptr )
    {
        const NodeNetworkInfo* pnetworkInfo = pnode->FirstPresentNetworkInfo();
        if ( pnetworkInfo != nullptr )
        {
            NetworkPort* pport = NetworkService::Port( pnetworkInfo->NetworkID );
            if ( pport != nullptr )
            {
                HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: request from %u", __FUNCTION__, pnode->BaseUnit().UnitGUID() );
                _requestor.Start( pgn, *pport, pnetworkInfo->NetworkID, pnetworkInfo->Address );
            }
        }
    }
    else
    {
        if ( ( SupportOperationsController::SupportNetworkReference() != HamJet::Comms::Network::NoNetwork ) &&
             ( SupportOperationsController::SupportNodeAddress() != HamJet::Protocols::ISO11783Protocol::Address::AddressNull ) )
        {
            HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: request from our local Support Node", __FUNCTION__ );
            NetworkPort* pport = NetworkService::Port( SupportOperationsController::SupportNetworkReference() );
            _requestor.Start( pgn, *pport,
                              SupportOperationsController::SupportNetworkReference(),
                              SupportOperationsController::SupportNodeAddress() );
        }
    }
}
