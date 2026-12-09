/// Gathers the lists of Not OK Units to determine the overall System-wide Unit Replacement Status.
/// Reports this state when Requested.
///

#include "UnitReplacementMonitor.h"
#include "HJNetworkComms/NetworkService.h"
#include "SystemModelManager.h"
#include "Utilities.h"

using namespace AVX3;
using namespace HamJet::Comms::Network;
using namespace HamJet::Protocols;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Math;

// Note that the section is declared by the linker for the target, this is just to keep MSVC builds happy.
DECLARE_SECTION( .bss2, read, write )

// Place all UnitReplacementMonitor working memory in CCM. This is a good chunk of RAM we can free up on the VCU (and less importantly, the CCU)
// without impacting F3 Nodes (which don't have very much free CCM) at all.
// PENDING: If we also get low on CCM on the VCU, the SystemUnitMonitor is not as memory efficient as it could be.
// See SystemUnitMonitor::MovedUnit for details.
LOCATE_IN_SECTION( SystemUnitMonitor UnitReplacementMonitor::_systemUnitMonitor, .bss2 );
LOCATE_IN_SECTION( UnitReplacementStatus UnitReplacementMonitor::_unitReplacementStatus, .bss2 );
LOCATE_IN_SECTION( MissingUnitList UnitReplacementMonitor::_missingUnitList, .bss2 );
LOCATE_IN_SECTION( UnexpectedUnitList UnitReplacementMonitor::_unexpectedUnitList, .bss2 );
LOCATE_IN_SECTION( MovedUnitList UnitReplacementMonitor::_movedUnitList, .bss2 );
LOCATE_IN_SECTION( UnitReplacementConfirmationList UnitReplacementMonitor::_confirmationList, .bss2 );

void UnitReplacementMonitor::Tick()
{
    // First populate the broad set of missing and unexpected units for the whole system
    PollSystemUnitMonitor();

    // Now pull out any complementary pairs that count as a move: these are not valid replacements
    // (but a complementary pair of moves may be a valid swap)
    CheckForMovedUnits();

    // Populate our messages now that any moves have been correctly identified.
    FinaliseUnitStatusLists();

    // Generate the set of possible Replacements.
    FinaliseReplacements();

    // Figure out if there are any complementary moves.
    FinaliseSwaps();

    // And now everything is done, finalise the counts in the status.
    FinaliseStatus();
}

bool UnitReplacementMonitor::HandleUnitReplacementStatusRequest( NetworkPortReference sourceNetwork,
                                                                    Address sourceAddress,
                                                                    AcknowledgementMessage& ack )
{
    (void)ack;
    NetworkService::Send( &_unitReplacementStatus, sourceNetwork, sourceAddress );
    return false;
}

bool UnitReplacementMonitor::HandleMissingUnitListRequest( NetworkPortReference sourceNetwork,
                                                                Address sourceAddress,
                                                                AcknowledgementMessage& ack )
{
    (void)ack;
    NetworkService::Send( &_missingUnitList, sourceNetwork, sourceAddress );
    return false;
}

bool UnitReplacementMonitor::HandleUnexpectedUnitListRequest( NetworkPortReference sourceNetwork,
                                                                   Address sourceAddress,
                                                                   AcknowledgementMessage& ack )
{
    (void)ack;
    NetworkService::Send( &_unexpectedUnitList, sourceNetwork, sourceAddress );
    return false;
}

bool UnitReplacementMonitor::HandleMovedUnitListRequest( NetworkPortReference sourceNetwork,
                                                         Address sourceAddress,
                                                         AcknowledgementMessage& ack )
{
    (void)ack;
    NetworkService::Send( &_movedUnitList, sourceNetwork, sourceAddress );
    return false;
}

bool UnitReplacementMonitor::HandleUnitReplacementConfirmationListRequest( NetworkPortReference sourceNetwork,
                                                                           Address sourceAddress,
                                                                           AcknowledgementMessage& ack )
{
    (void)ack;
    NetworkService::Send( &_confirmationList, sourceNetwork, sourceAddress );
    return false;
}

