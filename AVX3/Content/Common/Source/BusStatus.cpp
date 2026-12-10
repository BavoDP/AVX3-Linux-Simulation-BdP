/// Determines the status of a CAN bus, with respect to whether the units that are detected
/// are "OK" or not.
///
/// It determines the status of the units on the physical CAN Bus by getting the CAN Addresses
/// recorded on that Bus, and then corresponding them to the SystemModel's Units by searching
/// the Network that contains that CAN Bus for those Addresses. If there are other CAN Buses that
/// contribute to the Network, they will also be searched through, but never returned as it's searching
/// for only the Addresses that appear on that specific Bus.
///

// Includes
#include "BusStatus.h"

#include "HJHAL/HAL.h"
#include "HJDataLinkComms/NodeMonitor.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::Types;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE;
using namespace HamJet::Drivers;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Protocols;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Comms::Network;

namespace AVX3
{
    void BusStatus::Update()
    {
        if ( _pexpectedUnits == nullptr )
        {
            // Not configured - do nothing
            return;
        }
        Clear();

        // Get the recorded addresses for the CAN bus
        AddressArray addresses;
        uint8_t activeAddressesCount = _GetAddressesFunction( addresses );
        Trace::WriteLineIf( _Trace, "Recorded Address Count: %u", activeAddressesCount );

        _DEBUG_ASSERT_( activeAddressesCount <= SystemConstraints::MaximumNodeAddressesPerBus );
        activeAddressesCount = Math::Min( (uint32_t)activeAddressesCount, SystemConstraints::MaximumNodeAddressesPerBus );

        // Check the unit at each address and see if it is expected
        for ( uint32_t i = 0; i < activeAddressesCount; i++ )
        {
            CheckNodeAtAddress( addresses[i] );
        }

        // Check whether each expected unit has been seen
        for ( uint32_t i = 0; i < _expectedUnitCount; i++ )
        {
            if ( _pexpectedUnits[i].pUnit != nullptr )
            {
                // And if it has, check that all the Nodes in that Unit are OK
                CheckNodesInExpectedUnit( *( _pexpectedUnits[i].pUnit ), _pexpectedUnits[i].SystemContext );
            }
            else
            {
                RegisterExpectedUnitIsMissing( _pexpectedUnits[i] );
            }
        }
    }

    uint32_t BusStatus::NotOKUnitCount() const
    {
        return _notOKUnitCount;
    }

    AVX3Protocol::UnitStatus& BusStatus::NotOKUnitStatus( uint32_t i )
    {
        _TRACE_ASSERT_( i < _notOKUnitCount );
        return _notOKUnit[i];
    }

    void BusStatus::Clear()
    {
        // Clear the fault flags
        _unexpectedUnitsSeen = false;
        _expectedUnitsMissing = false;
        _expectedNodesMissing = false;
        _expectedNodesNotOperational = false;

        // Clear the Diagnostics
        _firstMissingUnitGUID = HJTypes::GUID28::None;
        _firstUnexpectedUnitGUID = HJTypes::GUID28::None;

        // Clear the expected units table
        for ( uint32_t i = 0; i < _expectedUnitCount; i++ )
        {
            _pexpectedUnits[i].pUnit = nullptr;
        }

        // Clear the NotOKUnit table
        _notOKUnitCount = 0;
    }

    void BusStatus::CheckNodeAtAddress( Address address )
    {
        Trace::WriteLineIf( _Trace, "%s: %d", __FUNCTION__, address );
        Node* pnode = _FindNodeFunction( address, NetworkStack::NetworkReference( _NetworkPort ) );

        if ( pnode != nullptr )
        {
            Trace::WriteLineIf( _Trace, "Unit: %s %u", AVX3Types::ToString( pnode->BaseUnit().Type() ),
                                pnode->BaseUnit().UnitGUID().BaseValue() );

            if ( UnitTypeIsExpected( pnode->BaseUnit().Type() ) )
            {
                CheckUnitIsExpected( pnode->BaseUnit() );
            }
            else if ( UnitTypeIsTolerated( pnode->BaseUnit().Type() ) )
            {
                // Do nothing, we're not tracking this Unit Type (as in we won't register an Unexpected Unit)
                // but we also don't mind seeing it.
            }
            else
            {
                RegisterUnexpectedUnitTypeSeen( pnode->BaseUnit() );
            }
        }
        else
        {
            // We've seen an Address on this but haven't been able to bind it to anything in our System Model
            RegisterUnexpectedSenderSeen( address );
        }
    }

    void BusStatus::CheckNodesInExpectedUnit( Unit& unit, AVX3Types::SystemContext systemContext )
    {
        // Check all the nodes are seen and operational
        const Node* punitNode = nullptr;

        for ( uint_fast8_t i = 0; ( punitNode = unit.NodeByNumber( i ) ) != nullptr; i++ )
        {
            // Some Nodes are free to come and go as they please without affecting the Expected Unit Status
            if ( punitNode->IsAlwaysExpected() )
            {
                if ( !NodeIsVisibleOnAnyNetwork( *punitNode ) )
                {
                    // We don't expect to see both instances of a Dual-Redundant Single Network Node unless we're Dual Network.
                    if ( ( punitNode->NetworkCount() > 1 ) || _IsDualNetwork )
                    {
                        RegisterExpectedNodeIsMissing( unit, *punitNode, systemContext );
                    }
                }
                else if ( ( punitNode->OperatingCondition() != AVX3Types::OperatingCondition::FullyOperational ) &&
                          ( punitNode->OperatingCondition() != AVX3Types::OperatingCondition::OperationalWithNonCriticalFaults ) )
                {
                    if ( ( punitNode->OperatingCondition() == AVX3Types::OperatingCondition::NonParticipating ) &&
                         ( punitNode->IsStopped() ) )
                    {
                        // This Node is Not Operational, but that's to be expected given that it's been Stopped.
                    }
                    else
                    {
                        RegisterExpectedNodeIsNotOperational( unit, *punitNode, systemContext );
                    }
                }
                else
                {
                    // Everything is AWESOME!
                }
            }
        }
    }

    bool BusStatus::NodeIsVisibleOnAnyNetwork( const Node& node ) const
    {
        return ( node.FirstPresentNetworkInfo() != nullptr );
    }

    bool BusStatus::UnitTypeIsExpected( HamJet::Types::AVX3Types::UnitType type ) const
    {
        if ( type == AVX3Types::UnitType::STU )
        {
            // STUs are free to come and go anywhere and anytime they like
            return true;
        }

        for ( uint32_t i = 0; i < _ExpectedUnitTypes.Capacity(); i++ )
        {
            if ( type == _ExpectedUnitTypes.Item( i ) )
            {
                Trace::WriteLineIf( _Trace, "Unit type is expected" );
                return true;
            }
        }
        return false;
    }

    bool BusStatus::UnitTypeIsTolerated( HamJet::Types::AVX3Types::UnitType type ) const
    {
        if ( _pExtraAllowedUnitTypes == nullptr )
        {
            // No extra allowed Unit Types
            return false;
        }

        for ( uint32_t i = 0; i < _pExtraAllowedUnitTypes->Capacity(); i++ )
        {
            if ( type == _pExtraAllowedUnitTypes->Item( i ) )
            {
                Trace::WriteLineIf( _Trace, "Unit type is tolerated" );
                return true;
            }
        }
        return false;
    }

    void BusStatus::CheckUnitIsExpected( Unit& unit )
    {
        if ( unit.Type() == AVX3Types::UnitType::STU )
        {
            // STUs are free to come and go anywhere and anytime they like
            return;
        }

        for ( uint32_t i = 0; i < _expectedUnitCount; i++ )
        {
            if ( unit.UnitGUID() == _pexpectedUnits[i].UnitGUID )
            {
                RegisterExpectedUnitFound( _pexpectedUnits[i], unit );
                return;
            }
        }
        if ( _pignoredUnits != nullptr )
        {
            for ( uint32_t i = 0; i < _ignoredUnitCount; i++ )
            {
                if ( unit.UnitGUID() == _pignoredUnits[i].UnitGUID )
                {
                    // An ignored unit - do nothing
                    return;
                }
            }
        }

        // Fall-through if not in the set of Expected Units:
        RegisterUnexpectedUnitSeen( unit );
    }

    void BusStatus::RegisterExpectedUnitIsMissing( const ExpectedUnit& unit )
    {
        Trace::WriteLineIf( _Trace, "Unit %u is MISSING", unit.UnitGUID.BaseValue() );
        _DEBUG_ASSERT_INFO_( IsInRange( unit.UnitGUID ), "Expected Unit GUID is out of range!");

        _expectedUnitsMissing = true;
        if ( _firstMissingUnitGUID == HJTypes::GUID28::None )
        {
            _firstMissingUnitGUID = unit.UnitGUID;
        }
        RegisterNotOKUnit( unit.UnitType, unit.UnitGUID, unit.SystemContext,
                           AVX3Types::UnitStatus::Missing );
    }

    void BusStatus::RegisterExpectedUnitFound( ExpectedUnit& expectedUnit, Unit& actualUnit )
    {
        Trace::WriteLineIf( _Trace, "Unit GUID is expected" );
        expectedUnit.pUnit = &( actualUnit );
        // Nothing we can report about this (until we check the rest of the criteria)
    }

    void BusStatus::RegisterUnexpectedUnitSeen( const Unit& unit )
    {
        Trace::WriteLineIf( _Trace, "Unit %u is NOT expected", unit.UnitGUID().BaseValue() );

        _unexpectedUnitsSeen = true;
        if ( _firstUnexpectedUnitGUID == HJTypes::GUID28::None )
        {
            _firstUnexpectedUnitGUID = unit.UnitGUID();
        }
        RegisterNotOKUnit( unit.Type(), unit.UnitGUID(), AVX3Types::SystemContext::None,
                           AVX3Types::UnitStatus::Unexpected );
    }