void UnitReplacementMonitor::PollSystemUnitMonitor()
{
    _systemUnitMonitor.Clear();

    auto& modelManager = SystemModelManager::Instance();
    auto& systemModel = modelManager.SystemModel();

    _systemUnitMonitor.CheckRemoteControllers( modelManager.LocalRemoteController(),
                                               modelManager.PeerRemoteController() );

    _systemUnitMonitor.CheckCombinedRemoteControllers( modelManager.LocalRemoteController(),
                                                       modelManager.PeerRemoteController() );

    _DEBUG_ASSERT_( systemModel.LocalRemoteNetworkExtenders().Count() == systemModel.PeerRemoteNetworkExtenders().Count() );
    if ( systemModel.LocalRemoteNetworkExtenders().Count() == systemModel.PeerRemoteNetworkExtenders().Count() )
    {
        for ( const auto& iterator : systemModel.LocalRemoteNetworkExtenders() )
        {
            auto& peer = systemModel.PeerRemoteNetworkExtenders().Item( iterator.Index() );
            _systemUnitMonitor.CheckRemoteNetworkExtenderPair( iterator.Item(), peer );
        }
    }

    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        _systemUnitMonitor.CheckPropulsionLine( iterator.Item() );
    }
}

void UnitReplacementMonitor::CheckForMovedUnits()
{
    // Look for pairs of Missing/Unexpected Units that are:
    // The same type and GUID (i.e. the same unit)
    // but with a different NetworkContext
    uint32_t missingCount = _systemUnitMonitor.MissingUnitCount();
    uint32_t unexpectedCount = _systemUnitMonitor.UnexpectedUnitCount();

    for ( uint32_t missingIndex = 0; missingIndex < missingCount; missingIndex++ )
    {
        MissingUnit& missingUnit = _systemUnitMonitor.MissingUnit( missingIndex );
        // Bang out for this unit once a matching unexpected unit is found...
        for ( uint32_t unexpectedIndex = 0;
            ( ( unexpectedIndex < unexpectedCount ) && ( missingUnit.pMovedTo == nullptr ) );
            unexpectedIndex++ )
        {
            UnexpectedUnit& unexpectedUnit = _systemUnitMonitor.UnexpectedUnit( unexpectedIndex );
            if ( ( missingUnit.UnitType == unexpectedUnit.UnitType ) &&
                 ( missingUnit.UnitGUID == unexpectedUnit.UnitGUID ) &&
                 ( missingUnit.NetworkContext != unexpectedUnit.NetworkContext ) )
            {
                missingUnit.pMovedTo = &unexpectedUnit;
                unexpectedUnit.HasMovedFromAnotherNetworkContext = true;
            }
        }
    }
}

void UnitReplacementMonitor::FinaliseReplacements()
{
    _confirmationList.Count = 0;

    // Look for pairs of Missing/Unexpected Units that are:
    // The same type and NetworkContext (i.e. could fulfil the same function)
    // but with a different GUID
    uint32_t missingCount = _systemUnitMonitor.MissingUnitCount();
    uint32_t unexpectedCount = _systemUnitMonitor.UnexpectedUnitCount();

    for ( uint32_t missingIndex = 0; missingIndex < missingCount; missingIndex++ )
    {
        for ( uint32_t unexpectedIndex = 0; unexpectedIndex < unexpectedCount; unexpectedIndex++ )
        {
            MissingUnit& missingUnit = _systemUnitMonitor.MissingUnit( missingIndex );
            UnexpectedUnit& unexpectedUnit = _systemUnitMonitor.UnexpectedUnit( unexpectedIndex );
            if ( ( missingUnit.UnitType == unexpectedUnit.UnitType ) &&
                 // Cannot compare Unit Function as we don't know what the Unexpected Unit is! As long as the Unit Type matches the Replacement
                 // will adopt the Context of the hole it's filling...
                 ( missingUnit.UnitGUID != unexpectedUnit.UnitGUID ) &&
                 ( missingUnit.NetworkContext == unexpectedUnit.NetworkContext ) &&
                 // Cannot confirm a Move (unless it's later found to be a Swap).
                 // Can confirm a replacement of a missing unit that has Moved somewhere else though
                 // (if there's a suitable completely new replacement)
                 ( !unexpectedUnit.HasMovedFromAnotherNetworkContext ) )
            {
                AddReplacementToList( missingUnit, unexpectedUnit );
                // Important: Keep going as we need to capture all ambiguous replacements, not just the first possible one
            }
        }
    }
}

void UnitReplacementMonitor::FinaliseSwaps()
{
    uint32_t movedUnitCount = _movedUnitList.Count;
    // Must be at least 2 Moves to form a Swap
    if ( movedUnitCount >= 2 )
    {
        // For each moved unit (except for the last one)
        for ( uint32_t i = 0; ( i < ( movedUnitCount - 1 ) ); i++ )
        {
            // Check from the next unit to the last one
            for ( uint32_t j = i + 1; j < movedUnitCount; j++ )
            {
                // And if it's a complementary pair of moves...
                // NOTE that this EXCLUDES Unit Function - it is OK to move a Reverse Lever to a Throttle Lever position if that's what you need
                // to do so you can get home and change your undies...
                if ( ( _movedUnitList.UnitType[i] == _movedUnitList.UnitType[j] ) &&
                     ( _movedUnitList.FromNetworkContext[i] == _movedUnitList.ToNetworkContext[j] ) &&
                     ( _movedUnitList.ToNetworkContext[i] == _movedUnitList.FromNetworkContext[j] ) )
                {
                    // It's a swap!
                    AddSwappedUnitsToList( i, j );
                }
            }
        }
    }
}

void UnitReplacementMonitor::FinaliseUnitStatusLists()
{
    _missingUnitList.Count = 0;
    _unexpectedUnitList.Count = 0;
    _movedUnitList.Count = 0;

    {
        uint32_t missingCount = _systemUnitMonitor.MissingUnitCount();
        for ( uint32_t i = 0; i < missingCount; i++ )
        {
            MissingUnit& missingUnit = _systemUnitMonitor.MissingUnit( i );
            if ( missingUnit.pMovedTo == nullptr )
            {
                AddMissingUnitToList( missingUnit );
            }
            else
            {
                AddMoveToList( missingUnit, *( missingUnit.pMovedTo ) );
            }
        }
    }

    {
        uint32_t unexpectedCount = _systemUnitMonitor.UnexpectedUnitCount();
        for ( uint32_t i = 0; i < unexpectedCount; i++ )
        {
            UnexpectedUnit& unexpectedUnit = _systemUnitMonitor.UnexpectedUnit( i );
            if ( !unexpectedUnit.HasMovedFromAnotherNetworkContext )
            {
                AddUnexpectedUnitToList( unexpectedUnit );
            }
        }
    }
}

void UnitReplacementMonitor::FinaliseStatus()
{
    // PENDING: It would be possible to record and report the counts separately as we can detect more
    // units than we can fit in the list. It might enable some nicer HMI to do this but this is an edge case
    // so the current behaviour is to just drop the extra units off the end of the list.
    _unitReplacementStatus.MissingUnitCount = _missingUnitList.Count;
    _unitReplacementStatus.UnexpectedUnitCount = _unexpectedUnitList.Count;
    _unitReplacementStatus.MovedUnitCount = _movedUnitList.Count;
    _unitReplacementStatus.AvailableConfirmationCount = _confirmationList.Count;
}

void UnitReplacementMonitor::AddMissingUnitToList( const MissingUnit& missing )
{
    static_assert( AreEqual( AVX3Protocol::MissingUnitList::UnitGUIDCapacity,
                             AVX3Protocol::MissingUnitList::UnitFunctionCapacity,
                             AVX3Protocol::MissingUnitList::UnitTypeCapacity,
                             AVX3Protocol::MissingUnitList::SystemContextCapacity,
                             AVX3Protocol::MissingUnitList::NetworkContextCapacity ),
                   "Mismatch on Protocol Capacity" );

    if ( _missingUnitList.Count < _missingUnitList.UnitGUIDCapacity )
    {
        _missingUnitList.UnitGUID[_missingUnitList.Count] = missing.UnitGUID;
        _missingUnitList.UnitFunction[_missingUnitList.Count] = missing.UnitFunction;
        _missingUnitList.UnitType[_missingUnitList.Count] = missing.UnitType;
        _missingUnitList.SystemContext[_missingUnitList.Count] = missing.SystemContext;
        _missingUnitList.NetworkContext[_missingUnitList.Count] = missing.NetworkContext;
        _missingUnitList.Count = _missingUnitList.Count + 1;
    }
}

void UnitReplacementMonitor::AddUnexpectedUnitToList( const UnexpectedUnit& unexpected )
{
    static_assert( AreEqual( AVX3Protocol::UnexpectedUnitList::UnitGUIDCapacity,
                             AVX3Protocol::UnexpectedUnitList::UnitTypeCapacity,
                             AVX3Protocol::UnexpectedUnitList::NetworkContextCapacity ),
                   "Mismatch on Protocol Capacity" );

    if ( _unexpectedUnitList.Count < _unexpectedUnitList.UnitGUIDCapacity )
    {
        _unexpectedUnitList.UnitGUID[_unexpectedUnitList.Count] = unexpected.UnitGUID;
        _unexpectedUnitList.UnitType[_unexpectedUnitList.Count] = unexpected.UnitType;
        _unexpectedUnitList.NetworkContext[_unexpectedUnitList.Count] = unexpected.NetworkContext;
        _unexpectedUnitList.Count = _unexpectedUnitList.Count + 1;
    }
}