    void BusStatus::RegisterUnexpectedUnitTypeSeen( const Unit& unit )
    {
        Trace::WriteLineIf( _Trace, "Unit type %s is NOT expected", AVX3Types::ToString( unit.Type() ) );
        RegisterNotOKUnit( unit.Type(), unit.UnitGUID(), AVX3Types::SystemContext::None,
                           AVX3Types::UnitStatus::UnexpectedType );
    }

    void BusStatus::RegisterUnexpectedSenderSeen( Address address )
    {
        Trace::WriteLineIf( _Trace, "Unexpected sender on Address %d", address );
        // Nothing we can report about this
    }

    void BusStatus::RegisterExpectedNodeIsMissing( const Unit& unit, const Node& node, AVX3Types::SystemContext systemContext )
    {
        Trace::WriteLineIf( _Trace, "%s(%s) %u %s is MISSING", AVX3Types::ToString( unit.Type() ), AVX3Types::ToString( systemContext ),
                            unit.UnitGUID().BaseValue(), AVX3Types::ToString( node.Type() ) );

        _expectedNodesMissing = true;
        RegisterNotOKUnit( unit.Type(), unit.UnitGUID(), systemContext,
                           AVX3Types::UnitStatus::NotOK );
    }

    void BusStatus::RegisterExpectedNodeIsNotOperational( const Unit& unit, const Node& node, AVX3Types::SystemContext systemContext )
    {
        Trace::WriteLineIf( _Trace, "%s %u %s is NOT OPERATIONAL", AVX3Types::ToString( unit.Type() ),
                            unit.UnitGUID().BaseValue(), AVX3Types::ToString( node.Type() ) );
        _expectedNodesNotOperational = true;
        RegisterNotOKUnit( unit.Type(), unit.UnitGUID(), systemContext, AVX3Types::UnitStatus::NotOK );
    }

    void BusStatus::RegisterNotOKUnit( AVX3Types::UnitType unitType,
                                       HJTypes::GUID28 unitGUID,
                                       HamJet::Types::AVX3Types::SystemContext systemContext,
                                       AVX3Types::UnitStatus status )
    {
        AVX3Protocol::UnitStatus* punit = FindNotOKUnit( unitGUID );
        if ( punit == nullptr )
        {
            _DEBUG_ASSERT_INFO_( ( _notOKUnitCount < _MaximumNotOKUnitCount ),
                                 "Not enough allocated space to deal with the number of Not OK Units" );
            if ( _notOKUnitCount < _MaximumNotOKUnitCount )
            {
                AVX3Protocol::UnitStatus& newUnit = _notOKUnit[_notOKUnitCount++];
                newUnit.UnitType = unitType;
                newUnit.UnitGUID = unitGUID;
                newUnit.SystemContext = systemContext;
                newUnit.NetworkContext = _networkContext;
                newUnit.Status = status;
            }
        }
        else
        {
            _DEBUG_ASSERT_( ( punit->UnitType == unitType ) && ( punit->SystemContext == systemContext ) );
            punit->Status = Merge( punit->Status, status );
        }
    }

    AVX3Protocol::UnitStatus* BusStatus::FindNotOKUnit( HJTypes::GUID28 unitGUID )
    {
        for ( uint32_t i = 0; i < _notOKUnitCount; i++ )
        {
            if ( _notOKUnit[i].UnitGUID == unitGUID )
            {
                return &( _notOKUnit[i] );
            }
        }
        return nullptr;
    }

    AVX3Types::UnitStatus BusStatus::Merge( AVX3Types::UnitStatus statusA,
                                            AVX3Types::UnitStatus statusB )
    {
        AVX3Types::UnitStatus mergedStatus = AVX3Types::UnitStatus::Error;
        // This could be quite complex, but can be significantly simplified with a few assumptions.
        // This function really exists to validate those assumptions, namely:
        // This is never called with either status as OK (OK nodes/units don't get Registered).
        // This is never called with either status as Missing (Missing Units are only Registered once)
        // A Missing Node in an otherwise present Expected Unit Registers the Unit as NotOK.
        // If one of A or B is Unexpected, the other must also be Unexpected.
        // If one of A or B is UnexpectedType, the other must also be UnexpectedType.
        // Given all that:
        if ( statusA == statusB )
        {
            mergedStatus = statusA;
        }
        else
        {
            // A case which should be impossible, or there's a valid case I didn't think of!
            // Even so, make sure Error propagates and isn't overridden by another status.
            _DEBUG_ASSERT_( false );
            mergedStatus = AVX3Types::UnitStatus::Error;
        }

        return mergedStatus;
    }

}