void UnitReplacementMonitor::AddMoveToList( MissingUnit& missing, UnexpectedUnit& unexpected )
{
    static_assert( AreEqual( AVX3Protocol::MovedUnitList::UnitGUIDCapacity,
                             AVX3Protocol::MovedUnitList::UnitTypeCapacity,
                             AVX3Protocol::MovedUnitList::UnitFunctionCapacity,
                             AVX3Protocol::MovedUnitList::FromSystemContextCapacity,
                             AVX3Protocol::MovedUnitList::FromNetworkContextCapacity,
                             AVX3Protocol::MovedUnitList::ToNetworkContextCapacity ),
                   "Mismatch on Protocol Capacity" );

    if ( _movedUnitList.Count < _movedUnitList.UnitGUIDCapacity )
    {
        _movedUnitList.UnitType[_movedUnitList.Count] = missing.UnitType;
        _movedUnitList.UnitFunction[_movedUnitList.Count] = missing.UnitFunction;
        _movedUnitList.UnitGUID[_movedUnitList.Count] = missing.UnitGUID;
        _movedUnitList.FromSystemContext[_movedUnitList.Count] = missing.SystemContext;
        _movedUnitList.FromNetworkContext[_movedUnitList.Count] = missing.NetworkContext;
        _movedUnitList.ToNetworkContext[_movedUnitList.Count] = unexpected.NetworkContext;
        _movedUnitList.Count = _movedUnitList.Count + 1;
    }
}

void UnitReplacementMonitor::AddReplacementToList( const MissingUnit& missing, const UnexpectedUnit& unexpected )
{
    static_assert( AreEqual( AVX3Protocol::UnitReplacementConfirmationList::UnitTypeCapacity,
                             AVX3Protocol::UnitReplacementConfirmationList::UnitFunctionCapacity,
                             AVX3Protocol::UnitReplacementConfirmationList::BoundUnitGUIDCapacity,
                             AVX3Protocol::UnitReplacementConfirmationList::BoundSystemContextCapacity,
                             AVX3Protocol::UnitReplacementConfirmationList::BoundNetworkContextCapacity,
                             AVX3Protocol::UnitReplacementConfirmationList::ReplacementUnitGUIDCapacity,
                             AVX3Protocol::UnitReplacementConfirmationList::SwappedSystemContextCapacity,
                             AVX3Protocol::UnitReplacementConfirmationList::SwappedNetworkContextCapacity ),
                   "Mismatch on Protocol Capacity" );

    if ( _confirmationList.Count < _confirmationList.BoundUnitGUIDCapacity )
    {
        _confirmationList.UnitType[_confirmationList.Count] = missing.UnitType;
        _confirmationList.UnitFunction[_confirmationList.Count] = missing.UnitFunction;
        _confirmationList.BoundUnitGUID[_confirmationList.Count] = missing.UnitGUID;
        _confirmationList.BoundSystemContext[_confirmationList.Count] = missing.SystemContext;
        _confirmationList.BoundNetworkContext[_confirmationList.Count] = missing.NetworkContext;

        _confirmationList.ReplacementUnitGUID[_confirmationList.Count] = unexpected.UnitGUID;
        // Not Fitted Swapped Context for a Replacement Confirmation
        _confirmationList.SwappedSystemContext[_confirmationList.Count] = SystemContext::NotFitted;
        _confirmationList.SwappedNetworkContext[_confirmationList.Count] = NetworkContext::Unknown;
        _confirmationList.Count = _confirmationList.Count + 1;
    }
}

void UnitReplacementMonitor::AddSwappedUnitsToList( uint32_t movedUnitIndexA, uint32_t movedUnitIndexB )
{
    if ( _confirmationList.Count < _confirmationList.BoundUnitGUIDCapacity )
    {
        _confirmationList.UnitType[_confirmationList.Count] = _movedUnitList.UnitType[movedUnitIndexA];
        _confirmationList.UnitFunction[_confirmationList.Count] = _movedUnitList.UnitFunction[movedUnitIndexA];

        _confirmationList.BoundUnitGUID[_confirmationList.Count] = _movedUnitList.UnitGUID[movedUnitIndexA];
        _confirmationList.BoundSystemContext[_confirmationList.Count] = _movedUnitList.FromSystemContext[movedUnitIndexA];
        _confirmationList.BoundNetworkContext[_confirmationList.Count] = _movedUnitList.FromNetworkContext[movedUnitIndexA];

        _confirmationList.ReplacementUnitGUID[_confirmationList.Count] = _movedUnitList.UnitGUID[movedUnitIndexB];
        _confirmationList.SwappedSystemContext[_confirmationList.Count] = _movedUnitList.FromSystemContext[movedUnitIndexB];
        _confirmationList.SwappedNetworkContext[_confirmationList.Count] = _movedUnitList.FromNetworkContext[movedUnitIndexB];
        _confirmationList.Count = _confirmationList.Count + 1;
    }
}
